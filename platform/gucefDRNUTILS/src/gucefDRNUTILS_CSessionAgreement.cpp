/*
 *  gucefDRNUTILS: GUCEF module providing remote view and control of job schedulers and the task manager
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNDATAGRID_H
#include "gucefDRN_CDRNDataGrid.h"
#define GUCEF_DRN_CDRNDATAGRID_H
#endif /* GUCEF_DRN_CDRNDATAGRID_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNREPLICATOR_H
#include "gucefDRN_CDRNReplicator.h"
#define GUCEF_DRN_CDRNREPLICATOR_H
#endif /* GUCEF_DRN_CDRNREPLICATOR_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_DRNUTILS_CDRNUTILSDIGEST_H
#include "gucefDRNUTILS_CDrnUtilsDigest.h"
#define GUCEF_DRNUTILS_CDRNUTILSDIGEST_H
#endif /* GUCEF_DRNUTILS_CDRNUTILSDIGEST_H ? */

#include "gucefDRNUTILS_CSessionAgreement.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRNUTILS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CSessionAgreement::MemberChangedEvent = "GUCEF::DRNUTILS::CSessionAgreement::MemberChangedEvent";
const CORE::CEvent CSessionAgreement::AgreementChangedEvent = "GUCEF::DRNUTILS::CSessionAgreement::AgreementChangedEvent";

const CORE::CString CSessionAgreement::DigestKey = "drnutils.agreement.digest";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CSessionAgreement::RegisterEvents( void )
{GUCEF_TRACE;

    MemberChangedEvent.Initialize();
    AgreementChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CSessionAgreement::CSessionAgreement( void )
    : CORE::CObservingNotifier()
    , m_session( GUCEF_NULL )
    , m_name()
    , m_grid( GUCEF_NULL )
    , m_values()
    , m_published()
    , m_digest()
    , m_isPublished( false )
    , m_isGridCurrent( false )
    , m_sequencerPeerId( 0 )
    , m_members()
    , m_isAgreed( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CSessionAgreement::~CSessionAgreement()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CSessionAgreement::Open( DRN::CDRNSession& session, const CORE::CString& name )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_session || name.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SessionAgreement: Cannot open \"" << name << "\": it is open or has no name" );
        return false;
    }
    m_session = &session;
    m_name = name;
    SubscribeTo( m_session, CORE::CNotifier::DestructionEvent );
    WriteGrid();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::Close( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_session )
    {
        UnsubscribeAllFromObserver();
        MT::CScopeMutex lock( m_session->GetNode().GetLock() );
        m_session->Unsubscribe( m_name );
        if ( GUCEF_NULL != m_grid && !m_grid->IsRemoved() && m_session->IsActive() )
            m_session->GetReplicator().DestroyItem( m_grid );
    }
    m_session = GUCEF_NULL;
    m_grid = GUCEF_NULL;
    m_isGridCurrent = false;
    m_sequencerPeerId = 0;
    m_members.clear();
    m_isAgreed = false;
}

/*-------------------------------------------------------------------------*/

bool
CSessionAgreement::IsOpen( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_session;
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* /* eventData */ )
{GUCEF_TRACE;

    if ( CORE::CNotifier::DestructionEvent == eventId && GUCEF_NULL != m_session && notifier == static_cast< CORE::CNotifier* >( m_session ) )
    {
        // the grids go with it
        m_session = GUCEF_NULL;
        Close();
    }
}

/*-------------------------------------------------------------------------*/

bool
CSessionAgreement::IsValueAllowed( const CORE::CString& key, const CORE::CString& value )
{GUCEF_TRACE;

    // ByteSize() counts the terminator
    return !key.IsNULLOrEmpty() && key.ByteSize() <= MaxKeyLength + 1 && value.ByteSize() <= MaxValueLength + 1 && key != DigestKey;
}

/*-------------------------------------------------------------------------*/

