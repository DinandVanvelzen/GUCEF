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

#ifndef GUCEF_MULTIPLAY_CLOBBYHOSTREPORT_H
#define GUCEF_MULTIPLAY_CLOBBYHOSTREPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#include "gucefDRN_CDRNLeaderChangeInfo.h"
#define GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#endif /* GUCEF_DRN_CDRNLEADERCHANGEINFO_H ? */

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
 *  What a member of a game with a leader election tells the lobby about the host it follows, made from the data of
 *  CDRNSession::LeaderChangedEvent. The lobby takes a new host once a quorum of the members of the match reports the
 *  same one; it names that host in the launch descriptions of those who join the match later.
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbyHostReport
{
    public:

    UInt32 m_term;                                /**< of the leadership, rises with every change */
    CORE::CString m_hostMemberId;                 /**< the lobby member id of the new host */
    UInt32 m_hostPeerId;                          /**< its peer id in the game session */
    CORE::CString m_digest;                       /**< hex of the digest of the round, empty without an election */
    DRN::TDRNLeaderCheckVector m_checks;          /**< the CHECKs of the round */

    CLobbyHostReport( void );

    /** @param memberId the lobby member id of the new leader, for instance from CDRNSession::GetMemberAuthResult() */
    static CLobbyHostReport FromLeaderChange( const DRN::CDRNLeaderChangeInfo& info, const CORE::CString& memberId );

    /** The number of members whose CHECK agrees with the digest of this report */
    UInt32 CountAgreeingChecks( void ) const;

    /** Whether the other report names the same host of the same term by the same round */
    bool IsSameChange( const CLobbyHostReport& other ) const;

    void SaveTo( CORE::CDataNode& node ) const;

    /** False when the data cannot be: no term, no host, too many checks or a digest that is not one */
    bool LoadFrom( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MULTIPLAY_CLOBBYHOSTREPORT_H ? */
