//
// Multi-file workspace. See Workspace.h.
//
#include <sysmlv2/Workspace.h>

#include "resolution/Resolver.h"
#include "graphical/GraphicalParse.h"
#include "graphical/GraphicalSource.h"
#include <sysmlv2/detail/WorkspaceTesting.h>

#include <kerml/parser/KerMlErrorListener.h>
#include <kerml/parser/KerMLLexer.h>
#include <kerml/parser/KerMLParser.h>
#include <kerml/parser/KerMlListenerImplementation.h>

#include <sysmlv2/parser/SysMLv2ErrorListener.h>
#include <sysmlv2/parser/SysMLv2Error.h>
#include <sysmlv2/parser/SysMLv2ListenerImplementation.h>
#include <sysmlv2/parser/SysMLv2Lexer.h>
#include <sysmlv2/parser/SysMLv2Parser.h>
#include <sysmlv2/ParserError.h>
#include <sysmlv2/xmi/XmiReader.h>
#include <sysmlv2/xmi/XmiWriter.h>

#include <kerml/kernel/expressions/InvocationExpression.h>
#include <kerml/kernel/expressions/OperatorExpression.h>
#include <kerml/kernel/expressions/OperatorFunctions.h>
#include <kerml/kernel/functions/Function.h>
#include <kerml/kernel/packages/LibraryPackage.h>
#include <kerml/kernel/packages/Package.h>
#include <kerml/model/LibraryElementIds.h>
#include <kerml/root/elements/NameEscaping.h>
#include <kerml/root/elements/Relationship.h>
#include <kerml/root/namespaces/Namespace.h>
#include <kerml/root/namespaces/Membership.h>
#include <kerml/root/namespaces/MembershipImport.h>
#include <kerml/root/namespaces/OwningMembership.h>
#include <kerml/core/features/Feature.h>
#include <kerml/core/types/Specialization.h>
#include <kerml/core/types/Type.h>

#include <antlr4-common.h>
#include <BailErrorStrategy.h>
#include <DefaultErrorStrategy.h>
#include <Exceptions.h>
#include <atn/ParserATNSimulator.h>
#include <atn/PredictionContextCache.h>
#include <atn/PredictionMode.h>
#include <ParserRuleContext.h>
#include <Token.h>
#include <tree/ErrorNode.h>
#include <tree/ParseTree.h>
#include <tree/ParseTreeListener.h>
#include <tree/TerminalNode.h>
#include <tree/ParseTreeWalker.h>
#include <boost/uuid/uuid_generators.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <atomic>
#include <shared_mutex>
#include <exception>
#include <iostream>
#include <mutex>
#include <functional>
#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif !defined(__EMSCRIPTEN__)
#include <pthread.h>
#endif
#include <filesystem>
#include <fstream>
#include <future>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <thread>
#include <unordered_map>
#include <unordered_set>

namespace {
    /// The stacks that the thread of a parse is tried with, largest first. The first that the system gives is used, and the limits of the nesting
    /// of a text follow the stack that was obtained (nestingLimitsFor()).
    constexpr size_t ParseStackSizes[] = {size_t(512) << 20, size_t(128) << 20, size_t(32) << 20};

    /// The stack that the code of a parse runs on, in bytes: the size of the thread made by runOnLargeStacks(); else (the function ran on the calling
    /// thread) what is left of the stack of the calling thread, measured (remainingStackBytes()) less a reserve for the rest of the work; where that
    /// cannot be measured (WebAssembly: the recursion is also bounded by the native stack of the engine, about 1 MB in V8, whatever STACK_SIZE says
    /// in check/cmake/Emscripten.cmake) the 1 MB of the smallest stack of a platform (a Windows main thread).
    constexpr size_t UnknownStackBytes = size_t(1) << 20;
    thread_local size_t ParseStackBytes = UnknownStackBytes;

    /// What the frames of a parse need besides the recursion over the nesting of the text (the lexer, the prediction of the parser, the resolver, the
    /// functions that called the workspace and the signal handlers), measured: 20 KB for a text of a few levels; 64 KB with a margin.
    constexpr size_t InlineReserveBytes = size_t(64) << 10;

    /// The bytes of stack that the calling thread has left, or 0 if that is not known.
    size_t remainingStackBytes() {
        char here = 0;
        const auto address = reinterpret_cast<std::uintptr_t>(&here);
#if defined(_WIN32)
        ULONG_PTR low = 0, high = 0;
        GetCurrentThreadStackLimits(&low, &high);
        return address > low ? static_cast<size_t>(address - low) : 0;
#elif defined(__EMSCRIPTEN__)
        (void)address;
        return 0;
#elif defined(__APPLE__)
        const auto top = reinterpret_cast<std::uintptr_t>(pthread_get_stackaddr_np(pthread_self()));
        const size_t size = pthread_get_stacksize_np(pthread_self());
        return top - size < address ? static_cast<size_t>(address - (top - size)) : 0;
#else
        pthread_attr_t attributes;
        if (pthread_getattr_np(pthread_self(), &attributes) != 0) return 0;
        void* lowest = nullptr;
        size_t size = 0;
        const int result = pthread_attr_getstack(&attributes, &lowest, &size);
        pthread_attr_destroy(&attributes);
        if (result != 0 || lowest == nullptr) return 0;
        const auto low = reinterpret_cast<std::uintptr_t>(lowest);
        return address > low ? static_cast<size_t>(address - low) : 0;
#endif
    }

    /// The stack that a parse on the calling thread may count on.
    size_t inlineStackBytes() {
        const size_t remaining = remainingStackBytes();
        if (remaining == 0) return UnknownStackBytes;
        return remaining > InlineReserveBytes ? remaining - InlineReserveBytes : 0;
    }

    /// For tests (SysMLv2::Files::detail::setParseStackForTesting()): parse on the calling thread, or on a thread with this stack (0: the default sizes).
    std::atomic<bool> ForceInlineParsing{false};
    std::atomic<size_t> ForcedParseStack{0};
    /// How many times the prediction caches were emptied (SysMLv2::Files::detail::predictionCacheCleanups()).
    std::atomic<size_t> PredictionCacheCleanups{0};

    /// Runs @p function on @p count threads with a large stack at the same time and waits for all of them. The first thread is made with the largest
    /// of ParseStackSizes that the system gives, and every other with the same size (the limits of the nesting of a text follow the stack, and the
    /// same text must not be accepted by one worker and rejected by another); if a further thread cannot be made, there are fewer workers. Where
    /// not even the first can be created (and with Emscripten, which has one stack for everything) @p function runs on the calling thread, once,
    /// so with @p count 1 it runs exactly once, wherever.
    /// @p function must not throw, and with several threads it must be one that may run several times at once and in any number of copies (a worker
    /// that takes its work from a shared queue).
    struct ThreadStart {
        const std::function<void()>* function;
        size_t stack;
    };
#if defined(_WIN32)
    DWORD WINAPI runThread(LPVOID argument) {
        auto* start = static_cast<ThreadStart*>(argument);
        ParseStackBytes = start->stack;
        (*start->function)();
        return 0;
    }
#elif !defined(__EMSCRIPTEN__)
    void* runThread(void* argument) {
        auto* start = static_cast<ThreadStart*>(argument);
        ParseStackBytes = start->stack;
        (*start->function)();
        return nullptr;
    }
#endif

    void runOnLargeStacks(size_t count, const std::function<void()>& function) {
        // (the sizes to try for the first thread: the forced one, or all of them)
        std::vector<size_t> sizes(std::begin(ParseStackSizes), std::end(ParseStackSizes));
        if (ForcedParseStack.load() != 0) sizes = {ForcedParseStack.load()};
        std::vector<std::unique_ptr<ThreadStart>> starts;
        bool anyThread = false;
#if defined(__EMSCRIPTEN__)
        (void)count;
#elif defined(_WIN32)
        std::vector<HANDLE> threads;
        for (size_t i = 0; i < count && !ForceInlineParsing.load(); ++i) {
            HANDLE thread = nullptr;
            for (const size_t size : sizes) {
                starts.push_back(std::make_unique<ThreadStart>(ThreadStart{&function, size}));
                thread = CreateThread(nullptr, size, runThread, starts.back().get(), STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr);
                if (thread != nullptr) {
                    sizes = {size};   // (the same for the other threads)
                    break;
                }
            }
            if (thread == nullptr) break;
            threads.push_back(thread);
        }
        anyThread = !threads.empty();
#else
        std::vector<pthread_t> threads;
        for (size_t i = 0; i < count && !ForceInlineParsing.load(); ++i) {
            bool started = false;
            pthread_t thread;
            for (const size_t size : sizes) {
                pthread_attr_t attributes;
                if (pthread_attr_init(&attributes) != 0) continue;
                if (pthread_attr_setstacksize(&attributes, size) == 0) {
                    starts.push_back(std::make_unique<ThreadStart>(ThreadStart{&function, size}));
                    started = pthread_create(&thread, &attributes, runThread, starts.back().get()) == 0;
                }
                pthread_attr_destroy(&attributes);
                if (started) {
                    sizes = {size};   // (the same for the other threads)
                    break;
                }
            }
            if (!started) break;
            threads.push_back(thread);
        }
        anyThread = !threads.empty();
#endif
        if (!anyThread) {
#if !defined(__EMSCRIPTEN__)
            static std::once_flag warned;
            if (!ForceInlineParsing.load()) {
                std::call_once(warned, [] {
                    std::cerr << "sysmlv2parser: cannot create a thread with a stack of " << (ParseStackSizes[std::size(ParseStackSizes) - 1] >> 20)
                              << " MB or more; parsing on the calling thread: the nesting of a text is limited to what the stack that is left to it takes"
                                 " (see Workspace.h)\n";
                });
            }
#endif
            ParseStackBytes = inlineStackBytes();
            function();
        }
#if defined(_WIN32)
        for (HANDLE thread : threads) {
            WaitForSingleObject(thread, INFINITE);
            CloseHandle(thread);
        }
#elif !defined(__EMSCRIPTEN__)
        for (pthread_t thread : threads) pthread_join(thread, nullptr);
#endif
    }

    /// Runs @p function on one thread with a large stack and waits for it (see runOnLargeStacks()).
    void runOnLargeStack(const std::function<void()>& function) {
        runOnLargeStacks(1, function);
    }

    /// Thrown by DeadlineTokenStream and Interrupt::check(); not derived from ParseCancellationException, which parseTwoStage handles.
    struct DeadlineReached {};
    /// The same for a cancellation (Workspace::setCancellation()).
    struct CancelReached {};

    /// What stops a long running call of the workspace: a deadline and a flag that cancels. Copyable and cheap; the flag is shared.
    struct Interrupt {
        std::optional<std::chrono::steady_clock::time_point> deadline;
        std::shared_ptr<const std::atomic<bool>> cancelled;

        bool active() const { return deadline.has_value() || cancelled != nullptr; }
        bool isCancelled() const { return cancelled && cancelled->load(std::memory_order_relaxed); }
        bool isExpired() const { return deadline && std::chrono::steady_clock::now() > *deadline; }
        bool shouldStop() const { return isCancelled() || isExpired(); }
        /// Throws CancelReached or DeadlineReached if the call has to stop.
        void check() const {
            if (isCancelled()) throw CancelReached();
            if (isExpired()) throw DeadlineReached();
        }
    };

    /// The exception that a failure of a build of a source stands for outside of this file: DeadlineReached becomes ParseTimeout,
    /// CancelReached ParseCancelled, everything else stays as it is.
    std::exception_ptr translated(std::exception_ptr failure) {
        try {
            std::rethrow_exception(failure);
        } catch (const DeadlineReached&) {
            return std::make_exception_ptr(SysMLv2::Files::ParseTimeout());
        } catch (const CancelReached&) {
            return std::make_exception_ptr(SysMLv2::Files::ParseCancelled());
        } catch (...) {
            return failure;
        }
    }

    /// Limits on the size of a text; a text that exceeds one is not read: its source has no elements and one syntax error that names the limit.
    ///  - Recursion depth (NestingGuard, checked while the text is parsed): how deep the recursion of the parser gets, in levels of the parse tree (the
    ///    rules of the grammar: about 3 per parenthesis, 6 per package, 1 per unary operator or `if`). Parsing, walking the tree and building the model
    ///    recurse once per level. Measured in an unoptimized build (the stack of the parse thread was shrunk until a text of each kind failed:
    ///    parentheses, `- - -x`, nested `if`, packages, sums, sequences): 0.13 KB to 1.3 KB per level, the worst being the negations.
    ///  - Tree depth (findTooDeepNode(), checked on the finished parse tree): the depth of the tree, which also counts what the parser reads in a loop
    ///    without recursion (the terms of `1 + 1 + ...`, of `a.b.c`, of `x->f()->f()`) and the elements of a sequence, because the model nests them:
    ///    the listeners and the building of the ownership (Ownership::process) recurse once per level of the model. Measured the same way: 0.55 KB
    ///    per level of a sum, a sequence or a chain. Everything else after the parse is iterative (indexing and name resolution, writing XMI) or does
    ///    not follow the nesting (see Workspace.h); the walk over the parse tree is iterative (the ANTLR walker).
    /// Both limits follow the stack that the parse runs on (ParseStackBytes: the thread that runOnLargeStacks() made, with the largest of 512, 128 and
    /// 32 MB that the system gave; else, on the calling thread, what is left of its stack, measured, less 64 KB for the rest of the work; where that cannot
    /// be measured, which includes WebAssembly, 1 MB), with a safety factor of 4 on the measured cost per level: stack / 5200 bytes for the recursion
    /// and stack / 2300 bytes for the tree, and at most 10000 levels of recursion (past that the memory of the model of a text that is rejected is not
    /// worth it) and 200000 levels of the tree (a sum of 100000 terms needs 0.2 GB). That makes, on the 512 MB stack: 10000 and 200000; on 128 MB:
    /// 10000 and 58000; on 32 MB: 6400 and 14600; on 1 MB: 201 and 455; on the 256 KB of a small thread, 36 and 82; on 128 KB, 11 and 24.
    /// WebAssembly has the 1 MB: the recursion there is also bounded by the native stack of the JavaScript engine (about 1 MB in V8), whatever
    /// STACK_SIZE says in check/cmake/Emscripten.cmake; larger values need to be measured in the target engine.
    struct NestingLimits {
        size_t recursion;
        size_t tree;
    };
    constexpr NestingLimits nestingLimitsFor(size_t stackBytes) {
        const size_t recursion = stackBytes / 5200;
        const size_t tree = stackBytes / 2300;
        return {recursion < 10000 ? recursion : 10000, tree < 200000 ? tree : 200000};
    }

    /// How much the prediction of the parser may look ahead, counted in units of work, never in time, so that a text gives the same result in every
    /// build and on every machine: a token that is read ahead counts 1, plus 1 for every construct that is open at it (a bracket `(`, `[`, `{`; an
    /// `if` whose `else` is not read; a prefix operator `+ - not ~` whose operand is not read), counted from the start of the prediction. Two limits:
    ///  - one prediction may use MaxPredictionWork units;
    ///  - all predictions together may use LookaheadWorkPerToken units for every token of the text, plus LookaheadWorkBase.
    /// Why there is a budget at all: the cost of a look-ahead through a nested text grows with the square of the nesting. The grammar used to have
    /// decisions that read to the end of the construct at every level (the file as a whole for a file that is one package, the elements of a
    /// sequence), which made every text of a few thousand levels cost seconds and gigabytes; those are gone (see the grammars), and with them every
    /// shape of text that I could find (parentheses, packages, `if`, unary operators, `**` chains, calls, indexing, `new`) reads at most a few tokens
    /// ahead. The budget is the guard for the shapes I did not find.
    /// Measured on the 94 files of the standard library and the other test data of this repository: at most 5.3 units per token of the text (3.3),
    /// 15338 units for a whole file (5008) and 1630 units for one prediction (658). The limits are 11 times the largest ratio, 650 times the largest
    /// file and 610 times the largest prediction; they do not bound the size of a flat text: a package of 200000 tokens needs a few units per
    /// prediction, a sum of 50000 terms one unit per term in all, and the one decision that reads a whole name (`x : a::a::...`, a feature chain: it
    /// has to see whether a `.` follows) one unit per token of the name, so that a single name may have about 500000 tokens. Where a prediction can
    /// cost this much (1000000 units are 0.2 s for nested parentheses and up to 5 s for the worst nesting that I know) the cost is the reason for the
    /// size of the limit.
    constexpr size_t LookaheadWorkPerToken = 60;
    constexpr size_t LookaheadWorkBase = 10000000;
    constexpr size_t MaxPredictionWork = 1000000;

    /// What the parser of the diagrams may use on top of the budget of a text, the same on all platforms. Its cost grows with the square of the number
    /// of typed entries of one usage compartment (`a : T;`: the decision at an entry reads to the end of the compartment, a known property of the
    /// graphical grammar), so that the budget of a text would reject a compartment of about 1000 entries, which is flat and legitimate. With this
    /// allowance about 9000 entries `a : T [1] = 3;` in one compartment are read. The limit of one prediction stays.
    constexpr std::uint64_t DiagramLookaheadAllowance = 1000000000;

