/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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
#include <algorithm>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreRoot.h"
#include "OgreLodStrategy.h"
#include "OgreLodStrategyManager.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreMesh2Serializer.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreMeshLodGenerator.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreSubMesh.h"
#include "OgreSubMesh2.h"
#include "OgreDefaultHardwareBufferManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVaoManager.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#include "pluginglueOGRECOMMON_CIOAccessToOgreDataStream.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookEnvironment.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** A v1 mesh of the submeshes of a mesh of the intermediate, positions and normals, with the buffers of the environment */
Ogre::v1::MeshPtr
MakeV1Mesh( const CAssetMesh& source, const Ogre::String& name, const COgreNextCookEnvironment& environment )
{GUCEF_TRACE;

    Ogre::v1::HardwareBufferManagerBase* buffers = environment.GetHardwareBufferManager();
    Ogre::v1::MeshPtr mesh = Ogre::v1::MeshManager::getSingleton().createManual( name, COgreNextCookEnvironment::ResourceGroupName.STL_String() );
    mesh->setHardwareBufferManager( buffers );
    Ogre::AxisAlignedBox bounds;
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& sourceSubMesh = source.subMeshes[ s ];
        const size_t vertexCount = sourceSubMesh.GetVertexCount();
        Ogre::v1::SubMesh* subMesh = mesh->createSubMesh();
        subMesh->useSharedVertices = false;
        subMesh->operationType = Ogre::OT_TRIANGLE_LIST;

        Ogre::v1::VertexData* vertexData = OGRE_NEW Ogre::v1::VertexData( buffers );
        subMesh->vertexData[ Ogre::VpNormal ] = vertexData;
        vertexData->vertexCount = vertexCount;
        vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
        vertexData->vertexDeclaration->addElement( 0, 3 * sizeof( float ), Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
        GUCEF::vector< float > vertices;
        for ( size_t v=0; v<vertexCount; ++v )
        {
            const Float32* position = &sourceSubMesh.positions[ 3 * v ];
            vertices.insert( vertices.end(), position, position + 3 );
            vertices.push_back( 0.0f );
            vertices.push_back( 0.0f );
            vertices.push_back( 1.0f );
            bounds.merge( Ogre::Vector3( position[ 0 ], position[ 1 ], position[ 2 ] ) );
        }
        Ogre::v1::HardwareVertexBufferSharedPtr vertexBuffer = buffers->createVertexBuffer( 6 * sizeof( float ), vertexCount, Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
        vertexBuffer->writeData( 0, vertexBuffer->getSizeInBytes(), &vertices[ 0 ], true );
        vertexData->vertexBufferBinding->setBinding( 0, vertexBuffer );

        Ogre::v1::IndexData* indexData = subMesh->indexData[ Ogre::VpNormal ];
        indexData->indexCount = sourceSubMesh.indices.size();
        indexData->indexBuffer = buffers->createIndexBuffer( Ogre::v1::HardwareIndexBuffer::IT_32BIT, indexData->indexCount, Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
        indexData->indexBuffer->writeData( 0, indexData->indexBuffer->getSizeInBytes(), &sourceSubMesh.indices[ 0 ], true );
    }
    mesh->_setBounds( bounds, false );
    mesh->_setBoundingSphereRadius( bounds.getHalfSize().length() );
    return mesh;
}

/*-------------------------------------------------------------------------*/

/** Whether every submesh has the vertices and indices of the mesh of the intermediate */
bool
HasCountsOf( const Ogre::Mesh& mesh, const CAssetMesh& source )
{GUCEF_TRACE;

    if ( mesh.getNumSubMeshes() != source.subMeshes.size() )
        return false;
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        const Ogre::SubMesh* subMesh = mesh.getSubMesh( (unsigned) s );
        if ( subMesh->mVao[ Ogre::VpNormal ].empty() )
            return false;
        const Ogre::VertexArrayObject* vao = subMesh->mVao[ Ogre::VpNormal ][ 0 ];
        if ( vao->getBaseVertexBuffer()->getNumElements() != source.subMeshes[ s ].GetVertexCount() || GUCEF_NULL == vao->getIndexBuffer() ||
             vao->getIndexBuffer()->getNumElements() != source.subMeshes[ s ].indices.size() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Builds a mesh of the LOD scene, imports it into a v2 mesh, writes it and reads the bytes back into another */
void
CheckMeshInEnvironment( const COgreNextCookEnvironment& environment )
{GUCEF_TRACE;

    CAssetScene scene;
    BuildLodScene( scene );
    ASSERT_FALSE( scene.meshes.empty() );
    const CAssetMesh& source = scene.meshes[ 0 ];
    const Ogre::String group = COgreNextCookEnvironment::ResourceGroupName.STL_String();

    PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
    Ogre::v1::MeshPtr v1Mesh = MakeV1Mesh( source, "Crate_v1", environment );
    v1Mesh->prepareForShadowMapping( true );
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( "Crate", group );
    mesh->_setVaoManager( environment.GetVaoManager() );
    mesh->importV1( v1Mesh.get(), false, false, false );
    ASSERT_TRUE( HasCountsOf( *mesh, source ) );
    ASSERT_TRUE( mesh->getLodStrategyName() == PLUGINGLUE::OGRENEXT::COgreNextRootSetup::DefaultLodStrategyName.STL_String() );

    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( bytes );
    Ogre::MeshSerializer serializer( environment.GetVaoManager() );
    {
        Ogre::DataStreamPtr stream( OGRE_NEW PLUGINGLUE::OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, "Crate" ) );
        serializer.exportMesh( mesh.get(), stream );
    }
    ASSERT_TRUE( bytes.GetDataSize() > source.subMeshes[ 0 ].GetVertexCount() * 6 * sizeof( float ) );

    access.Setpos( 0 );
    Ogre::MeshPtr read = Ogre::MeshManager::getSingleton().createManual( "Crate_read", group );
    read->_setVaoManager( environment.GetVaoManager() );
    {
        Ogre::DataStreamPtr stream( OGRE_NEW PLUGINGLUE::OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, "Crate", true ) );
        serializer.importMesh( stream, read.get() );
    }
    ASSERT_TRUE( HasCountsOf( *read, source ) );
    ASSERT_TRUE( read->getAabb().mHalfSize.positionEquals( mesh->getAabb().mHalfSize, 1.0e-5f ) );
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformOgreNextCookEnvironmentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Environment" );

    GUCEF_TESTFW_TESTCASE( "Environment: it prepares and releases twice, makes a Root with the NULL render system and leaves none behind" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        COgreNextCookEnvironment environment;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            CORE::CString problem;
            ASSERT_TRUE( environment.Prepare( problem ) && problem.IsNULLOrEmpty() );
            ASSERT_TRUE( environment.Prepare( problem ) );
            ASSERT_TRUE( environment.IsPrepared() && environment.IsRootOwned() );
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            ASSERT_TRUE( GUCEF_NULL != root && root->isInitialised() && GUCEF_NULL != root->getRenderSystem() );
            ASSERT_TRUE( "Null" == PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup().GetActiveRenderer() );
            ASSERT_TRUE( GUCEF_NULL != environment.GetVaoManager() && root->getRenderSystem()->getVaoManager() != environment.GetVaoManager() );
            ASSERT_TRUE( GUCEF_NULL != environment.GetHardwareBufferManager() && GUCEF_NULL != Ogre::MeshLodGenerator::getSingletonPtr() );
            ASSERT_TRUE( Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( COgreNextCookEnvironment::ResourceGroupName.STL_String() ) );
            ASSERT_TRUE( Ogre::LodStrategyManager::getSingleton().getDefaultStrategy()->getName() == "screen_ratio_pixel_count" );
            environment.Release();
            ASSERT_FALSE( environment.IsPrepared() || environment.IsRootOwned() );
            ASSERT_TRUE( GUCEF_NULL == environment.GetVaoManager() && GUCEF_NULL == environment.GetHardwareBufferManager() );
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() && GUCEF_NULL == Ogre::MeshLodGenerator::getSingletonPtr() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Environment: a v1 mesh is imported, written and read back with the buffer managers of the environment" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        if ( environment.IsPrepared() )
            CheckMeshInEnvironment( environment );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Environment: a Root of the process is used as it is and left with its LOD strategy, also when it has no render system" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL != PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() );
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        ASSERT_TRUE( GUCEF_NULL != root );
        {
            COgreNextCookEnvironment environment;
            CORE::CString problem;
            ASSERT_TRUE( environment.Prepare( problem ) && !environment.IsRootOwned() );
            ASSERT_TRUE( Ogre::Root::getSingletonPtr() == root && GUCEF_NULL == root->getRenderSystem() );
            if ( environment.IsPrepared() )
                CheckMeshInEnvironment( environment );
        }
        ASSERT_TRUE( Ogre::Root::getSingletonPtr() == root );
        ASSERT_FALSE( Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( COgreNextCookEnvironment::ResourceGroupName.STL_String() ) );

        Ogre::LodStrategyManager& strategies = Ogre::LodStrategyManager::getSingleton();
        strategies.setDefaultStrategy( "distance_sphere" );
        {
            COgreNextCookEnvironment environment;
            CORE::CString problem;
            ASSERT_TRUE( environment.Prepare( problem ) );
            ASSERT_TRUE( strategies.getDefaultStrategy()->getName() == "distance_sphere" );
        }
        ASSERT_TRUE( strategies.getDefaultStrategy()->getName() == "distance_sphere" );
        PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
