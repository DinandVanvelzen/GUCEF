/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#ifndef GUCEF_CHATHUB_CCALLMEDIA_H
#define GUCEF_CHATHUB_CCALLMEDIA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <deque>
#include <vector>

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_COMCORE_COPENSSLTLSPROVIDER_H
#include "gucefCOMCORE_COpenSslTlsProvider.h"
#define GUCEF_COMCORE_COPENSSLTLSPROVIDER_H
#endif /* GUCEF_COMCORE_COPENSSLTLSPROVIDER_H ? */

#include "gucefChatHub_CBotCall.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CCallMediaTask;

/**
 *  The media of the calls of the hub: the WebRTC endpoint on a thread of its own (a task of the task manager), so that
 *  speech is sent on time whatever the rest of the hub waits for. Every function waits for that thread to do what is
 *  asked; they are for the owner of the calls, not for the media thread itself.
 */
class CCallMedia
{
    public:

    /** @param provider the OpenSSL provider, which has to outlive this object */
    explicit CCallMedia( const GUCEF::COMCORE::COpenSslTlsProvider& provider );

    ~CCallMedia();

    /** Starts the thread and opens the UDP port, see CWebRtcEndpoint::Open() */
    bool Open( GUCEF::UInt16 port, const GUCEF::CORE::CString& announcedAddress, GUCEF::CORE::CString& error );

    bool IsOpen( void ) const;

    /** Ends the thread; the calls that are left are not touched anymore */
    void Close( void );

    /**
     *  Answers the offer of a call, with sound back to the caller when the call speaks. From then on the media thread
     *  runs the call until EndCall(). False with the reason in error
     */
    bool StartCall( CBotCall* call, const GUCEF::CORE::CString& offerSdp, GUCEF::CORE::CString& answerSdp, GUCEF::CORE::CString& error );

    /** Ends the session of the call; on return the media thread does not touch the call anymore */
    void EndCall( CBotCall* call );

    GUCEF::UInt32 GetSessionCount( void ) const;

    private:

    CCallMedia( const CCallMedia& src );
    CCallMedia& operator=( const CCallMedia& src );

    private:

    friend class CCallMediaTask;

    struct SImpl;
    SImpl* m_impl;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CCALLMEDIA_H ? */
