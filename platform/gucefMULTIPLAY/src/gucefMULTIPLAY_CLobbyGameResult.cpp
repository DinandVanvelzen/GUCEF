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
    : lobbyId()
    , choiceName()
    , closeReason( 0 )
    , term( 0 )
    , missing()
    , droppedMemberIds()
    , reporterCount( 0 )
    , isSettled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLobbyGameResult::IsSameOutcome( const CLobbyGameResult& other ) const
{GUCEF_TRACE;

    if ( choiceName != other.choiceName || closeReason != other.closeReason )
        return false;
    CORE::CString::StringSet own( droppedMemberIds.begin(), droppedMemberIds.end() );
    CORE::CString::StringSet others( other.droppedMemberIds.begin(), other.droppedMemberIds.end() );
    return own == others;
}

/*-------------------------------------------------------------------------*/

void
CLobbyGameResult::SaveTo( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "lobbyId", lobbyId );
    node.SetAttribute( "choice", choiceName );
    node.SetAttribute( "closeReason", closeReason );
    node.SetAttribute( "term", term );
    node.SetAttribute( "reporters", reporterCount );
    node.SetAttribute( "settled", isSettled );
    CORE::CDataNode* missingNode = node.AddChild( "missing", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<missing.size(); ++i )
    {
        CORE::CDataNode* entry = missingNode->AddChild( "member", GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "id", missing[ i ].memberId );
        entry->SetAttribute( "times", missing[ i ].timesMissing );
        entry->SetAttribute( "forMs", missing[ i ].missingForMs );
    }
    node.SetValuesOfChildByName( "dropped", droppedMemberIds );
}

/*-------------------------------------------------------------------------*/

bool
CLobbyGameResult::LoadFrom( const CORE::CDataNode& node )
{GUCEF_TRACE;

    lobbyId = node.GetAttributeValueOrChildValueByName( "lobbyId" ).AsString( CORE::CString::Empty, true );
    choiceName = node.GetAttributeValueOrChildValueByName( "choice" ).AsString( CORE::CString::Empty, true );
    closeReason = node.GetAttributeValueOrChildValueByName( "closeReason" ).AsUInt32( 0, true );
    term = node.GetAttributeValueOrChildValueByName( "term" ).AsUInt32( 0, true );
    reporterCount = node.GetAttributeValueOrChildValueByName( "reporters" ).AsUInt32( 0, true );
    isSettled = node.GetAttributeValueOrChildValueByName( "settled" ).AsBool( false, true );
    missing.clear();
    const CORE::CDataNode* missingNode = node.FindChild( "missing" );
    if ( GUCEF_NULL != missingNode )
    {
        CORE::CDataNode::const_iterator i = missingNode->ConstBegin();
        while ( i != missingNode->ConstEnd() )
        {
            if ( missing.size() >= MaxEntries )
                return false;
            CMissingMember member;
            member.memberId = (*i)->GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true );
            member.timesMissing = (*i)->GetAttributeValueOrChildValueByName( "times" ).AsUInt32( 0, true );
            member.missingForMs = (*i)->GetAttributeValueOrChildValueByName( "forMs" ).AsUInt32( 0, true );
            missing.push_back( member );
            ++i;
        }
    }
    droppedMemberIds.clear();
    node.GetValuesOfChildByName( "dropped", droppedMemberIds );
    return droppedMemberIds.size() <= MaxEntries && choiceName.Length() <= 256;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
