/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPRAWEND_H
#define GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPRAWEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestDRNLockstepPeer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Speaks the lockstep protocol by hand over the session of a peer, to say what no honest member or host says */
class CTestDRNLockstepRawEnd : public GUCEF::DRN::CIDRNSessionComponent
{
    public:

    explicit CTestDRNLockstepRawEnd( GUCEF::DRN::CDRNSession& session );
    virtual ~CTestDRNLockstepRawEnd();

    /** Publishes the stream of a member or of a host */
    bool Publish( bool asHost );

    /** False while the turn stream of the host is not known here. staleRun names another stream than that one. */
    bool SendHello( const GUCEF::CORE::CString& contentId, const GUCEF::CORE::CDynamicBuffer& token,
                    GUCEF::UInt32 version = GUCEF::DRN::CDRNLockstepProtocol::Version, bool staleRun = false );

    /** Answers the hello of a peer */
    bool SendWelcome( GUCEF::UInt32 peerId, GUCEF::UInt32 memberId, const GUCEF::DRN::CDRNLockstepSettings& settings );

    /** A message of the lockstep class with size bytes of nonsense */
    bool SendNoise( GUCEF::UInt32 peerId, GUCEF::UInt32 opcode, GUCEF::UInt32 size );

    bool Append( const GUCEF::CORE::CDynamicBuffer& entry, GUCEF::UInt32 size );

    /** Valid input without commands for a turn */
    bool AppendInput( GUCEF::UInt32 epoch, GUCEF::UInt32 turn );

    GUCEF::UInt32 helloFrom;            /**< the peer that said hello, 0 for none yet */
    GUCEF::UInt32 memberId;             /**< from the welcome, 0 for none yet */
    GUCEF::CORE::CDynamicBuffer token;
    GUCEF::UInt32 refusal;              /**< TDRNLockstepRefusal, 0 for none */

    virtual GUCEF::UInt8 GetMessageClass( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionMessage( GUCEF::DRN::CDRNSession& session, GUCEF::DRN::CDRNPeerLink& link, GUCEF::UInt32 fromPeerId, const GUCEF::DRN::CDRNLinkMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionTick( GUCEF::DRN::CDRNSession& session, GUCEF::UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionDestroyed( GUCEF::DRN::CDRNSession& session ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CTestDRNLockstepRawEnd( const CTestDRNLockstepRawEnd& src );
    CTestDRNLockstepRawEnd& operator=( const CTestDRNLockstepRawEnd& src );

    GUCEF::DRN::CDRNSession* m_session;
    GUCEF::DRN::CDRNDataStream* m_stream;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEPRAWEND_H ? */
