/*
 *  AssetConverterLib: asks several sources for the secrets of a build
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYCHAIN_H
#define ASSETCONVERTERLIB_CPACKBUILDKEYCHAIN_H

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

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#include "AssetConverterLib_CIPackBuildKeySource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */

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

typedef GUCEF::vector< TIPackBuildKeySourcePtr > TPackBuildKeySourceVector;

/** Asks its sources in the order they were added; the first that knows a name answers, also when its answer is a refusal. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildKeyChain : public CIPackBuildKeySource
{
    public:

    CPackBuildKeyChain( void );

    virtual ~CPackBuildKeyChain() GUCEF_VIRTUAL_OVERRIDE;

    void AddSource( const TIPackBuildKeySourcePtr& source );

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual EPackKeyAnswer GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanSign( const CPackBuildKeyRequest& request ) GUCEF_VIRTUAL_OVERRIDE;

    virtual EPackKeyAnswer Sign( const CPackBuildKeyRequest& request, const UInt8* input, UInt32 inputSize, UInt8* signature64, UInt8* publicKey32, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual EPackKeyAnswer StoreSecret( const CPackBuildKeyRequest& request, const CORE::CSecureBuffer& secret, bool isDevelopment, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsDevelopmentKey( const CPackBuildKeyRequest& request ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackBuildKeyChain( const CPackBuildKeyChain& src );              /**< not implemented */
    CPackBuildKeyChain& operator=( const CPackBuildKeyChain& src );   /**< not implemented */

    TPackBuildKeySourceVector m_sources;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYCHAIN_H ? */
