/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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
#include <math.h>

#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreSubMesh.h"
#include "OgreSubMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreMesh2Serializer.h"
#include "OgreMeshFileFormat.h"
#include "OgreHardwareBufferManager.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreHardwareIndexBuffer.h"
#include "OgreVertexIndexData.h"
#include "OgreResourceGroupManager.h"
#include "OgreMeshLodGenerator.h"
#include "OgreLodConfig.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferPacked.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreAsyncTicket.h"
#include "OgreAnimation.h"
#include "OgreAnimationTrack.h"
#include "OgreKeyFrame.h"
#include "OgreOldBone.h"
#include "OgreOldSkeletonManager.h"
#include "OgreParticleAffector.h"
#include "OgreParticleAffectorFactory.h"
#include "OgreParticleEmitter.h"
#include "OgreParticleEmitterFactory.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"
#include "OgreParticleSystemRenderer.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSkeleton.h"
#include "Animation/OgreBone.h"
#include "Animation/OgreSkeletonAnimation.h"
#include "Animation/OgreSkeletonDef.h"
#include "Animation/OgreSkeletonInstance.h"
#include "Animation/OgreSkeletonManager.h"

#ifndef GUCEF_OGRENEXT_TESTAPP_CHILDPROCESS_H
#include "OgreNextTest_ChildProcess.h"
#define GUCEF_OGRENEXT_TESTAPP_CHILDPROCESS_H
#endif /* GUCEF_OGRENEXT_TESTAPP_CHILDPROCESS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "TestOgreNextMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const size_t GridCells = 6;

/*-------------------------------------------------------------------------*/

size_t
GetGridMeshCells( void )
{GUCEF_TRACE;

    return GridCells;
}

/** What is compared of a v2 mesh */
class CMeshFacts
{
    public:

    CMeshFacts( void )
        : subMeshCount( 0 )
        , vertexCount( 0 )
        , indexCount( 0 )
        , lodLevelCount( 0 )
        , vertexElementCount( 0 )
        , vertexBytes()
    {GUCEF_TRACE;

    }

    unsigned subMeshCount;
    size_t vertexCount;
    size_t indexCount;
    unsigned lodLevelCount;
    size_t vertexElementCount;
    Ogre::Aabb bounds;
    Ogre::Real boundRadius;
    Ogre::VertexElement2Vec vertexElements;
    GUCEF::vector< unsigned char > vertexBytes;
};

/*-------------------------------------------------------------------------*/

Ogre::v1::MeshPtr
MakeGridMesh( const Ogre::String& name, const Ogre::String& group )
{GUCEF_TRACE;

    const size_t side = GridCells + 1;
    const size_t vertexCount = side * side;
    const size_t indexCount = GridCells * GridCells * 6;

    Ogre::v1::MeshPtr mesh = Ogre::v1::MeshManager::getSingleton().createManual( name, group );
    Ogre::v1::SubMesh* subMesh = mesh->createSubMesh();
    subMesh->useSharedVertices = false;
    subMesh->operationType = Ogre::OT_TRIANGLE_LIST;

    Ogre::v1::HardwareBufferManagerBase* bufferManager = mesh->getHardwareBufferManager();
    Ogre::v1::VertexData* vertexData = OGRE_NEW Ogre::v1::VertexData( bufferManager );
    subMesh->vertexData[ Ogre::VpNormal ] = vertexData;
    vertexData->vertexStart = 0;
    vertexData->vertexCount = vertexCount;

    Ogre::v1::VertexDeclaration* declaration = vertexData->vertexDeclaration;
    size_t offset = 0;
    declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    offset += Ogre::v1::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
    declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    offset += Ogre::v1::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
    declaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 );
    offset += Ogre::v1::VertexElement::getTypeSize( Ogre::VET_FLOAT2 );

    GUCEF::vector< float > vertices;
    vertices.reserve( vertexCount * 8 );
    for ( size_t z=0; z<side; ++z )
    {
        for ( size_t x=0; x<side; ++x )
        {
            const float fx = (float) x / (float) GridCells;
            const float fz = (float) z / (float) GridCells;
            // a gentle bump, so that the grid has curvature for the LOD generator
            vertices.push_back( fx * 10.0f - 5.0f );
            vertices.push_back( 0.5f * sinf( fx * 3.0f ) * cosf( fz * 3.0f ) );
            vertices.push_back( fz * 10.0f - 5.0f );
            vertices.push_back( 0.0f );
            vertices.push_back( 1.0f );
            vertices.push_back( 0.0f );
            vertices.push_back( fx );
            vertices.push_back( fz );
        }
    }

    Ogre::v1::HardwareVertexBufferSharedPtr vertexBuffer = bufferManager->createVertexBuffer( declaration->getVertexSize( 0 ), vertexCount,
                                                                                               Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
    vertexBuffer->writeData( 0, vertexBuffer->getSizeInBytes(), &vertices[ 0 ], true );
    vertexData->vertexBufferBinding->setBinding( 0, vertexBuffer );

    GUCEF::vector< Ogre::uint16 > indices;
    indices.reserve( indexCount );
    for ( size_t z=0; z<GridCells; ++z )
    {
        for ( size_t x=0; x<GridCells; ++x )
        {
            const Ogre::uint16 a = (Ogre::uint16) ( z * side + x );
            const Ogre::uint16 b = (Ogre::uint16) ( a + 1 );
            const Ogre::uint16 c = (Ogre::uint16) ( a + side );
            const Ogre::uint16 d = (Ogre::uint16) ( c + 1 );
            indices.push_back( a ); indices.push_back( c ); indices.push_back( b );
            indices.push_back( b ); indices.push_back( c ); indices.push_back( d );
        }
    }

    Ogre::v1::IndexData* indexData = subMesh->indexData[ Ogre::VpNormal ];
    indexData->indexStart = 0;
    indexData->indexCount = indexCount;
    indexData->indexBuffer = bufferManager->createIndexBuffer( Ogre::v1::HardwareIndexBuffer::IT_16BIT, indexCount,
                                                               Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
    indexData->indexBuffer->writeData( 0, indexData->indexBuffer->getSizeInBytes(), &indices[ 0 ], true );

    mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( -5.0f, -0.5f, -5.0f ), Ogre::Vector3( 5.0f, 0.5f, 5.0f ) ), false );
    mesh->_setBoundingSphereRadius( 8.0f );
    // made in code, there is nothing to load it from
    mesh->setToLoaded();
    return mesh;
}

/*-------------------------------------------------------------------------*/

