// rows: node:imported-package-with-name-inside, node:imported-package-with-name-in-tab, construct:repeated-relationship, edge:top-level-import
// follows: Table 3, row 'Package with imported package (nested notation)'; at the root the import is private; a short name is not written into the import
package Package2;
package Package3;
package Package1 {
    public import Package2::*;
    public import Package3::*;
}
private import Package2::*;
private import Package3::*;
