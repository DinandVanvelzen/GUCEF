/*
 *  AssetWorkbenchStageOGRE: what a mesh holds: statistics and the geometry read back for overlays and the UV layout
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

#include <Ogre.h>
#include <OgreShaderGenerator.h>
#include <OgreShaderCookTorranceLighting.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#include "AssetWorkbenchStageOGRE_COgreMeshInspector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A component of an element as a float: the float types, normalised 16 bit pairs, and the first three components of 10 bits */
Float32
ReadComponent( const UInt8* source, Ogre::VertexElementType type, UInt32 component )
{
    if ( Ogre::VET_INT_10_10_10_2_NORM == type )
    {
        UInt32 bits = 0;
        memcpy( &bits, source, sizeof( bits ) );
        const Float32 value = (Float32) ( (Int32) ( bits << ( 22 - 10 * component ) ) >> 22 ) / 511.0f;
        return value < -1.0f ? -1.0f : value;
    }
    if ( Ogre::VET_USHORT2_NORM == type || Ogre::VET_SHORT2_NORM == type )
    {
        UInt16 bits = 0;
        memcpy( &bits, source + component * sizeof( bits ), sizeof( bits ) );
        if ( Ogre::VET_USHORT2_NORM == type )
            return (Float32) bits / 65535.0f;
        const Float32 value = (Float32) (Int16) bits / 32767.0f;
        return value < -1.0f ? -1.0f : value;
    }
    Float32 value = 0.0f;
    memcpy( &value, source + component * sizeof( value ), sizeof( value ) );
    return value;
}

