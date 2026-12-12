/*
 *  gucefAGENTIC: GUCEF module providing agents that use language models and tools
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefAGENTIC_CModelGateway.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Stops when either query says so */
class CEitherCancelQuery : public WEB::CIHttpClientCancelQuery
{
    public:

    CEitherCancelQuery( const WEB::CIHttpClientCancelQuery* first, const WEB::CIHttpClientCancelQuery* second )
        : m_first( first ), m_second( second ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return ( GUCEF_NULL != m_first && m_first->IsCancelRequested() ) ||
               ( GUCEF_NULL != m_second && m_second->IsCancelRequested() );
    }

    private:

    const WEB::CIHttpClientCancelQuery* m_first;
    const WEB::CIHttpClientCancelQuery* m_second;
};

/*-------------------------------------------------------------------------*/

/** Gives a slot back when it goes out of scope, also when the call of the model throws */
class CGatewayLeaseGuard
{
    public:

    CGatewayLeaseGuard( CModelGateway& gateway, CModelGatewayLease& lease ) : m_gateway( gateway ), m_lease( lease ) {}
    ~CGatewayLeaseGuard() { m_gateway.Release( m_lease ); }

    private:

    CGatewayLeaseGuard( const CGatewayLeaseGuard& src );
    CGatewayLeaseGuard& operator=( const CGatewayLeaseGuard& src );

    CModelGateway& m_gateway;
    CModelGatewayLease& m_lease;
};

/*-------------------------------------------------------------------------*/

/** A model behind the gateway: every call takes a slot first */
class CGatewayChatModel : public CIChatModel
{
    public:

    CGatewayChatModel( const CModelGatewayPtr& gateway, const CChatModelSettings& settings, const CModelCallContext& context )
        : m_gateway( gateway ), m_settings( settings ), m_context( context ) {}

    virtual bool Chat( const CChatRequest& request, CChatModelResult& result ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CModelGatewayLease lease;
        CIChatModelPtr model;
        if ( !Enter( m_context, lease, model, result ) )
            return false;
        CGatewayLeaseGuard guard( *m_gateway, lease );
        return model->Chat( request, result );
    }

    virtual bool ChatStream( const CChatRequest& request                    ,
                             CIChatDeltaSink& sink                          ,
                             const WEB::CIHttpClientCancelQuery* cancel     ,
                             CChatModelResult& result                       ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CEitherCancelQuery either( m_context.cancel, cancel );
        CModelCallContext context( m_context );
        context.cancel = &either;
        CModelGatewayLease lease;
        CIChatModelPtr model;
        if ( !Enter( context, lease, model, result ) )
            return false;
        CGatewayLeaseGuard guard( *m_gateway, lease );
        return model->ChatStream( request, sink, cancel, result );
    }

    private:

    bool Enter( const CModelCallContext& context, CModelGatewayLease& lease, CIChatModelPtr& model, CChatModelResult& result )
    {GUCEF_TRACE;

        const CORE::CString pool = m_gateway->PoolOf( m_settings );
        CORE::CString error;
        if ( !m_gateway->Acquire( pool, context, lease, error ) )
        {
            result.error = error;
            return false;
        }
        CChatModelSettings settings( m_settings );
        settings.baseUrl = lease.url;
        model = AGENTIC::CreateChatModel( settings );
        if ( model.IsNULL() )
        {
            m_gateway->Release( lease );
            result.error = "the vendor \"" + m_settings.vendor + "\" is not known";
            return false;
        }
        return true;
    }

    CModelGatewayPtr m_gateway;
    CChatModelSettings m_settings;
    CModelCallContext m_context;
};

/*-------------------------------------------------------------------------*/

