// rows: edge:import, edge:top-level-import, edge:recursive-import
// follows: Table 3, row 'Import (recursive)' and its note; without a written visibility the import is private
package Package0 {
    package Package1;
}
package Package2 {
    private import Package0::Package1::**;
}
package Package3 {
    public import Package0::Package1;
}
package Package4 {
    protected import Package0::Package1::*;
    private import Package3;
}
