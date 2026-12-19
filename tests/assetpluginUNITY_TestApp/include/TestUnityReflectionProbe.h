/*
 *  assetpluginUNITY_TestApp: Tests of the ReflectionProbe components of a Unity scene and the baked captures they use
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYREFLECTIONPROBE_H
#define GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYREFLECTIONPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  ReflectionProbe components: the baked and custom probes with their box, blending and capture, the probes that are refused by
 *  name (realtime, sphere type, no capture, hierarchies a node cannot undo), the node that undoes a rotation and a scale, the
 *  linking of the cubes of the lighting data, and a prefab asset
 */
void PerformUnityReflectionProbeTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYREFLECTIONPROBE_H ? */
