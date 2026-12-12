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

#ifndef GUCEF_AGENTIC_CMODELGATEWAY_H
#define GUCEF_AGENTIC_CMODELGATEWAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <vector>

#ifndef GUCEF_CORE_CTICKETQUEUE_H
#include "gucefCORE_CTicketQueue.h"
#define GUCEF_CORE_CTICKETQUEUE_H
#endif /* GUCEF_CORE_CTICKETQUEUE_H ? */

#include "gucefAGENTIC_CIChatModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Which work gets a slot of a model first: higher goes first */
enum EModelCallPriority
{
    MODELCALL_PRIORITY_BACKGROUND = 0,      /**< work nobody waits for at this moment */
    MODELCALL_PRIORITY_TEXT = 1,            /**< a chat message, a voice message, a lookup for one */
    MODELCALL_PRIORITY_INTERACTIVE = 2      /**< a person listens: the turn of a call */
};

/*-------------------------------------------------------------------------*/

/** Who a model call is for, as the gateway orders and reports it */
class GUCEF_AGENTIC_EXPORT_CPP CModelCallContext
{
    public:

    CORE::CString owner;                            /**< whose turn it is in the fair order: a conversation, a person */
    Int32 priority;                                 /**< EModelCallPriority, or another value: higher goes first */
    CORE::CString what;                             /**< a short description for the logs; never content */
    const WEB::CIHttpClientCancelQuery* cancel;     /**< asked while the call waits and runs; GUCEF_NULL: none. Has to outlive the call */
    UInt32 queueTimeoutInMs;                        /**< the longest wait for a slot; 0: that of the gateway */

    CModelCallContext( void );
};

/*-------------------------------------------------------------------------*/

/** A model server or a group of servers that run the same model, with slots per server */
class GUCEF_AGENTIC_EXPORT_CPP CModelGatewayPoolSettings
{
    public:

    CORE::CString name;                             /**< what the status calls it; never a URL */
    CORE::CString::StringVector urls;               /**< the base URLs (CChatModelSettings::baseUrl) of its servers */
    UInt32 slotsPerUrl;                             /**< calls one server takes at once; 0: the default of the gateway */

    CModelGatewayPoolSettings( void );
};
typedef std::vector< CModelGatewayPoolSettings > TModelGatewayPoolSettingsVector;

/*-------------------------------------------------------------------------*/

class GUCEF_AGENTIC_EXPORT_CPP CModelGatewaySettings
{
    public:

    UInt32 defaultSlots;                            /**< slots of a server that no configured pool lists; at least 1. Default 4 */
    UInt32 queueTimeoutInMs;                        /**< the longest wait for a slot; 0: until the call is cancelled. Default 120000 */
    TModelGatewayPoolSettingsVector pools;

    CModelGatewaySettings( void );
};

/*-------------------------------------------------------------------------*/

/** The load of one pool: counts only */
class GUCEF_AGENTIC_EXPORT_CPP CModelGatewayPoolStatus
{
    public:

    CORE::CString name;
    UInt32 endpoints;
    UInt32 slots;                                   /**< of all its endpoints together */
    UInt32 running;
    UInt32 waiting;
    std::map< Int32, UInt32 > waitingPerPriority;
    UInt64 served;                                  /**< calls that got a slot since the gateway was made */
    UInt64 timedOut;                                /**< calls that gave up waiting */
    UInt64 cancelled;                               /**< calls cancelled while they waited */

    CModelGatewayPoolStatus( void );
};
typedef std::vector< CModelGatewayPoolStatus > TModelGatewayPoolStatusVector;

/*-------------------------------------------------------------------------*/

/** A slot of a pool, from CModelGateway::Acquire() until CModelGateway::Release() */
class GUCEF_AGENTIC_EXPORT_CPP CModelGatewayLease
{
    public:

    CORE::CString poolName;
    CORE::CString url;                              /**< the server the work runs on */

    CModelGatewayLease( void );

    bool IsHeld( void ) const;

    private:

    friend class CModelGateway;

    void* m_pool;
    UInt32 m_endpoint;
};

