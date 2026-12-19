/*
 *  a field of baked light probes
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

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#include "AssetConverterLib_CAssetLightProbeField.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const KindNames[] = { "tetrahedra", "bricks", "samples", "grid" };
const Float32 Zero3[ 3 ] = { 0.0f, 0.0f, 0.0f };

void
ScaleValues( CAssetLightProbeField::TFloatVector& values, Float32 scale )
{
    for ( size_t i=0; i<values.size(); ++i )
        values[ i ] *= scale;
}

void
ConvertVectors( CAssetLightProbeField::TFloatVector& values, const Float32 p[ 9 ], Float32 scale )
{
    for ( size_t i=0; i+2<values.size(); i+=3 )
    {
        Float32 out[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            out[ r ] = scale * ( p[ r ] * values[ i ] + p[ 3 + r ] * values[ i + 1 ] + p[ 6 + r ] * values[ i + 2 ] );
        values[ i ] = out[ 0 ];
        values[ i + 1 ] = out[ 1 ];
        values[ i + 2 ] = out[ 2 ];
    }
}

void
WriteInts( CORE::CDataNode& node, const char* name, const Int32* values, UInt32 count )
{
    bool isZero = true;
    for ( UInt32 i=0; i<count; ++i )
        if ( 0 != values[ i ] )
            isZero = false;
    if ( isZero )
        return;
    GUCEF::vector< Int32 > list( values, values + count );
    CAssetValueCodec::WriteInt32s( node, name, list );
}

void
ReadInts( const CORE::CDataNode& node, const char* name, Int32* values, UInt32 count )
{
    GUCEF::vector< Int32 > list;
    CAssetValueCodec::ReadInt32s( node, name, list );
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = i < list.size() ? list[ i ] : 0;
}

}


/*-------------------------------------------------------------------------*/

CAssetLightProbeField::CAssetLightProbeField( void )
    : kind( KIND_TETRAHEDRA )
    , sourceAxes()
    , positions()
    , sh()
    , tetrahedra()
    , tetraMatrices()
    , hullRays()
    , sampleRadii()
    , brickSize( 0 )
    , bricksFile()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        boundsMin[ i ] = boundsMax[ i ] = 0.0f;
        indirectionDims[ i ] = brickDataDims[ i ] = gridDims[ i ] = 0;
    }
}

/*-------------------------------------------------------------------------*/

