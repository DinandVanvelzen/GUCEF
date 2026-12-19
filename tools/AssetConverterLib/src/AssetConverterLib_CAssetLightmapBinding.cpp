/*
 *  the baked lighting of one placed mesh or instance batch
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

#include "AssetConverterLib_CAssetLightmapBinding.h"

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

const Float32 DefaultScaleBias[ 4 ] = { 1.0f, 1.0f, 0.0f, 0.0f };
const Float32 DefaultCoefficientScale[ 16 ] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
const Float32 DefaultCoefficientAdd[ 16 ] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
const Float32 DefaultInvPenumbra[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };

void
SetDefaults( Float32* values, const Float32* defaults, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = defaults[ i ];
}

}


/*-------------------------------------------------------------------------*/

CAssetLightmapBinding::CAssetLightmapBinding( void )
    : node( -1 )
    , instanceBatch( -1 )
    , lod( 0 )
    , page( -1 )
    , uvSet( 1 )
    , shadowPage( -1 )
    , instanceBiases()
    , usesProbes( false )
{GUCEF_TRACE;

    SetDefaults( scaleBias, DefaultScaleBias, 4 );
    SetDefaults( &coefficientScale[ 0 ][ 0 ], DefaultCoefficientScale, 16 );
    SetDefaults( &coefficientAdd[ 0 ][ 0 ], DefaultCoefficientAdd, 16 );
    SetDefaults( shadowScaleBias, DefaultScaleBias, 4 );
    SetDefaults( invPenumbraSize, DefaultInvPenumbra, 4 );
    for ( UInt32 i=0; i<4; ++i )
        shadowChannelLight[ i ] = -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetLightmapBinding::GetInstanceBiasCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( instanceBiases.size() / 4 );
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightmapBinding::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( node < 0 && instanceBatch < 0 )
    {
        problem = "the binding is of neither a node nor an instance batch";
        return false;
    }
    if ( node >= 0 && instanceBatch >= 0 )
    {
        problem = "the binding is of a node and of an instance batch";
        return false;
    }
    if ( 0 != ( instanceBiases.size() % 4 ) )
    {
        problem = "the instance biases are not a multiple of 4 values";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightmapBinding::Serialize( CORE::CDataNode& n ) const
{GUCEF_TRACE;

    n.SetAttribute( "node", node );
    n.SetAttribute( "instanceBatch", instanceBatch );
    CAssetValueCodec::WriteInt32( n, "lod", lod, 0 );
    n.SetAttribute( "page", page );
    CAssetValueCodec::WriteFloats( n, "scaleBias", scaleBias, DefaultScaleBias, 4 );
    CAssetValueCodec::WriteUInt32( n, "uvSet", uvSet, 1 );
    CAssetValueCodec::WriteFloats( n, "coefficientScale", &coefficientScale[ 0 ][ 0 ], DefaultCoefficientScale, 16 );
    CAssetValueCodec::WriteFloats( n, "coefficientAdd", &coefficientAdd[ 0 ][ 0 ], DefaultCoefficientAdd, 16 );
    n.SetAttribute( "shadowPage", shadowPage );
    CAssetValueCodec::WriteFloats( n, "shadowScaleBias", shadowScaleBias, DefaultScaleBias, 4 );
    GUCEF::vector< Int32 > channels( shadowChannelLight, shadowChannelLight + 4 );
    CAssetValueCodec::WriteInt32s( n, "shadowChannelLight", channels );
    CAssetValueCodec::WriteFloats( n, "invPenumbraSize", invPenumbraSize, DefaultInvPenumbra, 4 );
    n.SetAttribute( "instanceBiasCount", (UInt32) instanceBiases.size() );
    CAssetValueCodec::WriteBool( n, "usesProbes", usesProbes, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLightmapBinding::Deserialize( const CORE::CDataNode& n )
{GUCEF_TRACE;

    *this = CAssetLightmapBinding();
    node = CAssetValueCodec::ReadInt32( n, "node", -1 );
    instanceBatch = CAssetValueCodec::ReadInt32( n, "instanceBatch", -1 );
    lod = CAssetValueCodec::ReadInt32( n, "lod", 0 );
    page = CAssetValueCodec::ReadInt32( n, "page", -1 );
    CAssetValueCodec::ReadFloats( n, "scaleBias", scaleBias, DefaultScaleBias, 4 );
    uvSet = CAssetValueCodec::ReadUInt32( n, "uvSet", 1 );
    CAssetValueCodec::ReadFloats( n, "coefficientScale", &coefficientScale[ 0 ][ 0 ], DefaultCoefficientScale, 16 );
    CAssetValueCodec::ReadFloats( n, "coefficientAdd", &coefficientAdd[ 0 ][ 0 ], DefaultCoefficientAdd, 16 );
    shadowPage = CAssetValueCodec::ReadInt32( n, "shadowPage", -1 );
    CAssetValueCodec::ReadFloats( n, "shadowScaleBias", shadowScaleBias, DefaultScaleBias, 4 );
    GUCEF::vector< Int32 > channels;
    CAssetValueCodec::ReadInt32s( n, "shadowChannelLight", channels );
    for ( UInt32 i=0; i<4 && i<channels.size(); ++i )
        shadowChannelLight[ i ] = channels[ i ];
    CAssetValueCodec::ReadFloats( n, "invPenumbraSize", invPenumbraSize, DefaultInvPenumbra, 4 );
    usesProbes = CAssetValueCodec::ReadBool( n, "usesProbes", false );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
