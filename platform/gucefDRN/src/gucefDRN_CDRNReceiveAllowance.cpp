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

#include "gucefDRN_CDRNReceiveAllowance.h"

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

CDRNReceiveAllowance::CDRNReceiveAllowance( void )
    : m_used()
    , m_senderCount( 0 )
    , m_allowedQueueUs( 0 )
    , m_minRttUs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNReceiveAllowance::~CDRNReceiveAllowance()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveAllowance::Reset( UInt32 allowedQueueUs )
{GUCEF_TRACE;

    m_used.clear();
    m_senderCount = 0;
    m_allowedQueueUs = allowedQueueUs;
    m_minRttUs = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReceiveAllowance::AddSender( UInt64 /* now */ )
{GUCEF_TRACE;

    UInt32 index = 0;
    while ( index < m_used.size() && m_used[ index ] )
        ++index;
    if ( index == m_used.size() )
        m_used.push_back( true );
    m_used[ index ] = true;
    ++m_senderCount;
    return index;
}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveAllowance::RemoveSender( UInt32 sender )
{GUCEF_TRACE;

    if ( sender >= m_used.size() || !m_used[ sender ] )
        return;
    m_used[ sender ] = false;
    --m_senderCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNReceiveAllowance::GetSenderCount( void ) const
{GUCEF_TRACE;

    return m_senderCount;
}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveAllowance::OnReceived( UInt32 /* sender */, UInt64 /* now */, UInt32 /* bytes */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNReceiveAllowance::OnDelay( UInt64 /* now */, UInt32 rttUs )
{GUCEF_TRACE;

    if ( 0 == m_minRttUs || rttUs < m_minRttUs )
        m_minRttUs = rttUs;
}

/*-------------------------------------------------------------------------*/

bool
CDRNReceiveAllowance::GetAllowance( UInt32 /* sender */, UInt64 /* now */, UInt64& bytesPerSecond )
{GUCEF_TRACE;

    // no limit, which is what a sender assumes that was told nothing
    bytesPerSecond = DRN_UNLIMITED;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
