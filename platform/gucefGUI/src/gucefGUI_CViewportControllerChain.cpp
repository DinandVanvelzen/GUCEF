/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include "gucefGUI_CViewportControllerChain.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CViewportControllerChain::CViewportControllerChain( void )
    : CIViewportController()
    , m_entries()
    , m_pending()
    , m_dispatchDepth( 0 )
    , m_width( 0 )
    , m_height( 0 )
    , m_sizeKnown( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CViewportControllerChain::~CViewportControllerChain()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CViewportControllerChain::Add( CIViewportController* controller )
{GUCEF_TRACE;

    return Insert( (UInt32) ( m_entries.size() + m_pending.size() ), controller );
}

/*-------------------------------------------------------------------------*/

bool
CViewportControllerChain::Insert( UInt32 index, CIViewportController* controller )
{GUCEF_TRACE;

    if ( GUCEF_NULL == controller || this == controller || Contains( controller ) )
        return false;
    if ( 0 == m_dispatchDepth )
    {
        InsertNow( index, controller );
        return true;
    }
    // the list is not moved under the feet of the event that is being passed on
    SPendingInsert pending = { index, controller };
    m_pending.push_back( pending );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::InsertNow( UInt32 index, CIViewportController* controller )
{GUCEF_TRACE;

    SEntry entry = { controller, 0, 0 };
    if ( index >= (UInt32) m_entries.size() )
        m_entries.push_back( entry );
    else
        m_entries.insert( m_entries.begin() + index, entry );
    if ( m_sizeKnown )
        controller->OnSurfaceResized( m_width, m_height );
}

/*-------------------------------------------------------------------------*/

bool
CViewportControllerChain::Remove( CIViewportController* controller )
{GUCEF_TRACE;

    if ( GUCEF_NULL == controller )
        return false;
    for ( size_t i=0; i<m_pending.size(); ++i )
    {
        if ( m_pending[ i ].controller == controller )
        {
            m_pending.erase( m_pending.begin() + i );
            return true;
        }
    }
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        if ( m_entries[ i ].controller == controller )
        {
            const bool dragging = 0 != m_entries[ i ].pressed;
            if ( 0 == m_dispatchDepth )
                m_entries.erase( m_entries.begin() + i );
            else
                m_entries[ i ].controller = GUCEF_NULL;
            if ( dragging )
                controller->OnPointerCaptureLost();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::Clear( void )
{GUCEF_TRACE;

    m_pending.clear();
    UInt32 i = (UInt32) m_entries.size();
    while ( i > 0 )
    {
        --i;
        if ( i < (UInt32) m_entries.size() && GUCEF_NULL != m_entries[ i ].controller )
            Remove( m_entries[ i ].controller );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CViewportControllerChain::GetCount( void ) const
{GUCEF_TRACE;

    UInt32 count = (UInt32) m_pending.size();
    for ( size_t i=0; i<m_entries.size(); ++i )
        if ( GUCEF_NULL != m_entries[ i ].controller )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

CIViewportController*
CViewportControllerChain::Get( UInt32 index ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        if ( GUCEF_NULL != m_entries[ i ].controller )
        {
            if ( 0 == index )
                return m_entries[ i ].controller;
            --index;
        }
    }
    return index < (UInt32) m_pending.size() ? m_pending[ index ].controller : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CViewportControllerChain::Contains( const CIViewportController* controller ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == controller )
        return false;
    for ( size_t i=0; i<m_entries.size(); ++i )
        if ( m_entries[ i ].controller == controller )
            return true;
    for ( size_t i=0; i<m_pending.size(); ++i )
        if ( m_pending[ i ].controller == controller )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::BeginDispatch( void )
{GUCEF_TRACE;

    ++m_dispatchDepth;
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::EndDispatch( void )
{GUCEF_TRACE;

    if ( 0 != --m_dispatchDepth )
        return;
    size_t i = 0;
    while ( i < m_entries.size() )
    {
        if ( GUCEF_NULL == m_entries[ i ].controller )
            m_entries.erase( m_entries.begin() + i );
        else
            ++i;
    }
    for ( size_t p=0; p<m_pending.size(); ++p )
        InsertNow( m_pending[ p ].index, m_pending[ p ].controller );
    m_pending.clear();
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers )
{GUCEF_TRACE;

    BeginDispatch();
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        CIViewportController* controller = m_entries[ i ].controller;
        if ( GUCEF_NULL == controller )
            continue;
        const bool holds = 0 != ( m_entries[ i ].taken & buttonStates );
        controller->ClearEventConsumed();
        controller->OnPointerMove( x, y, buttonStates, modifiers );
        if ( controller->IsEventConsumed() || holds )
        {
            ConsumeEvent();
            break;
        }
    }
    EndDispatch();
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::OnPointerButton( Int32 x, Int32 y, TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers )
{GUCEF_TRACE;

    const UInt32 bit = 1u << (UInt32) button;
    BeginDispatch();

    // a release goes to those that saw the press; without any (it was pressed elsewhere) it is an event like the others
    bool tracked = false;
    if ( !pressed )
        for ( size_t i=0; i<m_entries.size(); ++i )
            tracked = tracked || 0 != ( m_entries[ i ].pressed & bit );

    bool consumed = false;
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        CIViewportController* controller = m_entries[ i ].controller;
        if ( GUCEF_NULL == controller || ( tracked && 0 == ( m_entries[ i ].pressed & bit ) ) )
            continue;
        if ( pressed )
        {
            m_entries[ i ].pressed |= bit;
            m_entries[ i ].taken &= ~bit;
        }
        else
        {
            m_entries[ i ].pressed &= ~bit;
            m_entries[ i ].taken &= ~bit;
        }
        controller->ClearEventConsumed();
        controller->OnPointerButton( x, y, button, pressed, clickCount, modifiers );
        if ( controller->IsEventConsumed() )
        {
            consumed = true;
            if ( pressed && m_entries[ i ].controller == controller )
                m_entries[ i ].taken |= bit;
            if ( !tracked )
                break;
        }
    }
    if ( consumed )
        ConsumeEvent();
    EndDispatch();
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::OnWheel( Int32 x, Int32 y, Int32 delta, UInt32 modifiers )
{GUCEF_TRACE;

    BeginDispatch();
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        CIViewportController* controller = m_entries[ i ].controller;
        if ( GUCEF_NULL == controller )
            continue;
        controller->ClearEventConsumed();
        controller->OnWheel( x, y, delta, modifiers );
        if ( controller->IsEventConsumed() )
        {
            ConsumeEvent();
            break;
        }
    }
    EndDispatch();
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers )
{GUCEF_TRACE;

    BeginDispatch();
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        CIViewportController* controller = m_entries[ i ].controller;
        if ( GUCEF_NULL == controller )
            continue;
        controller->ClearEventConsumed();
        controller->OnKey( keyCode, pressed, modifiers );
        if ( controller->IsEventConsumed() )
        {
            ConsumeEvent();
            break;
        }
    }
    EndDispatch();
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::OnPointerCaptureLost( void )
{GUCEF_TRACE;

    BeginDispatch();
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        CIViewportController* controller = m_entries[ i ].controller;
        if ( GUCEF_NULL == controller )
            continue;
        m_entries[ i ].pressed = 0;
        m_entries[ i ].taken = 0;
        controller->OnPointerCaptureLost();
    }
    EndDispatch();
}

/*-------------------------------------------------------------------------*/

void
CViewportControllerChain::OnSurfaceResized( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_width = width;
    m_height = height;
    m_sizeKnown = true;
    BeginDispatch();
    for ( size_t i=0; i<m_entries.size(); ++i )
        if ( GUCEF_NULL != m_entries[ i ].controller )
            m_entries[ i ].controller->OnSurfaceResized( width, height );
    EndDispatch();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
