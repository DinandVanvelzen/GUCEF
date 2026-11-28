/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#include "gucefPATCHER_CPackDeltaPlanner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A route over the links of a pack: the links in order, and what it costs */
struct SRoute
{
    GUCEF::vector< const CReleasePackDelta* > links;
    UInt64 bytes;
    SRoute( void ) : links(), bytes( 0 ) {}
};

/** The total order on routes: fewer bytes, then fewer links, then the blob digests in order */
bool
IsBetterRoute( const SRoute& a, const SRoute& b )
{GUCEF_TRACE;

    if ( a.bytes != b.bytes )
        return a.bytes < b.bytes;
    if ( a.links.size() != b.links.size() )
        return a.links.size() < b.links.size();
    for ( size_t i=0; i<a.links.size(); ++i )
    {
        if ( a.links[ i ]->file.blob != b.links[ i ]->file.blob )
            return a.links[ i ]->file.blob < b.links[ i ]->file.blob;
    }
    return false;
}

typedef GUCEF::map< CORE::CString, SRoute > TRouteMap;

/**
 *  The best route from one version to another with at most maxHops links over the links that pass the exclusion: the
 *  routes of at most h links are made from the routes of at most h-1 links, which is exact because bytes and links add up
 */
bool
FindRoute( const CReleasePack& pack                         ,
           const CORE::CString& fromVersion                 ,
           const CORE::CString& toVersion                   ,
           UInt32 maxHops                                   ,
           const CORE::CString::StringSet* excludedBlobs    ,
           SRoute& best                                     )
{GUCEF_TRACE;

    TRouteMap routes;
    routes[ fromVersion ] = SRoute();
    for ( UInt32 hop=0; hop<maxHops; ++hop )
    {
        TRouteMap next = routes;
        bool changed = false;
        for ( size_t d=0; d<pack.deltas.size(); ++d )
        {
            const CReleasePackDelta& link = pack.deltas[ d ];
            if ( GUCEF_NULL != excludedBlobs && excludedBlobs->find( link.file.blob ) != excludedBlobs->end() )
                continue;
            TRouteMap::const_iterator from = routes.find( link.fromVersion );
            if ( from == routes.end() || link.fromVersion == link.toVersion )
                continue;
            SRoute candidate = (*from).second;
            candidate.links.push_back( &link );
            if ( !CReleaseDocumentRules::AddWithLimit( candidate.bytes, link.GetFetchBytes(), CReleaseDocumentRules::MaxTotalSize ) )
                continue;
            TRouteMap::iterator known = next.find( link.toVersion );
            if ( known == next.end() )
            {
                next[ link.toVersion ] = candidate;
                changed = true;
            }
            else
            if ( IsBetterRoute( candidate, (*known).second ) )
            {
                (*known).second = candidate;
                changed = true;
            }
        }
        routes.swap( next );
        if ( !changed )
            break;
    }
    TRouteMap::const_iterator found = routes.find( toVersion );
    if ( found == routes.end() || (*found).second.links.empty() )
        return false;
    best = (*found).second;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackDeltaPlanner::CInput::CInput( void )
    : pack( GUCEF_NULL )
    , baseStoredBytes( 0 )
    , installedVersion()
    , strategyAvailable( false )
    , settings()
    , excludedBlobs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaPlanner::CInput::CInput( const CInput& src )
    : pack( src.pack )
    , baseStoredBytes( src.baseStoredBytes )
    , installedVersion( src.installedVersion )
    , strategyAvailable( src.strategyAvailable )
    , settings( src.settings )
    , excludedBlobs( src.excludedBlobs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaPlanner::CInput::~CInput()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaPlanner::CInput&
CPackDeltaPlanner::CInput::operator=( const CInput& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        pack = src.pack;
        baseStoredBytes = src.baseStoredBytes;
        installedVersion = src.installedVersion;
        strategyAvailable = src.strategyAvailable;
        settings = src.settings;
        excludedBlobs = src.excludedBlobs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CPackDeltaPlanner::CDecision::CDecision( void )
    : action( ACTION_FETCH_BASE )
    , reason( REASON_NONE )
    , chain()
    , chainBytes( 0 )
    , baseBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaPlanner::CDecision::CDecision( const CDecision& src )
    : action( src.action )
    , reason( src.reason )
    , chain( src.chain )
    , chainBytes( src.chainBytes )
    , baseBytes( src.baseBytes )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaPlanner::CDecision::~CDecision()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaPlanner::CDecision&
CPackDeltaPlanner::CDecision::operator=( const CDecision& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        action = src.action;
        reason = src.reason;
        chain = src.chain;
        chainBytes = src.chainBytes;
        baseBytes = src.baseBytes;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaPlanner::CDecision::operator==( const CDecision& other ) const
{GUCEF_TRACE;

    return action == other.action && reason == other.reason && chain == other.chain && chainBytes == other.chainBytes && baseBytes == other.baseBytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackDeltaPlanner::CDecision::GetSavedBytes( void ) const
{GUCEF_TRACE;

    if ( ACTION_APPLY_CHAIN != action || chainBytes >= baseBytes )
        return 0;
    return baseBytes - chainBytes;
}

/*-------------------------------------------------------------------------*/

void
CPackDeltaPlanner::Plan( const CInput& input, CDecision& decision )
{GUCEF_TRACE;

    decision = CDecision();
    decision.baseBytes = input.baseStoredBytes;

    if ( !input.settings.enabled )
    {
        decision.reason = REASON_DISABLED;
        return;
    }
    if ( GUCEF_NULL == input.pack )
    {
        decision.reason = REASON_NO_ROUTE;
        return;
    }
    if ( !input.strategyAvailable )
    {
        decision.reason = REASON_NO_STRATEGY;
        return;
    }
    if ( input.installedVersion.IsNULLOrEmpty() )
    {
        decision.reason = REASON_NO_INSTALLED_VERSION;
        return;
    }
    const CReleasePack& pack = *input.pack;
    if ( input.installedVersion == pack.version )
    {
        decision.action = ACTION_ALREADY_CURRENT;
        decision.reason = REASON_ALREADY_CURRENT;
        return;
    }
    if ( input.baseStoredBytes < input.settings.minimumBaseBytes )
    {
        decision.reason = REASON_BASE_TOO_SMALL;
        return;
    }

    const UInt32 maxHops = input.settings.maxChainLength < 1 ? 1 : input.settings.maxChainLength;
    SRoute route;
    if ( !FindRoute( pack, input.installedVersion, pack.version, maxHops, &input.excludedBlobs, route ) )
    {
        // why not: a route over the links that failed, or one that is too long, or none at all
        SRoute other;
        if ( !input.excludedBlobs.empty() && FindRoute( pack, input.installedVersion, pack.version, maxHops, GUCEF_NULL, other ) )
        {
            decision.reason = REASON_ROUTE_EXCLUDED;
            decision.chainBytes = other.bytes;
        }
        else
        if ( FindRoute( pack, input.installedVersion, pack.version, CReleasePack::MaxDeltas, GUCEF_NULL, other ) )
        {
            decision.reason = REASON_CHAIN_TOO_LONG;
            decision.chainBytes = other.bytes;
        }
        else
        {
            decision.reason = REASON_NO_ROUTE;
        }
        return;
    }

    decision.chainBytes = route.bytes;
    if ( route.bytes * 100 > input.baseStoredBytes * (UInt64) input.settings.maxChainPercentOfBase )
    {
        decision.reason = REASON_CHAIN_NOT_CHEAPER;
        return;
    }
    decision.action = ACTION_APPLY_CHAIN;
    decision.reason = REASON_CHAIN_CHEAPER;
    for ( size_t i=0; i<route.links.size(); ++i )
        decision.chain.push_back( *route.links[ i ] );
}

/*-------------------------------------------------------------------------*/

const char*
CPackDeltaPlanner::ActionToString( TAction action )
{GUCEF_TRACE;

    switch ( action )
    {
        case ACTION_FETCH_BASE:         return "fetch base";
        case ACTION_APPLY_CHAIN:        return "apply delta chain";
        case ACTION_ALREADY_CURRENT:    return "already current";
        default:                        return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
CPackDeltaPlanner::ReasonToString( TReason reason )
{GUCEF_TRACE;

    switch ( reason )
    {
        case REASON_NONE:                   return "none";
        case REASON_CHAIN_CHEAPER:          return "the chain fetches less than the base";
        case REASON_ALREADY_CURRENT:        return "the installed pack is the version of the release";
        case REASON_DISABLED:               return "deltas are not used";
        case REASON_NO_STRATEGY:            return "no strategy of the kind is registered";
        case REASON_NO_INSTALLED_VERSION:   return "the installed pack has no known version";
        case REASON_NO_ROUTE:               return "no chain of deltas leads from the installed version";
        case REASON_ROUTE_EXCLUDED:         return "the chain needs a delta that failed before";
        case REASON_CHAIN_TOO_LONG:         return "the chain is longer than the policy allows";
        case REASON_BASE_TOO_SMALL:         return "the base is below the minimum size";
        case REASON_CHAIN_NOT_CHEAPER:      return "the chain is not cheaper than the base";
        default:                            return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
