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

#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreMeshSerializer.h"
#include "OgreMesh2Serializer.h"
#include "OgreDataStream.h"
#include "OgreResourceGroupManager.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextTest_ChildProcess.h"
#include "TestOgreNextMesh.h"
#include "TestOgreNextMeshTool.h"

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

/** The names of the entries of a directory without . and .. */
static void
GetDirEntries( const GUCEF::CORE::CString& dir, GUCEF::CORE::CString::StringSet& entries )
{GUCEF_TRACE;

    GUCEF::CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( dir ) )
    {
        do
        {
            if ( "." != iterator.GetResourceName() && ".." != iterator.GetResourceName() )
                entries.insert( iterator.GetResourceName() );
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
}

/*-------------------------------------------------------------------------*/

static bool
WriteFile( const GUCEF::CORE::CString& path, const void* data, size_t size )
{GUCEF_TRACE;

    GUCEF::CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    return 1 == file.Write( data, (GUCEF::UInt32) size, 1 );
}

/*-------------------------------------------------------------------------*/

static bool
ReadFile( const GUCEF::CORE::CString& path, GUCEF::vector< unsigned char >& content )
{GUCEF_TRACE;

    GUCEF::CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
        return false;
    const GUCEF::UInt64 size = file.GetSize();
    if ( 0 == size )
        return false;
    content.resize( (size_t) size );
    return 1 == file.Read( &content[ 0 ], (GUCEF::UInt32) size, 1 );
}

/*-------------------------------------------------------------------------*/

void
PerformMeshToolTests( CEnvironment& env )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.MeshTool" );

    GUCEF_TESTFW_TESTCASE( "T8: OgreNextMeshTool -v2 upgrades a v1 mesh in a temporary folder without a configuration file and writes no other file" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {
            const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;

            // the v1 mesh is written with the v1 MeshSerializer to memory and from there to a file in the temporary folder
            Ogre::v1::MeshPtr v1Mesh = MakeGridMesh( "OgreNextTestMeshToolV1", group );
            GUCEF_TESTFW_ASSERT_TRUE( 1 == v1Mesh->getNumSubMeshes() );
            Ogre::v1::MeshSerializer v1Serializer;
            Ogre::MemoryDataStream* v1Stream = OGRE_NEW Ogre::MemoryDataStream( Ogre::String( "OgreNextTestMeshToolV1.mesh" ), 1024 * 1024 );
            Ogre::DataStreamPtr v1StreamPtr( v1Stream );
            v1Serializer.exportMesh( v1Mesh.get(), v1StreamPtr );
            const size_t v1Size = v1Stream->tell();
            GUCEF_TESTFW_ASSERT_TRUE( v1Size > 0 );
            GUCEF_TESTFW_ASSERT_TRUE( v1Size < 1024 * 1024 );

            const GUCEF::CORE::CString workDir = GetTestWorkDir( "T8" );
            GUCEF_TESTFW_ASSERT_TRUE( WriteFile( GUCEF::CORE::CombinePath( workDir, "grid_v1.mesh" ), v1Stream->getPtr(), v1Size ) );

            GUCEF::CORE::CString::StringSet entriesBefore;
            GetDirEntries( workDir, entriesBefore );
            GUCEF_TESTFW_ASSERT_TRUE( 1 == entriesBefore.size() );

            const GUCEF::CORE::CString toolPath = FindBuiltTool( "OgreNextMeshTool" );
            GUCEF_TESTFW_ASSERT_FALSE( toolPath.IsNULLOrEmpty() );

            // the tool runs in the temporary folder, which holds no plugins_tools.cfg
            GUCEF::CORE::CProcess::TStringVector args;
            args.push_back( "-v2" );
            args.push_back( "grid_v1.mesh" );
            args.push_back( "grid_v2.mesh" );
            GUCEF::CORE::CProcess::TStringMap environment;
            environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
            GUCEF::Int32 exitCode = -1;
            GUCEF::CORE::CString output;
            const bool ran = RunChildProcess( toolPath, args, workDir, environment, exitCode, output, 120000 );
            if ( !ran || 0 != exitCode )
            {
                GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T8: OgreNextMeshTool ended with exit code " << exitCode << ", output: " << output );
            }
            GUCEF_TESTFW_ASSERT_TRUE( ran );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == exitCode );

            // the output file exists, and it is the only file that is new: no OgreMeshTool.log, no configuration
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF::CORE::FileExists( GUCEF::CORE::CombinePath( workDir, "grid_v2.mesh" ) ) );
            GUCEF::CORE::CString::StringSet entriesAfter;
            GetDirEntries( workDir, entriesAfter );
            GUCEF_TESTFW_ASSERT_TRUE( 2 == entriesAfter.size() );
            GUCEF_TESTFW_ASSERT_TRUE( entriesAfter.end() != entriesAfter.find( "grid_v1.mesh" ) );
            GUCEF_TESTFW_ASSERT_TRUE( entriesAfter.end() != entriesAfter.find( "grid_v2.mesh" ) );
            GUCEF_TESTFW_ASSERT_TRUE( entriesAfter.end() == entriesAfter.find( "OgreMeshTool.log" ) );
            for ( GUCEF::CORE::CString::StringSet::const_iterator i = entriesAfter.begin(); i != entriesAfter.end(); ++i )
            {
                if ( entriesBefore.end() == entriesBefore.find( *i ) && "grid_v2.mesh" != (*i) )
                {
                    GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T8: the tool made the file " << (*i) );
                }
            }

            // the upgraded mesh imports with the v2 serializer and has what the v1 mesh has
            GUCEF::vector< unsigned char > v2Content;
            GUCEF_TESTFW_ASSERT_TRUE( ReadFile( GUCEF::CORE::CombinePath( workDir, "grid_v2.mesh" ), v2Content ) );
            if ( !v2Content.empty() )
            {
                Ogre::DataStreamPtr v2Stream( OGRE_NEW Ogre::MemoryDataStream( "grid_v2.mesh", &v2Content[ 0 ], v2Content.size(), false, true ) );
                Ogre::MeshPtr v2Mesh = Ogre::MeshManager::getSingleton().createManual( "OgreNextTestMeshToolV2", group );
                Ogre::MeshSerializer v2Serializer( env.GetRenderSystem()->getVaoManager() );
                v2Serializer.importMesh( v2Stream, v2Mesh.get() );

                GUCEF::UInt32 subMeshCount = 0;
                size_t vertexCount = 0;
                size_t indexCount = 0;
                GUCEF_TESTFW_ASSERT_TRUE( GetMeshCounts( v2Mesh, subMeshCount, vertexCount, indexCount ) );
                GUCEF_TESTFW_ASSERT_TRUE( 1 == subMeshCount );
                GUCEF_TESTFW_ASSERT_TRUE( ( GetGridMeshCells() + 1 ) * ( GetGridMeshCells() + 1 ) == vertexCount );
                GUCEF_TESTFW_ASSERT_TRUE( GetGridMeshCells() * GetGridMeshCells() * 6 == indexCount );
                GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T8: v1 mesh of " << (GUCEF::UInt32) v1Size << " bytes upgraded to a v2 mesh of "
                    << (GUCEF::UInt32) v2Content.size() << " bytes with " << (GUCEF::UInt32) vertexCount << " vertices and " << (GUCEF::UInt32) indexCount << " indices" );

                Ogre::MeshManager::getSingleton().remove( v2Mesh );
            }
            Ogre::v1::MeshManager::getSingleton().remove( v1Mesh );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T8: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
        RemoveTestWorkDir( "T8" );
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/
