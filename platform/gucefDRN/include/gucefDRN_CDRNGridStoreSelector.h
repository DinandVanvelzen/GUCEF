/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNGRIDSTORESELECTOR_H
#define GUCEF_DRN_CDRNGRIDSTORESELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CIDRNGRIDSTORE_H
#include "gucefDRN_CIDRNGridStore.h"
#define GUCEF_DRN_CIDRNGRIDSTORE_H
#endif /* GUCEF_DRN_CIDRNGRIDSTORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Picks the store that fits a plan: that of its value type where there is one, else the one for values of any type.
 *  The machineries of the module use it; one of an application can as well.
 */
class GUCEF_DRN_EXPORT_CPP CDRNGridStoreSelector
{
    public:

    /**
     *  @param encodeOnce a value that goes to many subscribers is encoded for all of them together; else it is encoded for
     *         each one at the moment its delta leaves. The stores of the module do both: a value is encoded once, when the
     *         first delta with its newest content leaves
     */
    static CIDRNGridStorePtr Create( const CDRNGridPlan& plan, bool encodeOnce );

    private:

    CDRNGridStoreSelector( void );  /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNGRIDSTORESELECTOR_H ? */
