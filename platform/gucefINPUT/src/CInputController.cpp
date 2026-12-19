/*
 *  gucefINPUT: GUCEF module providing input device interaction
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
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

#include <assert.h>
#include <math.h>

#ifndef GUCEF_CORE_CNOTIFICATIONIDREGISTRY_H
#include "CNotificationIDRegistry.h"
#define GUCEF_CORE_CNOTIFICATIONIDREGISTRY_H
#endif /* GUCEF_CORE_CNOTIFICATIONIDREGISTRY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"           /* C++ string utils */
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_INPUT_CINPUTDRIVER_H
#include "gucefINPUT_CInputDriver.h"
#define GUCEF_INPUT_CINPUTDRIVER_H
#endif /* GUCEF_INPUT_CINPUTDRIVER_H ? */

#ifndef CINPUTDRIVERPLUGIN_H
#include "CInputDriverPlugin.h"
#define CINPUTDRIVERPLUGIN_H
#endif /* CINPUTDRIVERPLUGIN_H ? */

#include "CInputController.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CInputController::InputDriverLoadedEvent = "GUCEF::INPUT::InputDriverLoadedEvent";
const CORE::CEvent CInputController::InputDriverUnloadedEvent = "GUCEF::INPUT::InputDriverUnloadedEvent";
const CORE::CEvent CInputController::MouseAttachedEvent = "GUCEF::INPUT::MouseAttachedEvent";
const CORE::CEvent CInputController::MouseDetachedEvent = "GUCEF::INPUT::MouseDetachedEvent";
const CORE::CEvent CInputController::KeyboardAttachedEvent = "GUCEF::INPUT::KeyboardAttachedEvent";
const CORE::CEvent CInputController::KeyboardDetachedEvent = "GUCEF::INPUT::KeyboardDetachedEvent";
const CORE::CEvent CInputController::JoystickAttachedEvent = "GUCEF::INPUT::JoystickAttachedEvent";
const CORE::CEvent CInputController::JoystickDetachedEvent = "GUCEF::INPUT::JoystickDetachedEvent";
const CORE::CEvent CInputController::GamepadAttachedEvent = "GUCEF::INPUT::GamepadAttachedEvent";
const CORE::CEvent CInputController::GamepadDetachedEvent = "GUCEF::INPUT::GamepadDetachedEvent";
const CORE::CEvent CInputController::GamepadPlayerIndexChangedEvent = "GUCEF::INPUT::GamepadPlayerIndexChangedEvent";
const CORE::CEvent CInputController::TouchSurfaceAttachedEvent = "GUCEF::INPUT::TouchSurfaceAttachedEvent";
const CORE::CEvent CInputController::TouchSurfaceDetachedEvent = "GUCEF::INPUT::TouchSurfaceDetachedEvent";
const CORE::CEvent CInputController::InputFrameEvent = "GUCEF::INPUT::InputFrameEvent";
const Int32 CInputController::AnyInputContextId = -1;
CInputController* CInputController::m_instance = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_IMPLEMENT_MSGEXCEPTION( CInputController, EInvalidIndex );

/*-------------------------------------------------------------------------*/

CInputController::CInputController( void )
        : CORE::CTSGNotifier()       ,
          m_idGenerator()            ,
          m_keyboardMap()            ,
          m_mouseMap()               ,
          m_gamepadMap()             ,
          m_deviceMap()              ,
          m_touchSurfaceMap()        ,
          m_systemClock()            ,
          m_clock( GUCEF_NULL )      ,
          m_inputFrameSerial( 0 )    ,
          m_reconnectGraceSeconds( GUCEF_INPUT_GAMEPAD_RECONNECT_GRACE_SECONDS ),
          m_gamepadMappingDatabase()  ,
          m_hapticEffects()          ,
          m_hapticRateLimits()       ,
          m_hapticsEnabled( true )   ,
          m_deviceHapticsEnabled( true ),
          m_hapticsStrength( 0.7f )  ,
          m_pulseGenerator( CORE::CCoreGlobal::Instance()->GetPulseGenerator() ),
          #ifdef GUCEF_MSWIN_BUILD
          m_hinstance(0UL),
          #endif
          m_inputDriverPluginManager() ,
          m_defaultDriver()            ,
          m_inputdriverMap()
{GUCEF_TRACE;

    m_idGenerator = TIdGenerator::CreateSharedObj();
    m_clock = &m_systemClock;
    for ( UInt32 i=0; i<GUCEF_INPUT_MAX_GAMEPAD_PLAYERS; ++i )
    {
        m_reservedPlayerUntil[ i ] = 0;
        m_activeHapticStart[ i ] = 0;
        m_activeHapticLastFactor[ i ] = 0.0f;
    }

    RegisterEvents();
    CGamepad::RegisterEvents();
    CInputDevice::RegisterEvents();
    CTouchSurface::RegisterEvents();
    RegisterDefaultHapticEffects();

    TEventCallback callback( this, &CInputController::OnPulse );
    SubscribeTo( m_pulseGenerator.GetPointerAlways() ,
                 CORE::CPulseGenerator::PulseEvent   ,
                 callback                            );
}

/*-------------------------------------------------------------------------*/

