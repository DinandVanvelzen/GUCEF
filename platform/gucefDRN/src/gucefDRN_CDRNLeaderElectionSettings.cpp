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

#include "gucefDRN_CDRNLeaderElectionSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The least time by which a leader finds out later than the members that they do not hear each other */
static const UInt64 SilenceMarginMs = 500;

/** What the way to a follower gets more than suspectAfterMs at least, and what a new leader waits longer than that */
static const UInt64 WayMarginMs = 250;

/** The round trip and the pauses of the nodes that do not count against a follower that has nothing to send */
static const UInt64 WayRoundTripMs = 500;

const CORE::CString CDRNLeaderElectionSettings::ClassTypeName = "GUCEF::DRN::CDRNLeaderElectionSettings";

/*-------------------------------------------------------------------------*/

static bool
IsWithin( UInt32 value, UInt32 low, UInt32 high, const char* name, CORE::CString* whyNot )
{GUCEF_TRACE;

    if ( value >= low && value <= high )
        return true;
    if ( GUCEF_NULL != whyNot )
        *whyNot = CORE::CString( name ) + " is " + CORE::ToString( value ) + ", not within " + CORE::ToString( low ) + " to " + CORE::ToString( high );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLeaderElectionSettings::CDRNLeaderElectionSettings( void )
    : CORE::CIConfigurable()
    , m_enabled( false )
    , m_eligible( true )
    , m_hasMemberVote( true )
    , m_suspectAfterMs( DefaultSuspectAfterMs )
    , m_gatherMs( 1000 )
    , m_voteTimeoutMs( 1000 )
    , m_takeOverTimeoutMs( DefaultTakeOverTimeoutMs )
    , m_maxRounds( 5 )
    , m_cooldownMs( 60000 )
    , m_askAfterMs( 20000 )
    , m_askAgainMs( 30000 )
    , m_undecidedAfterMs( 300000 )
    , m_measureIntervalMs( 2000 )
    , m_maxContributionBytes( 65536 )
    , m_maxStandbyMembers( 16 )
    , m_rebalance( false )
    , m_allowSharedSecretTokens( false )
    , m_undecidedChoice()
    , m_twoMembers( TWOMEMBERS_ASK )
    , m_missingChoices()
    , m_ranking()
{GUCEF_TRACE;

    m_missingChoices.push_back( CDRNMemberVoteChoice( "wait", CDRNMemberVoteChoice::EFFECT_NONE ) );
    m_missingChoices.push_back( CDRNMemberVoteChoice( "drop", CDRNMemberVoteChoice::EFFECT_DROP_MISSING ) );
    m_missingChoices.push_back( CDRNMemberVoteChoice( "end", CDRNMemberVoteChoice::EFFECT_END_SESSION ) );
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElectionSettings::CDRNLeaderElectionSettings( const CDRNLeaderElectionSettings& src )
    : CORE::CITypeNamed( src )
    , CORE::CIConfigurable( src )
    , m_enabled( src.m_enabled )
    , m_eligible( src.m_eligible )
    , m_hasMemberVote( src.m_hasMemberVote )
    , m_suspectAfterMs( src.m_suspectAfterMs )
    , m_gatherMs( src.m_gatherMs )
    , m_voteTimeoutMs( src.m_voteTimeoutMs )
    , m_takeOverTimeoutMs( src.m_takeOverTimeoutMs )
    , m_maxRounds( src.m_maxRounds )
    , m_cooldownMs( src.m_cooldownMs )
    , m_askAfterMs( src.m_askAfterMs )
    , m_askAgainMs( src.m_askAgainMs )
    , m_undecidedAfterMs( src.m_undecidedAfterMs )
    , m_measureIntervalMs( src.m_measureIntervalMs )
    , m_maxContributionBytes( src.m_maxContributionBytes )
    , m_maxStandbyMembers( src.m_maxStandbyMembers )
    , m_rebalance( src.m_rebalance )
    , m_allowSharedSecretTokens( src.m_allowSharedSecretTokens )
    , m_undecidedChoice( src.m_undecidedChoice )
    , m_twoMembers( src.m_twoMembers )
    , m_missingChoices( src.m_missingChoices )
    , m_ranking( src.m_ranking )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeaderElectionSettings::~CDRNLeaderElectionSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeaderElectionSettings&
CDRNLeaderElectionSettings::operator=( const CDRNLeaderElectionSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIConfigurable::operator=( src );
        m_enabled = src.m_enabled;
        m_eligible = src.m_eligible;
        m_hasMemberVote = src.m_hasMemberVote;
        m_suspectAfterMs = src.m_suspectAfterMs;
        m_gatherMs = src.m_gatherMs;
        m_voteTimeoutMs = src.m_voteTimeoutMs;
        m_takeOverTimeoutMs = src.m_takeOverTimeoutMs;
        m_maxRounds = src.m_maxRounds;
        m_cooldownMs = src.m_cooldownMs;
        m_askAfterMs = src.m_askAfterMs;
        m_askAgainMs = src.m_askAgainMs;
        m_undecidedAfterMs = src.m_undecidedAfterMs;
        m_measureIntervalMs = src.m_measureIntervalMs;
        m_maxContributionBytes = src.m_maxContributionBytes;
        m_maxStandbyMembers = src.m_maxStandbyMembers;
        m_rebalance = src.m_rebalance;
        m_allowSharedSecretTokens = src.m_allowSharedSecretTokens;
        m_undecidedChoice = src.m_undecidedChoice;
        m_twoMembers = src.m_twoMembers;
        m_missingChoices = src.m_missingChoices;
        m_ranking = src.m_ranking;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElectionSettings::AreTimesValid( UInt32 suspectAfterMs, UInt32 takeOverTimeoutMs, CORE::CString* whyNot )
{GUCEF_TRACE;

    return IsWithin( suspectAfterMs, 100, 3600000, "suspectAfterMs", whyNot ) && IsWithin( takeOverTimeoutMs, 10, 600000, "takeOverTimeoutMs", whyNot );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLeaderElectionSettings::GetFollowerWayLimitMs( UInt32 suspectAfterMs, UInt32 echoIntervalMs )
{GUCEF_TRACE;

    const UInt64 echoMs = echoIntervalMs;
    const UInt64 silentMs = suspectAfterMs + ( echoMs * 3 / 2 > WayMarginMs ? echoMs * 3 / 2 : WayMarginMs );
    const UInt64 idleMs = 2 * echoMs + WayRoundTripMs;
    return silentMs > idleMs ? silentMs : idleMs;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLeaderElectionSettings::GetNewLeaderWaitMs( UInt32 suspectAfterMs, UInt32 echoIntervalMs )
{GUCEF_TRACE;

    const UInt64 echoesMs = 2 * (UInt64) echoIntervalMs;
    const UInt64 silentMs = suspectAfterMs + ( echoesMs > SilenceMarginMs ? echoesMs : SilenceMarginMs );
    const UInt64 idleMs = echoesMs + WayRoundTripMs + WayMarginMs;
    return silentMs > idleMs ? silentMs : idleMs;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElectionSettings::IsValid( CORE::CString* whyNot ) const
{GUCEF_TRACE;

    if ( !m_ranking.IsValid( whyNot ) ||
         !AreTimesValid( m_suspectAfterMs, m_takeOverTimeoutMs, whyNot ) || !IsWithin( m_gatherMs, 10, 60000, "gatherMs", whyNot ) ||
         !IsWithin( m_voteTimeoutMs, 10, 60000, "voteTimeoutMs", whyNot ) ||
         !IsWithin( m_maxRounds, 1, 1000, "maxRounds", whyNot ) || !IsWithin( m_measureIntervalMs, 100, 600000, "measureIntervalMs", whyNot ) ||
         !IsWithin( m_askAfterMs, 1, 0x7FFFFFFF, "askAfterMs", whyNot ) || !IsWithin( m_askAgainMs, 1, 0x7FFFFFFF, "askAgainMs", whyNot ) ||
         !IsWithin( m_undecidedAfterMs, 1, 0x7FFFFFFF, "undecidedAfterMs", whyNot ) ||
         !IsWithin( m_maxContributionBytes, 1, DRN_MAX_CONTRIBUTION_BYTES, "maxContributionBytes", whyNot ) ||
         !IsWithin( m_maxStandbyMembers, 2, DRN_MAX_ROSTER_MEMBERS, "maxStandbyMembers", whyNot ) ||
         !IsWithin( (UInt32) m_missingChoices.size(), 1, DRN_MAX_VOTE_CHOICES, "the number of choices", whyNot ) )
        return false;
    bool isUndecidedKnown = m_undecidedChoice.IsNULLOrEmpty();
    for ( UInt32 i=0; i<m_missingChoices.size(); ++i )
    {
        const CDRNMemberVoteChoice& choice = m_missingChoices[ i ];
        bool isGood = !choice.m_name.IsNULLOrEmpty() && choice.m_name.ByteSize() <= DRN_MAX_LEADERSHIP_NAME + 1;
        for ( UInt32 n=0; n<i && isGood; ++n )
            isGood = m_missingChoices[ n ].m_name != choice.m_name;
        if ( !isGood )
        {
            if ( GUCEF_NULL != whyNot )
                *whyNot = "the name of a choice is empty, too long or there twice: \"" + choice.m_name + "\"";
            return false;
        }
        if ( choice.m_name == m_undecidedChoice )
            isUndecidedKnown = CDRNMemberVoteChoice::EFFECT_END_SESSION == choice.m_effect;
    }
    if ( !isUndecidedKnown && GUCEF_NULL != whyNot )
        *whyNot = "undecidedChoice \"" + m_undecidedChoice + "\" is not a choice that ends the session";
    return isUndecidedKnown;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElectionSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "enabled", m_enabled ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "eligible", m_eligible ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "hasMemberVote", m_hasMemberVote ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "suspectAfterMs", m_suspectAfterMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "gatherMs", m_gatherMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "voteTimeoutMs", m_voteTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "takeOverTimeoutMs", m_takeOverTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxRounds", m_maxRounds ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "cooldownMs", m_cooldownMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "askAfterMs", m_askAfterMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "askAgainMs", m_askAgainMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "undecidedAfterMs", m_undecidedAfterMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "measureIntervalMs", m_measureIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxContributionBytes", m_maxContributionBytes ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxStandbyMembers", m_maxStandbyMembers ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "rebalance", m_rebalance ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "allowSharedSecretTokens", m_allowSharedSecretTokens ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "undecidedChoice", m_undecidedChoice ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "twoMembers", CORE::CString( TWOMEMBERS_CONTINUE == m_twoMembers ? "continue" : "ask" ) ) && totalSuccess;
    CORE::CDataNode* choicesNode = cfg.FindOrAddChild( "MissingChoices" );
    if ( GUCEF_NULL == choicesNode )
        return false;
    choicesNode->DelSubTree();
    for ( UInt32 i=0; i<m_missingChoices.size(); ++i )
    {
        CORE::CDataNode* node = choicesNode->AddChild( "Choice" );
        totalSuccess = GUCEF_NULL != node && node->SetAttribute( "name", m_missingChoices[ i ].m_name ) &&
                       node->SetAttribute( "effect", CORE::CString( CDRNMemberVoteChoice::EffectToString( m_missingChoices[ i ].m_effect ) ) ) && totalSuccess;
    }
    CORE::CDataNode* rankingNode = cfg.FindOrAddChild( "Ranking" );
    totalSuccess = GUCEF_NULL != rankingNode && m_ranking.SaveConfig( *rankingNode ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElectionSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_enabled = cfg.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( m_enabled, true );
    m_eligible = cfg.GetAttributeValueOrChildValueByName( "eligible" ).AsBool( m_eligible, true );
    m_hasMemberVote = cfg.GetAttributeValueOrChildValueByName( "hasMemberVote" ).AsBool( m_hasMemberVote, true );
    m_suspectAfterMs = cfg.GetAttributeValueOrChildValueByName( "suspectAfterMs" ).AsUInt32( m_suspectAfterMs, true );
    m_gatherMs = cfg.GetAttributeValueOrChildValueByName( "gatherMs" ).AsUInt32( m_gatherMs, true );
    m_voteTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "voteTimeoutMs" ).AsUInt32( m_voteTimeoutMs, true );
    m_takeOverTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "takeOverTimeoutMs" ).AsUInt32( m_takeOverTimeoutMs, true );
    m_maxRounds = cfg.GetAttributeValueOrChildValueByName( "maxRounds" ).AsUInt32( m_maxRounds, true );
    m_cooldownMs = cfg.GetAttributeValueOrChildValueByName( "cooldownMs" ).AsUInt32( m_cooldownMs, true );
    m_askAfterMs = cfg.GetAttributeValueOrChildValueByName( "askAfterMs" ).AsUInt32( m_askAfterMs, true );
    m_askAgainMs = cfg.GetAttributeValueOrChildValueByName( "askAgainMs" ).AsUInt32( m_askAgainMs, true );
    m_undecidedAfterMs = cfg.GetAttributeValueOrChildValueByName( "undecidedAfterMs" ).AsUInt32( m_undecidedAfterMs, true );
    m_measureIntervalMs = cfg.GetAttributeValueOrChildValueByName( "measureIntervalMs" ).AsUInt32( m_measureIntervalMs, true );
    m_maxContributionBytes = cfg.GetAttributeValueOrChildValueByName( "maxContributionBytes" ).AsUInt32( m_maxContributionBytes, true );
    m_maxStandbyMembers = cfg.GetAttributeValueOrChildValueByName( "maxStandbyMembers" ).AsUInt32( m_maxStandbyMembers, true );
    m_rebalance = cfg.GetAttributeValueOrChildValueByName( "rebalance" ).AsBool( m_rebalance, true );
    m_allowSharedSecretTokens = cfg.GetAttributeValueOrChildValueByName( "allowSharedSecretTokens" ).AsBool( m_allowSharedSecretTokens, true );
    m_undecidedChoice = cfg.GetAttributeValueOrChildValueByName( "undecidedChoice" ).AsString( m_undecidedChoice, true );
    CORE::CString twoMembersText = cfg.GetAttributeValueOrChildValueByName( "twoMembers" ).AsString( CORE::CString::Empty, true ).Lowercase();
    if ( twoMembersText == "ask" )
        m_twoMembers = TWOMEMBERS_ASK;
    else
    if ( twoMembersText == "continue" )
        m_twoMembers = TWOMEMBERS_CONTINUE;
    const CORE::CDataNode* choicesNode = cfg.FindChild( "MissingChoices" );
    if ( GUCEF_NULL != choicesNode )
    {
        // a list that is there replaces all choices
        m_missingChoices.clear();
        for ( CORE::CDataNode::const_iterator i=choicesNode->ConstBegin(); i!=choicesNode->ConstEnd(); ++i )
        {
            CDRNMemberVoteChoice choice;
            choice.m_name = (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
            choice.m_effect = CDRNMemberVoteChoice::StringToEffect( (*i)->GetAttributeValueOrChildValueByName( "effect" ).AsString( CORE::CString::Empty, true ), choice.m_effect );
            m_missingChoices.push_back( choice );
        }
    }
    const CORE::CDataNode* rankingNode = cfg.FindChild( "Ranking" );
    if ( GUCEF_NULL != rankingNode && !m_ranking.LoadConfig( *rankingNode ) )
        return false;
    return IsValid();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNLeaderElectionSettings::GetClassTypeName( void ) const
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
