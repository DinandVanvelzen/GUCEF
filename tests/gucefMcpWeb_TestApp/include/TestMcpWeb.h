/*
 *  gucefMcpWeb_TestApp: tests of gucefMcpWeb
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

#ifndef GUCEF_MCPWEB_TESTAPP_TESTMCPWEB_H
#define GUCEF_MCPWEB_TESTAPP_TESTMCPWEB_H

/** Which addresses are refused, and fetching pages from a fake site */
void PerformMcpWebFetchTests( void );

/** The MCP tools with a fake search service, used by an agent with a fake model */
void PerformMcpWebToolTests( void );

#endif /* GUCEF_MCPWEB_TESTAPP_TESTMCPWEB_H ? */
