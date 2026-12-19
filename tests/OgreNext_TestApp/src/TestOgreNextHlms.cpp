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

#include "OgreArchiveManager.h"
#include "OgreHlmsManager.h"
#include "OgreSceneManager.h"
#include "OgreCamera.h"
#include "OgrePlanarReflections.h"
#include "Compositor/OgreCompositorManager2.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "TestOgreNextHlms.h"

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

/**
 *  The folders that getDefaultPaths gives are relative: Hlms/<Common|Pbs|Unlit>/... The second element names the
 *  module the files are data of, which the VFS has mounted at the name of the module.
 */
static Ogre::String
GetVfsPathOfHlmsFolder( const Ogre::String& relativePath )
{GUCEF_TRACE;

    const size_t first = relativePath.find( '/' );
    if ( Ogre::String::npos == first )
        return Ogre::String();
    const size_t second = relativePath.find( '/', first + 1 );
    const Ogre::String element = relativePath.substr( first + 1, Ogre::String::npos == second ? Ogre::String::npos : second - first - 1 );

    Ogre::String module;
    if ( "Common" == element )
        module = "OgreNextMain";
    else if ( "Pbs" == element )
        module = "OgreNextHlmsPbs";
    else if ( "Unlit" == element )
        module = "OgreNextHlmsUnlit";
    else
        return Ogre::String();
    return module + "/" + relativePath;
}

/*-------------------------------------------------------------------------*/

/** The archives of a data folder and its library folders, all loaded through the archive manager of the Root */
static bool
LoadHlmsArchives( CEnvironment& env                  ,
                  const Ogre::String& dataFolder     ,
                  const Ogre::StringVector& libraries ,
                  Ogre::Archive*& dataArchive        ,
                  Ogre::ArchiveVec& libraryArchives  )
{GUCEF_TRACE;

    Ogre::ArchiveManager& archives = Ogre::ArchiveManager::getSingleton();
    dataArchive = archives.load( GetVfsPathOfHlmsFolder( dataFolder ), env.GetArchiveType(), true );
    for ( size_t i=0; i<libraries.size(); ++i )
        libraryArchives.push_back( archives.load( GetVfsPathOfHlmsFolder( libraries[ i ] ), env.GetArchiveType(), true ) );
    return GUCEF_NULL != dataArchive;
}

/*-------------------------------------------------------------------------*/

