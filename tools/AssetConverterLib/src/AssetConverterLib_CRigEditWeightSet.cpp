/*
 *  AssetConverterLib: a weight set of a rig edit document: the influences of some vertices of one submesh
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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

#include "AssetConverterLib_CRigEditWeightSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CRigEditWeightSet::Encoding = "base64-le";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Decodes base64 text into 'bytes'; false for text that is not base64 */
bool
DecodeBytes( const CORE::CString& text, CORE::CDynamicBuffer& bytes )
{
    if ( text.IsNULLOrEmpty() )
    {
        bytes.SetDataSize( 0 );
        return true;
    }
    bytes.SetBufferSize( text.ByteSize(), false );
    UInt32 used = 0;
    if ( !CORE::Base64Decode( text, bytes.GetBufferPtr(), bytes.GetBufferSize(), used ) )
        return false;
    bytes.SetDataSize( used );
    return true;
}

const UInt8*
BytesOf( const CORE::CDynamicBuffer& bytes )
{
    return static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigEditWeightSet::CRigEditWeightSet( void )
    : mesh( 0 )
    , subMesh( 0 )
    , influences( 0 )
    , vertices()
    , joints()
    , weights()
    , positions()
    , boneTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditWeightSet::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) vertices.size();
}

/*-------------------------------------------------------------------------*/

