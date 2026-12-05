/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#define GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H
#include "gucefDEVICECONTROL_CIMediaPlayer.h"
#define GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H
#endif /* GUCEF_DEVICECONTROL_CIMEDIAPLAYER_H ? */

#ifndef GUCEF_DEVICECONTROL_CILIGHT_H
#include "gucefDEVICECONTROL_CILight.h"
#define GUCEF_DEVICECONTROL_CILIGHT_H
#endif /* GUCEF_DEVICECONTROL_CILIGHT_H ? */

#ifndef GUCEF_DEVICECONTROL_CISWITCH_H
#include "gucefDEVICECONTROL_CISwitch.h"
#define GUCEF_DEVICECONTROL_CISWITCH_H
#endif /* GUCEF_DEVICECONTROL_CISWITCH_H ? */

#ifndef GUCEF_DEVICECONTROL_CISENSOR_H
#include "gucefDEVICECONTROL_CISensor.h"
#define GUCEF_DEVICECONTROL_CISENSOR_H
#endif /* GUCEF_DEVICECONTROL_CISENSOR_H ? */

#ifndef GUCEF_DEVICECONTROL_CIBINARYSENSOR_H
#include "gucefDEVICECONTROL_CIBinarySensor.h"
#define GUCEF_DEVICECONTROL_CIBINARYSENSOR_H
#endif /* GUCEF_DEVICECONTROL_CIBINARYSENSOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a backend knows of a capability apart from its state */
class GUCEF_DEVICECONTROL_EXPORT_CPP CCapabilityDescription
{
    public:

    CORE::CString capabilityId;             /**< permanent */
    CORE::CString deviceId;
    CORE::CString type;
    CORE::CString backendCapabilityId;      /**< renamable */
    CORE::CString name;
    CORE::CString deviceClass;
    EDeviceCategory category;

    CCapabilityDescription( void );

    bool operator==( const CCapabilityDescription& other ) const;
    bool operator!=( const CCapabilityDescription& other ) const;
};

/** Whether the state shows that a command was carried out */
enum ECommandExpectation
{
    COMMAND_EXPECTATION_MET = 0 ,       /**< the state shows it */
    COMMAND_EXPECTATION_NOT_YET ,       /**< the state does not show it (yet) */
    COMMAND_EXPECTATION_NONE            /**< the state cannot show it: done when the backend reports it done */
};

/*-------------------------------------------------------------------------*/

/**
 *  The side of a capability its backend uses: description, availability and the progress of its commands.
 *  Every capability class of this module implements it next to its CICapability interface. Thread safe.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CIBackendCapability
{
    public:

    virtual ~CIBackendCapability() {}

    virtual CCapabilityDescription GetDescription( void ) const = 0;

    /** Takes a new name, backend id, device class or category; the permanent ids stay. True when something changed */
    virtual bool SetDescription( const CCapabilityDescription& description ) = 0;

    /** True when it changed */
    virtual bool SetAvailability( const CDeviceAvailability& availability ) = 0;

    /** Where commands go; GUCEF_NULL: nowhere, commands fail at once */
    virtual void AttachSink( CIDeviceCommandSink* sink ) = 0;

    /** The backend sent the command and it was not refused. Confirms it when its state shows it already, or cannot */
    virtual void OnCommandAccepted( const CDeviceCommandHandlePtr& command, const CORE::CString& backendContextId ) = 0;

    /** Times out the commands past their deadline and lets go of ended ones */
    virtual void SweepCommands( void ) = 0;

    /** Fails every pending command with the reason, for a backend that lost its connection */
    virtual void FailPendingCommands( const CORE::CString& reason ) = 0;

    /** Sets the raw state as the backend gave it. True when it changed */
    virtual bool SetRawState( const CORE::CString& state, const CORE::CDataNode& attributes, const CORE::CDateTime& lastChanged ) = 0;
};

/*-------------------------------------------------------------------------*/

/** Shared code of the capability classes: the command bookkeeping that does not depend on the type of the state */
class GUCEF_DEVICECONTROL_EXPORT_CPP CCapabilityCommandSupport
{
    public:

    /** A handle that failed at once with the reason */
    static CDeviceCommandHandlePtr CreateFailed( const CDeviceCommand& command, const CORE::CString& error );

