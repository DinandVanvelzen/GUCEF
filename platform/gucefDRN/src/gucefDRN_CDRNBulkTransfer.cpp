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

#include <string.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#include "gucefDRN_CDRNBulkTransfer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Chunks a transfer sends per tick at most on a link that reports no allowance, one with an allowance fills that */
static const UInt32 MaxChunksPerTick = 8;

/** Last byte of OFFER and ACCEPT: the member knows DRN_BULK_PROGRESS and goes on after a repeated OFFER or ACCEPT */
static const UInt8 BulkCanGoOn = 0x01;

/** Completed transfers that are remembered after they were released */
static const UInt32 MaxRememberedTransfers = 64;

/** Block size of the hash task reading a file */
static const UInt32 HashReadSize = 64 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CDRNBulkTransfer::MaxSizeInMemory;
const UInt32 CDRNBulkTransfer::MaxReceivedRanges;
const UInt32 CDRNBulkTransfer::ChunkSize;
const UInt32 CDRNBulkTransfer::MaxTextLength;
const UInt32 CDRNBulkTransfer::WindowThroughHost;
const UInt32 CDRNBulkTransfer::LeastWindowThroughHost;
const UInt32 CDRNBulkTransfer::ProgressInterval;
const UInt32 CDRNBulkTransferManager::MaxIncomingPerMember;
const UInt32 CDRNBulkTransferManager::MaxStoppedPerMember;
const UInt32 CDRNBulkTransferManager::MaxForwardBacklog;
const UInt32 CDRNBulkTransferManager::MaxForwardPackets;
const CORE::CEvent CDRNBulkTransfer::ProgressEvent = "GUCEF::DRN::CDRNBulkTransfer::ProgressEvent";
const CORE::CEvent CDRNBulkTransfer::CompletedEvent = "GUCEF::DRN::CDRNBulkTransfer::CompletedEvent";
const CORE::CEvent CDRNBulkTransfer::FailedEvent = "GUCEF::DRN::CDRNBulkTransfer::FailedEvent";
const CORE::CEvent CDRNBulkTransferManager::IncomingTransferEvent = "GUCEF::DRN::CDRNBulkTransferManager::IncomingTransferEvent";
const CORE::CString CDRNHashTaskConsumer::TaskType = "GUCEF::DRN::CDRNHashTaskConsumer";

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::RegisterEvents( void )
{GUCEF_TRACE;

    ProgressEvent.Initialize();
    CompletedEvent.Initialize();
    FailedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::RegisterEvents( void )
{GUCEF_TRACE;

    IncomingTransferEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransferInfo::CDRNBulkTransferInfo( void )
    : m_peerId( 0 )
    , m_transferId( 0 )
    , m_name()
    , m_size( 0 )
    , m_isIncoming( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNHashTaskData::CDRNHashTaskData( void )
    : CORE::CICloneable()
    , m_fromFile( false )
    , m_filePath()
    , m_data()
    , m_sync( false )
    , m_size( 0 )
    , m_succeeded( false )
{GUCEF_TRACE;

    memset( m_digest, 0, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

CDRNHashTaskData::CDRNHashTaskData( const CDRNHashTaskData& src )
    : CORE::CICloneable( src )
    , m_fromFile( src.m_fromFile )
    , m_filePath( src.m_filePath )
    , m_data( src.m_data )
    , m_sync( src.m_sync )
    , m_size( src.m_size )
    , m_succeeded( src.m_succeeded )
{GUCEF_TRACE;

    memcpy( m_digest, src.m_digest, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

CDRNHashTaskData::~CDRNHashTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CDRNHashTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CDRNHashTaskData( *this );
}

/*-------------------------------------------------------------------------*/

CDRNHashTaskConsumer::CDRNHashTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNHashTaskConsumer::~CDRNHashTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNHashTaskConsumer::OnTaskEnded( CORE::CTaskPtr /* task */, bool /* wasForced */ )
{GUCEF_TRACE;

    // the task data stays: it has the digest for the transfer
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNHashTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------*/

bool
CDRNHashTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    if ( task.IsNULL() )
        return true;
    CDRNHashTaskData* data = static_cast< CDRNHashTaskData* >( task->GetTaskData() );
    if ( GUCEF_NULL == data )
        return true;

    CORE::CSha256 sha;
    data->m_succeeded = false;
    data->m_size = 0;
    if ( data->m_fromFile )
    {
        // to hand a file to storage some systems want it open for writing
        CORE::CFileAccess file( data->m_filePath, data->m_sync ? "r+b" : "rb" );
        if ( !file.Opened() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNHashTask: Cannot open \"" << data->m_filePath << "\"" );
            return true;
        }
        CORE::CDynamicBuffer block( HashReadSize, true );
        while ( !file.Eof() )
        {
            if ( task->IsCancellationRequested() )
                return true;
            UInt32 read = file.Read( block.GetBufferPtr(), 1, HashReadSize );
            if ( 0 == read )
                break;
            sha.Update( block.GetConstBufferPtr(), read );
            data->m_size += read;
        }
        if ( data->m_sync && !file.Sync() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNHashTask: Cannot write \"" << data->m_filePath << "\" to storage" );
            return true;
        }
        file.Close();
    }
    else
    {
        if ( data->m_data.IsNULL() )
            return true;
        sha.Update( data->m_data->GetConstBufferPtr(), data->m_data->GetDataSize() );
        data->m_size = data->m_data->GetDataSize();
    }
    sha.Final( data->m_digest );
    data->m_succeeded = true;
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer::CDRNBulkTransfer( CDRNBulkTransferManager& manager )
    : CDRNApplicationNotifier( manager.GetSession().GetNode() )
    , m_manager( &manager )
    , m_info()
    , m_state( TRANSFERSTATE_OFFERED )
    , m_toFile( false )
    , m_filePath()
    , m_file()
    , m_partial()
    , m_isCheckingTarget( false )
    , m_targetModified()
    , m_data()
    , m_resumeOffset( 0 )
    , m_nextOffset( 0 )
    , m_bytesDone( 0 )
    , m_received()
    , m_progressDue( false )
    , m_hashFuture( CORE::TASKSTATUS_UNDEFINED )
    , m_failureReason()
    , m_chunk()
    , m_isHandedOut( false )
    , m_canGoOn( false )
    , m_confirmedOffset( 0 )
    , m_route()
    , m_sendLimit( 0 )
    , m_allowance( 0 )
    , m_chunksLeft( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    memset( m_sha256, 0, sizeof( m_sha256 ) );
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer::~CDRNBulkTransfer()
{GUCEF_TRACE;

    KeepReceived();
    m_file.Close();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNBulkTransfer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNBulkTransfer";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::Emit( const CORE::CEvent& eventid, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // nobody can observe a transfer that the application does not have, and it can go at any time
    if ( m_isHandedOut )
        EmitToApplication( eventid, eventData );
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer::TTransferState
CDRNBulkTransfer::GetState( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_manager->GetSession().GetNode().GetLock() );
    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::IsFinished( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_manager->GetSession().GetNode().GetLock() );
    return TRANSFERSTATE_COMPLETED == m_state || TRANSFERSTATE_FAILED == m_state;
}

/*-------------------------------------------------------------------------*/

const CDRNBulkTransferInfo&
CDRNBulkTransfer::GetInfo( void ) const
{GUCEF_TRACE;

    return m_info;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBulkTransfer::GetBytesDone( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_manager->GetSession().GetNode().GetLock() );
    return m_bytesDone;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBulkTransfer::GetResumeOffset( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_manager->GetSession().GetNode().GetLock() );
    return m_resumeOffset;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNBulkTransfer::GetFailureReason( void ) const
{GUCEF_TRACE;

    return m_failureReason;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CDRNBulkTransfer::GetReceivedData( void ) const
{GUCEF_TRACE;

    if ( m_data.IsNULL() )
    {
        static const CORE::CDynamicBuffer empty;
        return empty;
    }
    return *m_data;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CDRNBulkTransfer::GetSha256( void ) const
{GUCEF_TRACE;

    return m_sha256;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::StartHashing( void )
{GUCEF_TRACE;

    CDRNHashTaskData taskData;
    taskData.m_fromFile = m_toFile;
    const bool isReceived = m_info.m_isIncoming && m_toFile && !m_isCheckingTarget;
    taskData.m_filePath = isReceived ? m_partial.GetPartPath() : m_filePath;
    taskData.m_sync = isReceived;
    if ( !m_toFile )
        taskData.m_data = m_data;

    CORE::ThreadPoolPtr threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( CORE::CTaskManager::DefaultThreadPoolName );
    if ( threadPool.IsNULL() )
        return false;
    m_hashFuture = threadPool->QueueTask( CDRNHashTaskConsumer::TaskType, &taskData );
    return m_hashFuture.HasAFuture();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::TryTakeHash( UInt8* digest, UInt64& size, bool& ok )
{GUCEF_TRACE;

    ok = false;
    if ( m_hashFuture.HasNoFuture() )
        return true;
    if ( !m_hashFuture.IsReady() )
        return false;
    CORE::CTaskPtr task = m_hashFuture.GetResult();
    m_hashFuture = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    if ( task.IsNULL() )
        return true;
    const CDRNHashTaskData* data = static_cast< const CDRNHashTaskData* >( task->GetTaskData() );
    if ( GUCEF_NULL == data || !data->m_succeeded )
        return true;
    memcpy( digest, data->m_digest, CORE::CSha256::DigestSize );
    size = data->m_size;
    ok = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::Accept( const CORE::CString& targetFilePath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_manager->GetSession().GetNode().GetLock() );
    if ( !m_info.m_isIncoming || TRANSFERSTATE_OFFERED != m_state )
        return false;

    if ( m_manager->IsReceivingInto( targetFilePath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkTransfer: Another transfer is received into \"" << targetFilePath << "\"" );
        return false;
    }
    m_toFile = true;
    m_filePath = targetFilePath;

    // a target that already is the offered content needs no data. What a part file holds goes first
    if ( m_info.m_size > 0 && IsTargetOfSize( m_targetModified ) &&
         0 == CDRNBulkPartialFile::PeekResumeOffset( m_filePath, m_info.m_size, m_sha256 ) )
    {
        m_isCheckingTarget = true;
        if ( StartHashing() )
        {
            m_resumeOffset = 0;
            m_bytesDone = 0;
            m_state = TRANSFERSTATE_TRANSFERRING;
            return true;
        }
        m_isCheckingTarget = false;
    }
    return StartReceiving();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::IsTargetOfSize( CORE::CDateTime& modified ) const
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    if ( CORE::DirExists( m_filePath ) || !CORE::GetFileMetaData( m_filePath, metaData ) ||
         !metaData.hasResourceSizeInBytes || metaData.resourceSizeInBytes != m_info.m_size )
        return false;
    modified = metaData.modifiedDateTime;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::FinishTargetCheck( bool hashed, const UInt8* digest, UInt64 size )
{GUCEF_TRACE;

    m_isCheckingTarget = false;
    CORE::CDateTime modified;
    if ( !hashed || size != m_info.m_size || !CORE::CSha256::ConstantTimeEquals( digest, m_sha256, CORE::CSha256::DigestSize ) ||
         !IsTargetOfSize( modified ) || !( modified == m_targetModified ) )
    {
        StartReceiving();
        return;
    }
    // a record without its part file says nothing: a process that ended right after a rename leaves one
    const CORE::CString recordPath = CDRNBulkPartialFile::GetRecordPath( m_filePath );
    if ( CORE::FileExists( recordPath ) && !CORE::FileExists( CDRNBulkPartialFile::GetPartPath( m_filePath ) ) )
        CORE::DeleteFile( recordPath );
    m_resumeOffset = size;
    m_bytesDone = size;
    CDRNBulkTransferManager& manager = *m_manager;
    manager.SendCompleted( m_info.m_peerId, m_info.m_transferId, size );
    CORE::TCloneableUInt64 eventData( m_bytesDone );
    Emit( ProgressEvent, &eventData );

    // an observer can cancel the transfer, and release it then
    if ( manager.IsKept( this ) && TRANSFERSTATE_TRANSFERRING == m_state )
        Complete();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::StartReceiving( void )
{GUCEF_TRACE;

    if ( !m_partial.Open( m_filePath, m_info.m_size, m_sha256, m_resumeOffset ) )
    {
        Fail( "cannot write \"" + m_filePath + "\"", true );
        return false;
    }
    m_bytesDone = m_resumeOffset;

    SendAccept( m_resumeOffset );
    m_state = TRANSFERSTATE_TRANSFERRING;
    if ( m_bytesDone >= m_info.m_size )
    {
        m_partial.Close();
        m_state = TRANSFERSTATE_VERIFYING;
        if ( !StartHashing() )
            Fail( "cannot hash what arrived", true );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::Accept( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_manager->GetSession().GetNode().GetLock() );
    if ( !m_info.m_isIncoming || TRANSFERSTATE_OFFERED != m_state )
        return false;
    if ( m_info.m_size > MaxSizeInMemory )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkTransfer: \"" << m_info.m_name << "\" has " << m_info.m_size << " bytes, too many to receive into memory" );
        return false;
    }

    m_toFile = false;
    if ( m_data.IsNULL() )
        m_data = TDRNBulkDataPtr( GUCEF_NEW CORE::CDynamicBuffer() );
    m_data->SetDataSize( 0 );
    m_resumeOffset = 0;
    m_bytesDone = 0;
    SendAccept( 0 );
    m_state = TRANSFERSTATE_TRANSFERRING;
    if ( 0 == m_info.m_size )
    {
        m_state = TRANSFERSTATE_VERIFYING;
        if ( !StartHashing() )
            Fail( "cannot hash what arrived", true );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::Reject( const CORE::CString& reason )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_manager->GetSession().GetNode().GetLock() );
    if ( !m_info.m_isIncoming || TRANSFERSTATE_OFFERED != m_state )
        return;
    Fail( reason.IsNULLOrEmpty() ? CORE::CString( "rejected" ) : reason, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::Cancel( const CORE::CString& reason )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_manager->GetSession().GetNode().GetLock() );
    if ( TRANSFERSTATE_COMPLETED == m_state || TRANSFERSTATE_FAILED == m_state )
        return;
    Fail( reason.IsNULLOrEmpty() ? CORE::CString( "cancelled" ) : reason, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::Fail( const CORE::CString& reason, bool tellPeer )
{GUCEF_TRACE;

    if ( TRANSFERSTATE_COMPLETED == m_state || TRANSFERSTATE_FAILED == m_state )
        return;
    m_state = TRANSFERSTATE_FAILED;
    m_failureReason = reason;
    KeepReceived();
    m_file.Close();
    if ( tellPeer )
    {
        const UInt32 localPeerId = m_manager->GetSession().GetLocalPeerId();
        m_manager->SendCancel( m_info.m_peerId, localPeerId, m_info.m_isIncoming ? m_info.m_peerId : localPeerId, m_info.m_transferId, reason );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkTransfer: \"" << m_info.m_name << "\" " << ( m_info.m_isIncoming ? "from " : "to " ) << m_info.m_peerId << " failed: " << reason );
    CORE::TCloneableString eventData( reason );
    Emit( FailedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::Complete( void )
{GUCEF_TRACE;

    m_state = TRANSFERSTATE_COMPLETED;
    m_file.Close();
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNBulkTransfer: \"" << m_info.m_name << "\" " << ( m_info.m_isIncoming ? "from " : "to " ) << m_info.m_peerId << " completed, " << m_info.m_size << " bytes" );
    Emit( CompletedEvent );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::KeepReceived( void )
{GUCEF_TRACE;

    if ( m_partial.IsOpen() )
    {
        m_partial.Keep( GetReceivedPrefix() );
        m_partial.Close();
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::Verify( bool hashed, const UInt8* digest, UInt64 size )
{GUCEF_TRACE;

    if ( !hashed )
    {
        // nothing is known about what arrived: it stays for a next transfer
        Fail( "cannot read what arrived", true );
        return;
    }
    const bool match = size == m_info.m_size && CORE::CSha256::ConstantTimeEquals( digest, m_sha256, CORE::CSha256::DigestSize );
    if ( m_toFile )
    {
        if ( !match )
        {
            m_partial.Discard();
        }
        else
        if ( !m_partial.Publish() )
        {
            Fail( "cannot put the file in place at \"" + m_filePath + "\"", true );
            return;
        }
    }
    const UInt8 body = match ? 1 : 0;
    m_manager->Send( m_info.m_peerId, DRN_LANE_RELIABLE_ORDERED, DRN_BULK_DONE, m_info.m_peerId, m_info.m_transferId, &body, 1 );
    if ( match )
        Complete();
    else
        Fail( "what arrived has another hash", false );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::ReadSource( UInt64 offset, UInt32 size, CORE::CDynamicBuffer& dest )
{GUCEF_TRACE;
    dest.SetDataSize( 0 );
    if ( !m_toFile )
    {
        if ( m_data.IsNULL() || offset + size > m_data->GetDataSize() )
            return false;
        dest.CopyFrom( size, m_data->GetConstBufferPtr( (UInt32) offset ) );
        return true;
    }
    if ( !m_file.Opened() && !m_file.Open( m_filePath, "rb" ) )
        return false;
    if ( 0 != m_file.Setpos( offset ) )
        return false;
    if ( dest.GetBufferSize() < size )
        dest.SetBufferSize( size, false );
    UInt32 read = m_file.Read( dest.GetBufferPtr(), 1, size );
    dest.SetDataSize( read );
    return read == size;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::PrepareSending( UInt32 windowThroughHost )
{GUCEF_TRACE;

    if ( TRANSFERSTATE_TRANSFERRING != m_state || m_info.m_isIncoming )
        return;
    m_allowance = m_manager->GetFileAllowance( m_info.m_peerId );
    m_chunksLeft = 0 == m_allowance ? MaxChunksPerTick : GUCEF_UINT32MAX;
    m_sendLimit = m_canGoOn && m_manager->IsThroughHost( m_info.m_peerId ) ? m_confirmedOffset + windowThroughHost : GUCEF_UINT64MAX;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransfer::SendChunk( void )
{GUCEF_TRACE;

    // false: nothing more goes in this tick
    if ( TRANSFERSTATE_TRANSFERRING != m_state || m_info.m_isIncoming )
        return false;
    if ( m_nextOffset < m_info.m_size )
    {
        if ( 0 == m_chunksLeft || m_nextOffset >= m_sendLimit || !m_manager->HasRoom( m_info.m_peerId, m_allowance ) )
            return false;
        UInt64 left = m_info.m_size - m_nextOffset;
        UInt32 size = left < ChunkSize ? (UInt32) left : ChunkSize;
        if ( !ReadSource( m_nextOffset, size, m_chunk ) )
        {
            Fail( "cannot read the source", true );
            return false;
        }
        m_manager->m_txBuffer.SetDataSize( 0 );
        CDRNWireWriter writer( m_manager->m_txBuffer );
        writer.WriteVarUInt64( m_nextOffset );
        writer.WriteBytes( m_chunk.GetConstBufferPtr(), size );
        if ( !m_manager->Send( m_info.m_peerId, DRN_LANE_RELIABLE_UNORDERED, DRN_BULK_CHUNK, m_manager->GetSession().GetLocalPeerId(), m_info.m_transferId,
                               m_manager->m_txBuffer.GetConstBufferPtr(), writer.GetOffset() ) )
            return false;
        --m_chunksLeft;
        m_nextOffset += size;
        m_bytesDone = m_nextOffset;
        m_progressDue = true;
    }
    if ( m_nextOffset < m_info.m_size )
        return true;

    // everything went out: the receiver confirms with DONE once it checked the hash
    m_file.Close();
    m_state = TRANSFERSTATE_VERIFYING;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::EmitProgress( void )
{GUCEF_TRACE;

    if ( !m_progressDue )
        return;
    m_progressDue = false;
    CORE::TCloneableUInt64 eventData( m_bytesDone );
    Emit( ProgressEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::SendOffer( void )
{GUCEF_TRACE;

    m_manager->m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_manager->m_txBuffer );
    writer.WriteString( m_info.m_name );
    writer.WriteVarUInt64( m_info.m_size );
    writer.WriteBytes( m_sha256, sizeof( m_sha256 ) );
    writer.WriteUInt8( BulkCanGoOn );
    m_manager->Send( m_info.m_peerId, DRN_LANE_RELIABLE_ORDERED, DRN_BULK_OFFER, m_manager->GetSession().GetLocalPeerId(), m_info.m_transferId,
                     m_manager->m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::SendAccept( UInt64 offset )
{GUCEF_TRACE;

    UInt8 body[ 16 ];
    UInt32 bodySize = CDRNWireWriter::EncodeVarUInt64( offset, body );
    body[ bodySize++ ] = BulkCanGoOn;
    m_confirmedOffset = offset;
    m_manager->Send( m_info.m_peerId, DRN_LANE_RELIABLE_ORDERED, DRN_BULK_ACCEPT, m_info.m_peerId, m_info.m_transferId, body, bodySize );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBulkTransfer::GetReceivedPrefix( void ) const
{GUCEF_TRACE;

    return !m_received.empty() && m_received[ 0 ].begin <= m_resumeOffset ? m_received[ 0 ].end : m_resumeOffset;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::SendState( void )
{GUCEF_TRACE;

    // receiver: what the sender may have missed. What it does not know of stays unanswered until there is something to say
    switch ( m_state )
    {
        case TRANSFERSTATE_TRANSFERRING:
        {
            // while the target is hashed it is not known where to begin
            if ( !m_isCheckingTarget )
                SendAccept( GetReceivedPrefix() );
            break;
        }
        case TRANSFERSTATE_COMPLETED:
        {
            m_manager->SendCompleted( m_info.m_peerId, m_info.m_transferId, m_info.m_size );
            break;
        }
        case TRANSFERSTATE_FAILED:
        {
            m_manager->SendCancel( m_info.m_peerId, m_manager->GetSession().GetLocalPeerId(), m_info.m_peerId, m_info.m_transferId, m_failureReason );
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::OnRouteChanged( void )
{GUCEF_TRACE;

    // what was under way over the former link, or at the former host, may be lost. The two ends notice it in any order,
    // and the message of the one that notices it last arrives
    if ( m_info.m_isIncoming )
    {
        if ( m_canGoOn )
            SendState();
        return;
    }
    if ( TRANSFERSTATE_OFFERED == m_state || ( m_canGoOn && ( TRANSFERSTATE_TRANSFERRING == m_state || TRANSFERSTATE_VERIFYING == m_state ) ) )
        SendOffer();
}

/*-------------------------------------------------------------------------*/

/** @return how many of the bytes had not arrived before */
UInt64
CDRNBulkTransfer::AddReceivedRange( UInt64 begin, UInt64 end )
{GUCEF_TRACE;

    // chunks arrive nearly in order: the ranges the new one touches are at the end
    size_t last = m_received.size();
    while ( last > 0 && m_received[ last-1 ].begin > end )
        --last;
    size_t first = last;
    UInt64 known = 0;
    CReceivedRange joined;
    joined.begin = begin;
    joined.end = end;
    while ( first > 0 && m_received[ first-1 ].end >= begin )
    {
        --first;
        const CReceivedRange& range = m_received[ first ];
        known += range.end - range.begin;
        if ( range.begin < joined.begin )
            joined.begin = range.begin;
        if ( range.end > joined.end )
            joined.end = range.end;
    }
    if ( first == last )
    {
        m_received.insert( m_received.begin() + first, joined );
    }
    else
    {
        m_received[ first ] = joined;
        m_received.erase( m_received.begin() + first + 1, m_received.begin() + last );
    }
    return ( joined.end - joined.begin ) - known;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::OnChunk( CDRNWireReader& reader )
{GUCEF_TRACE;
    UInt64 offset = 0;
    if ( TRANSFERSTATE_TRANSFERRING != m_state || m_isCheckingTarget || !reader.ReadVarUInt64( offset ) )
        return;
    const UInt8* bytes = reader.GetCurrentPtr();
    UInt32 size = reader.GetRemaining();
    if ( offset < m_resumeOffset || offset > m_info.m_size || size > m_info.m_size - offset )
    {
        Fail( "a chunk outside of the transfer", true );
        return;
    }
    if ( 0 == size )
        return;
    if ( m_toFile )
    {
        if ( !m_partial.Write( offset, bytes, size ) )
        {
            Fail( "cannot write \"" + m_filePath + "\"", true );
            return;
        }
    }
    else
    {
        // offset and size fit 32 bits, see MaxSizeInMemory. What a gap before the chunk skips is zero until it arrives
        if ( m_data.IsNULL() )
            m_data = TDRNBulkDataPtr( GUCEF_NEW CORE::CDynamicBuffer() );
        const UInt32 oldSize = m_data->GetDataSize();
        if ( size != m_data->CopyFrom( (UInt32) offset, size, bytes ) )
        {
            Fail( "no memory for what arrives", true );
            return;
        }
        if ( offset > oldSize )
            memset( static_cast< UInt8* >( m_data->GetBufferPtr() ) + oldSize, 0, (UInt32) offset - oldSize );
    }

    // bytes that arrive again do not count again: the transfer is complete when every byte is there
    m_bytesDone += AddReceivedRange( offset, offset + size );
    if ( m_received.size() > MaxReceivedRanges )
    {
        Fail( "the chunks leave too many gaps", true );
        return;
    }
    m_progressDue = true;

    if ( m_toFile )
    {
        const UInt64 prefix = GetReceivedPrefix();
        if ( prefix >= m_partial.GetKept() + CDRNBulkPartialFile::RecordInterval || m_bytesDone >= m_info.m_size )
        {
            // a disk that takes no more tells here or with a later write, long before the end of a large file
            if ( !m_partial.Keep( prefix ) )
            {
                Fail( "cannot write \"" + m_filePath + "\"", true );
                return;
            }
        }
    }

    if ( m_bytesDone >= m_info.m_size )
    {
        m_partial.Close();
        m_state = TRANSFERSTATE_VERIFYING;
        if ( !StartHashing() )
            Fail( "cannot hash what arrived", true );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::OnMessage( UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    switch ( opcode )
    {
        case DRN_BULK_ACCEPT:
        {
            UInt64 resumeOffset = 0;
            const bool isRepeated = m_canGoOn && ( TRANSFERSTATE_TRANSFERRING == m_state || TRANSFERSTATE_VERIFYING == m_state );
            if ( m_info.m_isIncoming || ( TRANSFERSTATE_OFFERED != m_state && !isRepeated ) || !reader.ReadVarUInt64( resumeOffset ) )
                return;
            UInt8 abilities = 0;
            m_canGoOn = reader.ReadUInt8( abilities ) && 0 != ( abilities & BulkCanGoOn );
            if ( resumeOffset > m_info.m_size )
                resumeOffset = m_info.m_size;
            if ( !isRepeated )
                m_resumeOffset = resumeOffset;
            m_nextOffset = resumeOffset;
            m_confirmedOffset = resumeOffset;
            m_bytesDone = resumeOffset;
            m_state = TRANSFERSTATE_TRANSFERRING;
            if ( m_nextOffset >= m_info.m_size )
                m_state = TRANSFERSTATE_VERIFYING;
            break;
        }
        case DRN_BULK_CHUNK:
        {
            if ( m_info.m_isIncoming )
                OnChunk( reader );
            break;
        }
        case DRN_BULK_PROGRESS:
        {
            UInt64 offset = 0;
            if ( !m_info.m_isIncoming && reader.ReadVarUInt64( offset ) && offset > m_confirmedOffset && offset <= m_nextOffset )
                m_confirmedOffset = offset;
            break;
        }
        case DRN_BULK_DONE:
        {
            UInt8 hashOk = 0;
            if ( m_info.m_isIncoming || TRANSFERSTATE_VERIFYING != m_state || !reader.ReadUInt8( hashOk ) )
                return;
            if ( 0 != hashOk )
                Complete();
            else
                Fail( "the receiver got another hash", false );
            break;
        }
        case DRN_BULK_CANCEL:
        {
            CORE::CString reason;
            CDRNLeadershipProtocol::ReadBoundedString( reader, reason, MaxTextLength );
            Fail( "the other end stopped: " + reason, false );
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransfer::Tick( UInt64 /* nodeNow */ )
{GUCEF_TRACE;
    // the last route counts until there is another one
    CDRNPeerLinkPtr route = m_manager->GetRouteTo( m_info.m_peerId );
    if ( !route.IsNULL() && route.GetPointerAlways() != ( m_route.IsNULL() ? GUCEF_NULL : m_route.GetPointerAlways() ) )
    {
        const bool isFirst = m_route.IsNULL();
        m_route = route;
        if ( !isFirst )
            OnRouteChanged();
    }

    if ( TRANSFERSTATE_HASHING == m_state || ( TRANSFERSTATE_VERIFYING == m_state && m_info.m_isIncoming ) ||
         ( TRANSFERSTATE_TRANSFERRING == m_state && m_isCheckingTarget ) )
    {
        UInt8 digest[ CORE::CSha256::DigestSize ];
        UInt64 size = 0;
        bool ok = false;
        if ( TryTakeHash( digest, size, ok ) )
        {
            if ( TRANSFERSTATE_HASHING == m_state )
            {
                if ( !ok )
                {
                    Fail( "cannot read the source", false );
                    return;
                }
                memcpy( m_sha256, digest, sizeof( m_sha256 ) );
                m_info.m_size = size;
                m_state = TRANSFERSTATE_OFFERED;

                SendOffer();
            }
            else
            if ( m_isCheckingTarget )
            {
                FinishTargetCheck( ok, digest, size );
                return;
            }
            else
            {
                Verify( ok, digest, size );
                return;
            }
        }
    }

    if ( TRANSFERSTATE_TRANSFERRING == m_state && m_info.m_isIncoming && m_canGoOn && m_manager->IsThroughHost( m_info.m_peerId ) )
    {
        const UInt64 prefix = GetReceivedPrefix();
        if ( prefix >= m_confirmedOffset + ProgressInterval )
        {
            UInt8 body[ 16 ];
            const UInt32 bodySize = CDRNWireWriter::EncodeVarUInt64( prefix, body );
            if ( m_manager->Send( m_info.m_peerId, DRN_LANE_RELIABLE_ORDERED, DRN_BULK_PROGRESS, m_info.m_peerId, m_info.m_transferId, body, bodySize ) )
                m_confirmedOffset = prefix;
        }
    }
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransferManager::CDRNBulkTransferManager( CDRNSession& session )
    : CDRNApplicationNotifier( session.GetNode() )
    , CIDRNSessionComponent()
    , m_session( &session )
    , m_transfers()
    , m_nextToSend( 0 )
    , m_retired()
    , m_nextTransferId( 1 )
    , m_completed()
    , m_stopped()
    , m_txBuffer()
    , m_ownWindow()
    , m_window( &m_ownWindow )
{GUCEF_TRACE;

    RegisterEvents();
    CDRNBulkTransfer::RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransferManager::~CDRNBulkTransferManager()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_transfers.size(); ++i )
        GUCEF_DELETE m_transfers[ i ];
    m_transfers.clear();
    for ( UInt32 i=0; i<m_retired.size(); ++i )
        GUCEF_DELETE m_retired[ i ];
    m_retired.clear();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNBulkTransferManager::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNBulkTransferManager";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

CDRNSession&
CDRNBulkTransferManager::GetSession( void ) const
{GUCEF_TRACE;

    return *m_session;
}

/*-------------------------------------------------------------------------*/

UInt8
CDRNBulkTransferManager::GetMessageClass( void ) const
{GUCEF_TRACE;

    return DRN_MSGCLASS_BULK;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::Emit( const CORE::CEvent& eventid, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    EmitToApplication( eventid, eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::Reset( void )
{GUCEF_TRACE;

    // under the node lock: the transfers go with the manager, as the grids and streams of an earlier membership go with
    // the replicator. A transfer that goes lets go of its mail, which waits for a delivery under way on the thread of
    // the application's pulse generator, whose handlers may take the node lock (CDRNApplicationNotifier)
    for ( UInt32 i=0; i<m_transfers.size(); ++i )
    {
        m_transfers[ i ]->KeepReceived();
        m_transfers[ i ]->m_file.Close();
    }
    m_retired.insert( m_retired.end(), m_transfers.begin(), m_transfers.end() );
    m_transfers.clear();
    m_completed.clear();
    m_stopped.clear();
    m_nextTransferId = 1;
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer*
CDRNBulkTransferManager::AddOutgoing( UInt32 toPeerId, const CORE::CString& name )
{GUCEF_TRACE;

    if ( !m_session->IsActive() || toPeerId == m_session->GetLocalPeerId() || !m_session->HasMember( toPeerId ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkTransferManager: Cannot offer \"" << name << "\" to member " << toPeerId );
        return GUCEF_NULL;
    }
    if ( name.ByteSize() > CDRNBulkTransfer::MaxTextLength + 1 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkTransferManager: A name of " << name.ByteSize() << " bytes is too long for a transfer" );
        return GUCEF_NULL;
    }
    CDRNBulkTransfer* transfer = GUCEF_NEW CDRNBulkTransfer( *this );
    transfer->m_isHandedOut = true;
    transfer->m_info.m_peerId = toPeerId;
    transfer->m_info.m_transferId = m_nextTransferId++;
    transfer->m_info.m_name = name;
    transfer->m_info.m_isIncoming = false;
    transfer->m_state = CDRNBulkTransfer::TRANSFERSTATE_HASHING;
    m_transfers.push_back( transfer );
    return transfer;
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer*
CDRNBulkTransferManager::OfferFile( UInt32 toPeerId, const CORE::CString& name, const CORE::CString& filePath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    if ( !CORE::FileExists( filePath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkTransferManager: There is no file \"" << filePath << "\" to offer" );
        return GUCEF_NULL;
    }
    CDRNBulkTransfer* transfer = AddOutgoing( toPeerId, name );
    if ( GUCEF_NULL == transfer )
        return GUCEF_NULL;
    transfer->m_toFile = true;
    transfer->m_filePath = filePath;
    if ( !transfer->StartHashing() )
        transfer->Fail( "cannot hash the source", false );
    return transfer;
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer*
CDRNBulkTransferManager::OfferData( UInt32 toPeerId, const CORE::CString& name, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    // copied without the node lock, so that the node goes on meanwhile
    TDRNBulkDataPtr copy( GUCEF_NEW CORE::CDynamicBuffer() );
    if ( data.GetDataSize() != copy->CopyFrom( data.GetDataSize(), data.GetConstBufferPtr() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkTransferManager: No memory for \"" << name << "\"" );
        return GUCEF_NULL;
    }
    return OfferData( toPeerId, name, copy );
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer*
CDRNBulkTransferManager::OfferData( UInt32 toPeerId, const CORE::CString& name, const TDRNBulkDataPtr& data )
{GUCEF_TRACE;

    if ( data.IsNULL() )
        return GUCEF_NULL;
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    CDRNBulkTransfer* transfer = AddOutgoing( toPeerId, name );
    if ( GUCEF_NULL == transfer )
        return GUCEF_NULL;
    transfer->m_toFile = false;
    transfer->m_data = data;
    if ( !transfer->StartHashing() )
        transfer->Fail( "cannot hash the source", false );
    return transfer;
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer*
CDRNBulkTransferManager::FindTransfer( UInt32 peerId, UInt32 transferId, bool incoming ) const
{GUCEF_TRACE;
    for ( UInt32 i=0; i<m_transfers.size(); ++i )
    {
        CDRNBulkTransfer* transfer = m_transfers[ i ];
        if ( transfer->m_info.m_transferId == transferId && transfer->m_info.m_peerId == peerId && transfer->m_info.m_isIncoming == incoming )
            return transfer;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNBulkTransfer*
CDRNBulkTransferManager::GetIncoming( UInt32 fromPeerId, UInt32 transferId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    CDRNBulkTransfer* transfer = FindTransfer( fromPeerId, transferId, true );
    if ( GUCEF_NULL != transfer )
        transfer->m_isHandedOut = true;
    return transfer;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransferManager::Release( CDRNBulkTransfer* transfer )
{GUCEF_TRACE;

    bool released = false;
    {
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        for ( UInt32 i=0; i<m_transfers.size(); ++i )
        {
            if ( m_transfers[ i ] == transfer )
            {
                if ( CDRNBulkTransfer::TRANSFERSTATE_COMPLETED != transfer->m_state && CDRNBulkTransfer::TRANSFERSTATE_FAILED != transfer->m_state )
                    return false;
                if ( transfer->m_info.m_isIncoming && transfer->m_canGoOn && CDRNBulkTransfer::TRANSFERSTATE_COMPLETED == transfer->m_state )
                {
                    CCompletedTransfer completed;
                    completed.peerId = transfer->m_info.m_peerId;
                    completed.transferId = transfer->m_info.m_transferId;
                    if ( m_completed.size() >= MaxRememberedTransfers )
                        m_completed.erase( m_completed.begin() );
                    m_completed.push_back( completed );
                }
                m_transfers.erase( m_transfers.begin() + i );
                released = true;
                break;
            }
        }
    }

    // without the node lock: the transfer lets go of its mail (CDRNApplicationNotifier)
    if ( released )
        GUCEF_DELETE transfer;
    return released;
}

/*-------------------------------------------------------------------------*/

CDRNPeerLinkPtr
CDRNBulkTransferManager::GetRouteTo( UInt32 peerId ) const
{GUCEF_TRACE;

    CDRNPeerLinkPtr link = m_session->GetLinkToMember( peerId );
    if ( link.IsNULL() && !m_session->IsSequencer() )
        link = m_session->GetLinkToMember( m_session->GetSequencerPeerId() );
    return link;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransferManager::IsThroughHost( UInt32 peerId ) const
{GUCEF_TRACE;

    return !m_session->IsSequencer() && m_session->GetLinkToMember( peerId ).IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::SendCancel( UInt32 toPeerId, UInt32 fromPeerId, UInt32 senderPeerId, UInt32 transferId, const CORE::CString& reason )
{GUCEF_TRACE;

    CDRNPeerLinkPtr link = GetRouteTo( toPeerId );
    if ( link.IsNULL() )
        return;
    m_txBuffer.SetDataSize( 0 );
    CDRNWireWriter writer( m_txBuffer );
    writer.WriteVarUInt32( fromPeerId );
    writer.WriteVarUInt32( toPeerId );
    writer.WriteVarUInt32( senderPeerId );
    writer.WriteVarUInt32( transferId );
    writer.WriteString( reason );
    link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_BULK, DRN_BULK_CANCEL, m_txBuffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransferManager::IsForwardFull( const CDRNPeerLink& target )
{GUCEF_TRACE;

    const UInt64 linkLimit = target.GetSendBacklogLimit() / 2;
    const UInt64 limit = 0 != linkLimit && linkLimit < MaxForwardBacklog ? linkLimit : MaxForwardBacklog;
    return target.GetKeptSendBytes() >= limit || target.GetUnackedCount() >= MaxForwardPackets;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::PassOn( CDRNPeerLink& target, UInt32 fromPeerId, UInt32 toPeerId, UInt32 senderPeerId, UInt32 transferId, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    const std::pair< UInt32, UInt32 > transfer( senderPeerId, transferId );
    TStoppedMap::const_iterator stopped = m_stopped.find( fromPeerId );
    const bool isAnyStopped = stopped != m_stopped.end();
    if ( isAnyStopped && (*stopped).second.find( transfer ) != (*stopped).second.end() )
        return;

    // a sender that does not wait for its receiver fills the memory of the host with what the receiver cannot take yet.
    // Both ends are told once, an answer to every message would wait there as well
    if ( IsForwardFull( target ) )
    {
        if ( isAnyStopped && (*stopped).second.size() >= MaxStoppedPerMember )
            return;
        m_stopped[ fromPeerId ].insert( transfer );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNBulkTransferManager: Transfer " << transferId << " of member " << senderPeerId << " to member " << toPeerId << " is stopped, too much waits for the receiver" );
        const CORE::CString reason = "the receiver is too slow for the sender";
        SendCancel( fromPeerId, toPeerId, senderPeerId, transferId, reason );
        SendCancel( toPeerId, fromPeerId, senderPeerId, transferId, reason );
        return;
    }
    target.Send( message.m_lane, DRN_MSGCLASS_BULK, message.m_opcode, message.m_payload.GetConstBufferPtr(), message.m_payload.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransferManager::Send( UInt32 toPeerId, UInt8 lane, UInt32 opcode, UInt32 senderPeerId, UInt32 transferId, const void* body, UInt32 bodySize )
{GUCEF_TRACE;
    CDRNPeerLinkPtr link = GetRouteTo( toPeerId );
    if ( link.IsNULL() )
        return false;

    UInt8 header[ 24 ];
    UInt32 headerSize = CDRNWireWriter::EncodeVarUInt64( m_session->GetLocalPeerId(), header );
    headerSize += CDRNWireWriter::EncodeVarUInt64( toPeerId, header + headerSize );
    headerSize += CDRNWireWriter::EncodeVarUInt64( senderPeerId, header + headerSize );
    headerSize += CDRNWireWriter::EncodeVarUInt64( transferId, header + headerSize );
    return link->SendGather( lane, DRN_MSGCLASS_BULK, opcode, header, headerSize, body, bodySize );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::SendCompleted( UInt32 toPeerId, UInt32 transferId, UInt64 size )
{GUCEF_TRACE;

    UInt8 accept[ 16 ];
    UInt32 acceptSize = CDRNWireWriter::EncodeVarUInt64( size, accept );
    accept[ acceptSize++ ] = BulkCanGoOn;
    Send( toPeerId, DRN_LANE_RELIABLE_ORDERED, DRN_BULK_ACCEPT, toPeerId, transferId, accept, acceptSize );
    const UInt8 hashOk = 1;
    Send( toPeerId, DRN_LANE_RELIABLE_ORDERED, DRN_BULK_DONE, toPeerId, transferId, &hashOk, 1 );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransferManager::IsReceivingInto( const CORE::CString& filePath ) const
{GUCEF_TRACE;

    const CORE::CString path = CORE::RelativePath( filePath );
    for ( UInt32 i=0; i<m_transfers.size(); ++i )
    {
        const CDRNBulkTransfer& transfer = *m_transfers[ i ];
        if ( transfer.m_info.m_isIncoming && transfer.m_toFile &&
             CDRNBulkTransfer::TRANSFERSTATE_COMPLETED != transfer.m_state && CDRNBulkTransfer::TRANSFERSTATE_FAILED != transfer.m_state &&
             CORE::RelativePath( transfer.m_filePath ) == path )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::SetTransferWindow( const CDRNTransferWindow* window )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    m_window = GUCEF_NULL != window ? window : &m_ownWindow;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBulkTransferManager::GetFileAllowance( UInt32 toPeerId ) const
{GUCEF_TRACE;

    CDRNPeerLinkPtr link = GetRouteTo( toPeerId );
    return link.IsNULL() ? 0 : m_window->GetFileAllowance( *link );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransferManager::HasRoom( UInt32 toPeerId, UInt64 allowance ) const
{GUCEF_TRACE;

    CDRNPeerLinkPtr link = GetRouteTo( toPeerId );
    return !link.IsNULL() && CDRNTransferWindow::HasRoom( *link, allowance );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::SendChunks( void )
{GUCEF_TRACE;

    // those that go through the host share what may wait there
    UInt32 throughHost = 0;
    UInt32 sending = 0;
    for ( UInt32 i=0; i<m_transfers.size(); ++i )
    {
        const CDRNBulkTransfer& transfer = *m_transfers[ i ];
        if ( CDRNBulkTransfer::TRANSFERSTATE_TRANSFERRING != transfer.m_state || transfer.m_info.m_isIncoming )
            continue;
        ++sending;
        if ( IsThroughHost( transfer.m_info.m_peerId ) )
            ++throughHost;
    }
    if ( 0 == sending )
        return;
    UInt32 window = CDRNBulkTransfer::WindowThroughHost / ( throughHost > 0 ? throughHost : 1 );
    window = window > CDRNBulkTransfer::LeastWindowThroughHost ? window : CDRNBulkTransfer::LeastWindowThroughHost;
    for ( UInt32 i=0; i<m_transfers.size(); ++i )
        m_transfers[ i ]->PrepareSending( window );

    // a chunk of each in turn, until a round brought nothing. The next tick goes on after the last one that sent
    UInt32 idle = 0;
    UInt32 i = m_nextToSend;
    while ( idle < m_transfers.size() )
    {
        i = i < m_transfers.size() ? i : 0;
        const CDRNBulkTransfer* transfer = m_transfers[ i ];
        if ( m_transfers[ i ]->SendChunk() )
        {
            idle = 0;
            m_nextToSend = ++i;
        }
        else
        if ( i < m_transfers.size() && transfer == m_transfers[ i ] )
        {
            ++idle;
            ++i;
        }
        // else an observer released it when it failed: another one is in its place
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::OnSessionMessage( CDRNSession& session, CDRNPeerLink& /* link */, UInt32 linkPeerId, const CDRNLinkMessage& message )
{GUCEF_TRACE;

    CDRNWireReader reader( message.m_payload );
    UInt32 fromPeerId = 0;
    UInt32 toPeerId = 0;
    UInt32 senderPeerId = 0;
    UInt32 transferId = 0;
    if ( !reader.ReadVarUInt32( fromPeerId ) || !reader.ReadVarUInt32( toPeerId ) || !reader.ReadVarUInt32( senderPeerId ) || !reader.ReadVarUInt32( transferId ) )
        return;

    // a member speaks for itself, the sequencer passes on what others send
    if ( fromPeerId != linkPeerId && linkPeerId != session.GetSequencerPeerId() )
        return;

    if ( toPeerId != session.GetLocalPeerId() )
    {
        if ( session.IsSequencer() )
        {
            CDRNPeerLinkPtr target = session.GetLinkToMember( toPeerId );
            if ( !target.IsNULL() )
                PassOn( *target, fromPeerId, toPeerId, senderPeerId, transferId, message );
        }
        return;
    }

    bool incoming = senderPeerId != session.GetLocalPeerId();
    if ( incoming && senderPeerId != fromPeerId )
        return;

    if ( DRN_BULK_OFFER == message.m_opcode )
    {
        if ( incoming )
            HandleOffer( senderPeerId, transferId, reader );
        return;
    }

    CDRNBulkTransfer* transfer = FindTransfer( incoming ? senderPeerId : fromPeerId, transferId, incoming );
    if ( GUCEF_NULL != transfer )
        transfer->OnMessage( message.m_opcode, reader );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::HandleOffer( UInt32 senderPeerId, UInt32 transferId, CDRNWireReader& reader )
{GUCEF_TRACE;

    const UInt32 localPeerId = m_session->GetLocalPeerId();
    CORE::CString name;
    UInt64 size = 0;
    UInt8 sha256[ CORE::CSha256::DigestSize ];
    UInt8 abilities = 0;
    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, name, CDRNBulkTransfer::MaxTextLength ) || !reader.ReadVarUInt64( size ) || !reader.ReadBytes( sha256, sizeof( sha256 ) ) )
    {
        SendCancel( senderPeerId, localPeerId, senderPeerId, transferId, "the offer cannot be read" );
        return;
    }
    const bool canGoOn = reader.ReadUInt8( abilities ) && 0 != ( abilities & BulkCanGoOn );

    CDRNBulkTransfer* known = FindTransfer( senderPeerId, transferId, true );
    if ( GUCEF_NULL != known )
    {
        // the sender asks how far it is. Another content under a number that is in use is no transfer
        if ( canGoOn && known->m_canGoOn && size == known->m_info.m_size && 0 == memcmp( sha256, known->m_sha256, sizeof( sha256 ) ) )
            known->SendState();
        return;
    }
    for ( UInt32 i=0; i<m_completed.size(); ++i )
    {
        if ( m_completed[ i ].peerId == senderPeerId && m_completed[ i ].transferId == transferId )
        {
            SendCompleted( senderPeerId, transferId, size );
            return;
        }
    }

    // finished transfers that the application never asked for make room, those it has are its own to release
    UInt32 openCount = 0;
    UInt32 unusedCount = 0;
    size_t oldestUnused = 0;
    for ( size_t i=0; i<m_transfers.size(); ++i )
    {
        const CDRNBulkTransfer& transfer = *m_transfers[ i ];
        if ( !transfer.m_info.m_isIncoming || transfer.m_info.m_peerId != senderPeerId )
            continue;
        if ( CDRNBulkTransfer::TRANSFERSTATE_COMPLETED != transfer.m_state && CDRNBulkTransfer::TRANSFERSTATE_FAILED != transfer.m_state )
        {
            ++openCount;
            continue;
        }
        if ( !transfer.m_isHandedOut && 1 == ++unusedCount )
            oldestUnused = i;
    }
    if ( openCount >= MaxIncomingPerMember )
    {
        SendCancel( senderPeerId, localPeerId, senderPeerId, transferId, "too many transfers are offered at the same time" );
        return;
    }
    if ( openCount + unusedCount >= MaxIncomingPerMember )
    {
        CDRNBulkTransfer* unused = m_transfers[ oldestUnused ];
        m_transfers.erase( m_transfers.begin() + oldestUnused );
        GUCEF_DELETE unused;
    }

    CDRNBulkTransfer* transfer = GUCEF_NEW CDRNBulkTransfer( *this );
    transfer->m_info.m_peerId = senderPeerId;
    transfer->m_info.m_transferId = transferId;
    transfer->m_info.m_isIncoming = true;
    transfer->m_info.m_name = name;
    transfer->m_info.m_size = size;
    transfer->m_canGoOn = canGoOn;
    memcpy( transfer->m_sha256, sha256, sizeof( sha256 ) );
    transfer->m_state = CDRNBulkTransfer::TRANSFERSTATE_OFFERED;
    m_transfers.push_back( transfer );

    CDRNBulkTransferEventData eventData( transfer->m_info );
    Emit( IncomingTransferEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::OnSessionTick( CDRNSession& /* session */, UInt64 nodeNow )
{GUCEF_TRACE;
    for ( UInt32 i=0; i<m_transfers.size(); ++i )
        m_transfers[ i ]->Tick( nodeNow );
    SendChunks();
    for ( UInt32 i=0; i<m_transfers.size(); ++i )
        m_transfers[ i ]->EmitProgress();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBulkTransferManager::IsKept( const CDRNBulkTransfer* transfer ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_transfers.size(); ++i )
        if ( transfer == m_transfers[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** An observer of one that fails can release that one and others: each that is there at the start still gets its turn */
void
CDRNBulkTransferManager::FailAll( const UInt32* peerId, const CORE::CString& reason )
{GUCEF_TRACE;

    const TTransferVector transfers( m_transfers );
    for ( UInt32 i=0; i<transfers.size(); ++i )
        if ( IsKept( transfers[ i ] ) && ( GUCEF_NULL == peerId || transfers[ i ]->m_info.m_peerId == *peerId ) )
            transfers[ i ]->Fail( reason, false );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::OnMemberLeft( CDRNSession& /* session */, UInt32 peerId )
{GUCEF_TRACE;

    m_stopped.erase( peerId );
    FailAll( &peerId, "the member left" );
}

/*-------------------------------------------------------------------------*/

void
CDRNBulkTransferManager::OnSessionClosed( CDRNSession& /* session */ )
{GUCEF_TRACE;

    m_stopped.clear();
    FailAll( GUCEF_NULL, "the session closed" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
