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
    : m_name()
    , m_node( -1 )
    , m_kind( KIND_WORLD_HEIGHT )
    , m_terrainNode( -1 )
    , m_levels( 0 )
    , m_resolution( 0 )
    , m_firstLevelSide( 0.0f )
    , m_mipCount( 0 )
    , m_isCompressed( true )
    , m_extras( "extras" )
{GUCEF_TRACE;

    m_size[ 0 ] = m_size[ 1 ] = m_size[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRuntimeVirtualTextureVolume::HasWorldHeight( void ) const
{GUCEF_TRACE;

    return KIND_SURFACE != m_kind;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRuntimeVirtualTextureVolume::HasSurface( void ) const
{GUCEF_TRACE;

    return KIND_WORLD_HEIGHT != m_kind;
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

    data.SetAttribute( "name", m_name );
    data.SetAttribute( "node", m_node );
    C::WriteFloats( data, "size", m_size, d.m_size, 3 );
    data.SetAttribute( "kind", GetKindName( m_kind ) );
    C::WriteInt32( data, "terrainNode", m_terrainNode, d.m_terrainNode );
    C::WriteUInt32( data, "levels", m_levels, d.m_levels );
    C::WriteUInt32( data, "resolution", m_resolution, d.m_resolution );
    C::WriteFloat( data, "firstLevelSide", m_firstLevelSide, d.m_firstLevelSide );
    C::WriteUInt32( data, "mips", m_mipCount, d.m_mipCount );
    C::WriteBool( data, "compressed", m_isCompressed, d.m_isCompressed );
    if ( m_extras.HasChildren() || 0 != m_extras.GetAttCount() )
    {
        CORE::CDataNode copy( m_extras );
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

    m_name = C::ReadString( data, "name", CORE::CString::Empty );
    m_node = C::ReadInt32( data, "node", d.m_node );
    C::ReadFloats( data, "size", m_size, d.m_size, 3 );
    const CORE::CString kindName = C::ReadString( data, "kind", "worldHeight" );
    bool known = true;
    if ( "surface" == kindName )
        m_kind = KIND_SURFACE;
    else
    if ( "worldHeight+surface" == kindName )
        m_kind = KIND_WORLD_HEIGHT_AND_SURFACE;
    else
    if ( "worldHeight" == kindName )
        m_kind = KIND_WORLD_HEIGHT;
    else
        known = false;
    m_terrainNode = C::ReadInt32( data, "terrainNode", d.m_terrainNode );
    m_levels = C::ReadUInt32( data, "levels", d.m_levels );
    m_resolution = C::ReadUInt32( data, "resolution", d.m_resolution );
    m_firstLevelSide = C::ReadFloat( data, "firstLevelSide", d.m_firstLevelSide );
    m_mipCount = C::ReadUInt32( data, "mips", d.m_mipCount );
    m_isCompressed = C::ReadBool( data, "compressed", d.m_isCompressed );
    const CORE::CDataNode* child = data.FindChild( "extras" );
    if ( GUCEF_NULL != child )
    {
        m_extras = *child;
        m_extras.SetName( "extras" );
    }
    return known;
}

/*-------------------------------------------------------------------------*/

void
CAssetRuntimeVirtualTextureVolume::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_size[ i ] *= scale;
    m_firstLevelSide *= scale;
}

/*-------------------------------------------------------------------------*/

void
CAssetRuntimeVirtualTextureVolume::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    // p is column major: column j holds the image of the source axis j
    Float32 converted[ 3 ] = { 0.0f, 0.0f, 0.0f };
    for ( UInt32 j=0; j<3; ++j )
        for ( UInt32 r=0; r<3; ++r )
            converted[ r ] += (Float32) fabs( p[ j * 3 + r ] ) * m_size[ j ];
    for ( UInt32 i=0; i<3; ++i )
        m_size[ i ] = converted[ i ];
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