    /** Fills in the ids of a new command of the capability */
    static void PrepareCommand( CDeviceCommand& command                       ,
                                const CCapabilityDescription& description     ,
                                const CORE::CString& commandName              ,
                                const CORE::CDataNode& params                 ,
                                const CDeviceCaller& caller                   ,
                                UInt32 timeoutInMs                            );

    /** The commands of 'supported' as a text list for an error */
    static CORE::CString ListCommands( const CORE::CString::StringSet& supported );

    /** Remembers which caller made the change of a backend context; for state changes that arrive after the command ended */
    class GUCEF_DEVICECONTROL_EXPORT_CPP CRecentCommands
    {
        public:

        CRecentCommands( void );

        void Add( const CDeviceCommandHandlePtr& command );

        /** Fills subject and commandId of the cause when one of the recent commands made the change */
        bool Attribute( CDeviceStateCause& cause ) const;

        private:

        static const UInt32 MaxCommands = 16;
        std::vector< CDeviceCommandHandlePtr > m_commands;
        UInt32 m_next;
    };
};

/*-------------------------------------------------------------------------*/

/**
 *  A capability whose state is given by its backend and whose commands go to it. TState is the typed state class,
 *  which has a member supportedCommands and operator!=. The concrete classes below decide what the state must show.
 */
