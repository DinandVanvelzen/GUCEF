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

#ifndef ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H
#define ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#include "AssetConverterLib_CIPackBuildKeySource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CSECUREBUFFER_H
#include "gucefCORE_CSecureBuffer.h"
#define GUCEF_CORE_CSECUREBUFFER_H
#endif /* GUCEF_CORE_CSECUREBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

namespace GUCEF { namespace ASSETCONVERTER { class CPackBuildKeyRequest; } }
namespace GUCEF { namespace AUTH { class ICredentialStore; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Gives the keys of pack builds from the credential store of the workbench, once it is unlocked. */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackCredentialKeySource : public ASSETCONVERTER::CIPackBuildKeySource
{
    public:

    /** Not owned */
    explicit CPackCredentialKeySource( AUTH::ICredentialStore& store );

    virtual ~CPackCredentialKeySource() GUCEF_VIRTUAL_OVERRIDE;

    static CORE::CString MakeEntryName( const CORE::CString& keyName );

    /** A key of 32 bytes. A name that is there is refused, so that no key is lost */
    bool StoreKey( const CORE::CString& keyName, const CORE::CSecureBuffer& secret, CORE::CString& reason );

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETCONVERTER::EPackKeyAnswer GetSecret( const ASSETCONVERTER::CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETCONVERTER::EPackKeyAnswer StoreSecret( const ASSETCONVERTER::CPackBuildKeyRequest& request, const CORE::CSecureBuffer& secret, bool isDevelopment, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsDevelopmentKey( const ASSETCONVERTER::CPackBuildKeyRequest& request ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** Unknown when the store does not have the entry; an invalid entry gives no secret */
    ASSETCONVERTER::EPackKeyAnswer Read( const CORE::CString& keyName, CORE::CSecureBuffer* secret, bool& isDevelopment, CORE::CString& reason );


    CPackCredentialKeySource( const CPackCredentialKeySource& src );              /**< not implemented */
    CPackCredentialKeySource& operator=( const CPackCredentialKeySource& src );   /**< not implemented */

    AUTH::ICredentialStore* m_store;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKCREDENTIALKEYSOURCE_H ? */
