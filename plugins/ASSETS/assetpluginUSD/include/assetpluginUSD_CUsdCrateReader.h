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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDCRATEREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDCRATEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#include "assetpluginUSD_CUsdLayer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDVALUEREP_H
#include "assetpluginUSD_CUsdValueRep.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDVALUEREP_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDVALUEREP_H ? */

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
 *  Reads a binary USD file (crate: .usdc, or the crate inside a .usd) into a CUsdLayer. Every crate version from 0.0.1
 *  to 0.15.0 is read (0.3.0 was never used and is refused): the bootstrap and table of contents, the sections TOKENS,
 *  STRINGS, FIELDS, FIELDSETS, PATHS and SPECS (compressed from 0.4.0), and every value type: inlined values, arrays
 *  with the compressed integer and float forms (0.5.0 and 0.6.0), dictionaries, list operations, time samples,
 *  references, payloads, layer offsets, variant selections, relocates, splines (kept as their binary data) and array
 *  edits. All sizes and indexes are checked against the file before they are used.
 *  Not thread-safe; one instance per read at a time.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdCrateReader
{
    public:

    /** The newest crate version this reader knows */
    static const UInt8 NewestMinorVersion = 15;

    CUsdCrateReader( void );

    ~CUsdCrateReader();

    /** True when the bytes start with the crate identifier "PXR-USDC" */
    static bool IsCrate( const UInt8* bytes, UInt64 size );

    /** Reads a crate file; 'out' is cleared first. 'error' says why a file was refused. */
    bool Read( const CORE::CDynamicBuffer& bytes, CUsdLayer& out, CORE::CString& error );

    bool Read( const UInt8* bytes, UInt64 size, CUsdLayer& out, CORE::CString& error );

    /** True when the last read failed because the LZ4 codec is not loaded */
    bool IsCodecMissing( void ) const;

    /** The most bytes a decompressed block or array may take; default 1 GiB */
    void SetMaxDecodedBytes( UInt64 maxBytes );

    private:

    CUsdCrateReader( const CUsdCrateReader& src );              /**< not implemented */
    CUsdCrateReader& operator=( const CUsdCrateReader& src );   /**< not implemented */

    enum ESection
    {
        SECTION_TOKENS = 0,
        SECTION_STRINGS,
        SECTION_FIELDS,
        SECTION_FIELDSETS,
        SECTION_PATHS,
        SECTION_SPECS,
        SECTION_COUNT
    };

    private:

    bool Fail( const CORE::CString& message );

    bool Need( UInt64 position, UInt64 count ) const;

    bool IsVersionBelow( UInt32 major, UInt32 minor, UInt32 patch ) const;

    UInt16 U16At( UInt64 position ) const;

    UInt32 U32At( UInt64 position ) const;

    UInt64 U64At( UInt64 position ) const;

    bool ReadU32( UInt64& position, UInt32& value );

    bool ReadU64( UInt64& position, UInt64& value );

    bool ReadDouble( UInt64& position, Float64& value );

    bool ReadBootstrap( void );

    bool ReadTableOfContents( void );

    bool ReadTokens( void );

    bool ReadStrings( void );

    bool ReadFields( void );

    bool ReadFieldSets( void );

    bool ReadPaths( void );

    bool ReadPathsUncompressed( UInt64 position );

    bool ReadPathsCompressed( UInt64 position );

    bool ReadSpecs( void );

    bool ReadCompressedIntegers32( UInt64& position, UInt64 count, GUCEF::vector< UInt32 >& out );

    bool ReadCompressedIntegers64( UInt64& position, UInt64 count, GUCEF::vector< UInt64 >& out );

    bool BuildLayer( CUsdLayer& out );

    bool GetToken( UInt32 index, CORE::CString& token );

    bool GetString( UInt32 index, CORE::CString& text );

    bool GetPath( UInt32 index, CORE::CString& path );

    bool UnpackValue( const CUsdValueRep& rep, CUsdValue& out, UInt32 depth );

    bool UnpackInlinedNumeric( const CUsdValueRep& rep, CUsdValue& out );

    bool UnpackArray( const CUsdValueRep& rep, CUsdValue& out );

    bool UnpackArrayEdit( const CUsdValueRep& rep, CUsdValue& out, UInt32 depth );

    bool ReadNumericComponents( UInt64& position, UInt64 elementCount, CUsdValue& out );

    bool ReadStringIndexes( UInt64& position, UInt64 count, UInt32 type, CUsdValue& out );

    bool ReadDictionary( UInt64& position, CUsdValue& out, UInt32 depth );

    bool ReadNestedValue( UInt64& position, CUsdValue& out, UInt32 depth );

    bool ReadListOp( UInt32 type, UInt64 position, CUsdValue& out, UInt32 depth );

    bool ReadListOpItem( UInt32 type, UInt64& position, CUsdValue& item, UInt32 depth );

    bool ReadReference( UInt64& position, bool isPayload, CUsdValue& out, UInt32 depth );

    bool ReadVector( UInt32 type, UInt64 position, CUsdValue& out );

    bool ReadTimeSamples( UInt64 position, CUsdValue& out, UInt32 depth );

    bool ReadSpline( UInt64 position, CUsdValue& out, UInt32 depth );

    bool ReadRelocates( UInt64 position, CUsdValue& out );

    bool ReadVariantSelections( UInt64 position, CUsdValue& out );

    private:

    const UInt8* m_data;
    UInt64 m_size;
    UInt32 m_major;
    UInt32 m_minor;
    UInt32 m_patch;
    UInt64 m_tocOffset;
    UInt64 m_maxDecodedBytes;
    bool m_codecMissing;
    bool m_hasUnknownTypes;
    CORE::CString m_error;
    bool m_sectionIsPresent[ SECTION_COUNT ];
    UInt64 m_sectionStart[ SECTION_COUNT ];
    UInt64 m_sectionSize[ SECTION_COUNT ];
    GUCEF::vector< CORE::CString > m_tokens;
    GUCEF::vector< UInt32 > m_strings;
    GUCEF::vector< UInt32 > m_fieldTokens;
    GUCEF::vector< UInt64 > m_fieldReps;
    GUCEF::vector< UInt32 > m_fieldSets;
    GUCEF::vector< CORE::CString > m_paths;
    GUCEF::vector< UInt32 > m_specPaths;
    GUCEF::vector< UInt32 > m_specFieldSets;
    GUCEF::vector< UInt32 > m_specTypes;
    CORE::CString::StringVector m_warnings;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDCRATEREADER_H ? */
