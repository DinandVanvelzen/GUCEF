/*
 *  AssetConverterLib: a volume that a runtime virtual texture covers (world height and surface of a terrain)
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

#include <math.h>

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#include "AssetConverterLib_CAssetRuntimeVirtualTextureVolume.h"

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

CAssetRuntimeVirtualTextureVolume::CAssetRuntimeVirtualTextureVolume( void )
    : name()
    , node( -1 )
    , kind( KIND_WORLD_HEIGHT )
    , terrainNode( -1 )
    , levels( 0 )
    , resolution( 0 )
    , firstLevelSide( 0.0f )
    , mipCount( 0 )
    , isCompressed( true )
    , extras( "extras" )
{GUCEF_TRACE;

    size[ 0 ] = size[ 1 ] = size[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRuntimeVirtualTextureVolume::HasWorldHeight( void ) const
{GUCEF_TRACE;

    return KIND_SURFACE != kind;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRuntimeVirtualTextureVolume::HasSurface( void ) const
{GUCEF_TRACE;

    return KIND_WORLD_HEIGHT != kind;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRuntimeVirtualTextureVolume::GetKindName( EKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case KIND_SURFACE:                      return "surface";
        case KIND_WORLD_HEIGHT_AND_SURFACE:     return "worldHeight+surface";
        default:                                return "worldHeight";
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetRuntimeVirtualTextureVolume::Serialize( CORE::CDataNode& data ) const
{GUCEF_TRACE;

    const CAssetRuntimeVirtualTextureVolume d;
    typedef CAssetValueCodec C;

    data.SetAttribute( "name", name );
    data.SetAttribute( "node", node );
    C::WriteFloats( data, "size", size, d.size, 3 );
    data.SetAttribute( "kind", GetKindName( kind ) );
    C::WriteInt32( data, "terrainNode", terrainNode, d.terrainNode );
    C::WriteUInt32( data, "levels", levels, d.levels );
    C::WriteUInt32( data, "resolution", resolution, d.resolution );
    C::WriteFloat( data, "firstLevelSide", firstLevelSide, d.firstLevelSide );
    C::WriteUInt32( data, "mips", mipCount, d.mipCount );
    C::WriteBool( data, "compressed", isCompressed, d.isCompressed );
    if ( extras.HasChildren() || 0 != extras.GetAttCount() )
    {
        CORE::CDataNode copy( extras );
        copy.SetName( "extras" );
        data.AddChild( copy );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRuntimeVirtualTextureVolume::Deserialize( const CORE::CDataNode& data )
{GUCEF_TRACE;

    const CAssetRuntimeVirtualTextureVolume d;
    typedef CAssetValueCodec C;
    *this = d;

    name = C::ReadString( data, "name", CORE::CString::Empty );
    node = C::ReadInt32( data, "node", d.node );
    C::ReadFloats( data, "size", size, d.size, 3 );
    const CORE::CString kindName = C::ReadString( data, "kind", "worldHeight" );
    bool known = true;
    if ( "surface" == kindName )
        kind = KIND_SURFACE;
    else
    if ( "worldHeight+surface" == kindName )
        kind = KIND_WORLD_HEIGHT_AND_SURFACE;
    else
    if ( "worldHeight" == kindName )
        kind = KIND_WORLD_HEIGHT;
    else
        known = false;
    terrainNode = C::ReadInt32( data, "terrainNode", d.terrainNode );
    levels = C::ReadUInt32( data, "levels", d.levels );
    resolution = C::ReadUInt32( data, "resolution", d.resolution );
    firstLevelSide = C::ReadFloat( data, "firstLevelSide", d.firstLevelSide );
    mipCount = C::ReadUInt32( data, "mips", d.mipCount );
    isCompressed = C::ReadBool( data, "compressed", d.isCompressed );
    const CORE::CDataNode* child = data.FindChild( "extras" );
    if ( GUCEF_NULL != child )
    {
        extras = *child;
        extras.SetName( "extras" );
    }
    return known;
}

/*-------------------------------------------------------------------------*/

void
CAssetRuntimeVirtualTextureVolume::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        size[ i ] *= scale;
    firstLevelSide *= scale;
}

/*-------------------------------------------------------------------------*/

void
CAssetRuntimeVirtualTextureVolume::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    // p is column major: column j holds the image of the source axis j
    Float32 converted[ 3 ] = { 0.0f, 0.0f, 0.0f };
    for ( UInt32 j=0; j<3; ++j )
        for ( UInt32 r=0; r<3; ++r )
            converted[ r ] += (Float32) fabs( p[ j * 3 + r ] ) * size[ j ];
    for ( UInt32 i=0; i<3; ++i )
        size[ i ] = converted[ i ];
    ScaleDistances( scale );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
