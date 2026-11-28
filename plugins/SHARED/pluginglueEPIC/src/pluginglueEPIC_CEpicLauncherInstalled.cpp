/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H
#include "pluginglueEPIC_CEpicLauncherLocations.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHERLOCATIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_EPICJSON_H
#include "pluginglueEPIC_EpicJson.h"
#define GUCEF_PLUGINGLUE_EPIC_EPICJSON_H
#endif /* GUCEF_PLUGINGLUE_EPIC_EPICJSON_H ? */

#include "pluginglueEPIC_CEpicLauncherInstalled.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CEpicLauncherInstalled::MaxFileBytes;
const UInt32 CEpicLauncherInstalled::MaxApps;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicLauncherInstalled::CEpicLauncherInstalled( void )
    : m_apps()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEpicLauncherInstalled::~CEpicLauncherInstalled()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEpicLauncherInstalled::Clear( void )
{GUCEF_TRACE;

    m_apps.clear();
}

/*-------------------------------------------------------------------------*/

bool
CEpicLauncherInstalled::Parse( const CORE::CString& text )
{GUCEF_TRACE;

    m_apps.clear();

    CORE::CDataNode root;
    if ( !ParseJsonText( text, MaxFileBytes, root ) )
        return false;

    // the codec gives the list as a child of the document or of the root
    const CORE::CDataNode* list = GUCEF_NULL;
    const CORE::CDataNode* holder = FindNodeWithMember( root, "InstallationList" );
    if ( GUCEF_NULL != holder )
        list = holder->FindChild( "InstallationList" );
    if ( GUCEF_NULL == list )
        return false;

    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() && m_apps.size() < MaxApps )
    {
        if ( GUCEF_NULL != (*i) )
        {
            CEpicInstalledApp app;
            if ( app.ReadInstallationEntry( *(*i) ) )
                m_apps.push_back( app );
        }
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicLauncherInstalled::Load( const IEpicHostView& view )
{GUCEF_TRACE;

    m_apps.clear();
    CORE::CString path;
    CEpicLauncherLocations locations( &view );
    if ( !locations.GetLauncherInstalledPath( path ) )
        return false;
    CORE::CString content;
    if ( !view.ReadTextFile( path, MaxFileBytes, content ) )
        return false;
    return Parse( content );
}

/*-------------------------------------------------------------------------*/

const TEpicInstalledAppVector&
CEpicLauncherInstalled::GetApps( void ) const
{GUCEF_TRACE;

    return m_apps;
}

/*-------------------------------------------------------------------------*/

bool
CEpicLauncherInstalled::FindByAppName( const CORE::CString& appName, CEpicInstalledApp& app ) const
{GUCEF_TRACE;

    if ( appName.IsNULLOrEmpty() )
        return false;
    for ( size_t i=0; i<m_apps.size(); ++i )
    {
        if ( EqualsNoCase( m_apps[ i ].appName, appName ) )
        {
            app = m_apps[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CEpicLauncherInstalled::FindByInstallLocation( const CORE::CString& folder, bool foldCase, CEpicInstalledApp& app ) const
{GUCEF_TRACE;

    if ( folder.IsNULLOrEmpty() )
        return false;
    const CORE::CString wanted = NormalizeFolder( folder, foldCase );
    const char* wantedChars = wanted.C_String();
    const size_t wantedBytes = strlen( wantedChars );
    for ( size_t i=0; i<m_apps.size(); ++i )
    {
        if ( m_apps[ i ].installLocation.IsNULLOrEmpty() )
            continue;
        const CORE::CString location = NormalizeFolder( m_apps[ i ].installLocation, foldCase );
        const size_t locationBytes = strlen( location.C_String() );
        // the folder itself, or a folder below it
        if ( wantedBytes >= locationBytes && 0 == strncmp( wantedChars, location.C_String(), locationBytes ) &&
             ( '\0' == wantedChars[ locationBytes ] || '/' == wantedChars[ locationBytes ] || 0 == locationBytes ) )
        {
            app = m_apps[ i ];
            return true;
        }
    }
    return false;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
