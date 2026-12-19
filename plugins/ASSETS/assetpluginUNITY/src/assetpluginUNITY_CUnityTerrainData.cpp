/*
 *  assetpluginUNITY: the contents of a TerrainData asset of Unity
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginUNITY_CUnityTerrainData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityTerrainData::SLayer::SLayer( void )
    : terrainLayer()
    , isLegacySplat( false )
    , legacySplat( "splat", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityTerrainData::SDetailPrototype::SDetailPrototype( void )
    : prototype()
    , texture()
    , usePrototypeMesh( true )
    , renderMode( 0 )
    , minWidth( 1.0f )
    , maxWidth( 1.0f )
    , minHeight( 1.0f )
    , maxHeight( 1.0f )
    , noiseSeed( 0 )
    , noiseSpread( 0.0f )
    , useInstancing( false )
    , holeTestRadius( 0.0f )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        healthyColour[ i ] = dryColour[ i ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

CUnityTerrainData::STreePrototype::STreePrototype( void )
    : prefab()
    , bendFactor( 0.0f )
    , navMeshLod( 0 )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityTerrainData::STreeInstance::STreeInstance( void )
    : widthScale( 1.0f )
    , heightScale( 1.0f )
    , rotation( 0.0f )
    , colour( 0xFFFFFFFFu )
    , lightmapColour( 0xFFFFFFFFu )
    , prototype( 0 )
{GUCEF_TRACE;

    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnityTerrainData::CUnityTerrainData( void )
    : name()
    , resolution( 0 )
    , heights()
    , holes()
    , alphamapResolution( 0 )
    , layers()
    , weights()
    , detailResolution( 0 )
    , detailScatterMode( 0 )
    , detailPrototypes()
    , detailDensity()
    , wavingGrassStrength( 0.0f )
    , wavingGrassAmount( 0.0f )
    , wavingGrassSpeed( 0.0f )
    , treePrototypes()
    , trees()
{GUCEF_TRACE;

    scale[ 0 ] = scale[ 1 ] = scale[ 2 ] = 1.0f;
    wavingGrassTint[ 0 ] = wavingGrassTint[ 1 ] = wavingGrassTint[ 2 ] = wavingGrassTint[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CUnityTerrainData::GetSize( Float32 size[ 3 ] ) const
{GUCEF_TRACE;

    const Float32 quads = resolution > 1 ? (Float32) ( resolution - 1 ) : 0.0f;
    size[ 0 ] = quads * scale[ 0 ];
    size[ 1 ] = scale[ 1 ];
    size[ 2 ] = quads * scale[ 2 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
