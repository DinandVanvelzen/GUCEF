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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefGUI_CMenuItem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DirectionNames[ 9 ] = { "", "N", "NE", "E", "SE", "S", "SW", "W", "NW" };

const Float32 QuarterTurnStep = 0.785398163397448f;     /**< 45 degrees in radians */

bool
AsksConfirmation( CMenuItem::EConfirmMode mode )
{
    return CMenuItem::CONFIRM_HOLD == mode || CMenuItem::CONFIRM_PRESS_TWICE == mode;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMenuItem::CMenuItem( void )
    : m_id()
    , m_label()
    , m_icon()
    , m_description()
    , m_shortcutActionId()
    , m_shortcutText()
    , m_disabledReason()
    , m_direction( COMPASS_AUTO )
    , m_role( ROLE_NORMAL )
    , m_confirmMode( CONFIRM_BY_ROLE )
    , m_subMenu( GUCEF_NULL )
    , m_userTag( 0 )
    , m_enabled( true )
    , m_checked( false )
    , m_separatorBefore( false )
    , m_subMenuDeferred( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMenuItem::CMenuItem( const CString& id, const CString& label, const CString& icon, ECompassDirection direction )
    : m_id( id )
    , m_label( label )
    , m_icon( icon )
    , m_description()
    , m_shortcutActionId()
    , m_shortcutText()
    , m_disabledReason()
    , m_direction( direction )
    , m_role( ROLE_NORMAL )
    , m_confirmMode( CONFIRM_BY_ROLE )
    , m_subMenu( GUCEF_NULL )
    , m_userTag( 0 )
    , m_enabled( true )
    , m_checked( false )
    , m_separatorBefore( false )
    , m_subMenuDeferred( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetId( const CString& id )
{GUCEF_TRACE;

    m_id = id;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuItem::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetLabel( const CString& label )
{GUCEF_TRACE;

    m_label = label;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuItem::GetLabel( void ) const
{GUCEF_TRACE;

    return m_label;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetIcon( const CString& iconName )
{GUCEF_TRACE;

    m_icon = iconName;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuItem::GetIcon( void ) const
{GUCEF_TRACE;

    return m_icon;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetDescription( const CString& text )
{GUCEF_TRACE;

    m_description = text;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuItem::GetDescription( void ) const
{GUCEF_TRACE;

    return m_description;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetDirection( ECompassDirection direction )
{GUCEF_TRACE;

    m_direction = direction;
}

/*-------------------------------------------------------------------------*/

CMenuItem::ECompassDirection
CMenuItem::GetDirection( void ) const
{GUCEF_TRACE;

    return m_direction;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetShortcutActionId( const CString& actionId )
{GUCEF_TRACE;

    m_shortcutActionId = actionId;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuItem::GetShortcutActionId( void ) const
{GUCEF_TRACE;

    return m_shortcutActionId;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetShortcutText( const CString& text )
{GUCEF_TRACE;

    m_shortcutText = text;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuItem::GetShortcutText( void ) const
{GUCEF_TRACE;

    return m_shortcutText;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetEnabled( bool enabled, const CString& disabledReason )
{GUCEF_TRACE;

    m_enabled = enabled;
    if ( enabled )
        m_disabledReason.Clear();
    else
        m_disabledReason = disabledReason;
}

/*-------------------------------------------------------------------------*/

bool
CMenuItem::IsEnabled( void ) const
{GUCEF_TRACE;

    return m_enabled;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuItem::GetDisabledReason( void ) const
{GUCEF_TRACE;

    return m_disabledReason;
}

/*-------------------------------------------------------------------------*/

bool
CMenuItem::SetRole( ERole role )
{GUCEF_TRACE;

    if ( ROLE_PRIMARY == role && AsksConfirmation( m_confirmMode ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "MenuItem " << m_id << ": an item that asks for a confirmation cannot be the primary item, the role stays as it was" );
        return false;
    }
    m_role = role;
    return true;
}

/*-------------------------------------------------------------------------*/

CMenuItem::ERole
CMenuItem::GetRole( void ) const
{GUCEF_TRACE;

    return m_role;
}

/*-------------------------------------------------------------------------*/

bool
CMenuItem::SetConfirmMode( EConfirmMode mode )
{GUCEF_TRACE;

    if ( ROLE_PRIMARY == m_role && AsksConfirmation( mode ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "MenuItem " << m_id << ": the primary item cannot ask for a confirmation, the confirm mode stays as it was" );
        return false;
    }
    m_confirmMode = mode;
    return true;
}

/*-------------------------------------------------------------------------*/

CMenuItem::EConfirmMode
CMenuItem::GetConfirmMode( void ) const
{GUCEF_TRACE;

    return m_confirmMode;
}

/*-------------------------------------------------------------------------*/

bool
CMenuItem::IsConsequential( void ) const
{GUCEF_TRACE;

    if ( AsksConfirmation( m_confirmMode ) )
        return true;
    return CONFIRM_BY_ROLE == m_confirmMode && ROLE_CONSEQUENTIAL == m_role;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetChecked( bool checked )
{GUCEF_TRACE;

    m_checked = checked;
}

/*-------------------------------------------------------------------------*/

bool
CMenuItem::IsChecked( void ) const
{GUCEF_TRACE;

    return m_checked;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetSeparatorBefore( bool separator )
{GUCEF_TRACE;

    m_separatorBefore = separator;
}

/*-------------------------------------------------------------------------*/

bool
CMenuItem::HasSeparatorBefore( void ) const
{GUCEF_TRACE;

    return m_separatorBefore;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetSubMenu( const CMenuModel* subMenu )
{GUCEF_TRACE;

    m_subMenu = subMenu;
}

/*-------------------------------------------------------------------------*/

const CMenuModel*
CMenuItem::GetSubMenu( void ) const
{GUCEF_TRACE;

    return m_subMenu;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetSubMenuDeferred( bool deferred )
{GUCEF_TRACE;

    m_subMenuDeferred = deferred;
}

/*-------------------------------------------------------------------------*/

bool
CMenuItem::IsSubMenuDeferred( void ) const
{GUCEF_TRACE;

    return m_subMenuDeferred;
}

/*-------------------------------------------------------------------------*/

bool
CMenuItem::HasSubMenu( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_subMenu || m_subMenuDeferred;
}

/*-------------------------------------------------------------------------*/

void
CMenuItem::SetUserTag( UInt64 tag )
{GUCEF_TRACE;

    m_userTag = tag;
}

/*-------------------------------------------------------------------------*/

UInt64
CMenuItem::GetUserTag( void ) const
{GUCEF_TRACE;

    return m_userTag;
}

/*-------------------------------------------------------------------------*/

const char*
CMenuItem::GetDirectionName( ECompassDirection direction )
{GUCEF_TRACE;

    const UInt32 index = (UInt32) direction;
    return index < 9 ? DirectionNames[ index ] : DirectionNames[ 0 ];
}

/*-------------------------------------------------------------------------*/

CMenuItem::ECompassDirection
CMenuItem::ParseDirection( const CString& name )
{GUCEF_TRACE;

    const CString upper = name.Uppercase();
    for ( UInt32 i=1; i<9; ++i )
        if ( upper == DirectionNames[ i ] )
            return (ECompassDirection) i;
    return COMPASS_AUTO;
}

/*-------------------------------------------------------------------------*/

Float32
CMenuItem::GetDirectionAngle( ECompassDirection direction )
{GUCEF_TRACE;

    if ( COMPASS_AUTO == direction )
        return 0.0f;
    return QuarterTurnStep * (Float32) ( (UInt32) direction - 1 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
