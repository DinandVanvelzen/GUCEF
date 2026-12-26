/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_COM_CMCPJOBINFO_H
#include "gucefCOM_CMcpJobInfo.h"
#define GUCEF_COM_CMCPJOBINFO_H
#endif /* GUCEF_COM_CMCPJOBINFO_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#include "gucefASSETSTORE_CAssetToolContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxPendingChanges = 512;
const UInt32 MaxPendingPerPrincipal = 32;
const UInt32 MaxNonces = 4096;
const Int64 HourMs = 3600000;
const Int64 DayMs = 86400000;
const Int64 MinuteMs = 60000;
const UInt32 MaxAuditNoteRequests = 1024;

bool
IsContentBlock( const COM::CMcpContent& block )
{GUCEF_TRACE;

    return COM::CMcpContent::MCP_CONTENT_IMAGE == block.type ||
           COM::CMcpContent::MCP_CONTENT_AUDIO == block.type ||
           COM::CMcpContent::MCP_CONTENT_RESOURCE == block.type;
}

/** The largest array among the direct children of the node, GUCEF_NULL without one that has entries */
CORE::CDataNode*
FindLargestList( CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNode* largest = GUCEF_NULL;
    UInt32 largestCount = 0;
    CORE::CDataNode::iterator i = node.Begin();
    while ( i != node.End() )
    {
        CORE::CDataNode* child = (*i);
        if ( GUCEF_DATATYPE_ARRAY == child->GetNodeType() )
        {
            const UInt32 count = child->GetNrOfDirectChildNodes();
            if ( count > largestCount )
            {
                largest = child;
                largestCount = count;
            }
        }
        ++i;
    }
    return largest;
}

