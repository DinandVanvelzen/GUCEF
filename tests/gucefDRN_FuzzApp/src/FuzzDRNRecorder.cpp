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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H
#include "FuzzDRNRecorder.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNRecorder::CFuzzDRNRecorder( TFuzzDRNMessageRecordVector& records, bool isHost )
    : CORE::CObserver()
    , m_records( records )
    , m_isHost( isHost )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNRecorder::~CFuzzDRNRecorder()
{GUCEF_TRACE;

    SignalUpcomingObserverDestruction();
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNRecorder::Watch( DRN::CDRNNode& node )
{GUCEF_TRACE;

    SubscribeTo( &node, DRN::CDRNNode::LinkOperationalEvent );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNRecorder::OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    if ( DRN::CDRNNode::LinkOperationalEvent == eventid )
    {
        DRN::CDRNPeerLinkPtr link = static_cast< DRN::CDRNNodeLinkEventData* >( eventdata )->GetData().m_link;
        if ( !link.IsNULL() )
            SubscribeTo( link.GetPointerAlways(), DRN::CDRNPeerLink::MessageReceivedEvent );
        return;
    }
    if ( DRN::CDRNPeerLink::MessageReceivedEvent == eventid && m_records.size() < 4096 )
    {
        const DRN::CDRNLinkMessage& message = static_cast< const DRN::CDRNLinkMessageEventData* >( eventdata )->GetData();
        CFuzzDRNMessageRecord record;
        record.toHost = m_isHost;
        record.lane = message.m_lane;
        record.msgClass = message.m_msgClass;
        record.opcode = message.m_opcode;
        record.payload.CopyFrom( message.m_payload.GetDataSize(), message.m_payload.GetConstBufferPtr() );
        m_records.push_back( record );
    }
}

}; /* namespace DRNFUZZ */
