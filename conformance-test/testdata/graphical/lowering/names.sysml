// rows: construct:qualified-end-name, edge:subsetting, edge:definition, edge:binary-dependency
// follows: names are written as declared (quotes included); words that are keywords of the format are names like any other
part def 'My Part';
part def definition;
part def layout :> 'My Part';
part 'subsetting' : definition;
part element :> 'subsetting' : layout;
dependency 'a b' from 'My Part' to definition;
