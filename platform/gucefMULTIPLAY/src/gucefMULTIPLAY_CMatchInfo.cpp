/*
 *  gucefMULTIPLAY: GUCEF module providing multiplayer RAD functionality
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

#ifndef GUCEF_MULTIPLAY_CMATCHID_H
#include "gucefMULTIPLAY_CMatchId.h"
#define GUCEF_MULTIPLAY_CMATCHID_H
#endif /* GUCEF_MULTIPLAY_CMATCHID_H ? */

#ifndef GUCEF_MULTIPLAY_CMATCHSIGNING_H
#include "gucefMULTIPLAY_CMatchSigning.h"
#define GUCEF_MULTIPLAY_CMATCHSIGNING_H
#endif /* GUCEF_MULTIPLAY_CMATCHSIGNING_H ? */

#include "gucefMULTIPLAY_CMatchInfo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMatchInfo::CMatchInfo( void )
    : CORE::CIDataNodeSerializable()
    , m_matchId()
    , m_title()
    , m_gameId()
    , m_gameVersion()
    , m_rulesetId()
    , m_contentHash()
    , m_backend()
    , m_mode( MATCHMODE_ASYNC )
    , m_status( MATCHSTATUS_FORMING )
    , m_decisionPolicy( MATCHDECISIONPOLICY_VOTE )
    , m_creatorUserId()
    , m_closedByUserId()
    , m_createdAt( 0 )
    , m_participants()
    , m_settings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMatchInfo::CMatchInfo( const CMatchInfo& src )
    : CORE::CIDataNodeSerializable( src )
    , m_matchId( src.m_matchId )
    , m_title( src.m_title )
    , m_gameId( src.m_gameId )
    , m_gameVersion( src.m_gameVersion )
    , m_rulesetId( src.m_rulesetId )
    , m_contentHash( src.m_contentHash )
    , m_backend( src.m_backend )
    , m_mode( src.m_mode )
    , m_status( src.m_status )
    , m_decisionPolicy( src.m_decisionPolicy )
    , m_creatorUserId( src.m_creatorUserId )
    , m_closedByUserId( src.m_closedByUserId )
    , m_createdAt( src.m_createdAt )
    , m_participants( src.m_participants )
    , m_settings( src.m_settings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMatchInfo::~CMatchInfo()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMatchInfo&
CMatchInfo::operator=( const CMatchInfo& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_matchId = src.m_matchId;
        m_title = src.m_title;
        m_gameId = src.m_gameId;
        m_gameVersion = src.m_gameVersion;
        m_rulesetId = src.m_rulesetId;
        m_contentHash = src.m_contentHash;
        m_backend = src.m_backend;
        m_mode = src.m_mode;
        m_status = src.m_status;
        m_decisionPolicy = src.m_decisionPolicy;
        m_creatorUserId = src.m_creatorUserId;
        m_closedByUserId = src.m_closedByUserId;
        m_createdAt = src.m_createdAt;
        m_participants = src.m_participants;
        m_settings = src.m_settings;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CMatchParticipant*
CMatchInfo::FindParticipant( const CORE::CString& userId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_participants.size(); ++i )
        if ( m_participants[ i ].userId == userId )
            return &m_participants[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CMatchParticipant*
CMatchInfo::FindParticipant( const CORE::CString& userId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_participants.size(); ++i )
        if ( m_participants[ i ].userId == userId )
            return &m_participants[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CMatchParticipant*
CMatchInfo::FindParticipantByKey( const CORE::CString& publicKeyHex ) const
{GUCEF_TRACE;

    CORE::CString lower = publicKeyHex.Lowercase();
    for ( size_t i=0; i<m_participants.size(); ++i )
        if ( m_participants[ i ].publicKey.Lowercase() == lower )
            return &m_participants[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CMatchInfo::GetEligibleVoterCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_participants.size(); ++i )
        if ( m_participants[ i ].IsEligibleVoter() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatchInfo::GetSetting( const CORE::CString& key, const CORE::CString& defaultValue ) const
{GUCEF_TRACE;

    TSettingsMap::const_iterator i = m_settings.find( key );
    return i == m_settings.end() ? defaultValue : (*i).second;
}

/*-------------------------------------------------------------------------*/

void
CMatchInfo::SetSetting( const CORE::CString& key, const CORE::CString& value )
{GUCEF_TRACE;

    m_settings[ key ] = value;
}

/*-------------------------------------------------------------------------*/

void
CMatchInfo::WriteSigningBytes( CMatchBinaryWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteUInt32( 1 );    // layout version
    writer.WriteString( m_matchId );
    writer.WriteString( m_title );
    writer.WriteString( m_gameId );
    writer.WriteString( m_gameVersion );
    writer.WriteString( m_rulesetId );
    writer.WriteString( m_contentHash );
    writer.WriteString( m_backend );
    writer.WriteUInt8( (UInt8) m_mode );
    writer.WriteUInt8( (UInt8) m_decisionPolicy );
    writer.WriteString( m_creatorUserId );
    writer.WriteInt64( m_createdAt );
    writer.WriteUInt32( (UInt32) m_participants.size() );
    for ( size_t i=0; i<m_participants.size(); ++i )
        m_participants[ i ].WriteSigningBytes( writer );
    writer.WriteUInt32( (UInt32) m_settings.size() );
    TSettingsMap::const_iterator s = m_settings.begin();
    while ( s != m_settings.end() )
    {
        writer.WriteString( (*s).first );
        writer.WriteString( (*s).second );
        ++s;
    }
}

/*-------------------------------------------------------------------------*/

void
CMatchInfo::GetSigningBytes( CORE::CDynamicBuffer& bytes ) const
{GUCEF_TRACE;

    bytes.Clear();
    CMatchBinaryWriter writer( bytes );
    WriteSigningBytes( writer );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatchInfo::GetDigest( void ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    GetSigningBytes( bytes );
    return CMatchSigning::Sha256Hex( bytes.GetConstBufferPtr(), bytes.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
CMatchInfo::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( !CMatchId::IsValid( m_matchId ) )
    {
        reason = "The match id is not valid";
        return false;
    }
    if ( m_title.Length() > MaxTextLength || m_gameId.Length() > MaxTextLength || m_gameVersion.Length() > MaxTextLength ||
         m_rulesetId.Length() > MaxTextLength || m_backend.Length() > MaxTextLength || m_contentHash.Length() > MaxContentHashLength )
    {
        reason = "A text of the match is too long";
        return false;
    }
    if ( m_participants.empty() || m_participants.size() > MaxParticipants )
    {
        reason = "A match has one to sixteen participants";
        return false;
    }
    if ( m_settings.size() > MaxSettings )
    {
        reason = "The match has too many settings";
        return false;
    }
    TSettingsMap::const_iterator s = m_settings.begin();
    while ( s != m_settings.end() )
    {
        if ( (*s).first.IsNULLOrEmpty() || (*s).first.Length() > MaxSettingKeyLength || (*s).second.Length() > MaxSettingValueLength )
        {
            reason = "A setting of the match is not valid";
            return false;
        }
        ++s;
    }

    bool creatorFound = false;
    for ( size_t i=0; i<m_participants.size(); ++i )
    {
        if ( !m_participants[ i ].IsValid( reason ) )
            return false;
        for ( size_t j=0; j<i; ++j )
        {
            if ( m_participants[ j ].userId == m_participants[ i ].userId || m_participants[ j ].slot == m_participants[ i ].slot )
            {
                reason = "Two participants have the same user id or slot";
                return false;
            }
        }
        if ( m_participants[ i ].userId == m_creatorUserId )
            creatorFound = true;
    }
    if ( !creatorFound )
    {
        reason = "The creator is not one of the participants";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatchInfo::Serialize( CORE::CDataNode& domRootNode                        ,
                       const CORE::CDataNodeSerializableSettings& serializerSettings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "matchId", m_matchId );
    domRootNode.SetAttribute( "title", m_title );
    domRootNode.SetAttribute( "gameId", m_gameId );
    domRootNode.SetAttribute( "gameVersion", m_gameVersion );
    domRootNode.SetAttribute( "rulesetId", m_rulesetId );
    domRootNode.SetAttribute( "contentHash", m_contentHash );
    domRootNode.SetAttribute( "backend", m_backend );
    domRootNode.SetAttribute( "mode", CORE::CString( MatchModeToString( m_mode ) ) );
    domRootNode.SetAttribute( "status", CORE::CString( MatchStatusToString( m_status ) ) );
    domRootNode.SetAttribute( "decisionPolicy", CORE::CString( MatchDecisionPolicyToString( m_decisionPolicy ) ) );
    domRootNode.SetAttribute( "creatorUserId", m_creatorUserId );
    domRootNode.SetAttribute( "closedByUserId", m_closedByUserId );
    domRootNode.SetAttribute( "createdAt", m_createdAt );

    CORE::CDataNode* participantsNode = domRootNode.AddChild( "participants", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_participants.size(); ++i )
        m_participants[ i ].Serialize( *participantsNode->AddChild( "participant", GUCEF_DATATYPE_OBJECT ), serializerSettings );

    CORE::CDataNode* settingsNode = domRootNode.AddChild( "settings", GUCEF_DATATYPE_OBJECT );
    TSettingsMap::const_iterator s = m_settings.begin();
    while ( s != m_settings.end() )
    {
        settingsNode->SetAttribute( (*s).first, (*s).second );
        ++s;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatchInfo::Deserialize( const CORE::CDataNode& domRootNode                  ,
                         const CORE::CDataNodeSerializableSettings& serializerSettings )
{GUCEF_TRACE;

    m_matchId = domRootNode.GetAttributeValueOrChildValueByName( "matchId" ).AsString( CORE::CString::Empty, true );
    m_title = domRootNode.GetAttributeValueOrChildValueByName( "title" ).AsString( CORE::CString::Empty, true );
    m_gameId = domRootNode.GetAttributeValueOrChildValueByName( "gameId" ).AsString( CORE::CString::Empty, true );
    m_gameVersion = domRootNode.GetAttributeValueOrChildValueByName( "gameVersion" ).AsString( CORE::CString::Empty, true );
    m_rulesetId = domRootNode.GetAttributeValueOrChildValueByName( "rulesetId" ).AsString( CORE::CString::Empty, true );
    m_contentHash = domRootNode.GetAttributeValueOrChildValueByName( "contentHash" ).AsString( CORE::CString::Empty, true );
    m_backend = domRootNode.GetAttributeValueOrChildValueByName( "backend" ).AsString( CORE::CString::Empty, true );
    m_mode = StringToMatchMode( domRootNode.GetAttributeValueOrChildValueByName( "mode" ).AsString( CORE::CString::Empty, true ) );
    m_status = StringToMatchStatus( domRootNode.GetAttributeValueOrChildValueByName( "status" ).AsString( CORE::CString::Empty, true ) );
    m_decisionPolicy = StringToMatchDecisionPolicy( domRootNode.GetAttributeValueOrChildValueByName( "decisionPolicy" ).AsString( CORE::CString::Empty, true ) );
    m_creatorUserId = domRootNode.GetAttributeValueOrChildValueByName( "creatorUserId" ).AsString( CORE::CString::Empty, true );
    m_closedByUserId = domRootNode.GetAttributeValueOrChildValueByName( "closedByUserId" ).AsString( CORE::CString::Empty, true );
    m_createdAt = domRootNode.GetAttributeValueOrChildValueByName( "createdAt" ).AsInt64( 0, true );

    // stored data is not trusted either: a bounded number of participants and settings is read
    m_participants.clear();
    const CORE::CDataNode* participantsNode = domRootNode.FindChild( "participants" );
    if ( GUCEF_NULL != participantsNode )
    {
        CORE::CDataNode::const_iterator i = participantsNode->ConstBegin();
        while ( i != participantsNode->ConstEnd() && m_participants.size() <= MaxParticipants )
        {
            CMatchParticipant participant;
            if ( participant.Deserialize( *(*i), serializerSettings ) )
                m_participants.push_back( participant );
            ++i;
        }
    }

    m_settings.clear();
    const CORE::CDataNode* settingsNode = domRootNode.FindChild( "settings" );
    if ( GUCEF_NULL != settingsNode )
    {
        CORE::CDataNode::TAttributeMap::const_iterator a = settingsNode->AttributeBegin();
        while ( a != settingsNode->AttributeEnd() && m_settings.size() <= MaxSettings )
        {
            m_settings[ (*a).first ] = (*a).second.AsString( CORE::CString::Empty, true );
            ++a;
        }
    }
    return CMatchId::IsValid( m_matchId );
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CMatchInfo::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CMatchInfo( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMatchInfo::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MULTIPLAY::CMatchInfo";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const char*
CMatchInfo::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CMatchInfo::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::MULTIPLAY::CMatchInfo";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
