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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNLockstepTurnQueue.h"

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

CDRNLockstepTurnQueue::CDRNLockstepTurnQueue( void )
    : m_ring()
    , m_head( 0 )
    , m_count( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLockstepTurnQueue::~CDRNLockstepTurnQueue()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_ring.size(); ++i )
        GUCEF_DELETE m_ring[ i ];
}

/*-------------------------------------------------------------------------*/

CDRNLockstepTurn&
CDRNLockstepTurnQueue::Push( UInt32 turn )
{GUCEF_TRACE;

    UInt32 oldSize = (UInt32) m_ring.size();
    if ( m_count == oldSize )
    {
        TTurnVector grown;
        grown.reserve( 0 == oldSize ? 16 : oldSize * 2 );
        for ( UInt32 i=0; i<oldSize; ++i )
            grown.push_back( m_ring[ ( m_head + i ) % oldSize ] );
        while ( grown.size() < grown.capacity() )
            grown.push_back( GUCEF_NEW CDRNLockstepTurn() );
        m_ring.swap( grown );
        m_head = 0;
    }
    CDRNLockstepTurn& added = *m_ring[ ( m_head + m_count ) % (UInt32) m_ring.size() ];
    ++m_count;
    added.Clear( turn );
    return added;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTurnQueue::PopBack( void )
{GUCEF_TRACE;

    if ( m_count > 0 )
        --m_count;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTurnQueue::Pop( void )
{GUCEF_TRACE;

    if ( 0 == m_count )
        return;
    m_head = ( m_head + 1 ) % (UInt32) m_ring.size();
    --m_count;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepTurn&
CDRNLockstepTurnQueue::Get( UInt32 index ) const
{GUCEF_TRACE;

    return *m_ring[ ( m_head + index ) % (UInt32) m_ring.size() ];
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTurnQueue::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLockstepTurnQueue::GetCommandBytes( void ) const
{GUCEF_TRACE;

    UInt64 bytes = 0;
    for ( UInt32 i=0; i<m_count; ++i )
        bytes += Get( i ).GetCommandBytes();
    return bytes;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepTurnQueue::IsEmpty( void ) const
{GUCEF_TRACE;

    return 0 == m_count;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTurnQueue::Clear( void )
{GUCEF_TRACE;

    m_head = 0;
    m_count = 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