/*-------------------------------------------------------------------------*/

class CModelGateway;
typedef CORE::CTSharedPtr< CModelGateway, MT::CMutex > CModelGatewayPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The models as a shared resource: every call passes a pool of slots, waits in a fair queue when they are taken,
 *  and runs on the server of the pool with the most free slots.
 *
 *  A pool is a model server, or several that run the same model (CModelGatewaySettings::pools). A call joins the pool
 *  that lists the base URL of its model settings; for any other base URL a pool is made on first use, with the default
 *  slots. Waiting calls are ordered by CORE::CTicketQueue::ORDER_FAIR: priority first, then the owners take turns.
 *  Waiting ends with an error at the queue timeout or when the cancel query of the call says stop.
 *
 *  CreateChatModel() gives a CIChatModel that does all that around each Chat() and ChatStream(); Acquire() and
 *  Release() give the slots to other work (a picture, speech) by the name of a pool.
 *
 *  Thread safe. The lock of the gateway guards the pools and the calls per server; it is a leaf lock, and it is never
 *  held while a ticket queue is called, a model runs or a cancel query is asked. Waiting polls the ticket queue.
 */
class GUCEF_AGENTIC_EXPORT_CPP CModelGateway
{
    public:

    static const UInt32 PollIntervalInMs = 10;

    CModelGateway( void );

    explicit CModelGateway( const CModelGatewaySettings& settings );

    ~CModelGateway();

    const CModelGatewaySettings& GetSettings( void ) const;

    /**
     *  The name of the pool of a model, made when there is none: the configured pool that lists its base URL, or the
     *  pool of that base URL. Empty for settings without a base URL
     */
    CORE::CString PoolOf( const CChatModelSettings& settings );

    /**
     *  Waits for a slot of the pool. Blocks: call it from a worker thread.
     *  @return false with the reason in error: no such pool, the queue timeout passed, or the call was cancelled
     */
    bool Acquire( const CORE::CString& poolName, const CModelCallContext& context, CModelGatewayLease& lease, CORE::CString& error );

    /** Gives a slot back; a lease that is not held is ignored */
    void Release( CModelGatewayLease& lease );

    /**
     *  A model that takes a slot of its pool for every call and gives it back when the call returns, running on the
     *  server of the slot. Without a gateway it is the model of the settings as AGENTIC::CreateChatModel() makes it.
     *  A null pointer for an unknown vendor
     */
    static CIChatModelPtr CreateChatModel( const CModelGatewayPtr& gateway, const CChatModelSettings& settings, const CModelCallContext& context );

    void GetStatus( TModelGatewayPoolStatusVector& status ) const;

    /** Whether nothing runs or waits */
    bool IsIdle( void ) const;

    /** "qwen: 1 of 2 slots busy, 3 waiting (1 interactive, 2 text); claude: idle". Counts only */
    CORE::CString DescribeLoad( void ) const;

    private:

    struct SEndpoint
    {
        CORE::CString url;
        UInt32 slots;
        UInt32 inFlight;
    };

    struct SPool
    {
        CORE::CString name;
        std::vector< SEndpoint > endpoints;
        CORE::CTicketQueue queue;
        UInt64 served;
        UInt64 timedOut;
        UInt64 cancelled;

        SPool( void );
    };
    typedef std::vector< SPool* > TPoolVector;
    typedef std::map< CORE::CString, SPool* > TPoolMap;

    CModelGateway( const CModelGateway& src );
    CModelGateway& operator=( const CModelGateway& src );

    void ApplySettings( void );
    SPool* AddPool( const CORE::CString& name, const CORE::CString::StringVector& urls, UInt32 slotsPerUrl );
    static CORE::CString UrlKeyOf( const CORE::CString& url );

    CModelGatewaySettings m_settings;
    TPoolVector m_pools;                    /**< owned; never removed while the gateway exists, a lease points at one */
    TPoolMap m_byName;
    TPoolMap m_byUrl;                       /**< by UrlKeyOf() */
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CMODELGATEWAY_H ? */