    /// A prediction that used more than this many units (more than the library needs, with a margin of 25%) leaves states in the prediction caches
    /// of the parser whose contexts are nested as deep as the look-ahead was long, which the runtime frees recursively; the caches of the language are
    /// emptied after such a parse (see cleanPredictionCaches()).
    constexpr size_t CleanupPredictionWork = 2000;

    /// Which limit a text exceeded.
    struct NestingTooDeep {
        enum Kind { Recursion, Tree, LookaheadDecision, LookaheadText } kind;
        int line;
        int column;
    };

    /// A stack size for a message.
    std::string stackText(size_t bytes) {
        return bytes >= (size_t(1) << 20) ? std::to_string(bytes >> 20) + " MB" : std::to_string(bytes >> 10) + " KB";
    }

    /// Every parse of this library holds the lock of its language shared; cleanPredictionCaches() takes it exclusively. The generated parsers
    /// (KerMLParser, SysMLv2Parser) share their prediction caches (DFA and contexts) between all instances in the process: a program that uses them
    /// directly, next to the workspace, must not parse while a workspace cleans the caches (it can only happen after a text that was rejected by a limit
    /// or needed an unusually long look-ahead); parse through Workspace or Parser::parse*, which take the lock.
    std::shared_mutex& predictionCacheLock(bool kerml) {
        static std::shared_mutex locks[2];
        return locks[kerml ? 0 : 1];
    }

    /**
     * Empties the prediction caches of a generated parser (the DFA and the cache of the contexts, which all parsers of a language share), on the
     * calling thread, which must be one with a large stack. Waits for the parses of the language that are running (they hold the lock shared): a parse that
     * wants to clean up waits as long as the longest parse that is running. (Whether parses that start meanwhile wait for the cleanup depends on the
     * lock of the platform: with a reader-preferring lock, as the one of glibc, they do not.) The caches are
     * built up again by the next texts, which costs the time that the first parse of a process needs.
     * Why: the look-ahead of the parser leaves states in the caches whose contexts are nested as deep as the longest look-ahead through a nested
     * text was long, and the runtime frees such a chain recursively, so that freeing it when the process ends overflowed the 8 MB stack of the
     * main thread; they also keep the memory of a rejected text (hundreds of MB) for as long as the process lives.
     */
    template <class ParserType>
    void cleanPredictionCaches(ParserType& parser, bool kerml) {
        std::unique_lock<std::shared_mutex> exclusive(predictionCacheLock(kerml));
        auto* simulator = parser.template getInterpreter<antlr4::atn::ParserATNSimulator>();
        simulator->clearDFA();
        ++PredictionCacheCleanups;
        // (the cache of the contexts holds the nested ones as well and has no way to be emptied: it is made anew)
        antlr4::atn::PredictionContextCache& contexts = simulator->getSharedContextCache();
        contexts.~PredictionContextCache();
        new (&contexts) antlr4::atn::PredictionContextCache();
    }

    /// The roles of the token types of a language for the look-ahead (see DeadlineTokenStream::LookaheadRole).
    struct LookaheadTokenTypes {
        std::vector<size_t> open, close;
        size_t ifType, elseType;
        std::vector<size_t> prefixOrBinary, prefix, operands;
    };
    std::vector<unsigned char> lookaheadRoles(const LookaheadTokenTypes& types) {
        std::vector<unsigned char> roles;
        const auto set = [&](size_t type, unsigned char role) {
            if (roles.size() <= type) roles.resize(type + 1, 0);
            roles[type] = role;
        };
        for (const size_t type : types.open) set(type, 1);
        for (const size_t type : types.close) set(type, 2);
        set(types.ifType, 3);
        set(types.elseType, 4);
        for (const size_t type : types.prefixOrBinary) set(type, 5);
        for (const size_t type : types.prefix) set(type, 6);
        for (const size_t type : types.operands) set(type, 7);
        return roles;
    }

    /**
     * A token stream that checks the deadline and the cancellation while the parser reads tokens (every prediction step reads them), so
     * that a parse that runs for too long can be abandoned by throwing DeadlineReached or CancelReached.
     * It also counts the tokens that the prediction of the parser reads ahead and throws NestingTooDeep if a prediction, or the parse as a whole,
     * reads more than the budget allows (see watchLookahead()).
     */
    class DeadlineTokenStream : public antlr4::CommonTokenStream {
    public:
        DeadlineTokenStream(antlr4::TokenSource* source, Interrupt interrupt)
            : antlr4::CommonTokenStream(source), Stop(std::move(interrupt)) {}

        /// What a token does to the nesting of the look-ahead (see LookaheadRole), by token type.
        enum LookaheadRole : unsigned char {
            None,
            Open,            // ( [ {
            Close,           // ) ] }
            If,              // if
            Else,            // else
            PrefixOrBinary,  // + -
            Prefix,          // not ~
            Operand          // a name, a number, a string, true, false, null
        };

        /// Reads all tokens (so that their number is known) and sets the budget of the look-ahead of the parse (see LookaheadWorkPerToken).
        /// @param roles the role of every token type of the language (index: the type; missing: no role)
        void watchLookahead(std::vector<unsigned char> roles) {
            fill();
            Roles = std::move(roles);
            Budget = std::uint64_t(LookaheadWorkPerToken) * size() + LookaheadWorkBase + Allowance;
            Watching = true;
        }
        /// Adds @p units to the budget of all predictions together (diagrams, see DiagramLookaheadAllowance); call before watchLookahead().
        void allowLookahead(std::uint64_t units) { Allowance = units; }
        std::uint64_t spentLookahead() const { return Spent; }
        size_t maxPredictionSeen() const { return MaxSeen; }
        std::uint64_t budget() const { return Budget; }

        // Only a look-ahead (k >= 1) and consume() throw. LT(-1) is called by Parser::exitRule from the destructor of a scope guard,
        // which must never throw (the exception would end the process).
        antlr4::Token* LT(ssize_t k) override {
            if (k >= 1) check();
            return antlr4::CommonTokenStream::LT(k);
        }
        size_t LA(ssize_t i) override {
            if (i >= 1) check();
            return antlr4::CommonTokenStream::LA(i);
        }
        void consume() override {
            check();
            if (Marks > 0) {
                // (a token read ahead counts once, and once more for every construct that is open at it: a bracket, an `if` whose `else` is not read
                // yet, a prefix operator whose operand is not read yet. The contexts that the prediction has to carry, and the work for each token
                // that it reads, grow with this nesting)
                const size_t type = antlr4::CommonTokenStream::LA(1);
                const unsigned char role = type < Roles.size() ? Roles[type] : static_cast<unsigned char>(None);
                switch (role) {
                    case LookaheadRole::Open: case LookaheadRole::If: ++Nested; break;
                    case LookaheadRole::Close: case LookaheadRole::Else: if (Nested > 0) --Nested; break;
                    case LookaheadRole::Prefix: ++Prefixes; break;
                    case LookaheadRole::PrefixOrBinary: if (!AfterOperand) ++Prefixes; break;
                    default: break;
                }
                AfterOperand = role == LookaheadRole::Operand || role == LookaheadRole::Close;
                if (AfterOperand) Prefixes = 0;
                const size_t work = 1 + Nested + Prefixes;
                Spent += work;
                InPrediction += work;
                if (InPrediction > MaxSeen) MaxSeen = InPrediction;
                if (Watching && (InPrediction > MaxPredictionWork || Spent > Budget)) throwTooFar();
            }
            antlr4::CommonTokenStream::consume();
        }
        // The prediction of the parser marks the stream where it starts to look ahead and releases the mark when it has decided (and
        // rewinds); consume() between the two is look-ahead.
        ssize_t mark() override {
            if (Marks++ == 0) {
                InPrediction = 0;
                Nested = 0;
                Prefixes = 0;
                AfterOperand = false;
            }
            return antlr4::CommonTokenStream::mark();
        }
        void release(ssize_t marker) override {
            if (Marks > 0) --Marks;
            antlr4::CommonTokenStream::release(marker);
        }

    private:
        void check() {
            if (Stop.active() && (++Calls & 0xFF) == 0) Stop.check();
        }
        [[noreturn]] void throwTooFar() {
            const antlr4::Token* start = antlr4::CommonTokenStream::LT(1);
            throw NestingTooDeep{InPrediction > MaxPredictionWork ? NestingTooDeep::LookaheadDecision : NestingTooDeep::LookaheadText, start != nullptr ? static_cast<int>(start->getLine()) : -1,
                                 start != nullptr ? static_cast<int>(start->getCharPositionInLine()) : -1};
        }
        Interrupt Stop;
        size_t Calls = 0;
        bool Watching = false;
        size_t Marks = 0;
        size_t InPrediction = 0;
        std::uint64_t Spent = 0;
        std::uint64_t Budget = 0;
        size_t MaxSeen = 0;
        std::uint64_t Allowance = 0;
        size_t Nested = 0;
        size_t Prefixes = 0;
        bool AfterOperand = false;
        std::vector<unsigned char> Roles;
    };

    /// Returns where the parse tree is nested deeper than @p limit (the number of nodes on a path from the root to a leaf), if it is. Measured without
    /// recursion: the tree can be as deep as the text is long. The left recursive rules (`1 + 1 + 1`) nest their operands in the tree without a rule of
    /// the parser being entered for each of them, which NestingGuard therefore cannot see. @p extra(node) is the nesting that the model gets from a
    /// node although the tree is flat there (the elements of a sequence `(a, b, c)` are one list in the tree and `,`(a, `,`(b, c)) in the model: as
    /// deep as the list is long); everything below the node is that much deeper.
    template <class Extra>
    std::optional<NestingTooDeep> findTooDeepNode(antlr4::tree::ParseTree* root, size_t limit, Extra&& extra) {
        std::vector<std::pair<antlr4::tree::ParseTree*, size_t>> stack;
        if (root != nullptr) stack.emplace_back(root, 1);
        while (!stack.empty()) {
            const auto [node, depth] = stack.back();
            stack.pop_back();
            if (depth > limit) {
                // (the position of the rule, or of the rule that holds the token, if the node is a token)
                const auto* rule = dynamic_cast<antlr4::ParserRuleContext*>(node);
                if (rule == nullptr) rule = dynamic_cast<antlr4::ParserRuleContext*>(node->parent);
                const antlr4::Token* start = rule != nullptr ? rule->getStart() : nullptr;
                return NestingTooDeep{NestingTooDeep::Tree, start != nullptr ? static_cast<int>(start->getLine()) : -1,
                                      start != nullptr ? static_cast<int>(start->getCharPositionInLine()) : -1};
            }
            if (node->children.empty()) continue;
            const size_t below = depth + 1 + extra(node);
            for (auto* child : node->children) stack.emplace_back(child, below);
        }
        return std::nullopt;
    }

    /**
     * A parse listener that follows the nesting of the rules the parser is in and throws NestingTooDeep when it exceeds @c Limit. Added to the
     * parser before the text is parsed, so that the parser stops long before it uses up its stack, and before it gets slow (every level of
     * parentheses is looked ahead through by the prediction of the levels in it). It counts the recursion of the parser, which is what costs
     * stack while the text is parsed; the left recursive rules (`1 + 1 + 1`) nest in the tree without a recursion and are measured afterwards.
     */
    class NestingGuard : public antlr4::tree::ParseTreeListener {
    public:
        explicit NestingGuard(size_t limit) : Limit(limit) {}

        void enterEveryRule(antlr4::ParserRuleContext* context) override {
            // (the start rule has no parent: a second parse of the text, after an SLL failure, starts at depth 1 again)
            Depth = context->parent == nullptr ? 1 : Depth + 1;
            if (Depth > Limit) {
                const antlr4::Token* start = context->getStart();
                throw NestingTooDeep{NestingTooDeep::Recursion, start != nullptr ? static_cast<int>(start->getLine()) : -1,
                                     start != nullptr ? static_cast<int>(start->getCharPositionInLine()) : -1};
            }
        }
        void exitEveryRule(antlr4::ParserRuleContext*) override {
            if (Depth > 0) --Depth;
        }
        void visitTerminal(antlr4::tree::TerminalNode*) override {}
        void visitErrorNode(antlr4::tree::ErrorNode*) override {}

    private:
        size_t Limit;
        size_t Depth = 0;
    };

    /**
     * Two-stage parse (the standard ANTLR 4 pattern). Stage one runs the parser in SLL prediction mode with the
     * BailErrorStrategy and without error listeners: it is considerably faster than full LL prediction, and for every
     * input it accepts it yields the same parse tree as full LL. If it hits a syntax error, or an SLL conflict
     * that only full-context prediction can resolve, it throws a ParseCancellationException. Stage two then rewinds
     * the token stream, resets the parser and parses again in LL mode with the DefaultErrorStrategy and the given
     * error listener, so that syntax errors are reported and recovered from exactly as in a single LL pass. Lexer
     * errors are reported by the lexer's own listeners while the tokens are fetched, once, in either stage.
     */
    template <class ParserType, class StartContext>
    StartContext* parseTwoStage(ParserType& parser, antlr4::CommonTokenStream& tokens,
                                antlr4::ANTLRErrorListener& errorListener, StartContext* (ParserType::*startRule)()) {
        auto* simulator = parser.template getInterpreter<antlr4::atn::ParserATNSimulator>();
        parser.removeErrorListeners();
        parser.setErrorHandler(std::make_shared<antlr4::BailErrorStrategy>());
        simulator->setPredictionMode(antlr4::atn::PredictionMode::SLL);
        try {
            return (parser.*startRule)();
        } catch (const antlr4::ParseCancellationException&) {
            tokens.seek(0);
            parser.reset();
            parser.setErrorHandler(std::make_shared<antlr4::DefaultErrorStrategy>());
            simulator->setPredictionMode(antlr4::atn::PredictionMode::LL);
            parser.addErrorListener(&errorListener);
            return (parser.*startRule)();
        }
    }

    /// The nesting that the parse running now may have: it depends on the stack that the parse runs on.
    NestingLimits nestingLimits() { return nestingLimitsFor(ParseStackBytes); }

    /// The message of the error of a text that exceeds a limit (see nestingLimitsFor() and LookaheadWorkPerToken).
    std::string tooDeepMessage(const NestingTooDeep& where) {
        std::string message;
        switch (where.kind) {
            case NestingTooDeep::Recursion:
                message = "nesting too deep: the parser needs more than " + std::to_string(nestingLimits().recursion) +
                          " levels of recursion (about 3 per parenthesis, 6 per package, 1 per unary operator or `if`; the limit for a stack of " +
                          stackText(ParseStackBytes) + "); the text is not read";
                break;
            case NestingTooDeep::Tree:
                message = "text too large for the stack: its parse tree is deeper than " + std::to_string(nestingLimits().tree) +
                          " levels (a chain or sequence of about that many terms, or nested expressions; the limit for a stack of " +
                          stackText(ParseStackBytes) + "); the text is not read";
                break;
            case NestingTooDeep::LookaheadDecision:
                message = "look-ahead budget exceeded: one decision of the parser needs more than " + std::to_string(MaxPredictionWork) +
                          " units of look-ahead work (a token read ahead counts 1, plus 1 for every open bracket, `if` or prefix operator); the text is not read";
                break;
            case NestingTooDeep::LookaheadText:
                message = "look-ahead budget exceeded: the text needs more than " + std::to_string(LookaheadWorkPerToken) +
                          " units of look-ahead work per token plus " + std::to_string(LookaheadWorkBase) +
                          " (a token read ahead counts 1, plus 1 for every open bracket, `if` or prefix operator); the text is not read";
                break;
        }
        return message;
    }

    /// Parses with the guards of the nesting and of the look-ahead; returns the tree, or the limit that the text exceeds in @p tooDeep. The
    /// prediction caches of the language are emptied afterwards if the text was rejected, or needed an unusually long look-ahead, or the parse
    /// was abandoned (deadline, cancellation).
    template <class ParserType, class StartContext>
    StartContext* parseGuarded(bool kerml, ParserType& parser, DeadlineTokenStream& tokens, antlr4::ANTLRErrorListener& errors,
                                      StartContext* (ParserType::*start)(), const LookaheadTokenTypes& types,
                                      const std::function<size_t(antlr4::tree::ParseTree*)>& sequenceLength, std::optional<NestingTooDeep>& tooDeep) {
        const NestingLimits limits = nestingLimits();
        NestingGuard guard(limits.recursion);
        parser.addParseListener(&guard);
        StartContext* tree = nullptr;
        bool clean = false;
        {
            std::shared_lock<std::shared_mutex> parsing(predictionCacheLock(kerml));
            try {
                tokens.watchLookahead(lookaheadRoles(types));
                tree = parseTwoStage(parser, tokens, errors, start);
                tooDeep = findTooDeepNode(tree, limits.tree, sequenceLength);
            } catch (const NestingTooDeep& where) {
                tooDeep = where;
            } catch (...) {
                // (deadline, cancellation, ...: the look-ahead that was done so far stays in the caches, which is only worth emptying them if it
                // was an unusual one: a service with tight deadlines must not clear them for every text that it abandons)
                const bool unusual = tokens.maxPredictionSeen() > CleanupPredictionWork;
                parser.removeParseListener(&guard);
                if (unusual) {
                    parsing.unlock();
                    cleanPredictionCaches(parser, kerml);
                }
                throw;
            }
            clean = tooDeep.has_value() || tokens.maxPredictionSeen() > CleanupPredictionWork;
        }
        parser.removeParseListener(&guard);
        if (clean) cleanPredictionCaches(parser, kerml);
        return tree;
    }