CInputController::~CInputController()
{GUCEF_TRACE;

    for ( TGamepadMap::iterator i=m_gamepadMap.begin(); i!=m_gamepadMap.end(); ++i )
        GUCEF_DELETE (*i).second;
    m_gamepadMap.clear();
    for ( TInputDeviceMap::iterator i=m_deviceMap.begin(); i!=m_deviceMap.end(); ++i )
        GUCEF_DELETE (*i).second;
    m_deviceMap.clear();
    for ( TTouchSurfaceMap::iterator i=m_touchSurfaceMap.begin(); i!=m_touchSurfaceMap.end(); ++i )
        GUCEF_DELETE (*i).second;
    m_touchSurfaceMap.clear();
    for ( TMouseMap::iterator i=m_mouseMap.begin(); i!=m_mouseMap.end(); ++i )
        delete (*i).second;
    m_mouseMap.clear();
    for ( TKeyboardMap::iterator i=m_keyboardMap.begin(); i!=m_keyboardMap.end(); ++i )
        delete (*i).second;
    m_keyboardMap.clear();
}

/*-------------------------------------------------------------------------*/

const CString&
CInputController::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::INPUT::CInputController";
    return typeName;
}

/*-------------------------------------------------------------------------*/

CInputContext*
CInputController::CreateContext( const CORE::CValueList& params )
{GUCEF_TRACE;

    return CreateContext( m_defaultDriver, params );
}

/*-------------------------------------------------------------------------*/

CInputContext*
CInputController::CreateContext( const CString& driverName      ,
                                 const CORE::CValueList& params )
{GUCEF_TRACE;

    TInputDriverMap::iterator i = m_inputdriverMap.find( driverName );
    if ( i != m_inputdriverMap.end() )
    {
        TInputDriverPtr driver = (*i).second;

        #ifdef GUCEF_MSWIN_BUILD

        CORE::CValueList extraparams( params );
        CORE::CString hinststr = CORE::ToString( m_hinstance );
        extraparams.Set( "HINSTANCE", hinststr );

        CInputContext* context = driver->CreateContext( extraparams );

        #else

        CInputContext* context = driver->CreateContext( params );

        #endif

        if ( GUCEF_NULL != context )
        {
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Created input context using driver " + driverName );
            TIdGenerator::TNumericID id = m_idGenerator->GenerateID();
            context->SetID( id );
            m_contextSet.insert( context );
            return context;
        }
    }

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Failed to created input context using driver " + driverName );

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CInputController::DestroyContext( CInputContext* context )
{GUCEF_TRACE;

    m_contextSet.erase( context );
    context->GetDriver()->DeleteContext( context );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Destroyed input context" );
}

/*-------------------------------------------------------------------------*/

UInt32
CInputController::GetContextCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_contextSet.size();
}

/*-------------------------------------------------------------------------*/

