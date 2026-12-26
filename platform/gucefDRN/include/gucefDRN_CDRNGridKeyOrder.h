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

#ifndef GUCEF_DRN_CDRNGRIDKEYORDER_H
#define GUCEF_DRN_CDRNGRIDKEYORDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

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
 *  The order of the keys of a grid, for any mix of types: booleans, then numbers, then the rest as CVariant orders it (text by
 *  its characters, binary data by its bytes, other types by type).
 *
 *  Numbers are integers, floating point numbers, fractions, decimals, and dates and timestamps by the number they hold.
 *  They compare by their exact value whatever their types: 5, 5.0, 10/2 and a date of day 5 are the same key, and so are 0.5 and
 *  1/2. The decimal 0.1 and the floating point number nearest to it are two keys. No boolean is the same key as a number.
 */
class GUCEF_DRN_EXPORT_CPP CDRNGridKeyOrder
{
    public:

    /** @return whether left comes before right. Both have to be usable */
    bool operator()( const CORE::CVariant& left, const CORE::CVariant& right ) const;

    /** False for a number without a value: not a number, a fraction with the denominator 0, a decimal that is not valid */
    static bool IsUsable( const CORE::CVariant& key );

    /** Whether a grid has one key for both. A key that is not usable is the same as no other one */
    static bool IsSameKey( const CORE::CVariant& left, const CORE::CVariant& right );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNGRIDKEYORDER_H ? */
