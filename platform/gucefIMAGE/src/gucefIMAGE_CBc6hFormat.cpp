/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefIMAGE_CBc6hFormat.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The letter of a field is the colour channel, or D for the partition, the second letter the endpoint of the format description */
enum EBc6hFieldName
{
    F_RW = 0, F_RX, F_RY, F_RZ,
    F_GW, F_GX, F_GY, F_GZ,
    F_BW, F_BX, F_BY, F_BZ,
    F_D = CBc6hFormat::FIELD_PARTITION
};

#define BC6H_BITS( field, first, last ) { F_##field, first, last }
#define BC6H_END { CBc6hFormat::FIELD_END, 0, 0 }

const CBc6hFormat::SBits Bc6hMode0[] = { BC6H_BITS( GY, 4, 4 ), BC6H_BITS( BY, 4, 4 ), BC6H_BITS( BZ, 4, 4 ), BC6H_BITS( RW, 0, 9 ), BC6H_BITS( GW, 0, 9 ), BC6H_BITS( BW, 0, 9 ),
                                BC6H_BITS( RX, 0, 4 ), BC6H_BITS( GZ, 4, 4 ), BC6H_BITS( GY, 0, 3 ), BC6H_BITS( GX, 0, 4 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( GZ, 0, 3 ),
                                BC6H_BITS( BX, 0, 4 ), BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 4 ), BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( RZ, 0, 4 ),
                                BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode1[] = { BC6H_BITS( GY, 5, 5 ), BC6H_BITS( GZ, 4, 4 ), BC6H_BITS( GZ, 5, 5 ), BC6H_BITS( RW, 0, 6 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( BZ, 1, 1 ),
                                BC6H_BITS( BY, 4, 4 ), BC6H_BITS( GW, 0, 6 ), BC6H_BITS( BY, 5, 5 ), BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( GY, 4, 4 ), BC6H_BITS( BW, 0, 6 ),
                                BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( BZ, 5, 5 ), BC6H_BITS( BZ, 4, 4 ), BC6H_BITS( RX, 0, 5 ), BC6H_BITS( GY, 0, 3 ), BC6H_BITS( GX, 0, 5 ),
                                BC6H_BITS( GZ, 0, 3 ), BC6H_BITS( BX, 0, 5 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 5 ), BC6H_BITS( RZ, 0, 5 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode2[] = { BC6H_BITS( RW, 0, 9 ), BC6H_BITS( GW, 0, 9 ), BC6H_BITS( BW, 0, 9 ), BC6H_BITS( RX, 0, 4 ), BC6H_BITS( RW, 10, 10 ), BC6H_BITS( GY, 0, 3 ),
                                BC6H_BITS( GX, 0, 3 ), BC6H_BITS( GW, 10, 10 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( GZ, 0, 3 ), BC6H_BITS( BX, 0, 3 ), BC6H_BITS( BW, 10, 10 ),
                                BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 4 ), BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( RZ, 0, 4 ), BC6H_BITS( BZ, 3, 3 ),
                                BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode3[] = { BC6H_BITS( RW, 0, 9 ), BC6H_BITS( GW, 0, 9 ), BC6H_BITS( BW, 0, 9 ), BC6H_BITS( RX, 0, 3 ), BC6H_BITS( RW, 10, 10 ), BC6H_BITS( GZ, 4, 4 ),
                                BC6H_BITS( GY, 0, 3 ), BC6H_BITS( GX, 0, 4 ), BC6H_BITS( GW, 10, 10 ), BC6H_BITS( GZ, 0, 3 ), BC6H_BITS( BX, 0, 3 ), BC6H_BITS( BW, 10, 10 ),
                                BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 3 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( RZ, 0, 3 ),
                                BC6H_BITS( GY, 4, 4 ), BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode4[] = { BC6H_BITS( RW, 0, 9 ), BC6H_BITS( GW, 0, 9 ), BC6H_BITS( BW, 0, 9 ), BC6H_BITS( RX, 0, 3 ), BC6H_BITS( RW, 10, 10 ), BC6H_BITS( BY, 4, 4 ),
                                BC6H_BITS( GY, 0, 3 ), BC6H_BITS( GX, 0, 3 ), BC6H_BITS( GW, 10, 10 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( GZ, 0, 3 ), BC6H_BITS( BX, 0, 4 ),
                                BC6H_BITS( BW, 10, 10 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 3 ), BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( RZ, 0, 3 ),
                                BC6H_BITS( BZ, 4, 4 ), BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode5[] = { BC6H_BITS( RW, 0, 8 ), BC6H_BITS( BY, 4, 4 ), BC6H_BITS( GW, 0, 8 ), BC6H_BITS( GY, 4, 4 ), BC6H_BITS( BW, 0, 8 ), BC6H_BITS( BZ, 4, 4 ),
                                BC6H_BITS( RX, 0, 4 ), BC6H_BITS( GZ, 4, 4 ), BC6H_BITS( GY, 0, 3 ), BC6H_BITS( GX, 0, 4 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( GZ, 0, 3 ),
                                BC6H_BITS( BX, 0, 4 ), BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 4 ), BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( RZ, 0, 4 ),
                                BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode6[] = { BC6H_BITS( RW, 0, 7 ), BC6H_BITS( GZ, 4, 4 ), BC6H_BITS( BY, 4, 4 ), BC6H_BITS( GW, 0, 7 ), BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( GY, 4, 4 ),
                                BC6H_BITS( BW, 0, 7 ), BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( BZ, 4, 4 ), BC6H_BITS( RX, 0, 5 ), BC6H_BITS( GY, 0, 3 ), BC6H_BITS( GX, 0, 4 ),
                                BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( GZ, 0, 3 ), BC6H_BITS( BX, 0, 4 ), BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 5 ),
                                BC6H_BITS( RZ, 0, 5 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode7[] = { BC6H_BITS( RW, 0, 7 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( BY, 4, 4 ), BC6H_BITS( GW, 0, 7 ), BC6H_BITS( GY, 5, 5 ), BC6H_BITS( GY, 4, 4 ),
                                BC6H_BITS( BW, 0, 7 ), BC6H_BITS( GZ, 5, 5 ), BC6H_BITS( BZ, 4, 4 ), BC6H_BITS( RX, 0, 4 ), BC6H_BITS( GZ, 4, 4 ), BC6H_BITS( GY, 0, 3 ),
                                BC6H_BITS( GX, 0, 5 ), BC6H_BITS( GZ, 0, 3 ), BC6H_BITS( BX, 0, 4 ), BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 4 ),
                                BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( RZ, 0, 4 ), BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode8[] = { BC6H_BITS( RW, 0, 7 ), BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BY, 4, 4 ), BC6H_BITS( GW, 0, 7 ), BC6H_BITS( BY, 5, 5 ), BC6H_BITS( GY, 4, 4 ),
                                BC6H_BITS( BW, 0, 7 ), BC6H_BITS( BZ, 5, 5 ), BC6H_BITS( BZ, 4, 4 ), BC6H_BITS( RX, 0, 4 ), BC6H_BITS( GZ, 4, 4 ), BC6H_BITS( GY, 0, 3 ),
                                BC6H_BITS( GX, 0, 4 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( GZ, 0, 3 ), BC6H_BITS( BX, 0, 5 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 4 ),
                                BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( RZ, 0, 4 ), BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode9[] = { BC6H_BITS( RW, 0, 5 ), BC6H_BITS( GZ, 4, 4 ), BC6H_BITS( BZ, 0, 0 ), BC6H_BITS( BZ, 1, 1 ), BC6H_BITS( BY, 4, 4 ), BC6H_BITS( GW, 0, 5 ),
                                BC6H_BITS( GY, 5, 5 ), BC6H_BITS( BY, 5, 5 ), BC6H_BITS( BZ, 2, 2 ), BC6H_BITS( GY, 4, 4 ), BC6H_BITS( BW, 0, 5 ), BC6H_BITS( GZ, 5, 5 ),
                                BC6H_BITS( BZ, 3, 3 ), BC6H_BITS( BZ, 5, 5 ), BC6H_BITS( BZ, 4, 4 ), BC6H_BITS( RX, 0, 5 ), BC6H_BITS( GY, 0, 3 ), BC6H_BITS( GX, 0, 5 ),
                                BC6H_BITS( GZ, 0, 3 ), BC6H_BITS( BX, 0, 5 ), BC6H_BITS( BY, 0, 3 ), BC6H_BITS( RY, 0, 5 ), BC6H_BITS( RZ, 0, 5 ), BC6H_BITS( D, 0, 4 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode10[] = { BC6H_BITS( RW, 0, 9 ), BC6H_BITS( GW, 0, 9 ), BC6H_BITS( BW, 0, 9 ), BC6H_BITS( RX, 0, 9 ), BC6H_BITS( GX, 0, 9 ), BC6H_BITS( BX, 0, 9 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode11[] = { BC6H_BITS( RW, 0, 9 ), BC6H_BITS( GW, 0, 9 ), BC6H_BITS( BW, 0, 9 ), BC6H_BITS( RX, 0, 8 ), BC6H_BITS( RW, 10, 10 ), BC6H_BITS( GX, 0, 8 ),
                                 BC6H_BITS( GW, 10, 10 ), BC6H_BITS( BX, 0, 8 ), BC6H_BITS( BW, 10, 10 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode12[] = { BC6H_BITS( RW, 0, 9 ), BC6H_BITS( GW, 0, 9 ), BC6H_BITS( BW, 0, 9 ), BC6H_BITS( RX, 0, 7 ), BC6H_BITS( RW, 11, 10 ),
                                 BC6H_BITS( GX, 0, 7 ), BC6H_BITS( GW, 11, 10 ), BC6H_BITS( BX, 0, 7 ), BC6H_BITS( BW, 11, 10 ), BC6H_END };
const CBc6hFormat::SBits Bc6hMode13[] = { BC6H_BITS( RW, 0, 9 ), BC6H_BITS( GW, 0, 9 ), BC6H_BITS( BW, 0, 9 ), BC6H_BITS( RX, 0, 3 ), BC6H_BITS( RW, 15, 10 ), BC6H_BITS( GX, 0, 3 ),
                                 BC6H_BITS( GW, 15, 10 ), BC6H_BITS( BX, 0, 3 ), BC6H_BITS( BW, 15, 10 ), BC6H_END };

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CBc6hFormat::ModeCount = 14;

const CBc6hFormat::SMode CBc6hFormat::Modes[ 14 ] =
{
    { 0x00, 2, 2, 1, 10, { 5, 5, 5 }, Bc6hMode0 },
    { 0x01, 2, 2, 1, 7, { 6, 6, 6 }, Bc6hMode1 },
    { 0x02, 5, 2, 1, 11, { 5, 4, 4 }, Bc6hMode2 },
    { 0x06, 5, 2, 1, 11, { 4, 5, 4 }, Bc6hMode3 },
    { 0x0A, 5, 2, 1, 11, { 4, 4, 5 }, Bc6hMode4 },
    { 0x0E, 5, 2, 1, 9, { 5, 5, 5 }, Bc6hMode5 },
    { 0x12, 5, 2, 1, 8, { 6, 5, 5 }, Bc6hMode6 },
    { 0x16, 5, 2, 1, 8, { 5, 6, 5 }, Bc6hMode7 },
    { 0x1A, 5, 2, 1, 8, { 5, 5, 6 }, Bc6hMode8 },
    { 0x1E, 5, 2, 0, 6, { 6, 6, 6 }, Bc6hMode9 },
    { 0x03, 5, 1, 0, 10, { 10, 10, 10 }, Bc6hMode10 },
    { 0x07, 5, 1, 1, 11, { 9, 9, 9 }, Bc6hMode11 },
    { 0x0B, 5, 1, 1, 12, { 8, 8, 8 }, Bc6hMode12 },
    { 0x0F, 5, 1, 1, 16, { 4, 4, 4 }, Bc6hMode13 }
};

const UInt16 CBc6hFormat::Partitions[ 64 ] =
{
    0xCCCC, 0x8888, 0xEEEE, 0xECC8, 0xC880, 0xFEEC, 0xFEC8, 0xEC80,
    0xC800, 0xFFEC, 0xFE80, 0xE800, 0xFFE8, 0xFF00, 0xFFF0, 0xF000,
    0xF710, 0x008E, 0x7100, 0x08CE, 0x008C, 0x7310, 0x3100, 0x8CCE,
    0x088C, 0x3110, 0x6666, 0x366C, 0x17E8, 0x0FF0, 0x718E, 0x399C,
    0xAAAA, 0xF0F0, 0x5A5A, 0x33CC, 0x3C3C, 0x55AA, 0x9696, 0xA55A,
    0x73CE, 0x13C8, 0x324C, 0x3BDC, 0x6996, 0xC33C, 0x9966, 0x0660,
    0x0272, 0x04E4, 0x4E40, 0x2720, 0xC936, 0x936C, 0x39C6, 0x639C,
    0x9336, 0x9CC6, 0x817E, 0xE718, 0xCCF0, 0x0FCC, 0x7744, 0xEE22
};

const UInt8 CBc6hFormat::Anchors[ 64 ] =
{
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 15, 15, 15, 15,
    15, 2, 8, 2, 2, 8, 8, 15,
    2, 8, 2, 2, 8, 8, 2, 2,
    15, 15, 6, 8, 2, 8, 15, 15,
    2, 8, 2, 2, 2, 15, 15, 6,
    6, 2, 6, 8, 15, 15, 2, 2,
    15, 15, 15, 15, 15, 2, 2, 15
};

const UInt8 CBc6hFormat::Weights3[ 8 ] = { 0, 9, 18, 27, 37, 46, 55, 64 };
const UInt8 CBc6hFormat::Weights4[ 16 ] = { 0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64 };

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Int32
CBc6hFormat::Unquantize( Int32 value, UInt32 bitCount, bool isSigned )
{GUCEF_TRACE;

    if ( !isSigned )
    {
        if ( bitCount >= 15 )
            return value;
        if ( 0 == value )
            return 0;
        if ( value == (Int32) ( ( 1 << bitCount ) - 1 ) )
            return 0xFFFF;
        return ( ( value << 15 ) + 0x4000 ) >> ( bitCount - 1 );
    }

    if ( bitCount >= 16 )
        return value;
    bool isNegative = false;
    if ( value < 0 )
    {
        isNegative = true;
        value = -value;
    }
    Int32 result = 0;
    if ( 0 == value )
        result = 0;
    else
    if ( value >= (Int32) ( ( 1 << ( bitCount - 1 ) ) - 1 ) )
        result = 0x7FFF;
    else
        result = ( ( value << 15 ) + 0x4000 ) >> ( bitCount - 1 );
    return isNegative ? -result : result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
