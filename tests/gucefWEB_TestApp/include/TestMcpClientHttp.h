/*
 *  gucefWEB_TestApp: GUCEF test application for the WEB module
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_WEB_TESTAPP_TESTMCPCLIENTHTTP_H
#define GUCEF_WEB_TESTAPP_TESTMCPCLIENTHTTP_H

/**
 *  Tests CMcpClient with the "streamable-http" client transport against an in-process CMcpServer with the Streamable
 *  HTTP transport: plain HTTP on loopback and HTTPS with a test authority (pinned CA accepted, another refused), tools,
 *  Mcp-Param headers, tasks, the error classes, the token file, size and time limits and event-stream responses
 */
void
PerformMcpClientHttpTests( void );

#endif /* GUCEF_WEB_TESTAPP_TESTMCPCLIENTHTTP_H ? */
