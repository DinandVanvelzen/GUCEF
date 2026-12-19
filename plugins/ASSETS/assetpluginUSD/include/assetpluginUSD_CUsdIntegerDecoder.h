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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDINTEGERDECODER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDINTEGERDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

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
 *  The integer compression of the crate format. A list of integers is turned into the differences between neighbours
 *  (the first against 0); the most common difference is written first as one integer, then two bits per integer that
 *  say if it is that value (0) or an 8 (1), 16 (2) or 32 (3) bit difference (for 64 bit integers 16, 32, 64 bits),
 *  four codes per byte with the first integer in the low bits, then the differences that are not the common one.
 *  The whole is compressed with the fast compression (CUsdFastDecompressor). All numbers are little endian.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdIntegerDecoder
{
    public:

    /** The bytes the decompressed form of 'count' 32-bit integers has at most (what the working space of a decoder is) */
    static UInt64 GetMaxEncodedSize32( UInt64 count );

    static UInt64 GetMaxEncodedSize64( UInt64 count );

    /** Decodes 'count' integers of 32 bits (the signed ones as their two's complement bits) */
    static bool Decode32( const UInt8* compressed, UInt64 size, UInt64 count, GUCEF::vector< UInt32 >& out, bool& codecMissing, CORE::CString& error );

    static bool Decode64( const UInt8* compressed, UInt64 size, UInt64 count, GUCEF::vector< UInt64 >& out, bool& codecMissing, CORE::CString& error );

    private:

    CUsdIntegerDecoder( void );     /**< not implemented: only static members */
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDINTEGERDECODER_H ? */