/** The facts of the first submesh, the first vertex array object of the first LOD level */
static bool
CollectFacts( const Ogre::MeshPtr& mesh, CMeshFacts& facts )
{GUCEF_TRACE;

    facts.subMeshCount = mesh->getNumSubMeshes();
    facts.lodLevelCount = mesh->getNumLodLevels();
    facts.bounds = mesh->getAabb();
    facts.boundRadius = mesh->getBoundingSphereRadius();
    if ( 0 == facts.subMeshCount )
        return false;

    Ogre::SubMesh* subMesh = mesh->getSubMesh( 0 );
    if ( subMesh->mVao[ Ogre::VpNormal ].empty() )
        return false;
    Ogre::VertexArrayObject* vao = subMesh->mVao[ Ogre::VpNormal ][ 0 ];
    Ogre::VertexBufferPacked* vertexBuffer = vao->getBaseVertexBuffer();
    Ogre::IndexBufferPacked* indexBuffer = vao->getIndexBuffer();
    if ( GUCEF_NULL == vertexBuffer || GUCEF_NULL == indexBuffer )
        return false;

    facts.vertexCount = vertexBuffer->getNumElements();
    facts.indexCount = indexBuffer->getNumElements();
    facts.vertexElements = vertexBuffer->getVertexElements();
    facts.vertexElementCount = facts.vertexElements.size();

    const size_t byteCount = vertexBuffer->getNumElements() * vertexBuffer->getBytesPerElement();
    Ogre::AsyncTicketPtr ticket = vertexBuffer->readRequest( 0, vertexBuffer->getNumElements() );
    const void* data = ticket->map();
    if ( GUCEF_NULL == data )
        return false;
    facts.vertexBytes.assign( (const unsigned char*) data, (const unsigned char*) data + byteCount );
    ticket->unmap();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
GetMeshCounts( const Ogre::MeshPtr& mesh, GUCEF::UInt32& subMeshCount, size_t& vertexCount, size_t& indexCount )
{GUCEF_TRACE;

    CMeshFacts facts;
    if ( !CollectFacts( mesh, facts ) )
        return false;
    subMeshCount = facts.subMeshCount;
    vertexCount = facts.vertexCount;
    indexCount = facts.indexCount;
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
SameVertexElements( const Ogre::VertexElement2Vec& a, const Ogre::VertexElement2Vec& b )
{GUCEF_TRACE;

    if ( a.size() != b.size() )
        return false;
    for ( size_t i=0; i<a.size(); ++i )
        if ( !( a[ i ] == b[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The bytes of a vertex or index buffer */
template< typename TBuffer >
static GUCEF::vector< GUCEF::UInt8 >
ReadBuffer( TBuffer* buffer )
{GUCEF_TRACE;

    Ogre::AsyncTicketPtr ticket = buffer->readRequest( 0, buffer->getNumElements() );
    const GUCEF::UInt8* data = static_cast< const GUCEF::UInt8* >( ticket->map() );
    const GUCEF::vector< GUCEF::UInt8 > bytes( data, data + buffer->getNumElements() * buffer->getBytesPerElement() );
    ticket->unmap();
    return bytes;
}

/*-------------------------------------------------------------------------*/

/** Whether the levels of two submeshes have the same vertices, indices and shared vertex buffers */
static bool
HasSameLevels( const Ogre::VertexArrayObjectArray& a, const Ogre::VertexArrayObjectArray& b )
{GUCEF_TRACE;

    if ( a.size() != b.size() )
        return false;
    for ( size_t l=0; l<a.size(); ++l )
    {
        if ( a[ l ]->getOperationType() != b[ l ]->getOperationType() ||
             !SameVertexElements( a[ l ]->getBaseVertexBuffer()->getVertexElements(), b[ l ]->getBaseVertexBuffer()->getVertexElements() ) ||
             ReadBuffer( a[ l ]->getBaseVertexBuffer() ) != ReadBuffer( b[ l ]->getBaseVertexBuffer() ) ||
             a[ l ]->getIndexBuffer()->getIndexType() != b[ l ]->getIndexBuffer()->getIndexType() ||
             ReadBuffer( a[ l ]->getIndexBuffer() ) != ReadBuffer( b[ l ]->getIndexBuffer() ) )
            return false;
        for ( size_t k=0; k<l; ++k )
            if ( ( a[ l ]->getBaseVertexBuffer() == a[ k ]->getBaseVertexBuffer() ) != ( b[ l ]->getBaseVertexBuffer() == b[ k ]->getBaseVertexBuffer() ) )
                return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A v2 mesh of 4 levels, triangle fans in a plane: the levels 1 and 3 have vertices of their own, level 2 uses those of level 1 */
static Ogre::MeshPtr
MakeLevelMesh( const Ogre::String& name, const Ogre::String& group, Ogre::VaoManager* vaoManager, bool ownShadowBuffers )
{GUCEF_TRACE;

    static const size_t LevelCount = 4;
    static const Ogre::uint32 Corners[ LevelCount ] = { 24, 12, 6, 3 };
    static const size_t Sources[ LevelCount ] = { 0, 1, 1, 3 };
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, group );
    Ogre::SubMesh* subMesh = mesh->createSubMesh();
    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
    for ( int pass=0; pass<( ownShadowBuffers ? 2 : 1 ); ++pass )
    {
        for ( size_t l=0; l<LevelCount; ++l )
        {
            Ogre::VertexBufferPackedVec vertexBuffers;
            if ( Sources[ l ] == l )
            {
                float* vertices = reinterpret_cast< float* >( OGRE_MALLOC_SIMD( Corners[ l ] * 5 * sizeof( float ), Ogre::MEMCATEGORY_GEOMETRY ) );
                for ( Ogre::uint32 v=0; v<Corners[ l ]; ++v )
                {
                    const float angle = 6.2831853f * (float) v / (float) Corners[ l ];
                    const float values[ 5 ] = { cosf( angle ), sinf( angle ), (float) l, (float) pass, (float) v };
                    memcpy( vertices + v * 5, values, sizeof( values ) );
                }
                vertexBuffers.push_back( vaoManager->createVertexBuffer( elements, Corners[ l ], Ogre::BT_DEFAULT, vertices, true ) );
            }
            else
                vertexBuffers = subMesh->mVao[ pass ][ Sources[ l ] ]->getVertexBuffers();
            const Ogre::uint32 triangles = Corners[ l ] - 2;
            Ogre::uint16* indices = reinterpret_cast< Ogre::uint16* >( OGRE_MALLOC_SIMD( triangles * 3 * sizeof( Ogre::uint16 ), Ogre::MEMCATEGORY_GEOMETRY ) );
            for ( Ogre::uint32 t=0; t<triangles; ++t )
            {
                indices[ t * 3 ] = 0;
                indices[ t * 3 + 1 ] = (Ogre::uint16) ( t + 1 );
                indices[ t * 3 + 2 ] = (Ogre::uint16) ( t + 2 );
            }
            Ogre::IndexBufferPacked* indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, triangles * 3, Ogre::BT_DEFAULT, indices, true );
            subMesh->mVao[ pass ].push_back( vaoManager->createVertexArrayObject( vertexBuffers, indexBuffer, Ogre::OT_TRIANGLE_LIST ) );
        }
    }
    if ( !ownShadowBuffers )
        subMesh->mVao[ Ogre::VpShadow ] = subMesh->mVao[ Ogre::VpNormal ];
    mesh->_setBounds( Ogre::Aabb( Ogre::Vector3( 0.0f, 0.0f, 1.5f ), Ogre::Vector3( 1.0f, 1.0f, 1.5f ) ), false );
    mesh->_setBoundingSphereRadius( 4.0f );
    return mesh;
}

/*-------------------------------------------------------------------------*/

/** The indices of the bones in the vertices of MakeSkinnedMesh(), and the bones that they stand for */
static const Ogre::uint16 SkinnedMeshBones[ 4 ] = { 7, 2, 11, 5 };
static const Ogre::uint32 SkinnedMeshVertices = 60;

/** A v2 mesh of loose triangles whose vertices have two bones each, with a level that uses the vertices of the first */
static Ogre::MeshPtr
MakeSkinnedMesh( const Ogre::String& name, const Ogre::String& group, Ogre::VaoManager* vaoManager )
{GUCEF_TRACE;

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, group );
    Ogre::SubMesh* subMesh = mesh->createSubMesh();
    subMesh->mBlendIndexToBoneIndexMap.resize( 4 );
    for ( size_t b=0; b<4; ++b )
        subMesh->mBlendIndexToBoneIndexMap[ b ] = SkinnedMeshBones[ b ];
    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4, Ogre::VES_BLEND_INDICES ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_BLEND_WEIGHTS ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
    const size_t stride = 6 * sizeof( float );
    Ogre::uint8* vertices = reinterpret_cast< Ogre::uint8* >( OGRE_MALLOC_SIMD( SkinnedMeshVertices * stride, Ogre::MEMCATEGORY_GEOMETRY ) );
    for ( Ogre::uint32 v=0; v<SkinnedMeshVertices; ++v )
    {
        const Ogre::uint8 bones[ 4 ] = { (Ogre::uint8) ( v % 4 ), (Ogre::uint8) ( ( v + 1 ) % 4 ), 0, 0 };
        const float values[ 5 ] = { 0.75f, 0.25f, (float) v, (float) ( v % 3 ), 0.0f };
        memcpy( vertices + v * stride, bones, sizeof( bones ) );
        memcpy( vertices + v * stride + sizeof( bones ), values, sizeof( values ) );
    }
    Ogre::VertexBufferPackedVec vertexBuffers;
    vertexBuffers.push_back( vaoManager->createVertexBuffer( elements, SkinnedMeshVertices, Ogre::BT_DEFAULT, vertices, true ) );
    for ( Ogre::uint32 l=0; l<2; ++l )
    {
        const Ogre::uint32 indexCount = SkinnedMeshVertices / ( l + 1 );
        Ogre::uint16* indices = reinterpret_cast< Ogre::uint16* >( OGRE_MALLOC_SIMD( indexCount * sizeof( Ogre::uint16 ), Ogre::MEMCATEGORY_GEOMETRY ) );
        for ( Ogre::uint32 i=0; i<indexCount; ++i )
            indices[ i ] = (Ogre::uint16) i;
        Ogre::IndexBufferPacked* indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, indexCount, Ogre::BT_DEFAULT, indices, true );
        subMesh->mVao[ Ogre::VpNormal ].push_back( vaoManager->createVertexArrayObject( vertexBuffers, indexBuffer, Ogre::OT_TRIANGLE_LIST ) );
    }
    subMesh->mVao[ Ogre::VpShadow ] = subMesh->mVao[ Ogre::VpNormal ];
    mesh->_setBounds( Ogre::Aabb( Ogre::Vector3( 30.0f, 1.0f, 0.0f ), Ogre::Vector3( 30.0f, 1.0f, 1.0f ) ), false );
    mesh->_setBoundingSphereRadius( 61.0f );
    return mesh;
}

/*-------------------------------------------------------------------------*/

/** Whether a submesh has the two bones and weights per vertex of MakeSkinnedMesh() */
static bool
HasSkinnedMeshBones( Ogre::SubMesh* subMesh )
{GUCEF_TRACE;

    // sorted by vertex, the largest weight first
    const Ogre::SubMesh::VertexBoneAssignmentVec& assignments = subMesh->getBoneAssignments();
    if ( SkinnedMeshVertices * 2 != assignments.size() )
        return false;
    for ( Ogre::uint32 i=0; i<assignments.size(); ++i )
    {
        const Ogre::uint32 vertex = i / 2, influence = i % 2;
        if ( vertex != assignments[ i ].vertexIndex || SkinnedMeshBones[ ( vertex + influence ) % 4 ] != assignments[ i ].boneIndex || ( 0 == influence ? 0.75f : 0.25f ) != assignments[ i ].weight )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The mesh as a file */
static GUCEF::vector< GUCEF::UInt8 >
ExportMesh( Ogre::MeshSerializer& serializer, const Ogre::MeshPtr& mesh )
{GUCEF_TRACE;

    Ogre::MemoryDataStream* stream = OGRE_NEW Ogre::MemoryDataStream( Ogre::String( "OgreNextTestLevels.mesh" ), 64 * 1024 );
    Ogre::DataStreamPtr streamPtr( stream );
    serializer.exportMesh( mesh.get(), streamPtr );
    return GUCEF::vector< GUCEF::UInt8 >( stream->getPtr(), stream->getPtr() + stream->tell() );
}

/*-------------------------------------------------------------------------*/

/** Reads a mesh from the bytes of a file; false when the serializer refuses them */
static bool
ImportMesh( Ogre::MeshSerializer& serializer, GUCEF::vector< GUCEF::UInt8 > file, const Ogre::MeshPtr& mesh )
{GUCEF_TRACE;

    try
    {
        Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( "OgreNextTestLevels.mesh", &file[ 0 ], file.size(), false, true ) );
        serializer.importMesh( stream, mesh.get() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Mesh file refused: " << e.getDescription().c_str() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether the serializer refuses the bytes of a file. The mesh that it was reading is destroyed, which has to be possible as well */
static bool
IsRefused( Ogre::MeshSerializer& serializer, const GUCEF::vector< GUCEF::UInt8 >& file )
{GUCEF_TRACE;

    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( "OgreNextTestCorrupt", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    const bool isRead = ImportMesh( serializer, file, mesh );
    Ogre::MeshManager::getSingleton().remove( mesh );
    return !isRead;
}

/*-------------------------------------------------------------------------*/

/** Where the content of the chunks of a kind is in a file */
static GUCEF::vector< size_t >
FindChunks( const GUCEF::vector< GUCEF::UInt8 >& file, Ogre::uint16 id, Ogre::uint32 size )
{GUCEF_TRACE;

    GUCEF::vector< size_t > found;
    for ( size_t at=0; at+6<=file.size(); ++at )
    {
        Ogre::uint16 chunk = 0;
        Ogre::uint32 length = 0;
        memcpy( &chunk, &file[ at ], sizeof( chunk ) );
        memcpy( &length, &file[ at + sizeof( chunk ) ], sizeof( length ) );
        if ( chunk == id && length == size )
            found.push_back( at + 6 );
    }
    return found;
}

/*-------------------------------------------------------------------------*/

static GUCEF::vector< GUCEF::UInt8 >
WithByte( const GUCEF::vector< GUCEF::UInt8 >& file, size_t at, GUCEF::UInt8 value )
{GUCEF_TRACE;

    GUCEF::vector< GUCEF::UInt8 > changed( file );
    changed[ at ] = value;
    return changed;
}

/*-------------------------------------------------------------------------*/

static const char* const TestSkeletonName = "OgreNextTestSkeleton";
static const size_t TestSkeletonBones = 7;

/** A chain of bones with a branch at every bone, turned, scaled and moved, and an animation that turns the root */
static Ogre::v1::SkeletonPtr
MakeTestSkeleton( const Ogre::String& group )
{GUCEF_TRACE;

    Ogre::v1::SkeletonPtr skeleton = Ogre::v1::OldSkeletonManager::getSingleton().create( TestSkeletonName, group, true );
    Ogre::v1::OldBone* bones[ TestSkeletonBones ];
    for ( size_t i=0; i<TestSkeletonBones; ++i )
    {
        bones[ i ] = skeleton->createBone( "Bone" + Ogre::StringConverter::toString( i ), (unsigned short) i );
        if ( i > 0 )
            bones[ ( i - 1 ) / 2 ]->addChild( bones[ i ] );
        const Ogre::Real step = (Ogre::Real) i;
        bones[ i ]->setPosition( Ogre::Vector3( 1.0f + step, 0.5f * step, -0.25f * step ) );
        bones[ i ]->setOrientation( Ogre::Quaternion( Ogre::Degree( 15.0f * ( step + 1.0f ) ), Ogre::Vector3( 1.0f, step, 2.0f ).normalisedCopy() ) );
    }
    skeleton->setBindingPose();

    Ogre::v1::Animation* animation = skeleton->createAnimation( "Turn", 1.0f );
    Ogre::v1::OldNodeAnimationTrack* track = animation->createOldNodeTrack( 0, bones[ 0 ] );
    track->createNodeKeyFrame( 0.0f );
    track->createNodeKeyFrame( 1.0f )->setTranslate( Ogre::Vector3( 10.0f, 0.0f, 0.0f ) );
    return skeleton;
}

/*-------------------------------------------------------------------------*/

static bool
SameTransform( const Ogre::SimpleMatrixAf4x3& a, const Ogre::SimpleMatrixAf4x3& b )
{GUCEF_TRACE;

    Ogre::Matrix4 matrixA, matrixB;
    a.store( &matrixA );
    b.store( &matrixB );
    for ( size_t row=0; row<4; ++row )
        for ( size_t column=0; column<4; ++column )
            if ( fabs( matrixA[ row ][ column ] - matrixB[ row ][ column ] ) > 0.0005f )
                return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** What the test types of particles have alive */
static int g_emittersAlive = 0;
static int g_affectorsAlive = 0;
static int g_renderersAlive = 0;

class CTestEmitter : public Ogre::ParticleEmitter
{
    public:

    CTestEmitter( Ogre::ParticleSystem* system, const Ogre::String& type ) : Ogre::ParticleEmitter( system )
    {
        mType = type;
        // the parameters are what a copy of an emitter takes over, its name and the emitter it emits among them
        if ( createParamDictionary( type ) )
            addBaseParameters();
        ++g_emittersAlive;
    }
    virtual ~CTestEmitter() { --g_emittersAlive; }
    virtual unsigned short _getEmissionCount( Ogre::Real ) { return 5; }
};

class CTestEmitterFactory : public Ogre::ParticleEmitterFactory
{
    public:

    virtual Ogre::String getName( void ) const { return "OgreNextTestEmitter"; }
    virtual Ogre::ParticleEmitter* createEmitter( Ogre::ParticleSystem* system )
    {
        Ogre::ParticleEmitter* emitter = OGRE_NEW CTestEmitter( system, getName() );
        mEmitters.push_back( emitter );
        return emitter;
    }
};

class CTestAffector : public Ogre::ParticleAffector
{
    public:

    CTestAffector( Ogre::ParticleSystem* system, const Ogre::String& type ) : Ogre::ParticleAffector( system ) { mType = type; ++g_affectorsAlive; }
    virtual ~CTestAffector() { --g_affectorsAlive; }
    virtual void _affectParticles( Ogre::ParticleSystem*, Ogre::Real ) {}
};

class CTestAffectorFactory : public Ogre::ParticleAffectorFactory
{
    public:

    virtual Ogre::String getName( void ) const { return "OgreNextTestAffector"; }
    virtual Ogre::ParticleAffector* createAffector( Ogre::ParticleSystem* system )
    {
        Ogre::ParticleAffector* affector = OGRE_NEW CTestAffector( system, getName() );
        mAffectors.push_back( affector );
        return affector;
    }
};

static const Ogre::String&
GetTestRendererType( void )
{GUCEF_TRACE;

    static const Ogre::String type = "ogrenext_test_renderer";
    return type;
}

/** Draws nothing */
class CTestParticleRenderer : public Ogre::ParticleSystemRenderer
{
    public:

    CTestParticleRenderer( void ) { ++g_renderersAlive; }
    virtual ~CTestParticleRenderer() { --g_renderersAlive; }
    virtual const Ogre::String& getType( void ) const { return GetTestRendererType(); }
    virtual void _updateRenderQueue( Ogre::RenderQueue*, Ogre::Camera*, const Ogre::Camera*, Ogre::list< Ogre::Particle* >::type&, bool, Ogre::RenderableArray& ) {}
    virtual void _setDatablock( Ogre::HlmsDatablock* ) {}
    virtual void _setMaterialName( const Ogre::String&, const Ogre::String& ) {}
    virtual void _notifyCurrentCamera( const Ogre::Camera*, const Ogre::Camera* ) {}
    virtual void _notifyAttached( Ogre::Node* ) {}
    virtual void _notifyParticleQuota( size_t ) {}
    virtual void _notifyDefaultDimensions( Ogre::Real, Ogre::Real ) {}
    virtual void setRenderQueueGroup( Ogre::uint8 ) {}
    virtual void setRenderQueueSubGroup( Ogre::uint8 ) {}
    virtual void setKeepParticlesInLocalSpace( bool ) {}
    virtual Ogre::SortMode _getSortMode( void ) const { return Ogre::SM_DISTANCE; }
};

class CTestParticleRendererFactory : public Ogre::ParticleSystemRendererFactory
{
    public:

    virtual const Ogre::String& getType( void ) const { return GetTestRendererType(); }
    virtual Ogre::ParticleSystemRenderer* createInstance( const Ogre::String& ) { return OGRE_NEW CTestParticleRenderer(); }
    virtual void destroyInstance( Ogre::ParticleSystemRenderer* renderer ) { OGRE_DELETE renderer; }
};

/*-------------------------------------------------------------------------*/

void
PerformMeshTests( CEnvironment& env )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.Mesh" );

    GUCEF_TESTFW_TESTCASE( "T6: a v1 mesh with LOD levels imports into v2 and survives a v2 export and import" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {

            const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
            Ogre::v1::MeshPtr v1Mesh = MakeGridMesh( "OgreNextTestGridV1", group );
            GUCEF_TESTFW_ASSERT_TRUE( 1 == v1Mesh->getNumSubMeshes() );

            // the LOD levels are made by the mesh LOD generator of OgreNext, which is linked into this test
            Ogre::MeshLodGenerator* lodGenerator = OGRE_NEW Ogre::MeshLodGenerator();
            {
                Ogre::LodConfig lodConfig( v1Mesh );
                lodConfig.createGeneratedLodLevel( 20.0f, 0.5f, Ogre::LodLevel::VRM_PROPORTIONAL );
                lodConfig.createGeneratedLodLevel( 50.0f, 0.25f, Ogre::LodLevel::VRM_PROPORTIONAL );
                lodGenerator->generateLodLevels( lodConfig );
            }
            OGRE_DELETE lodGenerator;
            GUCEF_TESTFW_ASSERT_TRUE( v1Mesh->getNumLodLevels() >= 2 );
            GUCEF_TESTFW_ASSERT_TRUE( v1Mesh->getNumLodLevels() <= 3 );

            Ogre::MeshPtr imported = Ogre::MeshManager::getSingleton().createByImportingV1( "OgreNextTestGridV2", group, v1Mesh.get(), false, false, false );
            imported->load();
            CMeshFacts importedFacts;
            GUCEF_TESTFW_ASSERT_TRUE( CollectFacts( imported, importedFacts ) );
            GUCEF_TESTFW_ASSERT_TRUE( 1 == importedFacts.subMeshCount );
            GUCEF_TESTFW_ASSERT_TRUE( ( GridCells + 1 ) * ( GridCells + 1 ) == importedFacts.vertexCount );
            GUCEF_TESTFW_ASSERT_TRUE( GridCells * GridCells * 6 == importedFacts.indexCount );
            GUCEF_TESTFW_ASSERT_TRUE( 3 == importedFacts.vertexElementCount );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.lodLevelCount == v1Mesh->getNumLodLevels() );

            // export to memory: the stream has a fixed size, the position afterwards is the size of the file
            //
            // In a debug build the chunk size validation of the serializer also runs while writing: the v2 MeshSerializer
            // compares the position of the stream after the export with the position before it and logs "Corrupted chunk
            // detected" when they differ and the stream is not at its end (Serializer::popInnerChunk, called by
            // MeshSerializerImpl::exportMesh). A stream that has room left behind the data therefore logs it, although the
            // data is complete. A stream of exactly the size of the data is at its end and logs nothing. The first export
            // measures the size, the second one is the export that is compared.
            const char* const corruptedChunkText = "Corrupted chunk detected";
            Ogre::MeshSerializer serializer( env.GetRenderSystem()->getVaoManager() );
            GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T6: the next export goes to a stream with room left, a debug build logs " << corruptedChunkText << " for it" );
            Ogre::MemoryDataStream* measureStream = OGRE_NEW Ogre::MemoryDataStream( Ogre::String( "OgreNextTestGridV2.mesh" ), 1024 * 1024 );
            Ogre::DataStreamPtr measureStreamPtr( measureStream );
            serializer.exportMesh( imported.get(), measureStreamPtr );
            const size_t exportedSize = measureStream->tell();
            GUCEF_TESTFW_ASSERT_TRUE( exportedSize > 0 );
            GUCEF_TESTFW_ASSERT_TRUE( exportedSize < 1024 * 1024 );

            env.GetLogListener().WatchFor( corruptedChunkText );
            Ogre::MemoryDataStream* writeStream = OGRE_NEW Ogre::MemoryDataStream( Ogre::String( "OgreNextTestGridV2.mesh" ), exportedSize );
            Ogre::DataStreamPtr writeStreamPtr( writeStream );
            serializer.exportMesh( imported.get(), writeStreamPtr );
            GUCEF_TESTFW_ASSERT_TRUE( exportedSize == writeStream->tell() );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == env.GetLogListener().GetWatchedMessageCount() );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( measureStream->getPtr(), writeStream->getPtr(), exportedSize ) );

            // the import validates the chunks it reads
            env.GetLogListener().WatchFor( corruptedChunkText );
            Ogre::DataStreamPtr readStream( OGRE_NEW Ogre::MemoryDataStream( "OgreNextTestGridV2.mesh", writeStream->getPtr(), exportedSize, false, true ) );
            Ogre::MeshPtr reimported = Ogre::MeshManager::getSingleton().createManual( "OgreNextTestGridV2Again", group );
            serializer.importMesh( readStream, reimported.get() );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == env.GetLogListener().GetWatchedMessageCount() );
            env.GetLogListener().WatchFor( GUCEF::CORE::CString::Empty );
            CMeshFacts reimportedFacts;
            GUCEF_TESTFW_ASSERT_TRUE( CollectFacts( reimported, reimportedFacts ) );

            GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T6: v1 mesh with " << (GUCEF::UInt32) v1Mesh->getNumLodLevels() << " LOD levels, v2 mesh with " << importedFacts.vertexCount
                << " vertices, " << importedFacts.indexCount << " indices, " << (GUCEF::UInt32) importedFacts.vertexElementCount << " vertex elements and "
                << importedFacts.lodLevelCount << " LOD levels, exported to " << (GUCEF::UInt32) exportedSize << " bytes, " << (GUCEF::UInt32) importedFacts.vertexBytes.size() << " vertex data bytes compared" );

            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.subMeshCount == reimportedFacts.subMeshCount );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.vertexCount == reimportedFacts.vertexCount );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.indexCount == reimportedFacts.indexCount );
            GUCEF_TESTFW_ASSERT_TRUE( SameVertexElements( importedFacts.vertexElements, reimportedFacts.vertexElements ) );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.lodLevelCount == reimportedFacts.lodLevelCount );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.bounds.mCenter == reimportedFacts.bounds.mCenter );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.bounds.mHalfSize == reimportedFacts.bounds.mHalfSize );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.boundRadius == reimportedFacts.boundRadius );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.vertexBytes.size() == reimportedFacts.vertexBytes.size() );
            GUCEF_TESTFW_ASSERT_TRUE( importedFacts.vertexBytes == reimportedFacts.vertexBytes );

            Ogre::MeshManager::getSingleton().remove( reimported );
            Ogre::MeshManager::getSingleton().remove( imported );
            Ogre::v1::MeshManager::getSingleton().remove( v1Mesh );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T6: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MS1: a level of detail with a vertex buffer of its own survives a v2 export and import, and so does one that uses the buffer of another level" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {
            const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
            Ogre::VaoManager* vaoManager = env.GetRenderSystem()->getVaoManager();
            Ogre::MeshSerializer serializer( vaoManager );
            for ( int round=0; round<2; ++round )
            {
                Ogre::MeshPtr mesh = MakeLevelMesh( "OgreNextTestLevels", group, vaoManager, 1 == round );
                const GUCEF::vector< GUCEF::UInt8 > file = ExportMesh( serializer, mesh );
                Ogre::MeshPtr again = Ogre::MeshManager::getSingleton().createManual( "OgreNextTestLevelsAgain", group );
                const bool isRead = ImportMesh( serializer, file, again );
                GUCEF_TESTFW_ASSERT_TRUE( isRead );
                if ( isRead )
                {
                    GUCEF_TESTFW_ASSERT_TRUE( 1 == again->getNumSubMeshes() );
                    GUCEF_TESTFW_ASSERT_TRUE( HasSameLevels( mesh->getSubMesh( 0 )->mVao[ Ogre::VpNormal ], again->getSubMesh( 0 )->mVao[ Ogre::VpNormal ] ) );
                    GUCEF_TESTFW_ASSERT_TRUE( 0 == round || HasSameLevels( mesh->getSubMesh( 0 )->mVao[ Ogre::VpShadow ], again->getSubMesh( 0 )->mVao[ Ogre::VpShadow ] ) );
                    GUCEF_TESTFW_ASSERT_TRUE( ( 1 == round ) == again->hasIndependentShadowMappingVaos() );
                    GUCEF_TESTFW_ASSERT_TRUE( ExportMesh( serializer, again ) == file );
                }
                Ogre::MeshManager::getSingleton().remove( again );
                Ogre::MeshManager::getSingleton().remove( mesh );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "MS1: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MS2: a mesh file with broken levels of detail is refused" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {
            const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
            Ogre::VaoManager* vaoManager = env.GetRenderSystem()->getVaoManager();
            Ogre::MeshSerializer serializer( vaoManager );
            for ( int round=0; round<2; ++round )
            {
                Ogre::MeshPtr mesh = MakeLevelMesh( "OgreNextTestLevels", group, vaoManager, 1 == round );
                const GUCEF::vector< GUCEF::UInt8 > file = ExportMesh( serializer, mesh );
                Ogre::MeshManager::getSingleton().remove( mesh );
                GUCEF_TESTFW_ASSERT_FALSE( IsRefused( serializer, file ) );

                // the level that uses the buffer of level 1: itself, a later one, one that is not there
                const GUCEF::vector< size_t > sources = FindChunks( file, Ogre::M_SUBMESH_M_GEOMETRY_EXTERNAL_SOURCE, 7 );
                GUCEF_TESTFW_ASSERT_TRUE( (size_t) round + 1 == sources.size() );
                for ( size_t i=0; i<sources.size(); ++i )
                {
                    GUCEF_TESTFW_ASSERT_TRUE( 1 == file[ sources[ i ] ] );
                    GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, WithByte( file, sources[ i ], 2 ) ) );
                    GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, WithByte( file, sources[ i ], 3 ) ) );
                    GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, WithByte( file, sources[ i ], 200 ) ) );
                }

                // the vertices of each level that has its own: header, source, bytes per vertex, vertices
                static const Ogre::uint32 vertexCounts[ 3 ] = { 24, 12, 3 };
                for ( size_t l=0; l<3; ++l )
                {
                    const Ogre::uint32 bufferSize = 6 + 2 + vertexCounts[ l ] * 20;
                    const GUCEF::vector< size_t > buffers = FindChunks( file, Ogre::M_SUBMESH_M_GEOMETRY_VERTEX_BUFFER, bufferSize );
                    // the geometry: header, number of vertices, number of sources, the declaration of two elements, the buffer
                    const GUCEF::vector< size_t > geometries = FindChunks( file, Ogre::M_SUBMESH_M_GEOMETRY, 6 + 5 + 6 + 5 + bufferSize );
                    GUCEF_TESTFW_ASSERT_TRUE( (size_t) round + 1 == buffers.size() && buffers.size() == geometries.size() );
                    for ( size_t i=0; i<buffers.size() && i<geometries.size(); ++i )
                    {
                        GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, WithByte( file, buffers[ i ], 1 ) ) );
                        GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, WithByte( file, buffers[ i ] + 1, 0 ) ) );
                        GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, WithByte( file, geometries[ i ] + 2, 255 ) ) );
                        GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, WithByte( file, geometries[ i ] + 3, 255 ) ) );
                        GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, WithByte( file, geometries[ i ] + 4, 0 ) ) );
                        // the file ends in the vertices
                        GUCEF_TESTFW_ASSERT_TRUE( IsRefused( serializer, GUCEF::vector< GUCEF::UInt8 >( file.begin(), file.begin() + buffers[ i ] + 2 + 30 ) ) );
                    }
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "MS2: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MS3: the bone assignments of a mesh file are read, whether the vertex buffers keep a shadow copy or not" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {
            const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
            Ogre::VaoManager* vaoManager = env.GetRenderSystem()->getVaoManager();
            Ogre::MeshSerializer serializer( vaoManager );
            Ogre::MeshPtr mesh = MakeSkinnedMesh( "OgreNextTestSkinned", group, vaoManager );
            const GUCEF::vector< GUCEF::UInt8 > file = ExportMesh( serializer, mesh );
            for ( int round=0; round<2; ++round )
            {
                const bool isShadowed = 0 == round;
                Ogre::MeshPtr again = Ogre::MeshManager::getSingleton().createManual( "OgreNextTestSkinnedAgain", group );
                again->setVertexBufferPolicy( Ogre::BT_IMMUTABLE, isShadowed );
                again->setIndexBufferPolicy( Ogre::BT_IMMUTABLE, isShadowed );
                const bool isRead = ImportMesh( serializer, file, again );
                GUCEF_TESTFW_ASSERT_TRUE( isRead );
                if ( isRead )
                {
                    Ogre::SubMesh* const subMesh = again->getSubMesh( 0 );
                    GUCEF_TESTFW_ASSERT_TRUE( isShadowed == ( GUCEF_NULL != subMesh->mVao[ Ogre::VpNormal ][ 0 ]->getBaseVertexBuffer()->getShadowCopy() ) );
                    GUCEF_TESTFW_ASSERT_TRUE( HasSkinnedMeshBones( subMesh ) );
                    GUCEF_TESTFW_ASSERT_TRUE( HasSameLevels( mesh->getSubMesh( 0 )->mVao[ Ogre::VpNormal ], subMesh->mVao[ Ogre::VpNormal ] ) );
                }
                Ogre::MeshManager::getSingleton().remove( again );
            }
            Ogre::MeshManager::getSingleton().remove( mesh );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "MS3: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SK1: the updated transform of a single bone is the one that the scene manager derives" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {
            const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
            Ogre::v1::SkeletonPtr skeleton = MakeTestSkeleton( group );
            Ogre::SkeletonDefPtr definition = Ogre::SkeletonManager::getSingleton().getSkeletonDef( skeleton.get() );
            Ogre::SceneManager* scene = env.GetRoot()->createSceneManager( Ogre::ST_GENERIC, 1u, "OgreNextTestBones" );
            Ogre::SkeletonInstance* instance = scene->createSkeletonInstance( definition.get() );
            Ogre::SceneNode* node = scene->getRootSceneNode()->createChildSceneNode();
            node->setPosition( Ogre::Vector3( 3.0f, -2.0f, 5.0f ) );
            node->setOrientation( Ogre::Quaternion( Ogre::Degree( 40.0f ), Ogre::Vector3::UNIT_Y ) );
            node->setScale( Ogre::Vector3( 2.0f, 2.0f, 2.0f ) );
            instance->setParentNode( node );
            GUCEF_TESTFW_ASSERT_TRUE( TestSkeletonBones == instance->getNumBones() );
            scene->updateSceneGraph();

            for ( int round=0; round<2; ++round )
            {
                // the bones are moved by the application, some do not inherit from their parent
                for ( size_t i=0; i<TestSkeletonBones; ++i )
                {
                    Ogre::Bone* bone = instance->getBone( i );
                    instance->setManualBone( bone, true );
                    bone->setPosition( Ogre::Vector3( 0.5f * (Ogre::Real) i, 2.0f + (Ogre::Real) round, 1.0f ) );
                    bone->setOrientation( Ogre::Quaternion( Ogre::Degree( 25.0f + 10.0f * (Ogre::Real) i ), Ogre::Vector3::UNIT_X ) );
                    bone->setScale( Ogre::Vector3( 1.0f, 1.0f + 0.1f * (Ogre::Real) i, 1.0f ) );
                    bone->setInheritOrientation( 4 != i );
                    bone->setInheritScale( 5 != i );
                }

                // the last one first: the chain above it is updated with it
                Ogre::SimpleMatrixAf4x3 single[ TestSkeletonBones ];
                for ( size_t i=TestSkeletonBones; i>0; --i )
                    single[ i-1 ] = instance->getBone( i-1 )->_getFullTransformUpdated();

                scene->updateSceneGraph();
                for ( size_t i=0; i<TestSkeletonBones; ++i )
                    GUCEF_TESTFW_ASSERT_TRUE( SameTransform( single[ i ], instance->getBone( i )->_getFullTransform() ) );
            }

            scene->destroySkeletonInstance( instance );
            env.GetRoot()->destroySceneManager( scene );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "SK1: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SK2: adding the animations of a skeleton that is not there leaves the animations that a skeleton instance has" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {
            const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
            Ogre::v1::SkeletonPtr skeleton = Ogre::v1::OldSkeletonManager::getSingleton().getByName( TestSkeletonName, group ).staticCast< Ogre::v1::Skeleton >();
            GUCEF_TESTFW_ASSERT_TRUE( !skeleton.isNull() );
            Ogre::SkeletonDefPtr definition = Ogre::SkeletonManager::getSingleton().getSkeletonDef( skeleton.get() );
            Ogre::SceneManager* scene = env.GetRoot()->createSceneManager( Ogre::ST_GENERIC, 1u, "OgreNextTestAnimations" );
            Ogre::SkeletonInstance* instance = scene->createSkeletonInstance( definition.get() );
            const Ogre::Vector3 atRest = instance->getBone( (size_t) 0 )->getPosition();
            Ogre::SkeletonAnimation* animation = instance->getAnimation( "Turn" );
            animation->setLoop( false );
            animation->setEnabled( true );

            bool refused = false;
            try
            {
                instance->addAnimationsFromSkeleton( "OgreNextTestNoSuchSkeleton.skeleton", group );
            }
            catch ( const Ogre::Exception& )
            {
                refused = true;
            }
            GUCEF_TESTFW_ASSERT_TRUE( refused );

            animation = instance->getAnimation( "Turn" );
            animation->setTime( 0.5f );
            instance->update();
            const Ogre::Vector3 moved = instance->getBone( (size_t) 0 )->getPosition() - atRest;
            GUCEF_TESTFW_ASSERT_TRUE( fabs( moved.length() - 5.0f ) < 0.05f );

            // one that is there is still added
            instance->addAnimationsFromSkeleton( TestSkeletonName, group );
            instance->getAnimation( "Turn" )->setTime( 1.0f );
            instance->update();
            GUCEF_TESTFW_ASSERT_TRUE( fabs( ( instance->getBone( (size_t) 0 )->getPosition() - atRest ).length() - 10.0f ) < 0.05f );

            scene->destroySkeletonInstance( instance );
            env.GetRoot()->destroySceneManager( scene );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "SK2: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PF1: a particle factory that is taken out leaves nothing of its type behind and can be added again" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {
            Ogre::ParticleSystemManager& manager = Ogre::ParticleSystemManager::getSingleton();
            Ogre::SceneManager* scene = env.GetRoot()->createSceneManager( Ogre::ST_GENERIC, 1u, "OgreNextTestParticles" );
            for ( int round=0; round<2; ++round )
            {
                CTestEmitterFactory* emitters = OGRE_NEW CTestEmitterFactory();
                CTestAffectorFactory* affectors = OGRE_NEW CTestAffectorFactory();
                CTestParticleRendererFactory* renderers = OGRE_NEW CTestParticleRendererFactory();
                manager.addEmitterFactory( emitters );
                manager.addAffectorFactory( affectors );
                manager.addRendererFactory( renderers );

                // a template, a system made from it, and particles that emit particles themselves
                Ogre::ParticleSystem* source = manager.createTemplate( "OgreNextTestParticles", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
                source->setRenderer( GetTestRendererType() );
                source->addAffector( affectors->getName() );
                source->addAffector( affectors->getName() );
                source->addEmitter( emitters->getName() )->setEmittedEmitter( "Second" );
                source->addEmitter( emitters->getName() )->setName( "Second" );
                Ogre::ParticleSystem* system = scene->createParticleSystem( "OgreNextTestParticles" );
                scene->getRootSceneNode()->createChildSceneNode()->attachObject( system );
                system->_update( 0.1f );
                system->_update( 0.1f );
                GUCEF_TESTFW_ASSERT_TRUE( system->getNumParticles() > 0 );
                GUCEF_TESTFW_ASSERT_TRUE( g_emittersAlive > 4 && 4 == g_affectorsAlive && 2 == g_renderersAlive );

                // a factory that is not the registered one changes nothing
                CTestAffectorFactory other;
                manager.removeAffectorFactory( &other );
                GUCEF_TESTFW_ASSERT_TRUE( 4 == g_affectorsAlive );

                manager.removeRendererFactory( renderers );
                manager.removeAffectorFactory( affectors );
                manager.removeEmitterFactory( emitters );
                GUCEF_TESTFW_ASSERT_TRUE( 0 == g_emittersAlive && 0 == g_affectorsAlive && 0 == g_renderersAlive );
                GUCEF_TESTFW_ASSERT_TRUE( 0 == system->getNumEmitters() && 0 == system->getNumAffectors() && GUCEF_NULL == system->getRenderer() );
                GUCEF_TESTFW_ASSERT_TRUE( 0 == source->getNumEmitters() && 0 == source->getNumAffectors() && GUCEF_NULL == source->getRenderer() );
                OGRE_DELETE renderers;
                OGRE_DELETE affectors;
                OGRE_DELETE emitters;

                // the system lives on without them
                system->_update( 0.1f );
                bool refused = false;
                try
                {
                    system->addAffector( "OgreNextTestAffector" );
                }
                catch ( const Ogre::Exception& )
                {
                    refused = true;
                }
                GUCEF_TESTFW_ASSERT_TRUE( refused );
                system->detachFromParent();
                scene->destroyParticleSystem( system );
                manager.removeTemplate( "OgreNextTestParticles" );
            }
            env.GetRoot()->destroySceneManager( scene );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "PF1: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PF2: the particle plugins can be unloaded while templates use them, and loaded again" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        const char* const moduleNames[ 2 ] = { "OgreNextPlugin_ParticleFX", "OgreNextPlugin_GucefParticleFX" };
        const char* const affectorNames[ 2 ] = { "LinearForce", "GucefDrag" };
        const GUCEF::CORE::CString pluginPaths[ 2 ] = { FindBuiltPlugin( moduleNames[ 0 ] ), FindBuiltPlugin( moduleNames[ 1 ] ) };
        GUCEF_TESTFW_SKIP_IF( pluginPaths[ 0 ].IsNULLOrEmpty() || pluginPaths[ 1 ].IsNULLOrEmpty(), "the particle plugins are not built" );
        try
        {
            Ogre::ParticleSystemManager& manager = Ogre::ParticleSystemManager::getSingleton();
            for ( int round=0; round<6; ++round )
            {
                const int p = round % 2;
                env.GetRoot()->loadPlugin( pluginPaths[ p ].C_String(), false, GUCEF_NULL );
                Ogre::ParticleSystem* source = manager.createTemplate( "OgreNextTestPluginParticles", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
                source->addAffector( affectorNames[ p ] );
                GUCEF_TESTFW_ASSERT_TRUE( 1 == source->getNumAffectors() );
                env.GetRoot()->unloadPlugin( pluginPaths[ p ].C_String() );
                GUCEF_TESTFW_ASSERT_TRUE( 0 == source->getNumAffectors() );
                manager.removeTemplate( "OgreNextTestPluginParticles" );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "PF2: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RS1: the render system of a plugin that is uninstalled is not in the list of the Root any more" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        const GUCEF::CORE::CString pluginPath = FindBuiltPlugin( "OgreNextRenderSystem_NULL" );
        GUCEF_TESTFW_SKIP_IF( pluginPath.IsNULLOrEmpty(), "the NULL render system library is not built" );
        try
        {
            const size_t before = env.GetRoot()->getAvailableRenderers().size();
            env.GetRoot()->loadPlugin( pluginPath.C_String(), false, GUCEF_NULL );
            GUCEF_TESTFW_ASSERT_TRUE( before + 1 == env.GetRoot()->getAvailableRenderers().size() );
            env.GetRoot()->unloadPlugin( pluginPath.C_String() );
            GUCEF_TESTFW_ASSERT_TRUE( before == env.GetRoot()->getAvailableRenderers().size() );
            GUCEF_TESTFW_ASSERT_TRUE( env.GetRenderSystem() == env.GetRoot()->getRenderSystem() );
            GUCEF_TESTFW_ASSERT_TRUE( env.GetRenderSystem() == env.GetRoot()->getRenderSystemByName( env.GetRenderSystem()->getName() ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "RS1: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/
