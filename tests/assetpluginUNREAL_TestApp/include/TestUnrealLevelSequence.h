/*
 *  assetpluginUNREAL_TestApp: Tests of the LevelSequence reader and converter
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTLEVELSEQUENCE_H
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTLEVELSEQUENCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

void PerformUnrealLevelSequenceTests( void );

/**
 *  A sequence package (UE4 517 layout) at packageName with the possessable "CameraActor": it is bound through BindingReferences to
 *  objectPath, a transform track moves it from X 0 to X 100 over the second, a float track sets CurrentFocalLength 35 and a camera cut
 *  shows it
 */
void BuildSyntheticBoundSequencePackage( const char* packageName, const char* objectPath, GUCEF::vector< GUCEF::UInt8 >& bytes );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTLEVELSEQUENCE_H ? */
