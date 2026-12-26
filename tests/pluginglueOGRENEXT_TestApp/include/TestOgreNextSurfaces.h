/*
 *  pluginglueOGRENEXT_TestApp: tests of the surfaces with layers and those that flow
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTSURFACES_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTSURFACES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The surfaces with layers (COgreNextLayeredSurface) and those that flow (COgreNextFlowSurface) on OpenGL and Vulkan: what they show, that the lights, shadows, decals, fog and occlusion of the other materials work on them, and that both renderers show the same */
void PerformOgreNextSurfaceTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTSURFACES_H ? */
