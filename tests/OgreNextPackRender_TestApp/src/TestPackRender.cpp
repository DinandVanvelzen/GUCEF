/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#include "OgreException.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "TestExamplePack.h"
#include "TestPackEngine.h"
#include "TestPackRender.h"
#include "TestPackShots.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const PackPluginGroup = "OgreNextPackRender_Pack";

/** Both sides of the cube of the example project */
static const char* const ExampleShots =
    "{\"pictures\":["
    "{\"name\":\"cube\",\"width\":320,\"height\":240,\"objects\":[{\"scene\":\"@\"}]},"
    "{\"name\":\"cube_turned\",\"width\":320,\"height\":240,\"differsFrom\":\"cube\",\"ground\":{\"y\":-0.5},\"objects\":[{\"scene\":\"@\",\"yaw\":20}]}],"
    "\"sounds\":[{\"name\":\"click\",\"file\":\"sounds/click.ogg\"}]}";

/*-------------------------------------------------------------------------*/

/** The first scene of the pack that is mounted */
static CORE::CString
FindScene( void )
{GUCEF_TRACE;

    CORE::CString::StringSet filters;
    filters.insert( "*.scene.json" );
    VFS::CVFS::TStringVector files;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, CORE::CString::Empty, true, true, filters, GUCEF_UINT32MAX );
    return files.empty() ? CORE::CString::Empty : files[ 0 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNextPackRender" );

    CExamplePack example;
    CORE::CString packFile = CORE::GetEnv( "GUCEF_TEST_RENDER_PACK" );
    const CORE::CString shotsFile = CORE::GetEnv( "GUCEF_TEST_RENDER_SHOTS" );
    const CORE::CString pictureFolder = CORE::GetEnv( "GUCEF_TEST_SHOT_DIR" );
    const bool isExample = packFile.IsNULLOrEmpty();
    bool isMounted = false;
    bool isStarted = false;

    GUCEF_TESTFW_TESTCASE( "PackRender: a model, a sound and the media of the engine are built into a pack that is mounted alone" )
        try
        {
            const char* const plugins[] = { "dstorepluginJSONPARSER", "codecspluginZSTD", "codecspluginMONOCYPHER", "vfspluginGUPPACK", "audiocodecpluginOGG" };
            for ( size_t p=0; p<sizeof( plugins ) / sizeof( plugins[ 0 ] ); ++p )
                ASSERT_TRUE( CPackEngine::LoadPlugin( plugins[ p ], PackPluginGroup, false ) );
            if ( isExample )
                packFile = example.Build();
            ASSERT_TRUE( !packFile.IsNULLOrEmpty() );
            isMounted = CPackEngine::MountPack( packFile );
            ASSERT_TRUE( isMounted );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( isMounted )
    {
        GUCEF_TESTFW_TESTCASE( "PackRender: OgreNext starts with the media in the pack" )
            if ( CORE::GetEnv( "GUCEF_TEST_RENDER_GPU" ) == "0" )
                GUCEF_TESTFW_SKIP( "GUCEF_TEST_RENDER_GPU=0" );
            try
            {
                isStarted = CPackEngine::Start();
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackRender: " << e.getFullDescription() );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
            // a pack that was asked for has to be drawn
            if ( !isStarted && isExample )
                GUCEF_TESTFW_SKIP( "the renderer cannot be used on this system" );
            ASSERT_TRUE( isStarted );
        GUCEF_TESTFW_TESTCASE_END
    }

    if ( isStarted )
    {
        GUCEF_TESTFW_TESTCASE( "PackRender: the pictures and the sounds come from the pack, nothing else is mounted" )
            try
            {
                CORE::CString text( ExampleShots );
                if ( isExample )
                {
                    const CORE::CString scene = FindScene();
                    ASSERT_TRUE( !scene.IsNULLOrEmpty() );
                    text = text.ReplaceSubstr( "@", scene );
                }
                else
                    ASSERT_TRUE( CORE::LoadTextFileAsString( shotsFile, text ) );
                CORE::CDataNode shots, results;
                ASSERT_TRUE( CCanonicalJson::Parse( text, shots ) );
                bool isGood = false;
                {
                    CPackShots drawer( pictureFolder );
                    isGood = drawer.Run( shots, results );
                }
                CORE::CString others, locations;
                const bool isAlone = CPackEngine::HasOnlyThePack( others );
                const bool isOnlyVfs = CPackEngine::HasOnlyVfsLocations( locations );
                results.SetAttribute( "isOnlyThePackMounted", isAlone );
                results.SetAttribute( "otherMounts", others );
                results.SetAttribute( "otherLocations", locations );
                const CORE::CString json = CCanonicalJson::ToJson( results );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackRender: " << json );
                if ( !pictureFolder.IsNULLOrEmpty() )
                    ASSERT_TRUE( CORE::WriteStringAsTextFile( CORE::CombinePath( pictureFolder, "results.json" ), json ) );
                ASSERT_TRUE( isAlone );
                ASSERT_TRUE( isOnlyVfs );
                ASSERT_TRUE( isGood );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackRender: " << e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }

    CPackEngine::Stop();
    CPackEngine::UnmountPack();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PackPluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( PackPluginGroup );
}

/*-------------------------------------------------------------------------*/
