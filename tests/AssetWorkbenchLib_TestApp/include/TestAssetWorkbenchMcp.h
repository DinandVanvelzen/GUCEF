/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHMCP_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHMCP_H

/** The MCP tools of the session of the workbench, their catalogue and access policy, the inbox marshalling and the MCP host */
void PerformAssetWorkbenchMcpTests( void );

/** The animation tools of the session: rig mapping, clip search, preview, retarget, generate, edit, check and save; the real Sirchan with GUCEF_TEST_SIRCHAN_GLB */
void PerformAssetWorkbenchMcpAnimTests( void );

/** The MCP prompts of the workbench: offered per profile, checked against the tool list, walked on the real tools */
void PerformAssetWorkbenchMcpPromptTests( void );

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHMCP_H ? */