    /// ANTLR messages can contain the whole list of expected tokens; they are cut to this many bytes (at a character boundary).
    constexpr size_t MaxMessageLength = 200;

    std::string shortened(const std::string& message) {
        if (message.size() <= MaxMessageLength) return message;
        size_t end = MaxMessageLength;
        while (end > 0 && (static_cast<unsigned char>(message[end]) & 0xC0) == 0x80) --end;  // do not split a UTF-8 sequence
        return message.substr(0, end) + "...";
    }

    // ---- diagrams (.sysmlg) ------------------------------------------------------------------------------------------------------

    /// SysMLv2::Files::detail::setGraphicalPhaseHookForTesting(); empty outside of tests.
    std::function<void(const char*)> GraphicalPhaseHook;
    /// DiagramLookaheadAllowance, or what SysMLv2::Files::detail::setDiagramLookaheadAllowanceForTesting() set.
    std::atomic<std::uint64_t> DiagramAllowance{DiagramLookaheadAllowance};

    /// The end of one phase of reading a diagram: a stop that was requested during it is honoured before the next one starts.
    void graphicalPhaseDone(const char* phase, const Interrupt& stop) {
        if (GraphicalPhaseHook) GraphicalPhaseHook(phase);
        stop.check();
    }

    /// The size the text of a diagram of @p diagramBytes may have (see Workspace.h).
    size_t maximumLoweredSize(size_t diagramBytes) {
        using SysMLv2::Files::GraphicalTextExpansion;
        using SysMLv2::Files::GraphicalTextMinimum;
        if (diagramBytes > std::numeric_limits<size_t>::max() / GraphicalTextExpansion) return std::numeric_limits<size_t>::max();
        return std::max(diagramBytes * GraphicalTextExpansion, GraphicalTextMinimum);
    }

    /// readDiagram() with the guards of the textual parsers, on the calling thread (which must be the one of runOnLargeStack(): the graph is
    /// built recursively, and the limits of the nesting follow the stack). The graphical parser has its own prediction caches; they are used
    /// under the lock of SysML. Throws DeadlineReached and CancelReached.
    SysMLv2::Files::Graphical::DiagramReadResult readGraphical(const std::string& text, const Interrupt& stop) {
        namespace Graphical = SysMLv2::Files::Graphical;
        using P = ::SysMLv2GraphicalParser;
        const auto parse = [&stop](::SysMLv2GraphicalLexer& lexer, antlr4::ANTLRErrorListener& errors,
                                   const std::function<void(P::Diagram_fileContext&)>& use) -> std::optional<Graphical::Diagnostic> {
            DeadlineTokenStream tokens(&lexer, stop);
            const std::uint64_t allowance = DiagramAllowance.load();
            tokens.allowLookahead(allowance);
            P parser(&tokens);
            std::optional<NestingTooDeep> tooDeep;
            P::Diagram_fileContext* tree = parseGuarded(false, parser, tokens, errors, &P::diagram_file,
                LookaheadTokenTypes{{P::SYMBOL_ROUND_BRACKET_OPEN, P::SYMBOL_CURLY_BRACKET_OPEN, P::SYMBOL_SQUARE_BRACKET_OPEN},
                                    {P::SYMBOL_ROUND_BRACKET_CLOSE, P::SYMBOL_CURLY_BRACKET_CLOSE, P::SYMBOL_SQUARE_BRACKET_CLOSE}, P::KEYWORD_IF, P::KEYWORD_ELSE,
                                    {P::SYMBOL_PLUS, P::SYMBOL_MINUS}, {P::KEYWORD_NOT, P::SYMBOL_CONJUGATES},
                                    {P::NAME, P::DECIMAL_VALUE, P::EXPONENTIAL_VALUE, P::STRING_VALUE, P::KEYWORD_TRUE, P::KEYWORD_FALSE, P::KEYWORD_NULL}},
                [](antlr4::tree::ParseTree* node) -> size_t {
                    auto* list = dynamic_cast<P::Sequence_expression_listContext*>(node);
                    return list != nullptr ? list->owned_expression_member().size() : 0;
                }, tooDeep);
            if (tooDeep) {
                std::string message = tooDeep->kind != NestingTooDeep::LookaheadText ? tooDeepMessage(*tooDeep) :
                    "look-ahead budget exceeded: the diagram needs more than " + std::to_string(LookaheadWorkPerToken) +
                    " units of look-ahead work per token plus " + std::to_string(LookaheadWorkBase) + " plus " + std::to_string(allowance) +
                    " for a diagram (its parser needs work that grows with the square of the number of typed entries of one usage compartment); "
                    "the text is not read";
                return Graphical::Diagnostic{Graphical::DiagnosticCode::LimitExceeded, std::move(message),
                                             static_cast<size_t>(std::max(tooDeep->line, 1)), static_cast<size_t>(std::max(tooDeep->column, 0))};
            }
            graphicalPhaseDone("parse", stop);
            use(*tree);
            return std::nullopt;
        };
        return Graphical::Detail::readDiagramWith(text, parse, [&stop](const char* phase) { graphicalPhaseDone(phase, stop); });
    }

    /// Runs @p function on a thread with a large stack; what it throws is rethrown on the calling thread.
    void runGraphical(const std::function<void()>& function) {
        std::exception_ptr failure;
        runOnLargeStack([&] {
            try {
                function();
            } catch (...) {
                failure = std::current_exception();
            }
        });
        if (failure) std::rethrow_exception(failure);
    }

    bool endsWith(const std::string& text, const std::string& suffix) {
        return text.size() >= suffix.size() && text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
    }

    /// The language a source is written in, judged by its name: ".kerml" is KerML, ".kermlx", ".sysmlx" and ".xmi" are XMI files, the rest SysML v2.
    SysMLv2::Files::SourceLanguage languageOf(const std::string& name) {
        using SysMLv2::Files::SourceLanguage;
        if (endsWith(name, ".kerml")) return SourceLanguage::KerML;
        if (endsWith(name, ".sysmlg")) return SourceLanguage::SysMLGraphical;
        if (endsWith(name, ".kermlx") || endsWith(name, ".sysmlx") || endsWith(name, ".xmi")) return SourceLanguage::Xmi;
        return SourceLanguage::SysML;
    }

    /// A path as UTF-8 (the paths between the workspace and the XMI writer are UTF-8, whatever the narrow encoding of the system is); with
    /// "/" as separator if @p generic.
    std::string utf8(const std::filesystem::path& path, bool generic = false) {
        const auto text = generic ? path.generic_u8string() : path.u8string();
        return std::string(text.begin(), text.end());
    }

    /// The lower case of a code point, independent of the locale of the program (std::towlower follows the global C locale, which would make
    /// the keys and the layout of an export depend on it): a fixed simple case folding of ASCII, Latin-1 Supplement, Latin Extended-A, Greek and
    /// Cyrillic letters; everything else is kept.
    char32_t foldedCode(char32_t c) {
        if (c < 0x80) return c >= U'A' && c <= U'Z' ? c + 0x20 : c;
        if (c >= 0xC0 && c <= 0xDE) return c == 0xD7 ? c : c + 0x20;                       // Latin-1 Supplement
        if (c >= 0x100 && c <= 0x17F) {                                                      // Latin Extended-A
            if (c == 0x130 || c == 0x131 || c == 0x138 || c == 0x149 || c == 0x17F) return c;
            if (c == 0x178) return 0xFF;
            if ((c >= 0x139 && c <= 0x148) || (c >= 0x179 && c <= 0x17E)) return (c & 1) != 0 ? c + 1 : c;   // (upper case at odd code points)
            return (c & 1) == 0 ? c + 1 : c;                                                 // (upper case at even code points)
        }
        if (c >= 0x391 && c <= 0x3A9 && c != 0x3A2) return c + 0x20;                         // Greek capitals
        if (c >= 0x410 && c <= 0x42F) return c + 0x20;                                       // Cyrillic
        if (c >= 0x400 && c <= 0x40F) return c + 0x50;
        return c;
    }

#ifdef _WIN32
    /// The upper case of a UTF-8 text the way the file systems of Windows compare names: NTFS (and ReFS) look names up through an upper case
    /// table of the system, which is the simple (one code point to one code point) upper casing of the Unicode data that the system itself
    /// uses. LCMapStringEx with LCMAP_UPPERCASE and the invariant locale is that mapping, independent of the locale of the program and of
    /// the user (no LCMAP_LINGUISTIC_CASING, which would add language specific rules the file system does not know). CompareStringOrdinal
    /// (ignoring the case) compares by the same table but yields no key to put into a hash table, hence this function. The result is the
    /// UTF-16 text as bytes, usable as a key only; nullopt if the system cannot convert the text (the table of foldedCode() is used then).
    std::optional<std::string> upperCaseByTheSystem(const std::u8string& raw) {
        if (raw.empty()) return std::string();
        const char* bytes = reinterpret_cast<const char*>(raw.data());
        const int length = MultiByteToWideChar(CP_UTF8, 0, bytes, static_cast<int>(raw.size()), nullptr, 0);
        if (length <= 0) return std::nullopt;
        std::wstring wide(static_cast<size_t>(length), L'\0');
        if (MultiByteToWideChar(CP_UTF8, 0, bytes, static_cast<int>(raw.size()), wide.data(), length) != length) return std::nullopt;
        std::wstring upper(static_cast<size_t>(length), L'\0');
        if (LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_UPPERCASE, wide.c_str(), length, upper.data(), length, nullptr, nullptr, 0) != length) {
            return std::nullopt;
        }
        return std::string(reinterpret_cast<const char*>(upper.data()), upper.size() * sizeof(wchar_t));
    }
#endif

    /// The text two paths are compared by when they must not be written to the same file: the case is ignored (the file systems of Windows
    /// do not tell "A.sysmlx" from "a.sysmlx"; elsewhere a clash of the names of the files is just as confusing, and the file systems of
    /// macOS are insensitive as well; where the file system is sensitive, the warning that comes of it is a false alarm at worst).
    /// On Windows the case is folded by the system (upperCaseByTheSystem()), so that exactly the names the file system takes for one
    /// collide; elsewhere, and if the system fails, by the fixed table of foldedCode().
    std::string foldedKey(const std::filesystem::path& path) {
        std::u32string text;
        const std::u8string raw = path.generic_u8string();
#ifdef _WIN32
        if (auto upper = upperCaseByTheSystem(raw)) return *upper;
#endif
        // (UTF-8 to code points, then lower case, see foldedCode())
        for (size_t i = 0; i < raw.size();) {
            const unsigned char lead = static_cast<unsigned char>(raw[i]);
            size_t length = lead < 0x80 ? 1 : (lead >> 5) == 0x6 ? 2 : (lead >> 4) == 0xE ? 3 : (lead >> 3) == 0x1E ? 4 : 1;
            if (i + length > raw.size()) length = 1;
            char32_t code = length == 1 ? lead : (length == 2 ? lead & 0x1F : length == 3 ? lead & 0x0F : lead & 0x07);
            for (size_t k = 1; k < length; ++k) code = (code << 6) | (static_cast<unsigned char>(raw[i + k]) & 0x3F);
            i += length;
            text.push_back(foldedCode(code));
        }
        return std::string(reinterpret_cast<const char*>(text.data()), text.size() * sizeof(char32_t));
    }
}

namespace SysMLv2::Files {

    struct Workspace::Impl {
        struct Source {
            std::string name;
            /// The directory the source was loaded from (loadLibrary()); empty if it was added on its own. The name based file key of an
            /// export starts from it when the source is not below the export root.
            std::string loadRoot;
            SourceLanguage language = SourceLanguage::SysML;
            int level = 0;
            std::vector<std::shared_ptr<KerML::Entities::Element>> elements;
            std::vector<std::shared_ptr<ParserError>> errors;
            ResolutionData data;
            std::vector<std::shared_ptr<KerML::Entities::Element>> topLevel;
            std::shared_ptr<KerML::Entities::Namespace> root;
            /// Diagram sources: the SysML text the diagram was translated into (empty only if the diagram itself could not be read, validated or translated).
            std::string loweredText;
            /// XMI sources: the document (ids, references) and the specializations it contributes to the name resolution as
            /// references that are resolved already (rebuilt by every resolve()).
            std::shared_ptr<XmiDocument> xmi;
            std::vector<PendingReference> xmiGeneralizations;
            /// XMI sources: whether resolve() linked the document, and the value of Impl::xmiEpoch at that time.
            bool xmiLinked = false;
            size_t xmiLinkedEpoch = 0;

            /// KerML and SysML sources: the elements that got the ids of the model libraries (see assignLibraryIds()). The ids of a library do not
            /// change when they are exported.
            std::unordered_set<KerML::Entities::Element*> libraryIds;

            /// An invocation of `elements` (bindFunctions()). The pointers do not own: `elements` does, and it does not change after the
            /// source is built; dispose() clears the list with it, and listInvocations() lists again if the count of the elements differs.
            struct Invocation {
                KerML::Entities::InvocationExpression* invocation = nullptr;
                KerML::Entities::OperatorExpression* operatorExpression = nullptr;   // (the same object, if it is one)
            };
            std::vector<Invocation> invocations;
            size_t invocationsOf = static_cast<size_t>(-1);   // (the number of elements the list was made for)

            void listInvocations() {
                if (invocationsOf == elements.size()) return;
                invocations.clear();
                for (const auto& element : elements) {
                    auto* invocation = dynamic_cast<KerML::Entities::InvocationExpression*>(element.get());
                    if (invocation == nullptr) continue;
                    invocations.push_back({invocation, dynamic_cast<KerML::Entities::OperatorExpression*>(invocation)});
                }
                invocationsOf = elements.size();
            }
        };

        std::vector<std::shared_ptr<Source>> sources;
        /// The ids of the elements of all XMI sources.
        XmiIndex xmiIndex;
        /// Counts the changes of xmiIndex (an XMI source added, replaced or removed): what a document can link to changed.
        size_t xmiEpoch = 0;
        std::optional<std::chrono::steady_clock::time_point> deadline;
        /// The flag that cancels the calls (Workspace::setCancellation()); may be null.
        std::shared_ptr<const std::atomic<bool>> cancel;
        std::vector<UnresolvedReferenceInfo> unresolved;
        std::vector<UnresolvedReferenceInfo> notAttempted;
        std::unique_ptr<Detail::Resolver> resolver;
        /// The number of the sources (from the first) that the resolver has indexed; the sources after them were added since.
        size_t indexedSources = 0;
        size_t resolvedCount = 0;
        /// The sources that replaceSource() exchanged since the resolver indexed them (only while there is a resolver).
        std::set<size_t> replaced;

        /// What stops the calls now: the deadline and the cancellation.
        Interrupt interrupt() const { return Interrupt{deadline, cancel}; }

        /// Whether the sources changed since the ids of the model libraries were assigned last (a source was added or replaced, the levels or the index
        /// changed): the names that the redefinitions give, and so the ids, can have changed, and resolve() assigns them again.
        bool libraryIdsStale = false;
        /// The base of the URLs of the ids of the packages of the libraries that are not standard (setLibraryVendorBase()), normalised.
        std::string libraryVendorBase = KerML::Entities::normalizeLibraryVendorBase(std::string());

        /// Adds a finished source: at the end of the sources, and its ids to the XMI index.
        void appendSource(std::shared_ptr<Source> source) {
            libraryIdsStale = true;
            sources.push_back(std::move(source));
            if (sources.back()->xmi) {
                xmiIndex.add(*sources.back()->xmi);
                ++xmiEpoch;
            }
            // (the resolver stays: resolve() and find() add the new source to it)
        }

        /// Throws the index away: the next resolve() or find() builds it again over all sources.
        void resetResolver() {
            libraryIdsStale = true;
            resolver.reset();
            indexedSources = 0;
            replaced.clear();
        }

