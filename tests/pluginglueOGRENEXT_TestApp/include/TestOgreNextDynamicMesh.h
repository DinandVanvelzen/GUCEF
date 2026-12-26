/*
 *  pluginglueOGRENEXT_TestApp: tests of the meshes that change while they are drawn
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTDYNAMICMESH_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTDYNAMICMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The meshes that are replaced while they are drawn (COgreNextDynamicMesh, COgreNextDynamicMeshData), the maps that send what changed (COgreNextRegionTexture) and the bytes of a frame (COgreNextUploadQueue), on OpenGL and Vulkan */
void PerformOgreNextDynamicMeshTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTDYNAMICMESH_H ? */
