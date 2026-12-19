/*
 *  pluginglueOGRE_TestApp: Tests of the terrain surface of the terrain definitions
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINSURFACE_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The drawing of terrains built from terrain definitions (CTerrainBuilder with CGupTerrainMaterialGenerator), with the
 *  Ogre systems of PerformSceneLookRenderTests: the generator and its layer declaration, holes, the height transition
 *  blend, layer offsets and rotations, the continuity of the layers over a page border and the metallic surface
 */
void PerformTerrainSurfaceRenderTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTERRAINSURFACE_H ? */