        /// Brings the resolver up to date with the sources: an existing resolver takes the sources that replaceSource() exchanged out and
        /// indexes their new versions (if Resolver::canReplace() allows it), and gets the sources that it has not indexed yet (if their
        /// levels allow it, see Resolver::canAdd()); in every other case a new resolver is built over all sources.
        Detail::Resolver& updatedResolver() {
            bool incremental = resolver && indexedSources <= sources.size() && resolver->sourceCount() == indexedSources;
            std::map<size_t, Detail::SourceInput> exchanged;
            if (incremental) {
                std::map<size_t, int> levels;
                for (const size_t index : replaced) {
                    if (index >= indexedSources) continue;   // (indexed below, like every source added since)
                    if (index >= sources.size() || sources[index]->xmi) {
                        incremental = false;
                        break;
                    }
                    exchanged[index] = {&sources[index]->elements, &sources[index]->data, sources[index]->level};
                    levels[index] = sources[index]->level;
                }
                if (incremental && !levels.empty() && !resolver->canReplace(levels)) incremental = false;
            }
            if (incremental) {
                if (!exchanged.empty()) resolver->replaceSources(exchanged);
                incremental = std::all_of(sources.begin() + static_cast<std::ptrdiff_t>(indexedSources), sources.end(),
                                          [this](const std::shared_ptr<Source>& source) { return resolver->canAdd(source->level); });
            }
            std::vector<Detail::SourceInput> inputs;
            for (size_t index = incremental ? indexedSources : 0; index < sources.size(); ++index) {
                inputs.push_back({&sources[index]->elements, &sources[index]->data, sources[index]->level});
            }
            if (!incremental) {
                resolver = std::make_unique<Detail::Resolver>(std::move(inputs));
            } else if (!inputs.empty()) {
                resolver->addSources(std::move(inputs));
            }
            indexedSources = sources.size();
            replaced.clear();
            return *resolver;
        }

        // `import P::B;` where B is an alias that P declares imports the membership of the alias, not the one that owns the element that B stands
        // for. The resolver only gives an import the element, so that the alias is looked for among the recorded ones: the alias of the last
        // segment that is declared in the namespace of the qualification and stands for the imported element.
        // Known limits (the resolver would have to hand out the membership it went through): an alias reached through a re-export or inherited,
        // an unqualified `import B;`, and a package name that two sources declare keep the owning membership of the element.
        void bindImportedAliases(const Detail::Resolver& index) {
            // (by name and then by the namespace that declares the alias: an import looks at the aliases of its qualification only)
            std::unordered_map<std::string, std::unordered_multimap<const KerML::Entities::Element*, const AliasRecord*>> aliases;
            for (const auto& source : sources) {
                for (const auto& alias : source->data.aliases) {
                    if (!alias->membership || !alias->resolvedTarget) continue;
                    if (!alias->name.empty()) aliases[alias->name].emplace(alias->owner.get(), alias.get());
                    if (!alias->shortName.empty()) aliases[alias->shortName].emplace(alias->owner.get(), alias.get());
                }
            }
            if (aliases.empty()) return;
            for (const auto& source : sources) {
                if (source->xmi) continue;   // (an XMI file names the imported membership itself)
                for (const auto& record : source->data.imports) {
                    const auto import = std::dynamic_pointer_cast<KerML::Entities::MembershipImport>(record->element);
                    if (!import || !record->resolvedTarget) continue;
                    // The "::" in front of the last segment; a "::" in a quoted name does not separate.
                    const std::string& written = record->target;
                    std::size_t separator = std::string::npos;
                    bool quoted = false;
                    for (std::size_t i = 0; i + 1 < written.size(); ++i) {
                        if (quoted && written[i] == '\\') ++i;
                        else if (written[i] == '\'') quoted = !quoted;
                        else if (!quoted && written[i] == ':' && written[i + 1] == ':') separator = i++;
                    }
                    if (separator == std::string::npos) continue;
                    const auto named = aliases.find(KerML::Names::unescapeName(written.substr(separator + 2)));
                    if (named == aliases.end()) continue;
                    const auto qualification = index.find(written.substr(0, separator), record->owner, ReferenceKind::Namespace);
                    if (!qualification) continue;
                    const auto [first, last] = named->second.equal_range(qualification.get());
                    for (auto alias = first; alias != last; ++alias) {
                        if (alias->second->resolvedTarget == record->resolvedTarget) import->setImportedMembership(alias->second->membership);
                    }
                }
            }
        }

        /**
         * Binds the invocations of the text sources to their functions (KerML: the function of an OperatorExpression is the library
         * function named like its operator; the function of any other invocation is its instantiated type if that is a Function).
         * Done for every invocation by every resolve(), so that the binding follows the library (replaced, removed, not loaded: unbound)
         * and holds nothing that the model no longer contains. The library functions found are only kept for the duration of the call.
         * An operator that has no function name (`->`) keeps the type it names; XMI sources are not touched (they carry their own values).
         *  - If resolve() throws (deadline, cancellation) before this pass, the bindings stay as they were until the next resolve() that returns.
         *  - An invocation whose instantiated type is a feature (a CalculationUsage, an Expression, ...) keeps `function` unset on purpose
         *    for now. TODO (evaluator steps): decide how such an invocation reaches the function of its type.
         * The invocations of a source are listed once (Source::invocations) so that the pass does not look at every element of the model.
         */
        void bindFunctions(const Detail::Resolver& index) {
            // (per operator name: whether the table knows it, and the function of the library, null if it is not loaded)
            struct Bound {
                bool known = false;
                std::shared_ptr<KerML::Entities::Function> function;
            };
            std::unordered_map<std::string, Bound> libraryFunctions;
            for (const auto& source : sources) {
                if (source->xmi) continue;
                source->listInvocations();
                for (const auto& entry : source->invocations) {
                    KerML::Entities::InvocationExpression& invocation = *entry.invocation;
                    const Bound* bound = nullptr;
                    if (entry.operatorExpression != nullptr) {
                        const std::string& operatorName = entry.operatorExpression->operatorName();
                        auto found = libraryFunctions.find(operatorName);
                        if (found == libraryFunctions.end()) {
                            Bound value;
                            if (const char* qualifiedName = KerML::operatorFunctionName(operatorName)) {
                                value.known = true;
                                value.function = std::dynamic_pointer_cast<KerML::Entities::Function>(index.findLibraryElement(qualifiedName));
                            }
                            found = libraryFunctions.emplace(operatorName, std::move(value)).first;
                        }
                        if (found->second.known) bound = &found->second;
                    }
                    if (bound != nullptr) {
                        // (null: the library is not loaded, or the binding of an earlier resolve() is stale)
                        if (invocation.instantiatedType() != bound->function) invocation.setInstantiatedType(bound->function);
                        if (invocation.function() != bound->function) invocation.setFunction(bound->function);
                    } else {
                        // The function an expression names itself (`f(x)`, `x->f()`): known once the name is resolved. Null if the type
                        // is not a Function (any more), so that a function of an earlier resolve() does not stay behind.
                        const auto named = std::dynamic_pointer_cast<KerML::Entities::Function>(invocation.instantiatedType());
                        if (invocation.function() != named) invocation.setFunction(named);
                    }
                }
            }
        }

        /// Which source holds an element. Built for one write and discarded with it: the model may change (resolve(), edits of the
        /// elements, replaceSource()) between two writes, so nothing of it is kept in the workspace.
        struct Lookup {
            /// The source of every element of every source: what the source lists and everything the model owns below it.
            std::unordered_map<const KerML::Entities::Element*, size_t> owner;
            /// The same for the elements that a source lists itself (elements() and the root namespace), without what the model owns on top.
            std::unordered_map<const KerML::Entities::Element*, size_t> listed;
            size_t sourceCount = 0;

            /// The index of the source that holds @p element, or the number of sources.
            size_t sourceOf(const KerML::Entities::Element& element) const {
                const auto found = owner.find(&element);
                return found == owner.end() ? sourceCount : found->second;
            }

            /// True if @p element is one of the elements the source @p index lists itself (not something the classes of the model created).
            bool listedBy(size_t index, const KerML::Entities::Element& element) const {
                const auto found = listed.find(&element);
                return found != listed.end() && found->second == index;
            }
        };

        Lookup buildLookup() const {
            Lookup lookup;
            lookup.sourceCount = sources.size();
            for (size_t index = 0; index < sources.size(); ++index) {
                std::vector<std::shared_ptr<KerML::Entities::Element>> pending;
                const auto add = [&](const std::shared_ptr<KerML::Entities::Element>& candidate) {
                    if (candidate) lookup.listed.emplace(candidate.get(), index);
                    if (candidate && lookup.owner.emplace(candidate.get(), index).second) pending.push_back(candidate);
                };
                for (const auto& candidate : sources[index]->elements) add(candidate);
                add(sources[index]->root);
                add(sources[index]->data.root);
                // (the elements below the root that the list of the source does not name, such as the memberships of a text)
                const auto addOwned = [&](const std::shared_ptr<KerML::Entities::Element>& candidate) {
                    if (candidate && lookup.owner.emplace(candidate.get(), index).second) pending.push_back(candidate);
                };
                for (size_t next = 0; next < pending.size(); ++next) {
                    for (const auto& child : pending[next]->ownedElements()) addOwned(child);
                }
            }
            return lookup;
        }

        /// The name of the XMI file a source is written to: ".sysml" becomes ".sysmlx", ".kerml" ".kermlx"; XMI sources keep their name.
        static std::string xmiName(const std::string& name, SourceLanguage language) {
            if (language == SourceLanguage::Xmi) return name;
            const bool kerml = language == SourceLanguage::KerML;
            if (endsWith(name, kerml ? ".kerml" : ".sysml")) return name + "x";
            return name + (kerml ? ".kermlx" : ".sysmlx");
        }

        /// Where the sources are written, and what identifies them in the ids.
        struct Layout {
            /// The file of every source.
            std::vector<std::filesystem::path> files;
            /// The path of every file relative to the export root, with "/" as separator (UTF-8): the identity of the file in the name based ids.
            std::vector<std::string> keys;
            /// Sources that were given another file name because they would have overwritten another file.
            struct Note {
                size_t source = 0;
                /// The name of the source, the file key it would have had and the one it got.
                std::string name;
                std::string wanted;
                std::string got;
                /// Why the keys are the same (the end of the sentence, in brackets).
                std::string reason;
            };
            std::vector<Note> notes;
            /// Things about a source that the caller should know and that are no collision (a key that had to be replaced, a comparison that
            /// depends on the working directory).
            struct Remark {
                size_t source = 0;
                std::string text;
            };
            std::vector<Remark> remarks;
            /// A source whose name and a root (the export root or its load root) are not both relative or both absolute.
            struct Mixed {
                size_t source = 0;
                std::string name;
                std::string root;
                bool exportRoot = false;
            };
            std::vector<Mixed> mixed;

            /// One WARNING text per distinct (root, kind) pair of the sources for which @p include is true: the number of the sources and a few
            /// of their names, in the order of the first source of each pair.
            std::vector<std::string> mixedTexts(const std::function<bool(size_t)>& include) const {
                struct Group {
                    std::string root;
                    bool exportRoot = false;
                    size_t count = 0;
                    std::vector<std::string> examples;
                };
                std::vector<Mixed> sorted = mixed;
                std::stable_sort(sorted.begin(), sorted.end(), [](const Mixed& a, const Mixed& b) { return a.source < b.source; });
                std::vector<Group> groups;
                for (const auto& entry : sorted) {
                    if (include && !include(entry.source)) continue;
                    auto found = std::find_if(groups.begin(), groups.end(), [&](const Group& group) {
                        return group.root == entry.root && group.exportRoot == entry.exportRoot;
                    });
                    if (found == groups.end()) {
                        groups.push_back(Group{entry.root, entry.exportRoot, 0, {}});
                        found = groups.end() - 1;
                    }
                    ++found->count;
                    if (found->examples.size() < 3) found->examples.push_back(entry.name);
                }
                std::vector<std::string> texts;
                for (const auto& group : groups) {
                    std::string names;
                    for (const auto& example : group.examples) names += (names.empty() ? "'" : ", '") + example + "'";
                    std::string who;
                    if (group.count == 1) {
                        who = "the source " + names;
                    } else {
                        who = std::to_string(group.count) + " sources (" + (group.count > group.examples.size() ? "for example " : "") + names + ")";
                    }
                    texts.push_back(who + " and the " + (group.exportRoot ? "export root" : "load root") + " '" + group.root +
                                    "' are not both relative or both absolute; they were compared as absolute paths against the current working "
                                    "directory, so the file key of the source depends on it (give both as absolute paths, or both relative to the "
                                    "same directory)");
                }
                return texts;
            }
        };

        /// The path of @p name relative to @p root, if @p name is a file below @p root (the components are compared without regard to the case
        /// on Windows); nullopt otherwise, or if the relative path would start with ".." (it would leave the directory it is meant for).
        /// Both are compared as they are; if only one of them is relative, both are made absolute first (against the working directory,
        /// so the answer depends on it) and @p mixed, if given, is set.
        static std::optional<std::filesystem::path> belowRoot(const std::filesystem::path& name, const std::filesystem::path& root,
                                                              bool* mixed = nullptr) {
            namespace fs = std::filesystem;
            fs::path file = name.lexically_normal();
            fs::path base = root.lexically_normal();
            if (file.is_absolute() != base.is_absolute()) {
                if (mixed) *mixed = true;
                std::error_code ec;
                file = fs::absolute(file, ec).lexically_normal();
                if (ec) return std::nullopt;
                base = fs::absolute(base, ec).lexically_normal();
                if (ec) return std::nullopt;
            }
            const auto componentsOf = [](const fs::path& path) {
                std::vector<fs::path> components;
                for (const auto& component : path) {
                    if (!component.empty() && component != ".") components.push_back(component);
                }
                return components;
            };
            const std::vector<fs::path> fileParts = componentsOf(file);
            const std::vector<fs::path> baseParts = componentsOf(base);
            if (fileParts.size() <= baseParts.size()) return std::nullopt;
            for (size_t i = 0; i < baseParts.size(); ++i) {
                if (!sameComponent(baseParts[i], fileParts[i])) return std::nullopt;
            }
            fs::path relative;
            for (size_t i = baseParts.size(); i < fileParts.size(); ++i) relative /= fileParts[i];
            if (!isPlainRelative(relative)) return std::nullopt;
            return relative;
        }

        /// True for a path that stays below the directory it is relative to: not empty, no root, no "." or ".." component (so neither "."
        /// nor "a/../b" is a key).
        static bool isPlainRelative(const std::filesystem::path& path) {
            if (path.empty() || path.has_root_path()) return false;
            return std::none_of(path.begin(), path.end(), [](const std::filesystem::path& component) {
                return component.empty() || component == "." || component == "..";
            });
        }

        /// True if two components of a path name the same directory entry: the file systems of Windows do not tell "C:" from "c:" (nor "Dir"
        /// from "dir"), elsewhere the case counts.
        static bool sameComponent(const std::filesystem::path& a, const std::filesystem::path& b) {
#ifdef _WIN32
            return foldedKey(a) == foldedKey(b);
#else
            return a == b;
#endif
        }

