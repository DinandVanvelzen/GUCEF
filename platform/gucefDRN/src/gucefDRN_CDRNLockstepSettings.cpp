/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNLockstepSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDRNLockstepSettings::ClassTypeName = "GUCEF::DRN::CDRNLockstepSettings";

//--

static bool
IsWithin( UInt32 value, UInt32 low, UInt32 high, const char* name, CORE::CString* whyNot )
{GUCEF_TRACE;

    if ( value >= low && value <= high )
        return true;
    if ( GUCEF_NULL != whyNot )
        *whyNot = CORE::CString( name ) + " is " + CORE::ToString( value ) + ", not within " + CORE::ToString( low ) + " to " + CORE::ToString( high );
    return false;
}

//--

static void
LoadUInt32( const CORE::CDataNode& cfg, const char* name, UInt32& value )
{GUCEF_TRACE;

    value = cfg.GetAttributeValueOrChildValueByName( name ).AsUInt32( value, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLockstepSettings::CDRNLockstepSettings( void )
    : CORE::CIConfigurable()
    , m_enabled( false )
    , m_everyMember( true )
    , m_contentId()
    , m_maxMembers( 8 )
    , m_ticksPerTurn( 3 )
    , m_tickIntervalUs( 16667 )
    , m_inputDelayTurns( 0 )
    , m_minInputDelayTurns( 1 )
    , m_maxInputDelayTurns( 60 )
    , m_adaptInputDelay( true )
    , m_adaptWindowMs( 2000 )
    , m_hashIntervalTurns( 10 )
    , m_endOnDesync( true )
    , m_stallEventMs( 1000 )
    , m_dropAfterMs( 30000 )
    , m_continueAlone( false )
    , m_rejoinIntervalMs( 5000 )
    , m_maxCommandsPerTurn( 64 )
    , m_maxCommandBytes( 1024 )
    , m_maxInputBytes( 8192 )
    , m_maxRunDataBytes( 65536 )
    , m_maxStateBytes( 64 * 1024 * 1024 )
    , m_maxLogBytes( 32 * 1024 * 1024 )
    , m_maxCatchUpTurns( 36000 )
    , m_catchUpTurnsPerUpdate( 16 )
    , m_joinTimeoutMs( 60000 )
    , m_leaderStallMs( 15000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLockstepSettings::CDRNLockstepSettings( const CDRNLockstepSettings& src )
    : CORE::CITypeNamed( src )
    , CORE::CIConfigurable( src )
{GUCEF_TRACE;

    *this = src;
}

/*-------------------------------------------------------------------------*/

CDRNLockstepSettings::~CDRNLockstepSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLockstepSettings&
CDRNLockstepSettings::operator=( const CDRNLockstepSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_enabled = src.m_enabled;
        m_everyMember = src.m_everyMember;
        m_contentId = src.m_contentId;
        m_maxMembers = src.m_maxMembers;
        m_ticksPerTurn = src.m_ticksPerTurn;
        m_tickIntervalUs = src.m_tickIntervalUs;
        m_inputDelayTurns = src.m_inputDelayTurns;
        m_minInputDelayTurns = src.m_minInputDelayTurns;
        m_maxInputDelayTurns = src.m_maxInputDelayTurns;
        m_adaptInputDelay = src.m_adaptInputDelay;
        m_adaptWindowMs = src.m_adaptWindowMs;
        m_hashIntervalTurns = src.m_hashIntervalTurns;
        m_endOnDesync = src.m_endOnDesync;
        m_stallEventMs = src.m_stallEventMs;
        m_dropAfterMs = src.m_dropAfterMs;
        m_continueAlone = src.m_continueAlone;
        m_rejoinIntervalMs = src.m_rejoinIntervalMs;
        m_maxCommandsPerTurn = src.m_maxCommandsPerTurn;
        m_maxCommandBytes = src.m_maxCommandBytes;
        m_maxInputBytes = src.m_maxInputBytes;
        m_maxRunDataBytes = src.m_maxRunDataBytes;
        m_maxStateBytes = src.m_maxStateBytes;
        m_maxLogBytes = src.m_maxLogBytes;
        m_maxCatchUpTurns = src.m_maxCatchUpTurns;
        m_catchUpTurnsPerUpdate = src.m_catchUpTurnsPerUpdate;
        m_joinTimeoutMs = src.m_joinTimeoutMs;
        m_leaderStallMs = src.m_leaderStallMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSettings::IsValid( CORE::CString* whyNot ) const
{GUCEF_TRACE;

    if ( m_contentId.ByteSize() > CDRNLockstepProtocol::MaxContentIdLength + 1 )
    {
        if ( GUCEF_NULL != whyNot )
            *whyNot = "contentId is too long";
        return false;
    }
    return IsWithin( m_maxMembers, 1, CDRNLockstepProtocol::MaxMembers, "maxMembers", whyNot ) &&
           IsWithin( m_ticksPerTurn, 1, CDRNLockstepProtocol::MaxTicksPerTurn, "ticksPerTurn", whyNot ) &&
           IsWithin( m_tickIntervalUs, 0, CDRNLockstepProtocol::MaxTickIntervalUs, "tickIntervalUs", whyNot ) &&
           IsWithin( m_maxInputDelayTurns, 1, CDRNLockstepProtocol::MaxInputDelayTurns, "maxInputDelayTurns", whyNot ) &&
           IsWithin( m_minInputDelayTurns, 1, m_maxInputDelayTurns, "minInputDelayTurns", whyNot ) &&
           ( 0 == m_inputDelayTurns || IsWithin( m_inputDelayTurns, m_minInputDelayTurns, m_maxInputDelayTurns, "inputDelayTurns", whyNot ) ) &&
           IsWithin( m_maxCommandsPerTurn, 1, CDRNLockstepProtocol::MaxCommandsPerTurn, "maxCommandsPerTurn", whyNot ) &&
           IsWithin( m_maxInputBytes, 16, CDRNLockstepProtocol::MaxInputBytes, "maxInputBytes", whyNot ) &&
           IsWithin( m_maxCommandBytes, 1, m_maxInputBytes - 10, "maxCommandBytes", whyNot ) &&
           IsWithin( m_maxRunDataBytes, 0, CDRNLockstepProtocol::MaxRunDataBytes, "maxRunDataBytes", whyNot ) &&
           IsWithin( m_maxStateBytes, 1, CDRNLockstepProtocol::MaxStateBytes, "maxStateBytes", whyNot ) &&
           IsWithin( m_maxLogBytes, 1024, CDRNLockstepProtocol::MaxLogBytes, "maxLogBytes", whyNot ) &&
           IsWithin( m_maxCatchUpTurns, 1, CDRNLockstepProtocol::MaxCatchUpTurns, "maxCatchUpTurns", whyNot ) &&
           IsWithin( m_catchUpTurnsPerUpdate, 1, CDRNLockstepProtocol::MaxCatchUpTurns, "catchUpTurnsPerUpdate", whyNot ) &&
           IsWithin( m_adaptWindowMs, 1, 3600000, "adaptWindowMs", whyNot ) &&
           IsWithin( m_stallEventMs, 1, 3600000, "stallEventMs", whyNot ) &&
           IsWithin( m_hashIntervalTurns, 0, CDRNLockstepProtocol::MaxHashIntervalTurns, "hashIntervalTurns", whyNot ) &&
           IsWithin( m_dropAfterMs, 0, CDRNLockstepProtocol::MaxDropAfterMs, "dropAfterMs", whyNot ) &&
           IsWithin( m_rejoinIntervalMs, 0, 3600000, "rejoinIntervalMs", whyNot ) &&
           IsWithin( m_joinTimeoutMs, 1, 3600000, "joinTimeoutMs", whyNot ) &&
           IsWithin( m_leaderStallMs, 0, 3600000, "leaderStallMs", whyNot );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLockstepSettings::GetTurnIntervalUs( void ) const
{GUCEF_TRACE;

    return (UInt64) m_ticksPerTurn * m_tickIntervalUs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepSettings::GetMaxTurnBytes( void ) const
{GUCEF_TRACE;

    // per member its input with the member id in front of every command and a few roster changes
    return 64 + m_maxMembers * ( m_maxInputBytes + 5 * m_maxCommandsPerTurn + 256 );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSettings::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteString( m_contentId );
    writer.WriteVarUInt32( m_maxMembers );
    writer.WriteVarUInt32( m_ticksPerTurn );
    writer.WriteVarUInt32( m_tickIntervalUs );
    writer.WriteVarUInt32( m_inputDelayTurns );
    writer.WriteVarUInt32( m_minInputDelayTurns );
    writer.WriteVarUInt32( m_maxInputDelayTurns );
    writer.WriteUInt8( (UInt8) ( ( m_adaptInputDelay ? 1 : 0 ) | ( m_endOnDesync ? 2 : 0 ) ) );
    writer.WriteVarUInt32( m_adaptWindowMs );
    writer.WriteVarUInt32( m_hashIntervalTurns );
    writer.WriteVarUInt32( m_stallEventMs );
    writer.WriteVarUInt32( m_dropAfterMs );
    writer.WriteVarUInt32( m_rejoinIntervalMs );
    writer.WriteVarUInt32( m_maxCommandsPerTurn );
    writer.WriteVarUInt32( m_maxCommandBytes );
    writer.WriteVarUInt32( m_maxInputBytes );
    writer.WriteVarUInt32( m_maxRunDataBytes );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSettings::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt8 flags = 0;
    if ( !CDRNLockstepProtocol::ReadBoundedString( reader, m_contentId, CDRNLockstepProtocol::MaxContentIdLength ) ||
         !reader.ReadVarUInt32( m_maxMembers ) || !reader.ReadVarUInt32( m_ticksPerTurn ) || !reader.ReadVarUInt32( m_tickIntervalUs ) ||
         !reader.ReadVarUInt32( m_inputDelayTurns ) || !reader.ReadVarUInt32( m_minInputDelayTurns ) || !reader.ReadVarUInt32( m_maxInputDelayTurns ) ||
         !reader.ReadUInt8( flags ) || !reader.ReadVarUInt32( m_adaptWindowMs ) || !reader.ReadVarUInt32( m_hashIntervalTurns ) ||
         !reader.ReadVarUInt32( m_stallEventMs ) || !reader.ReadVarUInt32( m_dropAfterMs ) || !reader.ReadVarUInt32( m_rejoinIntervalMs ) ||
         !reader.ReadVarUInt32( m_maxCommandsPerTurn ) || !reader.ReadVarUInt32( m_maxCommandBytes ) || !reader.ReadVarUInt32( m_maxInputBytes ) ||
         !reader.ReadVarUInt32( m_maxRunDataBytes ) )
        return false;
    m_adaptInputDelay = 0 != ( flags & 1 );
    m_endOnDesync = 0 != ( flags & 2 );
    return IsValid();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool ok = cfg.SetAttribute( "enabled", m_enabled );
    ok = cfg.SetAttribute( "everyMember", m_everyMember ) && ok;
    ok = cfg.SetAttribute( "contentId", m_contentId ) && ok;
    ok = cfg.SetAttribute( "maxMembers", m_maxMembers ) && ok;
    ok = cfg.SetAttribute( "ticksPerTurn", m_ticksPerTurn ) && ok;
    ok = cfg.SetAttribute( "tickIntervalUs", m_tickIntervalUs ) && ok;
    ok = cfg.SetAttribute( "inputDelayTurns", m_inputDelayTurns ) && ok;
    ok = cfg.SetAttribute( "minInputDelayTurns", m_minInputDelayTurns ) && ok;
    ok = cfg.SetAttribute( "maxInputDelayTurns", m_maxInputDelayTurns ) && ok;
    ok = cfg.SetAttribute( "adaptInputDelay", m_adaptInputDelay ) && ok;
    ok = cfg.SetAttribute( "adaptWindowMs", m_adaptWindowMs ) && ok;
    ok = cfg.SetAttribute( "hashIntervalTurns", m_hashIntervalTurns ) && ok;
    ok = cfg.SetAttribute( "endOnDesync", m_endOnDesync ) && ok;
    ok = cfg.SetAttribute( "stallEventMs", m_stallEventMs ) && ok;
    ok = cfg.SetAttribute( "dropAfterMs", m_dropAfterMs ) && ok;
    ok = cfg.SetAttribute( "continueAlone", m_continueAlone ) && ok;
    ok = cfg.SetAttribute( "rejoinIntervalMs", m_rejoinIntervalMs ) && ok;
    ok = cfg.SetAttribute( "maxCommandsPerTurn", m_maxCommandsPerTurn ) && ok;
    ok = cfg.SetAttribute( "maxCommandBytes", m_maxCommandBytes ) && ok;
    ok = cfg.SetAttribute( "maxInputBytes", m_maxInputBytes ) && ok;
    ok = cfg.SetAttribute( "maxRunDataBytes", m_maxRunDataBytes ) && ok;
    ok = cfg.SetAttribute( "maxStateBytes", m_maxStateBytes ) && ok;
    ok = cfg.SetAttribute( "maxLogBytes", m_maxLogBytes ) && ok;
    ok = cfg.SetAttribute( "maxCatchUpTurns", m_maxCatchUpTurns ) && ok;
    ok = cfg.SetAttribute( "catchUpTurnsPerUpdate", m_catchUpTurnsPerUpdate ) && ok;
    ok = cfg.SetAttribute( "joinTimeoutMs", m_joinTimeoutMs ) && ok;
    ok = cfg.SetAttribute( "leaderStallMs", m_leaderStallMs ) && ok;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_contentId = cfg.GetAttributeValueOrChildValueByName( "contentId" ).AsString( m_contentId, true );
    m_enabled = cfg.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( m_enabled, true );
    m_everyMember = cfg.GetAttributeValueOrChildValueByName( "everyMember" ).AsBool( m_everyMember, true );
    m_adaptInputDelay = cfg.GetAttributeValueOrChildValueByName( "adaptInputDelay" ).AsBool( m_adaptInputDelay, true );
    m_endOnDesync = cfg.GetAttributeValueOrChildValueByName( "endOnDesync" ).AsBool( m_endOnDesync, true );
    m_continueAlone = cfg.GetAttributeValueOrChildValueByName( "continueAlone" ).AsBool( m_continueAlone, true );
    LoadUInt32( cfg, "maxMembers", m_maxMembers );
    LoadUInt32( cfg, "ticksPerTurn", m_ticksPerTurn );
    LoadUInt32( cfg, "tickIntervalUs", m_tickIntervalUs );
    LoadUInt32( cfg, "inputDelayTurns", m_inputDelayTurns );
    LoadUInt32( cfg, "minInputDelayTurns", m_minInputDelayTurns );
    LoadUInt32( cfg, "maxInputDelayTurns", m_maxInputDelayTurns );
    LoadUInt32( cfg, "adaptWindowMs", m_adaptWindowMs );
    LoadUInt32( cfg, "hashIntervalTurns", m_hashIntervalTurns );
    LoadUInt32( cfg, "stallEventMs", m_stallEventMs );
    LoadUInt32( cfg, "dropAfterMs", m_dropAfterMs );
    LoadUInt32( cfg, "rejoinIntervalMs", m_rejoinIntervalMs );
    LoadUInt32( cfg, "maxCommandsPerTurn", m_maxCommandsPerTurn );
    LoadUInt32( cfg, "maxCommandBytes", m_maxCommandBytes );
    LoadUInt32( cfg, "maxInputBytes", m_maxInputBytes );
    LoadUInt32( cfg, "maxRunDataBytes", m_maxRunDataBytes );
    LoadUInt32( cfg, "maxStateBytes", m_maxStateBytes );
    LoadUInt32( cfg, "maxLogBytes", m_maxLogBytes );
    LoadUInt32( cfg, "maxCatchUpTurns", m_maxCatchUpTurns );
    LoadUInt32( cfg, "catchUpTurnsPerUpdate", m_catchUpTurnsPerUpdate );
    LoadUInt32( cfg, "joinTimeoutMs", m_joinTimeoutMs );
    LoadUInt32( cfg, "leaderStallMs", m_leaderStallMs );

    CORE::CString whyNot;
    if ( IsValid( &whyNot ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNLockstepSettings: " << whyNot );
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNLockstepSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
