/*
 *  pluginglueOGRENEXT_TestApp: tests of the PBS of GUCEF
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextHlmsPbs.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs THlmsPbs;

const CORE::CString PbsPluginGroup = "ogrenexthlmspbstests";

/*-------------------------------------------------------------------------*/

/** Loads the support library with the NULL render system and the VFS plugin, as the bootstrap configuration of an application does */
bool
LoadSystems( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", PbsPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", "OgreNextPlugin", false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

void
UnloadSystems( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PbsPluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( PbsPluginGroup );
    PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** The lines of a text file of the VFS between the line that starts with 'begin' and the next line that is 'end', without white space */
CORE::CString
ReadPiece( const CORE::CString& path, const CORE::CString& begin, const CORE::CString& end )
{GUCEF_TRACE;

    CORE::CDynamicBuffer file;
    CORE::CString text;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( file, path, "rb" ) )
        return text;
    const CORE::CString::StringVector lines = CORE::CString( file.AsConstTypePtr< char >(), file.GetDataSize() ).ParseElements( '\n', false );
    bool isInside = false;
    for ( size_t l=0; l<lines.size(); ++l )
    {
        const CORE::CString line = lines[ l ].Trim( true ).Trim( false );
        if ( isInside && ( line == end || ( end.IsNULLOrEmpty() && lines[ l ].StartsWith( "@end" ) ) ) )
            return text;
        if ( isInside )
            text += line + "\n";
        isInside = isInside || line.HasSubstr( begin ) == 0;
    }
    return CORE::CString();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextHlmsPbsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.HlmsPbs" );

    GUCEF_TESTFW_TESTCASE( "PBS of GUCEF: it is what the setup registers, the switch of the setup reaches it, and a datablock without a texture in the slot has no occlusion map" )
        try
        {
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                ASSERT_TRUE( LoadSystems() );
                PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
                rootSetup.SetOcclusionMaps( 0 == pass );
                ASSERT_TRUE( rootSetup.InitialiseRoot( "Null" ) );
                ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingleton().createRenderWindow( "HlmsPbsTestWindow", 64, 64, false ) );
                ASSERT_TRUE( rootSetup.RegisterHlms() );
                THlmsPbs* hlms = dynamic_cast< THlmsPbs* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
                ASSERT_TRUE( GUCEF_NULL != hlms && ( 0 == pass ) == hlms->IsOcclusionEnabled() );
                if ( GUCEF_NULL != hlms )
                {
                    Ogre::HlmsPbsDatablock* datablock = static_cast< Ogre::HlmsPbsDatablock* >( hlms->createDatablock( "Occluded", "Occluded", Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
                    ASSERT_FALSE( THlmsPbs::HasOcclusionMap( *datablock ) );
                    THlmsPbs::SetOcclusionStrength( *datablock, 0.75f );
                    const Ogre::Vector4 values = datablock->getDetailMapOffsetScale( THlmsPbs::OcclusionDetailMap );
                    ASSERT_TRUE( 0.75f == values.x && 0.0f == values.z && 0.0f == values.w && 0.0f == datablock->getDetailMapWeight( THlmsPbs::OcclusionDetailMap ) );
                    ASSERT_FALSE( THlmsPbs::HasOcclusionMap( *datablock ) );
                }
                UnloadSystems();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PBS of GUCEF: the occlusion piece holds the text of the ambient light piece of OgreNext that it replaces" )
        try
        {
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().MountModuleData( "OgreNextHlmsPbs" ) && VFS::CVfsGlobal::Instance()->GetVfs().MountModuleData( "pluginglueOGRENEXT" ) );
            const CORE::CString stock = ReadPiece( "OgreNextHlmsPbs/Hlms/Pbs/Any/AmbientLighting_piece_ps.any", "@piece( DoAmbientLighting )", CORE::CString() );
            const CORE::CString own = ReadPiece( CORE::CString( "pluginglueOGRENEXT/" ) + THlmsPbs::LibraryFolder + "/GucefOcclusion_piece_ps.any", "//\tstock begin", "//\tstock end" );
            ASSERT_TRUE( stock.Length() > 500 && stock == own );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
