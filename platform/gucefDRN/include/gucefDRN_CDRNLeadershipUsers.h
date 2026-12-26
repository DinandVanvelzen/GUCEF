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

#ifndef GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#define GUCEF_DRN_CDRNLEADERSHIPUSERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#include "gucefDRN_CIDRNLeadershipUser.h"
#define GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#endif /* GUCEF_DRN_CIDRNLEADERSHIPUSER_H ? */

#ifndef GUCEF_DRN_CDRNLEADERTAKEOVERACK_H
#include "gucefDRN_CDRNLeaderTakeOverAck.h"
#define GUCEF_DRN_CDRNLEADERTAKEOVERACK_H
#endif /* GUCEF_DRN_CDRNLEADERTAKEOVERACK_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPBLOCK_H
#include "gucefDRN_CDRNLeadershipBlock.h"
#define GUCEF_DRN_CDRNLEADERSHIPBLOCK_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPBLOCK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNSession;

/**
 *  The users of the leadership of a session (CIDRNLeadershipUser) and the calls to all of them, in the order they were
 *  added. A user may remove itself or another one from within a call.
 *  Under the node lock, on the node's thread; adding and removing on any thread.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeadershipUsers
{
    public:

    explicit CDRNLeadershipUsers( CDRNSession& session );

    ~CDRNLeadershipUsers();

    /** False when the name is empty, too long or taken, or there are DRN_MAX_LEADERSHIP_USERS */
    bool Add( CIDRNLeadershipUser& user );

    bool Remove( CIDRNLeadershipUser& user );

    /** The names in ascending order, as CDRNLeaderRoster::userNames has them */
    void GetNames( CORE::CString::StringVector& names ) const;

    /** Tells the users, unless they are suspended */
    void Suspend( void );

    bool IsSuspended( void ) const;

    /** A new session: nobody is told */
    void Reset( void );

    /** The block of every user here. False when one is larger than maxContributionBytes: this member cannot contribute */
    bool WriteContributions( TDRNLeadershipBlockVector& blocks );

    /** On the new leader, with the answers of a quorum, its own included. Each user gets the blocks of its name */
    bool Take( const TDRNLeaderTakeOverAckVector& answers );

    bool AreReady( void ) const;

    bool WriteResumes( TDRNLeadershipBlockVector& blocks );

    /** False when a user has no block or cannot go on */
    bool Resume( const TDRNLeadershipBlockVector& blocks );

    void OnMemberMissing( UInt32 peerId );
    void OnMemberBack( UInt32 oldPeerId, UInt32 peerId );
    void OnMemberDropped( const CDRNDroppedMemberInfo& info );

    UInt64 GetProgress( void ) const;

    private:

    typedef GUCEF::vector< CIDRNLeadershipUser* > TUserVector;

    CDRNLeadershipUsers( const CDRNLeadershipUsers& src );
    CDRNLeadershipUsers& operator=( const CDRNLeadershipUsers& src );

    bool IsRegistered( const CIDRNLeadershipUser* user ) const;
    bool IsSizeAllowed( const CORE::CString& userName, UInt32 size ) const;

    CDRNSession* m_session;
    TUserVector m_users;
    bool m_isSuspended;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERSHIPUSERS_H ? */
