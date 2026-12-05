/*
 *  gucefWEB_TestApp: GUCEF test application for the WEB module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_WEB_TESTAPP_TESTMCPBEARERSET_H
#define GUCEF_WEB_TESTAPP_TESTMCPBEARERSET_H

/**
 *  Tests the "bearer-set" authenticator of the Streamable HTTP transport of MCP: several tokens that each give their
 *  own principal and scopes, the token set directory, token files that change while the authenticator runs, tokens that
 *  are refused, tokens that never reach the log, the comparison of every entry for every token, and the configuration
 */
void
PerformMcpBearerSetTests( void );

#endif /* GUCEF_WEB_TESTAPP_TESTMCPBEARERSET_H ? */
