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

#include "gucefGUI_CMenuEventData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMenuEventData::CMenuEventData( void )
    : CItemEventData()
    , m_label()
    , m_reason()
    , m_soundId()
    , m_announcementText()
    , m_userTag( 0 )
    , m_holdSeconds( 0.0f )
    , m_variation( 0 )
    , m_activationPath( MENUACTIVATION_CLICK )
    , m_closeReason( MENUCLOSE_HOST )
    , m_focusSource( MENUFOCUSSOURCE_NONE )
    , m_inputDevice( MENUINPUTDEVICE_NONE )
    , m_sizeClass( MENUSIZECLASS_POINTER )
    , m_style( RADIALSTYLE_TILE )
    , m_openTrigger( MENUOPENTRIGGER_RELEASED )
    , m_soundCue( MENUSOUND_OPEN )
    , m_announcementKind( MENUANNOUNCE_OPEN )
    , m_hapticKind( MENUHAPTIC_TICK )
    , m_moved( false )
    , m_interrupt( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMenuEventData::~CMenuEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::Reset( void )
{GUCEF_TRACE;

    source = GUCEF_NULL;
    handled = false;
    index = -1;
    item.Clear();
    m_label.Clear();
    m_reason.Clear();
    m_soundId.Clear();
    m_announcementText.Clear();
    m_userTag = 0;
    m_holdSeconds = 0.0f;
    m_variation = 0;
    m_activationPath = MENUACTIVATION_CLICK;
    m_closeReason = MENUCLOSE_HOST;
    m_focusSource = MENUFOCUSSOURCE_NONE;
    m_inputDevice = MENUINPUTDEVICE_NONE;
    m_soundCue = MENUSOUND_OPEN;
    m_announcementKind = MENUANNOUNCE_OPEN;
    m_hapticKind = MENUHAPTIC_TICK;
    m_moved = false;
    m_interrupt = false;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetLabel( const CString& label )
{GUCEF_TRACE;

    m_label = label;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuEventData::GetLabel( void ) const
{GUCEF_TRACE;

    return m_label;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetUserTag( UInt64 tag )
{GUCEF_TRACE;

    m_userTag = tag;
}

/*-------------------------------------------------------------------------*/

UInt64
CMenuEventData::GetUserTag( void ) const
{GUCEF_TRACE;

    return m_userTag;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetReason( const CString& reason )
{GUCEF_TRACE;

    m_reason = reason;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuEventData::GetReason( void ) const
{GUCEF_TRACE;

    return m_reason;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetActivationPath( TMenuActivationPath path )
{GUCEF_TRACE;

    m_activationPath = path;
}

/*-------------------------------------------------------------------------*/

TMenuActivationPath
CMenuEventData::GetActivationPath( void ) const
{GUCEF_TRACE;

    return m_activationPath;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetCloseReason( TMenuCloseReason reason )
{GUCEF_TRACE;

    m_closeReason = reason;
}

/*-------------------------------------------------------------------------*/

TMenuCloseReason
CMenuEventData::GetCloseReason( void ) const
{GUCEF_TRACE;

    return m_closeReason;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetFocusSource( TMenuFocusSource source )
{GUCEF_TRACE;

    m_focusSource = source;
}

/*-------------------------------------------------------------------------*/

TMenuFocusSource
CMenuEventData::GetFocusSource( void ) const
{GUCEF_TRACE;

    return m_focusSource;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetInputDevice( TMenuInputDevice device )
{GUCEF_TRACE;

    m_inputDevice = device;
}

/*-------------------------------------------------------------------------*/

TMenuInputDevice
CMenuEventData::GetInputDevice( void ) const
{GUCEF_TRACE;

    return m_inputDevice;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetSizeClass( TMenuSizeClass sizeClass )
{GUCEF_TRACE;

    m_sizeClass = sizeClass;
}

/*-------------------------------------------------------------------------*/

TMenuSizeClass
CMenuEventData::GetSizeClass( void ) const
{GUCEF_TRACE;

    return m_sizeClass;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetStyle( TRadialMenuStyle style )
{GUCEF_TRACE;

    m_style = style;
}

/*-------------------------------------------------------------------------*/

TRadialMenuStyle
CMenuEventData::GetStyle( void ) const
{GUCEF_TRACE;

    return m_style;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetOpenTrigger( TMenuOpenTrigger trigger )
{GUCEF_TRACE;

    m_openTrigger = trigger;
}

/*-------------------------------------------------------------------------*/

TMenuOpenTrigger
CMenuEventData::GetOpenTrigger( void ) const
{GUCEF_TRACE;

    return m_openTrigger;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetSoundCue( TMenuSoundCue cue )
{GUCEF_TRACE;

    m_soundCue = cue;
}

/*-------------------------------------------------------------------------*/

TMenuSoundCue
CMenuEventData::GetSoundCue( void ) const
{GUCEF_TRACE;

    return m_soundCue;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetSoundId( const CString& soundId )
{GUCEF_TRACE;

    m_soundId = soundId;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuEventData::GetSoundId( void ) const
{GUCEF_TRACE;

    return m_soundId;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetVariation( UInt32 variation )
{GUCEF_TRACE;

    m_variation = variation;
}

/*-------------------------------------------------------------------------*/

UInt32
CMenuEventData::GetVariation( void ) const
{GUCEF_TRACE;

    return m_variation;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetHoldSeconds( Float32 seconds )
{GUCEF_TRACE;

    m_holdSeconds = seconds;
}

/*-------------------------------------------------------------------------*/

Float32
CMenuEventData::GetHoldSeconds( void ) const
{GUCEF_TRACE;

    return m_holdSeconds;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetHapticKind( TMenuHapticKind kind )
{GUCEF_TRACE;

    m_hapticKind = kind;
}

/*-------------------------------------------------------------------------*/

TMenuHapticKind
CMenuEventData::GetHapticKind( void ) const
{GUCEF_TRACE;

    return m_hapticKind;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetMoved( bool moved )
{GUCEF_TRACE;

    m_moved = moved;
}

/*-------------------------------------------------------------------------*/

bool
CMenuEventData::IsMoved( void ) const
{GUCEF_TRACE;

    return m_moved;
}

/*-------------------------------------------------------------------------*/

void
CMenuEventData::SetAnnouncement( const CString& text, TMenuAnnouncementKind kind, bool interrupt )
{GUCEF_TRACE;

    m_announcementText = text;
    m_announcementKind = kind;
    m_interrupt = interrupt;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuEventData::GetAnnouncementText( void ) const
{GUCEF_TRACE;

    return m_announcementText;
}

/*-------------------------------------------------------------------------*/

TMenuAnnouncementKind
CMenuEventData::GetAnnouncementKind( void ) const
{GUCEF_TRACE;

    return m_announcementKind;
}

/*-------------------------------------------------------------------------*/

bool
CMenuEventData::IsInterrupting( void ) const
{GUCEF_TRACE;

    return m_interrupt;
}

/*-------------------------------------------------------------------------*/

MT::CICloneable*
CMenuEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CMenuEventData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CMenuEventData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CMenuEventData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::GUI::CMenuEventData";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
