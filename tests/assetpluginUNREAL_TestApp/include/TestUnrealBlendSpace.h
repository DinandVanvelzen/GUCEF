/*
 *  assetpluginUNREAL_TestApp: Tests of the BlendSpace reader and converter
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTBLENDSPACE_H
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTBLENDSPACE_H

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void PerformUnrealBlendSpaceTests( void );

/** Writes a UE 5 BlendSpace1D package (Idle at 0, Walk at 150, Run at 300, axis Speed) with the object name given to the work folder */
bool WriteTestBlendSpaceWorkFile( const char* objectName, const GUCEF::CORE::CString& relativePath );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTBLENDSPACE_H ? */