        /// The files the sources are written to below @p directory (empty: the files themselves, as writeXmi() references them) and the keys
        /// that identify them in the ids.
        /// The key of a source comes from its own name and from nothing else (never from the other sources, the working directory or the
        /// directories above the export root): its path relative to @p exportRoot if it is a file below the root, else relative to the directory
        /// it was loaded from (loadLibrary()) if it is below that, else its file name. The components are compared without regard to the case
        /// on Windows. Two sources that would write the same file (the comparison ignores the case, as the file systems of Windows do) get a
        /// number appended to the file name of the later one. With @p directory empty the file of a source is the file it lives in (an XMI
        /// source: its name; a text source: its name with the extension of the XMI file) whatever its key is, and a number is appended to it
        /// only if it is the file of another source; sources with the same file name in different directories keep their own files.
        /// A name without a usable file name gets source_<n> after all other sources have their names.
        /// Which one is the later one: the sources that are XMI files first (their name is the file they live in, so the key they have
        /// without a collision is the one the references into that file must find), each group in the order the sources were added. So the
        /// result does not depend on whether a text source or the XMI file with the same name was loaded first.
        Layout layout(const std::string& directory, const std::string& exportRoot) const {
            namespace fs = std::filesystem;
            Layout result;
            result.keys.resize(sources.size());
            result.files.resize(sources.size());
            /// The holder of a (folded) key: the key it has, whether it got it by being renamed, where it lives, and its name.
            struct Holder {
                std::string key;
                bool renamed = false;
                fs::path location;
                std::string name;
            };
            std::unordered_map<std::string, Holder> used;
            std::vector<size_t> order;
            for (size_t index = 0; index < sources.size(); ++index) {
                if (sources[index]->language == SourceLanguage::Xmi) order.push_back(index);
            }
            for (size_t index = 0; index < sources.size(); ++index) {
                if (sources[index]->language != SourceLanguage::Xmi) order.push_back(index);
            }
            /// With @p directory empty, the (folded) files that sources have been given; a file is renamed only when it is the file of another source.
            std::unordered_set<std::string> usedFiles;
            std::vector<size_t> deferred;
            /// Gives the source its key and file; false (nothing done) for a name without a usable file name unless @p synthesizing, which is
            /// the second pass: the names source_<n> are given after all real names, so that a real file called source_<n>.sysmlx is never
            /// renamed because of a synthesized one.
            const auto place = [&](const size_t index, const bool synthesizing) -> bool {
                const Source& source = *sources[index];
                const fs::path name = fs::path(xmiName(source.name, source.language)).lexically_normal();
                std::error_code ec;
                const fs::path absolute = fs::absolute(name, ec);
                const fs::path location = (ec ? name : absolute).lexically_normal();
                fs::path relative;
                bool byFileName = false;
                bool replaced = false;
                std::vector<Layout::Mixed> mixedRoots;
                if (!exportRoot.empty()) {
                    bool mixed = false;
                    if (auto below = belowRoot(name, fs::path(exportRoot), &mixed)) relative = *below;
                    if (mixed) mixedRoots.push_back({index, utf8(name), exportRoot, true});
                }
                if (relative.empty() && !source.loadRoot.empty()) {
                    bool mixed = false;
                    if (auto below = belowRoot(name, fs::path(source.loadRoot), &mixed)) relative = *below;
                    if (mixed) mixedRoots.push_back({index, utf8(name), source.loadRoot, false});
                }
                if (relative.empty()) {
                    relative = name.filename();
                    byFileName = true;
                }
                if (!isPlainRelative(relative)) {
                    if (!synthesizing) return false;
                    // (a name without a usable file name, such as "." or "")
                    relative = fs::path("source_" + std::to_string(index + 1) + ".sysmlx");
                    replaced = true;
                    result.remarks.push_back({index, "the source '" + utf8(name) + "' has no file name to make a file key of; it is called '" + utf8(relative, true) + "'"});
                }
                result.mixed.insert(result.mixed.end(), mixedRoots.begin(), mixedRoots.end());
                fs::path candidate = relative;
                bool renamed = false;
                for (int n = 2; !used.emplace(foldedKey(candidate), Holder{utf8(candidate, true), false, location, utf8(name)}).second; ++n) {
                    fs::path stem = relative.stem();
                    stem += "_" + std::to_string(n);
                    stem += relative.extension();
                    candidate = relative.parent_path() / stem;
                    renamed = true;
                }
                if (renamed) {
                    used.at(foldedKey(candidate)).renamed = true;
                    // (the holder of the key the source wanted decides why they collide)
                    const Holder& first = used.at(foldedKey(relative));
                    Layout::Note note;
                    note.source = index;
                    note.name = utf8(name);
                    note.wanted = utf8(relative, true);
                    note.got = utf8(candidate, true);
                    if (first.renamed) {
                        note.reason = "that key was given to the source '" + first.name + "' when it was renamed to avoid an earlier collision";
                    } else if (first.key != note.wanted) {
                        note.reason = "the names differ in case at most";
                    } else if (first.location == location) {
                        note.reason = "both have the same path";
                    } else if (byFileName) {
                        note.reason = "they have the same file name, and neither is below the export root or a directory it was loaded from, which would tell them apart";
                    } else {
                        note.reason = "they have the same path relative to the root";
                    }
                    result.notes.push_back(std::move(note));
                }
                result.keys[index] = utf8(candidate, true);
                if (!directory.empty()) {
                    result.files[index] = fs::path(directory) / candidate;
                } else {
                    // (writeXmi(): the file the source lives in, whatever the key is; it is renamed only for the file of another source)
                    const fs::path own = replaced ? location.parent_path() / relative : location;
                    fs::path file = own;
                    for (int n = 2; !usedFiles.insert(foldedKey(file)).second; ++n) {
                        fs::path stem = own.stem();
                        stem += "_" + std::to_string(n);
                        stem += own.extension();
                        file = own.parent_path() / stem;
                    }
                    result.files[index] = file;
                }
                return true;
            };
            for (const size_t index : order) {
                if (!place(index, false)) deferred.push_back(index);
            }
            for (const size_t index : deferred) place(index, true);
            // (in the order of the sources, whatever the order of the layout was)
            const auto bySource = [](const auto& a, const auto& b) { return a.source < b.source; };
            std::stable_sort(result.notes.begin(), result.notes.end(), bySource);
            std::stable_sort(result.remarks.begin(), result.remarks.end(), bySource);
            return result;
        }

        /// The state of one export, writeXmi() or exportXmi(): the lookup of the sources, the layout and the table of the ids of every source,
        /// which the references between the files are made from. It lives as long as the call.
        struct XmiExport {
            using IdTable = std::unordered_map<const KerML::Entities::Element*, std::string>;

            const Impl& impl;
            Lookup lookup;
            Layout layout;
            XmiWriteOptions base;
            /// The one source that is written, if there is one (writeXmi()): the include and keepsId of the caller are meant for its file only.
            std::optional<size_t> only;

            XmiExport(const Impl& owner, Layout files, XmiWriteOptions options, std::optional<size_t> written = std::nullopt)
                : impl(owner), lookup(owner.buildLookup()), layout(std::move(files)), base(std::move(options)), only(written) {}

            /// The options a source is written with (the ones of the caller, completed by what only the workspace knows). Also the ones the ids of
            /// the source are assigned with, so that its table and its file agree. When only one source is written, the include of the caller
            /// is for that source; the other sources (whose ids the references need) are listed as they are. The keepsId of the caller counts
            /// for all of them: the files of the other sources are written with the same options, and the ids in the references must be the
            /// ones those files get (the elements read from an XMI file keep their ids in any case).
            XmiWriteOptions optionsFor(size_t index) const {
                XmiWriteOptions options = base;
                if (only && *only != index) options.include = nullptr;
                options.fileKey = layout.keys[index];
                options.listed = [this, index](const KerML::Entities::Element& element) { return lookup.listedBy(index, element); };
                const auto userKeeps = options.keepsId;
                options.keepsId = [this, userKeeps](const KerML::Entities::Element& element) {
                    if (userKeeps && userKeeps(element)) return true;
                    const size_t owner = lookup.sourceOf(element);
                    if (owner >= impl.sources.size()) return false;
                    // (the elements of the model libraries have the ids that the standard defines, whatever the file they were read from)
                    return impl.sources[owner]->language == SourceLanguage::Xmi || impl.sources[owner]->libraryIds.count(const_cast<KerML::Entities::Element*>(&element)) != 0;
                };
                options.foreignId = [this](const KerML::Entities::Element& element) -> std::optional<std::string> {
                    const size_t other = lookup.sourceOf(element);
                    if (other >= impl.sources.size()) return std::nullopt;
                    const IdTable& table = idsOf(other);
                    const auto found = table.find(&element);
                    if (found == table.end()) return std::nullopt;
                    return found->second;
                };
                return options;
            }

            /// The ids of one source and what went wrong when they were assigned.
            struct Table {
                IdTable ids;
                /// Set if the table could not be built (a callback of the caller throws): what the exception said. The table is then empty.
                std::optional<std::string> failure;
                /// The errors that assigning the ids reported (an id that two elements share, ...).
                std::vector<std::shared_ptr<ParserError>> errors;
            };

            /// The table of every source that is written (built when it is first needed, once; a failure is kept with it).
            const Table& tableOf(size_t index) const {
                if (tables.size() != impl.sources.size()) tables.resize(impl.sources.size());
                if (!tables[index]) {
                    Table table;
                    const auto& root = impl.sources[index]->root;
                    try {
                        if (root) table.ids = XmiWriter::assignIds(root, utf8(layout.files[index]), table.errors, optionsFor(index));
                    } catch (const std::exception& ex) {
                        table.ids.clear();
                        table.failure = ex.what();
                    } catch (...) {
                        table.ids.clear();
                        table.failure = "unknown exception";
                    }
                    tables[index] = std::move(table);
                }
                return *tables[index];
            }

            /// The id of every element of a source that is written. A table that cannot be built stays empty: nothing of that source can be
            /// referenced (see failureOf()), and the source itself reports the failure when it is written.
            const IdTable& idsOf(size_t index) const { return tableOf(index).ids; }

            /// Why the ids of a source could not be assigned; nullopt if they could.
            const std::optional<std::string>& failureOf(size_t index) const { return tableOf(index).failure; }

            /// The path of the file an element of another source is written to; nullopt if the source does not write it to its file. A source
            /// whose ids could not be assigned still has its file (the reference is refused for want of an id, and the caller says why).
            /// Remembers the sources that are located (referenced()).
            std::optional<std::string> locate(size_t index, const KerML::Entities::Element& element) const {
                const size_t other = lookup.sourceOf(element);
                if (other >= impl.sources.size() || other == index) return std::nullopt;
                if (!failureOf(other) && idsOf(other).count(&element) == 0) return std::nullopt;
                located.insert(other);
                return utf8(layout.files[other]);
            }

            /// The sources that references were made to by locate().
            const std::set<size_t>& referenced() const { return located; }

            /// The errors that assigning the ids of a source reported.
            const std::vector<std::shared_ptr<ParserError>>& assignmentErrors(size_t index) const { return tableOf(index).errors; }

        private:
            mutable std::vector<std::optional<Table>> tables;
            mutable std::set<size_t> located;
        };

        /// Writes the file of one source. Nothing escapes: an exception is reported as an INTERNAL_ERROR, and the file is replaced as a whole
        /// or not at all (the text goes to a temporary file first), so that a failure never leaves a truncated target.
        std::vector<std::shared_ptr<ParserError>> writeXmiFile(const XmiExport& context, size_t index) const {
            namespace fs = std::filesystem;
            std::vector<std::shared_ptr<ParserError>> result;
            const auto& source = *sources[index];
            const fs::path& file = context.layout.files[index];
            std::string target = source.name;
            try {
                target = utf8(file);
                if (!source.root) {
                    result.push_back(makeError(ErrorType::INTERNAL_ERROR, "the source '" + source.name + "' has no elements and is not written", -1, -1, target));
                    return result;
                }
                // (the sources this file refers to whose ids could not be assigned: the writer can only say that an id is not known)
                std::set<size_t> failed;
                const auto locate = [&context, &failed, index](const KerML::Entities::Element& element) {
                    auto file = context.locate(index, element);
                    if (file) {
                        const size_t other = context.lookup.sourceOf(element);
                        if (context.failureOf(other)) failed.insert(other);
                    }
                    return file;
                };
                const std::string text = XmiWriter::write(source.root, target, locate, result, context.optionsFor(index));
                for (const size_t other : failed) {
                    result.push_back(makeError(ErrorType::LOGICAL_ERROR,
                                               "the ids of the file '" + utf8(context.layout.files[other]) + "' could not be assigned: " + *context.failureOf(other) +
                                                   "; the references into it are not written",
                                               -1, -1, target));
                }
                if (text.empty()) {
                    result.push_back(makeError(ErrorType::INTERNAL_ERROR, "nothing could be written for the source '" + source.name + "'; the file is not written", -1, -1, target));
                    return result;
                }
                std::error_code ec;
                if (file.has_parent_path()) fs::create_directories(file.parent_path(), ec);
                fs::path temporary = file;
                temporary += ".tmp";
                {
                    std::ofstream out(temporary, std::ios::out | std::ios::binary | std::ios::trunc);
                    if (!out) {
                        result.push_back(makeError(ErrorType::INTERNAL_ERROR, "could not open file for writing: " + target, -1, -1, target));
                        return result;
                    }
                    out.write(text.data(), static_cast<std::streamsize>(text.size()));
                    out.close();
                    if (!out) {
                        fs::remove(temporary, ec);
                        result.push_back(makeError(ErrorType::INTERNAL_ERROR, "could not write file: " + target, -1, -1, target));
                        return result;
                    }
                }
                fs::rename(temporary, file, ec);
                if (ec) {
                    std::error_code ignored;
                    fs::remove(temporary, ignored);
                    result.push_back(makeError(ErrorType::INTERNAL_ERROR, "could not replace file: " + target + " (" + ec.message() + ")", -1, -1, target));
                }
            } catch (const std::exception& ex) {
                result.push_back(makeError(ErrorType::INTERNAL_ERROR, std::string("internal: writing the source '") + source.name + "' failed: " + ex.what(), -1, -1, target));
            } catch (...) {
                result.push_back(makeError(ErrorType::INTERNAL_ERROR, "internal: writing the source '" + source.name + "' failed with an unknown exception", -1, -1, target));
            }
            return result;
        }

        /// The type of a diagnosis of the parser's error listener as workspace error type.
        static ErrorType errorTypeOf(KerML::Parser::ErrorTypes type) {
            return type == KerML::Parser::KEYWORD_MISUSE ? ErrorType::KEYWORD_MISUSE : ErrorType::SYNTAX_ERROR;
        }

        static std::shared_ptr<ParserError> makeError(ErrorType type, const std::string& message, int line, int column,
                                                       const std::string& source) {
            return std::make_shared<ParserError>(boost::uuids::random_generator()(), "", type, message, line, column, source);
        }

        static void computeTopLevel(std::shared_ptr<Source> source) {
            std::unordered_set<std::shared_ptr<KerML::Entities::Element>> owned;
            for (const auto& element : source->elements) {
                if (!element) continue;

                const auto& ownedElements = element->ownedElements();

                for (const auto& child : ownedElements)
                    owned.insert(child);
            }
            if (source->data.root) {
                for (const auto& child : source->data.root->ownedElements()) source->topLevel.push_back(child);
            }
            for (const auto& element : source->elements) {
                if (!element || owned.count(element) != 0) continue;
                if (element == source->data.root) continue;
                source->topLevel.push_back(element);
            }
        }

        // The root namespace of a source: the one the KerML listener created, or, for SysML v2 (where the ownership builder creates
        // it and only the top-level elements refer to it), the namespace that owns an element of the source without being one of them.
        static void findRoot(std::shared_ptr<Source> source) {
            source->root = std::dynamic_pointer_cast<KerML::Entities::Namespace>(source->data.root);
            if (source->root) return;
            std::unordered_set<std::shared_ptr<KerML::Entities::Element>> own;
            for (const auto& element : source->elements) own.insert(element);
            for (const auto& element : source->elements) {
                if (!element) continue;
                auto owner = std::dynamic_pointer_cast<KerML::Entities::Namespace>(element->owner());
                if (owner && own.count(owner) == 0) {
                    source->root = std::move(owner);
                    return;
                }
            }
        }

        /// The problems the listener found while building the model are errors of the source (the model is still built).
        static void reportDiagnostics(Source& source) {
            for (const auto& diagnostic : source.data.diagnostics) {
                source.errors.push_back(makeError(diagnostic.warning ? ErrorType::WARNING : ErrorType::LOGICAL_ERROR, diagnostic.message, diagnostic.line, diagnostic.column, source.name));
            }
        }

        /// The error of a source whose text exceeds a limit (see nestingLimitsFor() and LookaheadWorkPerToken): nothing of it is read (the source has
        /// no elements). The message names the limit.
        static void reportTooDeep(Source& source, const NestingTooDeep& where) {
            source.errors.push_back(makeError(ErrorType::SYNTAX_ERROR, tooDeepMessage(where), where.line, where.column, source.name));
        }

        void parseKerML(std::shared_ptr<Source> source, const std::string& text) {
            antlr4::ANTLRInputStream input(text);
            auto errorListener = std::make_unique<KerMLErrorListener>();
            auto listener = std::make_unique<KerMLListenerImplementation>();
            KerMLLexer lexer(&input);
            lexer.removeErrorListeners();  // no ConsoleErrorListener: nothing is written to stderr
            lexer.addErrorListener(errorListener.get());
            DeadlineTokenStream tokens(&lexer, interrupt());
            KerMLParser parser(&tokens);

            // Parse first, then walk the completed tree with the listener. Running the listener
            // during parsing (addParseListener) exposed it to partially-built, still-recovering
            // contexts; walking a finished tree afterwards does not. (The guard that parseGuarded() adds only counts the rules; it does not look at
            // the contexts, which the remark above is about. A text that exceeds a limit is not walked: the source gets one error and no elements.)
            std::optional<NestingTooDeep> tooDeep;
            using P = KerMLParser;
            KerMLParser::StartContext* tree = parseGuarded(true, parser, tokens, *errorListener, &KerMLParser::start,
                LookaheadTokenTypes{{P::SYMBOL_ROUND_BRACKET_OPEN, P::SYMBOL_CURLY_BRACKET_OPEN, P::SYMBOL_SQUARE_BRACKET_OPEN},
                                    {P::SYMBOL_ROUND_BRACKET_CLOSE, P::SYMBOL_CURLY_BRACKET_CLOSE, P::SYMBOL_SQUARE_BRACKET_CLOSE}, P::KEYWORD_IF, P::KEYWORD_ELSE,
                                    {P::SYMBOL_PLUS, P::SYMBOL_MINUS}, {P::KEYWORD_NOT, P::SYMBOL_CONJUGATES},
                                    {P::NAME, P::DECIMAL_VALUE, P::EXPONENTIAL_VALUE, P::STRING_VALUE, P::KEYWORD_TRUE, P::KEYWORD_FALSE, P::KEYWORD_NULL}},
                [](antlr4::tree::ParseTree* node) -> size_t {
                    auto* list = dynamic_cast<KerMLParser::Sequence_expression_listContext*>(node);
                    return list != nullptr ? list->owned_expression_member().size() : 0;
                }, tooDeep);

            const auto syntaxErrors = errorListener->getSyntaxErrors();
            source->errors.reserve(syntaxErrors.size());
            for (const auto& error : syntaxErrors) {
                source->errors.push_back(makeError(errorTypeOf(error->errorType()), shortened(error->message()), error->line(), error->positionInLine(), source->name));
            }
            if (tooDeep) {
                reportTooDeep(*source, *tooDeep);
                return;
            }

            try {
                antlr4::tree::ParseTreeWalker::DEFAULT.walk(listener.get(), tree);
                source->elements = listener->getElements();
                source->data = listener->takeResolutionData();
                reportDiagnostics(*source);
            } catch (const std::exception& ex) {
                source->errors.push_back(makeError(ErrorType::INTERNAL_ERROR, std::string("internal: ") + ex.what(), -1, -1, source->name));
            } catch (...) {
                source->errors.push_back(makeError(ErrorType::INTERNAL_ERROR, "internal: unknown exception while walking the KerML parse tree", -1, -1, source->name));
            }
        }

