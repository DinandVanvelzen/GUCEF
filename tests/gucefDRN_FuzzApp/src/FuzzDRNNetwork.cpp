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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#include "FuzzDRNNetwork.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

namespace {

// slots of channels that went are NULL until the next pass: a channel can go while the others are served
GUCEF::vector< CFuzzDRNChannel* > g_channels;
GUCEF::vector< CFuzzDRNListener* > g_listeners;

CFuzzDRNChannel* g_lastConnecting = GUCEF_NULL;
CFuzzDRNChannel* g_lastAccepted = GUCEF_NULL;
TFuzzDRNPacketRecordVector* g_capture = GUCEF_NULL;

CORE::CTFactory< DRN::CIDRNChannel, CFuzzDRNChannel, MT::CMutex > g_channelFactory;
CORE::CTFactory< DRN::CIDRNChannelListener, CFuzzDRNListener, MT::CMutex > g_listenerFactory;

template < class T >
void
ClearSlot( GUCEF::vector< T* >& slots, T* entry )
{
    for ( size_t i=0; i<slots.size(); ++i )
        if ( slots[ i ] == entry )
            slots[ i ] = GUCEF_NULL;
}

template < class T >
void
Compact( GUCEF::vector< T* >& slots )
{
    size_t count = 0;
    for ( size_t i=0; i<slots.size(); ++i )
        if ( GUCEF_NULL != slots[ i ] )
            slots[ count++ ] = slots[ i ];
    slots.resize( count );
}

}; /* anonymous namespace */
/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::RegisterFactories( void )
{GUCEF_TRACE;

    DRN::CDRNGlobal* global = DRN::CDRNGlobal::Instance();
    global->GetChannelFactory().RegisterConcreteFactory( CFuzzDRNChannel::TypeName, &g_channelFactory );
    global->GetChannelListenerFactory().RegisterConcreteFactory( CFuzzDRNChannel::TypeName, &g_listenerFactory );
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::Add( CFuzzDRNChannel* channel )
{GUCEF_TRACE;

    g_channels.push_back( channel );
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::Remove( CFuzzDRNChannel* channel )
{GUCEF_TRACE;

    ClearSlot( g_channels, channel );
    if ( g_lastConnecting == channel )
        g_lastConnecting = GUCEF_NULL;
    if ( g_lastAccepted == channel )
        g_lastAccepted = GUCEF_NULL;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::Add( CFuzzDRNListener* listener )
{GUCEF_TRACE;

    g_listeners.push_back( listener );
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::Remove( CFuzzDRNListener* listener )
{GUCEF_TRACE;

    ClearSlot( g_listeners, listener );
}
/*-------------------------------------------------------------------------*/

CFuzzDRNListener*
CFuzzDRNNetwork::FindListener( const CORE::CString& address )
{GUCEF_TRACE;

    for ( size_t i=0; i<g_listeners.size(); ++i )
        if ( GUCEF_NULL != g_listeners[ i ] && g_listeners[ i ]->IsListening() && g_listeners[ i ]->GetListenEndpoint().GetAddress() == address )
            return g_listeners[ i ];
    return GUCEF_NULL;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::Pump( void )
{GUCEF_TRACE;

    Compact( g_channels );
    Compact( g_listeners );
    for ( size_t i=0; i<g_listeners.size(); ++i )
        if ( GUCEF_NULL != g_listeners[ i ] )
            g_listeners[ i ]->Pump();
    for ( size_t i=0; i<g_channels.size(); ++i )
        if ( GUCEF_NULL != g_channels[ i ] && g_channels[ i ]->HasWork() )
            g_channels[ i ]->Pump();
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::SetLastConnected( CFuzzDRNChannel* connecting, CFuzzDRNChannel* accepted )
{GUCEF_TRACE;

    g_lastConnecting = connecting;
    g_lastAccepted = accepted;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNChannel*
CFuzzDRNNetwork::GetLastConnecting( void )
{GUCEF_TRACE;

    return g_lastConnecting;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNChannel*
CFuzzDRNNetwork::GetLastAccepted( void )
{GUCEF_TRACE;

    return g_lastAccepted;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::SetCapture( TFuzzDRNPacketRecordVector* packets )
{GUCEF_TRACE;

    g_capture = packets;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNNetwork::OnPacketSent( const CFuzzDRNChannel& channel, const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_capture || g_capture->size() >= 512 )
        return;
    g_capture->push_back( CFuzzDRNPacketRecord() );
    g_capture->back().fromAcceptor = channel.IsAccepted();
    g_capture->back().data.CopyFrom( size, data );
}

}; /* namespace DRNFUZZ */
