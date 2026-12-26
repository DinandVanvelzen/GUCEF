/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CAssetTerrain.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
WriteFloats( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        array->AddValueAsChild( CORE::CVariant( values[ i ] ) );
}

/** Reads an array member of exactly 'count' numbers; a member that is not there leaves 'values' alone, a member with another count is an error */
bool
ReadFloats( const CORE::CDataNode& node, const char* name, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL == array )
        return true;
    Float32 read[ 3 ] = { 0.0f, 0.0f, 0.0f };
    UInt32 n = 0;
    for ( const CORE::CDataNode* entry = array->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        if ( n >= count || n >= 3 )
            return false;
        read[ n ] = entry->GetValue().AsFloat32( 0.0f );
        ++n;
    }
    if ( n != count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = read[ i ];
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetTerrain::CAssetTerrain( void )
    : name()
    , columns( 0 )
    , rows( 0 )
    , heightFile()
    , heightScale( 1.0f )
    , heightBias( 0.0f )
    , holes()
    , holesPerQuad( false )
    , holeThreshold( 0.5f )
    , layers()
    , details()
    , grassMaps()
    , castShadows( true )
    , maxPixelError( 0.0f )
    , baseMapDistance( 0.0f )
    , lod0ScreenSize( 0.0f )
    , lod0Distribution( 0.0f )
    , lodDistribution( 0.0f )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    spacing[ 0 ] = spacing[ 1 ] = 1.0f;
    columnAxis[ 0 ] = 1.0f; columnAxis[ 1 ] = 0.0f; columnAxis[ 2 ] = 0.0f;
    rowAxis[ 0 ] = 0.0f; rowAxis[ 1 ] = 1.0f; rowAxis[ 2 ] = 0.0f;
    upAxis[ 0 ] = 0.0f; upAxis[ 1 ] = 0.0f; upAxis[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrain::IsValid( void ) const
{GUCEF_TRACE;

    return columns > 1 && rows > 1 && !heightFile.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CAssetTerrain::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    Float32* axes[ 3 ] = { columnAxis, rowAxis, upAxis };
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float32 x = axes[ a ][ 0 ], y = axes[ a ][ 1 ], z = axes[ a ][ 2 ];
        for ( UInt32 r=0; r<3; ++r )
            axes[ a ][ r ] = p[ r ] * x + p[ 3 + r ] * y + p[ 6 + r ] * z;
    }
    spacing[ 0 ] *= scale;
    spacing[ 1 ] *= scale;
    heightScale *= scale;
    heightBias *= scale;
    baseMapDistance *= scale;
    for ( size_t l=0; l<layers.size(); ++l )
    {
        layers[ l ].repeatLength[ 0 ] *= scale;
        layers[ l ].repeatLength[ 1 ] *= scale;
        layers[ l ].offset[ 0 ] *= scale;
        layers[ l ].offset[ 1 ] *= scale;
    }
    for ( size_t d=0; d<details.size(); ++d )
        details[ d ].ConvertSpace( scale );
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrain::GetHeight( UInt32 column, UInt32 row, const GUCEF::vector< UInt16 >& samples, Float32& height ) const
{GUCEF_TRACE;

    if ( column >= columns || row >= rows )
        return false;
    const size_t index = (size_t) row * columns + column;
    if ( index >= samples.size() )
        return false;
    height = heightBias + heightScale * (Float32) samples[ index ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrain::ReadHeights( const CORE::CString& vfsPath, UInt32 columns, UInt32 rows, GUCEF::vector< UInt16 >& out )
{GUCEF_TRACE;

    out.clear();
    CORE::CDynamicBuffer buffer;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( buffer, vfsPath, "rb" ) )
        return false;
    const UInt64 count = (UInt64) columns * rows;
    if ( buffer.GetDataSize() != count * 2 )
        return false;
    const UInt8* bytes = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
    out.resize( (size_t) count );
    for ( size_t i=0; i<out.size(); ++i )
        out[ i ] = (UInt16) ( bytes[ i * 2 ] | ( bytes[ i * 2 + 1 ] << 8 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrain::WriteHeights( const CORE::CString& vfsPath, const GUCEF::vector< UInt16 >& samples )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer( (UInt32) ( samples.size() * 2 ), true );
    buffer.SetDataSize( (UInt32) ( samples.size() * 2 ) );
    UInt8* bytes = static_cast< UInt8* >( buffer.GetBufferPtr() );
    for ( size_t i=0; i<samples.size(); ++i )
    {
        bytes[ i * 2 ] = (UInt8) ( samples[ i ] & 0xFF );
        bytes[ i * 2 + 1 ] = (UInt8) ( samples[ i ] >> 8 );
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( vfsPath ) );
    return vfs.StoreAsFile( vfsPath, buffer, 0, true );
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrain::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    node.SetAttribute( "columns", columns );
    node.SetAttribute( "rows", rows );
    node.SetAttribute( "heightFile", heightFile );
    node.SetAttribute( "heightScale", heightScale );
    node.SetAttribute( "heightBias", heightBias );
    node.SetAttribute( "spacingX", spacing[ 0 ] );
    node.SetAttribute( "spacingY", spacing[ 1 ] );
    node.SetAttribute( "holesPerQuad", holesPerQuad );
    node.SetAttribute( "holeThreshold", holeThreshold );
    node.SetAttribute( "castShadows", castShadows );
    node.SetAttribute( "maxPixelError", maxPixelError );
    node.SetAttribute( "baseMapDistance", baseMapDistance );
    node.SetAttribute( "lod0ScreenSize", lod0ScreenSize );
    node.SetAttribute( "lod0Distribution", lod0Distribution );
    node.SetAttribute( "lodDistribution", lodDistribution );
    WriteFloats( node, "columnAxis", columnAxis, 3 );
    WriteFloats( node, "rowAxis", rowAxis, 3 );
    WriteFloats( node, "upAxis", upAxis, 3 );
    if ( !holes.m_sources.empty() )
    {
        CORE::CDataNode* holesNode = node.AddChild( "holes", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == holesNode || !holes.Serialize( *holesNode ) )
            return false;
    }
    CORE::CDataNode* layerList = node.AddChild( "layers", GUCEF_DATATYPE_ARRAY );
    for ( size_t l=0; l<layers.size(); ++l )
    {
        CORE::CDataNode* layerNode = layerList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == layerNode || !layers[ l ].Serialize( *layerNode ) )
            return false;
    }
    if ( !details.empty() )
    {
        CORE::CDataNode* detailList = node.AddChild( "details", GUCEF_DATATYPE_ARRAY );
        for ( size_t d=0; d<details.size(); ++d )
        {
            CORE::CDataNode* detailNode = detailList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == detailNode || !details[ d ].Serialize( *detailNode ) )
                return false;
        }
    }
    if ( !grassMaps.empty() )
    {
        CORE::CDataNode* grassList = node.AddChild( "grassMaps", GUCEF_DATATYPE_ARRAY );
        for ( size_t g=0; g<grassMaps.size(); ++g )
        {
            CORE::CDataNode* grassNode = grassList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == grassNode || !grassMaps[ g ].Serialize( *grassNode ) )
                return false;
        }
    }
    CORE::CDataNode* extrasNode = node.AddChild( extras );
    if ( GUCEF_NULL == extrasNode )
        return false;
    extrasNode->SetName( "extras" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrain::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetTerrain t;
    t.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    t.columns = node.GetAttributeValueOrChildValueByName( "columns" ).AsUInt32( 0 );
    t.rows = node.GetAttributeValueOrChildValueByName( "rows" ).AsUInt32( 0 );
    t.heightFile = node.GetAttributeValueOrChildValueByName( "heightFile" ).AsString();
    t.heightScale = node.GetAttributeValueOrChildValueByName( "heightScale" ).AsFloat32( t.heightScale );
    t.heightBias = node.GetAttributeValueOrChildValueByName( "heightBias" ).AsFloat32( t.heightBias );
    t.spacing[ 0 ] = node.GetAttributeValueOrChildValueByName( "spacingX" ).AsFloat32( t.spacing[ 0 ] );
    t.spacing[ 1 ] = node.GetAttributeValueOrChildValueByName( "spacingY" ).AsFloat32( t.spacing[ 1 ] );
    t.holesPerQuad = node.GetAttributeValueOrChildValueByName( "holesPerQuad" ).AsBool( t.holesPerQuad );
    t.holeThreshold = node.GetAttributeValueOrChildValueByName( "holeThreshold" ).AsFloat32( t.holeThreshold );
    t.castShadows = node.GetAttributeValueOrChildValueByName( "castShadows" ).AsBool( t.castShadows );
    t.maxPixelError = node.GetAttributeValueOrChildValueByName( "maxPixelError" ).AsFloat32( t.maxPixelError );
    t.baseMapDistance = node.GetAttributeValueOrChildValueByName( "baseMapDistance" ).AsFloat32( t.baseMapDistance );
    t.lod0ScreenSize = node.GetAttributeValueOrChildValueByName( "lod0ScreenSize" ).AsFloat32( t.lod0ScreenSize );
    t.lod0Distribution = node.GetAttributeValueOrChildValueByName( "lod0Distribution" ).AsFloat32( t.lod0Distribution );
    t.lodDistribution = node.GetAttributeValueOrChildValueByName( "lodDistribution" ).AsFloat32( t.lodDistribution );
    if ( !ReadFloats( node, "columnAxis", t.columnAxis, 3 ) ||
         !ReadFloats( node, "rowAxis", t.rowAxis, 3 ) ||
         !ReadFloats( node, "upAxis", t.upAxis, 3 ) )
        return false;
    const CORE::CDataNode* holesNode = node.FindChild( "holes" );
    if ( GUCEF_NULL != holesNode && !t.holes.Deserialize( *holesNode ) )
        return false;
    const CORE::CDataNode* layerList = node.FindChild( "layers" );
    if ( GUCEF_NULL != layerList )
    {
        for ( const CORE::CDataNode* entry = layerList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetTerrainLayer layer;
            if ( !layer.Deserialize( *entry ) )
                return false;
            t.layers.push_back( layer );
        }
    }
    const CORE::CDataNode* detailList = node.FindChild( "details" );
    if ( GUCEF_NULL != detailList )
    {
        for ( const CORE::CDataNode* entry = detailList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetTerrainDetailLayer detail;
            if ( !detail.Deserialize( *entry ) )
                return false;
            t.details.push_back( detail );
        }
    }
    const CORE::CDataNode* grassList = node.FindChild( "grassMaps" );
    if ( GUCEF_NULL != grassList )
    {
        for ( const CORE::CDataNode* entry = grassList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetTerrainGrassMap grassMap;
            if ( !grassMap.Deserialize( *entry ) )
                return false;
            t.grassMaps.push_back( grassMap );
        }
    }
    const CORE::CDataNode* extrasNode = node.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        t.extras = *extrasNode;
        t.extras.SetName( "extras" );
    }
    *this = t;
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
