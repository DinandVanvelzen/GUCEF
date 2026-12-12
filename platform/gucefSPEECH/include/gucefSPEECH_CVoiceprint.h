/*
 *  gucefSPEECH: GUCEF module providing speech recognition and speech synthesis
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

#ifndef GUCEF_SPEECH_CVOICEPRINT_H
#define GUCEF_SPEECH_CVOICEPRINT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_SPEECH_SPEAKERTYPES_H
#include "gucefSPEECH_SpeakerTypes.h"
#define GUCEF_SPEECH_SPEAKERTYPES_H
#endif /* GUCEF_SPEECH_SPEAKERTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What is kept of an enrolled voice: the mean of the L2 normalised embeddings of the enrolment samples, which model
 *  made them, and how consistent the samples were. Never holds audio. A voiceprint is biometric data: where it is stored
 *  it is stored encrypted (the chat hub keeps it in a sealed file store of gucefAUTH), and it is never logged.
 */
class GUCEF_SPEECH_EXPORT_CPP CVoiceprint
{
    public:

    CString speakerId;                  /**< whose voice: the account the application knows the person as */
    CString modelId;                    /**< the model that made the embeddings; a voiceprint only compares with that model's embeddings */
    TSpeakerEmbedding mean;             /**< L2 normalised */
    UInt32 enrolmentCount;              /**< the samples it was made of */
    UInt32 totalSpeechMs;               /**< the speech of all samples together */
    Float32 consistency;                /**< the lowest cosine of a sample with the mean of the others: low means the samples may be of two voices */
    UInt64 createdAtUnixSecs;

    CVoiceprint( void );

    UInt32 GetDimension( void ) const;

    /** An id, a model, an embedding that is finite and has unit length */
    bool IsValid( void ) const;

    /** A text of lines "key=value", that Parse() reads back. It holds the biometric data: keep it where it is protected */
    CString Serialize( void ) const;

    /** False, with the voiceprint left empty, for anything that is not a text of Serialize() or does not make a valid voiceprint */
    static bool Parse( const CString& text, CVoiceprint& voiceprint );
};

/*-------------------------------------------------------------------------*/

/**
 *  Where the voiceprints are kept. gucefSPEECH has no cryptography: an application implements this over an encrypted
 *  store (the chat hub: gucefAUTH's CFileCredentialStore). Methods may be called from several threads.
 */
class GUCEF_SPEECH_EXPORT_CPP CIVoiceprintStore
{
    public:

    CIVoiceprintStore( void );
    virtual ~CIVoiceprintStore();

    /** False when there is none for the speaker, or it cannot be read or is not valid */
    virtual bool Load( const CString& speakerId, CVoiceprint& voiceprint ) = 0;

    /** Keeps it, replacing what was there for voiceprint.speakerId */
    virtual bool Store( const CVoiceprint& voiceprint ) = 0;

    /** True also when there was none */
    virtual bool Remove( const CString& speakerId ) = 0;

    virtual bool List( CORE::CString::StringVector& speakerIds ) = 0;

    private:

    CIVoiceprintStore( const CIVoiceprintStore& src );              /**< not implemented */
    CIVoiceprintStore& operator=( const CIVoiceprintStore& src );   /**< not implemented */
};
typedef CORE::CTSharedPtr< CIVoiceprintStore, MT::CMutex > TVoiceprintStorePtr;

/** Keeps voiceprints in memory only: for tests and for the lifetime of a process */
class GUCEF_SPEECH_EXPORT_CPP CMemoryVoiceprintStore : public CIVoiceprintStore
{
    public:

    CMemoryVoiceprintStore( void );
    virtual ~CMemoryVoiceprintStore() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Load( const CString& speakerId, CVoiceprint& voiceprint ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Store( const CVoiceprint& voiceprint ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Remove( const CString& speakerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool List( CORE::CString::StringVector& speakerIds ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    mutable MT::CMutex m_lock;
    std::map< CString, CVoiceprint > m_voiceprints;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CVOICEPRINT_H ? */