        void parseSysML(std::shared_ptr<Source> source, const std::string& text) {
            antlr4::ANTLRInputStream input(text);
            SysMLErrorListenener errorListener;
            SysMLv2ListenerImplementation listener;
            SysMLv2Lexer lexer(&input);
            lexer.removeErrorListeners();  // no ConsoleErrorListener: nothing is written to stderr
            lexer.addErrorListener(&errorListener);
            DeadlineTokenStream tokens(&lexer, interrupt());
            SysMLv2Parser parser(&tokens);

            // Parse first, then walk the completed tree with the listener (see parseKerML for why).
            std::optional<NestingTooDeep> tooDeep;
            using P = SysMLv2Parser;
            SysMLv2Parser::StartContext* tree = parseGuarded(false, parser, tokens, errorListener, &SysMLv2Parser::start,
                LookaheadTokenTypes{{P::SYMBOL_ROUND_BRACKET_OPEN, P::SYMBOL_CURLY_BRACKET_OPEN, P::SYMBOL_SQUARE_BRACKET_OPEN},
                                    {P::SYMBOL_ROUND_BRACKET_CLOSE, P::SYMBOL_CURLY_BRACKET_CLOSE, P::SYMBOL_SQUARE_BRACKET_CLOSE}, P::KEYWORD_IF, P::KEYWORD_ELSE,
                                    {P::SYMBOL_PLUS, P::SYMBOL_MINUS}, {P::KEYWORD_NOT, P::SYMBOL_CONJUGATES},
                                    {P::NAME, P::DECIMAL_VALUE, P::EXPONENTIAL_VALUE, P::STRING_VALUE, P::KEYWORD_TRUE, P::KEYWORD_FALSE, P::KEYWORD_NULL}},
                [](antlr4::tree::ParseTree* node) -> size_t {
                    auto* list = dynamic_cast<SysMLv2Parser::Sequence_expression_listContext*>(node);
                    return list != nullptr ? list->owned_expression_member().size() : 0;
                }, tooDeep);

            const auto syntaxErrors = errorListener.getSyntaxErrors();
            source->errors.reserve(syntaxErrors.size());
            for (const auto& error : syntaxErrors) {
                source->errors.push_back(makeError(errorTypeOf(error->errorType()), shortened(error->message()), error->line(), error->positionInLine(), source->name));
            }
            if (tooDeep) {
                reportTooDeep(*source, *tooDeep);
                return;
            }

            try {
                antlr4::tree::ParseTreeWalker::DEFAULT.walk(&listener, tree);
                source->elements = listener.getElements();
                source->data = listener.takeResolutionData();
                reportDiagnostics(*source);
            } catch (const std::exception& ex) {
                source->errors.push_back(makeError(ErrorType::INTERNAL_ERROR, std::string("internal: ") + ex.what(), -1, -1, source->name));
            } catch (...) {
                source->errors.push_back(makeError(ErrorType::INTERNAL_ERROR, "internal: unknown exception while walking the SysML v2 parse tree", -1, -1, source->name));
            }
        }

        /// A diagram (.sysmlg): read, validated and translated into SysML text, which parseSysML() reads (called directly: the name of the source
        /// must not choose the language again). Every position is the one in the diagram. The deadline and the cancellation are checked after
        /// every phase.
        void parseSysMLGraphical(std::shared_ptr<Source> source, const std::string& text) {
            const Interrupt stop = interrupt();
            try {
                const Graphical::DiagramReadResult read = readGraphical(text, stop);
                auto lowered = Graphical::Detail::lowerSource(read, source->name, source->errors, maximumLoweredSize(text.size()), &shortened);
                graphicalPhaseDone("lower", stop);
                if (!lowered) return;
                parseSysML(source, lowered->text);
                Graphical::Detail::mapToDiagram(lowered->positions, source->errors, source->data, [&stop] {
                    graphicalPhaseDone("mapping", stop);
                });
                graphicalPhaseDone("map", stop);
                source->loweredText = std::move(lowered->text);
            } catch (const DeadlineReached&) {
                throw;
            } catch (const CancelReached&) {
                throw;
            } catch (const std::exception& ex) {
                failGraphical(*source, std::string("internal: ") + ex.what());
            } catch (...) {
                failGraphical(*source, "internal: unknown exception while reading the diagram");
            }
        }

        /// The source of a diagram that could not be handled: nothing of it is kept but the one internal error.
        static void failGraphical(Source& source, const std::string& message) {
            source.elements.clear();
            source.data = ResolutionData();
            source.loweredText.clear();
            source.errors.assign(1, makeError(ErrorType::INTERNAL_ERROR, message, -1, -1, source.name));
        }

        void readXmi(std::shared_ptr<Source> source, const std::string& text) {
            const Interrupt stop = interrupt();
            const std::function<void()> check = stop.active() ? std::function<void()>([stop] { stop.check(); }) : std::function<void()>();
            std::shared_ptr<XmiDocument> document = XmiReader::read(text, source->name, check);
            source->errors = document->errors();
            source->elements = document->elements();
            source->data = document->resolutionData();
            source->xmi = std::move(document);
        }

        /// Breaks the reference cycles of the model of a source that is thrown away (see KerML::Entities::disposeLinks), so that it is
        /// freed as soon as nobody else holds a pointer to it. The elements are detached afterwards.
        static void dispose(Source& source) {
            std::unordered_set<KerML::Entities::Element*> seen;
            std::vector<std::shared_ptr<KerML::Entities::Element>> pending;
            const auto add = [&](const std::shared_ptr<KerML::Entities::Element>& element) {
                if (element && seen.insert(element.get()).second) pending.push_back(element);
            };
            for (const auto& element : source.elements) add(element);
            for (const auto& element : source.topLevel) add(element);
            add(source.root);
            add(source.data.root);
            for (const auto& reference : source.data.references) {
                add(reference.placeholder);
                add(reference.context);
                add(reference.specific);
            }
            for (size_t index = 0; index < pending.size(); ++index) {
                for (const auto& child : pending[index]->ownedElements()) add(child);
            }
            for (const auto& element : pending) KerML::Entities::disposeLinks(*element);
            source.invocations.clear();
            source.invocationsOf = static_cast<size_t>(-1);
            source.elements.clear();
            source.topLevel.clear();
            source.libraryIds.clear();
            source.root.reset();
            source.data = ResolutionData();
        }

        static std::shared_ptr<Source> newSource(std::string name, SourceLanguage language, int level) {
            auto source = std::make_shared<Source>();
            source->level = level;
            source->name = std::move(name);
            source->language = language;
            return source;
        }

        /// Parses @p text into @p source (the part of makeSource() that needs the large stack). Throws DeadlineReached and CancelReached.
        void parseInto(const std::shared_ptr<Source>& source, const std::string& text) {
            // (a cancellation is noticed before the first token, so that a small text is not parsed after it either)
            if (interrupt().isCancelled()) throw CancelReached();
            if (source->language == SourceLanguage::Xmi) {
                readXmi(source, text);
            } else if (source->language == SourceLanguage::KerML) {
                parseKerML(source, text);
            } else if (source->language == SourceLanguage::SysMLGraphical) {
                parseSysMLGraphical(source, text);
            } else {
                parseSysML(source, text);
            }
        }

        /// Assigns the ids of the model libraries (KerML 1.0, 9.1: KerML::Entities::assignLibraryElementIds()) to the top-level library packages of a
        /// KerML or SysML source and to the elements of them that a name identifies. A source that is read from XMI keeps the ids it came with, and the
        /// packages that are not library packages keep their random ids. No id is given twice among the ids of @p taken: the element that comes later
        /// keeps (or gets) a random id.
        /// The ids depend on the names of the elements, which the redefinitions can give (a feature that redefines another one has its name), and those
        /// are only known when the references are resolved (until then a reference is a placeholder named like the last segment of the reference): so this
        /// is called when the source is parsed, which makes the ids that do not depend on a resolved reference (almost all of them) available at once, and
        /// again by resolve(), after which the ids are final. The ids that are assigned before are only good for a source that is not shared yet. This happens
        /// before anything indexes the elements by their ids: the workspace does not, and its users get the elements from it.
        static void assignLibraryIds(Source& source, const std::string& vendorBase, std::set<boost::uuids::uuid>& taken) {
            // (only top-level library packages get such ids; a diagram cannot declare one today - there is no node of a library package, and its textual
            // entries are members of a node - so SysMLGraphical is listed only so that it is treated like SysML if that changes)
            if (source.language != SourceLanguage::KerML && source.language != SourceLanguage::SysML && source.language != SourceLanguage::SysMLGraphical) return;
            const auto language = source.language == SourceLanguage::KerML ? KerML::Entities::LibraryLanguage::KerML : KerML::Entities::LibraryLanguage::SysML;
            std::vector<KerML::Entities::Element*> assigned;
            for (const auto& element : source.topLevel) {
                if (KerML::Entities::getsLibraryIds(element)) {
                    KerML::Entities::assignLibraryElementIds(element, language, &assigned, &taken, vendorBase);
                }
            }
            // (an element that had an id of the model libraries and has none now, because its path became the one of another element, is not left with
            // the old id, which the other element may have)
            const std::unordered_set<KerML::Entities::Element*> now(assigned.begin(), assigned.end());
            for (auto* element : source.libraryIds) {
                if (now.count(element) == 0) element->assignElementId(boost::uuids::random_generator()());
            }
            source.libraryIds = now;
        }

        /// The rest of makeSource(): the references of the parsed @p source are recorded for the source index @p index.
        static void finishSource(const std::shared_ptr<Source>& source, size_t index, const std::string& vendorBase) {
            size_t order = 0;
            for (auto& reference : source->data.references) {
                reference.source = index;
                reference.order = order++;
            }
            computeTopLevel(source);
            findRoot(source);
            std::set<boost::uuids::uuid> taken;   // (the sources are parsed on several threads: the ids of the other sources are looked at by resolve())
            assignLibraryIds(*source, vendorBase, taken);
        }

        /// Parses @p text into a new source whose references are recorded for the source index @p index.
        std::shared_ptr<Source> makeSource(const std::string& text, std::string name, SourceLanguage language, size_t index, int level) {
            auto source = newSource(std::move(name), language, level);
            std::exception_ptr failure;
            runOnLargeStack([&] {
                try {
                    parseInto(source, text);
                } catch (...) {
                    failure = std::current_exception();   // rethrown on the calling thread
                }
            });
            if (failure) std::rethrow_exception(translated(failure));
            finishSource(source, index, libraryVendorBase);
            return source;
        }
    };

    Workspace::Workspace() : impl_(std::make_unique<Impl>()) {}

    Workspace::~Workspace() = default;

    void Workspace::setParseDeadline(std::chrono::steady_clock::time_point deadline) {
        impl_->deadline = deadline;
    }

    void Workspace::clearParseDeadline() {
        impl_->deadline.reset();
    }

    void Workspace::setCancellation(std::shared_ptr<const std::atomic<bool>> cancelled) {
        impl_->cancel = std::move(cancelled);
    }

    size_t Workspace::addText(std::string text, std::string sourceName, SourceLanguage language, int level) {
        if (language == SourceLanguage::Auto) language = languageOf(sourceName);
        const size_t index = impl_->sources.size();
        impl_->appendSource(impl_->makeSource(text, std::move(sourceName), language, index, level));
        return index;
    }

    std::vector<size_t> Workspace::addTexts(std::vector<TextInput> inputs, unsigned threads, std::function<void(size_t, size_t)> progress) {
        std::vector<size_t> indices;
        const size_t total = inputs.size();
        if (total == 0) return indices;
        for (auto& input : inputs) {
            if (input.language == SourceLanguage::Auto) input.language = languageOf(input.name);
        }
        size_t workers = threads != 0 ? threads : std::thread::hardware_concurrency();
        workers = std::min(std::max<size_t>(workers, 1), total);

        // The sources are built in parallel, each for the index it will get; nothing of the workspace is touched meanwhile (but the
        // deadline and the cancellation, which are only read).
        const size_t base = impl_->sources.size();
        std::vector<std::shared_ptr<Impl::Source>> built(total);
        std::atomic<size_t> next{0};
        std::atomic<bool> failed{false};
        std::mutex mutex;   // (guards first, done and the calls of progress)
        std::exception_ptr first;
        size_t done = 0;
        runOnLargeStacks(workers, [&] {
            for (;;) {
                if (failed.load()) return;
                const size_t i = next.fetch_add(1);
                if (i >= total) return;
                try {
                    auto source = Impl::newSource(std::move(inputs[i].name), inputs[i].language, inputs[i].level);
                    impl_->parseInto(source, inputs[i].text);
                    Impl::finishSource(source, base + i, impl_->libraryVendorBase);
                    built[i] = std::move(source);
                    if (progress) {
                        std::lock_guard<std::mutex> lock(mutex);
                        progress(++done, total);
                    }
                } catch (...) {
                    const std::exception_ptr failure = translated(std::current_exception());
                    failed.store(true);
                    std::lock_guard<std::mutex> lock(mutex);
                    if (!first) first = failure;
                    return;
                }
            }
        });

        if (first) {
            // Nothing of it is kept: the models that were built are taken apart (their reference cycles), the workspace is unchanged.
            for (const auto& source : built) {
                if (source) Impl::dispose(*source);
            }
            std::rethrow_exception(first);
        }
        // The serial part, in the order of the inputs: exactly what addText() does for each of them.
        indices.reserve(total);
        for (size_t i = 0; i < total; ++i) {
            indices.push_back(base + i);
            impl_->appendSource(std::move(built[i]));
        }
        return indices;
    }

    void Workspace::replaceSource(size_t source, std::string text, SourceLanguage language) {
        impl_->libraryIdsStale = true;
        const auto old = impl_->sources.at(source);
        if (language == SourceLanguage::Auto) language = old->language;

        // The new source is built first: if parsing throws, the workspace is unchanged.
        auto replacement = impl_->makeSource(text, old->name, language, source, old->level);

        // The references that the old source had resolved no longer count; resolve() recounts everything.
        for (const auto& reference : old->data.references) {
            if (reference.resolved && impl_->resolvedCount > 0) --impl_->resolvedCount;
        }
        const auto belongsToSource = [source](const UnresolvedReferenceInfo& info) { return info.source == source; };
        impl_->unresolved.erase(std::remove_if(impl_->unresolved.begin(), impl_->unresolved.end(), belongsToSource), impl_->unresolved.end());
        impl_->notAttempted.erase(std::remove_if(impl_->notAttempted.begin(), impl_->notAttempted.end(), belongsToSource), impl_->notAttempted.end());

        // The new source takes the index and the name of the old one; the other sources are not touched.
        if (old->xmi) {
            impl_->xmiIndex.remove(*old->xmi);
            ++impl_->xmiEpoch;
        }
        replacement->loadRoot = old->loadRoot;   // (the file keys of an export must not change with the text)
        const bool xmi = old->xmi != nullptr || replacement->xmi != nullptr;
        impl_->sources[source] = std::move(replacement);
        if (impl_->sources[source]->xmi) {
            impl_->xmiIndex.add(*impl_->sources[source]->xmi);
            ++impl_->xmiEpoch;
        }
        // The index of the old version is updated by the next resolve() or find() (Impl::updatedResolver()), which takes the old version
        // out and indexes the new one, if that gives the result of a new index. XMI sources always get a new index (their elements
        // are linked by id, and their specializations are rebuilt by every resolve()).
        if (xmi) {
            impl_->resetResolver();
        } else if (impl_->resolver && source < impl_->indexedSources) {
            // The old version is taken out of the index now, so that the index does not keep its elements alive (they are freed with it).
            // Whether the index is still usable is decided by updatedResolver() (Resolver::canReplace()): it can hold several replaced
            // sources, and the others of them are not known yet.
            impl_->resolver->removeSources({source});
            impl_->replaced.insert(source);
        }
        Impl::dispose(*old);
    }

    size_t Workspace::addFile(const std::string& path, int level) {
        const SourceLanguage language = languageOf(path);
        std::ifstream in(path, language == SourceLanguage::Xmi ? std::ios::in | std::ios::binary : std::ios::in);
        if (!in) {
            auto source = std::make_unique<Impl::Source>();
            source->name = path;
            source->language = language;
            source->level = level;
            source->errors.push_back(Impl::makeError(ErrorType::INTERNAL_ERROR, "could not open file: " + path, -1, -1, path));
            impl_->sources.push_back(std::move(source));
            return impl_->sources.size() - 1;
        }
        std::stringstream buffer;
        buffer << in.rdbuf();
        return addText(buffer.str(), path, language, level);
    }