bool
CRigEditWeightSet::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    const size_t expected = vertices.size() * influences;
    if ( 0 == influences && !vertices.empty() )
    {
        problem = "the set has vertices but no influences per vertex";
        return false;
    }
    if ( joints.size() != expected || weights.size() != expected )
    {
        problem = "the joints and weights do not hold " + CORE::ToString( influences ) + " influences for each of the " + CORE::ToString( (UInt32) vertices.size() ) + " vertices";
        return false;
    }
    if ( !positions.empty() && positions.size() != vertices.size() * 3 )
    {
        problem = "the positions do not hold x, y, z for each of the " + CORE::ToString( (UInt32) vertices.size() ) + " vertices";
        return false;
    }
    for ( size_t i=0; i<joints.size(); ++i )
    {
        if ( (size_t) joints[ i ] >= boneTable.size() )
        {
            problem = "joint index " + CORE::ToString( (UInt32) joints[ i ] ) + " is outside the bone table";
            return false;
        }
    }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditWeightSet::CapturePositions( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    positions.clear();
    const UInt32 vertexCount = subMesh.GetVertexCount();
    for ( size_t i=0; i<vertices.size(); ++i )
    {
        if ( vertices[ i ] >= vertexCount )
        {
            positions.clear();
            return false;
        }
    }
    positions.resize( vertices.size() * 3 );
    for ( size_t i=0; i<vertices.size(); ++i )
    {
        const size_t v = (size_t) vertices[ i ] * 3;
        positions[ i * 3 ] = subMesh.m_positions[ v ];
        positions[ i * 3 + 1 ] = subMesh.m_positions[ v + 1 ];
        positions[ i * 3 + 2 ] = subMesh.m_positions[ v + 2 ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditWeightSet::HasPositions( void ) const
{GUCEF_TRACE;

    return !vertices.empty() && positions.size() == vertices.size() * 3;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditWeightSet::EncodeUInt32( const TUInt32Vector& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return CORE::CString::Empty;
    GUCEF::vector< UInt8 > bytes( values.size() * 4 );
    for ( size_t i=0; i<values.size(); ++i )
    {
        const UInt32 v = values[ i ];
        bytes[ i*4 ]   = (UInt8) ( v & 0xFF );
        bytes[ i*4+1 ] = (UInt8) ( ( v >> 8 ) & 0xFF );
        bytes[ i*4+2 ] = (UInt8) ( ( v >> 16 ) & 0xFF );
        bytes[ i*4+3 ] = (UInt8) ( ( v >> 24 ) & 0xFF );
    }
    return CORE::Base64Encode( &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditWeightSet::EncodeUInt16( const TUInt16Vector& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return CORE::CString::Empty;
    GUCEF::vector< UInt8 > bytes( values.size() * 2 );
    for ( size_t i=0; i<values.size(); ++i )
    {
        bytes[ i*2 ]   = (UInt8) ( values[ i ] & 0xFF );
        bytes[ i*2+1 ] = (UInt8) ( ( values[ i ] >> 8 ) & 0xFF );
    }
    return CORE::Base64Encode( &bytes[ 0 ], (UInt32) bytes.size() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditWeightSet::EncodeFloat32( const TFloatVector& values )
{GUCEF_TRACE;

    TUInt32Vector bits( values.size() );
    for ( size_t i=0; i<values.size(); ++i )
        memcpy( &bits[ i ], &values[ i ], 4 );
    return EncodeUInt32( bits );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditWeightSet::DecodeUInt32( const CORE::CString& text, TUInt32Vector& values )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    values.clear();
    if ( !DecodeBytes( text, bytes ) || 0 != ( bytes.GetDataSize() % 4 ) )
        return false;
    const UInt8* b = BytesOf( bytes );
    const UInt32 count = bytes.GetDataSize() / 4;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = (UInt32) b[ i*4 ] | ( (UInt32) b[ i*4+1 ] << 8 ) | ( (UInt32) b[ i*4+2 ] << 16 ) | ( (UInt32) b[ i*4+3 ] << 24 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditWeightSet::DecodeUInt16( const CORE::CString& text, TUInt16Vector& values )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    values.clear();
    if ( !DecodeBytes( text, bytes ) || 0 != ( bytes.GetDataSize() % 2 ) )
        return false;
    const UInt8* b = BytesOf( bytes );
    const UInt32 count = bytes.GetDataSize() / 2;
    values.resize( count );
    for ( UInt32 i=0; i<count; ++i )
        values[ i ] = (UInt16) ( (UInt32) b[ i*2 ] | ( (UInt32) b[ i*2+1 ] << 8 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditWeightSet::DecodeFloat32( const CORE::CString& text, TFloatVector& values )
{GUCEF_TRACE;

    TUInt32Vector bits;
    values.clear();
    if ( !DecodeUInt32( text, bits ) )
        return false;
    values.resize( bits.size() );
    for ( size_t i=0; i<bits.size(); ++i )
        memcpy( &values[ i ], &bits[ i ], 4 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditWeightSet::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "mesh", mesh );
    node.SetAttribute( "subMesh", subMesh );
    node.SetAttribute( "influences", influences );
    node.SetAttribute( "encoding", Encoding );
    node.SetAttribute( "vertices", EncodeUInt32( vertices ) );
    node.SetAttribute( "joints", EncodeUInt16( joints ) );
    node.SetAttribute( "weights", EncodeFloat32( weights ) );
    if ( positions.empty() )
        node.DelAttribute( "positionsOf" );
    else
        node.SetAttribute( "positionsOf", EncodeFloat32( positions ) );
    node.DelChild( "boneTable" );
    CORE::CDataNode* table = node.AddChild( "boneTable", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<boneTable.size(); ++i )
        table->AddValueAsChild( boneTable[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditWeightSet::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString encoding = node.GetAttributeValueOrChildValueByName( "encoding" ).AsString( Encoding );
    if ( encoding != Encoding )
    {
        problem = "unknown encoding \"" + encoding + "\"";
        return false;
    }
    mesh = node.GetAttributeValueOrChildValueByName( "mesh" ).AsUInt32( 0 );
    subMesh = node.GetAttributeValueOrChildValueByName( "subMesh" ).AsUInt32( 0 );
    influences = node.GetAttributeValueOrChildValueByName( "influences" ).AsUInt32( 0 );
    if ( !DecodeUInt32( node.GetAttributeValueOrChildValueByName( "vertices" ).AsString(), vertices ) ||
         !DecodeUInt16( node.GetAttributeValueOrChildValueByName( "joints" ).AsString(), joints ) ||
         !DecodeFloat32( node.GetAttributeValueOrChildValueByName( "weights" ).AsString(), weights ) )
    {
        problem = "an array is not base64 of little-endian values of its type";
        return false;
    }
    positions.clear();
    const CORE::CVariant positionsOf = node.GetAttributeValueOrChildValueByName( "positionsOf" );
    if ( !positionsOf.IsNULLOrEmpty() && !DecodeFloat32( positionsOf.AsString(), positions ) )
    {
        problem = "positionsOf is not base64 of little-endian Float32 values";
        return false;
    }
    boneTable.clear();
    const CORE::CDataNode* table = node.FindChild( "boneTable" );
    if ( GUCEF_NULL != table )
    {
        for ( const CORE::CDataNode* entry = table->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            boneTable.push_back( entry->GetValue().AsString() );
    }
    return IsValid( problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
