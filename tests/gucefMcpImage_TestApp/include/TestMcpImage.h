/*
 *  gucefMcpImage_TestApp: tests of gucefMcpImage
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

#ifndef GUCEF_MCPIMAGE_TESTAPP_TESTMCPIMAGE_H
#define GUCEF_MCPIMAGE_TESTAPP_TESTMCPIMAGE_H

/** The client of sd-server against a fake server: the job it sends, waiting for it, failures */
void PerformMcpImageGeneratorTests( void );

/** The MCP tool with a fake generator, used by an agent with a fake model: the picture becomes an attachment */
void PerformMcpImageToolTests( void );

#endif /* GUCEF_MCPIMAGE_TESTAPP_TESTMCPIMAGE_H ? */
