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

#include "gucefDRN_CDRNSendGroups.h"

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

CDRNSendGroups::CGroup::CGroup( void )
    : next( 0 )
    , oldest( 0 )
    , acknowledged()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSendGroups::CDRNSendGroups( void )
    : m_groups()
    , m_window( DRN_RELIABLE_LANE_WINDOW )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNSendGroups::~CDRNSendGroups()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNSendGroups::Clear( void )
{GUCEF_TRACE;

    for ( TGroupMap::iterator i=m_groups.begin(); i!=m_groups.end(); ++i )
        GUCEF_DELETE (*i).second;
    m_groups.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNSendGroups::Reset( UInt32 window )
{GUCEF_TRACE;

    Clear();
    m_window = window;
}

/*-------------------------------------------------------------------------*/

CDRNSendGroups::CGroup*
CDRNSendGroups::FindGroup( UInt32 group ) const
{GUCEF_TRACE;

    TGroupMap::const_iterator i = m_groups.find( group );
    return i != m_groups.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSendGroups::TakeSequence( UInt32 group )
{GUCEF_TRACE;

    CGroup* entry = FindGroup( group );
    if ( GUCEF_NULL == entry )
    {
        entry = GUCEF_NEW CGroup();
        entry->acknowledged.resize( m_window, 0 );
        m_groups[ group ] = entry;
    }
    return entry->next++;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSendGroups::MaySend( UInt32 group, UInt32 laneSequence ) const
{GUCEF_TRACE;

    const CGroup* entry = FindGroup( group );
    return GUCEF_NULL != entry && laneSequence - entry->oldest < m_window;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSendGroups::OnAcknowledged( UInt32 group, UInt32 laneSequence )
{GUCEF_TRACE;

    CGroup* entry = FindGroup( group );
    if ( GUCEF_NULL == entry || laneSequence - entry->oldest >= m_window || laneSequence - entry->oldest >= entry->next - entry->oldest )
        return false;
    UInt32 mask = m_window - 1;
    if ( 0 != entry->acknowledged[ laneSequence & mask ] )
        return false;
    entry->acknowledged[ laneSequence & mask ] = 1;
    while ( entry->oldest != entry->next && 0 != entry->acknowledged[ entry->oldest & mask ] )
    {
        entry->acknowledged[ entry->oldest & mask ] = 0;
        ++entry->oldest;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSendGroups::GetOldest( UInt32 group ) const
{GUCEF_TRACE;

    const CGroup* entry = FindGroup( group );
    return GUCEF_NULL != entry ? entry->oldest : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNSendGroups::CloseGroup( UInt32 group )
{GUCEF_TRACE;

    TGroupMap::iterator i = m_groups.find( group );
    if ( i == m_groups.end() )
        return;
    GUCEF_DELETE (*i).second;
    m_groups.erase( i );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSendGroups::GetGroupCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_groups.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
