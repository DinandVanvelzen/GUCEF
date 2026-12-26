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

#include "gucefMULTIPLAY_CLobbyGameResult.h"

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

CLobbyGameResult::CMissingMember::CMissingMember( void )
    : memberId()
    , timesMissing( 0 )
    , missingForMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyGameResult::CLobbyGameResult( void )
    : m_lobbyId()
    , m_choiceName()
    , m_closeReason( 0 )
    , m_term( 0 )
    , m_missing()
    , m_droppedMemberIds()
    , m_reporterCount( 0 )
    , m_isSettled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLobbyGameResult::IsSameOutcome( const CLobbyGameResult& other ) const
{GUCEF_TRACE;

    if ( m_choiceName != other.m_choiceName || m_closeReason != other.m_closeReason )
        return false;
    CORE::CString::StringSet own( m_droppedMemberIds.begin(), m_droppedMemberIds.end() );
    CORE::CString::StringSet others( other.m_droppedMemberIds.begin(), other.m_droppedMemberIds.end() );
    return own == others;
}

/*-------------------------------------------------------------------------*/

void
CLobbyGameResult::SaveTo( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "lobbyId", m_lobbyId );
    node.SetAttribute( "choice", m_choiceName );
    node.SetAttribute( "closeReason", m_closeReason );
    node.SetAttribute( "term", m_term );
    node.SetAttribute( "reporters", m_reporterCount );
    node.SetAttribute( "settled", m_isSettled );
    CORE::CDataNode* missingNode = node.AddChild( "missing", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_missing.size(); ++i )
    {
        CORE::CDataNode* entry = missingNode->AddChild( "member", GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "id", m_missing[ i ].memberId );
        entry->SetAttribute( "times", m_missing[ i ].timesMissing );
        entry->SetAttribute( "forMs", m_missing[ i ].missingForMs );
    }
    node.SetValuesOfChildByName( "dropped", m_droppedMemberIds );
}

/*-------------------------------------------------------------------------*/

bool
CLobbyGameResult::LoadFrom( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_lobbyId = node.GetAttributeValueOrChildValueByName( "lobbyId" ).AsString( CORE::CString::Empty, true );
    m_choiceName = node.GetAttributeValueOrChildValueByName( "choice" ).AsString( CORE::CString::Empty, true );
    m_closeReason = node.GetAttributeValueOrChildValueByName( "closeReason" ).AsUInt32( 0, true );
    m_term = node.GetAttributeValueOrChildValueByName( "term" ).AsUInt32( 0, true );
    m_reporterCount = node.GetAttributeValueOrChildValueByName( "reporters" ).AsUInt32( 0, true );
    m_isSettled = node.GetAttributeValueOrChildValueByName( "settled" ).AsBool( false, true );
    m_missing.clear();
    const CORE::CDataNode* missingNode = node.FindChild( "missing" );
    if ( GUCEF_NULL != missingNode )
    {
        CORE::CDataNode::const_iterator i = missingNode->ConstBegin();
        while ( i != missingNode->ConstEnd() )
        {
            if ( m_missing.size() >= MaxEntries )
                return false;
            CMissingMember member;
            member.memberId = (*i)->GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true );
            member.timesMissing = (*i)->GetAttributeValueOrChildValueByName( "times" ).AsUInt32( 0, true );
            member.missingForMs = (*i)->GetAttributeValueOrChildValueByName( "forMs" ).AsUInt32( 0, true );
            m_missing.push_back( member );
            ++i;
        }
    }
    m_droppedMemberIds.clear();
    node.GetValuesOfChildByName( "dropped", m_droppedMemberIds );
    return m_droppedMemberIds.size() <= MaxEntries && m_choiceName.Length() <= 256;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
