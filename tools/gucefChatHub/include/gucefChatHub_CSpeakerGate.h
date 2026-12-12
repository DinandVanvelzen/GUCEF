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

#ifndef GUCEF_CHATHUB_CSPEAKERGATE_H
#define GUCEF_CHATHUB_CSPEAKERGATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <vector>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#include "gucefSPEECH_CISpeakerEmbedderBackend.h"
#define GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H ? */

#ifndef GUCEF_SPEECH_CSPEAKERSESSION_H
#include "gucefSPEECH_CSpeakerSession.h"
#define GUCEF_SPEECH_CSPEAKERSESSION_H
#endif /* GUCEF_SPEECH_CSPEAKERSESSION_H ? */

#include "gucefChatHub_CVolatileAccounts.h"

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

/**
 *  Windows in which an account may enrol its voice. A window is opened from the cluster (gucefChatHub --admin
 *  voice-enrol-open), never by a person from a chat: whoever can write to the store of the hub can open one.
 *  Methods may be called from several threads and from several processes on the same store.
 */
class CIEnrolmentWindows
{
    public:

    virtual ~CIEnrolmentWindows() {}

    /** Opens (or extends) the window of the account until 'untilUnixSecs' */
    virtual bool Open( const GUCEF::CORE::CString& accountId, GUCEF::UInt64 untilUnixSecs ) = 0;

    /** Whether a window of the account is open at 'nowUnixSecs'. A window that cannot be read is closed */
    virtual bool IsOpen( const GUCEF::CORE::CString& accountId, GUCEF::UInt64 nowUnixSecs ) = 0;

    virtual bool Close( const GUCEF::CORE::CString& accountId ) = 0;
};
typedef GUCEF::CORE::CTSharedPtr< CIEnrolmentWindows, GUCEF::MT::CMutex > TEnrolmentWindowsPtr;

/** In memory, for tests */
class CMemoryEnrolmentWindows : public CIEnrolmentWindows
{
    public:

    CMemoryEnrolmentWindows( void ) : m_lock(), m_until() {}

    virtual bool Open( const GUCEF::CORE::CString& accountId, GUCEF::UInt64 untilUnixSecs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsOpen( const GUCEF::CORE::CString& accountId, GUCEF::UInt64 nowUnixSecs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Close( const GUCEF::CORE::CString& accountId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    GUCEF::MT::CMutex m_lock;
    std::map< GUCEF::CORE::CString, GUCEF::UInt64 > m_until;
};

/*-------------------------------------------------------------------------*/

/**
 *  Speaker verification of the hub: the embedder, the verifier, the voiceprints and the enrolment windows together. It
 *  decides nothing about tools: it makes the checks whose result per turn the bot uses to choose the tools of that turn.
 *
 *  What it claims is what CSpeakerSession and CSpeakerVerifier claim: the voice matches the enrolled voiceprint of the
 *  account, on enough speech, recently. It does not claim liveness, and neither a recording of the person nor a cloned
 *  voice is stopped by it. No audio is kept anywhere. Methods may be called from several threads.
 */
class CSpeakerGate
{
    public:

    /** How many sentences a person reads to enrol */
    static const GUCEF::UInt32 DefaultEnrolSamples = 6;

    CSpeakerGate( const GUCEF::SPEECH::CISpeakerEmbedderBackendPtr& embedder     ,
                  const GUCEF::SPEECH::CSpeakerVerifierSettings& verifierSettings ,
                  const GUCEF::SPEECH::TVoiceprintStorePtr& store                 ,
                  const TEnrolmentWindowsPtr& windows                             ,
                  GUCEF::UInt32 enrolSamples = DefaultEnrolSamples                );

    const GUCEF::SPEECH::CISpeakerEmbedderBackendPtr& GetEmbedder( void ) const;
    const GUCEF::SPEECH::CSpeakerVerifierSettings& GetVerifierSettings( void ) const;
    GUCEF::SPEECH::CIVoiceprintStore& GetStore( void );
    CIEnrolmentWindows& GetWindows( void );

    /** The session of a call of the account, with its voiceprint when it has one. The caller owns it */
    GUCEF::SPEECH::CSpeakerSession* NewSession( const GUCEF::CORE::CString& accountId );

    /**
     *  The check of a recording on its own (a voice message). Fail closed: no voiceprint, an engine that fails, too
     *  little speech: INCONCLUSIVE
     */
    GUCEF::SPEECH::CSpeakerCheck CheckRecording( const GUCEF::CORE::CString& accountId                    ,
                                                 const GUCEF::CORE::CDynamicBuffer& audio                 ,
                                                 const GUCEF::CORE::CString& fileName                     ,
                                                 const GUCEF::CORE::CString& mimeType                     ,
                                                 const GUCEF::SPEECH::TSpeechCancelTokenPtr& cancel       ,
                                                 GUCEF::UInt64 nowMs                                      );

    /**
     *  The accounts in volatile mode: a voiceprint is not enrolled for them, as that would keep a voiceprint on disk.
     *  Recognising an enrolled voice is not changed. Set before the gate is used.
     */
    void SetVolatileAccounts( const TVolatileAccountsPtr& accounts );

    /** Whether the window of the account is open now */
    bool IsEnrolmentOpen( const GUCEF::CORE::CString& accountId );

    /**
     *  A turn of a call of an account with an open window. Returns the text to say to the person; empty when no window
     *  is open (the turn is an ordinary turn). The first turn of a window starts the enrolment and is not a sample; the
     *  turns after it are samples, each needing enough speech, until there are enough: then the voiceprint is made and
     *  stored and the window is closed. A set of samples that does not agree starts again. Nothing is said of scores.
     */
    GUCEF::CORE::CString EnrolmentTurn( const GUCEF::CORE::CString& accountId, const GUCEF::SPEECH::CSpeakerEmbeddingResult& turn );

    /** The sentence the person reads for sample 'index' (0 based) */
    static const char* EnrolmentSentence( GUCEF::UInt32 index );

    private:

    CSpeakerGate( const CSpeakerGate& src );
    CSpeakerGate& operator=( const CSpeakerGate& src );

    private:

    GUCEF::SPEECH::CISpeakerEmbedderBackendPtr m_embedder;
    GUCEF::SPEECH::CSpeakerVerifier m_verifier;
    GUCEF::SPEECH::TVoiceprintStorePtr m_store;
    TEnrolmentWindowsPtr m_windows;
    TVolatileAccountsPtr m_volatile;
    GUCEF::UInt32 m_enrolSamples;
    GUCEF::MT::CMutex m_lock;
    std::map< GUCEF::CORE::CString, std::vector< GUCEF::SPEECH::CSpeakerEmbeddingResult > > m_enrolling;     /**< under m_lock: the samples of the accounts that started */
};
typedef GUCEF::CORE::CTSharedPtr< CSpeakerGate, GUCEF::MT::CMutex > TSpeakerGatePtr;

/** The account as the store and the windows know it: lower case */
GUCEF::CORE::CString SpeakerKeyOf( const GUCEF::CORE::CString& accountId );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CSPEAKERGATE_H ? */
