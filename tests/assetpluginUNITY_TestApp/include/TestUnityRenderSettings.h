/*
 *  assetpluginUNITY_TestApp: Tests of the RenderSettings, the DecalProjector components and the lights of a Unity scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYRENDERSETTINGS_H
#define GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYRENDERSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The RenderSettings of a scene (fog, ambient light, skybox, custom reflection, sun), the DecalProjector components of URP and
 *  HDRP with their decal materials, the HDRP light units and area lights, the units of lighting by render pipeline, global volumes
 *  with a weight below 1 and the default volume profile of HDRP. All of it from synthetic projects.
 */
void PerformUnityRenderSettingsTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYRENDERSETTINGS_H ? */
