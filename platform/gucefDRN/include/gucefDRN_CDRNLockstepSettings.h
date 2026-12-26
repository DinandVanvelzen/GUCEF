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

#ifndef GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H
#define GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H
#include "gucefDRN_CDRNLockstepProtocol.h"
#define GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Settings of a CDRNLockstep, section "Lockstep" of a CDRNSessionSettings config.
 *
 *  The host decides whether the session is a lockstep session: a joining member takes "enabled" from it. The host's
 *  settings hold for the run too: a member gets them with WELCOME and START. A member's own contentId has to be that of
 *  the host; its continueAlone, maxStateBytes, maxLogBytes, maxCatchUpTurns, catchUpTurnsPerUpdate, joinTimeoutMs and
 *  leaderStallMs are its own.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;

    CDRNLockstepSettings( void );
    CDRNLockstepSettings( const CDRNLockstepSettings& src );
    virtual ~CDRNLockstepSettings();
    CDRNLockstepSettings& operator=( const CDRNLockstepSettings& src );

    /** Whether every value is within the hard limits and they fit each other */
    bool IsValid( CORE::CString* whyNot = GUCEF_NULL ) const;

    /** The duration of a turn, 0 when the ticks have none */
    UInt64 GetTurnIntervalUs( void ) const;

    /** Bytes a sealed turn of a full roster can have at most */
    UInt32 GetMaxTurnBytes( void ) const;

    /** The settings that hold for the whole run */
    void Write( CDRNWireWriter& writer ) const;

    /** Takes the settings that hold for the whole run; false, with this object changed, when they are malformed or not valid */
    bool Read( CDRNWireReader& reader );

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The members of the session stay in step, default false */
    bool IsEnabled( void ) const { return m_enabled; }
    void SetIsEnabled( bool value ) { m_enabled = value; }

    /** Host: every member of the session has to be part of the run: it does not start without one, and one that is not part of it for joinTimeoutMs after the start is taken out of the session. Default true; false lets a session have onlookers */
    bool IsEveryMemberNeeded( void ) const { return m_everyMember; }
    void SetIsEveryMemberNeeded( bool value ) { m_everyMember = value; }

    /** What the simulation is made of: version, rules, hash of the data. Members with another one are refused */
    const CORE::CString& GetContentId( void ) const { return m_contentId; }
    void SetContentId( const CORE::CString& value ) { m_contentId = value; }

    /** The host included, default 8 */
    UInt32 GetMaxMembers( void ) const { return m_maxMembers; }
    void SetMaxMembers( UInt32 value ) { m_maxMembers = value; }

    /** Default 3 */
    UInt32 GetTicksPerTurn( void ) const { return m_ticksPerTurn; }
    void SetTicksPerTurn( UInt32 value ) { m_ticksPerTurn = value; }

    /** Default 16667; 0 = as fast as the turns arrive */
    UInt32 GetTickIntervalUs( void ) const { return m_tickIntervalUs; }
    void SetTickIntervalUs( UInt32 value ) { m_tickIntervalUs = value; }

    /** The input delay at the start; 0 (default) = from the round trip time of the links */
    UInt32 GetInputDelayTurns( void ) const { return m_inputDelayTurns; }
    void SetInputDelayTurns( UInt32 value ) { m_inputDelayTurns = value; }

    /** Default 1 */
    UInt32 GetMinInputDelayTurns( void ) const { return m_minInputDelayTurns; }
    void SetMinInputDelayTurns( UInt32 value ) { m_minInputDelayTurns = value; }

    /** Default 60 */
    UInt32 GetMaxInputDelayTurns( void ) const { return m_maxInputDelayTurns; }
    void SetMaxInputDelayTurns( UInt32 value ) { m_maxInputDelayTurns = value; }

    /** Default true */
    bool AdaptsInputDelay( void ) const { return m_adaptInputDelay; }
    void SetAdaptsInputDelay( bool value ) { m_adaptInputDelay = value; }

    /** Default 2000 */
    UInt32 GetAdaptWindowMs( void ) const { return m_adaptWindowMs; }
    void SetAdaptWindowMs( UInt32 value ) { m_adaptWindowMs = value; }

    /** Default 10; 0 = no hashes */
    UInt32 GetHashIntervalTurns( void ) const { return m_hashIntervalTurns; }
    void SetHashIntervalTurns( UInt32 value ) { m_hashIntervalTurns = value; }

    /** The run ends when the states differ, default true */
    bool EndsOnDesync( void ) const { return m_endOnDesync; }
    void SetEndsOnDesync( bool value ) { m_endOnDesync = value; }

    /** A wait this long is told, default 1000; a host nothing is heard from after twice that */
    UInt32 GetStallEventMs( void ) const { return m_stallEventMs; }
    void SetStallEventMs( UInt32 value ) { m_stallEventMs = value; }

    /** A member waited for this long is dropped without a vote, default 30000; 0 = never */
    UInt32 GetDropAfterMs( void ) const { return m_dropAfterMs; }
    void SetDropAfterMs( UInt32 value ) { m_dropAfterMs = value; }

    /** Host: when dropAfterMs is over and no other member of the run is heard from at all, it drops them and goes on alone.
     *  Default false: the run ends with DRN_LOCKSTEP_END_CUT_OFF, since the host cannot tell whether they are gone or it is
     *  cut off itself. Vote() and DropMember() are not affected
     */
    bool ContinuesAlone( void ) const { return m_continueAlone; }
    void SetContinuesAlone( bool value ) { m_continueAlone = value; }

    /** At least this long between two states for one member, default 5000 */
    UInt32 GetRejoinIntervalMs( void ) const { return m_rejoinIntervalMs; }
    void SetRejoinIntervalMs( UInt32 value ) { m_rejoinIntervalMs = value; }

    /** Per member, default 64 */
    UInt32 GetMaxCommandsPerTurn( void ) const { return m_maxCommandsPerTurn; }
    void SetMaxCommandsPerTurn( UInt32 value ) { m_maxCommandsPerTurn = value; }

    /** Default 1024 */
    UInt32 GetMaxCommandBytes( void ) const { return m_maxCommandBytes; }
    void SetMaxCommandBytes( UInt32 value ) { m_maxCommandBytes = value; }

    /** All commands of a member in one turn, encoded, default 8192 */
    UInt32 GetMaxInputBytes( void ) const { return m_maxInputBytes; }
    void SetMaxInputBytes( UInt32 value ) { m_maxInputBytes = value; }

    /** Default 65536 */
    UInt32 GetMaxRunDataBytes( void ) const { return m_maxRunDataBytes; }
    void SetMaxRunDataBytes( UInt32 value ) { m_maxRunDataBytes = value; }

    /** Default 64 MB */
    UInt32 GetMaxStateBytes( void ) const { return m_maxStateBytes; }
    void SetMaxStateBytes( UInt32 value ) { m_maxStateBytes = value; }

    /** Default 32 MB */
    UInt32 GetMaxLogBytes( void ) const { return m_maxLogBytes; }
    void SetMaxLogBytes( UInt32 value ) { m_maxLogBytes = value; }

    /** Joining again: turns kept while the state is on its way, default 36000 */
    UInt32 GetMaxCatchUpTurns( void ) const { return m_maxCatchUpTurns; }
    void SetMaxCatchUpTurns( UInt32 value ) { m_maxCatchUpTurns = value; }

    /** Most turns executed in one Update(), default 16 */
    UInt32 GetCatchUpTurnsPerUpdate( void ) const { return m_catchUpTurnsPerUpdate; }
    void SetCatchUpTurnsPerUpdate( UInt32 value ) { m_catchUpTurnsPerUpdate = value; }

    /** How long the host has to answer, and a state to arrive once started; default 60000 */
    UInt32 GetJoinTimeoutMs( void ) const { return m_joinTimeoutMs; }
    void SetJoinTimeoutMs( UInt32 value ) { m_joinTimeoutMs = value; }

    /** In a session that elects its leader: a member that waits this long and hears neither a turn nor whom the run waits for
     *  suspects the leader (CDRNSession::SuspectLeader()), default 15000; 0 = never
     */
    UInt32 GetLeaderStallMs( void ) const { return m_leaderStallMs; }
    void SetLeaderStallMs( UInt32 value ) { m_leaderStallMs = value; }

    private:

    bool m_enabled;
    bool m_everyMember;
    CORE::CString m_contentId;
    UInt32 m_maxMembers;
    UInt32 m_ticksPerTurn;
    UInt32 m_tickIntervalUs;
    UInt32 m_inputDelayTurns;
    UInt32 m_minInputDelayTurns;
    UInt32 m_maxInputDelayTurns;
    bool m_adaptInputDelay;
    UInt32 m_adaptWindowMs;
    UInt32 m_hashIntervalTurns;
    bool m_endOnDesync;
    UInt32 m_stallEventMs;
    UInt32 m_dropAfterMs;
    bool m_continueAlone;
    UInt32 m_rejoinIntervalMs;
    UInt32 m_maxCommandsPerTurn;
    UInt32 m_maxCommandBytes;
    UInt32 m_maxInputBytes;
    UInt32 m_maxRunDataBytes;
    UInt32 m_maxStateBytes;
    UInt32 m_maxLogBytes;
    UInt32 m_maxCatchUpTurns;
    UInt32 m_catchUpTurnsPerUpdate;
    UInt32 m_joinTimeoutMs;
    UInt32 m_leaderStallMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPSETTINGS_H ? */
