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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNSECURITYPOLICY_H
#include "gucefDRN_CDRNSecurityPolicy.h"
#define GUCEF_DRN_CDRNSECURITYPOLICY_H
#endif /* GUCEF_DRN_CDRNSECURITYPOLICY_H ? */

#ifndef GUCEF_DRN_CDRNGRIDKEYORDER_H
#include "gucefDRN_CDRNGridKeyOrder.h"
#define GUCEF_DRN_CDRNGRIDKEYORDER_H
#endif /* GUCEF_DRN_CDRNGRIDKEYORDER_H ? */

#include "gucefDRN_CDRNDataGridSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDRNDataGridSettings::ClassTypeName = "GUCEF::DRN::CDRNDataGridSettings";

/*-------------------------------------------------------------------------*/

CDRNDataGridSettings::CKeyRank::CKeyRank( void )
    : key()
    , weight( 1.0f )
    , group( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNDataGridSettings::CDRNDataGridSettings( void )
    : CORE::CIConfigurable()
    , m_name()
    , m_authority( DRN_AUTHORITY_HOST )
    , m_reliable( false )
    , m_reliableKeys()
    , m_sendRateHz( 20 )
    , m_maxBytesPerTick( 0 )
    , m_maxBytesPerSecond( 0 )
    , m_deltaAgainstAck( true )
    , m_capacity( 64 )
    , m_defaultQuantisation()
    , m_quantisation()
    , m_keyRanks()
    , m_notify( DRN_NOTIFY_PER_CHANGE )
    , m_priority( 1.0f )
    , m_snapshotOnSubscribe( true )
    , m_protection( DRN_PROTECTION_CONFIDENTIAL )
    , m_votePolicy()
    , m_keepOnHostLoss( true )
    , m_keyType( CORE::DATATABLE_TYPE_UNSUPPORTED )
    , m_valueType( CORE::DATATABLE_TYPE_UNSUPPORTED )
    , m_plan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNDataGridSettings::CDRNDataGridSettings( const CDRNDataGridSettings& src )
    : CORE::CIConfigurable( src )
    , m_name( src.m_name )
    , m_authority( src.m_authority )
    , m_reliable( src.m_reliable )
    , m_reliableKeys( src.m_reliableKeys )
    , m_sendRateHz( src.m_sendRateHz )
    , m_maxBytesPerTick( src.m_maxBytesPerTick )
    , m_maxBytesPerSecond( src.m_maxBytesPerSecond )
    , m_deltaAgainstAck( src.m_deltaAgainstAck )
    , m_capacity( src.m_capacity )
    , m_defaultQuantisation( src.m_defaultQuantisation )
    , m_quantisation( src.m_quantisation )
    , m_keyRanks( src.m_keyRanks )
    , m_notify( src.m_notify )
    , m_priority( src.m_priority )
    , m_snapshotOnSubscribe( src.m_snapshotOnSubscribe )
    , m_protection( src.m_protection )
    , m_votePolicy( src.m_votePolicy )
    , m_keepOnHostLoss( src.m_keepOnHostLoss )
    , m_keyType( src.m_keyType )
    , m_valueType( src.m_valueType )
    , m_plan( src.m_plan )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNDataGridSettings::~CDRNDataGridSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNDataGridSettings&
CDRNDataGridSettings::operator=( const CDRNDataGridSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        m_name = src.m_name;
        m_authority = src.m_authority;
        m_reliable = src.m_reliable;
        m_reliableKeys = src.m_reliableKeys;
        m_sendRateHz = src.m_sendRateHz;
        m_maxBytesPerTick = src.m_maxBytesPerTick;
        m_maxBytesPerSecond = src.m_maxBytesPerSecond;
        m_deltaAgainstAck = src.m_deltaAgainstAck;
        m_capacity = src.m_capacity;
        m_defaultQuantisation = src.m_defaultQuantisation;
        m_quantisation = src.m_quantisation;
        m_keyRanks = src.m_keyRanks;
        m_notify = src.m_notify;
        m_priority = src.m_priority;
        m_snapshotOnSubscribe = src.m_snapshotOnSubscribe;
        m_protection = src.m_protection;
        m_votePolicy = src.m_votePolicy;
        m_keepOnHostLoss = src.m_keepOnHostLoss;
        m_keyType = src.m_keyType;
        m_valueType = src.m_valueType;
        m_plan = src.m_plan;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CDRNQuantisation&
CDRNDataGridSettings::GetQuantisation( const CORE::CVariant& key ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_quantisation.size(); ++i )
        if ( CDRNGridKeyOrder::IsSameKey( m_quantisation[ i ].key, key ) )
            return m_quantisation[ i ].quantisation;
    return m_defaultQuantisation;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGridSettings::SetQuantisation( const CORE::CVariant& key, const CDRNQuantisation& keyQuantisation )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_quantisation.size(); ++i )
    {
        if ( CDRNGridKeyOrder::IsSameKey( m_quantisation[ i ].key, key ) )
        {
            m_quantisation[ i ].quantisation = keyQuantisation;
            return;
        }
    }
    CKeyQuantisation entry;
    entry.key = key;
    entry.quantisation = keyQuantisation;
    m_quantisation.push_back( entry );
}

