/*
 *  assetpluginUNITY_TestApp: Tests of the precomputed occlusion culling data of a Unity scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYOCCLUSIONCULLING_H
#define GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYOCCLUSIONCULLING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The OcclusionCullingData of a Unity scene: the reader (text and binary form) and the import of a scene that names the
 *  data, which counts it in the notConverted node of the baked lighting and reports it as not converted
 */
void PerformUnityOcclusionCullingTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYOCCLUSIONCULLING_H ? */
