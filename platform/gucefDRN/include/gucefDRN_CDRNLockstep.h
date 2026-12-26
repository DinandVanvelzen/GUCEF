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

#ifndef GUCEF_DRN_CDRNLOCKSTEP_H
#define GUCEF_DRN_CDRNLOCKSTEP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_DRN_CDRNBULKTRANSFER_H
#include "gucefDRN_CDRNBulkTransfer.h"
#define GUCEF_DRN_CDRNBULKTRANSFER_H
#endif /* GUCEF_DRN_CDRNBULKTRANSFER_H ? */

#ifndef GUCEF_DRN_CDRNDATASTREAM_H
#include "gucefDRN_CDRNDataStream.h"
#define GUCEF_DRN_CDRNDATASTREAM_H
#endif /* GUCEF_DRN_CDRNDATASTREAM_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#include "gucefDRN_CIDRNLeadershipUser.h"
#define GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#endif /* GUCEF_DRN_CIDRNLEADERSHIPUSER_H ? */

#ifndef GUCEF_DRN_CIDRNSESSIONCOMPONENT_H
#include "gucefDRN_CIDRNSessionComponent.h"
#define GUCEF_DRN_CIDRNSESSIONCOMPONENT_H
#endif /* GUCEF_DRN_CIDRNSESSIONCOMPONENT_H ? */

#ifndef GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#include "gucefDRN_CIDRNLockstepClient.h"
#define GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#endif /* GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPINBOXITEM_H
#include "gucefDRN_CDRNLockstepInboxItem.h"
#define GUCEF_DRN_CDRNLOCKSTEPINBOXITEM_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPINBOXITEM_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPLOG_H
#include "gucefDRN_CDRNLockstepLog.h"
#define GUCEF_DRN_CDRNLOCKSTEPLOG_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPLOG_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPSENTINPUT_H
#include "gucefDRN_CDRNLockstepSentInput.h"
#define GUCEF_DRN_CDRNLOCKSTEPSENTINPUT_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPSENTINPUT_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H
#include "gucefDRN_CDRNLockstepSequencer.h"
#define GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPSEQUENCER_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPRESUME_H
#include "gucefDRN_CDRNLockstepResume.h"
#define GUCEF_DRN_CDRNLOCKSTEPRESUME_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPRESUME_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPTAKEOVER_H
#include "gucefDRN_CDRNLockstepTakeOver.h"
#define GUCEF_DRN_CDRNLOCKSTEPTAKEOVER_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPTAKEOVER_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H
#include "gucefDRN_CDRNLockstepTurnQueue.h"
#define GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace CORE { class CRateLimiter; }

namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Keeps all members of a session in step: every member simulates the same thing from the same ordered commands.
 *
 *  It is part of every CDRNSession (CDRNSession::GetLockstep()) and does its work in a session whose settings say so
 *  (CDRNSessionSettings::lockstep, enabled), in either topology. The sequencer of the session hosts the run and orders
 *  the commands; it calls Start() when the members are there (MemberAcceptedEvent, GetPeersOutside()). Commands go into
 *  turns of ticks; every member executes turn after turn with a CIDRNLockstepClient. IssueCommand() is the only way to
 *  act, on the host as on any other member: the command comes back in a turn, some turns later.
 *
 *  Update() does all the work: call it once per frame or oftener, on the thread of the application pulse generator of
 *  the node, where all other methods are called too. The events come from within Update(). The client has to stay until
 *  Close(). A session can have one run after the other: Close() on every member, then Open() again.
 *
 *  A member whose program or link broke down, or which was dropped, takes its place again with Open() and the token
 *  GetRejoinToken() told earlier: over a new session, the same session object joined again, or the session it is in.
 *
 *  In a session that elects its leader (CDRNLeaderElectionSettings::enabled) the run goes on when another member becomes
 *  the leader: IsHost() tells who hosts it now. Nothing happens to the simulation then: every member has the same turns.
 *  A member that was too far off to go on joins again by itself and gets the state of the new host: BeginLockstepRun(),
 *  LoadLockstepState() and StartedEvent come again. Whether a member that is missing is waited for is up to the session
 *  there (CDRNSession::OpenMemberVote()): Vote(), DropMember() and dropAfterMs count for members that are heard.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstep : public CORE::CObservingNotifier ,
                                          public CIDRNSessionComponent     ,
                                          public CIDRNLeadershipUser
{
    public:

    static const CORE::CEvent MemberAcceptedEvent;      /**< CORE::TCloneableUInt32, the member id; host, before the start */
    static const CORE::CEvent MemberRemovedEvent;       /**< CORE::TCloneableUInt32, the member id; host, before the start */
    static const CORE::CEvent StartedEvent;             /**< the run has started; for a member that joined again: its state is loaded */
    static const CORE::CEvent StalledEvent;             /**< CDRNLockstepStallEventData: the run waits for members, Vote() to go on without them */
    static const CORE::CEvent ResumedEvent;             /**< the wait told with StalledEvent is over */
    static const CORE::CEvent MemberDroppedEvent;       /**< CORE::TCloneableUInt32: from this turn on without the member */
    static const CORE::CEvent MemberAddedEvent;         /**< CORE::TCloneableUInt32: the member is back in the run */
    static const CORE::CEvent InputDelayChangedEvent;   /**< CORE::TCloneableUInt32: the new input delay in turns */
    static const CORE::CEvent DesyncEvent;              /**< CDRNLockstepDesyncEventData: the states differ. The first difference only. */
    static const CORE::CEvent MemberLogEvent;           /**< CORE::TCloneableUInt32: after a desync the log of that member is there, GetMemberLog() */
    static const CORE::CEvent EndedEvent;               /**< CORE::TCloneableUInt32: TDRNLockstepEndReason */

    static void RegisterEvents( void );

    enum ELockstepState
    {
        LOCKSTEPSTATE_CLOSED    = 0 ,   /**< before Open() */
        LOCKSTEPSTATE_OPENING   = 1 ,   /**< waiting for the DRN session, the host or its answer */
        LOCKSTEPSTATE_READY     = 2 ,   /**< part of the run (host: open for members), which has not started */
        LOCKSTEPSTATE_LOADING   = 3 ,   /**< joining again: waiting for the state */
        LOCKSTEPSTATE_RUNNING   = 4 ,
        LOCKSTEPSTATE_ENDED     = 5
    };
    typedef enum ELockstepState TLockstepState;

    typedef CDRNLockstepRunInfo::TMemberInfoVector   TMemberInfoVector;

    typedef GUCEF::vector< UInt32 >                  TPeerIdVector;

    /**
     *  Opens the run (on the sequencer of the session) or asks to be part of it (on every other member), with the
     *  lockstep settings of the session. The session is hosting or joining, or has joined.
     *
     *  @param client       the simulation, which stays until Close()
     *  @param name         the name of this member for the others
     *  @param rejoinToken  to take a place in a started run again: what GetRejoinToken() gave earlier
     */
    bool Open( CIDRNLockstepClient& client, const CORE::CString& name, const CORE::CDynamicBuffer* rejoinToken = GUCEF_NULL );

    /** The same with settings for this run in place of those of the session */
    bool Open( CIDRNLockstepClient& client, const CDRNLockstepSettings& settings, const CORE::CString& name, const CORE::CDynamicBuffer* rejoinToken = GUCEF_NULL );

    /**
     *  Leaves (on the host: ends) the run if it has not ended, and lets go of the client. The logs, the end reason and
     *  the rejoin token stay until the next Open(). Not from within Update(), such as in an event or a call of the
     *  client: false. CDRNSession::Host() and Join() close it too.
     */
    bool Close( void );

    /**
     *  Host: starts the run with the members there are. The data goes to CIDRNLockstepClient::BeginLockstepRun() of everyone.
     *  With CDRNLockstepSettings::everyMember it is false as long as GetPeersOutside() names one.
     */
    bool Start( const CORE::CDynamicBuffer& runData );

    /** Host: the peer ids of the members of the session that are not part of the run, in ascending order */
    void GetPeersOutside( TPeerIdVector& peerIds ) const;

    /** Does everything that is due: receives, executes ticks, sends */
    void Update( void );

    /**
     *  A command of this member, for the next input that is sent; more than fit there wait for the one after it.
     *  False when this member is not in a started run, or the command is empty, too large, or too many wait.
     */
    bool IssueCommand( const void* data, UInt32 size );

    /** During a stall: to go on without a member the run waits for, or (goOn false) to take that back. False for a member the
     *  session misses, when it elects its leader
     */
    bool Vote( UInt32 memberId, bool goOn );

    /** Host: goes on without the member. It can join again, as after a vote. False as for Vote() */
    bool DropMember( UInt32 memberId );

    /** Leaves the run, the others go on. On the host the same as End(): in a session that elects its leader a host leaves
     *  the run to the others with CDRNSession::HandOverLeadership() before this
     */
    void Leave( void );

    /** Host: ends the run for everyone */
    void End( void );

    TLockstepState GetState( void ) const;
    TDRNLockstepEndReason GetEndReason( void ) const;

    /** What went wrong, for the log of the application and its developer */
    const CORE::CString& GetEndText( void ) const;

    bool IsHost( void ) const;

    /** 0 before the host accepted this member */
    UInt32 GetMemberId( void ) const;

    /** The member that hosts the run */
    UInt32 GetHostMemberId( void ) const;

    /** The proof to be this member, for Open() when it joins again. A secret: whoever has it can take the place of this member. */
    const CORE::CDynamicBuffer& GetRejoinToken( void ) const;

    /** The settings that hold for the run */
    const CDRNLockstepSettings& GetSettings( void ) const;

    /** The members with what is known of them now */
    void GetMembers( TMemberInfoVector& members ) const;

    /** The turn that is executed next, or of which ticks are left */
    UInt32 GetTurn( void ) const;

    /** Sealed turns that wait to be executed */
    UInt32 GetReadyTurnCount( void ) const;

    UInt32 GetInputDelay( void ) const;

    /** Whether the run waits, as StalledEvent told */
    bool IsStalled( void ) const;

    const CDRNLockstepStallInfo& GetStallInfo( void ) const;

    /** Whether this member told the session that it suspects the leader, see CDRNLockstepSettings::GetLeaderStallMs() */
    bool IsLeaderSuspected( void ) const;

    /** Time this member spent waiting for turns since the start, short waits that are not told included */
    UInt64 GetWaitedUs( void ) const;

    /** How far the time is into the current tick, 0 to 1, to draw between two ticks */
    Float32 GetTickFraction( void ) const;

    /** The log of this member so far */
    const CDRNLockstepLog& GetLog( void ) const;

    /** After a desync: the log of a member, this one included, NULL while it is not there */
    const CDRNLockstepLog* GetMemberLog( UInt32 memberId ) const;

    virtual UInt8 GetMessageClass( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnSessionMessage( CDRNSession& session, CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnSessionTick( CDRNSession& session, UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnMemberLeft( CDRNSession& session, UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;

    // the leadership of the session (user "drn.lockstep")

    virtual CORE::CString GetLeadershipUserName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnLeadershipSuspended( CDRNSession& session ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteContribution( CDRNSession& session, CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnLeadershipTaken( CDRNSession& session, const TDRNContributionVector& contributions ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReadyToLead( const CDRNSession& session ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteResume( CDRNSession& session, CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnLeadershipResumed( CDRNSession& session, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberMissing( CDRNSession& session, UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberBack( CDRNSession& session, UInt32 oldPeerId, UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberDropped( CDRNSession& session, const CDRNDroppedMemberInfo& info ) GUCEF_VIRTUAL_OVERRIDE;

    /** The next turn */
    virtual UInt64 GetProgress( const CDRNSession& session ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CDRNSession;

    typedef GUCEF::vector< CDRNLockstepInboxItem > TInboxVector;
    typedef GUCEF::vector< CORE::CDynamicBuffer > TBufferVector;
    typedef GUCEF::vector< CDRNBulkTransfer* > TTransferVector;
    typedef GUCEF::vector< CDRNLockstepLog* > TLogVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::map< UInt32, CORE::CRateLimiter* > TLimiterMap;
    typedef GUCEF::map< UInt32, UInt64 > TPeerTimeMap;
    typedef GUCEF::map< UInt32, UInt32 > TPeerReasonMap;

    explicit CDRNLockstep( CDRNSession& session );
    virtual ~CDRNLockstep();
    CDRNLockstep( const CDRNLockstep& src );
    CDRNLockstep& operator=( const CDRNLockstep& src );

    // the DRN side
    void ProcessInbox( void );
    void OnMessage( UInt32 peerId, UInt32 opcode, const CORE::CDynamicBuffer& message );
    bool SendMessage( UInt32 peerId, UInt32 opcode, UInt32 size );
    bool IsSessionClosed( void ) const;
    void StopTakingMessages( void );
    void ClearLimiters( void );
    void ResetRun( void );
    void OnPeerLeft( UInt32 peerId, UInt32 reason );
    void OnPeerDropped( UInt32 peerId, TDRNLockstepDropReason reason );
    void OnTransferOffered( UInt32 peerId, UInt32 transferId );
    CDRNDataStream* FindOwnStream( const CORE::CString& name ) const;
    CDRNDataStream* CreateOwnStream( const CORE::CString& name, bool isTurnStream );
    void DestroyOwnStream( const CORE::CString& name );
    bool AppendToStream( const CORE::CString& name, const CORE::CDynamicBuffer& entry, UInt32 size );
    bool CanAppendToStream( const CORE::CString& name ) const;
    void ClosePeer( UInt32 peerId, const CORE::CString& why );
    void ProcessTransfers( void );
    void ReleaseTransfer( CDRNBulkTransfer*& transfer );
    void CloseSessionObjects( void );
    void EndWithSession( void );

    // a change of host
    bool IsPaused( void ) const;
    static CORE::CString NameInTerm( const CORE::CString& name, UInt32 term );
    /** Takes the stream names of the run a peer hosts: those of the last term there is a stream of turns for */
    void TakeStreamNamesOf( UInt32 hostPeerId );
    void SetStreamNames( const CORE::CString& turnStreamName, const CORE::CString& inputStreamName );
    void AskForTurns( void );
    void AnswerWithTurns( CDRNPeerLink& link, const CDRNLinkMessage& message );
    void GoOnWithNewHost( UInt64 now );
    void GoOnAsMember( const CDRNLockstepResume& resume, const CDRNLockstepMemberInfo& self, UInt64 now );
    void GoOnAsHost( const CDRNLockstepResume& resume );
    void SendAgain( const CDRNLockstepResume& resume );
    void TellLeft( const CDRNLockstepResume& resume );
    void JoinAgain( const CORE::CString& why );
    bool ReadStart( CDRNWireReader& reader, CDRNLockstepRunInfo& runInfo, UInt32& term, bool& everyMember ) const;
    void WriteRunExtras( CDRNWireWriter& writer, UInt32 term ) const;
    static bool ReadRunExtras( CDRNWireReader& reader, CDRNLockstepRunInfo& runInfo, UInt32& term, bool& everyMember );
    bool IsPeerMissing( UInt32 peerId ) const;
    bool IsAbsent( UInt32 memberId, UInt64 now ) const;

    // host
    void OnHello( UInt32 peerId, CDRNWireReader& reader );
    void Refuse( UInt32 peerId, TDRNLockstepRefusal code, const CORE::CString& text );
    bool SendWelcome( const CDRNLockstepSequencerMember& member );
    void RejoinMember( CDRNLockstepSequencerMember& member, UInt32 peerId, CDRNDataStream& inputStream );
    void ServeStates( void );
    bool OfferState( CDRNLockstepSequencerMember& member );
    void ReadInputs( void );
    bool OnInputEntry( UInt32 memberId, const CORE::CDynamicBuffer& entry, CORE::CString& whyNot );
    void OnMemberClosed( UInt32 memberId );
    void CheckPeersOutside( UInt64 now );
    void ShutMember( UInt32 memberId, const CORE::CString& why );
    bool SealTurns( void );
    void CheckStall( UInt64 now );
    bool IsCutOff( UInt64 now ) const;
    void CheckDesync( void );
    UInt32 DeriveInputDelay( void ) const;

    // member
    void SayHello( void );
    void OnWelcome( CDRNWireReader& reader );
    void OnRefused( CDRNWireReader& reader );
    void ReadTurns( void );
    bool TakeEntries( void );
    void NoteEntry( const CORE::CDynamicBuffer& entry );
    bool OnTurnEntry( const CORE::CDynamicBuffer& entry );
    void OnStart( CDRNWireReader& reader );
    void LoadState( const CORE::CDynamicBuffer& blob );
    void SendProgress( void );
    bool SendEntry( const CORE::CDynamicBuffer& entry, UInt32 size );
    bool FlushOutbox( void );

    // both
    void BeginRunning( void );
    bool ExecuteTurns( UInt64 now );
    void BeginTurn( const CDRNLockstepTurn& turn, UInt64 now );
    void FinishTurn( UInt64 now );
    void SendInputs( void );
    void TakeRosterChanges( const CDRNLockstepTurn& turn );
    void OnTurnArrived( void );
    void CheckSilence( UInt64 now );
    void CheckLeader( UInt64 now );
    bool SendHash( UInt32 round, UInt64 hash );
    bool SendInput( UInt32 turn, const CORE::CDynamicBuffer& body, UInt32 size );
    void SetStall( const CDRNLockstepStallInfo& info );
    void ReportDesync( const CDRNLockstepDesyncInfo& desync );
    void OfferLogs( void );
    void EndWith( TDRNLockstepEndReason reason, const CORE::CString& text );
    void NotifyUInt32( const CORE::CEvent& eventId, UInt32 value );

    CDRNSession* m_session;             /**< the one it is part of */
    CIDRNLockstepClient* m_client;      /**< NULL while closed */
    bool m_busy;                        /**< in Update() or Close() */
    CDRNLockstepSettings m_ownSettings; /**< as given to Open() */
    CDRNLockstepRunInfo m_runInfo;      /**< with the settings of the host; the roster is kept up to date */
    TLockstepState m_state;
    TDRNLockstepEndReason m_endReason;
    CORE::CString m_endText;
    bool m_isHost;
    CORE::CString m_name;
    UInt32 m_memberId;
    CORE::CDynamicBuffer m_token;
    UInt64 m_deadline;                  /**< an answer or state has to be there by then, 0 = no wait for one */
    UInt32 m_helloItemId;               /**< the item id of the turn stream of the run: of the host's own, or of the one the hello was for */
    UInt32 m_hostMemberId;
    UInt32 m_localPeerId;               /**< member: the peer it said hello as */
    CDRNLockstepSequencer m_sequencer;  /**< host */
    TPeerTimeMap m_outsideSince;        /**< host: since when a peer is not part of the started run */
    UInt64 m_nextOutsideCheck;

    // under the lock of the node
    bool m_takesMessages;
    TInboxVector m_inbox;
    TInboxVector m_drainInbox;          /**< reused swap target for ProcessInbox() */
    TLimiterMap m_limiters;             /**< rate of the lockstep messages per peer */
    bool m_elects;                      /**< the session elects its leader */
    bool m_takesTurns;                  /**< member: the host accepted it, what the turn stream brings is for it */
    CDRNDataStream* m_turnStream;       /**< member: the stream of the host, NULL while it is not there */
    CORE::CString m_turnStreamName;     /**< other names with every host */
    CORE::CString m_inputStreamName;
    TBufferVector m_arrived;            /**< entries of the turn stream for the next Update(), the buffers are kept */
    UInt32 m_arrivedCount;
    CDRNLockstepHistory m_history;
    bool m_suspended;                   /**< the session has no leader: nothing is sealed, and what the old host sends does not count */
    CDRNLockstepTakeOver m_takeOver;    /**< this member is to be the host */
    UInt64 m_askedSince;                /**< since when it waits for turns of another member, 0 when it does not */
    CORE::CString m_nextTurnStreamName; /**< of the stream made for the members, until this one goes on as the host too */
    bool m_resumePending;               /**< there is a new host, Update() goes on with it */
    bool m_resumeIsValid;
    CDRNLockstepResume m_resume;
    TPeerTimeMap m_missingPeers;        /**< the peers the session told it misses, with when */
    TPeerReasonMap m_goneMembers;       /**< TDRNLockstepDropReason per peer that is no member of the session any more: a new host drops them */

    // turns
    CDRNLockstepTurnQueue m_turns;
    UInt32 m_nextReceive;               /**< the turn that comes next from the host */
    UInt32 m_turn;                      /**< the turn that is executed next, or is being executed */
    UInt32 m_tick;                      /**< the next tick of that turn */
    UInt32 m_inputDelay;
    UInt64 m_tickDue;
    bool m_waiting;                     /**< a turn is due and not there */
    UInt64 m_waitingSince;
    bool m_waitWasTold;                 /**< that wait became a stall */
    UInt64 m_waitedUs;
    UInt64 m_turnWaitedUs;              /**< host: the wait before the current turn */
    UInt32 m_turnSpare;                 /**< host: the sealed turns beyond the current one when it began */
    bool m_catchingUp;                  /**< joined again: executes without regard to the time until no turn is left */
    UInt64 m_windowStart;
    UInt32 m_windowMinSpare;
    bool m_windowWaited;

    // input
    UInt32 m_epoch;
    bool m_hasInput;                    /**< this member's input is part of the turns from m_inputFrom on */
    UInt32 m_inputFrom;
    UInt32 m_nextInput;                 /**< the turn the next input is for */
    bool m_joinedAgain;                 /**< and no input of it was needed yet */
    UInt32 m_toldProgress;
    UInt32 m_votesSent;                 /**< since the last turn arrived */
    UInt64 m_queuedBytes;               /**< bytes of the commands of the turns that wait */
    CDRNLockstepSentInput m_sent;
    UInt32 m_hashFrom;                  /**< the first round of hashes this host gets */
    UInt32 m_resumedTurn;               /**< the first turn of a host this member went on with, 0 before a change */
    UInt64 m_hostWordTime;              /**< when the host said something */
    bool m_leaderSuspected;             /**< since then */
    CORE::CDynamicBuffer m_commands;    /**< commands not sent yet, one after the other */
    TUInt32Vector m_commandSizes;
    TBufferVector m_outbox;             /**< entries the input stream did not take yet */

    CDRNLockstepStallInfo m_stall;
    bool m_stalled;
    UInt64 m_blockedSince;              /**< host: the turn stream takes nothing, 0 when it does */
    bool m_blockersClosed;
    UInt64 m_stallToldAt;               /**< host: when it said last whom the run waits for */
    TPeerTimeMap m_lastAbsent;          /**< host: when a member the run waits for was missing last, by member id */

    // desync and transfers
    bool m_desyncKnown;
    bool m_desyncToSend;
    CDRNLockstepDesyncInfo m_desync;
    CDRNLockstepLog m_log;
    TLogVector m_memberLogs;            /**< by member id - 1 */
    TTransferVector m_outgoing;
    TTransferVector m_offeredLogs;      /**< offers that came before the difference was known */
    TTransferVector m_incomingLogs;
    TUInt32Vector m_logSenders;         /**< members whose log is or was on its way */
    CDRNBulkTransfer* m_stateTransfer;

    CORE::CDynamicBuffer m_txBuffer;
    CORE::CDynamicBuffer m_rxBuffer;
    TBufferVector m_entries;            /**< taken from m_arrived, the buffers are kept */
    CORE::CDynamicBuffer m_commandBuffer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEP_H ? */
