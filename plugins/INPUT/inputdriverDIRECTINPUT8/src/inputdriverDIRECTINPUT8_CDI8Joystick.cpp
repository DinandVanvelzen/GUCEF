/*
 *  inputdriverDIRECTINPUT8: GUCEF input driver for DirectInput 8 and XInput devices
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H
#include "inputdriverDIRECTINPUT8_CDI8JoystickConverter.h"
#define GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H
#endif /* GUCEF_INPUT_DI8_CDI8JOYSTICKCONVERTER_H ? */

#include "inputdriverDIRECTINPUT8_CDI8Joystick.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace DI8 {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/* the axes of DIJOYSTATE2 in their order */
const UInt32 JoystickAxisOffsets[ 8 ] = { DIJOFS_X, DIJOFS_Y, DIJOFS_Z, DIJOFS_RX, DIJOFS_RY, DIJOFS_RZ, DIJOFS_SLIDER( 0 ), DIJOFS_SLIDER( 1 ) };

void
CopyText( char* target, UInt32 targetSize, const CString& text )
{GUCEF_TRACE;

    memset( target, 0, targetSize );
    const UInt32 byteCount = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    memcpy( target, text.C_String(), byteCount < targetSize - 1 ? byteCount : targetSize - 1 );
}

/*-------------------------------------------------------------------------*/

