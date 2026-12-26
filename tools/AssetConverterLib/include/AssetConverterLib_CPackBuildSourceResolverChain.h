/*
 *  AssetConverterLib: the sources of a pack project with a resolver per mount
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H
#define ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H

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

/** Passes each question to the resolver of the mount it is about, so that a project can have stores and folders */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildSourceResolverChain : public CIPackBuildSourceResolver
{
    public:

    CPackBuildSourceResolverChain( void );

    virtual ~CPackBuildSourceResolverChain() GUCEF_VIRTUAL_OVERRIDE;

    /** One resolver can serve several mounts; the last one for a mount is used */
    void AddResolver( const CORE::CString& mountName, const TIPackBuildSourceResolverPtr& resolver );

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Trace( const CORE::CString& mount, const CORE::CString& path, bool exactFile, CPackProjectLink& link, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resolve( const CPackProjectLink& link, CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Fetch( const CPackProjectLink& link, CIPackBuildObserver* observer, CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakeIntermediate( const CPackProjectLink& link, CIPackBuildObserver* observer, CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    /** The best of all resolvers */
    virtual bool Suggest( const CPackProjectItem& item, UInt32 maxCount, TPackBuildSourceCandidateVector& candidates ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, TIPackBuildSourceResolverPtr > TResolverMap;

    CIPackBuildSourceResolver* Find( const CORE::CString& mountName, CORE::CString& reason );

    CPackBuildSourceResolverChain( const CPackBuildSourceResolverChain& src );              /**< not implemented */
    CPackBuildSourceResolverChain& operator=( const CPackBuildSourceResolverChain& src );   /**< not implemented */

    TResolverMap m_resolvers;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCERESOLVERCHAIN_H ? */
