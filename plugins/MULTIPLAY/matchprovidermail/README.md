# matchprovidermail

gucefMULTIPLAY match provider that carries matches between players as e-mail: introductions, signed statements and turns, an outbox and inbox, an address book and detection of conflicting signed revisions. It uses the mail clients of gucefCOM.

## Main classes

`CEMailMatchProvider`, `CEMailMatchCodec`, `CEMailInbox`, `CEMailOutbox`, `CEMailIntroductions`, `CEMailAddressBook`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDRN, gucefAUTH, gucefMULTIPLAY.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) gucefMULTIPLAY_MailProvider_TestApp.
