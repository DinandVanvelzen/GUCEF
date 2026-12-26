/*
 *  AssetConverterLib: gives the secrets of a build by name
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

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CSECUREBUFFER_H
#include "gucefCORE_CSecureBuffer.h"
#define GUCEF_CORE_CSECUREBUFFER_H
#endif /* GUCEF_CORE_CSECUREBUFFER_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackBuildKeyRequest;

/*-------------------------------------------------------------------------*/

/**
 *  Gives the secret for a name, or the signature of an input under a name for a source that never hands out its secret.
 *  No text, log or result of a source holds a secret.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CIPackBuildKeySource
{
    public:

    CIPackBuildKeySource( void );

    virtual ~CIPackBuildKeySource();

    virtual CORE::CString GetName( void ) const = 0;

    /** 32 bytes: the seed of a signing key, or a content key */
    virtual EPackKeyAnswer GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason ) = 0;

    /** Whether the source signs under the name without giving the secret; false by default */
    virtual bool CanSign( const CPackBuildKeyRequest& request );

    virtual EPackKeyAnswer Sign( const CPackBuildKeyRequest& request, const UInt8* input, UInt32 inputSize, UInt8* signature64, UInt8* publicKey32, CORE::CString& reason );

    /**
     *  Keeps a new key under the name, to be found by the calls above from then on. A name that the source has is refused, so
     *  that no key is lost. PACKKEYANSWER_UNKNOWN from a source that keeps no keys, which is the default
     */
    virtual EPackKeyAnswer StoreSecret( const CPackBuildKeyRequest& request, const CORE::CSecureBuffer& secret, bool isDevelopment, CORE::CString& reason );

    /** Whether the source has the name and holds it as a development key; what a project says about a key does not count. False by default */
    virtual bool IsDevelopmentKey( const CPackBuildKeyRequest& request );

    private:

    CIPackBuildKeySource( const CIPackBuildKeySource& src );              /**< not implemented */
    CIPackBuildKeySource& operator=( const CIPackBuildKeySource& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIPackBuildKeySource, MT::CMutex > TIPackBuildKeySourcePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */
