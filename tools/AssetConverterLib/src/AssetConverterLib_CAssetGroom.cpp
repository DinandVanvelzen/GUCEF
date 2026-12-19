/*
 *  hair: strands, levels of detail and the binding to a skin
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CAssetGroom.h"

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

CAssetGroom::CAssetGroom( void )
    : name()
    , skin( -1 )
    , node( -1 )
    , bindMesh( -1 )
    , bindSubMesh( -1 )
    , groups()
    , lods()
    , bakedTexture( -1 )
    , bakedTextureMinLod( 0 )
    , basisType()
    , curveType()
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetGroom::GetStrandCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t g=0; g<groups.size(); ++g )
        count += groups[ g ].GetStrandCount();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetGroom::GetPointCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t g=0; g<groups.size(); ++g )
        count += groups[ g ].GetPointCount();
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroom::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( groups.empty() )
    {
        problem = "groups: a groom has at least one group";
        return false;
    }
    for ( size_t g=0; g<groups.size(); ++g )
    {
        CORE::CString groupProblem;
        if ( !groups[ g ].IsValid( groupProblem ) )
        {
            problem = "group " + CORE::UInt32ToString( (UInt32) g ) + " \"" + groups[ g ].name + "\", " + groupProblem;
            return false;
        }
    }
    for ( size_t l=0; l<lods.size(); ++l )
    {
        if ( !lods[ l ].IsKnownGeometryType() )
        {
            problem = "lod " + CORE::UInt32ToString( (UInt32) l ) + ": the geometry type \"" + lods[ l ].geometryType + "\" is not strands, cards or meshes";
            return false;
        }
        if ( lods[ l ].groupMeshes.size() != groups.size() )
        {
            problem = "lod " + CORE::UInt32ToString( (UInt32) l ) + ": groupMeshes has " + CORE::UInt32ToString( (UInt32) lods[ l ].groupMeshes.size() ) + " entries for " + CORE::UInt32ToString( (UInt32) groups.size() ) + " groups";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroom::Serialize( CORE::CDataNode& data ) const
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    data.SetAttribute( "name", name );
    data.SetAttribute( "skin", skin );
    data.SetAttribute( "node", node );
    C::WriteInt32( data, "bindMesh", bindMesh, -1 );
    C::WriteInt32( data, "bindSubMesh", bindSubMesh, -1 );
    C::WriteInt32( data, "bakedTexture", bakedTexture, -1 );
    C::WriteUInt32( data, "bakedTextureMinLod", bakedTextureMinLod, 0 );
    C::WriteString( data, "basisType", basisType, CORE::CString::Empty );
    C::WriteString( data, "curveType", curveType, CORE::CString::Empty );
    data.SetAttribute( "strandCount", GetStrandCount() );
    data.SetAttribute( "pointCount", GetPointCount() );

    CORE::CDataNode* groupList = data.AddChild( "groups", GUCEF_DATATYPE_ARRAY );
    for ( size_t g=0; g<groups.size(); ++g )
        groups[ g ].Serialize( *groupList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    CORE::CDataNode* lodList = data.AddChild( "lods", GUCEF_DATATYPE_ARRAY );
    for ( size_t l=0; l<lods.size(); ++l )
        lods[ l ].Serialize( *lodList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    if ( !C::IsEmptyNode( extras ) )
    {
        CORE::CDataNode* extrasNode = data.AddChild( extras );
        if ( GUCEF_NULL == extrasNode )
            return false;
        extrasNode->SetName( "extras" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroom::Deserialize( const CORE::CDataNode& data )
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    name = C::ReadString( data, "name", CORE::CString::Empty );
    skin = C::ReadInt32( data, "skin", -1 );
    node = C::ReadInt32( data, "node", -1 );
    bindMesh = C::ReadInt32( data, "bindMesh", -1 );
    bindSubMesh = C::ReadInt32( data, "bindSubMesh", -1 );
    bakedTexture = C::ReadInt32( data, "bakedTexture", -1 );
    bakedTextureMinLod = C::ReadUInt32( data, "bakedTextureMinLod", 0 );
    basisType = C::ReadString( data, "basisType", CORE::CString::Empty );
    curveType = C::ReadString( data, "curveType", CORE::CString::Empty );

    groups.clear();
    const CORE::CDataNode* list = data.FindChild( "groups" );
    if ( GUCEF_NULL != list )
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetGroomGroup group;
            group.Deserialize( *entry );
            groups.push_back( group );
        }
    lods.clear();
    list = data.FindChild( "lods" );
    if ( GUCEF_NULL != list )
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetGroomLod lod;
            lod.Deserialize( *entry );
            lods.push_back( lod );
        }
    extras = CORE::CDataNode( "extras", GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNode* extrasNode = data.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        extras = *extrasNode;
        extras.SetName( "extras" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetGroom::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    for ( size_t g=0; g<groups.size(); ++g )
        groups[ g ].ConvertSpace( p, scale );
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroom::TakeArrays( const CAssetGroom& source )
{GUCEF_TRACE;

    if ( source.groups.size() != groups.size() )
        return false;
    for ( size_t g=0; g<groups.size(); ++g )
    {
        const CAssetGroomGroup& from = source.groups[ g ];
        CAssetGroomGroup& to = groups[ g ];
        to.strandFirstPoint = from.strandFirstPoint;
        to.strandPointCount = from.strandPointCount;
        to.rootUVs = from.rootUVs;
        to.guide = from.guide;
        to.points = from.points;
        to.widths = from.widths;
        to.colours = from.colours;
        to.bindTriangles = from.bindTriangles;
        to.bindBarycentrics = from.bindBarycentrics;
        to.bindJoints = from.bindJoints;
        to.bindWeights = from.bindWeights;
    }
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
