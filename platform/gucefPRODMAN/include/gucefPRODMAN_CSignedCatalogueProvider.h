/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H
#define GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H
#include "gucefPRODMAN_CIProductCatalogueProvider.h"
#define GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H
#endif /* GUCEF_PRODMAN_CIPRODUCTCATALOGUEPROVIDER_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The catalogue provider of the public repository: the signed catalogue.json of a path of the VFS, or, when the location has a URI scheme
 *  ("https://...", "file://...", "vfs://..."), of that URI through the URI resource accessors. Registered as "signed" by CProdManGlobal.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CSignedCatalogueProvider : public CIProductCatalogueProvider
{
    public:

    explicit CSignedCatalogueProvider( VFS::CVFS& vfs );

    virtual ~CSignedCatalogueProvider();

    virtual const CORE::CString& GetProviderId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CProductDocumentLoader::TLoadStatus RetrieveCatalogue( const CORE::CString& location, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CProductCatalogue& catalogue, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    VFS::CVFS* m_vfs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSIGNEDCATALOGUEPROVIDER_H ? */
