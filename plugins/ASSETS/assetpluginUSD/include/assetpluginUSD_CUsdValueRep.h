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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDVALUEREP_H
#define GUCEF_ASSETPLUGIN_USD_CUSDVALUEREP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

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
 *  The 64 bits that describe a value in a crate file: bit 63 is set for an array, bit 62 for a value stored in the payload
 *  itself, bit 61 for a compressed array, bit 60 for an array edit, bits 48 to 55 are the type number
 *  (CUsdCrateTypes) and the low 48 bits are the value itself or the file offset of its data.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdValueRep
{
    public:

    CUsdValueRep( void );

    explicit CUsdValueRep( UInt64 bits );

    CUsdValueRep( UInt32 type, bool isInlined, bool isArray, UInt64 payload );

    UInt64 GetBits( void ) const;

    bool IsArray( void ) const;

    bool IsInlined( void ) const;

    bool IsCompressed( void ) const;

    bool IsArrayEdit( void ) const;

    UInt32 GetType( void ) const;

    UInt64 GetPayload( void ) const;

    /** The low 32 bits of the payload: the value of an inlined value */
    UInt32 GetInlinedBits( void ) const;

    void SetIsCompressed( void );

    void SetIsArrayEdit( void );

    bool operator==( const CUsdValueRep& other ) const;

    bool operator<( const CUsdValueRep& other ) const;

    private:

    UInt64 m_bits;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDVALUEREP_H ? */
