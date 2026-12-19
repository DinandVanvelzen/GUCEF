/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#include "assetcookerOGRE_CCollisionWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
NodePath( const ASSETCONVERTER::CAssetScene& scene, Int32 node )
{
    CORE::CString path;
    UInt32 guard = 0;
    while ( node >= 0 && (size_t) node < scene.nodes.size() && guard++ < scene.nodes.size() )
    {
        path = path.IsNULLOrEmpty() ? scene.nodes[ node ].name : scene.nodes[ node ].name + "/" + path;
        node = scene.nodes[ node ].parent;
    }
    return path;
}

struct SPositionKey
{
    UInt32 bits[ 3 ];

    bool operator<( const SPositionKey& other ) const
    {
        if ( bits[ 0 ] != other.bits[ 0 ] ) return bits[ 0 ] < other.bits[ 0 ];
        if ( bits[ 1 ] != other.bits[ 1 ] ) return bits[ 1 ] < other.bits[ 1 ];
        return bits[ 2 ] < other.bits[ 2 ];
    }
};

/*-------------------------------------------------------------------------*/

static void
AppendUInt32( CORE::CDynamicBuffer& buffer, UInt32 value )
{
    UInt8 bytes[ 4 ];
    bytes[ 0 ] = (UInt8) ( value & 0xFF );
    bytes[ 1 ] = (UInt8) ( ( value >> 8 ) & 0xFF );
    bytes[ 2 ] = (UInt8) ( ( value >> 16 ) & 0xFF );
    bytes[ 3 ] = (UInt8) ( ( value >> 24 ) & 0xFF );
    buffer.Append( bytes, 4 );
}

/*-------------------------------------------------------------------------*/

static void
AppendFloat32( CORE::CDynamicBuffer& buffer, Float32 value )
{
    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    AppendUInt32( buffer, bits );
}

/*-------------------------------------------------------------------------*/

