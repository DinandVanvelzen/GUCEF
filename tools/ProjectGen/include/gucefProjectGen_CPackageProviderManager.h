/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#define GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The package providers by feed type. Plugins register theirs when loaded
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageProviderManager
{
    public:

    CPackageProviderManager( void );

    ~CPackageProviderManager();

    void RegisterPackageProvider( CIPackageProvider* provider );

    void UnregisterPackageProvider( CIPackageProvider* provider );

    /** The provider of a feed type, GUCEF_NULL when there is none */
    CIPackageProvider* GetPackageProvider( const CORE::CString& feedType ) const;

    private:

    CPackageProviderManager( const CPackageProviderManager& src );
    CPackageProviderManager& operator=( const CPackageProviderManager& src );

    typedef std::map< CORE::CString, CIPackageProvider* > TStringToPackageProviderMap;

    TStringToPackageProviderMap m_providers;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H ? */
