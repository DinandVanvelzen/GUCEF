/*
 *  gucefVECTORGFX: the folded nodes of a board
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#include "gucefVECTORGFX_CBoardGraphQuery.h"
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */

#include "gucefVECTORGFX_CBoardFolding.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Adds what can be reached from the node without passing a folded one */
void
AddVisible( const CBoardGraphQuery& graph, const GUCEF::set< UInt64 >& folded, UInt64 start, GUCEF::set< UInt64 >& visible )
{
    GUCEF::vector< UInt64 > open( 1, start );
    GUCEF::vector< UInt64 > targets;
    visible.insert( start );
    while ( !open.empty() )
    {
        const UInt64 current = open.back();
        open.pop_back();
        if ( folded.end() != folded.find( current ) )
            continue;
        graph.GetTargets( current, targets );
        for ( size_t i=0; i<targets.size(); ++i )
            if ( visible.insert( targets[ i ] ).second )
                open.push_back( targets[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardFolding::CBoardFolding( void )
    : m_folded()
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardFolding::~CBoardFolding()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoardFolding::SetFolded( UInt64 id, bool folded )
{GUCEF_TRACE;

    const bool changed = folded ? m_folded.insert( id ).second : 0 != m_folded.erase( id );
    if ( changed )
        ++m_revision;
}

/*-------------------------------------------------------------------------*/

bool
CBoardFolding::IsFolded( UInt64 id ) const
{GUCEF_TRACE;

    return m_folded.end() != m_folded.find( id );
}

/*-------------------------------------------------------------------------*/

const GUCEF::set< UInt64 >&
CBoardFolding::GetFolded( void ) const
{GUCEF_TRACE;

    return m_folded;
}

/*-------------------------------------------------------------------------*/

UInt64
CBoardFolding::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CBoardFolding::GetHidden( const CSceneDocument& document, GUCEF::set< UInt64 >& hiddenIds ) const
{GUCEF_TRACE;

    hiddenIds.clear();
    if ( m_folded.empty() )
        return;
    const CBoardGraphQuery graph( document );

    // only what is below a folded node can be hidden
    GUCEF::set< UInt64 > below;
    for ( GUCEF::set< UInt64 >::const_iterator i = m_folded.begin(); i != m_folded.end(); ++i )
    {
        if ( GUCEF_NULL == document.FindElement( *i ) )
            continue;
        GUCEF::set< UInt64 > reachable;
        graph.GetReachable( *i, reachable );
        below.insert( reachable.begin(), reachable.end() );
    }

    // it is visible when something visible that is not folded leads to it
    GUCEF::set< UInt64 > visible;
    GUCEF::vector< UInt64 > sources;
    for ( GUCEF::set< UInt64 >::const_iterator i = below.begin(); i != below.end(); ++i )
    {
        graph.GetSources( *i, sources );
        for ( size_t n=0; n<sources.size(); ++n )
        {
            if ( below.end() == below.find( sources[ n ] ) && !IsFolded( sources[ n ] ) && visible.end() == visible.find( *i ) )
                AddVisible( graph, m_folded, *i, visible );
        }
    }

    // of folded nodes that lie below each other in a circle the first one stays
    GUCEF::set< UInt64 > shownBelow;
    for ( GUCEF::set< UInt64 >::const_iterator i = m_folded.begin(); i != m_folded.end(); ++i )
    {
        if ( below.end() == below.find( *i ) || visible.end() != visible.find( *i ) )
        {
            GUCEF::set< UInt64 > reachable;
            graph.GetReachable( *i, reachable );
            shownBelow.insert( reachable.begin(), reachable.end() );
        }
    }
    for ( GUCEF::set< UInt64 >::const_iterator i = m_folded.begin(); i != m_folded.end(); ++i )
    {
        if ( below.end() == below.find( *i ) || visible.end() != visible.find( *i ) || shownBelow.end() != shownBelow.find( *i ) )
            continue;
        GUCEF::set< UInt64 > reachable;
        graph.GetReachable( *i, reachable );
        // a folded node above it takes its place, unless that is below this one too
        bool hasOther = false;
        for ( GUCEF::set< UInt64 >::const_iterator n = m_folded.begin(); !hasOther && n != m_folded.end(); ++n )
        {
            if ( *n == *i || reachable.end() != reachable.find( *n ) )
                continue;
            GUCEF::set< UInt64 > other;
            graph.GetReachable( *n, other );
            hasOther = other.end() != other.find( *i );
        }
        if ( hasOther )
            continue;
        AddVisible( graph, m_folded, *i, visible );
        shownBelow.insert( reachable.begin(), reachable.end() );
    }
    for ( GUCEF::set< UInt64 >::const_iterator i = below.begin(); i != below.end(); ++i )
        if ( visible.end() == visible.find( *i ) )
            hiddenIds.insert( *i );
}

/*-------------------------------------------------------------------------*/

UInt32
CBoardFolding::GetHiddenCountBelow( const CSceneDocument& document, UInt64 id ) const
{GUCEF_TRACE;

    if ( !IsFolded( id ) )
        return 0;
    GUCEF::set< UInt64 > hidden;
    GUCEF::set< UInt64 > below;
    GetHidden( document, hidden );
    CBoardGraphQuery( document ).GetReachable( id, below );
    UInt32 count = 0;
    for ( GUCEF::set< UInt64 >::const_iterator i = below.begin(); i != below.end(); ++i )
        if ( hidden.end() != hidden.find( *i ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
