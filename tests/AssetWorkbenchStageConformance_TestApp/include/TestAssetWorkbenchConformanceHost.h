/*
 *  AssetWorkbenchStageConformance_TestApp: Test application for what every stage backend of the asset workbench has to do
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


#ifndef ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_HOST_H
#define ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_HOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The cook targets whose stage backend registered itself when the stage plugins of the test bootstrap file loaded, in the
 *  order they registered
 */
void GetRegisteredTestTargets( GUCEF::CORE::CString::StringVector& targets );

/** Makes the backend of the cook target the one that GetTestBackend() and GetMainTestWindow() answer for; false when it has none */
bool SetTestTarget( const GUCEF::CORE::CString& cookTarget );

/**
 *  Whether the backend of the target can be used for windows, with the reason when not. A target that is not usable is skipped
 *  by the suites that need windows
 */
bool IsTestTargetUsable( const GUCEF::CORE::CString& cookTarget, GUCEF::CORE::CString& problem );

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_HOST_H ? */