void
CInputController::OnPulse( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventid               ,
                           CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    CORE::CPulseData* pulseData = static_cast< CORE::CPulseData* >( eventdata );
    UInt64 tickcount = pulseData->GetTickCount();
    Float64 updateDeltaInMilliSecs = pulseData->GetUpdateDeltaInMilliSecs();

    TContextSet::iterator i = m_contextSet.begin();
    while( i != m_contextSet.end() )
    {
        #ifdef GUCEF_INPUT_DEBUG_MODE

        if ( !(*i)->GetDriver()->OnUpdate( tickcount              ,
                                           updateDeltaInMilliSecs ,
                                           (*i)                   ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Failed to perform an update cycle on the input driver" );
        }

        #else

        (*i)->GetDriver()->OnUpdate( tickcount              ,
                                     updateDeltaInMilliSecs ,
                                     (*i)                   );

        #endif

        ++i;
    }

    UpdateDevices();
}

/*-------------------------------------------------------------------------*/

void
CInputController::OnPumpedNotify( CORE::CNotifier* notifier                 ,
                                  const CORE::CEvent& eventid               ,
                                  CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    if ( eventid == CORE::CGUCEFApplication::AppInitEvent )
    {
        #ifdef GUCEF_MSWIN_BUILD
        CORE::CGUCEFApplication::TAppInitEventData* initData = static_cast< CORE::CGUCEFApplication::TAppInitEventData* >( eventdata );
        #pragma warning( disable: 4311 ) // pointer truncation warning
        m_hinstance = reinterpret_cast<UInt64>( initData->GetData().hinstance );
        #endif /* GUCEF_MSWIN_BUILD ? */
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::RegisterEvents( void )
{GUCEF_TRACE;

    InputDriverLoadedEvent.Initialize();
    InputDriverUnloadedEvent.Initialize();
    MouseAttachedEvent.Initialize();
    MouseDetachedEvent.Initialize();
    KeyboardAttachedEvent.Initialize();
    KeyboardDetachedEvent.Initialize();
    JoystickAttachedEvent.Initialize();
    JoystickDetachedEvent.Initialize();
    GamepadAttachedEvent.Initialize();
    GamepadDetachedEvent.Initialize();
    GamepadPlayerIndexChangedEvent.Initialize();
    TouchSurfaceAttachedEvent.Initialize();
    TouchSurfaceDetachedEvent.Initialize();
    InputFrameEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetMouseButtonState( const Int32 contextId    ,
                                       const Int32 deviceID     ,
                                       const UInt32 buttonIndex ,
                                       const bool pressedState  )
{GUCEF_TRACE;

    TMouseMap::iterator i = m_mouseMap.find( deviceID );
    if ( i != m_mouseMap.end() )
    {
        (*i).second->SetButtonState( contextId    ,
                                     buttonIndex  ,
                                     pressedState );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input device ID given: " + CORE::Int32ToString( deviceID ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetMousePos( const Int32 contextId ,
                               const Int32 deviceID  ,
                               const UInt32 xPos     ,
                               const UInt32 yPos     ,
                               const Int32 xDelta    ,
                               const Int32 yDelta    )
{GUCEF_TRACE;

    TMouseMap::iterator i = m_mouseMap.find( deviceID );
    if ( i != m_mouseMap.end() )
    {
        (*i).second->SetMousePos( contextId ,
                                  xPos      ,
                                  yPos      );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input device ID given: " + CORE::Int32ToString( deviceID ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::ResetMouseStates( const Int32 deviceID )
{GUCEF_TRACE;

    TMouseMap::iterator i = m_mouseMap.find( deviceID );
    if ( i != m_mouseMap.end() )
    {
        (*i).second->ResetMouseStates();
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input device ID given: " + CORE::Int32ToString( deviceID ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetKeyboardKeyState( const Int32 contextId ,
                                       const Int32 deviceID  ,
                                       const KeyCode keyCode ,
                                       const bool keyPressed )
{GUCEF_TRACE;

    TKeyboardMap::iterator i = m_keyboardMap.find( deviceID );
    if ( i != m_keyboardMap.end() )
    {
        (*i).second->SetKeyState( contextId  ,
                                  keyCode    ,
                                  keyPressed );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input device ID given: " + CORE::Int32ToString( deviceID ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetMouseVariable( const Int32 contextId      ,
                                    const Int32 deviceID       ,
                                    const UInt32 variableIndex ,
                                    const Int32 value          ,
                                    const Int32 valueDelta     )
{GUCEF_TRACE;

    TMouseMap::iterator i = m_mouseMap.find( deviceID );
    if ( i != m_mouseMap.end() )
    {
        (*i).second->SetVariable( contextId, variableIndex, value, valueDelta );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input device ID given: " + CORE::Int32ToString( deviceID ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetKeyboardText( const Int32 contextId ,
                                   const Int32 deviceID  ,
                                   const CString& text   )
{GUCEF_TRACE;

    TKeyboardMap::iterator i = m_keyboardMap.find( deviceID );
    if ( i != m_keyboardMap.end() )
    {
        (*i).second->SetText( contextId, text );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input device ID given: " + CORE::Int32ToString( deviceID ) );
    }
}

/*-------------------------------------------------------------------------*/

CKeyboard&
CInputController::GetKeyboard( const Int32 deviceID )
{GUCEF_TRACE;

    TKeyboardMap::iterator i = m_keyboardMap.find( deviceID );
    if ( i != m_keyboardMap.end() )
    {
        return *(*i).second;
    }

    GUCEF_EMSGTHROW( EInvalidIndex, "CInputController::GetKeyboard(): Invalid device ID given" );
}

/*-------------------------------------------------------------------------*/

UInt32
CInputController::GetKeyboardCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_keyboardMap.size();
}

/*-------------------------------------------------------------------------*/

const CInputController::TKeyboardMap&
CInputController::GetKeyboardMap( void ) const
{GUCEF_TRACE;

    return m_keyboardMap;
}

/*-------------------------------------------------------------------------*/

CMouse&
CInputController::GetMouse( const Int32 deviceID )
{GUCEF_TRACE;

    TMouseMap::iterator i = m_mouseMap.find( deviceID );
    if ( i != m_mouseMap.end() )
    {
        return *(*i).second;
    }
    GUCEF_EMSGTHROW( EInvalidIndex, "CInputController::GetMouse(): Invalid device ID given" );
}

/*-------------------------------------------------------------------------*/

UInt32
CInputController::GetMouseCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_mouseMap.size();
}

/*-------------------------------------------------------------------------*/

const CInputController::TMouseMap&
CInputController::GetMouseMap( void ) const
{GUCEF_TRACE;

    return m_mouseMap;
}

/*-------------------------------------------------------------------------*/

void
CInputController::AddMouse( CInputDriver* inputDriver, const Int32 deviceID )
{GUCEF_TRACE;

    TMouseMap::iterator i = m_mouseMap.find( deviceID );
    if ( i == m_mouseMap.end() )
    {
        CMouse* mouse = new CMouse( *inputDriver, deviceID );
        m_mouseMap.insert( std::pair< UInt32, CMouse* >( deviceID, mouse ) );

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Mouse input device added with device ID " + CORE::Int32ToString( deviceID ) );
        
        TMouseAttachedEventData eData( deviceID );
        NotifyObservers( MouseAttachedEvent, &eData );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::RemoveMouse( const Int32 deviceID )
{GUCEF_TRACE;

    TMouseMap::iterator i = m_mouseMap.find( deviceID );
    if ( i != m_mouseMap.end() )
    {
        CMouse* mouse = (*i).second;
        delete mouse;
        m_mouseMap.erase( i );

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Mouse input device removed with device ID " + CORE::Int32ToString( deviceID ) );
        
        TMouseDetachedEventData eData( deviceID );
        NotifyObservers( MouseDetachedEvent, &eData );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::AddKeyboard( CInputDriver* inputDriver, const Int32 deviceID )
{GUCEF_TRACE;

    TKeyboardMap::iterator i = m_keyboardMap.find( deviceID );
    if ( i == m_keyboardMap.end() )
    {
        CKeyboard* keyboard = new CKeyboard( *inputDriver, deviceID );
        m_keyboardMap.insert( std::pair< UInt32, CKeyboard* >( deviceID, keyboard ) );

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Keyboard input device added with device ID " + CORE::Int32ToString( deviceID ) );
        
        TKeyboardAttachedEventData eData( deviceID );
        NotifyObservers( KeyboardAttachedEvent, &eData );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::RemoveKeyboard( const Int32 deviceID )
{GUCEF_TRACE;

    TKeyboardMap::iterator i = m_keyboardMap.find( deviceID );
    if ( i != m_keyboardMap.end() )
    {
        CKeyboard* keyboard = (*i).second;
        delete keyboard;
        m_keyboardMap.erase( i );

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Keyboard input device removed with device ID " + CORE::Int32ToString( deviceID ) );
        
        TKeyboardDetachedEventData eData( deviceID );
        NotifyObservers( KeyboardDetachedEvent, &eData );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::AddDevice( CInputDriver* inputDriver, const Int32 deviceID )
{GUCEF_TRACE;

    if ( GUCEF_NULL == inputDriver || m_deviceMap.find( deviceID ) != m_deviceMap.end() )
        return;
    CInputDevice* device = GUCEF_NEW CInputDevice( *inputDriver, deviceID );
    m_deviceMap[ deviceID ] = device;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Raw input device added with device ID " << deviceID );

    TJoystickAttachedEventData eData( deviceID );
    NotifyObservers( JoystickAttachedEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void
CInputController::RemoveDevice( const Int32 deviceID )
{GUCEF_TRACE;

    TInputDeviceMap::iterator i = m_deviceMap.find( deviceID );
    if ( i == m_deviceMap.end() )
        return;

    // nothing stays pressed when a device goes
    CInputDevice* device = (*i).second;
    device->ResetStates();
    m_deviceMap.erase( deviceID );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Raw input device removed with device ID " << deviceID );

    TJoystickDetachedEventData eData( deviceID );
    NotifyObservers( JoystickDetachedEvent, &eData );
    GUCEF_DELETE device;
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetDeviceBoolState( const Int32 deviceID, const UInt32 index, const bool state )
{GUCEF_TRACE;

    TInputDeviceMap::iterator i = m_deviceMap.find( deviceID );
    if ( i != m_deviceMap.end() )
        (*i).second->SetBoolState( index, state );
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input device ID given: " << deviceID );
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetDeviceVarState( const Int32 deviceID, const UInt32 index, const Float32 value )
{GUCEF_TRACE;

    TInputDeviceMap::iterator i = m_deviceMap.find( deviceID );
    if ( i != m_deviceMap.end() )
        (*i).second->SetVarState( index, value );
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid input device ID given: " << deviceID );
}

/*-------------------------------------------------------------------------*/

CInputDevice*
CInputController::GetDevice( const Int32 deviceID )
{GUCEF_TRACE;

    TInputDeviceMap::iterator i = m_deviceMap.find( deviceID );
    return i != m_deviceMap.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputController::GetDeviceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_deviceMap.size();
}

/*-------------------------------------------------------------------------*/

const CInputController::TInputDeviceMap&
CInputController::GetDeviceMap( void ) const
{GUCEF_TRACE;

    return m_deviceMap;
}

/*-------------------------------------------------------------------------*/

UInt64
CInputController::StampOrNow( const UInt64 timestamp ) const
{GUCEF_TRACE;

    return 0 != timestamp ? timestamp : m_clock->GetTimeInMicroseconds();
}

/*-------------------------------------------------------------------------*/

Int32
CInputController::TakePlayerIndex( const CString& reconnectIdentity )
{GUCEF_TRACE;

    bool taken[ GUCEF_INPUT_MAX_GAMEPAD_PLAYERS ];
    for ( UInt32 p=0; p<GUCEF_INPUT_MAX_GAMEPAD_PLAYERS; ++p )
        taken[ p ] = false;
    for ( TGamepadMap::iterator i=m_gamepadMap.begin(); i!=m_gamepadMap.end(); ++i )
    {
        const Int32 index = (*i).second->GetPlayerIndex();
        if ( index >= 0 && index < GUCEF_INPUT_MAX_GAMEPAD_PLAYERS )
            taken[ index ] = true;
    }

    const UInt64 now = m_clock->GetTimeInMicroseconds();

    // a pad that returns within its grace period gets its old index
    for ( UInt32 p=0; p<GUCEF_INPUT_MAX_GAMEPAD_PLAYERS; ++p )
    {
        if ( !taken[ p ] && m_reservedPlayerUntil[ p ] > now && m_reservedPlayerIdentity[ p ] == reconnectIdentity )
        {
            m_reservedPlayerUntil[ p ] = 0;
            m_reservedPlayerIdentity[ p ].Clear();
            return (Int32) p;
        }
    }
    // else the lowest index that is free and not held for a pad that may return
    for ( UInt32 p=0; p<GUCEF_INPUT_MAX_GAMEPAD_PLAYERS; ++p )
    {
        if ( !taken[ p ] && m_reservedPlayerUntil[ p ] <= now )
        {
            m_reservedPlayerUntil[ p ] = 0;
            m_reservedPlayerIdentity[ p ].Clear();
            return (Int32) p;
        }
    }
    // every free index is held: the one whose hold ends first
    Int32 best = -1;
    for ( UInt32 p=0; p<GUCEF_INPUT_MAX_GAMEPAD_PLAYERS; ++p )
    {
        if ( !taken[ p ] && ( best < 0 || m_reservedPlayerUntil[ p ] < m_reservedPlayerUntil[ best ] ) )
            best = (Int32) p;
    }
    if ( best >= 0 )
    {
        m_reservedPlayerUntil[ best ] = 0;
        m_reservedPlayerIdentity[ best ].Clear();
    }
    return best;
}

/*-------------------------------------------------------------------------*/

void
CInputController::AddGamepad( CInputDriver* inputDriver, const Int32 deviceID, const CGamepadDescriptor& descriptor )
{GUCEF_TRACE;

    if ( GUCEF_NULL == inputDriver || m_gamepadMap.find( deviceID ) != m_gamepadMap.end() )
        return;

    CGamepadDescriptor withIds( descriptor );
    withIds.SetDeviceId( deviceID );
    withIds.SetPlayerIndex( TakePlayerIndex( withIds.GetReconnectIdentity() ) );

    CGamepad* gamepad = GUCEF_NEW CGamepad( *inputDriver, withIds );
    m_gamepadMap[ deviceID ] = gamepad;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Gamepad added with device ID " << deviceID << ": \"" << withIds.GetDisplayName() <<
        "\" as player " << withIds.GetPlayerIndex() << ", family " << GamepadFamilyToString( withIds.GetFamily() ) );

    TGamepadAttachedEventData eData( deviceID, withIds );
    NotifyObservers( GamepadAttachedEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void
CInputController::RemoveGamepad( const Int32 deviceID )
{GUCEF_TRACE;

    TGamepadMap::iterator i = m_gamepadMap.find( deviceID );
    if ( i == m_gamepadMap.end() )
        return;

    CGamepad* gamepad = (*i).second;

    // nothing stays held: every button is released and every axis rests before the pad goes
    gamepad->ReleaseAll( m_clock->GetTimeInMicroseconds() );

    const CGamepadDescriptor descriptor = gamepad->GetDescriptor();
    const Int32 playerIndex = descriptor.GetPlayerIndex();
    if ( playerIndex >= 0 && playerIndex < GUCEF_INPUT_MAX_GAMEPAD_PLAYERS )
    {
        m_reservedPlayerIdentity[ playerIndex ] = descriptor.GetReconnectIdentity();
        m_reservedPlayerUntil[ playerIndex ] = m_clock->GetTimeInMicroseconds() + (UInt64) m_reconnectGraceSeconds * 1000000;
        m_activeHaptic[ playerIndex ] = CHapticEffect();
    }
    m_gamepadMap.erase( deviceID );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Gamepad removed with device ID " << deviceID << ", player " << playerIndex );

    TGamepadDetachedEventData eData( deviceID, descriptor );
    NotifyObservers( GamepadDetachedEvent, &eData );
    GUCEF_DELETE gamepad;
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetGamepadButton( const Int32 deviceID, const EGamepadButton button, const bool pressed, const UInt64 timestamp )
{GUCEF_TRACE;

    TGamepadMap::iterator i = m_gamepadMap.find( deviceID );
    if ( i != m_gamepadMap.end() )
        (*i).second->SetButton( button, pressed, StampOrNow( timestamp ) );
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid gamepad device ID given: " << deviceID );
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetGamepadAxis( const Int32 deviceID, const EGamepadAxis axis, const Float32 value, const UInt64 timestamp )
{GUCEF_TRACE;

    TGamepadMap::iterator i = m_gamepadMap.find( deviceID );
    if ( i != m_gamepadMap.end() )
        (*i).second->SetAxis( axis, value, StampOrNow( timestamp ) );
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid gamepad device ID given: " << deviceID );
}

/*-------------------------------------------------------------------------*/

CGamepad*
CInputController::GetGamepad( const Int32 deviceID )
{GUCEF_TRACE;

    TGamepadMap::iterator i = m_gamepadMap.find( deviceID );
    return i != m_gamepadMap.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CGamepad*
CInputController::GetGamepadOfPlayer( const Int32 playerIndex )
{GUCEF_TRACE;

    for ( TGamepadMap::iterator i=m_gamepadMap.begin(); i!=m_gamepadMap.end(); ++i )
        if ( (*i).second->GetPlayerIndex() == playerIndex )
            return (*i).second;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CInputController::GetGamepadsOfPlayer( const Int32 playerIndex, const UInt32 playerCount, TGamepadVector& gamepads )
{GUCEF_TRACE;

    gamepads.clear();
    for ( TGamepadMap::iterator i=m_gamepadMap.begin(); i!=m_gamepadMap.end(); ++i )
        if ( playerCount <= 1 || (*i).second->GetPlayerIndex() == playerIndex )
            gamepads.push_back( (*i).second );
}

/*-------------------------------------------------------------------------*/

UInt32
CInputController::GetGamepadCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_gamepadMap.size();
}

/*-------------------------------------------------------------------------*/

const CInputController::TGamepadMap&
CInputController::GetGamepadMap( void ) const
{GUCEF_TRACE;

    return m_gamepadMap;
}

/*-------------------------------------------------------------------------*/

void
CInputController::SubscribeToAllGamepads( CORE::CObserver* gamepadObserver )
{GUCEF_TRACE;

    for ( TGamepadMap::iterator i=m_gamepadMap.begin(); i!=m_gamepadMap.end(); ++i )
        (*i).second->Subscribe( gamepadObserver );
}

/*-------------------------------------------------------------------------*/

bool
CInputController::SetGamepadPlayerIndex( const Int32 deviceID, const Int32 playerIndex )
{GUCEF_TRACE;

    if ( playerIndex < 0 || playerIndex >= GUCEF_INPUT_MAX_GAMEPAD_PLAYERS )
        return false;
    CGamepad* gamepad = GetGamepad( deviceID );
    if ( GUCEF_NULL == gamepad )
        return false;
    const Int32 oldIndex = gamepad->GetPlayerIndex();
    if ( oldIndex == playerIndex )
        return true;

    CGamepad* other = GetGamepadOfPlayer( playerIndex );
    gamepad->SetPlayerIndex( playerIndex );
    m_reservedPlayerUntil[ playerIndex ] = 0;
    m_reservedPlayerIdentity[ playerIndex ].Clear();
    if ( GUCEF_NULL != other )
        other->SetPlayerIndex( oldIndex );

    CGamepadConnectionEventData eData( deviceID, gamepad->GetDescriptor() );
    NotifyObservers( GamepadPlayerIndexChangedEvent, &eData );
    if ( GUCEF_NULL != other )
    {
        CGamepadConnectionEventData otherData( other->GetDeviceId(), other->GetDescriptor() );
        NotifyObservers( GamepadPlayerIndexChangedEvent, &otherData );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetGamepadReconnectGraceSeconds( const UInt32 seconds )
{GUCEF_TRACE;

    m_reconnectGraceSeconds = seconds;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputController::GetGamepadReconnectGraceSeconds( void ) const
{GUCEF_TRACE;

    return m_reconnectGraceSeconds;
}

/*-------------------------------------------------------------------------*/

CGamepadMappingDatabase&
CInputController::GetGamepadMappingDatabase( void )
{GUCEF_TRACE;

    return m_gamepadMappingDatabase;
}

/*-------------------------------------------------------------------------*/

void
CInputController::AddTouchSurface( CInputDriver* inputDriver, const Int32 deviceID, const Int32 contextId )
{GUCEF_TRACE;

    if ( GUCEF_NULL == inputDriver || m_touchSurfaceMap.find( deviceID ) != m_touchSurfaceMap.end() )
        return;
    m_touchSurfaceMap[ deviceID ] = GUCEF_NEW CTouchSurface( *inputDriver, deviceID, contextId );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Touch surface added with device ID " << deviceID << " for input context " << contextId );

    TTouchSurfaceAttachedEventData eData( deviceID );
    NotifyObservers( TouchSurfaceAttachedEvent, &eData );
}

/*-------------------------------------------------------------------------*/

void
CInputController::RemoveTouchSurface( const Int32 deviceID )
{GUCEF_TRACE;

    TTouchSurfaceMap::iterator i = m_touchSurfaceMap.find( deviceID );
    if ( i == m_touchSurfaceMap.end() )
        return;
    CTouchSurface* surface = (*i).second;
    surface->CancelAll( m_clock->GetTimeInMicroseconds() );
    m_touchSurfaceMap.erase( deviceID );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Touch surface removed with device ID " << deviceID );

    TTouchSurfaceDetachedEventData eData( deviceID );
    NotifyObservers( TouchSurfaceDetachedEvent, &eData );
    GUCEF_DELETE surface;
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetTouchPoint( const Int32 deviceID, const CTouchPoint& point, const UInt64 timestamp )
{GUCEF_TRACE;

    TTouchSurfaceMap::iterator i = m_touchSurfaceMap.find( deviceID );
    if ( i != m_touchSurfaceMap.end() )
        (*i).second->SetPendingPoint( point, StampOrNow( timestamp ) );
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Invalid touch surface device ID given: " << deviceID );
}

/*-------------------------------------------------------------------------*/

void
CInputController::EndTouchFrame( const Int32 deviceID, const UInt64 timestamp )
{GUCEF_TRACE;

    TTouchSurfaceMap::iterator i = m_touchSurfaceMap.find( deviceID );
    if ( i != m_touchSurfaceMap.end() )
        (*i).second->EndFrame( StampOrNow( timestamp ) );
}

/*-------------------------------------------------------------------------*/

CTouchSurface*
CInputController::GetTouchSurface( const Int32 deviceID )
{GUCEF_TRACE;

    TTouchSurfaceMap::iterator i = m_touchSurfaceMap.find( deviceID );
    return i != m_touchSurfaceMap.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputController::GetTouchSurfaceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_touchSurfaceMap.size();
}

/*-------------------------------------------------------------------------*/

const CInputController::TTouchSurfaceMap&
CInputController::GetTouchSurfaceMap( void ) const
{GUCEF_TRACE;

    return m_touchSurfaceMap;
}

/*-------------------------------------------------------------------------*/

void
CInputController::SubscribeToAllTouchSurfaces( CORE::CObserver* touchObserver )
{GUCEF_TRACE;

    for ( TTouchSurfaceMap::iterator i=m_touchSurfaceMap.begin(); i!=m_touchSurfaceMap.end(); ++i )
        (*i).second->Subscribe( touchObserver );
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetClock( const CIInputClock* clock )
{GUCEF_TRACE;

    m_clock = GUCEF_NULL != clock ? clock : &m_systemClock;
}

/*-------------------------------------------------------------------------*/

const CIInputClock&
CInputController::GetClock( void ) const
{GUCEF_TRACE;

    return *m_clock;
}

/*-------------------------------------------------------------------------*/

UInt64
CInputController::GetInputTimeInMicroseconds( void ) const
{GUCEF_TRACE;

    return m_clock->GetTimeInMicroseconds();
}

/*-------------------------------------------------------------------------*/

UInt64
CInputController::GetInputFrameSerial( void ) const
{GUCEF_TRACE;

    return m_inputFrameSerial;
}

/*-------------------------------------------------------------------------*/

void
CInputController::UpdateDevices( void )
{GUCEF_TRACE;

    ++m_inputFrameSerial;

    for ( TGamepadMap::iterator i=m_gamepadMap.begin(); i!=m_gamepadMap.end(); ++i )
        (*i).second->FlushStateEvent();

    const UInt64 now = m_clock->GetTimeInMicroseconds();
    for ( UInt32 p=0; p<GUCEF_INPUT_MAX_GAMEPAD_PLAYERS; ++p )
    {
        if ( 0 != m_reservedPlayerUntil[ p ] && m_reservedPlayerUntil[ p ] <= now )
        {
            m_reservedPlayerUntil[ p ] = 0;
            m_reservedPlayerIdentity[ p ].Clear();
        }
    }

    UpdateHaptics();

    TInputFrameEventData frameData( m_inputFrameSerial );
    NotifyObservers( InputFrameEvent, &frameData );
}

/*-------------------------------------------------------------------------*/

void
CInputController::RegisterDefaultHapticEffects( void )
{GUCEF_TRACE;

    // a light short tick for focus changes
    CHapticEffect tick( 0.0f, 0.35f, 20, DEVICEHAPTICPATTERN_TICK );
    RegisterHapticEffect( "tick", tick );
    SetHapticRateLimit( "tick", 40 );

    // a firm pulse for a completed hold or a confirmed action
    CHapticEffect pulse( 0.6f, 0.6f, 90, DEVICEHAPTICPATTERN_PULSE );
    pulse.SetEnvelope( 10, 40 );
    RegisterHapticEffect( "pulse", pulse );

    // a refusal: a short rough buzz of the low motor on pads; a device without motors plays its pattern of two ticks
    CHapticEffect refuse( 0.5f, 0.2f, 120, DEVICEHAPTICPATTERN_REFUSE );
    RegisterHapticEffect( "refuse", refuse );
}

/*-------------------------------------------------------------------------*/

void
CInputController::RegisterHapticEffect( const CString& name, const CHapticEffect& effect )
{GUCEF_TRACE;

    m_hapticEffects[ name ] = effect;
}

/*-------------------------------------------------------------------------*/

bool
CInputController::GetHapticEffect( const CString& name, CHapticEffect& effect ) const
{GUCEF_TRACE;

    THapticEffectMap::const_iterator i = m_hapticEffects.find( name );
    if ( i == m_hapticEffects.end() )
        return false;
    effect = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetHapticRateLimit( const CString& name, const UInt32 milliseconds )
{GUCEF_TRACE;

    m_hapticRateLimits[ name ] = milliseconds;
}

/*-------------------------------------------------------------------------*/

void CInputController::SetHapticsEnabled( const bool enabled ) {GUCEF_TRACE; m_hapticsEnabled = enabled; }
bool CInputController::IsHapticsEnabled( void ) const {GUCEF_TRACE; return m_hapticsEnabled; }
void CInputController::SetDeviceHapticsEnabled( const bool enabled ) {GUCEF_TRACE; m_deviceHapticsEnabled = enabled; }
bool CInputController::IsDeviceHapticsEnabled( void ) const {GUCEF_TRACE; return m_deviceHapticsEnabled; }
Float32 CInputController::GetHapticsStrength( void ) const {GUCEF_TRACE; return m_hapticsStrength; }

/*-------------------------------------------------------------------------*/

void
CInputController::SetHapticsStrength( const Float32 strength )
{GUCEF_TRACE;

    m_hapticsStrength = strength < 0.0f ? 0.0f : ( strength > 1.0f ? 1.0f : strength );
}

/*-------------------------------------------------------------------------*/

bool
CInputController::PlayHaptic( const Int32 playerIndex, const CString& effectName )
{GUCEF_TRACE;

    if ( !m_hapticsEnabled || m_hapticsStrength <= 0.0f || playerIndex < 0 || playerIndex >= GUCEF_INPUT_MAX_GAMEPAD_PLAYERS )
        return false;
    THapticEffectMap::const_iterator e = m_hapticEffects.find( effectName );
    if ( e == m_hapticEffects.end() )
        return false;

    const UInt64 now = m_clock->GetTimeInMicroseconds();
    THapticRateLimitMap::const_iterator limit = m_hapticRateLimits.find( effectName );
    THapticLastPlayMap& lastPlays = m_hapticLastPlay[ playerIndex ];
    if ( limit != m_hapticRateLimits.end() )
    {
        THapticLastPlayMap::iterator last = lastPlays.find( effectName );
        if ( last != lastPlays.end() && now < (*last).second + (UInt64) (*limit).second * 1000 )
            return false;
    }

    CGamepad* gamepad = GetGamepadOfPlayer( playerIndex );
    if ( GUCEF_NULL == gamepad || !gamepad->GetDescriptor().HasCapability( GAMEPADCAPABILITY_RUMBLE ) )
        return false;

    const CHapticEffect& effect = (*e).second;
    const Float32 factor = m_hapticsStrength * effect.GetEnvelopeFactor( 0 );
    const Float32 start = effect.HasEnvelope() ? factor : m_hapticsStrength;
    if ( !gamepad->SetRumble( effect.GetLowFrequency() * start, effect.GetHighFrequency() * start,
                              effect.GetLeftTrigger() * start, effect.GetRightTrigger() * start,
                              effect.GetDurationInMilliseconds() ) )
        return false;

    lastPlays[ effectName ] = now;
    m_activeHaptic[ playerIndex ] = effect;
    m_activeHapticStart[ playerIndex ] = now;
    m_activeHapticLastFactor[ playerIndex ] = start;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInputController::UpdateHaptics( void )
{GUCEF_TRACE;

    // effects with an envelope are followed with new strengths while they run
    const UInt64 now = m_clock->GetTimeInMicroseconds();
    for ( UInt32 p=0; p<GUCEF_INPUT_MAX_GAMEPAD_PLAYERS; ++p )
    {
        CHapticEffect& effect = m_activeHaptic[ p ];
        if ( 0 == effect.GetDurationInMilliseconds() || !effect.HasEnvelope() )
            continue;
        const UInt32 elapsed = (UInt32) ( ( now - m_activeHapticStart[ p ] ) / 1000 );
        if ( elapsed >= effect.GetDurationInMilliseconds() )
        {
            effect = CHapticEffect();
            continue;
        }
        const Float32 factor = m_hapticsStrength * effect.GetEnvelopeFactor( elapsed );
        if ( fabs( factor - m_activeHapticLastFactor[ p ] ) < 0.05f )
            continue;
        CGamepad* gamepad = GetGamepadOfPlayer( (Int32) p );
        if ( GUCEF_NULL == gamepad )
        {
            effect = CHapticEffect();
            continue;
        }
        m_activeHapticLastFactor[ p ] = factor;
        gamepad->SetRumble( effect.GetLowFrequency() * factor, effect.GetHighFrequency() * factor,
                            effect.GetLeftTrigger() * factor, effect.GetRightTrigger() * factor,
                            effect.GetDurationInMilliseconds() - elapsed );
    }
}

/*-------------------------------------------------------------------------*/

bool
CInputController::PlayDeviceHaptic( const CString& effectName )
{GUCEF_TRACE;

    if ( !m_deviceHapticsEnabled )
        return false;
    THapticEffectMap::const_iterator e = m_hapticEffects.find( effectName );
    if ( e == m_hapticEffects.end() )
        return false;
    bool played = false;
    for ( TInputDriverMap::iterator i=m_inputdriverMap.begin(); i!=m_inputdriverMap.end(); ++i )
        if ( (*i).second->PlayDeviceHaptic( (*e).second.GetDevicePattern() ) )
            played = true;
    return played;
}

/*-------------------------------------------------------------------------*/

void
CInputController::SubscribeToAllKeyboards( CORE::CObserver* keyboardObserver )
{GUCEF_TRACE;

    TKeyboardMap::iterator i = m_keyboardMap.begin();
    while ( i != m_keyboardMap.end() )
    {
        (*i).second->Subscribe( keyboardObserver );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::SubscribeToAllMice( CORE::CObserver* mouseObserver )
{GUCEF_TRACE;

    TMouseMap::iterator i = m_mouseMap.begin();
    while ( i != m_mouseMap.end() )
    {
        (*i).second->Subscribe( mouseObserver );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CInputDriverPluginManager&
CInputController::GetInputDriverPluginManager( void )
{GUCEF_TRACE;

    return m_inputDriverPluginManager;
}

/*-------------------------------------------------------------------------*/

bool
CInputController::HasHardwareKeyboard( void ) const
{GUCEF_TRACE;

    TInputDriverMap::const_iterator i = m_inputdriverMap.begin();
    while ( i != m_inputdriverMap.end() )
    {
        if ( (*i).second->HasHardwareKeyboard() )
            return true;
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CInputController::NotifyDeviceChange( void )
{GUCEF_TRACE;

    bool taken = false;
    TInputDriverMap::iterator i = m_inputdriverMap.begin();
    while ( i != m_inputdriverMap.end() )
    {
        if ( (*i).second->NotifyDeviceChange() )
            taken = true;
        ++i;
    }
    return taken;
}

/*-------------------------------------------------------------------------*/

void
CInputController::RegisterDriver( TInputDriverPtr driver )
{GUCEF_TRACE;

    if ( driver )
    {
        CString driverName = driver->GetName();

        m_inputdriverMap[ driverName ] = driver;
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "InputController: A new driver has been registered with name " + driverName );

        if ( m_defaultDriver.IsNULLOrEmpty() )
        {
            m_defaultDriver = driverName;
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "InputController: No default driver was defined so the newly registed driver " + driverName + " will be set as the default driver" );
        }
        NotifyObservers( InputDriverLoadedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputController::UnregisterDriver( const CString& driverName )
{GUCEF_TRACE;

    // the contexts of the driver go with it: their code and data belong to the driver
    TInputDriverMap::iterator d = m_inputdriverMap.find( driverName );
    if ( d != m_inputdriverMap.end() )
    {
        CInputDriver* driver = (*d).second.GetPointerAlways();
        TContextSet contexts = m_contextSet;
        for ( TContextSet::iterator i=contexts.begin(); i!=contexts.end(); ++i )
            if ( (*i)->GetDriver() == driver )
                DestroyContext( *i );
    }
    m_inputdriverMap.erase( driverName );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "InputController: Unregistered driver with name " + driverName );
    NotifyObservers( InputDriverUnloadedEvent );
}

/*-------------------------------------------------------------------------*/

void
CInputController::SetDefaultDriver( const CString& driverName )
{GUCEF_TRACE;

    m_defaultDriver = driverName;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputController::GetDefaultDriver( void ) const
{GUCEF_TRACE;

    return m_defaultDriver;
}

/*-------------------------------------------------------------------------*/

CInputController::TStringSet
CInputController::GetListOfAvailableDriversByName( void ) const
{GUCEF_TRACE;

    CInputController::TStringSet resultSet;
    TInputDriverMap::const_iterator i = m_inputdriverMap.begin();
    while ( i != m_inputdriverMap.end() )
    {
        resultSet.insert( (*i).first );
        ++i;
    }
    return resultSet;
}

/*-------------------------------------------------------------------------*/

TInputDriverPtr
CInputController::GetDriverByName( const CString& driverName )
{GUCEF_TRACE;

    TInputDriverMap::iterator i = m_inputdriverMap.find( driverName );
    if ( i != m_inputdriverMap.end() )
    {
        return (*i).second;
    }
    return TInputDriverPtr();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
