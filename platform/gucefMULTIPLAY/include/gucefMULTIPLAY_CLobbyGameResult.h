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

#ifndef GUCEF_MULTIPLAY_CLOBBYGAMERESULT_H
#define GUCEF_MULTIPLAY_CLOBBYGAMERESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_MULTIPLAY_MACROS_H
#include "gucefMULTIPLAY_macros.h"
#define GUCEF_MULTIPLAY_MACROS_H
#endif /* GUCEF_MULTIPLAY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How a game ended by a decision of its members, as one of them tells the lobby: the name of the choice of the member
 *  vote, who was missing and how often, and who was dropped. Every node reports; the lobby counts the report of the side
 *  that has the majority of the match.
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbyGameResult
{
    public:

    static const UInt32 MaxEntries = 1024;

    /** A member that was not heard */
    class GUCEF_MULTIPLAY_EXPORT_CPP CMissingMember
    {
        public:

        CORE::CString memberId;
        UInt32 timesMissing;
        UInt32 missingForMs;

        CMissingMember( void );
    };

    typedef GUCEF::vector< CMissingMember > TMissingMemberVector;

    CORE::CString m_lobbyId;                      /**< filled by the lobby */
    CORE::CString m_choiceName;                   /**< of the vote that ended the game, empty when it ended otherwise */
    UInt32 m_closeReason;                         /**< CDRNSession::GetCloseReason() */
    UInt32 m_term;                                /**< of the leadership at the end */
    TMissingMemberVector m_missing;
    CORE::CString::StringVector m_droppedMemberIds;
    UInt32 m_reporterCount;                       /**< filled by the lobby: how many members reported this very outcome */
    bool m_isSettled;                             /**< filled by the lobby: it counts, the members that could decide agree */

    CLobbyGameResult( void );

    /** Whether the other report tells of the same outcome: the same choice, reason and dropped members */
    bool IsSameOutcome( const CLobbyGameResult& other ) const;

    void SaveTo( CORE::CDataNode& node ) const;

    /** False when the data is larger than it can be */
    bool LoadFrom( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTCloneableObj< CLobbyGameResult > CLobbyGameResultEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MULTIPLAY_CLOBBYGAMERESULT_H ? */
