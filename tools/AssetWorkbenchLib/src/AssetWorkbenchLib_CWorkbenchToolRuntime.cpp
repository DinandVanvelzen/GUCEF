/*
 *  AssetWorkbenchLib: what the MCP tools of the session of the workbench share while calls of them are under way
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

#ifndef GUCEF_COM_CIMCPTRANSPORT_H
#include "gucefCOM_CIMcpTransport.h"
#define GUCEF_COM_CIMCPTRANSPORT_H
#endif /* GUCEF_COM_CIMCPTRANSPORT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H
#include "AssetWorkbenchLib_CWorkbenchAutomationInbox.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONINBOX_H ? */

#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchToolRuntime::SSettings::SSettings( void )
    : host( "gui" )
    , groups()
    , inboxWaitMs( 5000 )
    , seatIdleMs( 600000 )
    , defaultWaitMs( 20000 )
    , maxWaitMs( 60000 )
    , maxBriefItems( 10 )
    , jobTimeoutMs( 900000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchToolRuntime::SOpenAsset::SOpenAsset( void )
    : vfsPath()
    , storeAssetId()
    , storePackId()
    , stage()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchToolRuntime::SRegion::SRegion( void )
    : id()
    , revision( 0 )
    , code()
    , mesh( 0 )
    , subMesh( 0 )
    , vertexCount( 0 )
    , nearestBone()
    , vertices()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        centroid[ i ] = 0.0;
        farPoint[ i ] = 0.0;
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchToolRuntime::CWorkbenchToolRuntime( const ASSETSTORE::TAssetStoreServicePtr& service, const ASSETSTORE::CAssetToolSetSettings& toolSettings,
                                              const SSettings& settings, CWorkbenchAutomationInbox* inbox )
    : m_context( service, toolSettings )
    , m_settings( settings )
    , m_inbox( inbox )
    , m_closed( false )
    , m_tools()
    , m_openAsset()
    , m_storeAssetOpenId()
    , m_storeAssetOpen()
    , m_lock()
    , m_seated( false )
    , m_seatChannel( 0 )
    , m_seatClient()
    , m_seatLastWriteMs( 0 )
    , m_regions()
    , m_selectedRegion()
    , m_jobBridge( GUCEF_NULL )
    , m_jobTaskTypeName()
    , m_jobs()
    , m_changeSet()
    , m_sessionHost( GUCEF_NULL )
{GUCEF_TRACE;

    m_context.GetCallGate().Open();
}

/*-------------------------------------------------------------------------*/

CWorkbenchToolRuntime::~CWorkbenchToolRuntime()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

ASSETSTORE::CAssetToolContext&
CWorkbenchToolRuntime::GetContext( void ) const
{GUCEF_TRACE;

    return m_context;
}

/*-------------------------------------------------------------------------*/

const CWorkbenchToolRuntime::SSettings&
CWorkbenchToolRuntime::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRuntime::IsGroupEnabled( const CORE::CString& group ) const
{GUCEF_TRACE;

    if ( "read" == group )
        return true;
    MT::CScopeMutex lock( m_lock );
    return m_settings.groups.find( group ) != m_settings.groups.end();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetGroupEnabled( const CORE::CString& group, bool enabled )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( enabled )
        m_settings.groups.insert( group );
    else
        m_settings.groups.erase( group );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRuntime::Post( const CWorkbenchAutomationCommand& command )
{GUCEF_TRACE;

    CWorkbenchAutomationInbox* inbox = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_closed )
            return false;
        inbox = m_inbox;
    }
    return GUCEF_NULL != inbox && inbox->Post( command );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::Close( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_closed = true;
    m_inbox = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRuntime::IsClosed( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_closed;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetTool( const CORE::CString& name, const COM::CIMcpToolPtr& tool )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_tools[ name ] = tool;
}

/*-------------------------------------------------------------------------*/

COM::CIMcpToolPtr
CWorkbenchToolRuntime::GetTool( const CORE::CString& name ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TToolMap::const_iterator i = m_tools.find( name );
    return i == m_tools.end() ? COM::CIMcpToolPtr() : (*i).second;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::ClearTools( void )
{GUCEF_TRACE;

    TToolMap tools;
    {
        MT::CScopeMutex lock( m_lock );
        tools.swap( m_tools );
    }
    // the tools go outside the lock: the last of them may take the runtime with it
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetOpenAsset( const SOpenAsset& asset )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_openAsset = asset;
}

/*-------------------------------------------------------------------------*/

CWorkbenchToolRuntime::SOpenAsset
CWorkbenchToolRuntime::GetOpenAsset( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_openAsset;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRuntime::IsGroupInForce( const CORE::CString& group ) const
{GUCEF_TRACE;

    return IsGroupEnabled( group ) || m_context.GetExposure().IsGroupEnabled( group );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetSessionHost( CIWorkbenchSessionHost* host )
{GUCEF_TRACE;

    m_sessionHost = host;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchSessionHost*
CWorkbenchToolRuntime::GetSessionHost( void ) const
{GUCEF_TRACE;

    return m_sessionHost;
}

/*-------------------------------------------------------------------------*/

UInt64
CWorkbenchToolRuntime::GetSeatId( const CORE::CString& transportName, UInt64 channelId, const CORE::CString& clientName )
{GUCEF_TRACE;

    if ( COM::CIMcpTransport::StreamableHttpTransportName != transportName )
        return channelId;
    // FNV-1a of the name, in the upper half of the range, which channel ids do not reach
    UInt64 hash = 14695981039346656037ULL;
    const char* text = clientName.C_String();
    for ( UInt32 i=0; i+1<clientName.ByteSize(); ++i )
    {
        hash ^= (UInt64) (UInt8) text[ i ];
        hash *= 1099511628211ULL;
    }
    return hash | 0x8000000000000000ULL;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRuntime::ReleaseSeatByUser( void )
{GUCEF_TRACE;

    if ( !m_seated )
        return false;
    m_seated = false;
    m_seatClient.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRuntime::TakeSeat( UInt64 seatId, const CORE::CString& clientName, UInt64 nowMs, CORE::CString& holder )
{GUCEF_TRACE;

    if ( m_seated && m_seatChannel != seatId && nowMs - m_seatLastWriteMs < (UInt64) m_settings.seatIdleMs )
    {
        holder = m_seatClient;
        return false;
    }
    m_seated = true;
    m_seatChannel = seatId;
    m_seatClient = clientName;
    m_seatLastWriteMs = nowMs;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::ReleaseSeat( UInt64 seatId )
{GUCEF_TRACE;

    if ( m_seated && m_seatChannel == seatId )
    {
        m_seated = false;
        m_seatClient.Clear();
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRuntime::HasSeat( UInt64& seatId, CORE::CString& clientName ) const
{GUCEF_TRACE;

    seatId = m_seatChannel;
    clientName = m_seatClient;
    return m_seated;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetRegions( const GUCEF::vector< SRegion >& regions )
{GUCEF_TRACE;

    m_regions = regions;
}

/*-------------------------------------------------------------------------*/

const CWorkbenchToolRuntime::SRegion*
CWorkbenchToolRuntime::FindRegion( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_regions.size(); ++i )
        if ( m_regions[ i ].id == id )
            return &m_regions[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetSelectedRegion( const CORE::CString& id )
{GUCEF_TRACE;

    m_selectedRegion = id;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchToolRuntime::GetSelectedRegion( void ) const
{GUCEF_TRACE;

    return m_selectedRegion;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetJobHost( COM::CMcpJobBridge* bridge, const CORE::CString& taskTypeName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_jobBridge = bridge;
    m_jobTaskTypeName = taskTypeName;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::ClearJobHost( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_jobBridge = GUCEF_NULL;
    m_jobTaskTypeName.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolRuntime::GetJobHost( COM::CMcpJobBridge*& bridge, CORE::CString& taskTypeName ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    bridge = m_jobBridge;
    taskTypeName = m_jobTaskTypeName;
    return GUCEF_NULL != m_jobBridge && !m_jobTaskTypeName.IsNULLOrEmpty() && !m_closed;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetChangeSet( const TWorkbenchChangeSetPtr& changeSet )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_changeSet = changeSet;
}

/*-------------------------------------------------------------------------*/

TWorkbenchChangeSetPtr
CWorkbenchToolRuntime::GetChangeSet( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_changeSet;
}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTable&
CWorkbenchToolRuntime::GetJobs( void ) const
{GUCEF_TRACE;

    return m_jobs;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolRuntime::SetStoreAssetOpen( const CORE::CString& id, const TWorkbenchStoreAssetOpenPtr& open )
{GUCEF_TRACE;

    m_storeAssetOpenId = id;
    m_storeAssetOpen = open;
}

/*-------------------------------------------------------------------------*/

TWorkbenchStoreAssetOpenPtr
CWorkbenchToolRuntime::GetStoreAssetOpen( const CORE::CString& id ) const
{GUCEF_TRACE;

    return !id.IsNULLOrEmpty() && id == m_storeAssetOpenId ? m_storeAssetOpen : TWorkbenchStoreAssetOpenPtr();
}

/*-------------------------------------------------------------------------*/

UInt64
CWorkbenchToolRuntime::NowMs( void )
{GUCEF_TRACE;

    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : MT::PrecisionTickCount() / ( resolution / 1000 > 0 ? resolution / 1000 : 1 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
