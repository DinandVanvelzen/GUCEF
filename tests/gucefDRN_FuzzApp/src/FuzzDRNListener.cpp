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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H
#include "FuzzDRNListener.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#include "FuzzDRNNetwork.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNListener::CFuzzDRNListener( void )
    : DRN::CIDRNChannelListener()
    , m_listenEndpoint()
    , m_pulseGenerator()
    , m_pending()
    , m_listening( false )
{GUCEF_TRACE;

    CFuzzDRNNetwork::Add( this );
}
/*-------------------------------------------------------------------------*/

CFuzzDRNListener::~CFuzzDRNListener()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    StopListening();
    CFuzzDRNNetwork::Remove( this );
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNListener::Listen( const DRN::CDRNEndpoint& local )
{GUCEF_TRACE;

    if ( GUCEF_NULL != CFuzzDRNNetwork::FindListener( local.GetAddress() ) )
        return false;
    m_listenEndpoint = local;
    m_listening = true;
    return true;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNListener::StopListening( void )
{GUCEF_TRACE;

    m_listening = false;
    m_pending.clear();
}
/*-------------------------------------------------------------------------*/

bool
CFuzzDRNListener::IsListening( void ) const
{GUCEF_TRACE;

    return m_listening;
}
/*-------------------------------------------------------------------------*/

DRN::CDRNEndpoint
CFuzzDRNListener::GetListenEndpoint( void ) const
{GUCEF_TRACE;

    return m_listenEndpoint;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CFuzzDRNListener::GetChannelType( void ) const
{GUCEF_TRACE;

    return CFuzzDRNChannel::TypeName;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNListener::SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator )
{GUCEF_TRACE;

    m_pulseGenerator = pulseGenerator;
}
/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CFuzzDRNListener::GetPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_pulseGenerator;
}
/*-------------------------------------------------------------------------*/

CFuzzDRNChannel*
CFuzzDRNListener::AcceptFrom( CFuzzDRNChannel* connecting )
{GUCEF_TRACE;

    if ( !m_listening )
        return GUCEF_NULL;
    CFuzzDRNChannel* channel = GUCEF_NEW CFuzzDRNChannel();
    channel->Join( connecting, DRN::CDRNEndpoint( "fuzz://127.0.0.1:50000" ), true );
    m_pending.push_back( DRN::CIDRNChannelPtr( channel ) );
    return channel;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNListener::Pump( void )
{GUCEF_TRACE;

    if ( m_pending.empty() )
        return;
    GUCEF::vector< DRN::CIDRNChannelPtr > accepted;
    accepted.swap( m_pending );
    for ( size_t i=0; i<accepted.size(); ++i )
    {
        accepted[ i ]->SetPulseGenerator( m_pulseGenerator );
        DRN::CDRNChannelEventData eventData( accepted[ i ] );
        if ( !NotifyObservers( ChannelAcceptedEvent, &eventData ) )
            return;
    }
}

}; /* namespace DRNFUZZ */
