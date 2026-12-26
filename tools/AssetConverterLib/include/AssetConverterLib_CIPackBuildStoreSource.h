/*
 *  AssetConverterLib: where a program gets the source of a store mount of a pack project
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

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTORESOURCE_H
#define ASSETCONVERTERLIB_CIPACKBUILDSTORESOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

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

class CIPackPublishReceiver;

/*-------------------------------------------------------------------------*/

/** Makes the resolver for a mount that stands for an asset store; implemented where there is a connection to a store */
class ASSETCONVERTERLIB_PUBLIC_CPP CIPackBuildStoreSource
{
    public:

    CIPackBuildStoreSource( void );

    virtual ~CIPackBuildStoreSource();

    /** NULL when no store is open */
    virtual TIPackBuildSourceResolverPtr CreateResolver( const CORE::CString& mountName ) = 0;

    /** The VFS folder of the storage location that pack projects are published to; false with the reason when the store has none here */
    virtual bool GetPublishFolder( CORE::CString& vfsFolder, CORE::CString& reason );

    /** The way to an asset store that this program cannot write itself, when there is no folder to publish to; owned by this, NULL for none */
    virtual CIPackPublishReceiver* GetPublishReceiver( void );

    private:

    CIPackBuildStoreSource( const CIPackBuildStoreSource& src );              /**< not implemented */
    CIPackBuildStoreSource& operator=( const CIPackBuildStoreSource& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTORESOURCE_H ? */
