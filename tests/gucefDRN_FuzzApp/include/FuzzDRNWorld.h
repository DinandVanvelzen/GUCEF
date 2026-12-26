/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_COMCORE_H
#include "gucefCOMCORE.h"
#define GUCEF_COMCORE_H
#endif /* GUCEF_COMCORE_H ? */

#ifndef GUCEF_COMCORE_CRPCHOST_H
#include "gucefCOMCORE_CRpcHost.h"
#define GUCEF_COMCORE_CRPCHOST_H
#endif /* GUCEF_COMCORE_CRPCHOST_H ? */

#ifndef GUCEF_COMCORE_CRPCHOSTSETTINGS_H
#include "gucefCOMCORE_CRpcHostSettings.h"
#define GUCEF_COMCORE_CRPCHOSTSETTINGS_H
#endif /* GUCEF_COMCORE_CRPCHOSTSETTINGS_H ? */

#ifndef GUCEF_COMCORE_CRPCENDPOINT_H
#include "gucefCOMCORE_CRpcEndpoint.h"
#define GUCEF_COMCORE_CRPCENDPOINT_H
#endif /* GUCEF_COMCORE_CRPCENDPOINT_H ? */

#ifndef GUCEF_COMCORE_CRPCENDPOINTSETTINGS_H
#include "gucefCOMCORE_CRpcEndpointSettings.h"
#define GUCEF_COMCORE_CRPCENDPOINTSETTINGS_H
#endif /* GUCEF_COMCORE_CRPCENDPOINTSETTINGS_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H
#include "FuzzDRNMessageRecord.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGERECORD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNINBOX_H
#include "FuzzDRNInbox.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNINBOX_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNINBOX_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLOCKSTEPCLIENT_H
#include "FuzzDRNLockstepClient.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLOCKSTEPCLIENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLOCKSTEPCLIENT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H
#include "FuzzDRNRecorder.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRECORDER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/**
 *  A host, the member in whose name the messages of an input are sent and a member that has nothing to do with them,
 *  connected over "fuzz" channels without packet protection (encrypted where the session elects a leader), with items, a share, an RPC endpoint and in a lockstep world a run
 */
class CFuzzDRNWorld
{
    public:

    enum TKind
    {
        KIND_SESSION    ,
        KIND_ELECTION   ,   /**< a session that elects its leader */
        KIND_LOCKSTEP
    };

    static const UInt32 NodeCount = 3;
    static const UInt32 HostPeer = 1;
    static const UInt32 MemberPeer = 2;

    CFuzzDRNWorld( void );
    ~CFuzzDRNWorld();

    /** @param records when not NULL, every message the host and the first member receive is added to it */
    bool Start( TKind kind, TFuzzDRNMessageRecordVector* records = GUCEF_NULL );

    void Stop( void );

    bool IsStarted( void ) const;

    /** Time moves on, the nodes work and what was sent arrives */
    void Step( UInt32 count = 1 );

    bool Send( bool toHost, UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* data, UInt32 size );

    /** Every kind of traffic there is, a few rounds */
    void DoTraffic( UInt32 rounds );

    /** Whether the parts that the sent messages have no say over still work together */
    bool IsStillServing( CORE::CString& why );

    /** Whether nothing was lost: an input that changed nothing leaves the world as it was */
    bool IsUntouched( void );

    private:

    CFuzzDRNWorld( const CFuzzDRNWorld& src );
    CFuzzDRNWorld& operator=( const CFuzzDRNWorld& src );

    bool Publish( void );
    void Subscribe( void );
    bool Expect( UInt32 from, UInt32 toPeer );
    void SetSome( UInt32 at, const CORE::CString& name, UInt32 owner );
    void Append( UInt32 at, const CORE::CString& name, UInt32 owner );
    void AskNamespace( void );
    void CallRpc( void );

    TKind m_kind;
    bool m_isStarted;
    UInt32 m_round;
    DRN::CDRNNode* m_nodes[ NodeCount ];
    DRN::CDRNSession* m_sessions[ NodeCount ];
    CFuzzDRNInbox* m_inbox;
    CFuzzDRNRecorder* m_recorders[ 2 ];
    CFuzzDRNLockstepClient m_lockstepClients[ NodeCount ];
    CORE::CTSharedPtr< DRN::CDRNRpcTransportListener, MT::CMutex > m_rpcListener;
    COMCORE::CRpcHost* m_rpcHost;
    COMCORE::CRpcEndpointPtr m_rpcClient;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNWORLD_H ? */
