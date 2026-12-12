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

#ifndef GUCEF_CHATHUB_CVOICEPRINTSTORE_H
#define GUCEF_CHATHUB_CVOICEPRINTSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_AUTH_CFILECREDENTIALSTORE_H
#include "gucefAUTH_CFileCredentialStore.h"
#define GUCEF_AUTH_CFILECREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CFILECREDENTIALSTORE_H ? */

#ifndef GUCEF_SPEECH_CVOICEPRINT_H
#include "gucefSPEECH_CVoiceprint.h"
#define GUCEF_SPEECH_CVOICEPRINT_H
#endif /* GUCEF_SPEECH_CVOICEPRINT_H ? */

#ifndef GUCEF_CHATHUB_CSPEAKERGATE_H
#include "gucefChatHub_CSpeakerGate.h"
#define GUCEF_CHATHUB_CSPEAKERGATE_H
#endif /* GUCEF_CHATHUB_CSPEAKERGATE_H ? */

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
 *  The voiceprints and the enrolment windows of the hub in the sealed file store of gucefAUTH
 *  (AUTH::CFileCredentialStore: XChaCha20-Poly1305 under a key derived from a 32 byte key file, written atomically,
 *  under a lock that several processes share). A voiceprint is the text CVoiceprint::Serialize() makes, a window the
 *  decimal Unix time it ends. The key file is best kept apart from the data: in k3s it is a mounted Secret
 *  ("mounted-secret" trust), so the volume and its backups never hold it. The store needs the AEAD codec plugin
 *  (codecspluginMONOCYPHER); without it nothing is stored and nothing is read.
 *
 *  Accounts are kept under their lower case name.
 */
class CSealedVoiceprintStore : public GUCEF::SPEECH::CIVoiceprintStore ,
                               public CIEnrolmentWindows
{
    public:

    /**
     *  @param directory     where credentials.bin is made; restricted to the user of the process
     *  @param keyFile       the key; empty: credentials.key in the directory, made at the first store
     *  @param mountedSecret the key file is a mounted Secret ("mounted-secret" trust) instead of owner-only
     */
    CSealedVoiceprintStore( const GUCEF::CORE::CString& directory, const GUCEF::CORE::CString& keyFile, bool mountedSecret );
    virtual ~CSealedVoiceprintStore() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Load( const GUCEF::CORE::CString& speakerId, GUCEF::SPEECH::CVoiceprint& voiceprint ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Store( const GUCEF::SPEECH::CVoiceprint& voiceprint ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Remove( const GUCEF::CORE::CString& speakerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool List( GUCEF::CORE::CString::StringVector& speakerIds ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Open( const GUCEF::CORE::CString& accountId, GUCEF::UInt64 untilUnixSecs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsOpen( const GUCEF::CORE::CString& accountId, GUCEF::UInt64 nowUnixSecs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Close( const GUCEF::CORE::CString& accountId ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the key can be used: false with the reason when the key file is missing, refused or not a key, or the data is tampered with */
    bool CheckKey( GUCEF::CORE::CString& problem );

    private:

    GUCEF::AUTH::CFileCredentialStore m_store;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CVOICEPRINTSTORE_H ? */
