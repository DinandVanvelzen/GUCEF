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

#include <string.h>

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGECOUNTER_H
#include "FuzzDRNMessageCounter.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGECOUNTER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGECOUNTER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNMessageCounter::CFuzzDRNMessageCounter( void )
    : CORE::CObserver()
{GUCEF_TRACE;

    memset( m_counts, 0, sizeof( m_counts ) );
}

/*-------------------------------------------------------------------------*/

CFuzzDRNMessageCounter::~CFuzzDRNMessageCounter()
{GUCEF_TRACE;

    SignalUpcomingObserverDestruction();
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMessageCounter::Watch( DRN::CDRNPeerLink& link )
{GUCEF_TRACE;

    SubscribeTo( &link, DRN::CDRNPeerLink::MessageReceivedEvent );
}

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNMessageCounter::GetCount( UInt8 msgClass ) const
{GUCEF_TRACE;

    return m_counts[ msgClass ];
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMessageCounter::OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    if ( DRN::CDRNPeerLink::MessageReceivedEvent == eventid )
        ++m_counts[ static_cast< const DRN::CDRNLinkMessageEventData* >( eventdata )->GetData().m_msgClass ];
}

}; /* namespace DRNFUZZ */