template < class TInterface, class TState >
class CTStateCapability : public TInterface         ,
                          public CIBackendCapability
{
    public:

    explicit CTStateCapability( const CCapabilityDescription& description );

    virtual ~CTStateCapability();

    // CICapability

    virtual const CORE::CString& GetCapabilityId( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetDeviceId( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsTyped( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetBackendCapabilityId( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetDeviceClass( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual EDeviceCategory GetCategory( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceAvailability GetAvailability( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CDateTime GetLastChanged( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCommandNames( CORE::CString::StringVector& commands ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetStateAsDataNode( CORE::CDataNode& state ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetRawState( CORE::CString& state, CORE::CDataNode& attributes ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr Execute( const CORE::CString& command   ,
                                             const CORE::CDataNode& params  ,
                                             const CDeviceCaller& caller    ,
                                             UInt32 timeoutInMs = CDeviceCommand::DefaultTimeoutInMs ) GUCEF_VIRTUAL_OVERRIDE;

    // CIBackendCapability

    virtual CCapabilityDescription GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SetDescription( const CCapabilityDescription& description ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SetAvailability( const CDeviceAvailability& availability ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void AttachSink( CIDeviceCommandSink* sink ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnCommandAccepted( const CDeviceCommandHandlePtr& command, const CORE::CString& backendContextId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SweepCommands( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void FailPendingCommands( const CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SetRawState( const CORE::CString& state, const CORE::CDataNode& attributes, const CORE::CDateTime& lastChanged ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Takes a new state from the backend: confirms the commands it shows and tells in 'cause' whether one of our
     *  commands made the change. True when the state changed.
     */
    bool UpdateState( const TState& state                    ,
                      const CORE::CString& rawState          ,
                      const CORE::CDataNode& rawAttributes   ,
                      const CORE::CDateTime& lastChanged     ,
                      CDeviceStateCause& cause               );

    TState GetTypedState( void ) const;

    protected:

    /** Whether 'now' shows the command; 'atIssue' is the state when it was issued */
    virtual ECommandExpectation CheckExpectation( const CDeviceCommand& command, const TState& atIssue, const TState& now ) const = 0;

    /** Checks the parameters of a command against the state (ranges, sources); false with the reason in 'error' */
    virtual bool ValidateCommand( const CORE::CString& command, const CORE::CDataNode& params, const TState& state, CORE::CString& error ) const;

    struct SPending
    {
        CDeviceCommandHandlePtr handle;
        TState atIssue;
    };
    typedef std::vector< SPending > TPendingVector;

    void ConfirmShownCommands( void );

    CCapabilityDescription m_description;
    TState m_state;
    CORE::CString m_rawState;
    CORE::CDataNode m_rawAttributes;
    CORE::CDateTime m_lastChanged;
    CDeviceAvailability m_availability;
    CIDeviceCommandSink* m_sink;
    TPendingVector m_pending;
    CCapabilityCommandSupport::CRecentCommands m_recent;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

class GUCEF_DEVICECONTROL_EXPORT_CPP CMediaPlayerCapability : public CTStateCapability< CIMediaPlayer, CMediaPlayerState >
{
    public:

    explicit CMediaPlayerCapability( const CCapabilityDescription& description );

    virtual CMediaPlayerState GetMediaPlayerState( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr TurnOn( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr TurnOff( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr Play( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr Pause( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr Stop( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr NextTrack( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr PreviousTrack( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr SetVolume( Float32 volume, const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr SetMuted( bool muted, const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr SelectSource( const CORE::CString& source, const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual ECommandExpectation CheckExpectation( const CDeviceCommand& command, const CMediaPlayerState& atIssue, const CMediaPlayerState& now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ValidateCommand( const CORE::CString& command, const CORE::CDataNode& params, const CMediaPlayerState& state, CORE::CString& error ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

class GUCEF_DEVICECONTROL_EXPORT_CPP CLightCapability : public CTStateCapability< CILight, CLightState >
{
    public:

    explicit CLightCapability( const CCapabilityDescription& description );

    virtual CLightState GetLightState( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr TurnOn( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr TurnOn( const CLightTurnOnSettings& settings, const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr TurnOff( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr Toggle( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual ECommandExpectation CheckExpectation( const CDeviceCommand& command, const CLightState& atIssue, const CLightState& now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ValidateCommand( const CORE::CString& command, const CORE::CDataNode& params, const CLightState& state, CORE::CString& error ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

class GUCEF_DEVICECONTROL_EXPORT_CPP CSwitchCapability : public CTStateCapability< CISwitch, CSwitchState >
{
    public:

    explicit CSwitchCapability( const CCapabilityDescription& description );

    virtual CSwitchState GetSwitchState( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr TurnOn( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr TurnOff( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDeviceCommandHandlePtr Toggle( const CDeviceCaller& caller ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual ECommandExpectation CheckExpectation( const CDeviceCommand& command, const CSwitchState& atIssue, const CSwitchState& now ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

class GUCEF_DEVICECONTROL_EXPORT_CPP CSensorCapability : public CTStateCapability< CISensor, CSensorState >
{
    public:

    explicit CSensorCapability( const CCapabilityDescription& description );

    virtual CSensorState GetSensorState( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual ECommandExpectation CheckExpectation( const CDeviceCommand& command, const CSensorState& atIssue, const CSensorState& now ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

class GUCEF_DEVICECONTROL_EXPORT_CPP CBinarySensorCapability : public CTStateCapability< CIBinarySensor, CBinarySensorState >
{
    public:

    explicit CBinarySensorCapability( const CCapabilityDescription& description );

    virtual CBinarySensorState GetBinarySensorState( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual ECommandExpectation CheckExpectation( const CDeviceCommand& command, const CBinarySensorState& atIssue, const CBinarySensorState& now ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/** The state of a capability type without a typed interface: only the raw state, no commands */
class GUCEF_DEVICECONTROL_EXPORT_CPP CRawState
{
    public:

    CORE::CString::StringSet supportedCommands;     /**< always empty */

    bool operator!=( const CRawState& other ) const { return false; }
    void ToDataNode( CORE::CDataNode& node ) const {}
};

/** A capability of a type this module has no typed interface for: listed with its raw state */
class GUCEF_DEVICECONTROL_EXPORT_CPP CRawCapability : public CTStateCapability< CICapability, CRawState >
{
    public:

    explicit CRawCapability( const CCapabilityDescription& description );

    virtual bool IsTyped( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetStateAsDataNode( CORE::CDataNode& state ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual ECommandExpectation CheckExpectation( const CDeviceCommand& command, const CRawState& atIssue, const CRawState& now ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TEMPLATE IMPLEMENTATION                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CTStateCapability< TInterface, TState >::CTStateCapability( const CCapabilityDescription& description )
    : TInterface()
    , CIBackendCapability()
    , m_description( description )
    , m_state()
    , m_rawState()
    , m_rawAttributes( GUCEF_DATATYPE_OBJECT )
    , m_lastChanged()
    , m_availability()
    , m_sink( GUCEF_NULL )
    , m_pending()
    , m_recent()
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CTStateCapability< TInterface, TState >::~CTStateCapability()
{GUCEF_TRACE;
    FailPendingCommands( "the capability was removed" );
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
const CORE::CString&
CTStateCapability< TInterface, TState >::GetCapabilityId( void ) const
{GUCEF_TRACE;
    // permanent: never changed after construction, read without the lock
    return m_description.capabilityId;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
const CORE::CString&
CTStateCapability< TInterface, TState >::GetDeviceId( void ) const
{GUCEF_TRACE;
    return m_description.deviceId;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
const CORE::CString&
CTStateCapability< TInterface, TState >::GetType( void ) const
{GUCEF_TRACE;
    return m_description.type;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
bool
CTStateCapability< TInterface, TState >::IsTyped( void ) const
{GUCEF_TRACE;
    return true;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CORE::CString
CTStateCapability< TInterface, TState >::GetBackendCapabilityId( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_description.backendCapabilityId;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CORE::CString
CTStateCapability< TInterface, TState >::GetName( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_description.name;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CORE::CString
CTStateCapability< TInterface, TState >::GetDeviceClass( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_description.deviceClass;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
EDeviceCategory
CTStateCapability< TInterface, TState >::GetCategory( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_description.category;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CDeviceAvailability
CTStateCapability< TInterface, TState >::GetAvailability( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_availability;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CORE::CDateTime
CTStateCapability< TInterface, TState >::GetLastChanged( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_lastChanged;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
void
CTStateCapability< TInterface, TState >::GetCommandNames( CORE::CString::StringVector& commands ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    commands.clear();
    CORE::CString::StringSet::const_iterator i = m_state.supportedCommands.begin();
    while ( i != m_state.supportedCommands.end() )
    {
        commands.push_back( (*i) );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
void
CTStateCapability< TInterface, TState >::GetStateAsDataNode( CORE::CDataNode& state ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    state.Clear();
    state.SetNodeType( GUCEF_DATATYPE_OBJECT );
    m_state.ToDataNode( state );
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
void
CTStateCapability< TInterface, TState >::GetRawState( CORE::CString& state, CORE::CDataNode& attributes ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    state = m_rawState;
    attributes.Copy( m_rawAttributes );
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CDeviceCommandHandlePtr
CTStateCapability< TInterface, TState >::Execute( const CORE::CString& command   ,
                                                  const CORE::CDataNode& params  ,
                                                  const CDeviceCaller& caller    ,
                                                  UInt32 timeoutInMs             )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );

    CDeviceCommand deviceCommand;
    CCapabilityCommandSupport::PrepareCommand( deviceCommand, m_description, command, params, caller, timeoutInMs );

    if ( GUCEF_NULL == m_sink )
        return CCapabilityCommandSupport::CreateFailed( deviceCommand, "the backend of this device is not running" );
    if ( DEVICE_AVAILABILITY_UNAVAILABLE == m_availability.availability )
    {
        CORE::CString error = "the device is unavailable";
        if ( !m_availability.reason.IsNULLOrEmpty() )
            error += ": " + m_availability.reason;
        return CCapabilityCommandSupport::CreateFailed( deviceCommand, error );
    }
    if ( m_state.supportedCommands.find( command ) == m_state.supportedCommands.end() )
    {
        CORE::CString error = "\"" + m_description.name + "\" does not take the command \"" + command + "\"";
        if ( m_state.supportedCommands.empty() )
            error += "; it takes no commands";
        else
            error += "; it takes: " + CCapabilityCommandSupport::ListCommands( m_state.supportedCommands );
        return CCapabilityCommandSupport::CreateFailed( deviceCommand, error );
    }
    CORE::CString error;
    if ( !ValidateCommand( command, deviceCommand.params, m_state, error ) )
        return CCapabilityCommandSupport::CreateFailed( deviceCommand, error );

    CDeviceCommandHandlePtr handle( GUCEF_NEW CDeviceCommandHandle( deviceCommand ) );
    SPending pending;
    pending.handle = handle;
    pending.atIssue = m_state;
    m_pending.push_back( pending );

    // The sink only queues: it never calls back into the capability, so this does not deadlock
    m_sink->SubmitCommand( handle );
    return handle;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
CCapabilityDescription
CTStateCapability< TInterface, TState >::GetDescription( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_description;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
bool
CTStateCapability< TInterface, TState >::SetDescription( const CCapabilityDescription& description )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    CCapabilityDescription updated( description );
    updated.capabilityId = m_description.capabilityId;
    updated.deviceId = m_description.deviceId;
    updated.type = m_description.type;
    if ( updated == m_description )
        return false;
    m_description = updated;
    return true;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
bool
CTStateCapability< TInterface, TState >::SetAvailability( const CDeviceAvailability& availability )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    if ( availability == m_availability )
        return false;
    bool changed = availability.availability != m_availability.availability || availability.reason != m_availability.reason;
    m_availability = availability;
    return changed;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
void
CTStateCapability< TInterface, TState >::AttachSink( CIDeviceCommandSink* sink )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    m_sink = sink;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
void
CTStateCapability< TInterface, TState >::OnCommandAccepted( const CDeviceCommandHandlePtr& acceptedCommand, const CORE::CString& backendContextId )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    CDeviceCommandHandlePtr command( acceptedCommand );
    command->SetAccepted( backendContextId );
    m_recent.Add( command );
    typename TPendingVector::iterator i = m_pending.begin();
    while ( i != m_pending.end() )
    {
        if ( (*i).handle == command )
        {
            ECommandExpectation expectation = CheckExpectation( command->GetCommand(), (*i).atIssue, m_state );
            if ( COMMAND_EXPECTATION_MET == expectation )
                command->Confirm( "state" );
            else
            if ( COMMAND_EXPECTATION_NONE == expectation )
                command->Confirm( "backend" );
            break;
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
void
CTStateCapability< TInterface, TState >::SweepCommands( void )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    typename TPendingVector::iterator i = m_pending.begin();
    while ( i != m_pending.end() )
    {
        (*i).handle->TimeOutIfDue();
        if ( (*i).handle->IsDone() )
            i = m_pending.erase( i );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
void
CTStateCapability< TInterface, TState >::FailPendingCommands( const CORE::CString& reason )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    typename TPendingVector::iterator i = m_pending.begin();
    while ( i != m_pending.end() )
    {
        (*i).handle->Fail( reason );
        ++i;
    }
    m_pending.clear();
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
bool
CTStateCapability< TInterface, TState >::SetRawState( const CORE::CString& state, const CORE::CDataNode& attributes, const CORE::CDateTime& lastChanged )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    bool changed = state != m_rawState;
    m_rawState = state;
    m_rawAttributes.Copy( attributes );
    m_lastChanged = lastChanged;
    return changed;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
bool
CTStateCapability< TInterface, TState >::UpdateState( const TState& state                    ,
                                                      const CORE::CString& rawState          ,
                                                      const CORE::CDataNode& rawAttributes   ,
                                                      const CORE::CDateTime& lastChanged     ,
                                                      CDeviceStateCause& cause               )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    bool changed = state != m_state;
    m_state = state;
    m_rawState = rawState;
    m_rawAttributes.Copy( rawAttributes );
    m_lastChanged = lastChanged;

    if ( !cause.backendContextId.IsNULLOrEmpty() || !cause.backendParentContextId.IsNULLOrEmpty() )
    {
        typename TPendingVector::iterator i = m_pending.begin();
        while ( i != m_pending.end() )
        {
            const CORE::CString contextId = (*i).handle->GetBackendContextId();
            if ( !contextId.IsNULLOrEmpty() &&
                 ( contextId == cause.backendContextId || contextId == cause.backendParentContextId ) )
            {
                cause.subject = (*i).handle->GetCommand().caller.subject;
                cause.commandId = (*i).handle->GetCommand().commandId;
                break;
            }
            ++i;
        }
        if ( cause.subject.IsNULLOrEmpty() )
            m_recent.Attribute( cause );
    }

    ConfirmShownCommands();
    return changed;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
TState
CTStateCapability< TInterface, TState >::GetTypedState( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_state;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
bool
CTStateCapability< TInterface, TState >::ValidateCommand( const CORE::CString& command, const CORE::CDataNode& params, const TState& state, CORE::CString& error ) const
{GUCEF_TRACE;
    return true;
}

/*-------------------------------------------------------------------------*/

template < class TInterface, class TState >
void
CTStateCapability< TInterface, TState >::ConfirmShownCommands( void )
{GUCEF_TRACE;
    // under the lock
    typename TPendingVector::iterator i = m_pending.begin();
    while ( i != m_pending.end() )
    {
        CDeviceCommandHandlePtr& handle = (*i).handle;
        if ( !handle->IsDone() &&
             COMMAND_EXPECTATION_MET == CheckExpectation( handle->GetCommand(), (*i).atIssue, m_state ) )
        {
            handle->Confirm( "state" );
        }
        if ( handle->IsDone() )
        {
            m_recent.Add( handle );
            i = m_pending.erase( i );
        }
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H ? */
