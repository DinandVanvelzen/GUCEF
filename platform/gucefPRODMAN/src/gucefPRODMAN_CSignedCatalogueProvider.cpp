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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPRODMAN_CSignedCatalogueProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSignedCatalogueProvider::CSignedCatalogueProvider( VFS::CVFS& vfs )
    : CIProductCatalogueProvider()
    , m_vfs( &vfs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSignedCatalogueProvider::~CSignedCatalogueProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSignedCatalogueProvider::GetProviderId( void ) const
{GUCEF_TRACE;

    static const CORE::CString providerId = "signed";
    return providerId;
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CSignedCatalogueProvider::RetrieveCatalogue( const CORE::CString& location, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CProductCatalogue& catalogue, CORE::CString& detail )
{GUCEF_TRACE;

    // a scheme is "letters, then ://": a path of the VFS has none
    const Int32 schemeEnd = location.HasSubstr( "://", true );
    if ( schemeEnd > 0 )
        return catalogue.LoadFromUri( location, keys, atUtc, detail );
    return catalogue.LoadFromVfs( *m_vfs, location, keys, atUtc, detail );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
