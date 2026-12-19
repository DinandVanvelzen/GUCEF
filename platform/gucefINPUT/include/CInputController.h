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

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#define GUCEF_INPUT_CINPUTCONTROLLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_CTNUMERICIDGENERATOR_H
#include "CTNumericIDGenerator.h"
#define GUCEF_CORE_CTNUMERICIDGENERATOR_H
#endif /* GUCEF_CORE_CTNUMERICIDGENERATOR_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_INPUT_CKEYBOARD_H
#include "gucefINPUT_CKeyboard.h"
#define GUCEF_INPUT_CKEYBOARD_H
#endif /* GUCEF_INPUT_CKEYBOARD_H ? */

#ifndef GUCEF_INPUT_CMOUSE_H
#include "gucefINPUT_CMouse.h"
#define GUCEF_INPUT_CMOUSE_H
#endif /* GUCEF_INPUT_CMOUSE_H ? */

#ifndef GUCEF_INPUT_CGAMEPAD_H
#include "gucefINPUT_CGamepad.h"
#define GUCEF_INPUT_CGAMEPAD_H
#endif /* GUCEF_INPUT_CGAMEPAD_H ? */

#ifndef GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H
#include "gucefINPUT_CGamepadConnectionEventData.h"
#define GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICE_H
#include "gucefINPUT_CInputDevice.h"
#define GUCEF_INPUT_CINPUTDEVICE_H
#endif /* GUCEF_INPUT_CINPUTDEVICE_H ? */

#ifndef GUCEF_INPUT_CTOUCHSURFACE_H
#include "gucefINPUT_CTouchSurface.h"
#define GUCEF_INPUT_CTOUCHSURFACE_H
#endif /* GUCEF_INPUT_CTOUCHSURFACE_H ? */

#ifndef GUCEF_INPUT_CHAPTICEFFECT_H
#include "gucefINPUT_CHapticEffect.h"
#define GUCEF_INPUT_CHAPTICEFFECT_H
#endif /* GUCEF_INPUT_CHAPTICEFFECT_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#include "gucefINPUT_CGamepadMappingDatabase.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */

#ifndef GUCEF_INPUT_CINPUTSYSTEMCLOCK_H
#include "gucefINPUT_CInputSystemClock.h"
#define GUCEF_INPUT_CINPUTSYSTEMCLOCK_H
#endif /* GUCEF_INPUT_CINPUTSYSTEMCLOCK_H ? */

#ifndef GUCEF_INPUT_CINPUTDRIVER_H
#include "gucefINPUT_CInputDriver.h"
#define GUCEF_INPUT_CINPUTDRIVER_H
#endif /* GUCEF_INPUT_CINPUTDRIVER_H ? */

#ifndef GUCEF_INPUT_CINPUTDRIVERPLUGINMANAGER_H
#include "gucefINPUT_CInputDriverPluginManager.h"
#define GUCEF_INPUT_CINPUTDRIVERPLUGINMANAGER_H
#endif /* GUCEF_INPUT_CINPUTDRIVERPLUGINMANAGER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CInputContext;
class CInputDriver;

/*-------------------------------------------------------------------------*/

class GUCEF_INPUT_PUBLIC_CPP CInputController : public CORE::CTSGNotifier
{
    public:                

    static const CORE::CEvent InputDriverLoadedEvent;
    static const CORE::CEvent InputDriverUnloadedEvent;
    static const CORE::CEvent MouseAttachedEvent;
    static const CORE::CEvent MouseDetachedEvent;
    static const CORE::CEvent KeyboardAttachedEvent;
    static const CORE::CEvent KeyboardDetachedEvent;
    static const CORE::CEvent JoystickAttachedEvent;
    static const CORE::CEvent JoystickDetachedEvent;
    static const CORE::CEvent GamepadAttachedEvent;             /**< data = CGamepadConnectionEventData */
    static const CORE::CEvent GamepadDetachedEvent;             /**< data = CGamepadConnectionEventData */
    static const CORE::CEvent GamepadPlayerIndexChangedEvent;   /**< data = CGamepadConnectionEventData, with the new index */
    static const CORE::CEvent TouchSurfaceAttachedEvent;        /**< data = TTouchSurfaceAttachedEventData: the device id */
    static const CORE::CEvent TouchSurfaceDetachedEvent;        /**< data = TTouchSurfaceDetachedEventData: the device id */
    static const CORE::CEvent InputFrameEvent;                  /**< the end of an input pulse, after every device was updated; data = TInputFrameEventData: the frame serial */

