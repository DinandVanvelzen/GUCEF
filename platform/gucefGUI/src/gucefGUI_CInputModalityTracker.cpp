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

#ifndef GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#include "gucefINPUT_CInputControllerBridge.h"
#define GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H ? */

#include "gucefGUI_CInputModalityTracker.h"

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

const CORE::CEvent CInputModalityTracker::ModalityChangedEvent = "GUCEF::GUI::CInputModalityTracker::ModalityChangedEvent";

const Float32 CInputModalityTracker::MouseMoveThresholdInMillimeters = 3.0f;
const Float32 CInputModalityTracker::StickMarginOverInnerDeadZone = 0.2f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CInputModalityTracker::RegisterEvents( void )
{GUCEF_TRACE;

    ModalityChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CInputModalityTracker::CInputModalityTracker( void )
    : CORE::CNotifier()
    , m_modality( INPUTMODALITY_MOUSE )
    , m_gamepadFamily( INPUT::GAMEPADFAMILY_GENERIC )
    , m_mouseMoveAccumulated( 0.0f )
    , m_lastBridgeSerial( 0 )
    , m_steamPointerCountsAsGamepad( true )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CInputModalityTracker::~CInputModalityTracker()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TInputModality
CInputModalityTracker::GetModality( void ) const
{GUCEF_TRACE;

    return m_modality;
}

/*-------------------------------------------------------------------------*/

bool
CInputModalityTracker::SetModality( TInputModality modality )
{GUCEF_TRACE;

    m_mouseMoveAccumulated = 0.0f;
    if ( modality == m_modality )
        return false;
    m_modality = modality;
    CORE::TCloneableInt32 data( (Int32) modality );
    NotifyObservers( ModalityChangedEvent, &data );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputModalityTracker::NoteInput( TInputModality modality )
{GUCEF_TRACE;

    return SetModality( modality );
}

/*-------------------------------------------------------------------------*/

bool
CInputModalityTracker::NotePointerInput( bool fromController )
{GUCEF_TRACE;

    if ( fromController && m_steamPointerCountsAsGamepad )
        return false;
    return SetModality( INPUTMODALITY_MOUSE );
}

/*-------------------------------------------------------------------------*/

bool
CInputModalityTracker::NoteMouseMove( Float32 millimeters, TInputModality modality )
{GUCEF_TRACE;

    if ( modality == m_modality )
    {
        m_mouseMoveAccumulated = 0.0f;
        return false;
    }
    m_mouseMoveAccumulated += millimeters < 0.0f ? -millimeters : millimeters;
    if ( m_mouseMoveAccumulated <= MouseMoveThresholdInMillimeters )
        return false;
    return SetModality( modality );
}

/*-------------------------------------------------------------------------*/

bool
CInputModalityTracker::NoteStick( Float32 deflection, Float32 innerDeadZone )
{GUCEF_TRACE;

    if ( deflection <= innerDeadZone + StickMarginOverInnerDeadZone )
        return false;
    return SetModality( INPUTMODALITY_GAMEPAD );
}

/*-------------------------------------------------------------------------*/

bool
CInputModalityTracker::PollBridge( const INPUT::CInputControllerBridge& bridge )
{GUCEF_TRACE;

    const UInt64 serial = bridge.GetLastActiveSerial();
    if ( serial == m_lastBridgeSerial )
        return false;
    m_lastBridgeSerial = serial;
    switch ( bridge.GetLastActiveDeviceClass() )
    {
        case INPUT::INPUTBRIDGEDEVICECLASS_KEYBOARD:
            return SetModality( INPUTMODALITY_KEYBOARD );
        case INPUT::INPUTBRIDGEDEVICECLASS_MOUSE:
            return SetModality( INPUTMODALITY_MOUSE );
        case INPUT::INPUTBRIDGEDEVICECLASS_TOUCH:
            return SetModality( INPUTMODALITY_TOUCH );
        case INPUT::INPUTBRIDGEDEVICECLASS_GAMEPAD:
        case INPUT::INPUTBRIDGEDEVICECLASS_RAW_DEVICE:
        {
            m_gamepadFamily = bridge.GetLastActiveGamepadFamily();
            return SetModality( INPUTMODALITY_GAMEPAD );
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

TInputPromptFamily
CInputModalityTracker::GetPromptFamily( void ) const
{GUCEF_TRACE;

    switch ( m_modality )
    {
        case INPUTMODALITY_GAMEPAD: return INPUTPROMPTFAMILY_GAMEPAD;
        case INPUTMODALITY_TOUCH:   return INPUTPROMPTFAMILY_TOUCH;
        default:                    return INPUTPROMPTFAMILY_KEYBOARD;
    }
}

/*-------------------------------------------------------------------------*/

INPUT::EGamepadFamily
CInputModalityTracker::GetGamepadFamily( void ) const
{GUCEF_TRACE;

    return m_gamepadFamily;
}

/*-------------------------------------------------------------------------*/

TMenuSizeClass
CInputModalityTracker::GetDefaultMenuSizeClass( void ) const
{GUCEF_TRACE;

    switch ( m_modality )
    {
        case INPUTMODALITY_GAMEPAD: return MENUSIZECLASS_GAMEPAD;
        case INPUTMODALITY_TOUCH:   return MENUSIZECLASS_TOUCH;
        default:                    return MENUSIZECLASS_POINTER;
    }
}

/*-------------------------------------------------------------------------*/

TMenuInputDevice
CInputModalityTracker::GetMenuInputDevice( void ) const
{GUCEF_TRACE;

    switch ( m_modality )
    {
        case INPUTMODALITY_TOUCH:       return MENUINPUTDEVICE_TOUCH;
        case INPUTMODALITY_PEN:         return MENUINPUTDEVICE_PEN;
        case INPUTMODALITY_KEYBOARD:    return MENUINPUTDEVICE_KEYBOARD;
        case INPUTMODALITY_GAMEPAD:     return MENUINPUTDEVICE_GAMEPAD;
        default:                        return MENUINPUTDEVICE_MOUSE;
    }
}

/*-------------------------------------------------------------------------*/

void
CInputModalityTracker::SetSteamPointerCountsAsGamepad( bool countsAsGamepad )
{GUCEF_TRACE;

    m_steamPointerCountsAsGamepad = countsAsGamepad;
}

/*-------------------------------------------------------------------------*/

bool
CInputModalityTracker::GetSteamPointerCountsAsGamepad( void ) const
{GUCEF_TRACE;

    return m_steamPointerCountsAsGamepad;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
