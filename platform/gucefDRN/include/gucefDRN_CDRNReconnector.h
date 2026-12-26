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

#ifndef GUCEF_DRN_CDRNRECONNECTOR_H
#define GUCEF_DRN_CDRNRECONNECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNSESSIONPART_H
#include "gucefDRN_CIDRNSessionPart.h"
#define GUCEF_DRN_CIDRNSESSIONPART_H
#endif /* GUCEF_DRN_CIDRNSESSIONPART_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERCONTACT_H
#include "gucefDRN_CDRNMemberContact.h"
#define GUCEF_DRN_CDRNMEMBERCONTACT_H
#endif /* GUCEF_DRN_CDRNMEMBERCONTACT_H ? */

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
 *  Tries every way to a member that is missing until it has contact or is told to stop, and passes on how a member can be
 *  reached (message CONTACT). The roster service starts and stops it. It links with CDRNMeshLinks::ConnectTo() and hears of
 *  success with OnMemberLinkUp().
 */
class GUCEF_DRN_EXPORT_CPP CDRNReconnector : public CIDRNSessionPart
{
    public:

    explicit CDRNReconnector( CDRNSession& session );

    virtual ~CDRNReconnector();

    /** The member is missing */
    void Start( UInt32 peerId );

    /** The member is back, dropped or gone */
    void Stop( UInt32 peerId );

    bool IsTrying( UInt32 peerId ) const;

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDRNReconnector( const CDRNReconnector& src );
    CDRNReconnector& operator=( const CDRNReconnector& src );

    CDRNSession* m_session;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNRECONNECTOR_H ? */
