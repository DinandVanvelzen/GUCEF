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

#ifndef GUCEF_PRODMAN_CENTITLEMENTPROVIDERREGISTRY_H
#define GUCEF_PRODMAN_CENTITLEMENTPROVIDERREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CTProviderRegistry.h"
#define GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CTPROVIDERREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H
#include "gucefPRODMAN_CIEntitlementProvider.h"
#define GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H
#endif /* GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H ? */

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
 *  The entitlement providers by id, and the one that is in use (SetActiveProvider(), GetActiveProvider() of the template). "null" (CNullEntitlementProvider, everything is
 *  available) is registered by CProdManGlobal and is in use until the application selects another one, normally
 *  from its settings after the plugins have loaded. A provider that is unregistered while it is in use (its plugin
 *  unloads) is replaced by "null" again.
 *
 *  Evaluate() is the answer the product layer shows: a product that needs no entitlement (the catalogue hint says
 *  so) is OWNED without asking, otherwise the provider in use decides, and a LOCKED answer for a product the hint
 *  calls purchasable is PURCHASABLE.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CEntitlementProviderRegistry : public CTProviderRegistry< CIEntitlementProvider >
{
    public:

    static const CORE::CString NullProviderId;      /**< "null" */

    CEntitlementProviderRegistry( void );

    virtual ~CEntitlementProviderRegistry();

    CIEntitlementProvider::TEntitlementState Evaluate( const CProductDefinition& product ) const;

    /** The revision of the provider in use, mixed with the identity of the selection, so selecting another provider also changes it */
    UInt64 GetRevision( void ) const;

    private:

    CEntitlementProviderRegistry( const CEntitlementProviderRegistry& src );                /**< not implemented */
    CEntitlementProviderRegistry& operator=( const CEntitlementProviderRegistry& src );     /**< not implemented */

};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CENTITLEMENTPROVIDERREGISTRY_H ? */