    typedef CORE::TCloneableInt32 TMouseAttachedEventData; 
    typedef CORE::TCloneableInt32 TMouseDetachedEventData;
    typedef CORE::TCloneableInt32 TKeyboardAttachedEventData; 
    typedef CORE::TCloneableInt32 TKeyboardDetachedEventData;
    typedef CORE::TCloneableInt32 TJoystickAttachedEventData;
    typedef CORE::TCloneableInt32 TJoystickDetachedEventData;
    typedef CGamepadConnectionEventData TGamepadAttachedEventData;
    typedef CGamepadConnectionEventData TGamepadDetachedEventData;
    typedef CORE::TCloneableInt32 TTouchSurfaceAttachedEventData;
    typedef CORE::TCloneableInt32 TTouchSurfaceDetachedEventData;
    typedef CORE::TCloneableUInt64 TInputFrameEventData;

    /** The input context id of input that belongs to no window (gamepads, virtual devices that send for anyone) */
    static const Int32 AnyInputContextId;
    
    static void RegisterEvents( void );
    
    public:

    typedef GUCEF::map< Int32, CMouse* >        TMouseMap;
    typedef GUCEF::map< Int32, CKeyboard* >     TKeyboardMap;
    typedef GUCEF::map< Int32, CGamepad* >      TGamepadMap;
    typedef GUCEF::map< Int32, CInputDevice* >  TInputDeviceMap;
    typedef GUCEF::map< Int32, CTouchSurface* > TTouchSurfaceMap;
    typedef GUCEF::set< CString >               TStringSet;
    typedef GUCEF::vector< CGamepad* >          TGamepadVector;
    
    /**
     *  Create the context using the specified driver
     */
    CInputContext* CreateContext( const CString& driverName      ,
                                  const CORE::CValueList& params );
    
    /**
     *  Create the context using the default driver
     */
    CInputContext* CreateContext( const CORE::CValueList& params );
    
    void DestroyContext( CInputContext* context );
  
    UInt32 GetContextCount( void ) const;

    void SetDefaultDriver( const CString& driverName );

    const CString& GetDefaultDriver( void ) const;

    TStringSet GetListOfAvailableDriversByName( void ) const;

    void RegisterDriver( TInputDriverPtr driver );

    void UnregisterDriver( const CString& driverName );
    
    bool SetDriver( TInputDriverPtr driver );
    
    TInputDriverPtr GetDriverByName( const CString& driverName );
            
    bool LoadDriverModule( const CORE::CString& filename  ,
                           const CORE::CValueList& params );

    CKeyboard& GetKeyboard( const Int32 deviceID );
    
    UInt32 GetKeyboardCount( void ) const;

    /**
     *  Helper function which allows you to easily subscribe to all
     *  currently connected keyboards which is the typically desired use-case.
     */
    void SubscribeToAllKeyboards( CORE::CObserver* keyboardObserver );
    
    const TKeyboardMap& GetKeyboardMap( void ) const;
    
    CMouse& GetMouse( const Int32 deviceID );
    
    UInt32 GetMouseCount( void ) const;
    
    const TMouseMap& GetMouseMap( void ) const;

    /**
     *  Helper function which allows you to easily subscribe to all
     *  currently connected mice which is the typically desired use-case.
     */
    void SubscribeToAllMice( CORE::CObserver* mouseObserver );

    /** The gamepad with the device id, or NULL */
    CGamepad* GetGamepad( const Int32 deviceID );

    /** The gamepad with the player index, or NULL */
    CGamepad* GetGamepadOfPlayer( const Int32 playerIndex );

    /** The gamepads of a player: those with the player index, or every gamepad when playerCount is 1 or less */
    void GetGamepadsOfPlayer( const Int32 playerIndex, const UInt32 playerCount, TGamepadVector& gamepads );

    UInt32 GetGamepadCount( void ) const;

    const TGamepadMap& GetGamepadMap( void ) const;

    void SubscribeToAllGamepads( CORE::CObserver* gamepadObserver );

    /**
     *  Gives a gamepad another player index (0 .. GUCEF_INPUT_MAX_GAMEPAD_PLAYERS-1). A gamepad that had that index gets
     *  the old index of this one. Raises GamepadPlayerIndexChangedEvent for each that changed.
     */
    bool SetGamepadPlayerIndex( const Int32 deviceID, const Int32 playerIndex );

    /** The seconds a detached gamepad keeps its player index for its return; GUCEF_INPUT_GAMEPAD_RECONNECT_GRACE_SECONDS by default */
    void SetGamepadReconnectGraceSeconds( const UInt32 seconds );
    UInt32 GetGamepadReconnectGraceSeconds( void ) const;

    /**
     *  The mappings drivers use for pads without a standard layout: the application adds the mapping file it ships,
     *  the community data file and the player's own lines before the drivers attach pads
     */
    CGamepadMappingDatabase& GetGamepadMappingDatabase( void );

