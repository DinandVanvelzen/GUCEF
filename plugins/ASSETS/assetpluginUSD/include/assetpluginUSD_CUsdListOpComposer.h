/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H
#include "assetpluginUSD_CUsdValue.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H ? */

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Applies the list operations of the opinions of a prim, weakest first, to a list of items: an explicit operation
 *  replaces the list, the others delete, prepend, append, add and reorder. An item carries a tag (the caller uses it
 *  for the site that authored it).
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdListOpComposer
{
    public:

    typedef GUCEF::vector< CUsdValue > TItemVector;
    typedef GUCEF::vector< UInt32 > TTagVector;

    /** Applies 'listOp' (a list operation value) to 'items' and 'tags'; the items it adds get 'tag' */
    static void Apply( const CUsdValue& listOp, UInt32 tag, TItemVector& items, TTagVector& tags );

    /** The same for a list of items without tags */
    static void Apply( const CUsdValue& listOp, TItemVector& items );

    private:

    CUsdListOpComposer( void );     /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLISTOPCOMPOSER_H ? */
