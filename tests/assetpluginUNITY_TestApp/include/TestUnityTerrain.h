/*
 *  assetpluginUNITY_TestApp: Tests of the terrain of Unity: TerrainData, layers and the Terrain component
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYTERRAIN_H
#define GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYTERRAIN_H

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The TerrainData reader: heights, holes, layers, alpha textures, detail density and trees of binary and text files */
void PerformUnityTerrainDataTests( void );

/**
 *  A binary SerializedFile with a GameObject "BinGround" at (3, 4, 5), its Terrain and the TerrainData of 3 x 3 heights, 2 layers on
 *  one alpha texture and one hole, all in the one file
 */
GUCEF::vector< GUCEF::UInt8 > MakeBinaryTerrainScene( void );

/** The material template of a Terrain and the mapping of a TerrainLayer or SplatPrototype to a material and the surface members of a terrain layer */
void PerformUnityTerrainLayerTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYTERRAIN_H ? */