/** Keeps the first 'keep' entries of an array node */
void
CutList( CORE::CDataNode& list, UInt32 keep )
{GUCEF_TRACE;

    CORE::CDataNode copy( list.GetName(), GUCEF_DATATYPE_ARRAY );
    UInt32 index = 0;
    CORE::CDataNode::iterator i = list.Begin();
    while ( i != list.End() && index < keep )
    {
        copy.AddChild( *(*i) );
        ++index;
        ++i;
    }
    list.Copy( copy );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetToolContext::SContentTag::SContentTag( void )
    : contentIndex( 0 )
    , converterPackId()
    , storePackId()
    , storeAssetId()
    , stage()
    , isDiagram( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetToolContext::CAssetToolContext( const TAssetStoreServicePtr& service, const CAssetToolSetSettings& settings )
    : m_service( service )
    , m_settings( settings )
    , m_exposure()
    , m_redaction()
    , m_gate( m_service.GetPointerAlways() )
    , m_callGate()
    , m_bridge( GUCEF_NULL )
    , m_server( GUCEF_NULL )
    , m_lock()
    , m_writes()
    , m_writeQuotas()
    , m_jobQuotas()
    , m_publishQuotas()
    , m_importQuotas()
    , m_sessionEditQuotas()
    , m_captureQuotas()
    , m_auditNotes()
    , m_auditNoteOrder()
    , m_pending()
    , m_jobPacks()
    , m_jobPackOrder()
    , m_usedNonces()
    , m_nonceOrder()
    , m_unavailableTools()
    , m_confirmation( GUCEF_NULL )
    , m_sheets()
    , m_sheetOrder()
{GUCEF_TRACE;

    m_writes.SetBounds( settings.requestKeyTtlMs, 256, 4096 );
    m_exposure.SetFile( settings.exposureFile );
}

/*-------------------------------------------------------------------------*/

CAssetToolContext::~CAssetToolContext()
{GUCEF_TRACE;

    m_gate.SetService( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CIAssetStoreService&
CAssetToolContext::GetService( void )
{GUCEF_TRACE;

    return *m_service;
}

/*-------------------------------------------------------------------------*/

const TAssetStoreServicePtr&
CAssetToolContext::GetServicePtr( void ) const
{GUCEF_TRACE;

    return m_service;
}

/*-------------------------------------------------------------------------*/

const CAssetToolSetSettings&
CAssetToolContext::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CAssetToolsExposureControl&
CAssetToolContext::GetExposureControl( void )
{GUCEF_TRACE;

    return m_exposure;
}

/*-------------------------------------------------------------------------*/

CAssetToolsExposure
CAssetToolContext::GetExposure( void ) const
{GUCEF_TRACE;

    CAssetToolsExposure exposure = m_exposure.GetState();
    if ( !m_settings.profile.IsNULLOrEmpty() )
        exposure.m_profile = m_settings.profile;
    return exposure;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetToolContext::GetMaxResultBytes( void ) const
{GUCEF_TRACE;

    const UInt32 budget = CAssetToolsProfile::GetMaxResultBytes( GetExposure().m_profile );
    return budget < m_settings.maxResultBytes ? budget : m_settings.maxResultBytes;
}

/*-------------------------------------------------------------------------*/

CAssetToolsRedaction&
CAssetToolContext::GetRedaction( void )
{GUCEF_TRACE;

    return m_redaction;
}

/*-------------------------------------------------------------------------*/

const CAssetContentExposureGate&
CAssetToolContext::GetGate( void ) const
{GUCEF_TRACE;

    return m_gate;
}

/*-------------------------------------------------------------------------*/

COM::CMcpCallGate&
CAssetToolContext::GetCallGate( void )
{GUCEF_TRACE;

    return m_callGate;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::SetConfirmation( CIAssetToolConfirmation* confirmation )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_confirmation = confirmation;
}

/*-------------------------------------------------------------------------*/

CIAssetToolConfirmation*
CAssetToolContext::GetConfirmation( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_confirmation;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::SetJobBridge( COM::CMcpJobBridge* bridge )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_bridge = bridge;
}

/*-------------------------------------------------------------------------*/

COM::CMcpJobBridge*
CAssetToolContext::GetJobBridge( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_bridge;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::SetServer( COM::CMcpServer* server )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_server = server;
}

/*-------------------------------------------------------------------------*/

COM::CMcpServer*
CAssetToolContext::GetServer( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_server;
}

/*-------------------------------------------------------------------------*/

CAssetToolContext::SSheetTarget::SSheetTarget( void )
    : packId()
    , assetPath()
    , stage()
    , profile()
    , storeAssetId()
    , cookTarget()
    , tile( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::IsValidSheetId( const CORE::CString& captureId )
{GUCEF_TRACE;

    const char* bytes = captureId.C_String();
    const UInt32 size = captureId.ByteSize() > 0 ? captureId.ByteSize() - 1 : 0;
    if ( 0 == size || size > 128 )
        return false;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = bytes[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::RememberSheet( const CORE::CString& captureId, const SSheetTarget& target )
{GUCEF_TRACE;

    if ( !IsValidSheetId( captureId ) )
        return;
    MT::CScopeMutex lock( m_lock );
    TSheetMap::iterator known = m_sheets.find( captureId );
    if ( known == m_sheets.end() )
    {
        while ( m_sheetOrder.size() >= MaxKeptSheets )
        {
            m_sheets.erase( m_sheetOrder.front() );
            m_sheetOrder.erase( m_sheetOrder.begin() );
        }
        known = m_sheets.insert( TSheetMap::value_type( captureId, TSheetTargetVector() ) ).first;
        m_sheetOrder.push_back( captureId );
    }
    TSheetTargetVector& targets = (*known).second;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        const SSheetTarget& other = targets[ i ];
        if ( other.packId == target.packId && other.assetPath == target.assetPath && other.stage == target.stage &&
             other.profile == target.profile && other.storeAssetId == target.storeAssetId && other.cookTarget == target.cookTarget && other.tile == target.tile )
            return;
    }
    if ( targets.size() >= MaxTargetsPerSheet )
        targets.erase( targets.begin() );
    targets.push_back( target );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::GetSheetTargets( const CORE::CString& captureId, TSheetTargetVector& targets ) const
{GUCEF_TRACE;

    targets.clear();
    MT::CScopeMutex lock( m_lock );
    TSheetMap::const_iterator known = m_sheets.find( captureId );
    if ( known == m_sheets.end() )
        return false;
    targets = (*known).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::NotifyResourceUpdated( const CORE::CString& uri )
{GUCEF_TRACE;

    COM::CMcpServer* server = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        server = m_server;
    }
    if ( GUCEF_NULL != server )
        server->NotifyResourceUpdated( uri );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetToolContext::GetPageLimit( UInt32 asked ) const
{GUCEF_TRACE;

    const CAssetToolsExposure exposure = GetExposure();
    UInt32 limit = asked;
    if ( 0 == limit )
    {
        const UInt32 budget = CAssetToolsProfile::GetDefaultLimit( exposure.m_profile );
        limit = budget < m_settings.defaultLimit ? budget : m_settings.defaultLimit;
    }
    if ( limit > m_settings.maxLimit )
        limit = m_settings.maxLimit;
    const UInt32 rows = exposure.m_maxRows;
    if ( limit > rows )
        limit = rows;
    return limit > 0 ? limit : 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetToolContext::GetUntrustedTextChars( void ) const
{GUCEF_TRACE;

    const UInt32 exposureChars = m_exposure.GetState().m_maxUntrustedTextChars;
    return exposureChars < m_settings.maxUntrustedTextChars ? exposureChars : m_settings.maxUntrustedTextChars;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::Sha256Hex( const CORE::CString& text )
{GUCEF_TRACE;

    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( text.C_String(), ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ), digest );
    return CORE::ConvertBytesToHexString( digest, CORE::CSha256::DigestSize, false, false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::MakeCommandId( const CORE::CString& subject, const CORE::CString& tool, const CORE::CString& requestKey )
{GUCEF_TRACE;

    if ( requestKey.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return "mcp-" + Sha256Hex( subject + "\n" + tool + "\n" + requestKey ).SubstrToIndex( 40, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::DigestArguments( const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    CORE::CDataNode copy( arguments );
    copy.DelAttribute( "requestKey" );
    copy.DelAttribute( "waitMs" );
    CORE::CString text;
    COM::CJsonRpcEndpoint::ToJsonText( copy, text );
    return Sha256Hex( text );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::MakeHandle( void )
{GUCEF_TRACE;

    UInt8 bytes[ 16 ];
    if ( !CORE::CRandom::GetRandomBytes( bytes, 16 ) )
        return CORE::CString::Empty;
    CORE::CString handle;
    if ( !CORE::Base64UrlEncode( bytes, 16, handle, false ) )
        return CORE::CString::Empty;
    return handle;
}

/*-------------------------------------------------------------------------*/

Int64
CAssetToolContext::NowUtcMs( void )
{GUCEF_TRACE;

    return (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

CORE::TCommandIdempotencyLookup
CAssetToolContext::FindWrite( const CORE::CString& subject, const CORE::CString& tool, const CORE::CString& requestKey,
                              const CORE::CString& digest, CORE::CDataNode& outcome )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_writes.Find( subject, tool + "\n" + requestKey, digest, (UInt64) NowUtcMs(), outcome );
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::StoreWrite( const CORE::CString& subject, const CORE::CString& tool, const CORE::CString& requestKey,
                               const CORE::CString& digest, const CORE::CDataNode& outcome )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_writes.Store( subject, tool + "\n" + requestKey, digest, (UInt64) NowUtcMs(), outcome );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakeQuota( TQuotaMap& quotas, const CORE::CString& subject, UInt32 maximum, Int64 windowMs, CORE::CString& nextAllowed, bool take )
{GUCEF_TRACE;

    const Int64 now = NowUtcMs();
    MT::CScopeMutex lock( m_lock );
    TTimeVector& times = quotas[ subject ];
    TTimeVector kept;
    for ( size_t i=0; i<times.size(); ++i )
        if ( times[ i ] > now - windowMs )
            kept.push_back( times[ i ] );
    times = kept;
    // a maximum of 0 is no maximum; the uses are counted either way, so that a maximum set later knows them
    if ( maximum > 0 && times.size() >= maximum )
    {
        nextAllowed = COM::CMcpJobInfo::UnixEpochUtcMsToText( times[ times.size() - maximum ] + windowMs );
        return false;
    }
    if ( take )
        times.push_back( now );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakeWriteQuota( const CORE::CString& subject, CORE::CString& nextAllowed )
{GUCEF_TRACE;

    return TakeQuota( m_writeQuotas, subject, m_exposure.GetState().m_maxWritesPerHour, HourMs, nextAllowed );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakeJobQuota( const CORE::CString& subject, CORE::CString& nextAllowed )
{GUCEF_TRACE;

    return TakeQuota( m_jobQuotas, subject, m_exposure.GetState().m_maxJobsPerDay, DayMs, nextAllowed );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakePublishQuota( const CORE::CString& subject, CORE::CString& nextAllowed )
{GUCEF_TRACE;

    return TakeQuota( m_publishQuotas, subject, m_exposure.GetState().m_maxPublishesPerDay, DayMs, nextAllowed );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::DescribePackForPerson( const CORE::CString& packId )
{GUCEF_TRACE;

    CAssetPackRecord pack;
    if ( GetServicePtr().IsNULL() || ASSETSTORE_STATUS_OK != GetService().GetPack( packId, pack ) || pack.m_title.IsNULLOrEmpty() )
        return packId;
    return "\"" + pack.m_title.SubstrToIndex( 60, true ) + "\" (" + CORE::ToString( pack.m_assetCount ) + " assets, " + packId + ")";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::DescribeAssetForPerson( const CORE::CString& assetId )
{GUCEF_TRACE;

    CAssetRecord asset;
    if ( GetServicePtr().IsNULL() || ASSETSTORE_STATUS_OK != GetService().GetAsset( assetId, asset ) || asset.m_name.IsNULLOrEmpty() )
        return assetId;
    CAssetPackRecord pack;
    const bool packed = ASSETSTORE_STATUS_OK == GetService().GetPack( asset.m_packId, pack ) && !pack.m_title.IsNULLOrEmpty();
    return "\"" + asset.m_name.SubstrToIndex( 60, true ) + "\"" +
           ( packed ? " of \"" + pack.m_title.SubstrToIndex( 60, true ) + "\"" : CORE::CString::Empty ) + " (" + assetId + ")";
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::HasPublishQuota( const CORE::CString& subject, CORE::CString& nextAllowed )
{GUCEF_TRACE;

    return TakeQuota( m_publishQuotas, subject, m_exposure.GetState().m_maxPublishesPerDay, DayMs, nextAllowed, false );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakeImportQuota( const CORE::CString& subject, CORE::CString& nextAllowed )
{GUCEF_TRACE;

    return TakeQuota( m_importQuotas, subject, m_exposure.GetState().m_maxImportsPerDay, DayMs, nextAllowed );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakeSessionEditQuota( const CORE::CString& subject, CORE::CString& nextAllowed )
{GUCEF_TRACE;

    return TakeQuota( m_sessionEditQuotas, subject, m_exposure.GetState().m_maxSessionEditsPerHour, HourMs, nextAllowed );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakeCaptureQuota( const CORE::CString& subject, CORE::CString& nextAllowed )
{GUCEF_TRACE;

    return TakeQuota( m_captureQuotas, subject, m_exposure.GetState().m_maxCapturesPerMinute, MinuteMs, nextAllowed );
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::AddAuditNote( const COM::CMcpRequestContext& request, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    const CORE::CString key = CORE::ToString( request.GetChannelId() ) + "\n" + request.GetRequestId().AsString( CORE::CString::Empty, true );
    MT::CScopeMutex lock( m_lock );
    TNoteMap::iterator i = m_auditNotes.find( key );
    if ( i == m_auditNotes.end() )
    {
        // the notes of requests whose record never came (an in-process call without a record) go first
        while ( m_auditNoteOrder.size() >= MaxAuditNoteRequests )
        {
            m_auditNotes.erase( m_auditNoteOrder.front() );
            m_auditNoteOrder.erase( m_auditNoteOrder.begin() );
        }
        m_auditNoteOrder.push_back( key );
        i = m_auditNotes.insert( TNoteMap::value_type( key, CORE::CString::StringMap() ) ).first;
    }
    (*i).second[ name ] = value;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakeAuditNotes( UInt64 channelId, const CORE::CString& requestId, CORE::CString::StringMap& notes )
{GUCEF_TRACE;

    const CORE::CString key = CORE::ToString( channelId ) + "\n" + requestId;
    MT::CScopeMutex lock( m_lock );
    TNoteMap::iterator i = m_auditNotes.find( key );
    if ( i == m_auditNotes.end() )
        return false;
    notes = (*i).second;
    m_auditNotes.erase( i );
    for ( size_t o=0; o<m_auditNoteOrder.size(); ++o )
    {
        if ( m_auditNoteOrder[ o ] == key )
        {
            m_auditNoteOrder.erase( m_auditNoteOrder.begin() + o );
            break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::AddPendingChange( const CORE::CString& subject, const CORE::CString& tool, const CORE::CString& digest,
                                     const CORE::CDataNode& payload, Int64& expiresUtcMs )
{GUCEF_TRACE;

    const CORE::CString token = MakeHandle();
    if ( token.IsNULLOrEmpty() )
        return token;
    const Int64 now = NowUtcMs();
    MT::CScopeMutex lock( m_lock );

    // expired previews go, then the oldest of the principal and in total when a bound is reached
    CORE::CString oldestOfSubject;
    Int64 oldestOfSubjectTime = 0;
    UInt32 ofSubject = 0;
    CORE::CString oldest;
    Int64 oldestTime = 0;
    TPendingMap::iterator i = m_pending.begin();
    while ( i != m_pending.end() )
    {
        if ( (*i).second.expiresUtcMs <= now )
        {
            m_pending.erase( i++ );
            continue;
        }
        if ( (*i).second.subject == subject )
        {
            ++ofSubject;
            if ( oldestOfSubject.IsNULLOrEmpty() || (*i).second.expiresUtcMs < oldestOfSubjectTime )
            {
                oldestOfSubject = (*i).first;
                oldestOfSubjectTime = (*i).second.expiresUtcMs;
            }
        }
        if ( oldest.IsNULLOrEmpty() || (*i).second.expiresUtcMs < oldestTime )
        {
            oldest = (*i).first;
            oldestTime = (*i).second.expiresUtcMs;
        }
        ++i;
    }
    if ( ofSubject >= MaxPendingPerPrincipal && !oldestOfSubject.IsNULLOrEmpty() )
        m_pending.erase( oldestOfSubject );
    else
    if ( m_pending.size() >= MaxPendingChanges && !oldest.IsNULLOrEmpty() )
        m_pending.erase( oldest );

    SPending pending;
    pending.subject = subject;
    pending.tool = tool;
    pending.digest = digest;
    pending.payload = payload;
    pending.expiresUtcMs = now + (Int64) m_settings.changeTokenTtlMs;
    m_pending[ token ] = pending;
    expiresUtcMs = pending.expiresUtcMs;
    return token;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::TakePendingChange( const CORE::CString& token, const CORE::CString& subject, const CORE::CString& tool,
                                      const CORE::CString& digest, CORE::CDataNode& payload, CORE::CString& problem )
{GUCEF_TRACE;

    const Int64 now = NowUtcMs();
    MT::CScopeMutex lock( m_lock );
    TPendingMap::iterator i = m_pending.find( token );
    if ( i == m_pending.end() )
    {
        problem = "the change token is not known: it was used, it expired, or it was never given. Make a new preview";
        return false;
    }
    if ( (*i).second.expiresUtcMs <= now )
    {
        m_pending.erase( i );
        problem = "the change token expired. Make a new preview";
        return false;
    }
    if ( (*i).second.subject != subject )
    {
        problem = "the change token is not known: it was used, it expired, or it was never given. Make a new preview";
        return false;
    }
    if ( (*i).second.tool != tool || (*i).second.digest != digest )
    {
        problem = "the change token belongs to a preview with other arguments. Apply with the arguments of the preview, or make a new preview";
        return false;
    }
    payload = (*i).second.payload;
    m_pending.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::RememberJobPack( const CORE::CString& jobId, const CORE::CString& packId )
{GUCEF_TRACE;

    if ( jobId.IsNULLOrEmpty() || packId.IsNULLOrEmpty() )
        return;
    MT::CScopeMutex lock( m_lock );
    if ( m_jobPacks.end() == m_jobPacks.find( jobId ) )
        m_jobPackOrder.push_back( jobId );
    m_jobPacks[ jobId ] = packId;
    if ( m_jobPackOrder.size() > MaxNonces )
    {
        m_jobPacks.erase( m_jobPackOrder[ 0 ] );
        m_jobPackOrder.erase( m_jobPackOrder.begin() );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::GetJobPack( const CORE::CString& jobId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString::StringMap::const_iterator i = m_jobPacks.find( jobId );
    return i != m_jobPacks.end() ? (*i).second : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::UseConfirmationNonce( const CORE::CString& nonce )
{GUCEF_TRACE;

    if ( nonce.IsNULLOrEmpty() )
        return false;
    MT::CScopeMutex lock( m_lock );
    if ( m_usedNonces.end() != m_usedNonces.find( nonce ) )
        return false;
    m_usedNonces.insert( nonce );
    m_nonceOrder.push_back( nonce );
    if ( m_nonceOrder.size() > MaxNonces )
    {
        m_usedNonces.erase( m_nonceOrder[ 0 ] );
        m_nonceOrder.erase( m_nonceOrder.begin() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::SetUnavailableTools( const CORE::CString::StringMap& refusals )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( refusals == m_unavailableTools )
        return false;
    m_unavailableTools = refusals;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolContext::IsToolUnavailable( const CORE::CString& name, CORE::CString& refusal ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString::StringMap::const_iterator i = m_unavailableTools.find( name );
    if ( i == m_unavailableTools.end() )
        return false;
    refusal = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolContext::GetErrorCodeOfStatus( TAssetStoreStatus status )
{GUCEF_TRACE;

    switch ( status )
    {
        case ASSETSTORE_STATUS_NOT_FOUND:           return "not-found";
        case ASSETSTORE_STATUS_INVALID_ARGUMENT:
        case ASSETSTORE_STATUS_UNSAFE_NAME:         return "invalid-arguments";
        case ASSETSTORE_STATUS_UNSUPPORTED:         return "unsupported";
        case ASSETSTORE_STATUS_REFUSED:             return "licence-refused";
        case ASSETSTORE_STATUS_NO_SPACE:            return "no-space";
        case ASSETSTORE_STATUS_NOT_SIGNED_IN:
        case ASSETSTORE_STATUS_SESSION_EXPIRED:     return "not-signed-in";
        case ASSETSTORE_STATUS_RATE_LIMITED:        return "busy";
        case ASSETSTORE_STATUS_ALREADY_EXISTS:
        case ASSETSTORE_STATUS_DUPLICATE:           return "already-exists";
        case ASSETSTORE_STATUS_CANCELLED:           return "cancelled";
        case ASSETSTORE_STATUS_UNAVAILABLE:
        case ASSETSTORE_STATUS_NETWORK_ERROR:
        case ASSETSTORE_STATUS_SERVER_ERROR:
        case ASSETSTORE_STATUS_HTTP_ERROR:
        case ASSETSTORE_STATUS_DATABASE_ERROR:
        case ASSETSTORE_STATUS_TIMED_OUT:           return "backend-unavailable";
        default:                                    return "failed";
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::SetError( COM::CMcpToolResult& result, const CORE::CString& code, const CORE::CString& message, bool retryable )
{GUCEF_TRACE;

    result.Clear();
    COM::CMcpJobBridge::BuildErrorResult( code, m_redaction.ForResult( message.SubstrToIndex( 600, true ) ), retryable, result );
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::SetServiceError( COM::CMcpToolResult& result, TAssetStoreStatus status, const CORE::CString& message,
                                    const CORE::CDataNode* document )
{GUCEF_TRACE;

    CORE::CString code;
    CORE::CString text = message;
    if ( GUCEF_NULL != document )
    {
        code = document->GetAttributeValueOrChildValueByName( "errorCode" ).AsString( CORE::CString::Empty, true );
        if ( text.IsNULLOrEmpty() )
            text = document->GetAttributeValueOrChildValueByName( "message" ).AsString( CORE::CString::Empty, true );
    }
    if ( code.IsNULLOrEmpty() )
        code = GetErrorCodeOfStatus( status );
    if ( text.IsNULLOrEmpty() )
        text = CORE::CString( "The service answered " ) + AssetStoreStatusToString( status );
    if ( "unsupported" == code && 0 > text.HasSubstr( "unsupported" ) )
        text = "unsupported: " + text;
    const bool retryable = "busy" == code || "backend-unavailable" == code;
    SetError( result, code, text, retryable );
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::BoundResult( CORE::CDataNode& structured ) const
{GUCEF_TRACE;

    const UInt32 maxResultBytes = GetMaxResultBytes();
    CORE::CString text;
    COM::CJsonRpcEndpoint::ToJsonText( structured, text );
    bool cut = false;
    for ( UInt32 guard=0; guard<64 && text.ByteSize() - 1 > maxResultBytes; ++guard )
    {
        CORE::CDataNode* list = FindLargestList( structured );
        if ( GUCEF_NULL == list )
            break;
        CutList( *list, list->GetNrOfDirectChildNodes() / 2 );
        cut = true;
        COM::CJsonRpcEndpoint::ToJsonText( structured, text );
    }
    if ( cut )
        structured.SetAttribute( "truncated", true );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetToolContext::FitPage( CORE::CDataNode& structured, CORE::CDataNode& items )
{GUCEF_TRACE;

    // room for what is added after the page was fitted: the cursor and the count of withheld blocks
    const UInt32 Reserve = 96;
    const UInt32 maxResultBytes = GetMaxResultBytes();
    m_redaction.RedactTree( structured );
    UInt32 count = items.GetNrOfDirectChildNodes();
    CORE::CString text;
    COM::CJsonRpcEndpoint::ToJsonText( structured, text );
    while ( count > 1 && text.ByteSize() - 1 + Reserve > maxResultBytes )
    {
        CutList( items, --count );
        COM::CJsonRpcEndpoint::ToJsonText( structured, text );
    }
    return count;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolContext::FinishResult( COM::CMcpToolResult& result, const TContentTagVector& tags )
{GUCEF_TRACE;

    // the content filter: a block that shows a pack must carry the pack and pass the gate again
    COM::CMcpToolResult::TContentVector kept;
    UInt32 dropped = 0;
    for ( UInt32 i=0; i<(UInt32) result.content.size(); ++i )
    {
        COM::CMcpContent& block = result.content[ i ];
        if ( IsContentBlock( block ) )
        {
            const SContentTag* tag = GUCEF_NULL;
            for ( size_t t=0; t<tags.size(); ++t )
                if ( tags[ t ].contentIndex == i )
                    tag = &tags[ t ];
            if ( GUCEF_NULL == tag )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetToolContext: A content block without the pack it shows was dropped: this is a defect of the tool" );
                ++dropped;
                continue;
            }
            CORE::CString reason;
            if ( !tag->isDiagram && !m_gate.IsAllowed( tag->converterPackId, tag->storePackId, tag->storeAssetId, tag->stage, reason ) )
            {
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetToolContext: A content block was withheld: " << reason );
                ++dropped;
                continue;
            }
        }
        else
        {
            block.text = m_redaction.ForResult( block.text );
            block.name = m_redaction.ForResult( block.name );
            block.title = m_redaction.ForResult( block.title );
            block.description = m_redaction.ForResult( block.description );
        }
        kept.push_back( block );
    }
    result.content = kept;
    if ( dropped > 0 && result.hasStructuredContent && GUCEF_DATATYPE_OBJECT == result.structuredContent.GetNodeType() )
        result.structuredContent.SetAttribute( "withheldContentBlocks", dropped );

    if ( result.hasStructuredContent )
    {
        m_redaction.RedactTree( result.structuredContent );
        if ( !result.isError )
        {
            const UInt32 maxResultBytes = GetMaxResultBytes();
            BoundResult( result.structuredContent );
            CORE::CString text;
            if ( COM::CJsonRpcEndpoint::ToJsonText( result.structuredContent, text ) )
            {
                if ( text.ByteSize() - 1 > maxResultBytes )
                {
                    SetError( result, "too-large", "The result is too large: ask for fewer entries (limit) or read the resource it links to", false );
                    return;
                }
                result.content.insert( result.content.begin(), COM::CMcpContent::Text( text ) );
            }
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