CORE::CString
PriorityName( Int32 priority )
{
    switch ( priority )
    {
        case MODELCALL_PRIORITY_BACKGROUND: return "background";
        case MODELCALL_PRIORITY_TEXT: return "text";
        case MODELCALL_PRIORITY_INTERACTIVE: return "interactive";
        default: return "priority " + CORE::Int32ToString( priority );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CModelCallContext::CModelCallContext( void )
    : owner()
    , priority( MODELCALL_PRIORITY_TEXT )
    , what()
    , cancel( GUCEF_NULL )
    , queueTimeoutInMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelGatewayPoolSettings::CModelGatewayPoolSettings( void )
    : name()
    , urls()
    , slotsPerUrl( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelGatewaySettings::CModelGatewaySettings( void )
    : defaultSlots( 4 )
    , queueTimeoutInMs( 120000 )
    , pools()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelGatewayPoolStatus::CModelGatewayPoolStatus( void )
    : name()
    , endpoints( 0 )
    , slots( 0 )
    , running( 0 )
    , waiting( 0 )
    , waitingPerPriority()
    , served( 0 )
    , timedOut( 0 )
    , cancelled( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelGatewayLease::CModelGatewayLease( void )
    : poolName()
    , url()
    , m_pool( GUCEF_NULL )
    , m_endpoint( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CModelGatewayLease::IsHeld( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_pool;
}

/*-------------------------------------------------------------------------*/

CModelGateway::SPool::SPool( void )
    : name()
    , endpoints()
    , queue()
    , served( 0 )
    , timedOut( 0 )
    , cancelled( 0 )
{GUCEF_TRACE;

    queue.SetOrder( CORE::CTicketQueue::ORDER_FAIR );
}

/*-------------------------------------------------------------------------*/

CModelGateway::CModelGateway( void )
    : m_settings()
    , m_pools()
    , m_byName()
    , m_byUrl()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelGateway::CModelGateway( const CModelGatewaySettings& settings )
    : m_settings( settings )
    , m_pools()
    , m_byName()
    , m_byUrl()
    , m_lock()
{GUCEF_TRACE;

    if ( 0 == m_settings.defaultSlots )
        m_settings.defaultSlots = 1;
    ApplySettings();
}

/*-------------------------------------------------------------------------*/

CModelGateway::~CModelGateway()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_pools.size(); ++i )
        GUCEF_DELETE m_pools[ i ];
    m_pools.clear();
}

/*-------------------------------------------------------------------------*/

const CModelGatewaySettings&
CModelGateway::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelGateway::UrlKeyOf( const CORE::CString& url )
{GUCEF_TRACE;

    std::string key = url.Lowercase().STL_String();
    while ( !key.empty() && '/' == key[ key.size() - 1 ] )
        key.erase( key.size() - 1 );
    return CORE::CString( key );
}

/*-------------------------------------------------------------------------*/

CModelGateway::SPool*
CModelGateway::AddPool( const CORE::CString& name, const CORE::CString::StringVector& urls, UInt32 slotsPerUrl )
{GUCEF_TRACE;

    // with the lock held
    SPool* pool = GUCEF_NEW SPool();
    pool->name = name;
    UInt32 capacity = 0;
    for ( size_t u=0; u<urls.size(); ++u )
    {
        const CORE::CString key = UrlKeyOf( urls[ u ] );
        if ( key.IsNULLOrEmpty() || m_byUrl.end() != m_byUrl.find( key ) )
            continue;
        SEndpoint endpoint;
        endpoint.url = urls[ u ];
        endpoint.slots = slotsPerUrl > 0 ? slotsPerUrl : m_settings.defaultSlots;
        endpoint.inFlight = 0;
        pool->endpoints.push_back( endpoint );
        capacity += endpoint.slots;
        m_byUrl[ key ] = pool;
    }
    pool->queue.SetCapacity( capacity > 0 ? capacity : 1 );
    m_pools.push_back( pool );
    m_byName[ name ] = pool;
    return pool;
}

/*-------------------------------------------------------------------------*/

void
CModelGateway::ApplySettings( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t p=0; p<m_settings.pools.size(); ++p )
    {
        const CModelGatewayPoolSettings& settings = m_settings.pools[ p ];
        if ( settings.name.IsNULLOrEmpty() || settings.urls.empty() || m_byName.end() != m_byName.find( settings.name ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CModelGateway: A pool without a name or URLs, or with the name of another, is left out" );
            continue;
        }
        // a URL is in one pool only: a pool all of whose URLs are in earlier pools would have no server to send to
        bool anyNew = false;
        for ( size_t u=0; u<settings.urls.size() && !anyNew; ++u )
        {
            const CORE::CString key = UrlKeyOf( settings.urls[ u ] );
            anyNew = !key.IsNULLOrEmpty() && m_byUrl.end() == m_byUrl.find( key );
        }
        if ( !anyNew )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CModelGateway: The pool \"" + settings.name + "\" is left out: each of its URLs is empty or in an earlier pool" );
            continue;
        }
        AddPool( settings.name, settings.urls, settings.slotsPerUrl );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelGateway::PoolOf( const CChatModelSettings& settings )
{GUCEF_TRACE;

    const CORE::CString key = UrlKeyOf( settings.baseUrl );
    if ( key.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    MT::CScopeMutex lock( m_lock );
    TPoolMap::iterator i = m_byUrl.find( key );
    if ( i != m_byUrl.end() )
        return (*i).second->name;

    // a server no pool lists: a pool of its own, named after what runs on it
    CORE::CString base = settings.vendor;
    if ( !settings.model.IsNULLOrEmpty() )
        base += " " + settings.model;
    if ( base.IsNULLOrEmpty() )
        base = "model";
    CORE::CString name = base;
    for ( UInt32 n=2; m_byName.end() != m_byName.find( name ); ++n )
        name = base + " " + CORE::UInt32ToString( n );
    CORE::CString::StringVector urls;
    urls.push_back( settings.baseUrl );
    return AddPool( name, urls, 0 )->name;
}

/*-------------------------------------------------------------------------*/

bool
CModelGateway::Acquire( const CORE::CString& poolName, const CModelCallContext& context, CModelGatewayLease& lease, CORE::CString& error )
{GUCEF_TRACE;

    SPool* pool = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        TPoolMap::iterator i = m_byName.find( poolName );
        if ( i != m_byName.end() )
            pool = (*i).second;
    }
    if ( GUCEF_NULL == pool || pool->endpoints.empty() )
    {
        error = "there is no model pool \"" + poolName + "\"";
        return false;
    }

    const UInt32 timeoutInMs = 0 != context.queueTimeoutInMs ? context.queueTimeoutInMs : m_settings.queueTimeoutInMs;
    const UInt64 ticksPerMs = MT::PrecisionTimerResolution() / 1000 > 0 ? MT::PrecisionTimerResolution() / 1000 : 1;
    const UInt64 startedAt = MT::PrecisionTickCount();
    const UInt64 ticket = pool->queue.Join( CORE::CString::Empty, context.what, context.owner, context.priority );
    while ( !pool->queue.TryEnter( ticket ) )
    {
        if ( GUCEF_NULL != context.cancel && context.cancel->IsCancelRequested() )
        {
            pool->queue.Leave( ticket );
            MT::CScopeMutex lock( m_lock );
            ++pool->cancelled;
            error = "cancelled while waiting for the model";
            return false;
        }
        if ( timeoutInMs > 0 && ( MT::PrecisionTickCount() - startedAt ) / ticksPerMs >= timeoutInMs )
        {
            pool->queue.Leave( ticket );
            MT::CScopeMutex lock( m_lock );
            ++pool->timedOut;
            error = "the model is busy: no turn came free within " + CORE::UInt32ToString( ( timeoutInMs + 999 ) / 1000 ) + " seconds";
            return false;
        }
        MT::ThreadDelay( PollIntervalInMs );
    }

    // the queue lets in no more than the slots of all endpoints together, so one of them has a free slot
    MT::CScopeMutex lock( m_lock );
    UInt32 best = 0;
    Int64 bestFree = -1;
    for ( UInt32 e=0; e<(UInt32) pool->endpoints.size(); ++e )
    {
        const Int64 free = (Int64) pool->endpoints[ e ].slots - (Int64) pool->endpoints[ e ].inFlight;
        if ( free > bestFree )
        {
            bestFree = free;
            best = e;
        }
    }
    ++pool->endpoints[ best ].inFlight;
    ++pool->served;
    lease.poolName = pool->name;
    lease.url = pool->endpoints[ best ].url;
    lease.m_pool = pool;
    lease.m_endpoint = best;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CModelGateway::Release( CModelGatewayLease& lease )
{GUCEF_TRACE;

    if ( !lease.IsHeld() )
        return;
    SPool* pool = static_cast< SPool* >( lease.m_pool );
    {
        MT::CScopeMutex lock( m_lock );
        if ( lease.m_endpoint < pool->endpoints.size() && pool->endpoints[ lease.m_endpoint ].inFlight > 0 )
            --pool->endpoints[ lease.m_endpoint ].inFlight;
    }
    pool->queue.Exit();
    lease.m_pool = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CIChatModelPtr
CModelGateway::CreateChatModel( const CModelGatewayPtr& gateway, const CChatModelSettings& settings, const CModelCallContext& context )
{GUCEF_TRACE;

    if ( gateway.IsNULL() )
        return AGENTIC::CreateChatModel( settings );
    if ( !IsKnownChatVendor( settings.vendor ) )
        return CIChatModelPtr();
    return CIChatModelPtr( GUCEF_NEW CGatewayChatModel( gateway, settings, context ) );
}

/*-------------------------------------------------------------------------*/

void
CModelGateway::GetStatus( TModelGatewayPoolStatusVector& status ) const
{GUCEF_TRACE;

    status.clear();
    TPoolVector pools;
    {
        MT::CScopeMutex lock( m_lock );
        pools = m_pools;
        for ( size_t p=0; p<m_pools.size(); ++p )
        {
            CModelGatewayPoolStatus entry;
            entry.name = m_pools[ p ]->name;
            entry.endpoints = (UInt32) m_pools[ p ]->endpoints.size();
            for ( size_t e=0; e<m_pools[ p ]->endpoints.size(); ++e )
                entry.slots += m_pools[ p ]->endpoints[ e ].slots;
            entry.served = m_pools[ p ]->served;
            entry.timedOut = m_pools[ p ]->timedOut;
            entry.cancelled = m_pools[ p ]->cancelled;
            status.push_back( entry );
        }
    }
    // the queues have locks of their own: asked without the lock of the gateway
    for ( size_t p=0; p<pools.size(); ++p )
    {
        CORE::CTicketQueue::TEntryVector waiting;
        pools[ p ]->queue.GetEntries( waiting );
        status[ p ].running = pools[ p ]->queue.GetRunning();
        status[ p ].waiting = (UInt32) waiting.size();
        for ( size_t w=0; w<waiting.size(); ++w )
            ++status[ p ].waitingPerPriority[ waiting[ w ].priority ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CModelGateway::IsIdle( void ) const
{GUCEF_TRACE;

    TModelGatewayPoolStatusVector status;
    GetStatus( status );
    for ( size_t p=0; p<status.size(); ++p )
    {
        if ( status[ p ].running > 0 || status[ p ].waiting > 0 )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CModelGateway::DescribeLoad( void ) const
{GUCEF_TRACE;

    TModelGatewayPoolStatusVector status;
    GetStatus( status );
    CORE::CString text;
    for ( size_t p=0; p<status.size(); ++p )
    {
        const CModelGatewayPoolStatus& pool = status[ p ];
        if ( !text.IsNULLOrEmpty() )
            text += "; ";
        text += pool.name + ": ";
        if ( 0 == pool.running && 0 == pool.waiting )
        {
            text += "idle";
            continue;
        }
        text += CORE::UInt32ToString( pool.running ) + " of " + CORE::UInt32ToString( pool.slots ) + " slots busy, " +
                CORE::UInt32ToString( pool.waiting ) + " waiting";
        if ( pool.waiting > 0 )
        {
            CORE::CString parts;
            for ( std::map< Int32, UInt32 >::const_reverse_iterator i = pool.waitingPerPriority.rbegin(); i != pool.waitingPerPriority.rend(); ++i )
            {
                if ( !parts.IsNULLOrEmpty() )
                    parts += ", ";
                parts += CORE::UInt32ToString( (*i).second ) + " " + PriorityName( (*i).first );
            }
            text += " (" + parts + ")";
        }
    }
    return text.IsNULLOrEmpty() ? CORE::CString( "no models used yet" ) : text;
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
