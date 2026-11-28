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

#ifndef GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#include "pluginglueEPIC_CSystemEpicHostView.h"
#define GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CSYSTEMEPICHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#include "pluginglueEPIC_CEpicLauncherLocations.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicLauncherLocations::CEpicLauncherLocations( const IEpicHostView* view )
    : m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &CSystemEpicHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CEpicLauncherLocations::~CEpicLauncherLocations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEpicLauncherLocations::SetHostView( const IEpicHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &CSystemEpicHostView::Instance();
}

/*-------------------------------------------------------------------------*/

bool
CEpicLauncherLocations::GetEpicDataRoot( CORE::CString& folder ) const
{GUCEF_TRACE;

    folder.Clear();
    switch ( m_view->GetPlatform() )
    {
        case EPICHOST_WINDOWS:
        {
            const CORE::CString programData = m_view->GetEnvironmentValue( "ProgramData" );
            if ( programData.IsNULLOrEmpty() )
                return false;
            folder = JoinPath( programData, "Epic" );
            return true;
        }
        case EPICHOST_MACOS:
        {
            const CORE::CString home = m_view->GetHomeDirectory();
            if ( home.IsNULLOrEmpty() )
                return false;
            folder = JoinPath( JoinPath( JoinPath( home, "Library" ), "Application Support" ), "Epic" );
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CEpicLauncherLocations::GetLauncherInstalledPath( CORE::CString& path ) const
{GUCEF_TRACE;

    path.Clear();
    CORE::CString root;
    if ( !GetEpicDataRoot( root ) )
        return false;
    path = JoinPath( JoinPath( root, "UnrealEngineLauncher" ), "LauncherInstalled.dat" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEpicLauncherLocations::GetManifestsFolder( CORE::CString& folder ) const
{GUCEF_TRACE;

    folder.Clear();
    CORE::CString root;
    if ( !GetEpicDataRoot( root ) )
        return false;
    folder = JoinPath( JoinPath( JoinPath( root, "EpicGamesLauncher" ), "Data" ), "Manifests" );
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
