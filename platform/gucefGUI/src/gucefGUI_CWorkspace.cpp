/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#include "gucefGUI_CWorkspace.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkspace::BadgeChangedEvent = "GUCEF::GUI::CWorkspace::BadgeChangedEvent";
const CORE::CEvent CWorkspace::LeaveAnsweredEvent = "GUCEF::GUI::CWorkspace::LeaveAnsweredEvent";
const CORE::CEvent CWorkspace::LocationChangedEvent = "GUCEF::GUI::CWorkspace::LocationChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkspace::RegisterEvents( void )
{GUCEF_TRACE;

    BadgeChangedEvent.Initialize();
    LeaveAnsweredEvent.Initialize();
    LocationChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkspace::CWorkspace( const CString& id, const CString& title, const CString& shortTitle )
    : CORE::CObservingNotifier()
    , m_id( id )
    , m_title( title )
    , m_shortTitle( shortTitle )
    , m_root( GUCEF_NULL )
    , m_manager( GUCEF_NULL )
    , m_shortcuts()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkspace::~CWorkspace()
{GUCEF_TRACE;

    // the manager hears of it by the destruction event and lets go of the workspace
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

const CString&
CWorkspace::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

const CString&
CWorkspace::GetTitle( void ) const
{GUCEF_TRACE;

    return m_title;
}

/*-------------------------------------------------------------------------*/

const CString&
CWorkspace::GetShortTitle( void ) const
{GUCEF_TRACE;

    return m_shortTitle.IsNULLOrEmpty() ? m_title : m_shortTitle;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspace::GetTooltip( void ) const
{GUCEF_TRACE;

    return m_title;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspace::GetBadge( void ) const
{GUCEF_TRACE;

    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspace::IsBuilt( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_root;
}

/*-------------------------------------------------------------------------*/

CWidget*
CWorkspace::GetRoot( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

CWorkspaceManager*
CWorkspace::GetManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

void
CWorkspace::GetDefaultLayout( UInt32 width, UInt32 height, CLayoutState& layout ) const
{GUCEF_TRACE;

    layout.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CWorkspace::HasLayoutPerResolutionClass( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspace::GetLocation( void ) const
{GUCEF_TRACE;

    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspace::RestoreLocation( const CString& location )
{GUCEF_TRACE;

    return location.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CWorkspace::ELeaveAnswer
CWorkspace::OnLeaveRequested( const CString& nextId )
{GUCEF_TRACE;

    return LEAVE_NOW;
}

/*-------------------------------------------------------------------------*/

CKeyboardShortcutMap&
CWorkspace::GetShortcuts( void )
{GUCEF_TRACE;

    return m_shortcuts;
}

/*-------------------------------------------------------------------------*/

const CKeyboardShortcutMap&
CWorkspace::GetShortcuts( void ) const
{GUCEF_TRACE;

    return m_shortcuts;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspace::HandleAction( const CString& actionId )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CString
CWorkspace::GetMenuTitle( void ) const
{GUCEF_TRACE;

    return m_title;
}

/*-------------------------------------------------------------------------*/

void
CWorkspace::GetMenuItems( TContextMenuItemVector& items ) const
{GUCEF_TRACE;

    items.clear();
}

/*-------------------------------------------------------------------------*/

bool
CWorkspace::SaveState( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkspace::LoadState( const CORE::CDataNode& node )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkspace::AnswerLeave( bool leave )
{GUCEF_TRACE;

    CORE::TCloneableBool answer( leave );
    NotifyObservers( LeaveAnsweredEvent, &answer );
}

/*-------------------------------------------------------------------------*/

void
CWorkspace::NotifyBadgeChanged( void )
{GUCEF_TRACE;

    NotifyObservers( BadgeChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkspace::NotifyLocationChanged( void )
{GUCEF_TRACE;

    NotifyObservers( LocationChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkspace::SetTitle( const CString& title )
{GUCEF_TRACE;

    if ( title == m_title )
        return;
    m_title = title;
    NotifyObservers( BadgeChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkspace::SetShortTitle( const CString& shortTitle )
{GUCEF_TRACE;

    if ( shortTitle == m_shortTitle )
        return;
    m_shortTitle = shortTitle;
    NotifyObservers( BadgeChangedEvent );
}

/*-------------------------------------------------------------------------*/

const CString&
CWorkspace::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CWorkspace";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