    size_t Workspace::loadLibrary(const std::string& directory) {
        namespace fs = std::filesystem;
        std::vector<std::string> files;
        std::error_code ec;
        if (!fs::exists(directory, ec)) return 0;
        for (fs::recursive_directory_iterator it(directory, ec), end; !ec && it != end; it.increment(ec)) {
            if (!it->is_regular_file(ec)) continue;
            const auto extension = it->path().extension().string();
            if (extension == ".kerml" || extension == ".sysml" || extension == ".kermlx" || extension == ".sysmlx" || extension == ".xmi" ||
                extension == ".sysmlg") {
                files.push_back(it->path().string());
            }
        }
        std::sort(files.begin(), files.end());
        for (const auto& file : files) impl_->sources[addFile(file)]->loadRoot = directory;
        return files.size();
    }

    void Workspace::resolve() {
        // The references of the XMI sources are resolved by id over the ids of all XMI sources; what they resolve to is not resolved again
        // by name, but the resolver learns the specializations from the XMI sources (inherited members).
        const Interrupt cancellation = impl_->interrupt();
        for (size_t index = 0; index < impl_->sources.size(); ++index) {
            auto& source = impl_->sources[index];
            if (!source->xmi) continue;
            // A document is linked once, and again only if something it could link to has changed (an XMI source was added, replaced or
            // removed since) while it still has references that no document could resolve. Skipping the link is equivalent otherwise:
            //  - link() works through the pending references of the document (those that are done are not touched again; the others look
            //    their ids up in the document and in xmiIndex) and then recomputes the redundant ends, the collections derived from them and
            //    the targets of aliases and imports from the targets that are set. If no reference is pending (unresolved() is empty) or
            //    xmiIndex has not changed, the lookups give what they gave last time, so the state of the elements, errors(),
            //    unresolved() and generalizations() stay as they are.
            //  - What the document links to is not looked at again, also for the elements of a replaced XMI source (a document that was
            //    linked completely keeps the old targets: see XmiLibrary.ReplacedXmiSourceKeepsTheTargetsOfDocumentsThatLinkedCompletely).
            // The cached xmiGeneralizations are kept as they are: their addresses, `source` and `order` do not change between resolve()s.
            const bool needsLink = !source->xmiLinked || (source->xmiLinkedEpoch != impl_->xmiEpoch && source->xmi->hasUnresolved());
            if (!needsLink) {
                source->xmiLinkedEpoch = impl_->xmiEpoch;   // (nothing to link: the state is the one of this epoch)
                continue;
            }
            // (a cancellation is noticed between the documents; the documents that were linked stay linked, the others are linked by the
            // next resolve(). The resolver has not been touched yet.)
            if (cancellation.isCancelled()) throw ParseCancelled();
            XmiReader::link(*source->xmi, impl_->xmiIndex);
            // (only a link that returned counts: if it threw, the next resolve() links again)
            source->xmiLinked = true;
            source->xmiLinkedEpoch = impl_->xmiEpoch;
            source->errors = source->xmi->errors();   // (the document keeps the errors of reading and of linking)
            source->xmiGeneralizations = source->xmi->generalizations();
            // (their place in the order of the declarations: after the references of the source, at the position in the document)
            for (auto& reference : source->xmiGeneralizations) {
                reference.source = index;
                reference.order += source->data.references.size();
            }
        }
        std::vector<PendingReference*> all;
        for (auto& source : impl_->sources) {
            for (auto& reference : source->data.references) all.push_back(&reference);
            for (auto& reference : source->xmiGeneralizations) all.push_back(&reference);
        }
        const Interrupt stop = impl_->interrupt();
        // The indexing and the lookups of the resolver recurse over the generalizations of a type (a chain of 20000 `specializes` overflowed the
        // 1 MB stack of a Windows main thread), so that they run on a thread with a large stack, like the parser (the walk over the elements
        // is iterative: the nesting of the text does not matter).
        Detail::Resolver* resolverInUse = nullptr;
        std::exception_ptr failure;
        runOnLargeStack([&] {
            try {
                resolverInUse = &impl_->updatedResolver();
                try {
                    resolverInUse->run(all, stop.active() ? std::function<bool()>([stop] { return stop.shouldStop(); }) : std::function<bool()>());
                    impl_->bindImportedAliases(*resolverInUse);
                } catch (const Detail::ResolveDeadlineReached&) {
                    impl_->resetResolver();   // what was resolved stays resolved; the unresolved list is not updated
                    if (stop.isCancelled()) throw ParseCancelled();
                    throw ParseTimeout();
                }
            } catch (...) {
                failure = std::current_exception();   // rethrown on the calling thread
            }
        });
        if (failure) std::rethrow_exception(failure);
        Detail::Resolver& resolver = *resolverInUse;

        impl_->bindFunctions(resolver);

        impl_->unresolved.clear();
        impl_->notAttempted.clear();
        impl_->resolvedCount = 0;
        for (size_t index = 0; index < impl_->sources.size(); ++index) {
            const auto& source = *impl_->sources[index];
            for (const auto& reference : source.data.references) {
                if (reference.resolved) {
                    ++impl_->resolvedCount;
                    continue;
                }
                UnresolvedReferenceInfo info;
                info.name = reference.name;
                info.kind = reference.kind;
                info.role = reference.role;
                info.sourceName = source.name;
                info.line = reference.line;
                info.column = reference.column;
                info.source = index;
                info.inMultiplicity = reference.inMultiplicity;
                info.context = reference.context;
                info.placeholder = reference.placeholder;
                info.detail = reference.absentIn;
                // (the target of a chain whose operand has a known type that lacks the feature is unresolved, one whose type is not known is not attempted)
                const bool notAttempted = reference.role == ReferenceRole::NotAttempted || (reference.role == ReferenceRole::ChainTarget && !reference.absent);
                (notAttempted ? impl_->notAttempted : impl_->unresolved).push_back(std::move(info));
            }
            if (source.xmi) {
                for (auto& reference : source.xmi->unresolved()) {
                    UnresolvedReferenceInfo info;
                    info.name = std::move(reference.name);
                    info.kind = reference.kind;
                    info.sourceName = source.name;
                    info.line = reference.line;
                    info.source = index;
                    info.context = std::move(reference.context);
                    info.placeholder = std::move(reference.placeholder);
                    impl_->unresolved.push_back(std::move(info));
                }
            }
        }

        // What was resolved can give names to features (the redefinitions), and the ids of the model libraries are made of the names. Whether the name
        // of a feature changed is not known for a source that was not touched (a chain of redefinitions that crosses sources can change in another one),
        // so every source of the libraries is looked at when anything changed since the last time; the id of an element whose path is the same does not change.
        // No id is shared by two sources: the ids that the elements of XMI sources came with are taken first (they keep them), then the sources in the order
        // of the workspace, so that the elements of the earlier source keep the ids and the later ones are given random ones.
        if (impl_->libraryIdsStale) {
            impl_->libraryIdsStale = false;
            std::set<boost::uuids::uuid> taken;
            for (const auto& source : impl_->sources) {
                if (!source->xmi) continue;
                if (source->root) taken.insert(source->root->elementIdAsUUID());
                for (const auto& element : source->elements) {
                    if (element) taken.insert(element->elementIdAsUUID());
                }
            }
            for (const auto& source : impl_->sources) Impl::assignLibraryIds(*source, impl_->libraryVendorBase, taken);
        }
    }

    void Workspace::setLibraryVendorBase(const std::string& base) {
        impl_->libraryVendorBase = KerML::Entities::normalizeLibraryVendorBase(base);
        impl_->libraryIdsStale = true;
    }

    const std::string& Workspace::libraryVendorBase() const {
        return impl_->libraryVendorBase;
    }

    void Workspace::setSourceLevel(size_t source, int level) {
        impl_->sources.at(source)->level = level;
        impl_->resetResolver();
    }

    void Workspace::invalidateIndex() {
        impl_->resetResolver();
    }

    int Workspace::sourceLevel(size_t source) const {
        return impl_->sources.at(source)->level;
    }

    size_t Workspace::sourceCount() const {
        return impl_->sources.size();
    }

    const std::string& Workspace::sourceName(size_t source) const {
        return impl_->sources.at(source)->name;
    }

    size_t Workspace::findSource(const std::string& name) const {
        for (size_t index = 0; index < impl_->sources.size(); ++index) {
            if (impl_->sources[index]->name == name) return index;
        }
        return impl_->sources.size();
    }

    std::shared_ptr<KerML::Entities::Namespace> Workspace::rootNamespace(size_t source) const {
        return impl_->sources.at(source)->root;
    }

