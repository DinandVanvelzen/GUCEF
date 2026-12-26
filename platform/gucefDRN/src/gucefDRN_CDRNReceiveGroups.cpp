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

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#include "gucefDRN_CDRNReceiveGroups.h"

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

/** Most messages fit without the buffer growing */
static const UInt32 InitialPayloadBuffer = 256;

/** The messages there is memory for once the first one is held */
static const UInt32 InitialMessageCount = 16;

/*-------------------------------------------------------------------------*/

CDRNReceiveGroups::CHeldMessage::CHeldMessage( void )
    : view()
    , payload( InitialPayloadBuffer, true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReceiveGroups::CGroup::CGroup( void )
    : next( 0 )
    , held()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReceiveGroups::CDRNReceiveGroups( void )
    : m_groups()
    , m_free()
    , m_messageCount( 0 )
    , m_window( DRN_RELIABLE_LANE_WINDOW )
    , m_maxGroups( 0 )
    , m_maxHeldBytes( 0 )
    , m_heldBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReceiveGroups::~CDRNReceiveGroups()
{GUCEF_TRACE;

    Clear();
    for ( size_t i=0; i<m_free.size(); ++i )
        GUCEF_DELETE m_free[ i ];
}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveGroups::DeleteGroup( CGroup* group )
{GUCEF_TRACE;

    for ( size_t i=0; i<group->held.size(); ++i )
    {
        if ( GUCEF_NULL == group->held[ i ] )
            continue;
        m_heldBytes -= group->held[ i ]->view.payloadSize;
        m_free.push_back( group->held[ i ] );
    }
    GUCEF_DELETE group;
}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveGroups::Clear( void )
{GUCEF_TRACE;

    for ( TGroupMap::iterator i=m_groups.begin(); i!=m_groups.end(); ++i )
        DeleteGroup( (*i).second );
    m_groups.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveGroups::Reset( UInt32 window, UInt32 maxGroups, UInt32 maxHeldBytes )
{GUCEF_TRACE;

    Clear();
    m_window = window;
    m_maxGroups = maxGroups;
    m_maxHeldBytes = maxHeldBytes;
}

/*-------------------------------------------------------------------------*/

CDRNReceiveGroups::CGroup*
CDRNReceiveGroups::FindGroup( UInt32 group ) const
{GUCEF_TRACE;

    TGroupMap::const_iterator i = m_groups.find( group );
    return i != m_groups.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveGroups::AddFreeMessages( void )
{GUCEF_TRACE;

    UInt32 count = 0 != m_messageCount ? m_messageCount * 2 : InitialMessageCount;
    m_free.reserve( count );
    for ( ; m_messageCount<count; ++m_messageCount )
        m_free.push_back( GUCEF_NEW CHeldMessage() );
}

/*-------------------------------------------------------------------------*/

CDRNReceiveGroups::TResult
CDRNReceiveGroups::Check( UInt32 group, UInt32 laneSequence, UInt32 payloadSize ) const
{GUCEF_TRACE;

    const CGroup* entry = FindGroup( group );
    if ( GUCEF_NULL == entry && 0 != m_maxGroups && m_groups.size() >= m_maxGroups )
        return RESULT_LIMIT;
    UInt32 next = GUCEF_NULL != entry ? entry->next : 0;
    if ( laneSequence == next )
        return RESULT_DELIVER;
    if ( DRNIsNewerSequence( next, laneSequence ) )
        return RESULT_DUPLICATE;
    if ( laneSequence - next >= m_window )
        return RESULT_WINDOW_FULL;
    if ( GUCEF_NULL != entry && !entry->held.empty() && GUCEF_NULL != entry->held[ laneSequence & ( m_window - 1 ) ] )
        return RESULT_DUPLICATE;
    if ( 0 != m_maxHeldBytes && ( payloadSize > m_maxHeldBytes || m_heldBytes > m_maxHeldBytes - payloadSize ) )
        return RESULT_LIMIT;
    return RESULT_HELD;
}

/*-------------------------------------------------------------------------*/

CDRNReceiveGroups::TResult
CDRNReceiveGroups::Take( UInt32 group, const CDRNMessageView& message )
{GUCEF_TRACE;

    TResult result = Check( group, message.laneSequence, message.payloadSize );
    if ( RESULT_DELIVER != result && RESULT_HELD != result )
        return result;

    CGroup* entry = FindGroup( group );
    if ( GUCEF_NULL == entry )
    {
        entry = GUCEF_NEW CGroup();
        m_groups[ group ] = entry;
    }
    if ( RESULT_DELIVER == result )
    {
        ++entry->next;
        return result;
    }

    if ( entry->held.empty() )
        entry->held.resize( m_window, GUCEF_NULL );
    if ( m_free.empty() )
        AddFreeMessages();
    CHeldMessage* slot = m_free.back();
    m_free.pop_back();
    entry->held[ message.laneSequence & ( m_window - 1 ) ] = slot;
    slot->view = message;
    slot->payload.SetDataSize( 0 );
    if ( 0 != message.payloadSize )
        slot->payload.CopyFrom( message.payloadSize, message.payload );
    m_heldBytes += message.payloadSize;
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReceiveGroups::TakeNext( UInt32 group, CDRNMessageView& message )
{GUCEF_TRACE;

    CGroup* entry = FindGroup( group );
    if ( GUCEF_NULL == entry || entry->held.empty() )
        return false;
    CHeldMessage*& place = entry->held[ entry->next & ( m_window - 1 ) ];
    if ( GUCEF_NULL == place )
        return false;

    CHeldMessage* slot = place;
    place = GUCEF_NULL;
    m_free.push_back( slot );
    m_heldBytes -= slot->view.payloadSize;
    ++entry->next;
    message = slot->view;
    message.payload = 0 != message.payloadSize ? static_cast< const UInt8* >( slot->payload.GetConstBufferPtr() ) : GUCEF_NULL;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveGroups::CloseGroup( UInt32 group )
{GUCEF_TRACE;

    TGroupMap::iterator i = m_groups.find( group );
    if ( i == m_groups.end() )
        return;
    DeleteGroup( (*i).second );
    m_groups.erase( i );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReceiveGroups::GetGroupCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_groups.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReceiveGroups::GetHeldBytes( void ) const
{GUCEF_TRACE;

    return m_heldBytes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
