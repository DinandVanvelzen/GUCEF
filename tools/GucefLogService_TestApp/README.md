# GucefLogService_TestApp

Tests of the log service. They need no network beyond the loopback interface: every server listens on a free port.

| Suite | What it checks |
|---|---|
| `logservice.transport` | client and server: order, content and length of the messages, messages from before the connection, a client that ends |
| `logservice.input` | the server with messages in pieces and with data that does not follow the protocol |
| `logservice.files` | the logger that writes a file per client |
| `logservice.plugin` | the client plugin in the plugin control: the log of the application arrives at the service |

A client plugin that cannot be loaded fails the test. The exit code is 0 when all tests passed.

With the parameter `'simulate=true'` the program runs a server and a task that logs without end instead
(`'port=<number>'` and `'outputDir=<directory>'` are optional).

## Main classes

`CLogMsgSimulationTask`.

## Dependencies and users

- Built as: executable.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, GucefLogServiceLib, and GucefLogServiceClientPlugin at run time.
- Used by: a program run on its own.