static void
SetUInt32At( CORE::CDynamicBuffer& buffer, UInt32 offset, UInt32 value )
{
    UInt8* bytes = static_cast< UInt8* >( buffer.GetBufferPtr( offset ) );
    bytes[ 0 ] = (UInt8) ( value & 0xFF );
    bytes[ 1 ] = (UInt8) ( ( value >> 8 ) & 0xFF );
    bytes[ 2 ] = (UInt8) ( ( value >> 16 ) & 0xFF );
    bytes[ 3 ] = (UInt8) ( ( value >> 24 ) & 0xFF );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CCollisionWriter::CountColliders( const ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        count += (UInt32) scene.nodes[ n ].colliders.size();
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CCollisionWriter::Build( const ASSETCONVERTER::CAssetScene& scene      ,
                         const CORE::CString& assetPath                ,
                         const CORE::CString& sceneName                ,
                         const CORE::CString& meshFileName             ,
                         const TNameMap& nodeNames                     ,
                         CORE::CDataNode& document                     ,
                         CORE::CDynamicBuffer& meshData                )
{GUCEF_TRACE;

    document = CORE::CDataNode( "collision", GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "asset", assetPath );
    document.SetAttribute( "scene", sceneName );
    meshData.Clear( true );

    // every scene mesh a collider uses gets one record in the mesh file, in the order of first use
    typedef GUCEF::map< Int32, Int32 > TMeshIndexMap;
    TMeshIndexMap meshRecords;
    CORE::CDataNode* meshes = GUCEF_NULL;
    CORE::CDataNode* colliders = document.AddChild( "colliders", GUCEF_DATATYPE_ARRAY );

    // the physical materials that the colliders name by index
    if ( !scene.physicalMaterials.empty() )
    {
        CORE::CDataNode* materials = document.AddChild( "physicalMaterials", GUCEF_DATATYPE_ARRAY );
        for ( size_t p=0; p<scene.physicalMaterials.size(); ++p )
            scene.physicalMaterials[ p ].Serialize( *materials->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    UInt32 count = 0;
    for ( size_t n=0; n<scene.nodes.size(); ++n )
    {
        for ( size_t c=0; c<scene.nodes[ n ].colliders.size(); ++c )
        {
            const ASSETCONVERTER::CAssetCollider& collider = scene.nodes[ n ].colliders[ c ];
            CORE::CDataNode* entry = colliders->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            TNameMap::const_iterator name = nodeNames.find( (UInt32) n );
            entry->SetAttribute( "node", name != nodeNames.end() ? (*name).second : scene.nodes[ n ].name );
            entry->SetAttribute( "nodePath", NodePath( scene, (Int32) n ) );
            collider.Serialize( *entry );
            CORE::CDataNode::TVariantVector scale;
            scale.push_back( CORE::CVariant( collider.transform.scale.x ) );
            scale.push_back( CORE::CVariant( collider.transform.scale.y ) );
            scale.push_back( CORE::CVariant( collider.transform.scale.z ) );
            entry->SetValuesOfChildByName( "scale", scale );

            if ( collider.IsMeshShape() )
            {
                Int32 record = -1;
                if ( collider.meshIndex >= 0 && (size_t) collider.meshIndex < scene.meshes.size() )
                {
                    TMeshIndexMap::iterator known = meshRecords.find( collider.meshIndex );
                    if ( known != meshRecords.end() )
                    {
                        record = (*known).second;
                    }
                    else
                    {
                        if ( 0 == meshData.GetDataSize() )
                        {
                            meshData.Append( "GCOL", 4 );
                            AppendUInt32( meshData, 1 );
                            AppendUInt32( meshData, 0 );
                        }
                        record = (Int32) meshRecords.size();
                        meshRecords[ collider.meshIndex ] = record;

                        // the positions of the submeshes joined, a position that repeats (a split for normals or
                        // texture coordinates) welded to its first vertex: a shape needs only the positions
                        const ASSETCONVERTER::CAssetMesh& source = scene.meshes[ collider.meshIndex ];
                        typedef GUCEF::map< SPositionKey, UInt32 > TPositionMap;
                        TPositionMap welded;
                        GUCEF::vector< Float32 > positions;
                        GUCEF::vector< UInt32 > indices;
                        for ( size_t s=0; s<source.subMeshes.size(); ++s )
                        {
                            const ASSETCONVERTER::CAssetSubMesh& subMesh = source.subMeshes[ s ];
                            const UInt32 vertexCount = subMesh.GetVertexCount();
                            GUCEF::vector< UInt32 > remap( vertexCount, 0 );
                            for ( UInt32 v=0; v<vertexCount; ++v )
                            {
                                SPositionKey key;
                                for ( UInt32 a=0; a<3; ++a )
                                {
                                    Float32 value = subMesh.positions[ 3 * v + a ];
                                    if ( 0.0f == value )
                                        value = 0.0f;   // -0 and +0 are one position
                                    memcpy( &key.bits[ a ], &value, sizeof( UInt32 ) );
                                }
                                TPositionMap::iterator known = welded.find( key );
                                if ( known != welded.end() )
                                {
                                    remap[ v ] = (*known).second;
                                }
                                else
                                {
                                    const UInt32 index = (UInt32) ( positions.size() / 3 );
                                    welded[ key ] = index;
                                    remap[ v ] = index;
                                    for ( UInt32 a=0; a<3; ++a )
                                        positions.push_back( subMesh.positions[ 3 * v + a ] );
                                }
                            }
                            for ( size_t i=0; i<subMesh.indices.size(); ++i )
                                indices.push_back( subMesh.indices[ i ] < vertexCount ? remap[ subMesh.indices[ i ] ] : 0 );
                        }
                        const UInt32 vertexCount = (UInt32) ( positions.size() / 3 );
                        const UInt32 indexCount = (UInt32) indices.size();
                        const UInt32 offset = meshData.GetDataSize();
                        AppendUInt32( meshData, vertexCount );
                        AppendUInt32( meshData, indexCount );
                        for ( size_t i=0; i<positions.size(); ++i )
                            AppendFloat32( meshData, positions[ i ] );
                        for ( size_t i=0; i<indices.size(); ++i )
                            AppendUInt32( meshData, indices[ i ] );

                        if ( GUCEF_NULL == meshes )
                            meshes = document.AddChild( "meshes", GUCEF_DATATYPE_ARRAY );
                        CORE::CDataNode* mesh = meshes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                        mesh->SetAttribute( "name", source.name );
                        mesh->SetAttribute( "offset", offset );
                        mesh->SetAttribute( "vertexCount", vertexCount );
                        mesh->SetAttribute( "indexCount", indexCount );
                    }
                }
                entry->SetAttribute( "mesh", record );
            }
            ++count;
        }
    }

    if ( !meshRecords.empty() )
    {
        SetUInt32At( meshData, 8, (UInt32) meshRecords.size() );
        document.SetAttribute( "meshFile", meshFileName );
    }
    return count > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
