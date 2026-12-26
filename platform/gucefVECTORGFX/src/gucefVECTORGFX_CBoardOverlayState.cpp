/*
 *  gucefVECTORGFX: the live state that a board shows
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#include "gucefVECTORGFX_CBoardOverlayState.h"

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

bool
IsSameState( const CBoardElementState& a, const CBoardElementState& b )
{
    return a.GetStateId() == b.GetStateId() && a.GetText() == b.GetText() && a.GetProgress() == b.GetProgress() && a.GetActivityTimeInMs() == b.GetActivityTimeInMs() &&
           a.IsActiveConnection() == b.IsActiveConnection() && a.IsReversed() == b.IsReversed();
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardOverlayState::CBoardOverlayState( void )
    : m_lock()
    , m_pending()
    , m_states()
    , m_marks()
    , m_clearPending( false )
    , m_newestActivity( 0 )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardOverlayState::~CBoardOverlayState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoardOverlayState::SetState( const CBoardElementState& state )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_pending[ state.GetElementId() ] = state;
}

/*-------------------------------------------------------------------------*/

void
CBoardOverlayState::ClearStates( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_pending.clear();
    m_clearPending = true;
}

/*-------------------------------------------------------------------------*/

UInt32
CBoardOverlayState::Apply( GUCEF::vector< UInt64 >& changedElementIds )
{GUCEF_TRACE;

    changedElementIds.clear();
    TBoardElementStateMap pending;
    bool clear = false;
    {
        // the threads that report states wait for the exchange only
        MT::CScopeMutex lock( m_lock );
        pending.swap( m_pending );
        clear = m_clearPending;
        m_clearPending = false;
    }
    if ( clear )
    {
        for ( TBoardElementStateMap::iterator i = m_states.begin(); i != m_states.end(); )
        {
            TBoardElementStateMap::iterator current = i++;
            if ( pending.find( (*current).first ) == pending.end() )
            {
                changedElementIds.push_back( (*current).first );
                m_states.erase( current );
            }
        }
    }
    const CBoardElementState none;
    for ( TBoardElementStateMap::const_iterator i = pending.begin(); i != pending.end(); ++i )
    {
        TBoardElementStateMap::iterator known = m_states.find( (*i).first );
        const bool isNone = IsSameState( (*i).second, none );
        if ( known == m_states.end() ? isNone : IsSameState( (*known).second, (*i).second ) )
            continue;
        changedElementIds.push_back( (*i).first );
        if ( (*i).second.GetActivityTimeInMs() > m_newestActivity )
            m_newestActivity = (*i).second.GetActivityTimeInMs();
        if ( isNone )
            m_states.erase( known );
        else
            m_states[ (*i).first ] = (*i).second;
    }
    if ( !changedElementIds.empty() )
        ++m_revision;
    return (UInt32) changedElementIds.size();
}

/*-------------------------------------------------------------------------*/

const CBoardElementState*
CBoardOverlayState::FindState( UInt64 elementId ) const
{GUCEF_TRACE;

    TBoardElementStateMap::const_iterator i = m_states.find( elementId );
    return i == m_states.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

void
CBoardOverlayState::SetMarks( const TBoardMarkVector& marks )
{GUCEF_TRACE;

    m_marks = marks;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

const TBoardMarkVector&
CBoardOverlayState::GetMarks( void ) const
{GUCEF_TRACE;

    return m_marks;
}

/*-------------------------------------------------------------------------*/

UInt64
CBoardOverlayState::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

bool
CBoardOverlayState::HasPending( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_clearPending || !m_pending.empty();
}

/*-------------------------------------------------------------------------*/

bool
CBoardOverlayState::IsFading( UInt64 timeInMs ) const
{GUCEF_TRACE;

    return 0 != m_newestActivity && timeInMs < m_newestActivity + FadeTimeInMs;
}

/*-------------------------------------------------------------------------*/

Float32
CBoardOverlayState::GetActivity( const CBoardElementState& state, UInt64 timeInMs )
{GUCEF_TRACE;

    if ( 0 == state.GetActivityTimeInMs() )
        return 0.0f;
    if ( timeInMs <= state.GetActivityTimeInMs() )
        return 1.0f;
    const UInt64 age = timeInMs - state.GetActivityTimeInMs();
    return age >= FadeTimeInMs ? 0.0f : 1.0f - (Float32) age / (Float32) FadeTimeInMs;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