/** The values of one element of every vertex, `components` of them (the rest of a wider element is dropped) */
bool
ReadFloatElement( const Ogre::VertexData& data, Ogre::VertexElementSemantic semantic, unsigned short index, UInt32 components, GUCEF::vector< Float32 >& out )
{
    const Ogre::VertexElement* element = data.vertexDeclaration->findElementBySemantic( semantic, index );
    if ( GUCEF_NULL == element )
        return false;
    const Ogre::VertexElementType type = element->getType();
    UInt32 available = 0;
    switch ( type )
    {
        case Ogre::VET_FLOAT1:                  available = 1; break;
        case Ogre::VET_FLOAT2:
        case Ogre::VET_SHORT2_NORM:
        case Ogre::VET_USHORT2_NORM:            available = 2; break;
        case Ogre::VET_FLOAT3:
        case Ogre::VET_INT_10_10_10_2_NORM:     available = 3; break;
        case Ogre::VET_FLOAT4:                  available = 4; break;
        default:                                break;
    }
    if ( available < components )
        return false;

    Ogre::HardwareVertexBufferSharedPtr buffer = data.vertexBufferBinding->getBuffer( element->getSource() );
    const size_t vertexSize = buffer->getVertexSize();
    const size_t start = data.vertexStart;
    const size_t count = data.vertexCount;
    GUCEF::vector< UInt8 > raw( count * vertexSize );
    if ( raw.empty() )
        return false;
    buffer->readData( start * vertexSize, count * vertexSize, &raw[ 0 ] );

    out.resize( count * components );
    for ( size_t v=0; v<count; ++v )
    {
        const UInt8* source = &raw[ v * vertexSize + element->getOffset() ];
        for ( UInt32 c=0; c<components; ++c )
            out[ v * components + c ] = ReadComponent( source, type, c );
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Ogre::VertexData*
COgreMeshInspector::GetVertexData( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex )
{GUCEF_TRACE;

    if ( !mesh || subMeshIndex >= mesh->getNumSubMeshes() )
        return GUCEF_NULL;
    Ogre::SubMesh* subMesh = mesh->getSubMesh( (unsigned short) subMeshIndex );
    return subMesh->useSharedVertices ? mesh->sharedVertexData : subMesh->vertexData;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreMeshInspector::CountTriangles( Ogre::RenderOperation::OperationType operationType, UInt32 indexCount )
{GUCEF_TRACE;

    switch ( operationType )
    {
        case Ogre::RenderOperation::OT_TRIANGLE_LIST:   return indexCount / 3;
        case Ogre::RenderOperation::OT_TRIANGLE_STRIP:
        case Ogre::RenderOperation::OT_TRIANGLE_FAN:    return indexCount >= 3 ? indexCount - 2 : 0;
        default:                                        return 0;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreMeshInspector::GetStatistics( const Ogre::MeshPtr& mesh, SMeshStatistics& statistics )
{GUCEF_TRACE;

    statistics = SMeshStatistics();
    if ( !mesh )
        return;

    statistics.subMeshCount = mesh->getNumSubMeshes();
    statistics.lodLevelCount = mesh->getNumLodLevels();
    statistics.hasNormals = statistics.subMeshCount > 0;
    statistics.hasTangents = statistics.subMeshCount > 0;
    GUCEF::set< CORE::CString > materials;
    bool sharedCounted = false;
    for ( UInt32 i=0; i<statistics.subMeshCount; ++i )
    {
        Ogre::SubMesh* subMesh = mesh->getSubMesh( (unsigned short) i );
        const Ogre::VertexData* vertices = GetVertexData( mesh, i );
        if ( GUCEF_NULL != vertices )
        {
            if ( !subMesh->useSharedVertices || !sharedCounted )
                statistics.vertexCount += (UInt32) vertices->vertexCount;
            sharedCounted = sharedCounted || subMesh->useSharedVertices;
            const Ogre::VertexDeclaration* declaration = vertices->vertexDeclaration;
            statistics.hasNormals = statistics.hasNormals && GUCEF_NULL != declaration->findElementBySemantic( Ogre::VES_NORMAL );
            statistics.hasTangents = statistics.hasTangents && GUCEF_NULL != declaration->findElementBySemantic( Ogre::VES_TANGENT );
            statistics.hasVertexColours = statistics.hasVertexColours || GUCEF_NULL != declaration->findElementBySemantic( Ogre::VES_DIFFUSE );
            UInt32 sets = 0;
            while ( GUCEF_NULL != declaration->findElementBySemantic( Ogre::VES_TEXTURE_COORDINATES, (unsigned short) sets ) )
                ++sets;
            if ( sets > statistics.uvSetCount )
                statistics.uvSetCount = sets;
        }
        else
        {
            statistics.hasNormals = false;
            statistics.hasTangents = false;
        }
        const UInt32 triangles = CountTriangles( subMesh->operationType, (UInt32) subMesh->indexData->indexCount );
        statistics.triangleCount += triangles;
        statistics.subMeshVertexCounts.push_back( GUCEF_NULL != vertices ? (UInt32) vertices->vertexCount : 0 );
        statistics.subMeshTriangleCounts.push_back( triangles );
        materials.insert( subMesh->getMaterialName() );
    }

    const Ogre::SkeletonPtr skeleton = mesh->getSkeleton();
    statistics.hasSkeleton = (bool) skeleton;
    if ( skeleton )
    {
        statistics.boneCount = skeleton->getNumBones();
        statistics.animationCount = skeleton->getNumAnimations();
    }

    // the bounds of the vertices when they can be read, else those of the mesh (with Ogre's padding)
    Ogre::AxisAlignedBox bounds;
    if ( !GetGeometryBounds( mesh, bounds ) )
        bounds = mesh->getBounds();
    if ( bounds.isFinite() )
    {
        statistics.boundsMin[ 0 ] = bounds.getMinimum().x;
        statistics.boundsMin[ 1 ] = bounds.getMinimum().y;
        statistics.boundsMin[ 2 ] = bounds.getMinimum().z;
        statistics.boundsMax[ 0 ] = bounds.getMaximum().x;
        statistics.boundsMax[ 1 ] = bounds.getMaximum().y;
        statistics.boundsMax[ 2 ] = bounds.getMaximum().z;
    }
    statistics.boundingRadius = mesh->getBoundingSphereRadius();

    CORE::CString::StringVector materialNames( materials.begin(), materials.end() );
    const CORE::CString::StringVector groupNames( materialNames.size(), CORE::CString( mesh->getGroup().c_str() ) );
    GetMaterialStatistics( materialNames, groupNames, statistics );
}

/*-------------------------------------------------------------------------*/

void
COgreMeshInspector::GetMaterialStatistics( const CORE::CString::StringVector& materialNames, const CORE::CString::StringVector& groupNames, SMeshStatistics& statistics )
{GUCEF_TRACE;

    statistics.materialNames.clear();
    statistics.textureNames.clear();
    statistics.textureMemory = 0;

    GUCEF::map< CORE::CString, CORE::CString > materials;
    for ( size_t i=0; i<materialNames.size() && i<groupNames.size(); ++i )
        materials[ materialNames[ i ] ] = groupNames[ i ];

    // the materials and their textures: a texture counts once however many materials use it
    GUCEF::map< CORE::CString, CORE::CString > textures;
    GUCEF::map< CORE::CString, CORE::CString >::const_iterator m = materials.begin();
    while ( m != materials.end() )
    {
        statistics.materialNames.push_back( (*m).first );
        try
        {
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( (*m).first.STL_String(), (*m).second.STL_String() );
            if ( material )
            {
                for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
                {
                    Ogre::Technique* technique = material->getTechnique( t );
                    for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
                    {
                        Ogre::Pass* pass = technique->getPass( p );
                        for ( unsigned short u=0; u<pass->getNumTextureUnitStates(); ++u )
                        {
                            Ogre::TextureUnitState* unit = pass->getTextureUnitState( u );
                            for ( unsigned int f=0; f<unit->getNumFrames(); ++f )
                                if ( !unit->getFrameTextureName( f ).empty() )
                                    textures[ unit->getFrameTextureName( f ) ] = (*m).second;
                        }
                    }
                }
                // the picture of the metal_roughness stage is a setting of the shader generator: its layer is only made
                // when the generator makes the shaders, which may be later than this
                Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
                Ogre::RTShader::RenderState* state = GUCEF_NULL != generator && generator->hasRenderState( Ogre::MSN_SHADERGEN )
                                                     ? generator->getRenderState( Ogre::MSN_SHADERGEN, *material, 0 ) : GUCEF_NULL;
                const Ogre::RTShader::SubRenderState* lighting = GUCEF_NULL == state ? GUCEF_NULL : state->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING );
                if ( GUCEF_NULL != lighting )
                {
                    const Ogre::String& map = static_cast< const Ogre::RTShader::CookTorranceLighting* >( lighting )->getMetalRoughnessMapName();
                    const Ogre::String group = (*m).second.STL_String();
                    if ( !map.empty() && ( Ogre::TextureManager::getSingleton().getByName( map, group ) ||
                                           Ogre::ResourceGroupManager::getSingleton().resourceExists( group, map ) ) )
                        textures[ map ] = (*m).second;
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreMeshInspector: The material " << (*m).first << " cannot be read: " << e.getFullDescription() );
        }
        ++m;
    }
    statistics.materialCount = (UInt32) statistics.materialNames.size();

    GUCEF::map< CORE::CString, CORE::CString >::const_iterator t = textures.begin();
    while ( t != textures.end() )
    {
        statistics.textureNames.push_back( (*t).first );
        try
        {
            Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName( (*t).first.STL_String(), (*t).second.STL_String() );
            if ( !texture )
                texture = Ogre::TextureManager::getSingleton().load( (*t).first.STL_String(), (*t).second.STL_String() );
            if ( texture )
                statistics.textureMemory += texture->getSize();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreMeshInspector: The texture " << (*t).first << " cannot be loaded: " << e.getDescription() );
        }
        ++t;
    }
    statistics.textureCount = (UInt32) statistics.textureNames.size();
}

/*-------------------------------------------------------------------------*/

/** Whether the box of the vertices can belong to a mesh of the given bounds: inside them, with room of ten times their size; bounds that are not set hold no judgement */
static bool
IsConsistentWithMeshBounds( const Ogre::AxisAlignedBox& vertexBounds, const Ogre::AxisAlignedBox& meshBounds )
{
    if ( meshBounds.isNull() || !meshBounds.isFinite() )
        return true;
    const Ogre::Vector3 size = meshBounds.getSize();
    if ( !( size.x > 0.0f || size.y > 0.0f || size.z > 0.0f ) )
        return true;
    const Ogre::Vector3 room = size * 10.0f + Ogre::Vector3( 1.0f, 1.0f, 1.0f );
    const Ogre::AxisAlignedBox allowed( meshBounds.getMinimum() - room, meshBounds.getMaximum() + room );
    return allowed.contains( vertexBounds );
}

/*-------------------------------------------------------------------------*/

bool
COgreMeshInspector::GetGeometryBounds( const Ogre::MeshPtr& mesh, Ogre::AxisAlignedBox& bounds, GUCEF::vector< Ogre::AxisAlignedBox >* partBounds, CORE::CString::StringVector* partNames )
{GUCEF_TRACE;

    bounds.setNull();
    // only from copies in memory, which a mesh has when it was loaded with shadow buffers (CModelView does). A buffer read back
    // from the GPU right after it was made can still be undefined (Vulkan), and the "shadow" of a Vulkan buffer can be its
    // staging buffer, so the buffers themselves do not tell
    if ( !mesh || !mesh->isVertexBufferShadowed() )
        return false;
    try
    {
        // sub meshes on the shared vertex data of the mesh read it once
        GUCEF::set< const Ogre::VertexData* > done;
        GUCEF::vector< Float32 > positions;
        // the name of every submesh, for the parts that are asked for
        GUCEF::vector< CORE::CString > subMeshNames( mesh->getNumSubMeshes() );
        if ( GUCEF_NULL != partBounds )
        {
            Ogre::Mesh::SubMeshNameMap::const_iterator n = mesh->getSubMeshNameMap().begin();
            while ( n != mesh->getSubMeshNameMap().end() )
            {
                if ( n->second < subMeshNames.size() )
                    subMeshNames[ n->second ] = CORE::CString( n->first );
                ++n;
            }
        }
        for ( UInt32 i=0; i<(UInt32) mesh->getNumSubMeshes(); ++i )
        {
            const Ogre::VertexData* vertices = GetVertexData( mesh, i );
            if ( GUCEF_NULL == vertices || 0 == vertices->vertexCount || !done.insert( vertices ).second )
                continue;
            positions.clear();
            if ( !ReadFloatElement( *vertices, Ogre::VES_POSITION, 0, 3, positions ) )
                continue;
            // the positions read back from the buffers of a Vulkan mesh can hold NaN: the vertices are not readable then
            // and the callers use the bounds of the mesh
            for ( size_t v=0; v<positions.size(); ++v )
            {
                if ( !( positions[ v ] - positions[ v ] == 0.0f ) )
                {
                    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreMeshInspector: The vertex positions of " << mesh->getName() << " hold a value that is not a finite number" );
                    bounds.setNull();
                    if ( GUCEF_NULL != partBounds )
                        partBounds->clear();
                    if ( GUCEF_NULL != partNames )
                        partNames->clear();
                    return false;
                }
            }
            Ogre::Vector3 low( positions[ 0 ], positions[ 1 ], positions[ 2 ] );
            Ogre::Vector3 high = low;
            for ( size_t v=3; v+2<positions.size(); v+=3 )
            {
                const Ogre::Vector3 position( positions[ v ], positions[ v+1 ], positions[ v+2 ] );
                low.makeFloor( position );
                high.makeCeil( position );
            }
            bounds.merge( Ogre::AxisAlignedBox( low, high ) );
            if ( GUCEF_NULL != partBounds )
            {
                partBounds->push_back( Ogre::AxisAlignedBox( low, high ) );
                if ( GUCEF_NULL != partNames )
                    partNames->push_back( subMeshNames[ i ] );
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreMeshInspector: The vertex positions of " << mesh->getName() << " cannot be read: " << e.getDescription() );
        bounds.setNull();
    }
    if ( !bounds.isNull() && !IsConsistentWithMeshBounds( bounds, mesh->getBounds() ) )
    {
        // the copies of the buffers hold values that are no positions of this mesh (Vulkan): the callers use the bounds of the mesh
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreMeshInspector: The vertex positions of " << mesh->getName() << " lie far outside the bounds of the mesh" );
        bounds.setNull();
        if ( GUCEF_NULL != partBounds )
            partBounds->clear();
        if ( GUCEF_NULL != partNames )
            partNames->clear();
    }
    return !bounds.isNull();
}

/*-------------------------------------------------------------------------*/

bool
COgreMeshInspector::ReadSubMesh( const Ogre::MeshPtr& mesh, UInt32 subMeshIndex, SSubMeshGeometry& geometry )
{GUCEF_TRACE;

    geometry = SSubMeshGeometry();
    if ( !mesh || subMeshIndex >= mesh->getNumSubMeshes() )
        return false;
    try
    {
        Ogre::SubMesh* subMesh = mesh->getSubMesh( (unsigned short) subMeshIndex );
        const Ogre::VertexData* vertices = GetVertexData( mesh, subMeshIndex );
        if ( GUCEF_NULL == vertices || !ReadFloatElement( *vertices, Ogre::VES_POSITION, 0, 3, geometry.positions ) )
            return false;
        geometry.vertexCount = (UInt32) vertices->vertexCount;
        ReadFloatElement( *vertices, Ogre::VES_NORMAL, 0, 3, geometry.normals );
        ReadFloatElement( *vertices, Ogre::VES_TANGENT, 0, 3, geometry.tangents );
        ReadFloatElement( *vertices, Ogre::VES_TEXTURE_COORDINATES, 0, 2, geometry.texCoords );

        // the indices, as a list of triangles
        const Ogre::IndexData* indexData = subMesh->indexData;
        UInt32 indexCount = (UInt32) indexData->indexCount;
        GUCEF::vector< UInt32 > raw;
        if ( indexCount > 0 && indexData->indexBuffer )
        {
            const bool is32 = Ogre::HardwareIndexBuffer::IT_32BIT == indexData->indexBuffer->getType();
            const size_t indexSize = is32 ? 4 : 2;
            GUCEF::vector< UInt8 > bytes( indexCount * indexSize );
            indexData->indexBuffer->readData( indexData->indexStart * indexSize, indexCount * indexSize, &bytes[ 0 ] );
            raw.resize( indexCount );
            for ( UInt32 i=0; i<indexCount; ++i )
                raw[ i ] = is32 ? reinterpret_cast< const UInt32* >( &bytes[ 0 ] )[ i ] : (UInt32) reinterpret_cast< const UInt16* >( &bytes[ 0 ] )[ i ];
        }
        else
        {
            indexCount = geometry.vertexCount;
            raw.resize( indexCount );
            for ( UInt32 i=0; i<indexCount; ++i )
                raw[ i ] = i;
        }

        switch ( subMesh->operationType )
        {
            case Ogre::RenderOperation::OT_TRIANGLE_LIST:
            {
                geometry.indices = raw;
                geometry.indices.resize( ( raw.size() / 3 ) * 3 );
                break;
            }
            case Ogre::RenderOperation::OT_TRIANGLE_STRIP:
            {
                for ( size_t i=2; i<raw.size(); ++i )
                {
                    // every second triangle of a strip has the opposite winding
                    geometry.indices.push_back( 0 == ( i & 1 ) ? raw[ i-2 ] : raw[ i-1 ] );
                    geometry.indices.push_back( 0 == ( i & 1 ) ? raw[ i-1 ] : raw[ i-2 ] );
                    geometry.indices.push_back( raw[ i ] );
                }
                break;
            }
            case Ogre::RenderOperation::OT_TRIANGLE_FAN:
            {
                for ( size_t i=2; i<raw.size(); ++i )
                {
                    geometry.indices.push_back( raw[ 0 ] );
                    geometry.indices.push_back( raw[ i-1 ] );
                    geometry.indices.push_back( raw[ i ] );
                }
                break;
            }
            default:
            {
                break;  // lines and points have no triangles
            }
        }
        geometry.triangleCount = (UInt32) ( geometry.indices.size() / 3 );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreMeshInspector: The geometry of sub mesh " << subMeshIndex << " cannot be read back: " << e.getDescription() );
        geometry = SSubMeshGeometry();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