    const std::vector<std::shared_ptr<KerML::Entities::Element>>& Workspace::elements(size_t source) const {
        return impl_->sources.at(source)->elements;
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> Workspace::elements() const {
        std::vector<std::shared_ptr<KerML::Entities::Element>> all;
        for (const auto& source : impl_->sources) all.insert(all.end(), source->elements.begin(), source->elements.end());
        return all;
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> Workspace::rootPackages() const {
        std::vector<std::shared_ptr<KerML::Entities::Element>> packages;
        for (const auto& source : impl_->sources) {
            for (const auto& element : source->topLevel) {
                if (std::dynamic_pointer_cast<KerML::Entities::Package>(element)) packages.push_back(element);
            }
        }
        return packages;
    }

    std::vector<std::shared_ptr<KerML::Entities::Element>> Workspace::rootPackages(size_t source) const {
        std::vector<std::shared_ptr<KerML::Entities::Element>> packages;
        for (const auto& element : impl_->sources.at(source)->topLevel) {
            if (std::dynamic_pointer_cast<KerML::Entities::Package>(element)) packages.push_back(element);
        }
        return packages;
    }

    const std::vector<std::shared_ptr<ParserError>>& Workspace::errors(size_t source) const {
        return impl_->sources.at(source)->errors;
    }

    std::vector<std::shared_ptr<ParserError>> Workspace::errors() const {
        std::vector<std::shared_ptr<ParserError>> all;
        for (const auto& source : impl_->sources) all.insert(all.end(), source->errors.begin(), source->errors.end());
        return all;
    }

    const std::vector<UnresolvedReferenceInfo>& Workspace::unresolvedReferences() const {
        return impl_->unresolved;
    }

    const std::vector<UnresolvedReferenceInfo>& Workspace::notAttemptedReferences() const {
        return impl_->notAttempted;
    }

    namespace {
        /// The first segment of a reference ("A" of "A::b::c", "a" of "a.b"), as written: a quoted segment keeps its quotes. @p qualified: whether "::" follows
        /// it, @p chained: whether a "." follows it.
        std::string firstSegment(const std::string& name, bool& qualified, bool& chained) {
            size_t end = 0;
            if (!name.empty() && name[0] == '\'') {
                end = 1;
                while (end < name.size() && name[end] != '\'') end += name[end] == '\\' ? 2 : 1;
                end = std::min(end + 1, name.size());
            } else {
                while (end < name.size() && name[end] != '.' && name.compare(end, 2, "::") != 0) ++end;
            }
            qualified = name.compare(end, 2, "::") == 0;
            chained = end < name.size() && name[end] == '.';
            return name.substr(0, end);
        }

        /// The namespace that owns @p element (an owning membership is skipped), or null.
        std::shared_ptr<KerML::Entities::Namespace> owningNamespaceOf(const std::shared_ptr<KerML::Entities::Element>& element) {
            auto owner = element ? element->owner() : nullptr;
            while (owner && !std::dynamic_pointer_cast<KerML::Entities::Namespace>(owner)) owner = owner->owner();
            return std::dynamic_pointer_cast<KerML::Entities::Namespace>(owner);
        }

        /// The name of an element as it is written in a qualified name, empty if it has none.
        std::string nameOf(const KerML::Entities::Element& element) {
            if (element.declaredName() && !element.declaredName()->empty()) return *element.declaredName();
            if (element.declaredShortName() && !element.declaredShortName()->empty()) return *element.declaredShortName();
            return std::string();
        }

        /// The qualified name of a namespace as an import would write it (names that are not basic names are quoted). The root namespace of a
        /// source does not contribute, so the result is empty for a namespace without a name.
        std::string qualifiedNameOf(const std::shared_ptr<KerML::Entities::Namespace>& ns) {
            std::vector<std::string> parts;
            for (auto current = ns; current; current = owningNamespaceOf(current)) {
                // (a root namespace is no package of a qualified name: the one of an XMI source is named, the one of a text is not)
                if (!std::dynamic_pointer_cast<KerML::Entities::Package>(current) && !owningNamespaceOf(current)) continue;
                const std::string name = nameOf(*current);
                if (!name.empty()) parts.push_back(KerML::Names::escapeName(name));
            }
            std::string result;
            for (auto part = parts.rbegin(); part != parts.rend(); ++part) result += (result.empty() ? "" : "::") + *part;
            return result;
        }

        /// True if a name written in the bounds of a multiplicity looks like a unit expression ("kg*s^-1", "m/s", "degC" with a degree sign, "s" with a superscript exponent): it contains an operator of
        /// units, a degree sign, a middle dot or a superscript character. (@p name is UTF-8.)
        bool looksLikeUnit(const std::string& name) {
            for (size_t i = 0; i < name.size(); ++i) {
                const auto byte = static_cast<unsigned char>(name[i]);
                if (byte == '*' || byte == '/' || byte == '^') return true;
                if (byte == 0xC2 && i + 1 < name.size()) {
                    const auto next = static_cast<unsigned char>(name[i + 1]);
                    // degree sign, middle dot, superscript two / three / one
                    if (next == 0xB0 || next == 0xB7 || next == 0xB2 || next == 0xB3 || next == 0xB9) return true;
                } else if (byte == 0xE2 && i + 2 < name.size()) {
                    const auto next = static_cast<unsigned char>(name[i + 1]);
                    const auto last = static_cast<unsigned char>(name[i + 2]);
                    // dot operator (U+22C5), superscripts U+2070 - U+207F
                    if ((next == 0x8B && last == 0x85) || (next == 0x81 && last >= 0xB0)) return true;
                }
            }
            return false;
        }

        /// True if @p start is @p goal or specializes it through the resolved typings, subclassifications, subsettings and redefinitions. (Type::specializes()
        /// is not implemented.)
        bool specializesOrIs(const std::shared_ptr<KerML::Entities::Type>& start, const KerML::Entities::Type* goal) {
            std::vector<std::shared_ptr<KerML::Entities::Type>> todo{start};
            std::unordered_set<const KerML::Entities::Type*> visited;
            while (!todo.empty()) {
                const auto current = std::move(todo.back());
                todo.pop_back();
                if (!current || isUnresolved(current) || !visited.insert(current.get()).second) continue;
                if (current.get() == goal) return true;
                for (const auto& specialization : current->ownedSpecialization()) {
                    if (specialization) todo.push_back(specialization->general());
                }
                if (const auto feature = std::dynamic_pointer_cast<KerML::Entities::Feature>(current)) {
                    for (const auto& type : feature->type()) todo.push_back(type);
                }
            }
            return false;
        }

        /// The name of the nearest element at or around @p context that has one (the feature whose multiplicity is written), empty if there is none.
        std::string enclosingNameOf(std::shared_ptr<KerML::Entities::Element> context) {
            for (; context; context = context->owner()) {
                // (`attribute :>> mass [kg];` is known as mass: the effective name of a feature)
                if (const auto feature = std::dynamic_pointer_cast<KerML::Entities::Feature>(context)) {
                    const auto effective = feature->effectiveName();
                    if (effective && !effective->empty()) return *effective;
                }
                const std::string name = nameOf(*context);
                if (!name.empty()) return name;
            }
            return std::string();
        }

        /// The unit as it is written after the value in the remark on a unit in a multiplicity. A quoted name with operators ('kg*s^-1') is one name; the
        /// unit expression has to be written without quotes.
        std::string unitExample(const std::string& written) {
            const bool quoted = written.size() >= 2 && written.front() == '\'' && written.back() == '\'';
            if (quoted && written.find_first_of("*/^") != std::string::npos) {
                return "= <value> [" + written.substr(1, written.size() - 2) + "]' (inside quotes, '*', '/' and '^' are part of one name, not operators)";
            }
            return "= <value> [" + written + "]'";
        }

        bool matchesKind(const std::shared_ptr<KerML::Entities::Element>& element, ReferenceKind kind) {
            switch (kind) {
                case ReferenceKind::Feature: return std::dynamic_pointer_cast<KerML::Entities::Feature>(element) != nullptr;
                case ReferenceKind::Type: return std::dynamic_pointer_cast<KerML::Entities::Type>(element) != nullptr;
                case ReferenceKind::Classifier: return std::dynamic_pointer_cast<KerML::Entities::Classifier>(element) != nullptr;
                case ReferenceKind::Namespace: return std::dynamic_pointer_cast<KerML::Entities::Namespace>(element) != nullptr;
                default: return true;
            }
        }
    }

    std::vector<std::shared_ptr<ParserError>> Workspace::unresolvedAsWarnings(size_t source) const {
        std::vector<std::shared_ptr<ParserError>> warnings;
        if (source >= impl_->sources.size()) return warnings;

        // (a deadline of resolve() leaves the list of the unresolved references behind the references that were resolved before it)
        std::unordered_set<const KerML::Entities::Element*> resolvedPlaceholders;
        for (const auto& reference : impl_->sources[source]->data.references) {
            if (reference.resolved && reference.placeholder) resolvedPlaceholders.insert(reference.placeholder.get());
        }

        // The members of packages by name and by short name (only a package can be imported with `import P::*`); built when the first
        // unresolved reference of the source needs it.
        struct Named {
            std::shared_ptr<KerML::Entities::Element> element;
            std::shared_ptr<KerML::Entities::Namespace> package;
            bool byShortName;
        };
        std::optional<std::unordered_map<std::string, std::vector<Named>>> index;
        // Whether the standard library is part of the workspace: the library package Base of KerML is a top-level package of it. (The library may
        // be added with loadLibrary(), addText() or from XMI: it is recognised by its content.)
        bool libraryLoaded = false;
        const auto buildIndex = [&]() {
            index.emplace();
            for (const auto& other : impl_->sources) {
                for (const auto& element : other->elements) {
                    if (!element || isUnresolved(element)) continue;
                    auto package = owningNamespaceOf(element);
                    if (!std::dynamic_pointer_cast<KerML::Entities::Package>(package)) {
                        libraryLoaded = libraryLoaded || (std::dynamic_pointer_cast<KerML::Entities::Package>(element) && element->declaredName() == "Base");
                        continue;
                    }
                    // `import P::*` does not import the members that are not public
                    const auto membership = element->owningMembership();
                    if (membership && membership->visibility() != KerML::Entities::VisibilityKind::PUBLIC) continue;
                    const auto name = element->declaredName();
                    const auto shortName = element->declaredShortName();
                    if (name && !name->empty()) (*index)[*name].push_back({element, package, false});
                    if (shortName && !shortName->empty() && (!name || *shortName != *name)) (*index)[*shortName].push_back({element, package, true});
                }
            }
        };

        // The library type that all measurement units specialize (MeasurementReferences::ScalarMeasurementReference); found when the first unit in a
        // multiplicity needs it. Without it (the library is not loaded) no feature is known to be a unit.
        bool scalarSearched = false;
        std::shared_ptr<KerML::Entities::Type> scalarReference;
        const auto isMeasurementUnit = [&](const std::shared_ptr<KerML::Entities::Element>& element) {
            const auto feature = std::dynamic_pointer_cast<KerML::Entities::Feature>(element);
            if (!feature || isUnresolved(feature)) return false;
            if (!scalarSearched) {
                scalarSearched = true;
                for (const auto& other : impl_->sources) {
                    for (const auto& candidate : other->elements) {
                        const auto type = std::dynamic_pointer_cast<KerML::Entities::Type>(candidate);
                        if (type && !isUnresolved(type) && type->declaredName() == "ScalarMeasurementReference" &&
                            qualifiedNameOf(owningNamespaceOf(type)) == "MeasurementReferences") {
                            scalarReference = type;
                            break;
                        }
                    }
                    if (scalarReference) break;
                }
            }
            return scalarReference && specializesOrIs(feature, scalarReference.get());
        };

        for (const auto& info : impl_->unresolved) {
            if (info.source != source || (info.placeholder && resolvedPlaceholders.count(info.placeholder.get()) != 0)) continue;
            std::string kind;
            switch (info.kind) {
                case ReferenceKind::Type: kind = "type"; break;
                case ReferenceKind::Classifier: kind = "classifier"; break;
                case ReferenceKind::Feature: kind = "feature"; break;
                case ReferenceKind::Namespace: kind = "namespace"; break;
                default: kind = "element"; break;
            }
            std::string message = "unresolved reference to " + kind + " '" + info.name + "'";
            if (info.role == ReferenceRole::ChainTarget) {
                // (a link of a chain with a computed left operand: looked up among the features of the type of the operand, not in a scope; no import
                // or library can help)
                message += info.detail.empty() ? "; the type of the left operand has no such feature" : "; the type " + info.detail + " of the left operand has no feature '" + info.name + "'";
                warnings.push_back(Impl::makeError(ErrorType::WARNING, message, info.line, info.column, info.sourceName));
                continue;
            }
            const size_t prefixLength = message.size();

            // Packages that define the first segment of the name but are not visible at the reference: an import would make it visible.
            // (a qualifier that is found already is not the segment that failed: nothing is suggested then; chains are not examined)
            bool qualified = false;
            bool chained = false;
            const std::string written = firstSegment(info.name, qualified, chained);
            const std::string first = KerML::Names::unescapeName(written);
            std::vector<std::pair<std::string, const Named*>> candidates;   // (qualified name, entry)
            if (!first.empty() && !chained && (!qualified || !find(written, info.context, ReferenceKind::Namespace))) {
                if (!index) buildIndex();
                const auto found = index->find(first);
                if (found != index->end()) {
                    std::unordered_set<const KerML::Entities::Element*> enclosing;
                    for (auto scope = info.context; scope; scope = scope->owner()) enclosing.insert(scope.get());
                    std::unordered_set<const KerML::Entities::Element*> packages;
                    for (const auto& entry : found->second) {
                        if (!matchesKind(entry.element, qualified ? ReferenceKind::Namespace : info.kind)) continue;
                        if (enclosing.count(entry.package.get()) != 0) continue;   // visible anyway
                        const std::string package = qualifiedNameOf(entry.package);
                        if (package.empty()) continue;
                        const std::string declared = entry.element->declaredName().value_or(std::string());
                        candidates.push_back({package + "::" + KerML::Names::escapeName(declared.empty() ? first : declared), &entry});
                    }
                    std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
                    // (one candidate per qualified name - the same package in two sources - and per package)
                    candidates.erase(std::unique(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) { return a.first == b.first; }),
                                     candidates.end());
                    candidates.erase(std::remove_if(candidates.begin(), candidates.end(),
                                                    [&](const auto& candidate) { return !packages.insert(candidate.second->package.get()).second; }),
                                     candidates.end());
                }
            }
            if (!candidates.empty()) {
                const std::string example = "'private import " + qualifiedNameOf(candidates.front().second->package) + "::*;'";
                if (candidates.size() == 1) {
                    message += "; " + candidates.front().first;
                    const Named& only = *candidates.front().second;
                    if (only.byShortName && only.element->declaredName() && !only.element->declaredName()->empty()) {
                        message += " (short name '" + first + "')";
                    }
                    message += " is not visible here: add " + example;
                } else {
                    message += "; candidates that are not visible here: ";
                    for (size_t i = 0; i < candidates.size() && i < 3; ++i) message += (i == 0 ? "" : ", ") + candidates[i].first;
                    if (candidates.size() > 3) message += ", ...";
                    message += "; import one of their packages, e.g. " + example;
                }
            } else {
                if (!index) buildIndex();
                if (!libraryLoaded) {
                    message += " (the standard library is not loaded; names such as SI, ISQ or ScalarValues are only found when it is)";
                }
            }

            // A unit in the bounds of a multiplicity (`attribute m : MassValue [kg] = 3;`): the unit belongs after the value. A feature that is not a unit
            // is a valid bound (`[n]`) and is not remarked on.
            if (info.inMultiplicity) {
                bool unit = looksLikeUnit(info.name);
                for (size_t i = 0; !unit && i < candidates.size(); ++i) unit = isMeasurementUnit(candidates[i].second->element);
                if (unit) {
                    const std::string owner = enclosingNameOf(info.context);
                    if (!owner.empty()) message.insert(prefixLength, " in the multiplicity of '" + owner + "'");
                    message += "; '[...]' after a type is a multiplicity, not a unit: write the unit after the value, e.g. '" + unitExample(info.name);
                }
            }
            warnings.push_back(Impl::makeError(ErrorType::WARNING, message, info.line, info.column, info.sourceName));
        }

        // Units in the bounds of a multiplicity that were resolved (`import SI::*;` makes `[kg]` a valid reference to the unit kilogram): the model is
        // fine, the unit is in the wrong place all the same.
        for (const auto& reference : impl_->sources[source]->data.references) {
            if (!reference.inMultiplicity || !reference.resolved || !isMeasurementUnit(reference.resolvedTarget)) continue;
            const auto target = reference.resolvedTarget;
            const std::string declared = target->declaredName().value_or(std::string());
            const std::string shortName = target->declaredShortName().value_or(std::string());
            std::string unit = qualifiedNameOf(owningNamespaceOf(target));
            // (a unit that has a short name only is known by it)
            unit += (unit.empty() ? "" : "::") + KerML::Names::escapeName(declared.empty() ? shortName : declared);
            if (!declared.empty() && !shortName.empty() && shortName != declared) {
                unit += " ('" + shortName + "')";
            }
            const std::string owner = enclosingNameOf(reference.context);
            const std::string message = std::string("the multiplicity ") + (owner.empty() ? "" : "of '" + owner + "' ") + "refers to the measurement unit " + unit +
                                        ": '[...]' after a type is a multiplicity, not a unit; write the unit after the value, e.g. '= <value> [" +
                                        reference.name + "]'";
            warnings.push_back(Impl::makeError(ErrorType::WARNING, message, reference.line, reference.column, impl_->sources[source]->name));
        }
        // (in the order of the source: the units in multiplicities are interleaved with the unresolved references)
        std::stable_sort(warnings.begin(), warnings.end(), [](const auto& a, const auto& b) {
            return a->getLine() != b->getLine() ? a->getLine() < b->getLine() : a->getColumn() < b->getColumn();
        });
        return warnings;
    }

    std::vector<std::shared_ptr<ParserError>> Workspace::writeXmi(size_t source, const std::string& path, const XmiWriteOptions& options) const {
        (void)impl_->sources.at(source);
        try {
            auto layout = impl_->layout(std::string(), options.exportRoot);
            layout.files[source] = std::filesystem::path(path);
            const Impl::XmiExport context(*impl_, std::move(layout), options, source);
            auto result = impl_->writeXmiFile(context, source);
            // The sources that collided with another one for their file: the written source, whose ids depend on its key, and the ones that
            // this file refers to (it refers to the file they would have without the collision otherwise).
            for (const auto& note : context.layout.notes) {
                if (note.source != source && context.referenced().count(note.source) == 0) continue;
                const bool written = note.source == source;
                result.push_back(Impl::makeError(ErrorType::WARNING,
                                                 "the source '" + note.name + "' would have the file key '" + note.wanted + "' of another source (" + note.reason + "); " +
                                                     (written ? "its ids are made from the key '" + note.got + "'"
                                                              : "its file is '" + utf8(context.layout.files[note.source]) + "', where the references to it point"),
                                                 -1, -1, path));
            }
            for (const auto& remark : context.layout.remarks) {
                if (remark.source != source && context.referenced().count(remark.source) == 0) continue;
                result.push_back(Impl::makeError(ErrorType::WARNING, remark.text, -1, -1, path));
            }
            for (const auto& text : context.layout.mixedTexts([&](size_t other) { return other == source || context.referenced().count(other) != 0; })) {
                result.push_back(Impl::makeError(ErrorType::WARNING, text, -1, -1, path));
            }
            // The ids of the files this one refers to were assigned with the same options: what that reported is not reported by their own
            // writing here, but it makes the references ambiguous.
            for (const size_t other : context.referenced()) {
                for (const auto& error : context.assignmentErrors(other)) result.push_back(error);
            }
            return result;
        } catch (const std::exception& ex) {
            return {Impl::makeError(ErrorType::INTERNAL_ERROR, std::string("internal: writing the source failed: ") + ex.what(), -1, -1, path)};
        } catch (...) {
            return {Impl::makeError(ErrorType::INTERNAL_ERROR, "internal: writing the source failed with an unknown exception", -1, -1, path)};
        }
    }

    std::vector<std::shared_ptr<ParserError>> Workspace::exportXmi(const std::string& directory, const XmiWriteOptions& options) const {
        std::vector<std::shared_ptr<ParserError>> result;
        try {
            auto layout = impl_->layout(directory.empty() ? "." : directory, options.exportRoot);
            for (const auto& note : layout.notes) {
                result.push_back(Impl::makeError(ErrorType::WARNING,
                                                 "the source '" + note.name + "' would be written to the file '" + note.wanted + "' of another source (" + note.reason +
                                                     "); it is written to '" + note.got + "'",
                                                 -1, -1, directory));
            }
            for (const auto& remark : layout.remarks) {
                result.push_back(Impl::makeError(ErrorType::WARNING, remark.text, -1, -1, directory));
            }
            for (const auto& text : layout.mixedTexts(nullptr)) {
                result.push_back(Impl::makeError(ErrorType::WARNING, text, -1, -1, directory));
            }
            const Impl::XmiExport context(*impl_, std::move(layout), options);
            // The ids of all files first: an id must not be used in two files (the references between the files are looked up by id).
            std::unordered_map<std::string, size_t> idOwner;
            for (size_t index = 0; index < impl_->sources.size(); ++index) {
                // (a source whose ids cannot be assigned has an empty table and is reported when its file is written; the others go on)
                for (const auto& entry : context.idsOf(index)) {
                    const std::string& id = entry.second;
                    const auto inserted = idOwner.emplace(id, index);
                    if (!inserted.second && inserted.first->second != index) {
                        const std::string file = utf8(context.layout.files[index]);
                        result.push_back(Impl::makeError(ErrorType::LOGICAL_ERROR,
                                                         "the id '" + id + "' of an element is also used in the file '" + utf8(context.layout.files[inserted.first->second]) + "'",
                                                         -1, -1, file));
                    }
                }
            }
            for (size_t index = 0; index < impl_->sources.size(); ++index) {
                auto errors = impl_->writeXmiFile(context, index);
                result.insert(result.end(), errors.begin(), errors.end());
            }
        } catch (const std::exception& ex) {
            result.push_back(Impl::makeError(ErrorType::INTERNAL_ERROR, std::string("internal: the export failed: ") + ex.what(), -1, -1, directory));
        } catch (...) {
            result.push_back(Impl::makeError(ErrorType::INTERNAL_ERROR, "internal: the export failed with an unknown exception", -1, -1, directory));
        }
        return result;
    }

    std::vector<std::string> Workspace::referenceNames(size_t source) const {
        std::vector<std::string> names;
        for (const auto& reference : impl_->sources.at(source)->data.references) {
            if (reference.role != ReferenceRole::NotAttempted && reference.role != ReferenceRole::ChainTarget) names.push_back(reference.name);
        }
        return names;
    }

    const std::string& Workspace::loweredText(size_t source) const {
        return impl_->sources.at(source)->loweredText;
    }

    std::vector<std::string> Workspace::referencedFiles(size_t source) const {
        const auto& xmi = impl_->sources.at(source)->xmi;
        return xmi ? xmi->referencedFiles() : std::vector<std::string>();
    }

    size_t Workspace::referenceCount() const {
        size_t count = 0;
        for (const auto& source : impl_->sources) count += source->data.references.size();
        return count;
    }

    size_t Workspace::resolvedReferenceCount() const {
        return impl_->resolvedCount;
    }

    std::shared_ptr<KerML::Entities::Element> Workspace::find(const std::string& name,
                                                              const std::shared_ptr<KerML::Entities::Element>& scope,
                                                              ReferenceKind kind) const {
        // Sources that were added since the last resolve() are indexed (without resolving anything).
        return impl_->updatedResolver().find(name, scope, kind, true);
    }
}

namespace SysMLv2::Files::Graphical::Detail {
    DiagramReadResult readDiagramGuarded(const std::string& text) {
        DiagramReadResult result;
        try {
            runGraphical([&] { result = readGraphical(text, Interrupt{}); });
        } catch (const std::exception& ex) {
            result = DiagramReadResult();
            result.diagnostics.push_back({DiagnosticCode::InternalError, std::string("internal: ") + ex.what(), 1, 0});
        }
        return result;
    }

    std::pair<std::string, std::vector<std::shared_ptr<ParserError>>> lowerDiagramTextGuarded(const std::string& text,
                                                                                              const std::string& sourceName) {
        std::pair<std::string, std::vector<std::shared_ptr<ParserError>>> result;
        try {
            runGraphical([&] {
                const DiagramReadResult read = readGraphical(text, Interrupt{});
                auto lowered = lowerSource(read, sourceName, result.second, maximumLoweredSize(text.size()), &shortened);
                if (lowered) result.first = std::move(lowered->text);
            });
        } catch (const std::exception& ex) {
            result.first.clear();
            result.second.assign(1, std::make_shared<ParserError>(boost::uuids::random_generator()(), "", ErrorType::INTERNAL_ERROR,
                                                                  std::string("internal: ") + ex.what(), -1, -1, sourceName));
        }
        return result;
    }
}

namespace SysMLv2::Files::detail {
    void setGraphicalPhaseHookForTesting(std::function<void(const char*)> hook) { GraphicalPhaseHook = std::move(hook); }

    void setDiagramLookaheadAllowanceForTesting(std::optional<std::uint64_t> units) {
        DiagramAllowance.store(units.value_or(DiagramLookaheadAllowance));
    }

    void setParseStackForTesting(bool inlineParsing, size_t stackBytes) {
        ForceInlineParsing.store(inlineParsing);
        ForcedParseStack.store(stackBytes);
    }

    size_t predictionCacheCleanups() { return PredictionCacheCleanups.load(); }
}
