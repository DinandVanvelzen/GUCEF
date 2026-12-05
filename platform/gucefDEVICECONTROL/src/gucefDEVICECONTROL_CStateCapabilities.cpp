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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefDEVICECONTROL_CStateCapabilities.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A number parameter; false when it is there and no number, or out of range */
bool
ReadNumber( const CORE::CDataNode& params, const char* name, Float64 minimum, Float64 maximum, bool& present, Float64& value, CORE::CString& error )
{GUCEF_TRACE;
    present = false;
    const CORE::CVariant& raw = params.GetAttributeValue( name );
    if ( raw.IsNULLOrEmpty() )
        return true;
    present = true;
    if ( !raw.IsNumber() )
    {
        error = CORE::CString( "\"" ) + name + "\" is to be a number";
        return false;
    }
    value = raw.AsFloat64();
    if ( value < minimum || value > maximum )
    {
        error = CORE::CString( "\"" ) + name + "\" is to be from " + CORE::ToString( minimum ) + " to " + CORE::ToString( maximum );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Only the named parameters are taken */
bool
CheckKnownParams( const CORE::CDataNode& params, const char* const* known, const CORE::CString& command, CORE::CString& error )
{GUCEF_TRACE;
    for ( UInt32 a=0; a<params.GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* att = params.GetAttribute( a );
        bool isKnown = false;
        for ( UInt32 k=0; GUCEF_NULL != known[ k ]; ++k )
            if ( att->first == known[ k ] ) { isKnown = true; break; }
        if ( !isKnown )
        {
            error = "\"" + command + "\" takes no parameter \"" + att->first + "\"";
            return false;
        }
    }
    const CORE::CDataNode* child = params.GetFirstChild();
    while ( GUCEF_NULL != child )
    {
        bool isKnown = false;
        for ( UInt32 k=0; GUCEF_NULL != known[ k ]; ++k )
            if ( child->GetName() == known[ k ] ) { isKnown = true; break; }
        if ( !isKnown )
        {
            error = "\"" + command + "\" takes no parameter \"" + child->GetName() + "\"";
            return false;
        }
        child = child->GetNext();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsOneOf( const CORE::CString& command, const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL )
{
    return command == a || ( GUCEF_NULL != b && command == b ) || ( GUCEF_NULL != c && command == c );
}

/*-------------------------------------------------------------------------*/

/** The expectation of turn_on, turn_off and toggle for something with an on/off state */
ECommandExpectation
CheckOnOff( const CORE::CString& command, bool knownAtIssue, bool onAtIssue, bool knownNow, bool onNow )
{
    if ( !knownNow )
        return COMMAND_EXPECTATION_NOT_YET;
    if ( "turn_on" == command )
        return onNow ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    if ( "turn_off" == command )
        return onNow ? COMMAND_EXPECTATION_NOT_YET : COMMAND_EXPECTATION_MET;
    if ( "toggle" == command )
    {
        if ( !knownAtIssue )
            return COMMAND_EXPECTATION_NONE;
        return onNow != onAtIssue ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    }
    return COMMAND_EXPECTATION_NONE;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCapabilityDescription::CCapabilityDescription( void )
    : capabilityId()
    , deviceId()
    , type()
    , backendCapabilityId()
    , name()
    , deviceClass()
    , category( DEVICE_CATEGORY_PRIMARY )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CCapabilityDescription::operator==( const CCapabilityDescription& other ) const
{GUCEF_TRACE;
    return capabilityId == other.capabilityId && deviceId == other.deviceId && type == other.type &&
           backendCapabilityId == other.backendCapabilityId && name == other.name &&
           deviceClass == other.deviceClass && category == other.category;
}

/*-------------------------------------------------------------------------*/

bool
CCapabilityDescription::operator!=( const CCapabilityDescription& other ) const
{GUCEF_TRACE;
    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CCapabilityCommandSupport::CreateFailed( const CDeviceCommand& command, const CORE::CString& error )
{GUCEF_TRACE;
    CDeviceCommandHandlePtr handle( GUCEF_NEW CDeviceCommandHandle( command ) );
    handle->Fail( error );
    return handle;
}

/*-------------------------------------------------------------------------*/

void
CCapabilityCommandSupport::PrepareCommand( CDeviceCommand& command                       ,
                                           const CCapabilityDescription& description     ,
                                           const CORE::CString& commandName              ,
                                           const CORE::CDataNode& params                 ,
                                           const CDeviceCaller& caller                   ,
                                           UInt32 timeoutInMs                            )
{GUCEF_TRACE;
    command.commandId = CDeviceCommand::NewCommandId();
    command.deviceId = description.deviceId;
    command.capabilityId = description.capabilityId;
    command.capabilityType = description.type;
    command.backendCapabilityId = description.backendCapabilityId;
    command.command = commandName;
    command.params.Copy( params );
    command.params.SetName( CORE::CString::Empty );
    command.params.SetNodeType( GUCEF_DATATYPE_OBJECT );
    command.caller = caller;
    command.timeoutInMs = timeoutInMs > 0 ? timeoutInMs : CDeviceCommand::DefaultTimeoutInMs;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCapabilityCommandSupport::ListCommands( const CORE::CString::StringSet& supported )
{GUCEF_TRACE;
    CORE::CString list;
    CORE::CString::StringSet::const_iterator i = supported.begin();
    while ( i != supported.end() )
    {
        if ( !list.IsNULLOrEmpty() )
            list += ", ";
        list += (*i);
        ++i;
    }
    return list;
}

/*-------------------------------------------------------------------------*/

CCapabilityCommandSupport::CRecentCommands::CRecentCommands( void )
    : m_commands()
    , m_next( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CCapabilityCommandSupport::CRecentCommands::Add( const CDeviceCommandHandlePtr& command )
{GUCEF_TRACE;
    for ( size_t i=0; i<m_commands.size(); ++i )
        if ( m_commands[ i ] == command )
            return;
    if ( m_commands.size() < MaxCommands )
    {
        m_commands.push_back( command );
        return;
    }
    m_commands[ m_next ] = command;
    m_next = ( m_next + 1 ) % MaxCommands;
}

/*-------------------------------------------------------------------------*/

bool
CCapabilityCommandSupport::CRecentCommands::Attribute( CDeviceStateCause& cause ) const
{GUCEF_TRACE;
    for ( size_t i=0; i<m_commands.size(); ++i )
    {
        const CORE::CString contextId = m_commands[ i ]->GetBackendContextId();
        if ( !contextId.IsNULLOrEmpty() &&
             ( contextId == cause.backendContextId || contextId == cause.backendParentContextId ) )
        {
            cause.subject = m_commands[ i ]->GetCommand().caller.subject;
            cause.commandId = m_commands[ i ]->GetCommand().commandId;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CMediaPlayerCapability::CMediaPlayerCapability( const CCapabilityDescription& description )
    : CTStateCapability< CIMediaPlayer, CMediaPlayerState >( description )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMediaPlayerState
CMediaPlayerCapability::GetMediaPlayerState( void ) const
{GUCEF_TRACE;
    return GetTypedState();
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::TurnOn( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CMediaPlayerState::CommandTurnOn, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::TurnOff( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CMediaPlayerState::CommandTurnOff, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::Play( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CMediaPlayerState::CommandPlay, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::Pause( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CMediaPlayerState::CommandPause, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::Stop( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CMediaPlayerState::CommandStop, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::NextTrack( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CMediaPlayerState::CommandNextTrack, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::PreviousTrack( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CMediaPlayerState::CommandPreviousTrack, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::SetVolume( Float32 volume, const CDeviceCaller& caller )
{GUCEF_TRACE;
    CORE::CDataNode params;
    params.SetAttribute( "volume_level", CORE::CVariant( (Float64) volume ) );
    return Execute( CMediaPlayerState::CommandVolumeSet, params, caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::SetMuted( bool muted, const CDeviceCaller& caller )
{GUCEF_TRACE;
    CORE::CDataNode params;
    params.SetAttribute( "is_volume_muted", muted );
    return Execute( CMediaPlayerState::CommandVolumeMute, params, caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CMediaPlayerCapability::SelectSource( const CORE::CString& source, const CDeviceCaller& caller )
{GUCEF_TRACE;
    CORE::CDataNode params;
    params.SetAttribute( "source", source );
    return Execute( CMediaPlayerState::CommandSelectSource, params, caller );
}

/*-------------------------------------------------------------------------*/

bool
CMediaPlayerCapability::ValidateCommand( const CORE::CString& command, const CORE::CDataNode& params, const CMediaPlayerState& state, CORE::CString& error ) const
{GUCEF_TRACE;
    if ( CMediaPlayerState::CommandVolumeSet == command )
    {
        static const char* const known[] = { "volume_level", GUCEF_NULL };
        bool present = false;
        Float64 level = 0.0;
        if ( !CheckKnownParams( params, known, command, error ) ||
             !ReadNumber( params, "volume_level", 0.0, 1.0, present, level, error ) )
            return false;
        if ( !present )
        {
            error = "\"volume_set\" needs \"volume_level\" from 0 to 1";
            return false;
        }
        return true;
    }
    if ( CMediaPlayerState::CommandVolumeMute == command )
    {
        static const char* const known[] = { "is_volume_muted", GUCEF_NULL };
        if ( !CheckKnownParams( params, known, command, error ) )
            return false;
        const CORE::CVariant& muted = params.GetAttributeValue( "is_volume_muted" );
        if ( muted.IsNULLOrEmpty() || !( muted.IsBoolean() || "true" == muted.AsString() || "false" == muted.AsString() ) )
        {
            error = "\"volume_mute\" needs \"is_volume_muted\": true or false";
            return false;
        }
        return true;
    }
    if ( CMediaPlayerState::CommandSelectSource == command )
    {
        static const char* const known[] = { "source", GUCEF_NULL };
        if ( !CheckKnownParams( params, known, command, error ) )
            return false;
        CORE::CString source = params.GetAttributeValue( "source" ).AsString();
        if ( source.IsNULLOrEmpty() )
        {
            error = "\"select_source\" needs \"source\"";
            return false;
        }
        if ( !state.sources.empty() )
        {
            for ( size_t i=0; i<state.sources.size(); ++i )
                if ( state.sources[ i ] == source )
                    return true;
            CORE::CString list;
            for ( size_t i=0; i<state.sources.size(); ++i )
                list += ( i > 0 ? ", " : "" ) + state.sources[ i ];
            error = "\"" + source + "\" is not one of the sources: " + list;
            return false;
        }
        return true;
    }
    static const char* const none[] = { GUCEF_NULL };
    return CheckKnownParams( params, none, command, error );
}

/*-------------------------------------------------------------------------*/

ECommandExpectation
CMediaPlayerCapability::CheckExpectation( const CDeviceCommand& command, const CMediaPlayerState& atIssue, const CMediaPlayerState& now ) const
{GUCEF_TRACE;
    const CORE::CString& name = command.command;
    if ( CMediaPlayerState::CommandTurnOn == name )
        return now.IsOn() ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    if ( CMediaPlayerState::CommandTurnOff == name )
        return ( MEDIAPLAYER_STATE_OFF == now.state || MEDIAPLAYER_STATE_STANDBY == now.state ) ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    if ( CMediaPlayerState::CommandPlay == name )
        return MEDIAPLAYER_STATE_PLAYING == now.state ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    if ( CMediaPlayerState::CommandPause == name )
        return MEDIAPLAYER_STATE_PAUSED == now.state ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    if ( CMediaPlayerState::CommandStop == name )
        return ( MEDIAPLAYER_STATE_PLAYING != now.state && MEDIAPLAYER_STATE_BUFFERING != now.state && MEDIAPLAYER_STATE_UNKNOWN != now.state ) ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    if ( CMediaPlayerState::CommandVolumeSet == name )
    {
        Float64 target = command.params.GetAttributeValue( "volume_level" ).AsFloat64();
        return ( now.hasVolume && fabs( now.volume - target ) < 0.011 ) ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    }
    if ( CMediaPlayerState::CommandVolumeMute == name )
    {
        const CORE::CVariant& raw = command.params.GetAttributeValue( "is_volume_muted" );
        bool target = raw.IsBoolean() ? raw.AsBool() : "true" == raw.AsString();
        return ( now.hasMuted && now.isMuted == target ) ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    }
    if ( CMediaPlayerState::CommandSelectSource == name )
        return now.source == command.params.GetAttributeValue( "source" ).AsString() ? COMMAND_EXPECTATION_MET : COMMAND_EXPECTATION_NOT_YET;
    // the next or previous track shows in the media title only when the player reports it: the backend's word counts
    return COMMAND_EXPECTATION_NONE;
}

/*-------------------------------------------------------------------------*/

CLightCapability::CLightCapability( const CCapabilityDescription& description )
    : CTStateCapability< CILight, CLightState >( description )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CLightState
CLightCapability::GetLightState( void ) const
{GUCEF_TRACE;
    return GetTypedState();
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CLightCapability::TurnOn( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CLightState::CommandTurnOn, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CLightCapability::TurnOn( const CLightTurnOnSettings& settings, const CDeviceCaller& caller )
{GUCEF_TRACE;
    CORE::CDataNode params;
    if ( settings.setBrightness )
        params.SetAttribute( "brightness_pct", (UInt32) settings.brightnessPercent );
    if ( settings.setColorTemp )
        params.SetAttribute( "color_temp_kelvin", settings.colorTempKelvin );
    if ( settings.setRgb )
    {
        CORE::CDataNode* color = params.AddChild( "rgb_color", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 i=0; i<3; ++i )
            color->AddValueAsChild( CORE::CVariant( (UInt32) settings.rgb[ i ] ) );
    }
    return Execute( CLightState::CommandTurnOn, params, caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CLightCapability::TurnOff( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CLightState::CommandTurnOff, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CLightCapability::Toggle( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CLightState::CommandToggle, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

bool
CLightCapability::ValidateCommand( const CORE::CString& command, const CORE::CDataNode& params, const CLightState& state, CORE::CString& error ) const
{GUCEF_TRACE;
    if ( CLightState::CommandTurnOn != command )
    {
        static const char* const none[] = { GUCEF_NULL };
        return CheckKnownParams( params, none, command, error );
    }

    static const char* const known[] = { "brightness", "brightness_pct", "color_temp_kelvin", "rgb_color", GUCEF_NULL };
    if ( !CheckKnownParams( params, known, command, error ) )
        return false;

    bool hasPct = false, hasRaw = false, hasKelvin = false;
    Float64 pct = 0.0, raw = 0.0, kelvin = 0.0;
    if ( !ReadNumber( params, "brightness_pct", 0.0, 100.0, hasPct, pct, error ) ||
         !ReadNumber( params, "brightness", 0.0, 255.0, hasRaw, raw, error ) ||
         !ReadNumber( params, "color_temp_kelvin", 1000.0, 20000.0, hasKelvin, kelvin, error ) )
        return false;
    if ( ( hasPct || hasRaw ) && !state.IsDimmable() )
    {
        error = "this light cannot be dimmed";
        return false;
    }
    if ( hasKelvin )
    {
        bool supportsTemp = false;
        for ( size_t i=0; i<state.supportedColorModes.size(); ++i )
            if ( "color_temp" == state.supportedColorModes[ i ] )
                supportsTemp = true;
        if ( !supportsTemp )
        {
            error = "this light has no color temperature";
            return false;
        }
        if ( 0 != state.minColorTempKelvin && 0 != state.maxColorTempKelvin &&
             ( kelvin < state.minColorTempKelvin || kelvin > state.maxColorTempKelvin ) )
        {
            error = "\"color_temp_kelvin\" is to be from " + CORE::ToString( state.minColorTempKelvin ) + " to " + CORE::ToString( state.maxColorTempKelvin );
            return false;
        }
    }
    const CORE::CDataNode* color = params.FindChild( "rgb_color" );
    if ( GUCEF_NULL != color )
    {
        CORE::CDataNode::TVariantVector values = color->GetChildrenValues();
        bool valid = 3 == values.size();
        for ( size_t i=0; valid && i<values.size(); ++i )
            valid = values[ i ].IsNumber() && values[ i ].AsFloat64() >= 0.0 && values[ i ].AsFloat64() <= 255.0;
        if ( !valid )
        {
            error = "\"rgb_color\" is to be three numbers from 0 to 255";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

ECommandExpectation
CLightCapability::CheckExpectation( const CDeviceCommand& command, const CLightState& atIssue, const CLightState& now ) const
{GUCEF_TRACE;
    ECommandExpectation onOff = CheckOnOff( command.command, atIssue.isKnown, atIssue.isOn, now.isKnown, now.isOn );
    if ( COMMAND_EXPECTATION_MET != onOff || CLightState::CommandTurnOn != command.command )
        return onOff;

    // devices round what they are given: a small difference counts as done
    if ( now.hasBrightness )
    {
        const CORE::CVariant& pct = command.params.GetAttributeValue( "brightness_pct" );
        if ( !pct.IsNULLOrEmpty() && fabs( now.brightness * 100.0 / 255.0 - pct.AsFloat64() ) > 2.0 )
            return COMMAND_EXPECTATION_NOT_YET;
        const CORE::CVariant& raw = command.params.GetAttributeValue( "brightness" );
        if ( !raw.IsNULLOrEmpty() && fabs( (Float64) now.brightness - raw.AsFloat64() ) > 3.0 )
            return COMMAND_EXPECTATION_NOT_YET;
    }
    if ( now.hasColorTemp )
    {
        const CORE::CVariant& kelvin = command.params.GetAttributeValue( "color_temp_kelvin" );
        if ( !kelvin.IsNULLOrEmpty() && fabs( (Float64) now.colorTempKelvin - kelvin.AsFloat64() ) > 100.0 )
            return COMMAND_EXPECTATION_NOT_YET;
    }
    return COMMAND_EXPECTATION_MET;
}

/*-------------------------------------------------------------------------*/

CSwitchCapability::CSwitchCapability( const CCapabilityDescription& description )
    : CTStateCapability< CISwitch, CSwitchState >( description )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSwitchState
CSwitchCapability::GetSwitchState( void ) const
{GUCEF_TRACE;
    return GetTypedState();
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CSwitchCapability::TurnOn( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CSwitchState::CommandTurnOn, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CSwitchCapability::TurnOff( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CSwitchState::CommandTurnOff, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
CSwitchCapability::Toggle( const CDeviceCaller& caller )
{GUCEF_TRACE;
    return Execute( CSwitchState::CommandToggle, CORE::CDataNode(), caller );
}

/*-------------------------------------------------------------------------*/

ECommandExpectation
CSwitchCapability::CheckExpectation( const CDeviceCommand& command, const CSwitchState& atIssue, const CSwitchState& now ) const
{GUCEF_TRACE;
    return CheckOnOff( command.command, atIssue.isKnown, atIssue.isOn, now.isKnown, now.isOn );
}

/*-------------------------------------------------------------------------*/

CSensorCapability::CSensorCapability( const CCapabilityDescription& description )
    : CTStateCapability< CISensor, CSensorState >( description )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSensorState
CSensorCapability::GetSensorState( void ) const
{GUCEF_TRACE;
    return GetTypedState();
}

/*-------------------------------------------------------------------------*/

ECommandExpectation
CSensorCapability::CheckExpectation( const CDeviceCommand& command, const CSensorState& atIssue, const CSensorState& now ) const
{GUCEF_TRACE;
    return COMMAND_EXPECTATION_NONE;
}

/*-------------------------------------------------------------------------*/

CBinarySensorCapability::CBinarySensorCapability( const CCapabilityDescription& description )
    : CTStateCapability< CIBinarySensor, CBinarySensorState >( description )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CBinarySensorState
CBinarySensorCapability::GetBinarySensorState( void ) const
{GUCEF_TRACE;
    return GetTypedState();
}

/*-------------------------------------------------------------------------*/

ECommandExpectation
CBinarySensorCapability::CheckExpectation( const CDeviceCommand& command, const CBinarySensorState& atIssue, const CBinarySensorState& now ) const
{GUCEF_TRACE;
    return COMMAND_EXPECTATION_NONE;
}

/*-------------------------------------------------------------------------*/

CRawCapability::CRawCapability( const CCapabilityDescription& description )
    : CTStateCapability< CICapability, CRawState >( description )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CRawCapability::IsTyped( void ) const
{GUCEF_TRACE;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRawCapability::GetStateAsDataNode( CORE::CDataNode& state ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    state.Clear();
    state.SetNodeType( GUCEF_DATATYPE_OBJECT );
    state.SetAttribute( "state", m_rawState );
    CORE::CDataNode attributes( m_rawAttributes );
    attributes.SetName( "attributes" );
    state.AddChild( attributes );
}

/*-------------------------------------------------------------------------*/

ECommandExpectation
CRawCapability::CheckExpectation( const CDeviceCommand& command, const CRawState& atIssue, const CRawState& now ) const
{GUCEF_TRACE;
    return COMMAND_EXPECTATION_NONE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
