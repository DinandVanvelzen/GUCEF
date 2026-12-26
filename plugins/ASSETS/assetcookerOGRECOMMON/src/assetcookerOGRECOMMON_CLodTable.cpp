/*
 *  assetcookerOGRECOMMON: the levels of detail of cooked meshes: their switch values and the tables they come from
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

#include <algorithm>
#include <math.h>

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#include "assetcookerOGRECOMMON_CLodTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float64 QuarterPi = 0.78539816339744830962;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsNearer( const CLodLevel& a, const CLodLevel& b )
{GUCEF_TRACE;

    return a.GetScreenRelativeHeight() > b.GetScreenRelativeHeight();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float32
CLodTable::ToStrategyValue( Float32 screenRelativeHeight, Float32 lodBias )
{GUCEF_TRACE;

    const Float64 height = (Float64) screenRelativeHeight * pow( 2.0, -(Float64) lodBias );
    return (Float32) ( QuarterPi * height * height );
}

/*-------------------------------------------------------------------------*/

void
CLodTable::SortByHeight( TLevelVector& levels )
{GUCEF_TRACE;

    std::stable_sort( levels.begin(), levels.end(), IsNearer );
}

/*-------------------------------------------------------------------------*/

void
CLodTable::ReadReductionTable( const CORE::CDataNode& lodSettings, TLevelVector& levels, CORE::CString& method )
{GUCEF_TRACE;

    levels.clear();
    method = lodSettings.GetAttributeValueOrChildValueByName( "method" ).AsString();
    if ( method.IsNULLOrEmpty() )
        method = "proportional";
    const CORE::CDataNode* table = lodSettings.FindChild( "levels" );
    if ( GUCEF_NULL != table )
    {
        CORE::CDataNode::const_iterator i = table->ConstBegin();
        while ( i != table->ConstEnd() )
        {
            CLodLevel level;
            level.SetScreenRelativeHeight( (*i)->GetAttributeValueOrChildValueByName( "screenRelativeHeight" ).AsFloat32( 0.0f ) );
            level.SetReduction( (*i)->GetAttributeValueOrChildValueByName( "reduction" ).AsFloat32( 0.0f ) );
            if ( level.GetScreenRelativeHeight() > 0.0f && level.GetReduction() > 0.0f )
                levels.push_back( level );
            ++i;
        }
    }
    if ( levels.empty() )
    {
        CLodLevel level;
        level.SetScreenRelativeHeight( 0.25f );
        level.SetReduction( 0.5f );
        levels.push_back( level );
        level.SetScreenRelativeHeight( 0.1f );
        level.SetReduction( 0.8f );
        levels.push_back( level );
    }
    SortByHeight( levels );
}

/*-------------------------------------------------------------------------*/

Float32
CLodTable::UnrealAutoScreenSize( Float32 maxDeviation, Float32 pixelError, Float32 sphereRadius )
{GUCEF_TRACE;

    if ( maxDeviation <= 0.0f || pixelError <= 0.0f || sphereRadius <= 0.0f )
        return 1.0f;
    const Float64 viewDistance = (Float64) maxDeviation * 960.0 / (Float64) pixelError;
    const Float64 projection00 = 1.0 / tan( 0.78539816339744830962 );
    const Float64 projection11 = projection00 * 1920.0 / 1080.0;
    const Float64 multiple = std::max( 0.5 * projection00, 0.5 * projection11 );
    const Float64 distance = viewDistance + (Float64) sphereRadius;
    const Float64 size = 2.0 * multiple * (Float64) sphereRadius / std::max( 1.0, distance );
    return (Float32) std::min( 1.0, size );
}

/*-------------------------------------------------------------------------*/

