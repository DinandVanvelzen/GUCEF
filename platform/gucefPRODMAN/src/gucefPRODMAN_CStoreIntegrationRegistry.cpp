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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CStoreIntegrationRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CStoreIntegrationRegistry::DirectStoreId = "direct";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStoreIntegrationRegistry::CStoreIntegrationRegistry( void )
    : CTProviderRegistry< CIStoreIntegration >( DirectStoreId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreIntegrationRegistry::~CStoreIntegrationRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreIntegrationPtr
CStoreIntegrationRegistry::GetOrDirect( const CORE::CString& storeId ) const
{GUCEF_TRACE;

    CStoreIntegrationPtr integration;
    if ( !storeId.IsNULLOrEmpty() && TryGetProvider( storeId, integration ) )
        return integration;
    integration = CStoreIntegrationPtr();
    TryGetProvider( DirectStoreId, integration );
    return integration;
}

/*-------------------------------------------------------------------------*/

bool
CStoreIntegrationRegistry::DetectOwner( const CProductDefinition& product, const CStoreInstallContext& install, CStoreDetection& result, CStoreIntegrationPtr* owner, UInt32* claimants ) const
{GUCEF_TRACE;

    result = CStoreDetection();
    result.SetStoreId( DirectStoreId );
    if ( GUCEF_NULL != owner )
        *owner = GetOrDirect( DirectStoreId );
    if ( GUCEF_NULL != claimants )
        *claimants = 0;

    CORE::CString::StringVector names;
    GetProviderNames( names );
    UInt32 claims = 0;
    CORE::CString::StringVector claimedBy;
    CORE::CString::StringVector protectedComponents;
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( names[ i ] == DirectStoreId || GUCEF_NULL == product.FindStore( names[ i ] ) )
            continue;
        CStoreIntegrationPtr integration;
        if ( !TryGetProvider( names[ i ], integration ) || integration.IsNULL() )
            continue;
        CStoreDetection detection;
        if ( !integration->Detect( product, install, detection ) || !detection.GetManaged() )
            continue;

        // what the store owns: what it says, and when it says nothing what the catalogue marks as owned by a store
        CORE::CString::StringVector owned = detection.GetOwnedComponents();
        if ( owned.empty() )
            integration->GetOwnedComponents( product, owned );
        if ( owned.empty() )
            product.GetStoreOwnedComponentNames( owned );
        for ( size_t o=0; o<owned.size(); ++o )
            if ( !CProductDocumentRules::Contains( protectedComponents, owned[ o ] ) )
                protectedComponents.push_back( owned[ o ] );

        if ( 0 == claims )
        {
            result = detection;
            result.SetStoreId( names[ i ] );
            if ( GUCEF_NULL != owner )
                *owner = integration;
        }
        ++claims;
        claimedBy.push_back( names[ i ] );
    }

    if ( GUCEF_NULL != claimants )
        *claimants = claims;
    if ( 0 == claims )
    {
        result.SetDetail( "no store claims the install of \"" + product.GetId() + "\": a direct install" );
        return false;
    }
    result.SetManaged( true );
    result.SetOwnedComponents( protectedComponents );
    if ( claims > 1 )
    {
        CORE::CString text;
        for ( size_t c=0; c<claimedBy.size(); ++c )
            text += ( 0 == c ? "" : ", " ) + claimedBy[ c ];
        result.SetDetail( "the install of \"" + product.GetId() + "\" is claimed by more than one store (" + text + "): the first owns it, the components of all of them are protected" );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "StoreIntegrationRegistry: " << result.GetDetail() );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
