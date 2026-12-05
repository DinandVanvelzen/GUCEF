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

#ifndef GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H
#include "gucefPRODMAN_CStoreIntegrationRegistry.h"
#define GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H
#endif /* GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H ? */

#include "gucefPRODMAN_CDirectStoreIntegration.h"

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

CDirectStoreIntegration::CDirectStoreIntegration( void )
    : CIStoreIntegration()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDirectStoreIntegration::~CDirectStoreIntegration()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDirectStoreIntegration::GetStoreId( void ) const
{GUCEF_TRACE;

    return CStoreIntegrationRegistry::DirectStoreId;
}

/*-------------------------------------------------------------------------*/

bool
CDirectStoreIntegration::Detect( const CProductDefinition& product, const CStoreInstallContext& install, CStoreDetection& result )
{GUCEF_TRACE;

    result = CStoreDetection();
    result.SetStoreId( GetStoreId() );
    result.SetManaged( false );
    result.SetDetail( "a direct install: the launcher owns every file" );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDirectStoreIntegration::GetOwnedComponents( const CProductDefinition& product, CORE::CString::StringVector& components ) const
{GUCEF_TRACE;

    components.clear();
}

/*-------------------------------------------------------------------------*/

bool
CDirectStoreIntegration::GetLaunchPlan( const CProductDefinition& product, const CStoreInstallContext& install, const CStoreDetection& detection, CStoreLaunchPlan& plan )
{GUCEF_TRACE;

    plan = CStoreLaunchPlan();
    plan.SetKind( CStoreLaunchPlan::KindDirect );
    plan.SetDetail( "started as a process of the launcher" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDirectStoreIntegration::GetStoreInfo( CStoreInfo& info )
{GUCEF_TRACE;

    info = CStoreInfo();
    info.SetStoreId( GetStoreId() );
    info.SetDisplayName( "Direct" );
    info.SetAvailable( true );
    info.SetRunning( true );
    info.SetDetail( "installed from the repository of the publisher" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDirectStoreIntegration::GetPurchaseAction( const CProductDefinition& product, CStorePurchaseAction& action )
{GUCEF_TRACE;

    action = CStorePurchaseAction();
    action.SetStoreId( GetStoreId() );
    const CProductStoreEntry* entry = product.FindStore( GetStoreId() );
    const bool purchasable = product.GetEntitlement().GetPurchasable() && GUCEF_NULL != entry && !entry->GetPageUrl().IsNULLOrEmpty();
    action.SetPurchasable( purchasable );
    action.SetDetail( purchasable ? CORE::CString( "opens the page of the publisher where the product is sold" ) : CORE::CString( "the publisher offers no purchase here" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDirectStoreIntegration::BeginPurchase( const CProductDefinition& product, CORE::CString& openUri, CORE::CString& error )
{GUCEF_TRACE;

    openUri.Clear();
    CStorePurchaseAction action;
    GetPurchaseAction( product, action );
    if ( !action.GetPurchasable() )
    {
        error = "the product \"" + product.GetId() + "\" cannot be bought here";
        return false;
    }
    openUri = product.FindStore( GetStoreId() )->GetPageUrl();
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
