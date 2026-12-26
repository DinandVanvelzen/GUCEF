/*
 *  gucefMULTIPLAY: GUCEF module providing multiplayer RAD functionality
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#include "gucefMULTIPLAY_CILobbyService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CILobbyService::ServiceConnectedEvent = "GUCEF::MULTIPLAY::CILobbyService::ServiceConnectedEvent";
const CORE::CEvent CILobbyService::ServiceDisconnectedEvent = "GUCEF::MULTIPLAY::CILobbyService::ServiceDisconnectedEvent";
const CORE::CEvent CILobbyService::LobbyJoinedEvent = "GUCEF::MULTIPLAY::CILobbyService::LobbyJoinedEvent";
const CORE::CEvent CILobbyService::ServiceErrorEvent = "GUCEF::MULTIPLAY::CILobbyService::ServiceErrorEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLobbyServiceCapabilities::CLobbyServiceCapabilities( void )
    : m_voting( false )
    , m_relay( false )
    , m_inProgressSpectating( false )
    , m_matchmaking( false )
    , m_chat( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CILobbyService::RegisterEvents( void )
{GUCEF_TRACE;

    ServiceConnectedEvent.Initialize();
    ServiceDisconnectedEvent.Initialize();
    LobbyJoinedEvent.Initialize();
    ServiceErrorEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CILobbyService::CILobbyService( void )
    : CORE::CObservingNotifier()
    , CORE::CIConfigurable()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CILobbyService::~CILobbyService()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CILobbyService::PublishListing( const CGameListingEntry& listing )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobbyService::WithdrawListing( const CORE::CString& listingId )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobbyService::SetRelayOnly( bool relayOnly, CORE::CString& reason )
{GUCEF_TRACE;

    if ( !relayOnly )
        return true;
    reason = "The lobby service does not offer relay-only";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobbyService::IsRelayOnly( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CLobbyResultData::CLobbyResultData( void )
    : TBase()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyResultData::CLobbyResultData( const CILobbyPtr& lobby )
    : TBase( lobby )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyResultData::CLobbyResultData( const CLobbyResultData& src )
    : TBase( src )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyResultData::~CLobbyResultData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyResultData&
CLobbyResultData::operator=( const CLobbyResultData& src )
{GUCEF_TRACE;

    TBase::operator=( src );
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLobbyResultData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLobbyResultData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CLobbyResultData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CLobbyResultData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::MULTIPLAY::CLobbyResultData";
}

/*-------------------------------------------------------------------------*/

bool
CILobbyService::TryGetLobbyFromFuture( const CORE::CFutureResult& future, CILobbyPtr& lobby )
{GUCEF_TRACE;

    if ( future.HasNoFuture() || !future.IsReady() )
        return false;
    CORE::CTaskPtr task = future.GetResult();
    if ( task.IsNULL() || CORE::TASKSTATUS_FINISHED != task->GetTaskStatus() )
        return false;
    const CLobbyResultData* data = CORE::CICloneable::CloneableAs< CLobbyResultData >( task->GetTaskData() );
    if ( GUCEF_NULL == data || data->GetData().IsNULL() )
        return false;
    lobby = data->GetData();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
