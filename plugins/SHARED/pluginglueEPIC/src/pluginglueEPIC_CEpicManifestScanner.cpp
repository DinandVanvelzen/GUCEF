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

#ifndef GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#include "pluginglueEPIC_CSystemEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#include "pluginglueEPIC_CEpicManifestScanner.h"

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

const UInt32 CEpicManifestScanner::MaxFileBytes;
const UInt32 CEpicManifestScanner::MaxManifests;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicManifestScanner::CEpicManifestScanner( const IEpicHostView* view )
    : m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &CSystemEpicHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CEpicManifestScanner::~CEpicManifestScanner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEpicManifestScanner::SetHostView( const IEpicHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &CSystemEpicHostView::Instance();
}

/*-------------------------------------------------------------------------*/

bool
CEpicManifestScanner::GetApps( TEpicInstalledAppVector& apps ) const
{GUCEF_TRACE;

    apps.clear();
    CORE::CString folder;
    CEpicLauncherLocations locations( m_view );
    CORE::CString::StringVector names;
    if ( !locations.GetManifestsFolder( folder ) || !m_view->ListDirectory( folder, names ) )
        return false;

    UInt32 read = 0;
    for ( size_t i=0; i<names.size() && read < MaxManifests; ++i )
    {
        const CORE::CString name = names[ i ].Lowercase();
        const size_t bytes = strlen( name.C_String() );
        if ( bytes <= 5 || 0 != strcmp( name.C_String() + bytes - 5, ".item" ) )
            continue;
        ++read;
        CORE::CString content;
        CEpicInstalledApp app;
        if ( m_view->ReadTextFile( JoinPath( folder, names[ i ] ), MaxFileBytes, content ) && app.ReadItemManifest( content ) )
            apps.push_back( app );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The index of the app of an own app (no main game, or the main game is itself) when there is one, else the first match */
static bool
Prefer( const CEpicInstalledApp& candidate, const CEpicInstalledApp* best )
{GUCEF_TRACE;

    const bool candidateOwn = candidate.mainGameAppName.IsNULLOrEmpty() || EqualsNoCase( candidate.mainGameAppName, candidate.appName );
    if ( GUCEF_NULL == best )
        return true;
    const bool bestOwn = best->mainGameAppName.IsNULLOrEmpty() || EqualsNoCase( best->mainGameAppName, best->appName );
    return candidateOwn && !bestOwn;
}

/*-------------------------------------------------------------------------*/

bool
CEpicManifestScanner::FindByAppName( const CORE::CString& appName, CEpicInstalledApp& app ) const
{GUCEF_TRACE;

    if ( appName.IsNULLOrEmpty() )
        return false;
    TEpicInstalledAppVector apps;
    GetApps( apps );
    const CEpicInstalledApp* best = GUCEF_NULL;
    for ( size_t i=0; i<apps.size(); ++i )
    {
        if ( EqualsNoCase( apps[ i ].appName, appName ) && Prefer( apps[ i ], best ) )
            best = &apps[ i ];
    }
    if ( GUCEF_NULL == best )
        return false;
    app = *best;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicManifestScanner::FindByInstallLocation( const CORE::CString& folder, CEpicInstalledApp& app ) const
{GUCEF_TRACE;

    if ( folder.IsNULLOrEmpty() )
        return false;
    const bool foldCase = EPICHOST_WINDOWS == m_view->GetPlatform() || EPICHOST_MACOS == m_view->GetPlatform();
    const CORE::CString wanted = NormalizeFolder( folder, foldCase );
    const size_t wantedBytes = strlen( wanted.C_String() );

    TEpicInstalledAppVector apps;
    GetApps( apps );
    const CEpicInstalledApp* best = GUCEF_NULL;
    for ( size_t i=0; i<apps.size(); ++i )
    {
        if ( apps[ i ].installLocation.IsNULLOrEmpty() )
            continue;
        const CORE::CString location = NormalizeFolder( apps[ i ].installLocation, foldCase );
        const size_t locationBytes = strlen( location.C_String() );
        if ( wantedBytes >= locationBytes && 0 == strncmp( wanted.C_String(), location.C_String(), locationBytes ) &&
             ( '\0' == wanted.C_String()[ locationBytes ] || '/' == wanted.C_String()[ locationBytes ] ) && Prefer( apps[ i ], best ) )
            best = &apps[ i ];
    }
    if ( GUCEF_NULL == best )
        return false;
    app = *best;
    return true;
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
