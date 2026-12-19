/*
 *  a baked reflection probe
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

#include "AssetConverterLib_CAssetReflectionProbe.h"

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

const char* const ShapeNames[] = { "sphere", "box" };
const char* const MipNames[] = { "unreal", "unity", "filament" };
const Float32 Zero3[ 3 ] = { 0.0f, 0.0f, 0.0f };

}


/*-------------------------------------------------------------------------*/

CAssetReflectionProbe::CAssetReflectionProbe( void )
    : node( -1 )
    , shape( SHAPE_SPHERE )
    , influenceRadius( 0.0f )
    , blendDistance( 0.0f )
    , boxProjection( false )
    , intensity( 1.0f )
    , averageBrightness( 0.0f )
    , priority( 0 )
    , cubeFile()
    , mips( MIPS_UNREAL )
    , prefiltered( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        boxExtents[ i ] = boxOffset[ i ] = captureOffset[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

const char*
CAssetReflectionProbe::GetShapeName( EShape shape )
{GUCEF_TRACE;

    return (UInt32) shape < 2 ? ShapeNames[ shape ] : "";
}

/*-------------------------------------------------------------------------*/

const char*
CAssetReflectionProbe::GetMipConventionName( EMipConvention mips )
{GUCEF_TRACE;

    return (UInt32) mips < 3 ? MipNames[ mips ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CAssetReflectionProbe::Serialize( CORE::CDataNode& n ) const
{GUCEF_TRACE;

    n.SetAttribute( "node", node );
    n.SetAttribute( "shape", GetShapeName( shape ) );
    CAssetValueCodec::WriteFloat( n, "influenceRadius", influenceRadius, 0.0f );
    CAssetValueCodec::WriteFloats( n, "boxExtents", boxExtents, Zero3, 3 );
    CAssetValueCodec::WriteFloats( n, "boxOffset", boxOffset, Zero3, 3 );
    CAssetValueCodec::WriteFloat( n, "blendDistance", blendDistance, 0.0f );
    CAssetValueCodec::WriteBool( n, "boxProjection", boxProjection, false );
    CAssetValueCodec::WriteFloats( n, "captureOffset", captureOffset, Zero3, 3 );
    n.SetAttribute( "intensity", intensity );
    CAssetValueCodec::WriteFloat( n, "averageBrightness", averageBrightness, 0.0f );
    CAssetValueCodec::WriteInt32( n, "priority", priority, 0 );
    n.SetAttribute( "cubeFile", cubeFile );
    n.SetAttribute( "mips", GetMipConventionName( mips ) );
    CAssetValueCodec::WriteBool( n, "prefiltered", prefiltered, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetReflectionProbe::Deserialize( const CORE::CDataNode& n )
{GUCEF_TRACE;

    *this = CAssetReflectionProbe();
    node = CAssetValueCodec::ReadInt32( n, "node", -1 );
    const CORE::CString shapeName = CAssetValueCodec::ReadString( n, "shape", CORE::CString::Empty );
    if ( shapeName == ShapeNames[ 0 ] )
        shape = SHAPE_SPHERE;
    else if ( shapeName == ShapeNames[ 1 ] )
        shape = SHAPE_BOX;
    else
        return false;
    const CORE::CString mipName = CAssetValueCodec::ReadString( n, "mips", CORE::CString::Empty );
    if ( mipName == MipNames[ 0 ] )
        mips = MIPS_UNREAL;
    else if ( mipName == MipNames[ 1 ] )
        mips = MIPS_UNITY;
    else if ( mipName == MipNames[ 2 ] )
        mips = MIPS_FILAMENT;
    else
        return false;
    influenceRadius = CAssetValueCodec::ReadFloat( n, "influenceRadius", 0.0f );
    CAssetValueCodec::ReadFloats( n, "boxExtents", boxExtents, Zero3, 3 );
    CAssetValueCodec::ReadFloats( n, "boxOffset", boxOffset, Zero3, 3 );
    blendDistance = CAssetValueCodec::ReadFloat( n, "blendDistance", 0.0f );
    boxProjection = CAssetValueCodec::ReadBool( n, "boxProjection", false );
    CAssetValueCodec::ReadFloats( n, "captureOffset", captureOffset, Zero3, 3 );
    intensity = CAssetValueCodec::ReadFloat( n, "intensity", 1.0f );
    averageBrightness = CAssetValueCodec::ReadFloat( n, "averageBrightness", 0.0f );
    priority = CAssetValueCodec::ReadInt32( n, "priority", 0 );
    cubeFile = CAssetValueCodec::ReadString( n, "cubeFile", CORE::CString::Empty );
    prefiltered = CAssetValueCodec::ReadBool( n, "prefiltered", false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetReflectionProbe::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    influenceRadius *= scale;
    blendDistance *= scale;
    for ( UInt32 i=0; i<3; ++i )
    {
        boxExtents[ i ] *= scale;
        boxOffset[ i ] *= scale;
        captureOffset[ i ] *= scale;
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetReflectionProbe::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    Float32 offset[ 3 ], capture[ 3 ], extents[ 3 ];
    for ( UInt32 r=0; r<3; ++r )
    {
        offset[ r ] = scale * ( p[ r ] * boxOffset[ 0 ] + p[ 3 + r ] * boxOffset[ 1 ] + p[ 6 + r ] * boxOffset[ 2 ] );
        capture[ r ] = scale * ( p[ r ] * captureOffset[ 0 ] + p[ 3 + r ] * captureOffset[ 1 ] + p[ 6 + r ] * captureOffset[ 2 ] );
        extents[ r ] = scale * ( ( p[ r ] != 0.0f ? boxExtents[ 0 ] : 0.0f ) + ( p[ 3 + r ] != 0.0f ? boxExtents[ 1 ] : 0.0f ) + ( p[ 6 + r ] != 0.0f ? boxExtents[ 2 ] : 0.0f ) );
    }
    for ( UInt32 r=0; r<3; ++r )
    {
        boxOffset[ r ] = offset[ r ];
        captureOffset[ r ] = capture[ r ];
        boxExtents[ r ] = extents[ r ];
    }
    influenceRadius *= scale;
    blendDistance *= scale;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