/*-------------------------------------------------------------------------*/

const CDRNDataGridSettings::CKeyRank&
CDRNDataGridSettings::GetKeyRank( const CORE::CVariant& key ) const
{GUCEF_TRACE;

    static const CKeyRank noRank;
    for ( UInt32 i=0; i<m_keyRanks.size(); ++i )
        if ( CDRNGridKeyOrder::IsSameKey( m_keyRanks[ i ].key, key ) )
            return m_keyRanks[ i ];
    return noRank;
}

/*-------------------------------------------------------------------------*/

void
CDRNDataGridSettings::SetKeyRank( const CORE::CVariant& key, Float32 weight, UInt32 group )
{GUCEF_TRACE;

    UInt32 i = 0;
    while ( i < m_keyRanks.size() && !CDRNGridKeyOrder::IsSameKey( m_keyRanks[ i ].key, key ) )
        ++i;
    if ( i == m_keyRanks.size() )
        m_keyRanks.push_back( CKeyRank() );
    m_keyRanks[ i ].key = key;
    m_keyRanks[ i ].weight = weight;
    m_keyRanks[ i ].group = group;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGridSettings::IsReliableKey( const CORE::CVariant& key ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_reliableKeys.size(); ++i )
        if ( CDRNGridKeyOrder::IsSameKey( m_reliableKeys[ i ], key ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNDataGridSettings::AuthorityToString( TDRNAuthority value )
{GUCEF_TRACE;

    switch ( value )
    {
        case DRN_AUTHORITY_OWNER: return "OWNER";
        case DRN_AUTHORITY_PROPOSAL_VOTE: return "PROPOSAL_VOTE";
        default: return "HOST";
    }
}

/*-------------------------------------------------------------------------*/

TDRNAuthority
CDRNDataGridSettings::StringToAuthority( const CORE::CString& value, TDRNAuthority defaultAuthority )
{GUCEF_TRACE;

    CORE::CString lower = value.Lowercase();
    if ( lower == "host" )
        return DRN_AUTHORITY_HOST;
    if ( lower == "owner" )
        return DRN_AUTHORITY_OWNER;
    if ( lower == "proposal_vote" )
        return DRN_AUTHORITY_PROPOSAL_VOTE;
    return defaultAuthority;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNDataGridSettings::NotifyModeToString( TDRNNotifyMode mode )
{GUCEF_TRACE;

    switch ( mode )
    {
        case DRN_NOTIFY_PER_PACKET: return "PER_PACKET";
        case DRN_NOTIFY_POLL: return "POLL";
        default: return "PER_CHANGE";
    }
}

/*-------------------------------------------------------------------------*/

TDRNNotifyMode
CDRNDataGridSettings::StringToNotifyMode( const CORE::CString& mode, TDRNNotifyMode defaultMode )
{GUCEF_TRACE;

    CORE::CString lower = mode.Lowercase();
    if ( lower == "per_change" )
        return DRN_NOTIFY_PER_CHANGE;
    if ( lower == "per_packet" )
        return DRN_NOTIFY_PER_PACKET;
    if ( lower == "poll" )
        return DRN_NOTIFY_POLL;
    return defaultMode;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGridSettings::SaveConfig( CORE::CDataNode& cfg ) const
{GUCEF_TRACE;

    bool totalSuccess = true;
    totalSuccess = cfg.SetAttribute( "name", m_name ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "authority", AuthorityToString( m_authority ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "reliable", m_reliable ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "sendRateHz", m_sendRateHz ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxBytesPerTick", m_maxBytesPerTick ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "maxBytesPerSecond", m_maxBytesPerSecond ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "deltaAgainstAck", m_deltaAgainstAck ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "capacity", m_capacity ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "floatPrecision", m_defaultQuantisation.floatPrecision ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "intBits", m_defaultQuantisation.intBits ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "notify", NotifyModeToString( m_notify ) ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "priority", m_priority ) && totalSuccess;
    totalSuccess = cfg.SetAttribute( "snapshotOnSubscribe", m_snapshotOnSubscribe ) && totalSuccess;
    if ( !m_keepOnHostLoss )
        totalSuccess = cfg.SetAttribute( "keepOnHostLoss", m_keepOnHostLoss ) && totalSuccess;
    if ( DRN_PROTECTION_CONFIDENTIAL != m_protection )
        totalSuccess = cfg.SetAttribute( "protection", CDRNSecurityPolicy::ProtectionClassToString( m_protection ) ) && totalSuccess;
    if ( CORE::DATATABLE_TYPE_UNSUPPORTED != m_keyType )
        totalSuccess = cfg.SetAttribute( "keyType", CORE::CString( CORE::DataTableLogicalTypeToString( m_keyType ) ) ) && totalSuccess;
    if ( CORE::DATATABLE_TYPE_UNSUPPORTED != m_valueType )
        totalSuccess = cfg.SetAttribute( "valueType", CORE::CString( CORE::DataTableLogicalTypeToString( m_valueType ) ) ) && totalSuccess;

    for ( UInt32 i=0; i<m_reliableKeys.size(); ++i )
        totalSuccess = GUCEF_NULL != cfg.AddChildWithValue( "ReliableKey", m_reliableKeys[ i ] ) && totalSuccess;
    for ( UInt32 i=0; i<m_quantisation.size(); ++i )
    {
        CORE::CDataNode* child = cfg.AddChild( "Quantisation" );
        if ( GUCEF_NULL == child )
        {
            totalSuccess = false;
            continue;
        }
        CORE::CDataNode* keyNode = child->AddChildWithValue( "Key", m_quantisation[ i ].key );
        totalSuccess = GUCEF_NULL != keyNode && totalSuccess;
        totalSuccess = child->SetAttribute( "floatPrecision", m_quantisation[ i ].quantisation.floatPrecision ) && totalSuccess;
        totalSuccess = child->SetAttribute( "intBits", m_quantisation[ i ].quantisation.intBits ) && totalSuccess;
    }
    for ( UInt32 i=0; i<m_keyRanks.size(); ++i )
    {
        CORE::CDataNode* child = cfg.AddChild( "KeyRank" );
        if ( GUCEF_NULL == child )
        {
            totalSuccess = false;
            continue;
        }
        totalSuccess = GUCEF_NULL != child->AddChildWithValue( "Key", m_keyRanks[ i ].key ) && totalSuccess;
        totalSuccess = child->SetAttribute( "weight", m_keyRanks[ i ].weight ) && totalSuccess;
        totalSuccess = child->SetAttribute( "group", m_keyRanks[ i ].group ) && totalSuccess;
    }
    CORE::CDataNode* planNode = cfg.FindOrAddChild( "Plan" );
    totalSuccess = GUCEF_NULL != planNode && m_plan.SaveConfig( *planNode ) && totalSuccess;
    CORE::CDataNode* voteNode = cfg.FindOrAddChild( "VotePolicy" );
    totalSuccess = GUCEF_NULL != voteNode && m_votePolicy.SaveConfig( *voteNode ) && totalSuccess;
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
CDRNDataGridSettings::LoadConfig( const CORE::CDataNode& cfg )
{GUCEF_TRACE;

    m_name = cfg.GetAttributeValueOrChildValueByName( "name" ).AsString( m_name, true );
    m_authority = StringToAuthority( cfg.GetAttributeValueOrChildValueByName( "authority" ).AsString( AuthorityToString( m_authority ), true ), m_authority );
    m_reliable = cfg.GetAttributeValueOrChildValueByName( "reliable" ).AsBool( m_reliable, true );
    m_sendRateHz = cfg.GetAttributeValueOrChildValueByName( "sendRateHz" ).AsUInt32( m_sendRateHz, true );
    m_maxBytesPerTick = cfg.GetAttributeValueOrChildValueByName( "maxBytesPerTick" ).AsUInt32( m_maxBytesPerTick, true );
    m_maxBytesPerSecond = cfg.GetAttributeValueOrChildValueByName( "maxBytesPerSecond" ).AsUInt32( m_maxBytesPerSecond, true );
    m_deltaAgainstAck = cfg.GetAttributeValueOrChildValueByName( "deltaAgainstAck" ).AsBool( m_deltaAgainstAck, true );
    m_capacity = cfg.GetAttributeValueOrChildValueByName( "capacity" ).AsUInt32( m_capacity, true );
    m_defaultQuantisation.floatPrecision = cfg.GetAttributeValueOrChildValueByName( "floatPrecision" ).AsInt32( m_defaultQuantisation.floatPrecision, true );
    m_defaultQuantisation.intBits = cfg.GetAttributeValueOrChildValueByName( "intBits" ).AsUInt32( m_defaultQuantisation.intBits, true );
    m_notify = StringToNotifyMode( cfg.GetAttributeValueOrChildValueByName( "notify" ).AsString( NotifyModeToString( m_notify ), true ), m_notify );
    m_priority = cfg.GetAttributeValueOrChildValueByName( "priority" ).AsFloat32( m_priority, true );
    m_snapshotOnSubscribe = cfg.GetAttributeValueOrChildValueByName( "snapshotOnSubscribe" ).AsBool( m_snapshotOnSubscribe, true );
    m_keepOnHostLoss = cfg.GetAttributeValueOrChildValueByName( "keepOnHostLoss" ).AsBool( m_keepOnHostLoss, true );
    m_protection = CDRNSecurityPolicy::StringToProtectionClass( cfg.GetAttributeValueOrChildValueByName( "protection" ).AsString( CDRNSecurityPolicy::ProtectionClassToString( m_protection ), true ), m_protection );
    m_keyType = CORE::DATATABLE_TYPE_UNSUPPORTED;
    m_valueType = CORE::DATATABLE_TYPE_UNSUPPORTED;
    CORE::DataTableLogicalTypeFromString( cfg.GetAttributeValueOrChildValueByName( "keyType" ).AsString( CORE::CString::Empty, true ), m_keyType );
    CORE::DataTableLogicalTypeFromString( cfg.GetAttributeValueOrChildValueByName( "valueType" ).AsString( CORE::CString::Empty, true ), m_valueType );

    m_reliableKeys.clear();
    m_quantisation.clear();
    m_keyRanks.clear();
    bool isPlanKnown = true;
    CORE::CDataNode::const_iterator i = cfg.ConstBegin();
    while ( i != cfg.ConstEnd() )
    {
        const CORE::CDataNode* child = (*i);
        if ( GUCEF_NULL != child )
        {
            if ( child->GetName() == "ReliableKey" )
            {
                m_reliableKeys.push_back( child->GetValue() );
            }
            else
            if ( child->GetName() == "Quantisation" )
            {
                CKeyQuantisation entry;
                const CORE::CDataNode* keyNode = child->FindChild( "Key" );
                if ( GUCEF_NULL != keyNode )
                    entry.key = keyNode->GetValue();
                entry.quantisation.floatPrecision = child->GetAttributeValueOrChildValueByName( "floatPrecision" ).AsInt32( -1, true );
                entry.quantisation.intBits = child->GetAttributeValueOrChildValueByName( "intBits" ).AsUInt32( 0, true );
                m_quantisation.push_back( entry );
            }
            else
            if ( child->GetName() == "KeyRank" )
            {
                CKeyRank entry;
                const CORE::CDataNode* keyNode = child->FindChild( "Key" );
                if ( GUCEF_NULL != keyNode )
                    entry.key = keyNode->GetValue();
                entry.weight = child->GetAttributeValueOrChildValueByName( "weight" ).AsFloat32( 1.0f, true );
                entry.group = child->GetAttributeValueOrChildValueByName( "group" ).AsUInt32( 0, true );
                m_keyRanks.push_back( entry );
            }
            else
            if ( child->GetName() == "Plan" )
            {
                isPlanKnown = m_plan.LoadConfig( *child );
            }
            else
            if ( child->GetName() == "VotePolicy" )
            {
                m_votePolicy.LoadConfig( *child );
            }
        }
        ++i;
    }
    return isPlanKnown;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNDataGridSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
