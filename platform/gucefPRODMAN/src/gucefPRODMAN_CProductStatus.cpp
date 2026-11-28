/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CProductStatus.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductStatus::CProductStatus( void )
    : CORE::CIDataNodeSerializable()
    , m_productId(  )
    , m_name(  )
    , m_description(  )
    , m_parentId(  )
    , m_state( PRODUCTSTATE_NOT_INSTALLED )
    , m_lastKnownState( PRODUCTSTATE_NOT_INSTALLED )
    , m_aggregateState( PRODUCTSTATE_NOT_INSTALLED )
    , m_channel(  )
    , m_installedVersion(  )
    , m_installedSequence( 0 )
    , m_availableVersion(  )
    , m_availableSequence( 0 )
    , m_phaseText(  )
    , m_bytesDone( 0 )
    , m_bytesTotal( 0 )
    , m_bytesPerSecond( 0.0 )
    , m_etaMs( -1 )
    , m_lastError(  )
    , m_retryInMs( 0 )
    , m_retryCount( 0 )
    , m_paused( false )
    , m_storeManaged( false )
    , m_storeId(  )
    , m_entitlement( CIEntitlementProvider::ENTITLEMENT_OWNED )
    , m_priceText(  )
    , m_launchable( false )
    , m_updatePolicy(  )
    , m_childCount( 0 )
    , m_childrenWithUpdate( 0 )
    , m_childrenBusy( 0 )
    , m_childrenFailed( 0 )
    , m_aggregateBytesDone( 0 )
    , m_aggregateBytesTotal( 0 )
    , m_actionMask( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductStatus::CProductStatus( const CProductStatus& src )
    : CORE::CIDataNodeSerializable( src )
    , m_productId( src.m_productId )
    , m_name( src.m_name )
    , m_description( src.m_description )
    , m_parentId( src.m_parentId )
    , m_state( src.m_state )
    , m_lastKnownState( src.m_lastKnownState )
    , m_aggregateState( src.m_aggregateState )
    , m_channel( src.m_channel )
    , m_installedVersion( src.m_installedVersion )
    , m_installedSequence( src.m_installedSequence )
    , m_availableVersion( src.m_availableVersion )
    , m_availableSequence( src.m_availableSequence )
    , m_phaseText( src.m_phaseText )
    , m_bytesDone( src.m_bytesDone )
    , m_bytesTotal( src.m_bytesTotal )
    , m_bytesPerSecond( src.m_bytesPerSecond )
    , m_etaMs( src.m_etaMs )
    , m_lastError( src.m_lastError )
    , m_retryInMs( src.m_retryInMs )
    , m_retryCount( src.m_retryCount )
    , m_paused( src.m_paused )
    , m_storeManaged( src.m_storeManaged )
    , m_storeId( src.m_storeId )
    , m_entitlement( src.m_entitlement )
    , m_priceText( src.m_priceText )
    , m_launchable( src.m_launchable )
    , m_updatePolicy( src.m_updatePolicy )
    , m_childCount( src.m_childCount )
    , m_childrenWithUpdate( src.m_childrenWithUpdate )
    , m_childrenBusy( src.m_childrenBusy )
    , m_childrenFailed( src.m_childrenFailed )
    , m_aggregateBytesDone( src.m_aggregateBytesDone )
    , m_aggregateBytesTotal( src.m_aggregateBytesTotal )
    , m_actionMask( src.m_actionMask )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductStatus::~CProductStatus()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductStatus&
CProductStatus::operator=( const CProductStatus& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_productId = src.m_productId;
        m_name = src.m_name;
        m_description = src.m_description;
        m_parentId = src.m_parentId;
        m_state = src.m_state;
        m_lastKnownState = src.m_lastKnownState;
        m_aggregateState = src.m_aggregateState;
        m_channel = src.m_channel;
        m_installedVersion = src.m_installedVersion;
        m_installedSequence = src.m_installedSequence;
        m_availableVersion = src.m_availableVersion;
        m_availableSequence = src.m_availableSequence;
        m_phaseText = src.m_phaseText;
        m_bytesDone = src.m_bytesDone;
        m_bytesTotal = src.m_bytesTotal;
        m_bytesPerSecond = src.m_bytesPerSecond;
        m_etaMs = src.m_etaMs;
        m_lastError = src.m_lastError;
        m_retryInMs = src.m_retryInMs;
        m_retryCount = src.m_retryCount;
        m_paused = src.m_paused;
        m_storeManaged = src.m_storeManaged;
        m_storeId = src.m_storeId;
        m_entitlement = src.m_entitlement;
        m_priceText = src.m_priceText;
        m_launchable = src.m_launchable;
        m_updatePolicy = src.m_updatePolicy;
        m_childCount = src.m_childCount;
        m_childrenWithUpdate = src.m_childrenWithUpdate;
        m_childrenBusy = src.m_childrenBusy;
        m_childrenFailed = src.m_childrenFailed;
        m_aggregateBytesDone = src.m_aggregateBytesDone;
        m_aggregateBytesTotal = src.m_aggregateBytesTotal;
        m_actionMask = src.m_actionMask;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::operator==( const CProductStatus& other ) const
{GUCEF_TRACE;

    return m_productId == other.m_productId &&
           m_name == other.m_name &&
           m_description == other.m_description &&
           m_parentId == other.m_parentId &&
           m_state == other.m_state &&
           m_lastKnownState == other.m_lastKnownState &&
           m_aggregateState == other.m_aggregateState &&
           m_channel == other.m_channel &&
           m_installedVersion == other.m_installedVersion &&
           m_installedSequence == other.m_installedSequence &&
           m_availableVersion == other.m_availableVersion &&
           m_availableSequence == other.m_availableSequence &&
           m_phaseText == other.m_phaseText &&
           m_bytesDone == other.m_bytesDone &&
           m_bytesTotal == other.m_bytesTotal &&
           m_bytesPerSecond == other.m_bytesPerSecond &&
           m_etaMs == other.m_etaMs &&
           m_lastError == other.m_lastError &&
           m_retryInMs == other.m_retryInMs &&
           m_retryCount == other.m_retryCount &&
           m_paused == other.m_paused &&
           m_storeManaged == other.m_storeManaged &&
           m_storeId == other.m_storeId &&
           m_entitlement == other.m_entitlement &&
           m_priceText == other.m_priceText &&
           m_launchable == other.m_launchable &&
           m_updatePolicy == other.m_updatePolicy &&
           m_childCount == other.m_childCount &&
           m_childrenWithUpdate == other.m_childrenWithUpdate &&
           m_childrenBusy == other.m_childrenBusy &&
           m_childrenFailed == other.m_childrenFailed &&
           m_aggregateBytesDone == other.m_aggregateBytesDone &&
           m_aggregateBytesTotal == other.m_aggregateBytesTotal &&
           m_actionMask == other.m_actionMask;
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::operator!=( const CProductStatus& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetProductId( const CORE::CString& value )
{GUCEF_TRACE;

    m_productId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetName( const CORE::CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetDescription( const CORE::CString& value )
{GUCEF_TRACE;

    m_description = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetDescription( void ) const
{GUCEF_TRACE;

    return m_description;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetParentId( const CORE::CString& value )
{GUCEF_TRACE;

    m_parentId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetParentId( void ) const
{GUCEF_TRACE;

    return m_parentId;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetState( TProductState value )
{GUCEF_TRACE;

    m_state = value;
}

/*-------------------------------------------------------------------------*/

CProductStatus::TProductState
CProductStatus::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetLastKnownState( TProductState value )
{GUCEF_TRACE;

    m_lastKnownState = value;
}

/*-------------------------------------------------------------------------*/

CProductStatus::TProductState
CProductStatus::GetLastKnownState( void ) const
{GUCEF_TRACE;

    return m_lastKnownState;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetAggregateState( TProductState value )
{GUCEF_TRACE;

    m_aggregateState = value;
}

/*-------------------------------------------------------------------------*/

CProductStatus::TProductState
CProductStatus::GetAggregateState( void ) const
{GUCEF_TRACE;

    return m_aggregateState;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetChannel( const CORE::CString& value )
{GUCEF_TRACE;

    m_channel = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetChannel( void ) const
{GUCEF_TRACE;

    return m_channel;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetInstalledVersion( const CORE::CString& value )
{GUCEF_TRACE;

    m_installedVersion = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetInstalledVersion( void ) const
{GUCEF_TRACE;

    return m_installedVersion;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetInstalledSequence( UInt64 value )
{GUCEF_TRACE;

    m_installedSequence = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductStatus::GetInstalledSequence( void ) const
{GUCEF_TRACE;

    return m_installedSequence;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetAvailableVersion( const CORE::CString& value )
{GUCEF_TRACE;

    m_availableVersion = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetAvailableVersion( void ) const
{GUCEF_TRACE;

    return m_availableVersion;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetAvailableSequence( UInt64 value )
{GUCEF_TRACE;

    m_availableSequence = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductStatus::GetAvailableSequence( void ) const
{GUCEF_TRACE;

    return m_availableSequence;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetPhaseText( const CORE::CString& value )
{GUCEF_TRACE;

    m_phaseText = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetPhaseText( void ) const
{GUCEF_TRACE;

    return m_phaseText;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetBytesDone( UInt64 value )
{GUCEF_TRACE;

    m_bytesDone = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductStatus::GetBytesDone( void ) const
{GUCEF_TRACE;

    return m_bytesDone;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetBytesTotal( UInt64 value )
{GUCEF_TRACE;

    m_bytesTotal = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductStatus::GetBytesTotal( void ) const
{GUCEF_TRACE;

    return m_bytesTotal;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetBytesPerSecond( Float64 value )
{GUCEF_TRACE;

    m_bytesPerSecond = value;
}

/*-------------------------------------------------------------------------*/

Float64
CProductStatus::GetBytesPerSecond( void ) const
{GUCEF_TRACE;

    return m_bytesPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetEtaMs( Int64 value )
{GUCEF_TRACE;

    m_etaMs = value;
}

/*-------------------------------------------------------------------------*/

Int64
CProductStatus::GetEtaMs( void ) const
{GUCEF_TRACE;

    return m_etaMs;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetLastError( const CORE::CString& value )
{GUCEF_TRACE;

    m_lastError = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetLastError( void ) const
{GUCEF_TRACE;

    return m_lastError;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetRetryInMs( UInt64 value )
{GUCEF_TRACE;

    m_retryInMs = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductStatus::GetRetryInMs( void ) const
{GUCEF_TRACE;

    return m_retryInMs;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetRetryCount( UInt32 value )
{GUCEF_TRACE;

    m_retryCount = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductStatus::GetRetryCount( void ) const
{GUCEF_TRACE;

    return m_retryCount;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetPaused( bool value )
{GUCEF_TRACE;

    m_paused = value;
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::IsPaused( void ) const
{GUCEF_TRACE;

    return m_paused;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetStoreManaged( bool value )
{GUCEF_TRACE;

    m_storeManaged = value;
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::IsStoreManaged( void ) const
{GUCEF_TRACE;

    return m_storeManaged;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetStoreId( const CORE::CString& value )
{GUCEF_TRACE;

    m_storeId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetEntitlement( CIEntitlementProvider::TEntitlementState value )
{GUCEF_TRACE;

    m_entitlement = value;
}

/*-------------------------------------------------------------------------*/

CIEntitlementProvider::TEntitlementState
CProductStatus::GetEntitlement( void ) const
{GUCEF_TRACE;

    return m_entitlement;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetPriceText( const CORE::CString& value )
{GUCEF_TRACE;

    m_priceText = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetPriceText( void ) const
{GUCEF_TRACE;

    return m_priceText;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetLaunchable( bool value )
{GUCEF_TRACE;

    m_launchable = value;
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::IsLaunchable( void ) const
{GUCEF_TRACE;

    return m_launchable;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetUpdatePolicy( const CORE::CString& value )
{GUCEF_TRACE;

    m_updatePolicy = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetUpdatePolicy( void ) const
{GUCEF_TRACE;

    return m_updatePolicy;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetChildCount( UInt32 value )
{GUCEF_TRACE;

    m_childCount = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductStatus::GetChildCount( void ) const
{GUCEF_TRACE;

    return m_childCount;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetChildrenWithUpdate( UInt32 value )
{GUCEF_TRACE;

    m_childrenWithUpdate = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductStatus::GetChildrenWithUpdate( void ) const
{GUCEF_TRACE;

    return m_childrenWithUpdate;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetChildrenBusy( UInt32 value )
{GUCEF_TRACE;

    m_childrenBusy = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductStatus::GetChildrenBusy( void ) const
{GUCEF_TRACE;

    return m_childrenBusy;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetChildrenFailed( UInt32 value )
{GUCEF_TRACE;

    m_childrenFailed = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductStatus::GetChildrenFailed( void ) const
{GUCEF_TRACE;

    return m_childrenFailed;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetAggregateBytesDone( UInt64 value )
{GUCEF_TRACE;

    m_aggregateBytesDone = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductStatus::GetAggregateBytesDone( void ) const
{GUCEF_TRACE;

    return m_aggregateBytesDone;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetAggregateBytesTotal( UInt64 value )
{GUCEF_TRACE;

    m_aggregateBytesTotal = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CProductStatus::GetAggregateBytesTotal( void ) const
{GUCEF_TRACE;

    return m_aggregateBytesTotal;
}

/*-------------------------------------------------------------------------*/

Float32
CProductStatus::GetProgress( void ) const
{GUCEF_TRACE;

    if ( 0 == m_bytesTotal )
        return 0.0f;
    const Float32 progress = (Float32) ( (Float64) m_bytesDone / (Float64) m_bytesTotal );
    return progress > 1.0f ? 1.0f : progress;
}

/*-------------------------------------------------------------------------*/

Float32
CProductStatus::GetAggregateProgress( void ) const
{GUCEF_TRACE;

    if ( 0 == m_aggregateBytesTotal )
        return 0.0f;
    const Float32 progress = (Float32) ( (Float64) m_aggregateBytesDone / (Float64) m_aggregateBytesTotal );
    return progress > 1.0f ? 1.0f : progress;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::SetActions( UInt32 actionMask )
{GUCEF_TRACE;

    m_actionMask = actionMask;
}

/*-------------------------------------------------------------------------*/

UInt32
CProductStatus::GetActionMask( void ) const
{GUCEF_TRACE;

    return m_actionMask;
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::AddAction( TProductAction action )
{GUCEF_TRACE;

    m_actionMask |= ( 1u << (UInt32) action );
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::HasAction( TProductAction action ) const
{GUCEF_TRACE;

    return 0 != ( m_actionMask & ( 1u << (UInt32) action ) );
}

/*-------------------------------------------------------------------------*/

void
CProductStatus::GetActions( GUCEF::vector< TProductAction >& actions ) const
{GUCEF_TRACE;

    actions.clear();
    for ( UInt32 a=0; a<=(UInt32) PRODUCTACTION_BUY; ++a )
        if ( HasAction( (TProductAction) a ) )
            actions.push_back( (TProductAction) a );
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::IsBusyState( TProductState state )
{GUCEF_TRACE;

    return PRODUCTSTATE_QUEUED == state || PRODUCTSTATE_DOWNLOADING == state || PRODUCTSTATE_VERIFYING == state ||
           PRODUCTSTATE_APPLYING == state || PRODUCTSTATE_REPAIRING == state;
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::IsBusy( void ) const
{GUCEF_TRACE;

    return IsBusyState( m_state );
}

/*-------------------------------------------------------------------------*/

const char*
CProductStatus::StateToString( TProductState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case PRODUCTSTATE_NOT_INSTALLED:    return "notInstalled";
        case PRODUCTSTATE_UPDATE_AVAILABLE: return "updateAvailable";
        case PRODUCTSTATE_QUEUED:           return "queued";
        case PRODUCTSTATE_DOWNLOADING:      return "downloading";
        case PRODUCTSTATE_VERIFYING:        return "verifying";
        case PRODUCTSTATE_APPLYING:         return "applying";
        case PRODUCTSTATE_READY:            return "ready";
        case PRODUCTSTATE_RUNNING:          return "running";
        case PRODUCTSTATE_REPAIRING:        return "repairing";
        case PRODUCTSTATE_FAILED:           return "failed";
        case PRODUCTSTATE_UNAVAILABLE:      return "unavailable";
    }
    return "notInstalled";
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::TryParseState( const CORE::CString& text, TProductState& state )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<=(UInt32) PRODUCTSTATE_UNAVAILABLE; ++s )
    {
        if ( text == StateToString( (TProductState) s ) )
        {
            state = (TProductState) s;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CProductStatus::ActionToString( TProductAction action )
{GUCEF_TRACE;

    switch ( action )
    {
        case PRODUCTACTION_INSTALL: return "install";
        case PRODUCTACTION_UPDATE:  return "update";
        case PRODUCTACTION_PLAY:    return "play";
        case PRODUCTACTION_PAUSE:   return "pause";
        case PRODUCTACTION_RESUME:  return "resume";
        case PRODUCTACTION_RETRY:   return "retry";
        case PRODUCTACTION_REPAIR:  return "repair";
        case PRODUCTACTION_BUY:     return "buy";
    }
    return "install";
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::Serialize( CORE::CDataNode& domRootNode                        ,
                         const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "productId", m_productId );
    domRootNode.SetAttribute( "name", m_name );
    domRootNode.SetAttribute( "description", m_description );
    domRootNode.SetAttribute( "parentId", m_parentId );
    domRootNode.SetAttribute( "state", CORE::CString( StateToString( m_state ) ) );
    domRootNode.SetAttribute( "lastKnownState", CORE::CString( StateToString( m_lastKnownState ) ) );
    domRootNode.SetAttribute( "aggregateState", CORE::CString( StateToString( m_aggregateState ) ) );
    domRootNode.SetAttribute( "channel", m_channel );
    domRootNode.SetAttribute( "installedVersion", m_installedVersion );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "installedSequence", m_installedSequence );
    domRootNode.SetAttribute( "availableVersion", m_availableVersion );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "availableSequence", m_availableSequence );
    domRootNode.SetAttribute( "phase", m_phaseText );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "bytesDone", m_bytesDone );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "bytesTotal", m_bytesTotal );
    domRootNode.SetAttribute( "bytesPerSecond", (Float32) m_bytesPerSecond );
    domRootNode.SetAttribute( "etaMs", m_etaMs );
    domRootNode.SetAttribute( "lastError", m_lastError );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "retryInMs", m_retryInMs );
    domRootNode.SetAttribute( "retryCount", m_retryCount );
    domRootNode.SetAttribute( "paused", m_paused );
    domRootNode.SetAttribute( "storeManaged", m_storeManaged );
    domRootNode.SetAttribute( "storeId", m_storeId );
    domRootNode.SetAttribute( "entitlement", CORE::CString( CIEntitlementProvider::EntitlementStateToString( m_entitlement ) ) );
    domRootNode.SetAttribute( "priceText", m_priceText );
    domRootNode.SetAttribute( "launchable", m_launchable );
    domRootNode.SetAttribute( "updatePolicy", m_updatePolicy );
    domRootNode.SetAttribute( "childCount", m_childCount );
    domRootNode.SetAttribute( "childrenWithUpdate", m_childrenWithUpdate );
    domRootNode.SetAttribute( "childrenBusy", m_childrenBusy );
    domRootNode.SetAttribute( "childrenFailed", m_childrenFailed );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "aggregateBytesDone", m_aggregateBytesDone );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "aggregateBytesTotal", m_aggregateBytesTotal );
    CORE::CString::StringVector actionNames;
    GUCEF::vector< TProductAction > actions;
    GetActions( actions );
    for ( size_t a=0; a<actions.size(); ++a )
        actionNames.push_back( ActionToString( actions[ a ] ) );
    if ( !actionNames.empty() && !domRootNode.SetValuesOfChildByName( "actions", actionNames ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductStatus::Deserialize( const CORE::CDataNode& domRootNode                  ,
                           const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductStatus value;
    value.m_productId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "productId" );
    value.m_name = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "name" );
    value.m_description = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "description" );
    value.m_parentId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "parentId" );
    if ( !TryParseState( PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "state" ), value.m_state ) )
        return false;
    if ( !TryParseState( PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "lastKnownState" ), value.m_lastKnownState ) )
        return false;
    if ( !TryParseState( PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "aggregateState" ), value.m_aggregateState ) )
        return false;
    value.m_channel = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "channel" );
    value.m_installedVersion = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "installedVersion" );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "installedSequence", false, 0, value.m_installedSequence ) )
        return false;
    value.m_availableVersion = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "availableVersion" );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "availableSequence", false, 0, value.m_availableSequence ) )
        return false;
    value.m_phaseText = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "phase" );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "bytesDone", false, 0, value.m_bytesDone ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "bytesTotal", false, 0, value.m_bytesTotal ) )
        return false;
    value.m_bytesPerSecond = domRootNode.GetAttributeValueOrChildValueByName( "bytesPerSecond" ).AsFloat64( 0.0, false );
    value.m_etaMs = domRootNode.GetAttributeValueOrChildValueByName( "etaMs" ).AsInt64( -1, false );
    value.m_lastError = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "lastError" );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "retryInMs", false, 0, value.m_retryInMs ) )
        return false;
    value.m_retryCount = domRootNode.GetAttributeValueOrChildValueByName( "retryCount" ).AsUInt32( 0, false );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "paused", false, value.m_paused ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "storeManaged", false, value.m_storeManaged ) )
        return false;
    value.m_storeId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "storeId" );
    {
        const CORE::CString text = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "entitlement" );
        if ( text == "purchasable" )
            value.m_entitlement = CIEntitlementProvider::ENTITLEMENT_PURCHASABLE;
        else
        if ( text == "locked" )
            value.m_entitlement = CIEntitlementProvider::ENTITLEMENT_LOCKED;
        else
        if ( !text.IsNULLOrEmpty() && text != "owned" )
            return false;
    }
    value.m_priceText = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "priceText" );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "launchable", false, value.m_launchable ) )
        return false;
    value.m_updatePolicy = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "updatePolicy" );
    value.m_childCount = domRootNode.GetAttributeValueOrChildValueByName( "childCount" ).AsUInt32( 0, false );
    value.m_childrenWithUpdate = domRootNode.GetAttributeValueOrChildValueByName( "childrenWithUpdate" ).AsUInt32( 0, false );
    value.m_childrenBusy = domRootNode.GetAttributeValueOrChildValueByName( "childrenBusy" ).AsUInt32( 0, false );
    value.m_childrenFailed = domRootNode.GetAttributeValueOrChildValueByName( "childrenFailed" ).AsUInt32( 0, false );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "aggregateBytesDone", false, 0, value.m_aggregateBytesDone ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "aggregateBytesTotal", false, 0, value.m_aggregateBytesTotal ) )
        return false;
    CORE::CString::StringVector actionNames;
    domRootNode.GetStringListByName( "actions", actionNames );
    for ( size_t a=0; a<actionNames.size(); ++a )
    {
        bool known = false;
        for ( UInt32 id=0; id<=(UInt32) PRODUCTACTION_BUY; ++id )
        {
            if ( actionNames[ a ] == ActionToString( (TProductAction) id ) )
            {
                value.AddAction( (TProductAction) id );
                known = true;
            }
        }
        if ( !known )
            return false;
    }
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductStatus::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductStatus( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStatus::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductStatus";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
