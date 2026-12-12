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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefChatHub_CVoiceprintStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const VoiceprintProvider = "gucefChatHub.voiceprint";
static const char* const WindowProvider = "gucefChatHub.enrolwindow";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSealedVoiceprintStore::CSealedVoiceprintStore( const CORE::CString& directory, const CORE::CString& keyFile, bool mountedSecret )
    : SPEECH::CIVoiceprintStore()
    , CIEnrolmentWindows()
    , m_store( directory )
{GUCEF_TRACE;

    if ( !keyFile.IsNULLOrEmpty() )
    {
        m_store.SetKeyFile( keyFile );
        m_store.SetKeyFileTrust( mountedSecret ? AUTH::CFileCredentialStore::KEYFILETRUST_MOUNTED_SECRET : AUTH::CFileCredentialStore::KEYFILETRUST_OWNER_ONLY );
    }
}

/*-------------------------------------------------------------------------*/

CSealedVoiceprintStore::~CSealedVoiceprintStore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSealedVoiceprintStore::Load( const CORE::CString& speakerId, SPEECH::CVoiceprint& voiceprint )
{GUCEF_TRACE;

    AUTH::CSecretString secret;
    if ( !m_store.Load( VoiceprintProvider, SpeakerKeyOf( speakerId ), secret ) )
        return false;
    SPEECH::CVoiceprint parsed;
    if ( !SPEECH::CVoiceprint::Parse( secret.Reveal(), parsed ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: A stored voiceprint is not valid and is not used" );
        return false;
    }
    voiceprint = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSealedVoiceprintStore::Store( const SPEECH::CVoiceprint& voiceprint )
{GUCEF_TRACE;

    if ( !voiceprint.IsValid() )
        return false;
    SPEECH::CVoiceprint keyed = voiceprint;
    keyed.speakerId = SpeakerKeyOf( voiceprint.speakerId );
    return m_store.Store( VoiceprintProvider, keyed.speakerId, AUTH::CSecretString( keyed.Serialize() ) );
}

/*-------------------------------------------------------------------------*/

bool
CSealedVoiceprintStore::Remove( const CORE::CString& speakerId )
{GUCEF_TRACE;

    return m_store.Remove( VoiceprintProvider, SpeakerKeyOf( speakerId ) );
}

/*-------------------------------------------------------------------------*/

bool
CSealedVoiceprintStore::List( CORE::CString::StringVector& speakerIds )
{GUCEF_TRACE;

    return m_store.ListAccounts( VoiceprintProvider, speakerIds );
}

/*-------------------------------------------------------------------------*/

bool
CSealedVoiceprintStore::Open( const CORE::CString& accountId, UInt64 untilUnixSecs )
{GUCEF_TRACE;

    return m_store.Store( WindowProvider, SpeakerKeyOf( accountId ), AUTH::CSecretString( CORE::ToString( untilUnixSecs ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CSealedVoiceprintStore::IsOpen( const CORE::CString& accountId, UInt64 nowUnixSecs )
{GUCEF_TRACE;

    AUTH::CSecretString secret;
    if ( !m_store.Load( WindowProvider, SpeakerKeyOf( accountId ), secret ) )
        return false;
    const UInt64 until = (UInt64) strtoull( secret.Reveal().C_String(), GUCEF_NULL, 10 );
    return until > nowUnixSecs;
}

/*-------------------------------------------------------------------------*/

bool
CSealedVoiceprintStore::Close( const CORE::CString& accountId )
{GUCEF_TRACE;

    return m_store.Remove( WindowProvider, SpeakerKeyOf( accountId ) );
}

/*-------------------------------------------------------------------------*/

bool
CSealedVoiceprintStore::CheckKey( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_store.IsTamperDetected() )
    {
        problem = "the voiceprint store was changed outside the hub, or its key is not the key it was made with";
        return false;
    }
    switch ( m_store.GetKeyState() )
    {
        case AUTH::CFileCredentialStore::KEYSTATE_MISSING:   problem = "the key file of the voiceprint store is missing"; return false;
        case AUTH::CFileCredentialStore::KEYSTATE_UNTRUSTED: problem = "the key file of the voiceprint store is refused by the trust check (owner, permissions, read only mount)"; return false;
        case AUTH::CFileCredentialStore::KEYSTATE_INVALID:   problem = "the key file of the voiceprint store is not a key"; return false;
        default: break;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
