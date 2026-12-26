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

#ifndef GUCEF_DRN_CIDRNSESSIONPART_H
#define GUCEF_DRN_CIDRNSESSIONPART_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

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

/**
 *  A part of a session that keeps the leadership going, in the module only. CDRNSession makes the parts and hands each
 *  opcode of the class SESSION from DRN_SESSION_ROSTER on to the part it belongs to. A part sends with
 *  CDRNSession::SendPartMessage() and SendPartMessageToAll().
 *
 *  Nothing but OnPartReset() is called while the leader election of the session is off. All calls are made under the
 *  node lock on the thread that works the node.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNSessionPart
{
    public:

    CIDRNSessionPart( void );

    virtual ~CIDRNSessionPart();

    /** A message of another member, over its link or passed on by one hop. False when the message cannot be */
    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) = 0;

    virtual void OnPartTick( UInt64 nodeNow ) = 0;

    /** The session ended or a new one begins */
    virtual void OnPartReset( void ) = 0;

    /** This member hosts the session as its first leader */
    virtual void OnHosting( void );

    /** This member joined: the leader is linked, the other members are not known yet */
    virtual void OnJoined( void );

    /** Leader: a new member got its JOINED and nothing else yet. What is sent to it here arrives before MEMBER_LIST */
    virtual void OnMemberAdmitted( UInt32 peerId );

    /** A member was added (leader: after the others heard of it) */
    virtual void OnMemberJoined( UInt32 peerId );

    /** A member left or was dropped, reason being one of TDRNLeaveReason */
    virtual void OnMemberRemoved( UInt32 peerId, UInt32 reason );

    /** There is a link with the member, of data or standby. For a new member on the leader before OnMemberAdmitted() */
    virtual void OnMemberLinkUp( UInt32 peerId );

    /** The link with the member closed; it is still a member */
    virtual void OnMemberLinkLost( UInt32 peerId );

    private:

    CIDRNSessionPart( const CIDRNSessionPart& src );
    CIDRNSessionPart& operator=( const CIDRNSessionPart& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNSESSIONPART_H ? */