bool
RegisterHlmsFromVfs( CEnvironment& env, GUCEF::CORE::CString& failure )
{GUCEF_TRACE;

    try
    {
        GUCEF::VFS::CVFS& vfs = env.GetVfs();
        if ( !vfs.MountModuleData( "OgreNextMain" ) || !vfs.MountModuleData( "OgreNextHlmsUnlit" ) || !vfs.MountModuleData( "OgreNextHlmsPbs" ) )
        {
            failure = "the data of OgreNextMain, OgreNextHlmsUnlit or OgreNextHlmsPbs is not mounted";
            return false;
        }
        env.AddArchiveFactory();

        // the paths depend on the active render system
        Ogre::String dataFolder;
        Ogre::StringVector libraries;
        Ogre::Archive* dataArchive = GUCEF_NULL;
        Ogre::ArchiveVec libraryArchives;

        Ogre::HlmsUnlit::getDefaultPaths( dataFolder, libraries );
        if ( !LoadHlmsArchives( env, dataFolder, libraries, dataArchive, libraryArchives ) )
        {
            failure = "the archive of " + GUCEF::CORE::CString( dataFolder.c_str() ) + " did not load";
            return false;
        }
        Ogre::HlmsUnlit* unlit = OGRE_NEW Ogre::HlmsUnlit( dataArchive, &libraryArchives );
        env.GetRoot()->getHlmsManager()->registerHlms( unlit );

        dataArchive = GUCEF_NULL;
        libraryArchives.clear();
        libraries.clear();
        Ogre::HlmsPbs::getDefaultPaths( dataFolder, libraries );
        if ( !LoadHlmsArchives( env, dataFolder, libraries, dataArchive, libraryArchives ) )
        {
            failure = "the archive of " + GUCEF::CORE::CString( dataFolder.c_str() ) + " did not load";
            return false;
        }
        Ogre::HlmsPbs* pbs = OGRE_NEW Ogre::HlmsPbs( dataArchive, &libraryArchives );
        env.GetRoot()->getHlmsManager()->registerHlms( pbs );

        env.SetHlms( pbs, unlit );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        failure = e.getFullDescription().c_str();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
PerformHlmsTests( CEnvironment& env )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNext.Hlms" );

    bool modulesMounted = false;
    GUCEF_TESTFW_TESTCASE( "T4: the data of OgreNextMain, OgreNextHlmsUnlit and OgreNextHlmsPbs is mounted by the VFS" )
        try
        {
            GUCEF::VFS::CVFS& vfs = env.GetVfs();
            const bool main = vfs.MountModuleData( "OgreNextMain" );
            const bool unlit = vfs.MountModuleData( "OgreNextHlmsUnlit" );
            const bool pbs = vfs.MountModuleData( "OgreNextHlmsPbs" );
            GUCEF_TESTFW_ASSERT_TRUE( main );
            GUCEF_TESTFW_ASSERT_TRUE( unlit );
            GUCEF_TESTFW_ASSERT_TRUE( pbs );
            modulesMounted = main && unlit && pbs;

            GUCEF_TESTFW_ASSERT_TRUE( vfs.FileExists( "OgreNextHlmsUnlit/Hlms/Unlit/GLSL/VertexShader_vs.glsl" ) );
            GUCEF_TESTFW_ASSERT_TRUE( vfs.FileExists( "OgreNextMain/Hlms/Common/GLSL/CrossPlatformSettings_piece_all.glsl" ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "T4: HlmsUnlit and HlmsPbs register from the VFS data, a datablock of each is created" )
        GUCEF_TESTFW_SKIP_IF( !modulesMounted, "the module data is not mounted" );
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetRoot() || GUCEF_NULL == env.GetRenderSystem(), "no Root and render system" );
        try
        {

            // the paths depend on the active render system, which T1 selected: NULL gives the GLSL folders
            Ogre::HlmsUnlit* unlit = GUCEF_NULL;
            {
                Ogre::String dataFolder;
                Ogre::StringVector libraries;
                Ogre::HlmsUnlit::getDefaultPaths( dataFolder, libraries );
                GUCEF_TESTFW_ASSERT_TRUE( "Hlms/Unlit/GLSL" == dataFolder );

                Ogre::Archive* dataArchive = GUCEF_NULL;
                Ogre::ArchiveVec libraryArchives;
                GUCEF_TESTFW_ASSERT_TRUE( LoadHlmsArchives( env, dataFolder, libraries, dataArchive, libraryArchives ) );
                // the constructor throws when the data folder has no template file
                unlit = OGRE_NEW Ogre::HlmsUnlit( dataArchive, &libraryArchives );
                env.GetRoot()->getHlmsManager()->registerHlms( unlit );
            }

            Ogre::HlmsPbs* pbs = GUCEF_NULL;
            {
                Ogre::String dataFolder;
                Ogre::StringVector libraries;
                Ogre::HlmsPbs::getDefaultPaths( dataFolder, libraries );
                GUCEF_TESTFW_ASSERT_TRUE( "Hlms/Pbs/GLSL" == dataFolder );

                Ogre::Archive* dataArchive = GUCEF_NULL;
                Ogre::ArchiveVec libraryArchives;
                GUCEF_TESTFW_ASSERT_TRUE( LoadHlmsArchives( env, dataFolder, libraries, dataArchive, libraryArchives ) );
                pbs = OGRE_NEW Ogre::HlmsPbs( dataArchive, &libraryArchives );
                env.GetRoot()->getHlmsManager()->registerHlms( pbs );
            }
            env.SetHlms( pbs, unlit );

            GUCEF_TESTFW_ASSERT_TRUE( unlit == env.GetRoot()->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT ) );
            GUCEF_TESTFW_ASSERT_TRUE( pbs == env.GetRoot()->getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );

            Ogre::HlmsDatablock* unlitBlock = unlit->createDatablock( "OgreNextTestUnlitBlock", "OgreNextTestUnlitBlock",
                                                                      Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec(),
                                                                      true, Ogre::BLANKSTRING, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != unlitBlock );
            Ogre::HlmsDatablock* pbsBlock = pbs->createDatablock( "OgreNextTestPbsBlock", "OgreNextTestPbsBlock",
                                                                  Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec(),
                                                                  true, Ogre::BLANKSTRING, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != pbsBlock );
            GUCEF_TESTFW_ASSERT_TRUE( unlitBlock == unlit->getDatablock( "OgreNextTestUnlitBlock" ) );
            GUCEF_TESTFW_ASSERT_TRUE( pbsBlock == pbs->getDatablock( "OgreNextTestPbsBlock" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T4: " << e.getFullDescription().c_str() );
            GUCEF_TESTFW_ERRORHERE;
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "T11: PlanarReflections are made without a window and set on HlmsPbs" )
        GUCEF_TESTFW_SKIP_IF( GUCEF_NULL == env.GetHlmsPbs(), "HlmsPbs was not made" );
        try
        {

            // 0 worker threads: the scene work runs on the calling thread and no thread is made
            Ogre::SceneManager* sceneManager = env.GetRoot()->createSceneManager( Ogre::ST_GENERIC, 0, "OgreNextTestPlanarScene" );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != sceneManager );
            Ogre::Camera* camera = sceneManager->createCamera( "OgreNextTestPlanarCamera" );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != camera );

            Ogre::PlanarReflections* reflections = OGRE_NEW Ogre::PlanarReflections( sceneManager, env.GetRoot()->getCompositorManager2(), 500, camera );
            env.GetHlmsPbs()->setPlanarReflections( reflections );
            GUCEF_TESTFW_ASSERT_TRUE( reflections == env.GetHlmsPbs()->getPlanarReflections() );

            env.GetHlmsPbs()->setPlanarReflections( GUCEF_NULL );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL == env.GetHlmsPbs()->getPlanarReflections() );
            OGRE_DELETE reflections;

            sceneManager->destroyCamera( camera );
            env.GetRoot()->destroySceneManager( sceneManager );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "T11: " << e.getFullDescription().c_str() );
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
