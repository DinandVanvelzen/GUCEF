/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreLineLogRecorder.h"
#include "TestOgreLinePluginRouting.h"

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

const char* const RoutingGroupName = "coexistencepluginrouting";

/** The plugin of the line that registers the archive factories reading through the VFS: a plugin that every line has and that needs no render system */
CORE::CString
GetVfsPluginName( EOgreLine line )
{GUCEF_TRACE;

    return OGRELINE_OGRENEXT == line ? "OgreNextPlugin_GucefVFS" : "OgrePlugin_GucefVFS";
}

/*-------------------------------------------------------------------------*/

/** Loads a group with one plugin entry of the module of the line, offered with the given type (empty for none). The result of the configuration is returned */
bool
LoadRoutingEntry( EOgreLine moduleLine, const CORE::CString& offeredType, bool loadFailAllowed )
{GUCEF_TRACE;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", RoutingGroupName );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, GetVfsPluginName( moduleLine ), offeredType, loadFailAllowed );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

void
UnloadRoutingGroup( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( RoutingGroupName );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( RoutingGroupName );
}

/*-------------------------------------------------------------------------*/

/** The number of messages of the plugin control that say the module of the line was registered with the plugin manager of the type */
UInt32
CountRegistered( COgreLineLogRecorder& recorder, EOgreLine moduleLine, EOgreLine managerLine )
{GUCEF_TRACE;

    const CORE::CString::StringVector found = recorder.Find( "Registered module with name", "plugin manager of type \"" + GetOgreLinePluginType( managerLine ) + "\"" );
    UInt32 count = 0;
    for ( size_t i=0; i<found.size(); ++i )
        if ( found[ i ].HasSubstr( GetVfsPluginName( moduleLine ), true ) >= 0 )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** The number of messages of the adapter of the line that refuse the plugin of the other line */
UInt32
CountRefused( COgreLineLogRecorder& recorder, EOgreLine moduleLine )
{GUCEF_TRACE;

    const CORE::CString::StringVector found = recorder.Find( "Refusing module", GetVfsPluginName( moduleLine ) );
    UInt32 count = 0;
    const CORE::CString reason = OGRELINE_OGRENEXT == moduleLine ? "belongs to the OgreNext line" : "belongs to the Ogre 1.x line";
    for ( size_t i=0; i<found.size(); ++i )
        if ( found[ i ].HasSubstr( reason, true ) >= 0 )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** A plugin that is offered with the type of its own line, or with none, is registered at the manager of its line and at no other */
void
CheckPluginIsTaken( EOgreLine moduleLine, bool typed )
{GUCEF_TRACE;

    const EOgreLine otherLine = OGRELINE_OGRENEXT == moduleLine ? OGRELINE_OGRE1X : OGRELINE_OGRENEXT;

    COgreLineLogRecorder recorder;
    ASSERT_TRUE( LoadRoutingEntry( moduleLine, typed ? GetOgreLinePluginType( moduleLine ) : CORE::CString::Empty, false ) );
    ASSERT_TRUE( 1 == CountRegistered( recorder, moduleLine, moduleLine ) );
    ASSERT_TRUE( 0 == CountRegistered( recorder, moduleLine, otherLine ) );
    ASSERT_TRUE( 0 == recorder.Count( "Failed to register module", GetVfsPluginName( moduleLine ) ) );

    // a plugin that is offered with its own type is not offered to the other manager at all; one without a type may be refused there first
    if ( typed )
        ASSERT_TRUE( 0 == CountRefused( recorder, moduleLine ) );
    else
        ASSERT_TRUE( CountRefused( recorder, moduleLine ) <= 1 );

    UnloadRoutingGroup();
}

/*-------------------------------------------------------------------------*/

/** A plugin of one line that is offered with the type of the other line is refused with a reason in the log and is registered nowhere */
void
CheckPluginIsRefused( EOgreLine moduleLine )
{GUCEF_TRACE;

    const EOgreLine otherLine = OGRELINE_OGRENEXT == moduleLine ? OGRELINE_OGRE1X : OGRELINE_OGRENEXT;

    COgreLineLogRecorder recorder;
    LoadRoutingEntry( moduleLine, GetOgreLinePluginType( otherLine ), true );
    ASSERT_TRUE( 1 == CountRefused( recorder, moduleLine ) );
    ASSERT_TRUE( 1 == recorder.Count( "Failed to register module", GetVfsPluginName( moduleLine ) ) );
    ASSERT_TRUE( 0 == CountRegistered( recorder, moduleLine, moduleLine ) );
    ASSERT_TRUE( 0 == CountRegistered( recorder, moduleLine, otherLine ) );
    UnloadRoutingGroup();
}

}

/*-------------------------------------------------------------------------*/

void
PerformPluginRoutingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.PluginRouting" );

    GUCEF_TESTFW_TESTCASE( "T4 Plugin routing: plugin entries of both lines with their own type, or none, reach the plugin manager of their line, and an entry with the type of the other line is refused with a reason" )
        try
        {
            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRE1X ) );
            ASSERT_TRUE( LoadOgreLine( OGRELINE_OGRENEXT ) );

            CheckPluginIsTaken( OGRELINE_OGRE1X, true );
            CheckPluginIsTaken( OGRELINE_OGRENEXT, true );
            CheckPluginIsTaken( OGRELINE_OGRE1X, false );
            CheckPluginIsTaken( OGRELINE_OGRENEXT, false );
            CheckPluginIsRefused( OGRELINE_OGRE1X );
            CheckPluginIsRefused( OGRELINE_OGRENEXT );

            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRENEXT ) );
            ASSERT_TRUE( UnloadOgreLine( OGRELINE_OGRE1X ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
