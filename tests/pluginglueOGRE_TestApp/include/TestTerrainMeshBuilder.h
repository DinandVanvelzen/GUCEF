/*
 *  pluginglueOGRE_TestApp: Tests of the terrain as meshes: tile indices, skirts, levels of detail, composite pages and the built tiles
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINMESHBUILDER_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINMESHBUILDER_H

/** The tests that need no Ogre systems: indices, vertices, levels of detail, composite pages */
void PerformTerrainMeshBuilderDataTests( void );

/** Runs inside the render suite: the built tiles, their levels of detail and a drawing of the composite pages */
void PerformTerrainMeshBuilderRenderTests( void );

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINMESHBUILDER_H ? */
