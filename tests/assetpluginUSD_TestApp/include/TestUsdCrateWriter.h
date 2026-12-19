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

#ifndef GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDCRATEWRITER_H
#define GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDCRATEWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestUsdEncoders.h"

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#include "assetpluginUSD_CUsdLayer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes a layer as a crate file, for the tests of the crate reader. Written from the crate format description, not
 *  from the reader: the sections are written in the form of the chosen version (the uncompressed structural sections
 *  with the path item layout of 0.0.1 or of 0.1.0 and later below 0.4.0, the compressed ones from 0.4.0; compressed
 *  integer arrays from 0.5.0, compressed float arrays from 0.6.0, 64 bit array sizes from 0.7.0, payload layer offsets
 *  from 0.8.0 and so on).
 */
class CTestCrateWriter
{
    public:

    CTestCrateWriter( void );

    /** The crate version to write (0.minor.patch); the default is 0.8.0 */
    void SetVersion( GUCEF::UInt8 minor, GUCEF::UInt8 patch );

    /** True (the default) writes values that fit in 48 bits inside the value representation; false writes numbers out of line */
    void SetInlining( bool inlining );

    /** True (the default) writes numeric arrays of 16 or more elements in the compressed form when the version has one */
    void SetCompressedArrays( bool compressed );

    /** The size of the chunks of the compressed data: 0 (the default) is one block; a smaller size makes chunked data */
    void SetChunkSize( GUCEF::UInt32 chunkSize );

    /** True writes LZ4 blocks that hold only literals, without the lz4-block codec; the default is the codec */
    void SetLiteralOnlyBlocks( bool literalOnly );

    /** The integer codes (bit n for code n) used by the compressed integers of the last write */
    GUCEF::UInt32 GetIntegerCodesUsed( void ) const;

    /** Writes the layer; 'error' says why a layer cannot be written in the chosen version */
    bool Write( const GUCEF::ASSETPLUGIN::USD::CUsdLayer& layer, TByteVector& out, GUCEF::CORE::CString& error );

    private:

    GUCEF::UInt8 m_minor;
    GUCEF::UInt8 m_patch;
    bool m_inlining;
    bool m_compressedArrays;
    GUCEF::UInt32 m_chunkSize;
    bool m_literalOnly;
    GUCEF::UInt32 m_codesUsed;
    GUCEF::CORE::CString m_error;

    // the tables of the file being written
    GUCEF::vector< GUCEF::CORE::CString > m_tokens;
    GUCEF::map< GUCEF::CORE::CString, GUCEF::UInt32 > m_tokenIndex;
    GUCEF::vector< GUCEF::UInt32 > m_strings;
    GUCEF::map< GUCEF::CORE::CString, GUCEF::UInt32 > m_stringIndex;
    GUCEF::vector< GUCEF::CORE::CString > m_paths;
    GUCEF::map< GUCEF::CORE::CString, GUCEF::UInt32 > m_pathIndex;
    GUCEF::vector< GUCEF::UInt32 > m_fieldTokens;
    GUCEF::vector< GUCEF::UInt64 > m_fieldReps;
    TByteVector m_values;

    private:

    bool Fail( const GUCEF::CORE::CString& message );
    bool IsVersionBelow( GUCEF::UInt32 minor, GUCEF::UInt32 patch ) const;
    GUCEF::UInt32 Token( const GUCEF::CORE::CString& text );
    GUCEF::UInt32 String( const GUCEF::CORE::CString& text );
    GUCEF::UInt32 Path( const GUCEF::CORE::CString& text );
    GUCEF::UInt64 FilePosition( void ) const;
    void AppendArraySize( GUCEF::UInt64 count );
    bool EncodeValue( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, GUCEF::UInt64& rep );
    bool EncodeNumeric( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, GUCEF::UInt64& rep );
    bool EncodeStringLike( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, GUCEF::UInt64& rep );
    bool EncodeDictionaryBody( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value );
    bool EncodeNested( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value );
    bool EncodeReferenceBody( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, bool isPayload );
    bool EncodeListOp( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, GUCEF::UInt64& rep );
    bool EncodeList( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, GUCEF::UInt64& rep );
    bool EncodeTimeSamples( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, GUCEF::UInt64& rep );
    bool EncodeSpline( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, GUCEF::UInt64& rep );
    bool EncodeArrayEdit( const GUCEF::ASSETPLUGIN::USD::CUsdValue& value, GUCEF::UInt64& rep );
    bool AppendCompressedIntegers32( const GUCEF::vector< GUCEF::UInt32 >& values, TByteVector& out );
    bool AppendCompressedIntegers64( const GUCEF::vector< GUCEF::UInt64 >& values, TByteVector& out );
    bool WriteSections( const GUCEF::ASSETPLUGIN::USD::CUsdLayer& layer, TByteVector& out );
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDCRATEWRITER_H ? */