bool
HasVendorAndProductIds( const GUID& productGuid )
{GUCEF_TRACE;

    // the product GUID of a USB or Bluetooth HID device ends in "PIDVID"; others carry no ids
    return 0 == memcmp( &productGuid.Data4[ 2 ], "PIDVID", 6 );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDI8Joystick::CDI8Joystick( Int32 deviceId )
    : m_device( GUCEF_NULL )
    , m_instanceGuid()
    , m_name()
    , m_axisCount( 0 )
    , m_buttonCount( 0 )
    , m_povCount( 0 )
    , m_reporter()
{GUCEF_TRACE;

    memset( &m_instanceGuid, 0, sizeof( m_instanceGuid ) );
    memset( m_axisOffsets, 0, sizeof( m_axisOffsets ) );
    m_reporter.SetDevice( deviceId, 0, 0, 0 );
}

/*-------------------------------------------------------------------------*/

CDI8Joystick::~CDI8Joystick()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CDI8Joystick::Open( IDirectInput8A* directInput                ,
                    const DIDEVICEINSTANCEA& instance          ,
                    const CGamepadMappingDatabase* database    )
{GUCEF_TRACE;

    Close();
    m_instanceGuid = instance.guidInstance;
    m_name = instance.tszProductName;

    HRESULT result = directInput->CreateDevice( instance.guidInstance, &m_device, GUCEF_NULL );
    if ( FAILED( result ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The joystick \"" << m_name << "\" cannot be opened: error " << (UInt32) result );
        m_device = GUCEF_NULL;
        return false;
    }

    result = m_device->SetDataFormat( &c_dfDIJoystick2 );
    if ( FAILED( result ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: The joystick \"" << m_name << "\" does not take the joystick data format: error " << (UInt32) result );
        Close();
        return false;
    }

    // every axis over the range of a signed 16 bit value, without a dead zone of DirectInput: the gamepad layer has its own
    DIPROPRANGE range;
    range.diph.dwSize = sizeof( DIPROPRANGE );
    range.diph.dwHeaderSize = sizeof( DIPROPHEADER );
    range.diph.dwObj = 0;
    range.diph.dwHow = DIPH_DEVICE;
    range.lMin = CDI8JoystickConverter::AxisMinimum;
    range.lMax = CDI8JoystickConverter::AxisMaximum;
    m_device->SetProperty( DIPROP_RANGE, &range.diph );

    DIPROPDWORD deadZone;
    deadZone.diph.dwSize = sizeof( DIPROPDWORD );
    deadZone.diph.dwHeaderSize = sizeof( DIPROPHEADER );
    deadZone.diph.dwObj = 0;
    deadZone.diph.dwHow = DIPH_DEVICE;
    deadZone.dwData = 0;
    m_device->SetProperty( DIPROP_DEADZONE, &deadZone.diph );

    DIDEVCAPS capabilities;
    memset( &capabilities, 0, sizeof( capabilities ) );
    capabilities.dwSize = sizeof( DIDEVCAPS );
    if ( FAILED( m_device->GetCapabilities( &capabilities ) ) )
    {
        Close();
        return false;
    }
    m_buttonCount = capabilities.dwButtons < CDI8JoystickConverter::ButtonCount ? (UInt32) capabilities.dwButtons : CDI8JoystickConverter::ButtonCount;
    m_povCount = capabilities.dwPOVs < CDI8JoystickConverter::PovCount ? (UInt32) capabilities.dwPOVs : CDI8JoystickConverter::PovCount;
    FindAxes();

    m_reporter.SetDevice( m_reporter.GetDeviceId(), m_buttonCount, m_axisCount, m_povCount );
    FindMapping( instance, database );

    // a device that cannot be acquired yet is acquired again by Poll()
    m_device->Acquire();
    Poll();

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "inputdriverDIRECTINPUT8: Joystick \"" << m_name << "\" is device " << m_reporter.GetDeviceId() << " with "
               << m_axisCount << " axes, " << m_buttonCount << " buttons and " << m_povCount << " POVs, "
               << ( m_reporter.IsGamepad() ? "as a gamepad" : "as a raw joystick" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDI8Joystick::FindAxes( void )
{GUCEF_TRACE;

    m_axisCount = 0;
    for ( UInt32 a=0; a<8; ++a )
    {
        DIDEVICEOBJECTINSTANCEA info;
        memset( &info, 0, sizeof( info ) );
        info.dwSize = sizeof( DIDEVICEOBJECTINSTANCEA );
        if ( SUCCEEDED( m_device->GetObjectInfo( &info, JoystickAxisOffsets[ a ], DIPH_BYOFFSET ) ) )
        {
            m_axisOffsets[ m_axisCount ] = JoystickAxisOffsets[ a ];
            ++m_axisCount;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDI8Joystick::FindMapping( const DIDEVICEINSTANCEA& instance, const CGamepadMappingDatabase* database )
{GUCEF_TRACE;

    m_reporter.ClearMapping();
    if ( GUCEF_NULL == database )
        return;

    const bool hasIds = HasVendorAndProductIds( instance.guidProduct );
    const UInt32 data1 = (UInt32) instance.guidProduct.Data1;
    const CString guid = hasIds ? CDI8JoystickConverter::BuildMappingGuid( data1, m_name )
                                : CGamepadMappingDatabase::BuildGuid( 0, 0, 0, 0, m_name );

    const CGamepadMapping* mapping = database->FindMapping( guid );
    if ( GUCEF_NULL == mapping )
        mapping = database->FindMappingByName( m_name );
    if ( GUCEF_NULL == mapping )
        return;

    TGamepadDescriptorC descriptor;
    memset( &descriptor, 0, sizeof( descriptor ) );
    descriptor.structSize = sizeof( TGamepadDescriptorC );
    descriptor.bus = (UInt16) ( hasIds ? GAMEPADBUS_USB : GAMEPADBUS_UNKNOWN );
    descriptor.vendorId = hasIds ? CDI8JoystickConverter::GetVendorId( data1 ) : 0;
    descriptor.productId = hasIds ? CDI8JoystickConverter::GetProductId( data1 ) : 0;
    descriptor.family = (UInt32) GetGamepadFamilyOfVendor( descriptor.vendorId );
    descriptor.layoutSource = (UInt32) GAMEPADLAYOUTSOURCE_DATABASE;
    if ( mapping->MapsAxis( GAMEPADAXIS_TRIGGER_LEFT ) || mapping->MapsAxis( GAMEPADAXIS_TRIGGER_RIGHT ) )
        descriptor.capabilities |= GAMEPADCAPABILITY_ANALOG_TRIGGERS;
    for ( UInt32 b=GAMEPADBUTTON_PADDLE1; b<=GAMEPADBUTTON_PADDLE4; ++b )
        if ( mapping->MapsButton( (EGamepadButton) b ) )
            ++descriptor.paddleCount;
    CopyText( descriptor.displayName, sizeof( descriptor.displayName ), m_name );
    CopyText( descriptor.mappingGuid, sizeof( descriptor.mappingGuid ), guid );
    m_reporter.SetMapping( *mapping, descriptor );
}

/*-------------------------------------------------------------------------*/

void
CDI8Joystick::Close( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_device )
    {
        m_device->Unacquire();
        m_device->Release();
        m_device = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDI8Joystick::IsOpen( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_device;
}

/*-------------------------------------------------------------------------*/

const GUID&
CDI8Joystick::GetInstanceGuid( void ) const
{GUCEF_TRACE;

    return m_instanceGuid;
}

/*-------------------------------------------------------------------------*/

Int32
CDI8Joystick::GetDeviceId( void ) const
{GUCEF_TRACE;

    return m_reporter.GetDeviceId();
}

/*-------------------------------------------------------------------------*/

const CString&
CDI8Joystick::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

bool
CDI8Joystick::IsGamepad( void ) const
{GUCEF_TRACE;

    return m_reporter.IsGamepad();
}

/*-------------------------------------------------------------------------*/

bool
CDI8Joystick::Poll( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_device )
        return false;

    m_device->Poll();
    DIJOYSTATE2 state;
    HRESULT result = m_device->GetDeviceState( sizeof( DIJOYSTATE2 ), &state );
    if ( DIERR_INPUTLOST == result || DIERR_NOTACQUIRED == result )
    {
        const HRESULT acquired = m_device->Acquire();
        if ( DIERR_UNPLUGGED == acquired )
            return false;
        if ( FAILED( acquired ) )
            return true;     // another application has it for now: the state stays as it was
        m_device->Poll();
        result = m_device->GetDeviceState( sizeof( DIJOYSTATE2 ), &state );
    }
    if ( DIERR_UNPLUGGED == result )
        return false;
    if ( FAILED( result ) )
        return true;

    Int32 axes[ CDI8JoystickConverter::AxisCount ];
    const UInt8* stateBytes = reinterpret_cast< const UInt8* >( &state );
    for ( UInt32 a=0; a<m_axisCount; ++a )
    {
        LONG value = 0;
        memcpy( &value, stateBytes + m_axisOffsets[ a ], sizeof( LONG ) );
        axes[ a ] = (Int32) value;
    }
    for ( UInt32 a=m_axisCount; a<CDI8JoystickConverter::AxisCount; ++a )
        axes[ a ] = 0;

    UInt32 povs[ CDI8JoystickConverter::PovCount ];
    for ( UInt32 p=0; p<CDI8JoystickConverter::PovCount; ++p )
        povs[ p ] = (UInt32) state.rgdwPOV[ p ];

    CDI8JoystickConverter::Apply( axes, povs, state.rgbButtons, m_reporter );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDI8Joystick::Attach( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    m_reporter.Attach( callbacks );
}

/*-------------------------------------------------------------------------*/

void
CDI8Joystick::Detach( const TInputCallbacks& callbacks )
{GUCEF_TRACE;

    m_reporter.Detach( callbacks );
}

/*-------------------------------------------------------------------------*/

void
CDI8Joystick::Report( const TInputCallbacks& callbacks, UInt64 timeInMicroseconds )
{GUCEF_TRACE;

    m_reporter.Report( callbacks, timeInMicroseconds );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
