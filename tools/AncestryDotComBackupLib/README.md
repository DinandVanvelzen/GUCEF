# AncestryDotComBackupLib

Library of a tool that backs up a family tree from Ancestry.com through the browser session of the user, records changes and exports to GEDCOM and Gramps.

## Main classes

`CCommands`, `CBrowserSession`, `CChromeBrowser`, `CGedcomReader`, `CGrampsExporter`.

## Dependencies and users

- Built as: static library.
- Depends on: gucefMT, gucefCORE, gucefCOM, gucefCOMCORE, gucefVFS, gucefWEB.
- Used by: AncestryDotComBackup; also the test application(s) AncestryDotComBackup_TestApp.
