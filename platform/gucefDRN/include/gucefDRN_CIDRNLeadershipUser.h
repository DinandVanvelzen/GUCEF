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

#ifndef GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#define GUCEF_DRN_CIDRNLEADERSHIPUSER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNCONTRIBUTION_H
#include "gucefDRN_CDRNContribution.h"
#define GUCEF_DRN_CDRNCONTRIBUTION_H
#endif /* GUCEF_DRN_CDRNCONTRIBUTION_H ? */

#ifndef GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H
#include "gucefDRN_CDRNDroppedMemberInfo.h"
#define GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H
#endif /* GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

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
 *  What keeps state at the leader (sequencer) of a session and takes it over when another member becomes the leader:
 *  the grids and streams, a lockstep run, or an object of the application (CDRNSession::AddLeadershipUser()).
 *
 *  All members have the same users, known by their names. In a change of leader every member is told
 *  OnLeadershipSuspended() and writes a contribution. The new leader gets those of a quorum, its own included
 *  (OnLeadershipTaken()), rebuilds the state and says when it is done (IsReadyToLead()). Then it writes what all need
 *  to go on (WriteResume()), and every member, the new leader included, goes on with OnLeadershipResumed().
 *  A round can fail between any two of these calls. Then OnLeadershipSuspended() is not called again and the next round
 *  asks for a new contribution.
 *
 *  Called under the node lock, on the thread that works the node, as CIDRNSessionComponent is. Not owned by the session.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNLeadershipUser
{
    public:

    CIDRNLeadershipUser( void );

    virtual ~CIDRNLeadershipUser();

    /** The same on every member, at most DRN_MAX_LEADERSHIP_NAME bytes; "drn." is for those of DRN itself */
    virtual CORE::CString GetLeadershipUserName( void ) const = 0;

    /** The leader is lost or hands over: nothing is ordered until OnLeadershipResumed() */
    virtual void OnLeadershipSuspended( CDRNSession& session ) = 0;

    /** What this member has that a new leader needs, at most CDRNLeaderElectionSettings::maxContributionBytes */
    virtual void WriteContribution( CDRNSession& session, CDRNWireWriter& writer ) = 0;

    /** This member is the new leader: false when it cannot be with these contributions, the round fails then */
    virtual bool OnLeadershipTaken( CDRNSession& session, const TDRNContributionVector& contributions ) = 0;

    /** Asked on the new leader after OnLeadershipTaken() until it is true, at most for takeOverTimeoutMs */
    virtual bool IsReadyToLead( const CDRNSession& session ) const = 0;

    /** On the new leader: what every member needs to go on, at most maxContributionBytes */
    virtual void WriteResume( CDRNSession& session, CDRNWireWriter& writer ) = 0;

    /** Goes on under the new leader. False when this member cannot: it leaves the session */
    virtual bool OnLeadershipResumed( CDRNSession& session, CDRNWireReader& reader ) = 0;

    /** A member is not heard. It stays a member until it is dropped */
    virtual void OnMemberMissing( CDRNSession& session, UInt32 peerId );

    /** A missing or dropped member is there again, with the same peer id or another one */
    virtual void OnMemberBack( CDRNSession& session, UInt32 oldPeerId, UInt32 peerId );

    /** A member is no member any more and may come back, before OnMemberLeft() of the session components */
    virtual void OnMemberDropped( CDRNSession& session, const CDRNDroppedMemberInfo& info );

    /** How far this member is, to compare two halves that went on apart. Default 0; the highest of all users counts */
    virtual UInt64 GetProgress( const CDRNSession& session ) const;

    private:

    CIDRNLeadershipUser( const CIDRNLeadershipUser& src );
    CIDRNLeadershipUser& operator=( const CIDRNLeadershipUser& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNLEADERSHIPUSER_H ? */
