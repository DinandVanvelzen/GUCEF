/*
 *  pluginglueOGRENEXT_TestApp: tests of what the look does with the depth and the picture of the scene, and of the materials that read them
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTPICTUREEFFECTS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTPICTUREEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The parts of the look of a scene (COgreNextSceneLook) that use the depth and the picture of the opaque scene, on OpenGL and Vulkan, against values of the CPU:
 *  ambient occlusion, reflections, depth of field, motion blur, volumetric fog and the light below the surface; the inputs of material graphs that read
 *  the scene and the bounds of an object, cube textures, and the offset of a graph on meshes with bones and poses.
 */
void PerformOgreNextPictureEffectTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTPICTUREEFFECTS_H ? */
