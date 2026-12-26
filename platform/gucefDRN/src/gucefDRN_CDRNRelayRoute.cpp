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

#include "gucefDRN_CDRNRelayRoute.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNRelayRoute::CPath::CPath( void )
    : pathId( 0 )
    , ownPingUs( 0 )
    , otherPingUs( 0 )
    , samples( 0 )
    , isUsable( false )
    , wasUsable( false )
    , failures( 0 )
    , isHeldBack( false )
    , worksSinceMs( 0 )
    , isBetter( false )
    , betterSinceMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRoute::CPath::IsMeasured( void ) const
{GUCEF_TRACE;

    return 0 != ownPingUs && 0 != otherPingUs;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNRelayRoute::CPath::GetPingUs( void ) const
{GUCEF_TRACE;

    return (UInt64) ownPingUs + otherPingUs;
}

/*-------------------------------------------------------------------------*/

CDRNRelayRoute::CDRNRelayRoute( void )
    : m_settings()
    , m_pathId( 0 )
    , m_paths()
    , m_isFirstChoiceDone( false )
    , m_hasChanged( false )
    , m_lastChangeMs( 0 )
    , m_hasLooked( false )
    , m_lastLookMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRelayRoute::~CDRNRelayRoute()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNRelayRoute::SetSettings( const CDRNRelayRouteSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

CDRNRelayRoute::CPath*
CDRNRelayRoute::FindPath( UInt32 pathId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( m_paths[ i ].pathId == pathId )
            return &m_paths[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CDRNRelayRoute::CPath*
CDRNRelayRoute::FindPath( UInt32 pathId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
        if ( m_paths[ i ].pathId == pathId )
            return &m_paths[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayRoute::SetPath( UInt32 pathId, UInt32 ownPingUs, UInt32 otherPingUs, UInt32 samples, bool isUsable )
{GUCEF_TRACE;

    if ( 0 == pathId )
        return;
    CPath* path = FindPath( pathId );
    if ( GUCEF_NULL == path )
    {
        CPath added;
        added.pathId = pathId;
        m_paths.push_back( added );
        path = &m_paths.back();
    }
    path->ownPingUs = ownPingUs;
    path->otherPingUs = otherPingUs;
    path->samples = samples;
    path->isUsable = isUsable;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayRoute::RemovePath( UInt32 pathId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        if ( m_paths[ i ].pathId == pathId )
        {
            m_paths.erase( m_paths.begin() + i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNRelayRoute::GetHoldMs( const CPath& path ) const
{GUCEF_TRACE;

    // doubles with each failure after the first
    UInt64 hold = m_settings.m_returnAfterMs;
    for ( UInt32 i=1; i<path.failures && hold < m_settings.m_returnAfterMaxMs; ++i )
        hold *= 2;
    return hold < m_settings.m_returnAfterMaxMs ? hold : m_settings.m_returnAfterMaxMs;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayRoute::Fail( CPath& path, UInt64 nowMs )
{GUCEF_TRACE;

    ++path.failures;
    path.isHeldBack = true;
    path.worksSinceMs = nowMs;
    path.isBetter = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayRoute::OnPathFailed( UInt32 pathId, UInt64 nowMs )
{GUCEF_TRACE;

    CPath* path = FindPath( pathId );
    if ( GUCEF_NULL == path )
        return;
    Fail( *path, nowMs );
    // the end of its use belongs to this failure
    path->wasUsable = false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRoute::IsNearer( const CPath& path, const CPath& other )
{GUCEF_TRACE;

    // a known way before one of which only a half or nothing is known, then the shorter one
    if ( path.IsMeasured() != other.IsMeasured() )
        return path.IsMeasured();
    if ( path.IsMeasured() )
        return path.GetPingUs() < other.GetPingUs() || ( path.GetPingUs() == other.GetPingUs() && path.pathId < other.pathId );
    if ( ( 0 != path.ownPingUs ) != ( 0 != other.ownPingUs ) )
        return 0 != path.ownPingUs;
    return path.ownPingUs < other.ownPingUs || ( path.ownPingUs == other.ownPingUs && path.pathId < other.pathId );
}

/*-------------------------------------------------------------------------*/

const CDRNRelayRoute::CPath*
CDRNRelayRoute::FindNearest( bool heldBackToo ) const
{GUCEF_TRACE;

    const CPath* nearest = GUCEF_NULL;
    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        const CPath& path = m_paths[ i ];
        if ( path.isUsable && ( heldBackToo || !path.isHeldBack ) && ( GUCEF_NULL == nearest || IsNearer( path, *nearest ) ) )
            nearest = &path;
    }
    return nearest;
}

/*-------------------------------------------------------------------------*/

void
CDRNRelayRoute::ForgetGains( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
        m_paths[ i ].isBetter = false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRoute::Choose( UInt32 pathId, UInt64 nowMs )
{GUCEF_TRACE;

    if ( pathId == m_pathId )
        return false;
    // the first way a link has is no change
    if ( 0 != m_pathId )
    {
        m_hasChanged = true;
        m_lastChangeMs = nowMs;
    }
    m_pathId = pathId;
    ForgetGains();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRoute::SetChoice( UInt32 pathId, UInt64 nowMs )
{GUCEF_TRACE;

    CPath* path = FindPath( pathId );
    if ( GUCEF_NULL == path || !path->isUsable )
        return false;
    path->isHeldBack = false;
    path->wasUsable = true;
    Choose( pathId, nowMs );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRoute::Update( UInt64 nowMs, bool onlyFailures, UInt32& pathId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        CPath& path = m_paths[ i ];
        if ( path.wasUsable && !path.isUsable )
            Fail( path, nowMs );
        if ( path.isHeldBack )
        {
            if ( !path.isUsable )
                path.worksSinceMs = nowMs;
            else
            if ( nowMs >= path.worksSinceMs && nowMs - path.worksSinceMs >= GetHoldMs( path ) )
                path.isHeldBack = false;
        }
        path.wasUsable = path.isUsable;
    }

    const CPath* current = FindPath( m_pathId );
    if ( GUCEF_NULL == current || !current->isUsable || current->isHeldBack )
    {
        // at once; one that failed only when nothing else is left, and then rather the one in use than another
        const CPath* nearest = FindNearest( false );
        if ( GUCEF_NULL == nearest && ( GUCEF_NULL == current || !current->isUsable ) )
            nearest = FindNearest( true );
        else
        if ( GUCEF_NULL == nearest )
            nearest = current;
        bool isChanged = Choose( GUCEF_NULL == nearest ? 0 : nearest->pathId, nowMs );
        pathId = m_pathId;
        return isChanged;
    }

    pathId = m_pathId;
    if ( onlyFailures )
    {
        // a gain has to hold in every look, and there is none now
        ForgetGains();
        m_hasLooked = false;
        return false;
    }

    if ( !m_isFirstChoiceDone )
    {
        UInt32 usable = 0;
        bool areAllMeasured = true;
        for ( UInt32 i=0; i<m_paths.size(); ++i )
        {
            const CPath& path = m_paths[ i ];
            if ( !path.isUsable || path.isHeldBack )
                continue;
            ++usable;
            areAllMeasured = areAllMeasured && path.IsMeasured() && path.samples >= m_settings.m_samplesNeeded;
        }
        if ( usable < 2 || !areAllMeasured )
            return false;
        m_isFirstChoiceDone = true;
        m_hasLooked = true;
        m_lastLookMs = nowMs;
        bool isChanged = Choose( FindNearest( false )->pathId, nowMs );
        pathId = m_pathId;
        return isChanged;
    }

    if ( m_hasLooked && nowMs - m_lastLookMs < m_settings.m_checkIntervalMs )
        return false;
    m_hasLooked = true;
    m_lastLookMs = nowMs;

    const CPath* best = GUCEF_NULL;
    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        CPath& path = m_paths[ i ];
        bool isBetter = false;
        if ( path.pathId != m_pathId && path.isUsable && !path.isHeldBack && path.IsMeasured() && current->IsMeasured() &&
             path.samples >= m_settings.m_samplesNeeded && path.GetPingUs() < current->GetPingUs() )
        {
            UInt64 gain = current->GetPingUs() - path.GetPingUs();
            isBetter = gain >= (UInt64) m_settings.m_minGainMs * 1000 && gain * 100 >= current->GetPingUs() * m_settings.m_minGainPercent;
        }
        if ( isBetter && !path.isBetter )
            path.betterSinceMs = nowMs;
        path.isBetter = isBetter;
        if ( isBetter && nowMs - path.betterSinceMs >= m_settings.m_gainHoldMs && ( GUCEF_NULL == best || IsNearer( path, *best ) ) )
            best = &path;
    }
    if ( GUCEF_NULL == best || ( m_hasChanged && nowMs - m_lastChangeMs < m_settings.m_minChangeIntervalMs ) )
        return false;
    Choose( best->pathId, nowMs );
    pathId = m_pathId;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayRoute::GetPath( void ) const
{GUCEF_TRACE;

    return m_pathId;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayRoute::HasOtherPath( UInt32 pathId, UInt64 nowMs ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_paths.size(); ++i )
    {
        const CPath& path = m_paths[ i ];
        if ( path.pathId != pathId && path.isUsable &&
             ( !path.isHeldBack || ( path.wasUsable && nowMs >= path.worksSinceMs && nowMs - path.worksSinceMs >= GetHoldMs( path ) ) ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRelayRoute::GetCumulativePingUs( UInt32 pathId ) const
{GUCEF_TRACE;

    const CPath* path = FindPath( pathId );
    if ( GUCEF_NULL == path || !path->IsMeasured() )
        return 0;
    return path->GetPingUs() < GUCEF_UINT32MAX ? (UInt32) path->GetPingUs() : GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