bool
CSessionAgreement::SetValue( const CORE::CString& key, const CORE::CString& value )
{GUCEF_TRACE;

    if ( !IsValueAllowed( key, value ) || ( m_values.size() >= MaxValueCount && m_values.find( key ) == m_values.end() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SessionAgreement: The value for key \"" << key << "\" is beyond the limits" );
        return false;
    }
    m_values[ key ] = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSessionAgreement::RemoveValue( const CORE::CString& key )
{GUCEF_TRACE;

    return m_values.erase( key ) > 0;
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::ClearValues( void )
{GUCEF_TRACE;

    m_values.clear();
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::Publish( void )
{GUCEF_TRACE;

    m_published = m_values;
    m_digest = MakeDigest( m_published );
    m_isPublished = true;
    m_isGridCurrent = false;
    WriteGrid();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSessionAgreement::MakeDigest( const TValueMap& values )
{GUCEF_TRACE;

    // with the lengths in front, so that no two sets of values look the same
    CORE::CString canonical;
    for ( TValueMap::const_iterator i=values.begin(); i!=values.end(); ++i )
    {
        const CORE::CString& key = (*i).first;
        const CORE::CString& value = (*i).second;
        canonical += CORE::ToString( key.IsNULLOrEmpty() ? 0 : key.ByteSize()-1 ) + ":" + key + "=" +
                     CORE::ToString( value.IsNULLOrEmpty() ? 0 : value.ByteSize()-1 ) + ":" + value + "\n";
    }
    return CDrnUtilsDigest::Sha256Hex( canonical.C_String(), canonical.IsNULLOrEmpty() ? 0 : canonical.ByteSize()-1 );
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::WriteGrid( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_session || !m_isPublished )
        return;

    // no tick of the node comes in between: the values go out together
    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    if ( !m_session->IsActive() || 0 == m_session->GetLocalPeerId() )
        return;
    if ( GUCEF_NULL != m_grid && m_grid->IsRemoved() )
        m_grid = GUCEF_NULL;        // of the session before it joined again
    if ( GUCEF_NULL != m_grid && m_isGridCurrent )
        return;
    if ( GUCEF_NULL == m_grid )
    {
        m_session->Subscribe( m_name );
        DRN::CDRNDataGridSettings settings;
        settings.m_name = m_name;
        settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
        settings.m_reliable = true;
        settings.m_sendRateHz = 0;
        settings.m_notify = DRN::DRN_NOTIFY_POLL;
        settings.m_keyType = CORE::DATATABLE_TYPE_UTF8;
        settings.m_valueType = CORE::DATATABLE_TYPE_UTF8;
        m_grid = m_session->CreateGrid( settings );
        if ( GUCEF_NULL == m_grid )
            return;
    }

    GUCEF::vector< CORE::CVariant > keys;
    m_grid->GetKeys( keys );
    for ( size_t i=0; i<keys.size(); ++i )
        if ( m_published.find( keys[ i ].AsString() ) == m_published.end() && keys[ i ].AsString() != DigestKey )
            m_grid->RemoveKey( keys[ i ] );
    for ( TValueMap::const_iterator i=m_published.begin(); i!=m_published.end(); ++i )
        m_grid->SetValue( CORE::CVariant( (*i).first ), CORE::CVariant( (*i).second ) );
    m_grid->SetValue( CORE::CVariant( DigestKey ), CORE::CVariant( m_digest ) );
    m_isGridCurrent = true;
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::ReadMembers( TPeerIdVector& changed )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_session->GetNode().GetLock() );
    DRN::TDRNSessionMemberInfoVector peers;
    if ( m_session->IsActive() )
        m_session->GetMembers( peers );
    m_sequencerPeerId = m_session->GetSequencerPeerId();
    const UInt32 localPeerId = m_session->GetLocalPeerId();

    // who is gone counts no more
    for ( TMemberMap::iterator m=m_members.begin(); m!=m_members.end(); )
    {
        bool isThere = false;
        for ( size_t i=0; i<peers.size() && !isThere; ++i )
            isThere = peers[ i ].m_peerId == (*m).first;
        if ( isThere )
            ++m;
        else
            m_members.erase( m++ );
    }

    GUCEF::map< UInt32, CORE::CString > digestsBefore;
    for ( size_t i=0; i<peers.size(); ++i )
    {
        CSessionAgreementMember& member = m_members[ peers[ i ].m_peerId ];
        member.peerId = peers[ i ].m_peerId;
        digestsBefore[ member.peerId ] = member.digest;
        if ( member.peerId == localPeerId )
        {
            member.isComplete = m_isPublished;
            member.values = m_published;
            member.digest = m_digest;
            continue;
        }
        const DRN::CDRNDataGrid* grid = m_session->FindGrid( m_name, member.peerId );
        if ( GUCEF_NULL == grid )
            member.Clear();
        else
            member.ReadGrid( *grid );
    }

    const CSessionAgreementMember* reference = FindReference();
    for ( TMemberMap::iterator m=m_members.begin(); m!=m_members.end(); ++m )
    {
        CSessionAgreementMember& member = (*m).second;
        TMemberState state = CSessionAgreementMember::MEMBERSTATE_WAITING;
        if ( !member.isValid )
            state = CSessionAgreementMember::MEMBERSTATE_INVALID;
        else
        if ( member.isComplete && GUCEF_NULL != reference && reference->isComplete )
            state = member.digest == reference->digest ? CSessionAgreementMember::MEMBERSTATE_AGREES : CSessionAgreementMember::MEMBERSTATE_DIFFERS;
        if ( state != member.state || ( CSessionAgreementMember::MEMBERSTATE_DIFFERS == state && member.digest != digestsBefore[ member.peerId ] ) )
            changed.push_back( member.peerId );
        member.state = state;
    }
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::Update( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_session )
        return;
    WriteGrid();
    TPeerIdVector changed;
    ReadMembers( changed );

    bool isAgreed = !m_members.empty();
    for ( TMemberMap::const_iterator m=m_members.begin(); m!=m_members.end(); ++m )
        isAgreed = isAgreed && CSessionAgreementMember::MEMBERSTATE_AGREES == (*m).second.state;
    bool agreementChanged = isAgreed != m_isAgreed;
    m_isAgreed = isAgreed;

    // an observer can close this object or have it look at another session
    for ( size_t i=0; i<changed.size() && GUCEF_NULL != m_session; ++i )
    {
        if ( CSessionAgreementMember::MEMBERSTATE_DIFFERS == GetMemberState( changed[ i ] ) )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SessionAgreement: \"" << m_name << "\": peer " << changed[ i ] << " differs: " << DescribeDifferences( changed[ i ] ) );
        CORE::TCloneableUInt32 eventData( changed[ i ] );
        NotifyObservers( MemberChangedEvent, &eventData );
    }
    if ( agreementChanged && GUCEF_NULL != m_session )
        NotifyObservers( AgreementChangedEvent );
}

/*-------------------------------------------------------------------------*/

const CSessionAgreementMember*
CSessionAgreement::FindMember( UInt32 peerId ) const
{GUCEF_TRACE;

    TMemberMap::const_iterator m = m_members.find( peerId );
    return m == m_members.end() ? GUCEF_NULL : &(*m).second;
}

/*-------------------------------------------------------------------------*/

const CSessionAgreementMember*
CSessionAgreement::FindReference( void ) const
{GUCEF_TRACE;

    return FindMember( m_sequencerPeerId );
}

/*-------------------------------------------------------------------------*/

bool
CSessionAgreement::IsAgreed( void ) const
{GUCEF_TRACE;

    return m_isAgreed;
}

/*-------------------------------------------------------------------------*/

CSessionAgreement::TMemberState
CSessionAgreement::GetMemberState( UInt32 peerId ) const
{GUCEF_TRACE;

    const CSessionAgreementMember* member = FindMember( peerId );
    return GUCEF_NULL == member ? CSessionAgreementMember::MEMBERSTATE_WAITING : member->state;
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::GetMembers( TMemberState state, TPeerIdVector& peerIds ) const
{GUCEF_TRACE;

    peerIds.clear();
    for ( TMemberMap::const_iterator m=m_members.begin(); m!=m_members.end(); ++m )
        if ( (*m).second.state == state )
            peerIds.push_back( (*m).first );
}

/*-------------------------------------------------------------------------*/

void
CSessionAgreement::GetDifferences( UInt32 peerId, TDifferenceVector& differences ) const
{GUCEF_TRACE;

    differences.clear();
    const CSessionAgreementMember* member = FindMember( peerId );
    const CSessionAgreementMember* reference = FindReference();
    if ( GUCEF_NULL == member || GUCEF_NULL == reference || CSessionAgreementMember::MEMBERSTATE_DIFFERS != member->state )
        return;

    // both are sorted by key
    TValueMap::const_iterator r = reference->values.begin();
    TValueMap::const_iterator m = member->values.begin();
    while ( r != reference->values.end() || m != member->values.end() )
    {
        CSessionAgreementDifference difference;
        difference.isInReference = m == member->values.end() || ( r != reference->values.end() && !( (*m).first < (*r).first ) );
        difference.isInMember = r == reference->values.end() || ( m != member->values.end() && !( (*r).first < (*m).first ) );
        difference.key = difference.isInReference ? (*r).first : (*m).first;
        if ( difference.isInReference )
            difference.referenceValue = (*r++).second;
        if ( difference.isInMember )
            difference.memberValue = (*m++).second;
        if ( !difference.isInReference || !difference.isInMember || difference.referenceValue != difference.memberValue )
            differences.push_back( difference );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSessionAgreement::DescribeDifferences( UInt32 peerId ) const
{GUCEF_TRACE;

    TDifferenceVector differences;
    GetDifferences( peerId, differences );
    CORE::CString text;
    for ( size_t i=0; i<differences.size(); ++i )
        text += ( 0 == i ? "" : "; " ) + differences[ i ].ToString();
    return text;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSessionAgreement::GetDigest( void ) const
{GUCEF_TRACE;

    return m_digest;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSessionAgreement::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRNUTILS::CSessionAgreement";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNUTILS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
