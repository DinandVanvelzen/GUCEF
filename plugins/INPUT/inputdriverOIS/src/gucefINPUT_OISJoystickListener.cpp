/*
 *  inputdriverOIS: GUCEF plugin module proving an input driver backend
 *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefINPUT_OISJoystickListener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CJoyStickListener::CJoyStickListener( const TInputCallbacks& callbacks              ,
                                      OIS::JoyStick& joystick                       ,
                                      const CGamepadMappingDatabase* mappingDatabase )
    : OIS::JoyStickListener()
    , m_callbacks( callbacks )
    , m_axisCount( 0 )
    , m_sliderCount( 0 )
    , m_reporter()
{GUCEF_TRACE;

    const UInt32 buttonCount = (UInt32) joystick.getNumberOfComponents( OIS::OIS_Button );
    m_axisCount = (UInt32) joystick.getNumberOfComponents( OIS::OIS_Axis );
    m_sliderCount = (UInt32) joystick.getNumberOfComponents( OIS::OIS_Slider );
    const UInt32 povCount = (UInt32) joystick.getNumberOfComponents( OIS::OIS_POV );
    m_reporter.SetDevice( joystick.getID(), buttonCount, m_axisCount + 2 * m_sliderCount, povCount );

    const CString name( joystick.vendor().c_str() );
    const CGamepadMapping* mapping = GUCEF_NULL != mappingDatabase ? mappingDatabase->FindMappingByName( name ) : GUCEF_NULL;
    if ( GUCEF_NULL != mapping )
    {
        TGamepadDescriptorC descriptor;
        memset( &descriptor, 0, sizeof( descriptor ) );
        descriptor.structSize = sizeof( TGamepadDescriptorC );
        descriptor.bus = (UInt16) GAMEPADBUS_UNKNOWN;
        descriptor.family = (UInt32) GAMEPADFAMILY_GENERIC;
        descriptor.layoutSource = (UInt32) GAMEPADLAYOUTSOURCE_DATABASE;
        if ( mapping->MapsAxis( GAMEPADAXIS_TRIGGER_LEFT ) || mapping->MapsAxis( GAMEPADAXIS_TRIGGER_RIGHT ) )
            descriptor.capabilities = GAMEPADCAPABILITY_ANALOG_TRIGGERS;
        const UInt32 nameLength = (UInt32) joystick.vendor().size() < sizeof( descriptor.displayName ) - 1 ? (UInt32) joystick.vendor().size() : sizeof( descriptor.displayName ) - 1;
        memcpy( descriptor.displayName, joystick.vendor().c_str(), nameLength );
        const UInt32 guidLength = mapping->GetGuid().ByteSize() > 0 ? mapping->GetGuid().ByteSize() - 1 : 0;
        memcpy( descriptor.mappingGuid, mapping->GetGuid().C_String(), guidLength < sizeof( descriptor.mappingGuid ) - 1 ? guidLength : sizeof( descriptor.mappingGuid ) - 1 );
        m_reporter.SetMapping( *mapping, descriptor );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverOIS: Joystick " << joystick.getID() << " \"" << name << "\": " << buttonCount << " buttons, " <<
               m_axisCount << " axes, " << m_sliderCount << " sliders, " << povCount << " POV hats" <<
               ( GUCEF_NULL != mapping ? ", a gamepad through the mapping of its name" : ", a raw joystick" ) );

    ReadState( joystick.getJoyStickState() );
}

/*-------------------------------------------------------------------------*/

