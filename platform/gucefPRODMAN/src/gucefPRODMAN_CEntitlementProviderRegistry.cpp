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

#include "gucefPRODMAN_CEntitlementProviderRegistry.h"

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

const CORE::CString CEntitlementProviderRegistry::NullProviderId = "null";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEntitlementProviderRegistry::CEntitlementProviderRegistry( void )
    : CTProviderRegistry< CIEntitlementProvider >( NullProviderId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEntitlementProviderRegistry::~CEntitlementProviderRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIEntitlementProvider::TEntitlementState
CEntitlementProviderRegistry::Evaluate( const CProductDefinition& product ) const
{GUCEF_TRACE;

    if ( !product.GetEntitlement().GetRequired() )
        return CIEntitlementProvider::ENTITLEMENT_OWNED;
    CEntitlementProviderPtr provider = GetActiveProvider();
    if ( provider.IsNULL() )
        return CIEntitlementProvider::ENTITLEMENT_OWNED;
    CIEntitlementProvider::TEntitlementState state = provider->GetEntitlement( product );
    if ( CIEntitlementProvider::ENTITLEMENT_LOCKED == state && product.GetEntitlement().GetPurchasable() )
        state = CIEntitlementProvider::ENTITLEMENT_PURCHASABLE;
    return state;
}

/*-------------------------------------------------------------------------*/

UInt64
CEntitlementProviderRegistry::GetRevision( void ) const
{GUCEF_TRACE;

    const UInt64 selections = GetSelectionCount();
    CEntitlementProviderPtr provider = GetActiveProvider();
    return ( selections << 32 ) + ( provider.IsNULL() ? 0 : provider->GetRevision() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
