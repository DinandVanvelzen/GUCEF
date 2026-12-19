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
            Ogre::MemoryDataStream* measureStream = OGRE_NEW Ogre::MemoryDataStream( "OgreNextTestGridV2.mesh", 1024 * 1024 );
            Ogre::DataStreamPtr measureStreamPtr( measureStream );
            serializer.exportMesh( imported.get(), measureStreamPtr );
            const size_t exportedSize = measureStream->tell();
            GUCEF_TESTFW_ASSERT_TRUE( exportedSize > 0 );
            GUCEF_TESTFW_ASSERT_TRUE( exportedSize < 1024 * 1024 );

            env.GetLogListener().WatchFor( corruptedChunkText );
            Ogre::MemoryDataStream* writeStream = OGRE_NEW Ogre::MemoryDataStream( "OgreNextTestGridV2.mesh", exportedSize );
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
}

}

/*-------------------------------------------------------------------------*/
