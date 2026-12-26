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

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#define GUCEF_DRN_CDRNCONNECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNENDPOINTLIST_H
#include "gucefDRN_CDRNEndpointList.h"
#define GUCEF_DRN_CDRNENDPOINTLIST_H
#endif /* GUCEF_DRN_CDRNENDPOINTLIST_H ? */

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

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

class CDRNNode;

/**
 *  Tries the endpoints of a list in priority order and keeps the first link that is operational (WELCOME).
 *  The next endpoint starts when a candidate failed or when none has answered within the attempt delay; the earlier
 *  candidates go on beside it, each up to its own timeout. An endpoint nobody answers at so costs the attempt delay and
 *  not the timeout. The timeout starts again, once, when the peer answers: on a slow line with loss each of the two
 *  round trips of the handshake has the time for repeats. While a peer is answering a candidate (it is past the challenge) no further one starts, and relay
 *  endpoints start when no direct candidate is left.
 *  Relay endpoints start in the order of the ping to the relays the node is bound at.
 *  A refusal by the peer ends the attempt: the other endpoints lead to the same peer. Both differ with SetTriesAllWays().
 *  Created by CDRNNode::Connect(), driven by the node's pulse; events are sent from the node's thread.
 */
class GUCEF_DRN_EXPORT_CPP CDRNConnector : public CORE::CObservingNotifier                            ,
                                           public CORE::CTSharedObjCreator< CDRNConnector, MT::CMutex >
{
    public:

    static const CORE::CEvent ConnectedEvent;              /**< CDRNPeerLinkEventData */
    static const CORE::CEvent ConnectFailedEvent;          /**< CDRNLinkClosedEventData: why the last candidate failed */

    static void RegisterEvents( void );

    typedef CORE::CTSharedPtr< CDRNConnector, MT::CMutex > CDRNConnectorPtr;

    CDRNConnector( void );

    virtual ~CDRNConnector();

    void Initialize( CDRNNode* node, const CDRNEndpointList& endpoints, const CDRNAuthSettings& auth, UInt32 timeoutPerCandidateMs, UInt32 attemptDelayMs );

    /**
     *  The links of this connector run under the security policy with this hash, the one the acceptor advertised,
     *  instead of the node's. For links to infrastructure, a relay service, whose traffic is protected end to end by
     *  the links over it; never for links to peers of the game. NULL: the node's policy.
     */
    void SetServicePolicyHash( const UInt8* policyHash );

    /**
     *  For a peer that is lost, where any of the endpoints can be wrong: the relay endpoints do not wait for the direct ones,
     *  and a refusal ends only the endpoint it came from. To be set before Start()
     */
    void SetTriesAllWays( bool triesAllWays );

    bool Start( void );

    /** Endpoints to try too, those the connector has already are left out. False when it is done, or has them all */
    bool AddEndpoints( const CDRNEndpointList& endpoints );

    void Tick( UInt64 nodeNow );

    /** Stops trying, a link that is still connecting is closed */
    void Cancel( void );

    bool IsDone( void ) const;

    bool HasSucceeded( void ) const;

    CDRNPeerLinkPtr GetLink( void ) const;

    const CDRNEndpoint& GetCurrentEndpoint( void ) const;

    UInt32 GetAttemptCount( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventid               ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDRNConnector( const CDRNConnector& src );
    CDRNConnector& operator=( const CDRNConnector& src );

    /** An endpoint that is being tried */
    class CCandidate
    {
        public:

        CCandidate( void ) : endpoint(), link(), deadline( 0 ), isAnswered( false ) {}
        CCandidate( const CCandidate& src ) : endpoint( src.endpoint ), link( src.link ), deadline( src.deadline ), isAnswered( src.isAnswered ) {}
        ~CCandidate() {}
        CCandidate& operator=( const CCandidate& src )
        {
            if ( this != &src )
            {
                endpoint = src.endpoint;
                link = src.link;
                deadline = src.deadline;
                isAnswered = src.isAnswered;
            }
            return *this;
        }

        CDRNEndpoint endpoint;
        CDRNPeerLinkPtr link;
        UInt64 deadline;
        bool isAnswered;        /**< the peer sent its challenge, the deadline is the one after that */
    };

    typedef GUCEF::vector< CCandidate > TCandidateVector;

    /** Starts the next endpoint that can be started; fails when none is left and no candidate is alive */
    void StartNext( void );

    /** Whether the next endpoint may start beside the candidates that are alive */
    bool CanStartNext( void ) const;

    Int32 FindCandidate( const CORE::CNotifier* link ) const;

    void ReleaseLink( CDRNPeerLinkPtr link );
    void Fail( TDRNLinkReason reason, const CORE::CString& text );
    void DropCandidates( void );

    CDRNNode* m_node;
    CDRNEndpointList m_endpoints;
    CORE::CString m_authenticatorType;
    CIDRNAuthenticatorPtr m_authenticator;
    UInt32 m_timeoutMs;
    UInt32 m_attemptDelayMs;
    bool m_haveServicePolicy;
    UInt8 m_servicePolicyHash[ DRN_HANDSHAKE_HASH_SIZE ];
    UInt32 m_nextIndex;
    UInt32 m_attempts;
    CDRNEndpoint m_currentEndpoint;
    TCandidateVector m_candidates;
    CDRNPeerLinkPtr m_link;
    UInt64 m_nextStart;
    bool m_done;
    bool m_succeeded;
    bool m_trying;
    bool m_triesAllWays;
    TDRNLinkReason m_lastReason;
    CORE::CString m_lastText;
};

/*-------------------------------------------------------------------------*/

typedef CDRNConnector::CDRNConnectorPtr CDRNConnectorPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */
