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

#include "gucefPRODMAN_CIStoreIntegration.h"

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

CIStoreIntegration::CIStoreIntegration( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIStoreIntegration::~CIStoreIntegration()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIStoreIntegration::GetPurchaseAction( const CProductDefinition& product, CStorePurchaseAction& action )
{GUCEF_TRACE;

    action = CStorePurchaseAction();
    action.SetStoreId( GetStoreId() );
    action.SetPurchasable( false );
    action.SetDetail( "the store integration \"" + GetStoreId() + "\" does not sell products" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIStoreIntegration::BeginPurchase( const CProductDefinition& product, CORE::CString& openUri, CORE::CString& error )
{GUCEF_TRACE;

    openUri.Clear();
    error = "the store integration \"" + GetStoreId() + "\" does not sell products";
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
