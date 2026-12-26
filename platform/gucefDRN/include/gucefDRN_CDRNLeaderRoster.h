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

#ifndef GUCEF_DRN_CDRNLEADERROSTER_H
#define GUCEF_DRN_CDRNLEADERROSTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H
#include "gucefDRN_CDRNLeaderRankingSettings.h"
#define GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H
#endif /* GUCEF_DRN_CDRNLEADERRANKINGSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTECHOICE_H
#include "gucefDRN_CDRNMemberVoteChoice.h"
#define GUCEF_DRN_CDRNMEMBERVOTECHOICE_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTECHOICE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERROSTERMEMBER_H
#include "gucefDRN_CDRNLeaderRosterMember.h"
#define GUCEF_DRN_CDRNLEADERROSTERMEMBER_H
#endif /* GUCEF_DRN_CDRNLEADERROSTERMEMBER_H ? */

#ifndef GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H
#include "gucefDRN_CDRNDroppedMemberInfo.h"
#define GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H
#endif /* GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H ? */

#ifndef GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#include "gucefDRN_CDRNLeaderElectionSettings.h"
#define GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#endif /* GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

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
 *  The members of a session with a leader election and what all of them have to agree on, given out by the leader: message
 *  ROSTER. It changes only with the consent of a quorum of the old and of the new version
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderRoster
{
    public:

    UInt32 m_version;                         /**< rises with every change */
    UInt32 m_term;                            /**< of the leadership, 1 for the session as created */
    UInt32 m_leaderPeerId;
    UInt32 m_nextPeerId;                      /**< what the next new member gets */
    UInt32 m_maxMembers;                      /**< CDRNSessionSettings::maxMembers of the session */
    bool m_hasWitness;                        /**< a node outside of the session has a vote in elections */
    bool m_allowRelayOnly;                    /**< CDRNSessionSettings::allowRelayOnlyMembers of the session */
    UInt32 m_suspectAfterMs;                  /**< CDRNLeaderElectionSettings, of who hosted the session first. All count on the same ... */
    UInt32 m_takeOverTimeoutMs;               /**< ... times, so they stay as they are with every leader */
    UInt64 m_progress;                        /**< CIDRNLeadershipUser::GetProgress(), the highest of all users */
    CORE::CString::StringVector m_userNames;  /**< the users of the leadership every member needs, sorted */
    CDRNLeaderRankingSettings m_ranking;
    TDRNMemberVoteChoiceVector m_choices;     /**< CDRNLeaderElectionSettings::missingChoices */
    CORE::CString m_undecidedChoice;
    CDRNLeaderElectionSettings::TTwoMembers m_twoMembers;
    TDRNLeaderRosterMemberVector m_members;   /**< all of the session, also who is missing; in ascending order of peer id */
    TDRNDroppedMemberInfoVector m_dropped;    /**< who may return */

    CDRNLeaderRoster( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );

    /** Takes what the leader decides for the session from its settings */
    void SetSettings( const CDRNLeaderElectionSettings& settings );

    const CDRNLeaderRosterMember* FindMember( UInt32 peerId ) const;
    CDRNLeaderRosterMember* FindMember( UInt32 peerId );

    /** The witness has a vote only when the number of members is even */
    bool IsWitnessCounted( void ) const;

    /** Votes that elect a leader: more than half of the members (the counted witness is one more) */
    UInt32 GetQuorum( void ) const;

    /** Votes a leader has to keep to go on: half of the members, or the quorum when the witness is counted. Itself included */
    UInt32 GetLeaderMinimum( void ) const;

    /** Members with a vote in member votes, and what is more than half of them */
    UInt32 GetVoterCount( void ) const;
    UInt32 GetVoterMajority( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERROSTER_H ? */
