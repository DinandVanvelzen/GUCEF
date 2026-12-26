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
    , enabled( false )
    , eligible( true )
    , hasMemberVote( true )
    , suspectAfterMs( DefaultSuspectAfterMs )
    , gatherMs( 1000 )
    , voteTimeoutMs( 1000 )
    , takeOverTimeoutMs( DefaultTakeOverTimeoutMs )
    , maxRounds( 5 )
    , cooldownMs( 60000 )
    , askAfterMs( 20000 )
    , askAgainMs( 30000 )
    , undecidedAfterMs( 300000 )
    , measureIntervalMs( 2000 )
    , maxContributionBytes( 65536 )
    , maxStandbyMembers( 16 )
    , rebalance( false )
    , allowSharedSecretTokens( false )
    , undecidedChoice()
    , twoMembers( TWOMEMBERS_ASK )
    , missingChoices()
    , ranking()
{GUCEF_TRACE;

    missingChoices.push_back( CDRNMemberVoteChoice( "wait", CDRNMemberVoteChoice::EFFECT_NONE ) );
    missingChoices.push_back( CDRNMemberVoteChoice( "drop", CDRNMemberVoteChoice::EFFECT_DROP_MISSING ) );
    missingChoices.push_back( CDRNMemberVoteChoice( "end", CDRNMemberVoteChoice::EFFECT_END_SESSION ) );
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElectionSettings::CDRNLeaderElectionSettings( const CDRNLeaderElectionSettings& src )
    : CORE::CITypeNamed( src )
    , CORE::CIConfigurable( src )
    , enabled( src.enabled )
    , eligible( src.eligible )
    , hasMemberVote( src.hasMemberVote )
    , suspectAfterMs( src.suspectAfterMs )
    , gatherMs( src.gatherMs )
    , voteTimeoutMs( src.voteTimeoutMs )
    , takeOverTimeoutMs( src.takeOverTimeoutMs )
    , maxRounds( src.maxRounds )
    , cooldownMs( src.cooldownMs )
    , askAfterMs( src.askAfterMs )
    , askAgainMs( src.askAgainMs )
    , undecidedAfterMs( src.undecidedAfterMs )
    , measureIntervalMs( src.measureIntervalMs )
    , maxContributionBytes( src.maxContributionBytes )
    , maxStandbyMembers( src.maxStandbyMembers )
    , rebalance( src.rebalance )
    , allowSharedSecretTokens( src.allowSharedSecretTokens )
    , undecidedChoice( src.undecidedChoice )
    , twoMembers( src.twoMembers )
    , missingChoices( src.missingChoices )
    , ranking( src.ranking )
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
        enabled = src.enabled;
        eligible = src.eligible;
        hasMemberVote = src.hasMemberVote;
        suspectAfterMs = src.suspectAfterMs;
        gatherMs = src.gatherMs;
        voteTimeoutMs = src.voteTimeoutMs;
        takeOverTimeoutMs = src.takeOverTimeoutMs;
        maxRounds = src.maxRounds;
        cooldownMs = src.cooldownMs;
        askAfterMs = src.askAfterMs;
        askAgainMs = src.askAgainMs;
        undecidedAfterMs = src.undecidedAfterMs;
        measureIntervalMs = src.measureIntervalMs;
        maxContributionBytes = src.maxContributionBytes;
        maxStandbyMembers = src.maxStandbyMembers;
        rebalance = src.rebalance;
        allowSharedSecretTokens = src.allowSharedSecretTokens;
        undecidedChoice = src.undecidedChoice;
        twoMembers = src.twoMembers;
        missingChoices = src.missingChoices;
        ranking = src.ranking;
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

    if ( !ranking.IsValid( whyNot ) ||
         !AreTimesValid( suspectAfterMs, takeOverTimeoutMs, whyNot ) || !IsWithin( gatherMs, 10, 60000, "gatherMs", whyNot ) ||
         !IsWithin( voteTimeoutMs, 10, 60000, "voteTimeoutMs", whyNot ) ||
         !IsWithin( maxRounds, 1, 1000, "maxRounds", whyNot ) || !IsWithin( measureIntervalMs, 100, 600000, "measureIntervalMs", whyNot ) ||
         !IsWithin( askAfterMs, 1, 0x7FFFFFFF, "askAfterMs", whyNot ) || !IsWithin( askAgainMs, 1, 0x7FFFFFFF, "askAgainMs", whyNot ) ||
         !IsWithin( undecidedAfterMs, 1, 0x7FFFFFFF, "undecidedAfterMs", whyNot ) ||
         !IsWithin( maxContributionBytes, 1, DRN_MAX_CONTRIBUTION_BYTES, "maxContributionBytes", whyNot ) ||
         !IsWithin( maxStandbyMembers, 2, DRN_MAX_ROSTER_MEMBERS, "maxStandbyMembers", whyNot ) ||
         !IsWithin( (UInt32) missingChoices.size(), 1, DRN_MAX_VOTE_CHOICES, "the number of choices", whyNot ) )
        return false;
    bool isUndecidedKnown = undecidedChoice.IsNULLOrEmpty();
    for ( UInt32 i=0; i<missingChoices.size(); ++i )
    {
        const CDRNMemberVoteChoice& choice = missingChoices[ i ];
        bool isGood = !choice.name.IsNULLOrEmpty() && choice.name.ByteSize() <= DRN_MAX_LEADERSHIP_NAME + 1;
        for ( UInt32 n=0; n<i && isGood; ++n )
            isGood = missingChoices[ n ].name != choice.name;
        if ( !isGood )
        {
            if ( GUCEF_NULL != whyNot )
                *whyNot = "the name of a choice is empty, too long or there twice: \"" + choice.name + "\"";
            return false;
        }
        if ( choice.name == undecidedChoice )
            isUndecidedKnown = CDRNMemberVoteChoice::EFFECT_END_SESSION == choice.effect;
    }
    if ( !isUndecidedKnown && GUCEF_NULL != whyNot )
        *whyNot = "undecidedChoice \"" + undecidedChoice + "\" is not a choice that ends the session";
    return isUndecidedKnown;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElectionSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "enabled", enabled ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "eligible", eligible ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "hasMemberVote", hasMemberVote ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "suspectAfterMs", suspectAfterMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "gatherMs", gatherMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "voteTimeoutMs", voteTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "takeOverTimeoutMs", takeOverTimeoutMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxRounds", maxRounds ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "cooldownMs", cooldownMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "askAfterMs", askAfterMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "askAgainMs", askAgainMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "undecidedAfterMs", undecidedAfterMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "measureIntervalMs", measureIntervalMs ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxContributionBytes", maxContributionBytes ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxStandbyMembers", maxStandbyMembers ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "rebalance", rebalance ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "allowSharedSecretTokens", allowSharedSecretTokens ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "undecidedChoice", undecidedChoice ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "twoMembers", CORE::CString( TWOMEMBERS_CONTINUE == twoMembers ? "continue" : "ask" ) ) && totalSuccess;
    CORE::CDataNode* choicesNode = cfg.FindOrAddChild( "MissingChoices" );
    if ( GUCEF_NULL == choicesNode )
        return false;
    choicesNode->DelSubTree();
    for ( UInt32 i=0; i<missingChoices.size(); ++i )
    {
        CORE::CDataNode* node = choicesNode->AddChild( "Choice" );
        totalSuccess = GUCEF_NULL != node && node->SetAttribute( "name", missingChoices[ i ].name ) &&
                       node->SetAttribute( "effect", CORE::CString( CDRNMemberVoteChoice::EffectToString( missingChoices[ i ].effect ) ) ) && totalSuccess;
    }
    CORE::CDataNode* rankingNode = cfg.FindOrAddChild( "Ranking" );
    totalSuccess = GUCEF_NULL != rankingNode && ranking.SaveConfig( *rankingNode ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElectionSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    enabled = cfg.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( enabled, true );
    eligible = cfg.GetAttributeValueOrChildValueByName( "eligible" ).AsBool( eligible, true );
    hasMemberVote = cfg.GetAttributeValueOrChildValueByName( "hasMemberVote" ).AsBool( hasMemberVote, true );
    suspectAfterMs = cfg.GetAttributeValueOrChildValueByName( "suspectAfterMs" ).AsUInt32( suspectAfterMs, true );
    gatherMs = cfg.GetAttributeValueOrChildValueByName( "gatherMs" ).AsUInt32( gatherMs, true );
    voteTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "voteTimeoutMs" ).AsUInt32( voteTimeoutMs, true );
    takeOverTimeoutMs = cfg.GetAttributeValueOrChildValueByName( "takeOverTimeoutMs" ).AsUInt32( takeOverTimeoutMs, true );
    maxRounds = cfg.GetAttributeValueOrChildValueByName( "maxRounds" ).AsUInt32( maxRounds, true );
    cooldownMs = cfg.GetAttributeValueOrChildValueByName( "cooldownMs" ).AsUInt32( cooldownMs, true );
    askAfterMs = cfg.GetAttributeValueOrChildValueByName( "askAfterMs" ).AsUInt32( askAfterMs, true );
    askAgainMs = cfg.GetAttributeValueOrChildValueByName( "askAgainMs" ).AsUInt32( askAgainMs, true );
    undecidedAfterMs = cfg.GetAttributeValueOrChildValueByName( "undecidedAfterMs" ).AsUInt32( undecidedAfterMs, true );
    measureIntervalMs = cfg.GetAttributeValueOrChildValueByName( "measureIntervalMs" ).AsUInt32( measureIntervalMs, true );
    maxContributionBytes = cfg.GetAttributeValueOrChildValueByName( "maxContributionBytes" ).AsUInt32( maxContributionBytes, true );
    maxStandbyMembers = cfg.GetAttributeValueOrChildValueByName( "maxStandbyMembers" ).AsUInt32( maxStandbyMembers, true );
    rebalance = cfg.GetAttributeValueOrChildValueByName( "rebalance" ).AsBool( rebalance, true );
    allowSharedSecretTokens = cfg.GetAttributeValueOrChildValueByName( "allowSharedSecretTokens" ).AsBool( allowSharedSecretTokens, true );
    undecidedChoice = cfg.GetAttributeValueOrChildValueByName( "undecidedChoice" ).AsString( undecidedChoice, true );
    CORE::CString twoMembersText = cfg.GetAttributeValueOrChildValueByName( "twoMembers" ).AsString( CORE::CString::Empty, true ).Lowercase();
    if ( twoMembersText == "ask" )
        twoMembers = TWOMEMBERS_ASK;
    else
    if ( twoMembersText == "continue" )
        twoMembers = TWOMEMBERS_CONTINUE;
    const CORE::CDataNode* choicesNode = cfg.FindChild( "MissingChoices" );
    if ( GUCEF_NULL != choicesNode )
    {
        // a list that is there replaces all choices
        missingChoices.clear();
        for ( CORE::CDataNode::const_iterator i=choicesNode->ConstBegin(); i!=choicesNode->ConstEnd(); ++i )
        {
            CDRNMemberVoteChoice choice;
            choice.name = (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
            choice.effect = CDRNMemberVoteChoice::StringToEffect( (*i)->GetAttributeValueOrChildValueByName( "effect" ).AsString( CORE::CString::Empty, true ), choice.effect );
            missingChoices.push_back( choice );
        }
    }
    const CORE::CDataNode* rankingNode = cfg.FindChild( "Ranking" );
    if ( GUCEF_NULL != rankingNode && !ranking.LoadConfig( *rankingNode ) )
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