CJoyStickListener::~CJoyStickListener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CJoyStickListener::ReadState( const OIS::JoyStickState& state )
{GUCEF_TRACE;

    for ( UInt32 b=0; b<m_reporter.GetButtonCount() && b<(UInt32)state.mButtons.size(); ++b )
        m_reporter.SetButton( b, state.mButtons[ b ] );
    for ( UInt32 a=0; a<m_axisCount && a<(UInt32)state.mAxes.size(); ++a )
        m_reporter.SetAxis( a, CRawJoystickReporter::NormaliseAxis( state.mAxes[ a ].abs, OIS::JoyStick::MIN_AXIS, OIS::JoyStick::MAX_AXIS ) );
    for ( UInt32 s=0; s<m_sliderCount && s<4; ++s )
    {
        m_reporter.SetAxis( m_axisCount + 2 * s, CRawJoystickReporter::NormaliseAxis( state.mSliders[ s ].abX, OIS::JoyStick::MIN_AXIS, OIS::JoyStick::MAX_AXIS ) );
        m_reporter.SetAxis( m_axisCount + 2 * s + 1, CRawJoystickReporter::NormaliseAxis( state.mSliders[ s ].abY, OIS::JoyStick::MIN_AXIS, OIS::JoyStick::MAX_AXIS ) );
    }
    for ( UInt32 p=0; p<m_reporter.GetHatCount() && p<4; ++p )
        m_reporter.SetHat( p, HatMaskFromPovDirection( state.mPOV[ p ].direction ) );
}

/*-------------------------------------------------------------------------*/

void
CJoyStickListener::Attach( void )
{GUCEF_TRACE;

    m_reporter.Attach( m_callbacks );
}

/*-------------------------------------------------------------------------*/

void
CJoyStickListener::Detach( void )
{GUCEF_TRACE;

    m_reporter.Detach( m_callbacks );
}

/*-------------------------------------------------------------------------*/

UInt32
CJoyStickListener::HatMaskFromPovDirection( int direction )
{GUCEF_TRACE;

    UInt32 mask = 0;
    if ( 0 != ( direction & OIS::Pov::North ) )
        mask |= 1;
    if ( 0 != ( direction & OIS::Pov::East ) )
        mask |= 2;
    if ( 0 != ( direction & OIS::Pov::South ) )
        mask |= 4;
    if ( 0 != ( direction & OIS::Pov::West ) )
        mask |= 8;
    return mask;
}

/*-------------------------------------------------------------------------*/

bool
CJoyStickListener::buttonPressed( const OIS::JoyStickEvent& arg ,
                                  int button                    )
{GUCEF_TRACE;

    m_reporter.SetButton( (UInt32) button, true );
    m_reporter.Report( m_callbacks, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJoyStickListener::buttonReleased( const OIS::JoyStickEvent& arg ,
                                   int button                    )
{GUCEF_TRACE;

    m_reporter.SetButton( (UInt32) button, false );
    m_reporter.Report( m_callbacks, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJoyStickListener::axisMoved( const OIS::JoyStickEvent& arg ,
                              int axis                      )
{GUCEF_TRACE;

    if ( axis < 0 || (UInt32) axis >= m_axisCount || (UInt32) axis >= (UInt32) arg.state.mAxes.size() )
        return true;
    m_reporter.SetAxis( (UInt32) axis, CRawJoystickReporter::NormaliseAxis( arg.state.mAxes[ axis ].abs, OIS::JoyStick::MIN_AXIS, OIS::JoyStick::MAX_AXIS ) );
    m_reporter.Report( m_callbacks, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJoyStickListener::sliderMoved( const OIS::JoyStickEvent& arg ,
                                int id                        )
{GUCEF_TRACE;

    if ( id < 0 || id >= 4 || (UInt32) id >= m_sliderCount )
        return true;
    m_reporter.SetAxis( m_axisCount + 2 * (UInt32) id, CRawJoystickReporter::NormaliseAxis( arg.state.mSliders[ id ].abX, OIS::JoyStick::MIN_AXIS, OIS::JoyStick::MAX_AXIS ) );
    m_reporter.SetAxis( m_axisCount + 2 * (UInt32) id + 1, CRawJoystickReporter::NormaliseAxis( arg.state.mSliders[ id ].abY, OIS::JoyStick::MIN_AXIS, OIS::JoyStick::MAX_AXIS ) );
    m_reporter.Report( m_callbacks, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJoyStickListener::povMoved( const OIS::JoyStickEvent& arg ,
                             int id                        )
{GUCEF_TRACE;

    if ( id < 0 || id >= 4 )
        return true;
    m_reporter.SetHat( (UInt32) id, HatMaskFromPovDirection( arg.state.mPOV[ id ].direction ) );
    m_reporter.Report( m_callbacks, 0 );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
