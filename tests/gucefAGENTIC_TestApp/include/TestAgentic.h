/*
 *  gucefAGENTIC_TestApp: tests of the gucefAGENTIC module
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

#ifndef GUCEF_AGENTIC_TESTAPP_TESTAGENTIC_H
#define GUCEF_AGENTIC_TESTAPP_TESTAGENTIC_H

/** The model APIs, against replayed vendor responses */
void PerformAgenticChatModelTests( void );

/** The agent loop with the tools of an MCP server */
void PerformAgenticAgentTests( void );

/** An agent offered as a tool, and what holds once content from outside was read */
void PerformAgenticSpecialistTests( void );

/** Tasks delegated to the agents of another server, and the tools that start and follow them */
void PerformAgenticTaskTests( void );

#endif /* GUCEF_AGENTIC_TESTAPP_TESTAGENTIC_H ? */
