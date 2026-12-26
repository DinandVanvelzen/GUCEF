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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#include "AssetConverterLib_CIPackBuildKeySource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIPackBuildKeySource::CIPackBuildKeySource( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIPackBuildKeySource::~CIPackBuildKeySource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildKeySource::CanSign( const CPackBuildKeyRequest& request )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CIPackBuildKeySource::Sign( const CPackBuildKeyRequest& request, const UInt8* input, UInt32 inputSize, UInt8* signature64, UInt8* publicKey32, CORE::CString& reason )
{GUCEF_TRACE;

    reason = "The source does not sign";
    return PACKKEYANSWER_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CIPackBuildKeySource::StoreSecret( const CPackBuildKeyRequest& request, const CORE::CSecureBuffer& secret, bool isDevelopment, CORE::CString& reason )
{GUCEF_TRACE;

    reason = "The source keeps no new keys";
    return PACKKEYANSWER_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CIPackBuildKeySource::IsDevelopmentKey( const CPackBuildKeyRequest& request )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