    /** A raw device (raw joystick), or NULL */
    CInputDevice* GetDevice( const Int32 deviceID );

    UInt32 GetDeviceCount( void ) const;

    const TInputDeviceMap& GetDeviceMap( void ) const;

    /** A touch surface, or NULL */
    CTouchSurface* GetTouchSurface( const Int32 deviceID );

    UInt32 GetTouchSurfaceCount( void ) const;

    const TTouchSurfaceMap& GetTouchSurfaceMap( void ) const;

    void SubscribeToAllTouchSurfaces( CORE::CObserver* touchObserver );

    /** The clock of input time; NULL restores the system clock. The clock must outlive its use */
    void SetClock( const CIInputClock* clock );

    const CIInputClock& GetClock( void ) const;

    UInt64 GetInputTimeInMicroseconds( void ) const;

    /** The number of the current input pulse; it rises by one each pulse */
    UInt64 GetInputFrameSerial( void ) const;

    /**
     *  The work of an input pulse after the drivers read their devices: gamepad state events, the end of reconnect grace
     *  periods, haptic envelopes. Runs on every pulse of the controller; a test or an application with its own loop
     *  may run it directly.
     */
    void UpdateDevices( void );

    /** Registers a named haptic effect; "tick", "pulse" and "refuse" exist from the start and may be replaced */
    void RegisterHapticEffect( const CString& name, const CHapticEffect& effect );

    bool GetHapticEffect( const CString& name, CHapticEffect& effect ) const;

    /** The least time between two plays of a named effect for one player; 40 ms for "tick" by default */
    void SetHapticRateLimit( const CString& name, const UInt32 milliseconds );

    /** Vibration on or off (on by default) */
    void SetHapticsEnabled( const bool enabled );
    bool IsHapticsEnabled( void ) const;

    /** The strength of every effect, 0..1 (0.7 by default) */
    void SetHapticsStrength( const Float32 strength );
    Float32 GetHapticsStrength( void ) const;

    /** Touch haptics (the device's own actuator) on or off (on by default) */
    void SetDeviceHapticsEnabled( const bool enabled );
    bool IsDeviceHapticsEnabled( void ) const;

    /**
     *  Plays a named effect on the gamepads of a player, scaled by the strength. False when haptics are off, the effect
     *  is unknown, the rate limit holds it back or no gamepad of the player can rumble.
     */
    bool PlayHaptic( const Int32 playerIndex, const CString& effectName );

    /** Plays the device pattern of a named effect on the device itself (the vibrator of a phone) */
    bool PlayDeviceHaptic( const CString& effectName );

    /** Whether a driver reports a physical text keyboard (USB, Bluetooth, built in) */
    bool HasHardwareKeyboard( void ) const;

    /**
     *  Passes a change of the devices of the system (WM_DEVICECHANGE on Windows) to every driver, so drivers that
     *  check for devices periodically look now. Returns whether a driver took it.
     */
    bool NotifyDeviceChange( void );

    /**
     *  Provides access to the plugin manager for input driver plugins
     */
    CInputDriverPluginManager& GetInputDriverPluginManager( void );
    
    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    
    GUCEF_DEFINE_MSGEXCEPTION( GUCEF_INPUT_PUBLIC_CPP, EInvalidIndex );
    
    protected:
        
