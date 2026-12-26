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

#ifndef GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#define GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H
#include "gucefDRN_CDRNLeaderRankingSettings.h"
#define GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H
#endif /* GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTECHOICE_H
#include "gucefDRN_CDRNMemberVoteChoice.h"
#define GUCEF_DRN_CDRNMEMBERVOTECHOICE_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTECHOICE_H ? */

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
 *  How a session goes on without its leader, a part of CDRNSessionSettings, section "LeaderElection". Off by default.
 *  "of the leader": the values of the others are not used; the roster carries them. "Of who hosts first": the same, and
 *  they stay for as long as the session is there, as what excludes two leaders rests on all counting on the same times
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderElectionSettings : public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;
    static const UInt32 DefaultSuspectAfterMs = 3000;
    static const UInt32 DefaultTakeOverTimeoutMs = 5000;

    /** What the one of two members that is left does */
    enum TTwoMembers
    {
        TWOMEMBERS_ASK = 0      ,   /**< it is asked like more members would be, going on alone is not among the choices */
        TWOMEMBERS_CONTINUE         /**< it goes on alone after askAfterMs */
    };

    bool m_enabled;                           /**< the leader decides for the session */
    bool m_eligible;                          /**< whether this member can become leader */
    bool m_hasMemberVote;                     /**< whether this member has a vote in member votes */
    UInt32 m_suspectAfterMs;                  /**< of who hosts first: nothing from the leader for this long is a suspicion */
    UInt32 m_gatherMs;                        /**< the longest a step of a round waits for the others */
    UInt32 m_voteTimeoutMs;                   /**< ... and for the aggregate and the checks */
    UInt32 m_takeOverTimeoutMs;               /**< of who hosts first: within this time the users of the leadership have to be ready */
    UInt32 m_maxRounds;                       /**< rounds without a result, then the election failed */
    UInt32 m_cooldownMs;                      /**< after a change: no election because of a leader that is heard, and the deposed one is not eligible */
    UInt32 m_askAfterMs;                      /**< a member is missing this long before the members are asked */
    UInt32 m_askAgainMs;                      /**< a vote without a majority comes again after this long */
    UInt32 m_undecidedAfterMs;                /**< without a possible majority for this long undecidedChoice is carried out */
    UInt32 m_measureIntervalMs;               /**< how often the figures go to the others when they changed */
    UInt32 m_maxContributionBytes;            /**< the largest block of a user of the leadership */
    UInt32 m_maxStandbyMembers;               /**< up to this many members all are linked with each other */
    bool m_rebalance;                         /**< hand the leadership over to a better member while the leader is healthy */
    bool m_allowSharedSecretTokens;           /**< of the leader: allow authenticators whose secret every member holds (HMAC tokens): any member can then make tokens */
    CORE::CString m_undecidedChoice;          /**< of the leader: the name of a choice that ends the session; empty = wait without end */
    TTwoMembers m_twoMembers;                 /**< of the leader */
    TDRNMemberVoteChoiceVector m_missingChoices;  /**< of the leader: what the members are asked about missing ones; default "wait", "drop", "end" */
    CDRNLeaderRankingSettings m_ranking;      /**< of the leader */

    CDRNLeaderElectionSettings( void );
    CDRNLeaderElectionSettings( const CDRNLeaderElectionSettings& src );
    virtual ~CDRNLeaderElectionSettings();
    CDRNLeaderElectionSettings& operator=( const CDRNLeaderElectionSettings& src );

    /** Whether the values go together; whyNot receives what does not */
    bool IsValid( CORE::CString* whyNot = GUCEF_NULL ) const;

    /** Whether these two are within what IsValid() allows */
    static bool AreTimesValid( UInt32 suspectAfterMs, UInt32 takeOverTimeoutMs, CORE::CString* whyNot = GUCEF_NULL );

    /**
     *  How old the newest packet that a follower says it has may be, for the leader to count the follower. Every packet of
     *  the follower says it, so without anything else to send that is at most two echo intervals and the round trip old, no
     *  matter how long the follower waits before it acknowledges. Less than GetNewLeaderWaitMs() for any two times
     */
    static UInt64 GetFollowerWayLimitMs( UInt32 suspectAfterMs, UInt32 echoIntervalMs );

    /** How long a new leader waits after it had enough answers: a leader that is cut off finds out and stops within it */
    static UInt64 GetNewLeaderWaitMs( UInt32 suspectAfterMs, UInt32 echoIntervalMs );

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H ? */