const char*
CAssetLightProbeField::GetKindName( EKind kind )
{GUCEF_TRACE;

    return (UInt32) kind < 4 ? KindNames[ kind ] : "";
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetLightProbeField::GetProbeCount( void ) const
{GUCEF_TRACE;

    if ( KIND_BRICKS == kind )
    {
        if ( indirectionDims[ 0 ] < 0 || indirectionDims[ 1 ] < 0 || indirectionDims[ 2 ] < 0 )
            return 0;
        return (UInt32) indirectionDims[ 0 ] * (UInt32) indirectionDims[ 1 ] * (UInt32) indirectionDims[ 2 ];
    }
    return (UInt32) ( positions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightProbeField::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( KIND_BRICKS == kind )
    {
        if ( !positions.empty() || !sh.empty() )
        {
            problem = "a brick field keeps its data in the bricks file and has no positions or coefficients";
            return false;
        }
        return true;
    }
    if ( 0 != ( positions.size() % 3 ) )
    {
        problem = "the positions are not a multiple of 3 values";
        return false;
    }
    if ( sh.size() != ( positions.size() / 3 ) * 27 )
    {
        problem = "the coefficients are not 27 values per probe";
        return false;
    }
    if ( KIND_TETRAHEDRA == kind )
    {
        if ( 0 != ( tetrahedra.size() % 8 ) )
        {
            problem = "the tetrahedra are not a multiple of 8 values (4 probes and 4 neighbours)";
            return false;
        }
        if ( tetraMatrices.size() != ( tetrahedra.size() / 8 ) * 12 )
        {
            problem = "the tetrahedra matrices are not 12 values per cell";
            return false;
        }
        const Int32 probeCount = (Int32) ( positions.size() / 3 );
        const Int32 cellCount = (Int32) ( tetrahedra.size() / 8 );
        for ( size_t c=0; c<(size_t) cellCount; ++c )
        {
            for ( UInt32 i=0; i<4; ++i )
                if ( tetrahedra[ c * 8 + i ] < 0 || tetrahedra[ c * 8 + i ] >= probeCount )
                {
                    problem = "a tetrahedron names a probe that does not exist";
                    return false;
                }
            for ( UInt32 i=4; i<8; ++i )
                if ( tetrahedra[ c * 8 + i ] >= cellCount )
                {
                    problem = "a tetrahedron names a neighbour that does not exist";
                    return false;
                }
        }
        if ( 0 != ( hullRays.size() % 3 ) )
        {
            problem = "the hull rays are not a multiple of 3 values";
            return false;
        }
    }
    if ( KIND_SAMPLES == kind && sampleRadii.size() != positions.size() / 3 )
    {
        problem = "the sample radii are not one per sample";
        return false;
    }
    if ( KIND_GRID == kind )
    {
        if ( gridDims[ 0 ] <= 0 || gridDims[ 1 ] <= 0 || gridDims[ 2 ] <= 0 ||
             (size_t) gridDims[ 0 ] * (size_t) gridDims[ 1 ] * (size_t) gridDims[ 2 ] != positions.size() / 3 )
        {
            problem = "the grid dimensions do not match the number of probes";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightProbeField::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "kind", GetKindName( kind ) );
    node.SetAttribute( "sourceAxes", sourceAxes );
    node.SetAttribute( "positionCount", (UInt32) ( positions.size() / 3 ) );
    node.SetAttribute( "shCount", (UInt32) sh.size() );
    node.SetAttribute( "tetrahedronCount", (UInt32) ( tetrahedra.size() / 8 ) );
    node.SetAttribute( "tetraMatrixCount", (UInt32) tetraMatrices.size() );
    node.SetAttribute( "hullRayCount", (UInt32) ( hullRays.size() / 3 ) );
    node.SetAttribute( "sampleRadiusCount", (UInt32) sampleRadii.size() );
    CAssetValueCodec::WriteFloats( node, "boundsMin", boundsMin, Zero3, 3 );
    CAssetValueCodec::WriteFloats( node, "boundsMax", boundsMax, Zero3, 3 );
    WriteInts( node, "indirectionDims", indirectionDims, 3 );
    CAssetValueCodec::WriteInt32( node, "brickSize", brickSize, 0 );
    WriteInts( node, "brickDataDims", brickDataDims, 3 );
    WriteInts( node, "gridDims", gridDims, 3 );
    CAssetValueCodec::WriteString( node, "bricksFile", bricksFile, CORE::CString::Empty );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightProbeField::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CAssetLightProbeField();
    const CORE::CString kindName = CAssetValueCodec::ReadString( node, "kind", CORE::CString::Empty );
    bool found = false;
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( kindName == KindNames[ i ] )
        {
            kind = (EKind) i;
            found = true;
        }
    }
    if ( !found )
        return false;
    sourceAxes = CAssetValueCodec::ReadString( node, "sourceAxes", CORE::CString::Empty );
    CAssetValueCodec::ReadFloats( node, "boundsMin", boundsMin, Zero3, 3 );
    CAssetValueCodec::ReadFloats( node, "boundsMax", boundsMax, Zero3, 3 );
    ReadInts( node, "indirectionDims", indirectionDims, 3 );
    brickSize = CAssetValueCodec::ReadInt32( node, "brickSize", 0 );
    ReadInts( node, "brickDataDims", brickDataDims, 3 );
    ReadInts( node, "gridDims", gridDims, 3 );
    bricksFile = CAssetValueCodec::ReadString( node, "bricksFile", CORE::CString::Empty );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetLightProbeField::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    ScaleValues( positions, scale );
    ScaleValues( hullRays, scale );
    ScaleValues( sampleRadii, scale );
    for ( size_t c=0; c+11<tetraMatrices.size(); c+=12 )
        for ( UInt32 row=0; row<3; ++row )
            for ( UInt32 column=0; column<3; ++column )
                tetraMatrices[ c + row * 4 + column ] /= scale;
    for ( UInt32 i=0; i<3; ++i )
    {
        boundsMin[ i ] *= scale;
        boundsMax[ i ] *= scale;
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetLightProbeField::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    ConvertVectors( positions, p, scale );
    ConvertVectors( hullRays, p, scale );
    ScaleValues( sampleRadii, scale );

    // barycentric = M3 x + t with x = P^T q / scale: the rows of M3 follow the columns of P, the translation stays
    for ( size_t c=0; c+11<tetraMatrices.size(); c+=12 )
    {
        for ( UInt32 row=0; row<3; ++row )
        {
            Float32 out[ 3 ];
            for ( UInt32 k=0; k<3; ++k )
                out[ k ] = ( p[ 0 + k ] * tetraMatrices[ c + row * 4 + 0 ] + p[ 3 + k ] * tetraMatrices[ c + row * 4 + 1 ] + p[ 6 + k ] * tetraMatrices[ c + row * 4 + 2 ] ) / scale;
            for ( UInt32 k=0; k<3; ++k )
                tetraMatrices[ c + row * 4 + k ] = out[ k ];
        }
    }

    if ( KIND_GRID == kind )
    {
        Float32 a[ 3 ], b[ 3 ];
        Int32 dims[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
        {
            a[ r ] = scale * ( p[ r ] * boundsMin[ 0 ] + p[ 3 + r ] * boundsMin[ 1 ] + p[ 6 + r ] * boundsMin[ 2 ] );
            b[ r ] = scale * ( p[ r ] * boundsMax[ 0 ] + p[ 3 + r ] * boundsMax[ 1 ] + p[ 6 + r ] * boundsMax[ 2 ] );
            dims[ r ] = ( p[ r ] != 0.0f ? gridDims[ 0 ] : 0 ) + ( p[ 3 + r ] != 0.0f ? gridDims[ 1 ] : 0 ) + ( p[ 6 + r ] != 0.0f ? gridDims[ 2 ] : 0 );
        }
        for ( UInt32 r=0; r<3; ++r )
        {
            boundsMin[ r ] = a[ r ] < b[ r ] ? a[ r ] : b[ r ];
            boundsMax[ r ] = a[ r ] < b[ r ] ? b[ r ] : a[ r ];
            gridDims[ r ] = dims[ r ];
        }
    }
    else
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            boundsMin[ i ] *= scale;
            boundsMax[ i ] *= scale;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
