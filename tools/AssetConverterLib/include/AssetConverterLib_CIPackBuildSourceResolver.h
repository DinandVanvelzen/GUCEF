/*
 *  AssetConverterLib: finds the sources of the items of a pack project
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

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#include "AssetConverterLib_CPackBuildSourceCandidate.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H ? */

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

class CIPackBuildObserver;
class CPackBuildSource;
class CPackProjectItem;
class CPackProjectLink;

/*-------------------------------------------------------------------------*/

/**
 *  Finds the sources of items: traces a picked file to its original, tells what is there, fetches originals and makes
 *  intermediates. Calls block and are made from tasks, never from the thread of a user interface; several may run at a
 *  time.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CIPackBuildSourceResolver
{
    public:

    CIPackBuildSourceResolver( void );

    virtual ~CIPackBuildSourceResolver();

    virtual CORE::CString GetName( void ) const = 0;

    /** From a picked path to a link with its original; false with the reason when it cannot be traced */
    virtual bool Trace( const CORE::CString& mount, const CORE::CString& path, bool exactFile, CPackProjectLink& link, CORE::CString& reason ) = 0;

    /** What there is of the asset of the link; false when the mount is not one of this resolver */
    virtual bool Resolve( const CPackProjectLink& link, CPackBuildSource& source ) = 0;

    /** Gets the original onto this machine */
    virtual bool Fetch( const CPackProjectLink& link, CIPackBuildObserver* observer, CPackBuildSource& source ) = 0;

    /** Has the owner of the source make its intermediate; false with source.reason when it cannot, and the build then makes it in its cache */
    virtual bool MakeIntermediate( const CPackProjectLink& link, CIPackBuildObserver* observer, CPackBuildSource& source ) = 0;

    virtual bool Suggest( const CPackProjectItem& item, UInt32 maxCount, TPackBuildSourceCandidateVector& candidates ) = 0;

    private:

    CIPackBuildSourceResolver( const CIPackBuildSourceResolver& src );              /**< not implemented */
    CIPackBuildSourceResolver& operator=( const CIPackBuildSourceResolver& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIPackBuildSourceResolver, MT::CMutex > TIPackBuildSourceResolverPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */
