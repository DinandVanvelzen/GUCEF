/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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

#ifndef GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDENCODERS_H
#define GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDENCODERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Encoders for the tests of the crate reader. They are written from the format description (the Usd integer coding of
 *  Usd_IntegerCompression and the LZ4 block format), not from the decoders under test.
 */

typedef GUCEF::vector< GUCEF::UInt8 > TByteVector;

void AppendU8( TByteVector& out, GUCEF::UInt8 value );
void AppendU16( TByteVector& out, GUCEF::UInt16 value );
void AppendU32( TByteVector& out, GUCEF::UInt32 value );
void AppendU64( TByteVector& out, GUCEF::UInt64 value );
void AppendDouble( TByteVector& out, GUCEF::Float64 value );
void AppendBytes( TByteVector& out, const void* data, size_t size );
void PatchU64( TByteVector& out, size_t position, GUCEF::UInt64 value );

/** The 2-bit codes of the integer coding */
enum EIntegerCode
{
    INTEGERCODE_COMMON = 0,
    INTEGERCODE_SMALL = 1,
    INTEGERCODE_MEDIUM = 2,
    INTEGERCODE_LARGE = 3
};

/**
 *  The integer coding of 32 bit integers, before the LZ4 compression: the most common difference, the 2-bit codes
 *  (four per byte, the first integer in the lowest bits) and the variable length data. 'codesUsed' is told which codes
 *  occurred (bit n set for code n), so that a test can check that it covers all four.
 */
void EncodeIntegers32( const GUCEF::vector< GUCEF::UInt32 >& values, TByteVector& out, GUCEF::UInt32* codesUsed = GUCEF_NULL );
void EncodeIntegers64( const GUCEF::vector< GUCEF::UInt64 >& values, TByteVector& out, GUCEF::UInt32* codesUsed = GUCEF_NULL );

/** An LZ4 block of one literal run: the token, the extra length bytes, the bytes; no matches */
void BuildLiteralOnlyLz4Block( const GUCEF::UInt8* data, size_t size, TByteVector& out );

/** An LZ4 block of the lz4-block codec of the codec registry; false when the codec is not loaded */
bool CompressLz4Block( const GUCEF::UInt8* data, size_t size, TByteVector& out );

/**
 *  The data in the TfFastCompression form: a first byte with the number of chunks (0: one block follows), then for each
 *  chunk its compressed size (int32) and block. 'chunkSize' 0 puts everything in one block. 'literalOnly' builds the
 *  blocks without the codec.
 */
bool FastCompress( const GUCEF::UInt8* data, size_t size, GUCEF::UInt32 chunkSize, bool literalOnly, TByteVector& out );

/** The integer coding then FastCompress: the form of a compressed integer array in a crate file, without its size prefix */
bool CompressIntegers32( const GUCEF::vector< GUCEF::UInt32 >& values, bool literalOnly, TByteVector& out, GUCEF::UInt32* codesUsed = GUCEF_NULL );
bool CompressIntegers64( const GUCEF::vector< GUCEF::UInt64 >& values, bool literalOnly, TByteVector& out, GUCEF::UInt32* codesUsed = GUCEF_NULL );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDENCODERS_H ? */
