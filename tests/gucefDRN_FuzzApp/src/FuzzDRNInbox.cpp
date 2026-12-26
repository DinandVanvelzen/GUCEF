/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNINBOX_H
#include "FuzzDRNInbox.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNINBOX_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNINBOX_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNInbox::CFuzzDRNInbox( void )
    : CORE::CObserver()
    , m_count( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNInbox::~CFuzzDRNInbox()
{GUCEF_TRACE;

    SignalUpcomingObserverDestruction();
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNInbox::Watch( DRN::CDRNSession& session )
{GUCEF_TRACE;

    SubscribeTo( &session, DRN::CDRNSession::AppMessageEvent );
    SubscribeTo( &session.GetBulkTransfers(), DRN::CDRNBulkTransferManager::IncomingTransferEvent );
}

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNInbox::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNInbox::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    if ( DRN::CDRNSession::AppMessageEvent == eventid )
    {
        ++m_count;
    }
    else
    if ( DRN::CDRNBulkTransferManager::IncomingTransferEvent == eventid )
    {
        const DRN::CDRNBulkTransferInfo& info = static_cast< const DRN::CDRNBulkTransferEventData* >( eventdata )->GetData();
        DRN::CDRNBulkTransfer* transfer = static_cast< DRN::CDRNBulkTransferManager* >( notifier )->GetIncoming( info.m_peerId, info.m_transferId );
        if ( GUCEF_NULL == transfer )
            return;
        // what an application does: it looks at the size it is offered
        if ( info.m_size > 1000000 )
            transfer->Reject( "too large" );
        else
            transfer->Accept();
    }
}

}; /* namespace DRNFUZZ */