    /**
     *  Event callback member function.
     *  Implement this in your descending class to handle
     *  notification events.
     *
     *  @param notifier the notifier that sent the notification
     *  @param eventid the unique event id for an event
     *  @param eventdata optional notifier defined userdata
     */
    virtual void OnPumpedNotify( CORE::CNotifier* notifier           ,
                                 const CORE::CEvent& eventid         ,
                                 CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;
        
    typedef CORE::CTEventHandlerFunctor< CInputController > TEventCallback;
    
    void OnPulse( CORE::CNotifier* notifier           ,
                  const CORE::CEvent& eventid         ,
                  CORE::CICloneable* eventdata = GUCEF_NULL );

    private:
    friend class CInputGlobal;
    
    CInputController( void );        

    virtual ~CInputController();

    private:
    friend class CInputDriver;
    
    void SetMouseButtonState( const Int32 contextId    ,
                              const Int32 deviceID     ,
                              const UInt32 buttonIndex , 
                              const bool pressedState  );

    void SetMousePos( const Int32 contextId ,
                      const Int32 deviceID  ,
                      const UInt32 xPos     ,
                      const UInt32 yPos     ,
                      const Int32 xDelta    ,
                      const Int32 yDelta    );
                         
    void ResetMouseStates( const Int32 deviceID );    

    void SetKeyboardKeyState( const Int32 contextId ,
                              const Int32 deviceID  ,
                              const KeyCode keyCode ,
                              const bool keyPressed );

    void SetMouseVariable( const Int32 contextId      ,
                           const Int32 deviceID       ,
                           const UInt32 variableIndex ,
                           const Int32 value          ,
                           const Int32 valueDelta     );

    void SetKeyboardText( const Int32 contextId ,
                          const Int32 deviceID  ,
                          const CString& text   );

    void AddMouse( CInputDriver* inputDriver, const Int32 deviceID );
    
    void RemoveMouse( const Int32 deviceID );
    
    void AddKeyboard( CInputDriver* inputDriver, const Int32 deviceID );
    
    void RemoveKeyboard( const Int32 deviceID );
    
    void AddDevice( CInputDriver* inputDriver, const Int32 deviceID );
    
    void RemoveDevice( const Int32 deviceID );

    void SetDeviceBoolState( const Int32 deviceID, const UInt32 index, const bool state );

    void SetDeviceVarState( const Int32 deviceID, const UInt32 index, const Float32 value );

    void AddGamepad( CInputDriver* inputDriver, const Int32 deviceID, const CGamepadDescriptor& descriptor );

    void RemoveGamepad( const Int32 deviceID );

    void SetGamepadButton( const Int32 deviceID, const EGamepadButton button, const bool pressed, const UInt64 timestamp );

    void SetGamepadAxis( const Int32 deviceID, const EGamepadAxis axis, const Float32 value, const UInt64 timestamp );

    void AddTouchSurface( CInputDriver* inputDriver, const Int32 deviceID, const Int32 contextId );

    void RemoveTouchSurface( const Int32 deviceID );

    void SetTouchPoint( const Int32 deviceID, const CTouchPoint& point, const UInt64 timestamp );

    void EndTouchFrame( const Int32 deviceID, const UInt64 timestamp );

    UInt64 StampOrNow( const UInt64 timestamp ) const;

    Int32 TakePlayerIndex( const CString& reconnectIdentity );

    void RegisterDefaultHapticEffects( void );

    void UpdateHaptics( void );

    private:    
    
    CInputController( const CInputController& src );            /** <- not implemented */
    CInputController& operator=( const CInputController& src ); /** <- not implemented */
    
    private:
    typedef GUCEF::set< CInputContext* > TContextSet;
    typedef GUCEF::map< CString, TInputDriverPtr >    TInputDriverMap;
    typedef GUCEF::map< CString, CHapticEffect > THapticEffectMap;
    typedef GUCEF::map< CString, UInt32 > THapticRateLimitMap;
    typedef GUCEF::map< CString, UInt64 > THapticLastPlayMap;
    typedef CORE::CTNumericIDGenerator< CORE::Int32, MT::CMutex > TIdGenerator;
        
    static CInputController* m_instance;
    
    TIdGenerator::TNumericIDGeneratorTypedPtr m_idGenerator;   /**< shared: the ids of the contexts refer to it */
    TContextSet m_contextSet;
    TKeyboardMap m_keyboardMap;
    TMouseMap m_mouseMap;
    TGamepadMap m_gamepadMap;
    TInputDeviceMap m_deviceMap;
    TTouchSurfaceMap m_touchSurfaceMap;
    CInputSystemClock m_systemClock;
    const CIInputClock* m_clock;
    UInt64 m_inputFrameSerial;
    UInt32 m_reconnectGraceSeconds;
    CGamepadMappingDatabase m_gamepadMappingDatabase;
    CString m_reservedPlayerIdentity[ GUCEF_INPUT_MAX_GAMEPAD_PLAYERS ];
    UInt64 m_reservedPlayerUntil[ GUCEF_INPUT_MAX_GAMEPAD_PLAYERS ];
    THapticEffectMap m_hapticEffects;
    THapticRateLimitMap m_hapticRateLimits;
    THapticLastPlayMap m_hapticLastPlay[ GUCEF_INPUT_MAX_GAMEPAD_PLAYERS ];
    CHapticEffect m_activeHaptic[ GUCEF_INPUT_MAX_GAMEPAD_PLAYERS ];
    UInt64 m_activeHapticStart[ GUCEF_INPUT_MAX_GAMEPAD_PLAYERS ];
    Float32 m_activeHapticLastFactor[ GUCEF_INPUT_MAX_GAMEPAD_PLAYERS ];
    bool m_hapticsEnabled;
    bool m_deviceHapticsEnabled;
    Float32 m_hapticsStrength;
    CORE::PulseGeneratorPtr m_pulseGenerator;    
    #ifdef GUCEF_MSWIN_BUILD
    UInt64 m_hinstance;
    #endif    
    CInputDriverPluginManager m_inputDriverPluginManager;
    CString m_defaultDriver;
    TInputDriverMap m_inputdriverMap;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
          
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */
