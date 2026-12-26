/*
 *  AssetWorkbenchLib: gives the keys of pack builds from the credential store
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

#include <algorithm>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CSECUREBUFFER_H
#include "gucefCORE_CSecureBuffer.h"
#define GUCEF_CORE_CSECUREBUFFER_H
#endif /* GUCEF_CORE_CSECUREBUFFER_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#include "AssetConverterLib_CPackBuildSecurityConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#ifndef GUCEF_AUTH_ICREDENTIALSTORE_H
#include "gucefAUTH_ICredentialStore.h"
#define GUCEF_AUTH_ICREDENTIALSTORE_H
#endif /* GUCEF_AUTH_ICREDENTIALSTORE_H ? */

#include "AssetWorkbenchLib_CPackCredentialKeySource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const CORE::CString ProviderName = "gucef-pack-keys";
const CORE::CString ReleaseMark = "rel:";
const CORE::CString DevelopmentMark = "dev:";
const UInt32 KeySize = 32;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackCredentialKeySource::CPackCredentialKeySource( AUTH::ICredentialStore& store )
    : m_store( &store )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackCredentialKeySource::~CPackCredentialKeySource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackCredentialKeySource::MakeEntryName( const CORE::CString& keyName )
{GUCEF_TRACE;

    return "pack-key:" + keyName;
}

/*-------------------------------------------------------------------------*/

bool
CPackCredentialKeySource::StoreKey( const CORE::CString& keyName, const CORE::CSecureBuffer& secret, CORE::CString& reason )
{GUCEF_TRACE;

    ASSETCONVERTER::CPackBuildKeyRequest request;
    request.SetName( keyName );
    return ASSETCONVERTER::PACKKEYANSWER_FOUND == StoreSecret( request, secret, false, reason );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackCredentialKeySource::GetName( void ) const
{GUCEF_TRACE;

    return "credentials";
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::EPackKeyAnswer
CPackCredentialKeySource::GetSecret( const ASSETCONVERTER::CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason )
{GUCEF_TRACE;

    bool isDevelopment = false;
    return Read( request.GetName(), &secret, isDevelopment, reason );
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::EPackKeyAnswer
CPackCredentialKeySource::StoreSecret( const ASSETCONVERTER::CPackBuildKeyRequest& request, const CORE::CSecureBuffer& secret, bool isDevelopment, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( request.GetName().IsNULLOrEmpty() || KeySize != secret.GetSize() )
    {
        reason = "A key has a name and 32 bytes";
        return ASSETCONVERTER::PACKKEYANSWER_INVALID;
    }
    bool isThereForDevelopment = false;
    if ( ASSETCONVERTER::PACKKEYANSWER_UNKNOWN != Read( request.GetName(), GUCEF_NULL, isThereForDevelopment, reason ) )
    {
        reason = "The credential store has a key \"" + request.GetName() + "\" already";
        return ASSETCONVERTER::PACKKEYANSWER_REFUSED;
    }
    reason.Clear();
    CORE::CString digits = CORE::ConvertBytesToLowerHexString( secret.GetData(), secret.GetSize() );
    CORE::CString text = ( isDevelopment ? DevelopmentMark : ReleaseMark ) + digits;
    const AUTH::CSecretString entry( text );
    CORE::SecureWipeString( digits );
    CORE::SecureWipeString( text );
    if ( m_store->Store( ProviderName, MakeEntryName( request.GetName() ), entry ) )
        return ASSETCONVERTER::PACKKEYANSWER_FOUND;
    reason = "The credential store cannot keep the key \"" + request.GetName() + "\"";
    return ASSETCONVERTER::PACKKEYANSWER_REFUSED;
}

/*-------------------------------------------------------------------------*/

bool
CPackCredentialKeySource::IsDevelopmentKey( const ASSETCONVERTER::CPackBuildKeyRequest& request )
{GUCEF_TRACE;

    bool isDevelopment = false;
    CORE::CString reason;
    return ASSETCONVERTER::PACKKEYANSWER_FOUND == Read( request.GetName(), GUCEF_NULL, isDevelopment, reason ) && isDevelopment;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::EPackKeyAnswer
CPackCredentialKeySource::Read( const CORE::CString& keyName, CORE::CSecureBuffer* secret, bool& isDevelopment, CORE::CString& reason )
{GUCEF_TRACE;

    reason.Clear();
    if ( GUCEF_NULL != secret )
        secret->Clear();
    AUTH::CSecretString entry;
    if ( !m_store->Load( ProviderName, MakeEntryName( keyName ), entry ) )
    {
        // an entry that is there but cannot be read is not the same as one that is not there: it must not be replaced
        CORE::CString::StringVector names;
        if ( m_store->ListAccounts( ProviderName, names ) && names.end() != std::find( names.begin(), names.end(), MakeEntryName( keyName ) ) )
        {
            reason = "The key \"" + keyName + "\" of the credential store cannot be read";
            return ASSETCONVERTER::PACKKEYANSWER_REFUSED;
        }
        reason = "The credential store has no key \"" + keyName + "\"";
        return ASSETCONVERTER::PACKKEYANSWER_UNKNOWN;
    }
    const char* text = entry.Reveal().C_String();
    const UInt32 length = entry.Reveal().ByteSize() - 1;
    const UInt32 markLength = ReleaseMark.ByteSize() - 1;
    UInt8 key[ KeySize ];
    isDevelopment = 0 == entry.Reveal().HasSubstr( DevelopmentMark, true );
    const bool isKey = length == markLength + 2 * KeySize && ( isDevelopment || 0 == entry.Reveal().HasSubstr( ReleaseMark, true ) ) &&
                       ASSETCONVERTER::CPackBuildSecurityConfiguration::ReadHex( text + markLength, 2 * KeySize, key, KeySize );
    if ( isKey && GUCEF_NULL != secret )
    {
        if ( secret->GetCapacity() < KeySize )
            secret->SetCapacity( KeySize );
        secret->Assign( key, KeySize );
    }
    CORE::SecureWipe( key, KeySize );
    if ( isKey )
        return ASSETCONVERTER::PACKKEYANSWER_FOUND;
    reason = "The entry \"" + keyName + "\" of the credential store is no key";
    return ASSETCONVERTER::PACKKEYANSWER_INVALID;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