Float32
CLodTable::AuthoredLevelHeight( const ASSETCONVERTER::CAssetMesh& first, const ASSETCONVERTER::CAssetMesh& level, Float32 pixelError, Float32 unitsToCentimetres )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > referencePositions, surfacePositions;
    GUCEF::vector< UInt32 > surfaceIndices;
    for ( size_t s=0; s<first.subMeshes.size(); ++s )
        referencePositions.insert( referencePositions.end(), first.subMeshes[ s ].m_positions.begin(), first.subMeshes[ s ].m_positions.end() );
    for ( size_t s=0; s<level.subMeshes.size(); ++s )
    {
        const UInt32 offset = (UInt32) ( surfacePositions.size() / 3 );
        surfacePositions.insert( surfacePositions.end(), level.subMeshes[ s ].m_positions.begin(), level.subMeshes[ s ].m_positions.end() );
        for ( size_t i=0; i<level.subMeshes[ s ].m_indices.size(); ++i )
            surfaceIndices.push_back( offset + level.subMeshes[ s ].m_indices[ i ] );
    }
    if ( referencePositions.size() < 3 || surfacePositions.size() < 3 || surfaceIndices.size() < 3 )
        return 1.0f;
    const Float32 deviation = ASSETCONVERTER::CSurfaceDeviation::Compute( &referencePositions[ 0 ], (UInt32) ( referencePositions.size() / 3 ), &surfacePositions[ 0 ], (UInt32) ( surfacePositions.size() / 3 ), &surfaceIndices[ 0 ], (UInt32) surfaceIndices.size() );
    if ( deviation < 0.0f )
        return 1.0f;
    Float32 minimum[ 3 ] = { referencePositions[ 0 ], referencePositions[ 1 ], referencePositions[ 2 ] };
    Float32 maximum[ 3 ] = { minimum[ 0 ], minimum[ 1 ], minimum[ 2 ] };
    for ( size_t v=1; v<referencePositions.size() / 3; ++v )
        for ( UInt32 c=0; c<3; ++c )
        {
            minimum[ c ] = std::min( minimum[ c ], referencePositions[ v*3+c ] );
            maximum[ c ] = std::max( maximum[ c ], referencePositions[ v*3+c ] );
        }
    const Float32 radius = 0.5f * sqrtf( ( maximum[ 0 ] - minimum[ 0 ] ) * ( maximum[ 0 ] - minimum[ 0 ] ) + ( maximum[ 1 ] - minimum[ 1 ] ) * ( maximum[ 1 ] - minimum[ 1 ] ) + ( maximum[ 2 ] - minimum[ 2 ] ) * ( maximum[ 2 ] - minimum[ 2 ] ) );
    return UnrealAutoScreenSize( deviation * unitsToCentimetres, pixelError, radius * unitsToCentimetres );
}

/*-------------------------------------------------------------------------*/

void
CLodTable::NaniteChain( UInt32 triangleCount, Float32 pixelError, UInt32 minTriangles, UInt32 maxLevels, ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& chain )
{GUCEF_TRACE;

    chain.clear();
    Float64 triangles = (Float64) triangleCount;
    for ( UInt32 level=1; level<=maxLevels && triangles >= (Float64) minTriangles; ++level )
    {
        ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel entry;
        entry.lodIndex = level;
        entry.baseLevel = level - 1;
        entry.percentTriangles = 0.5f;
        entry.percentVertices = 1.0f;
        entry.pixelError = pixelError;
        entry.criterion = "triangles";
        chain.push_back( entry );
        triangles *= 0.5;
    }
}

/*-------------------------------------------------------------------------*/

void
CLodTable::MatchValues( const TFloatVector& values, const TFloatVector& expected, TUInt32Vector& matches )
{GUCEF_TRACE;

    matches.assign( values.size(), (UInt32) expected.size() );
    GUCEF::vector< UInt8 > used( expected.size(), 0 );
    for ( size_t v=0; v<values.size(); ++v )
    {
        size_t best = expected.size();
        Float64 bestDistance = 0.0;
        for ( size_t e=0; e<expected.size(); ++e )
        {
            if ( 0 != used[ e ] )
                continue;
            const Float64 wanted = (Float64) expected[ e ];
            const Float64 distance = fabs( wanted - (Float64) values[ v ] ) / ( wanted > 1.0e-12 ? wanted : 1.0e-12 );
            if ( best == expected.size() || distance < bestDistance )
            {
                best = e;
                bestDistance = distance;
            }
        }
        if ( best < expected.size() )
        {
            used[ best ] = 1;
            matches[ v ] = (UInt32) best;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CLodTable::SelectLevels( const TLevelVector& sourceLevels, const TFloatVector& values, Float32 lodBias, TLevelVector& selected )
{GUCEF_TRACE;

    TLevelVector levels( sourceLevels );
    SortByHeight( levels );
    TFloatVector expected;
    for ( size_t l=0; l<levels.size(); ++l )
        expected.push_back( ToStrategyValue( levels[ l ].GetScreenRelativeHeight(), lodBias ) );
    TUInt32Vector matches;
    MatchValues( values, expected, matches );
    selected.clear();
    for ( size_t v=0; v<matches.size(); ++v )
        if ( matches[ v ] < levels.size() )
            selected.push_back( levels[ matches[ v ] ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
