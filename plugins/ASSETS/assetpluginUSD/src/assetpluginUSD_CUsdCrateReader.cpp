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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDCRATETYPES_H
#include "assetpluginUSD_CUsdCrateTypes.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDCRATETYPES_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDCRATETYPES_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H
#include "assetpluginUSD_CUsdFastDecompressor.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDINTEGERDECODER_H
#include "assetpluginUSD_CUsdIntegerDecoder.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDINTEGERDECODER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDINTEGERDECODER_H ? */

#include "assetpluginUSD_CUsdCrateReader.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 NoIndex = 0xFFFFFFFFU;
static const UInt32 MaxValueDepth = 48;
static const UInt64 MinCompressedArraySize = 16;
static const char* const SectionNames[] = { "TOKENS", "STRINGS", "FIELDS", "FIELDSETS", "PATHS", "SPECS" };

/*-------------------------------------------------------------------------*/

/** What the numeric crate types are: the scalar type, the shape and the dimension */
static bool
DescribeNumeric( UInt32 type, CUsdValue::EScalarType& scalar, CUsdValue::EShape& shape, UInt32& dimension )
{GUCEF_TRACE;

    shape = CUsdValue::SHAPE_SCALAR;
    dimension = 1;
    switch ( type )
    {
        case CUsdCrateTypes::TYPE_BOOL: scalar = CUsdValue::SCALAR_BOOL; return true;
        case CUsdCrateTypes::TYPE_UCHAR: scalar = CUsdValue::SCALAR_UCHAR; return true;
        case CUsdCrateTypes::TYPE_INT: scalar = CUsdValue::SCALAR_INT; return true;
        case CUsdCrateTypes::TYPE_UINT: scalar = CUsdValue::SCALAR_UINT; return true;
        case CUsdCrateTypes::TYPE_INT64: scalar = CUsdValue::SCALAR_INT64; return true;
        case CUsdCrateTypes::TYPE_UINT64: scalar = CUsdValue::SCALAR_UINT64; return true;
        case CUsdCrateTypes::TYPE_HALF: scalar = CUsdValue::SCALAR_HALF; return true;
        case CUsdCrateTypes::TYPE_FLOAT: scalar = CUsdValue::SCALAR_FLOAT; return true;
        case CUsdCrateTypes::TYPE_DOUBLE: scalar = CUsdValue::SCALAR_DOUBLE; return true;
        case CUsdCrateTypes::TYPE_TIME_CODE: scalar = CUsdValue::SCALAR_TIMECODE; return true;
        case CUsdCrateTypes::TYPE_MATRIX2D:
        case CUsdCrateTypes::TYPE_MATRIX3D:
        case CUsdCrateTypes::TYPE_MATRIX4D:
            scalar = CUsdValue::SCALAR_DOUBLE;
            shape = CUsdValue::SHAPE_MATRIX;
            dimension = 2 + ( type - CUsdCrateTypes::TYPE_MATRIX2D );
            return true;
        case CUsdCrateTypes::TYPE_QUATD:
        case CUsdCrateTypes::TYPE_QUATF:
        case CUsdCrateTypes::TYPE_QUATH:
            shape = CUsdValue::SHAPE_QUATERNION;
            dimension = 4;
            scalar = CUsdCrateTypes::TYPE_QUATD == type ? CUsdValue::SCALAR_DOUBLE : ( CUsdCrateTypes::TYPE_QUATF == type ? CUsdValue::SCALAR_FLOAT : CUsdValue::SCALAR_HALF );
            return true;
        default:
            break;
    }
    if ( type >= CUsdCrateTypes::TYPE_VEC2D && type <= CUsdCrateTypes::TYPE_VEC4I )
    {
        const UInt32 index = type - CUsdCrateTypes::TYPE_VEC2D;
        static const CUsdValue::EScalarType scalars[ 4 ] = { CUsdValue::SCALAR_DOUBLE, CUsdValue::SCALAR_FLOAT, CUsdValue::SCALAR_HALF, CUsdValue::SCALAR_INT };
        shape = CUsdValue::SHAPE_VECTOR;
        dimension = 2 + index / 4;
        scalar = scalars[ index % 4 ];
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static UInt32
ComponentBytes( CUsdValue::EScalarType scalar )
{GUCEF_TRACE;

    switch ( scalar )
    {
        case CUsdValue::SCALAR_BOOL:
        case CUsdValue::SCALAR_UCHAR: return 1;
        case CUsdValue::SCALAR_HALF: return 2;
        case CUsdValue::SCALAR_INT:
        case CUsdValue::SCALAR_UINT:
        case CUsdValue::SCALAR_FLOAT: return 4;
        default: return 8;
    }
}

/*-------------------------------------------------------------------------*/

static Float64
HalfToDouble( UInt16 bits )
{GUCEF_TRACE;

    return (Float64) MATH::CFloat16::FromBits( bits ).ToFloat32();
}

/*-------------------------------------------------------------------------*/

static Float64
FloatBitsToDouble( UInt32 bits )
{GUCEF_TRACE;

    Float32 value = 0;
    memcpy( &value, &bits, sizeof( value ) );
    return (Float64) value;
}

/*-------------------------------------------------------------------------*/

static Float64
DoubleBitsToDouble( UInt64 bits )
{GUCEF_TRACE;

    Float64 value = 0;
    memcpy( &value, &bits, sizeof( value ) );
    return value;
}

/*-------------------------------------------------------------------------*/

CUsdCrateReader::CUsdCrateReader( void )
    : m_data( GUCEF_NULL )
    , m_size( 0 )
    , m_major( 0 )
    , m_minor( 0 )
    , m_patch( 0 )
    , m_tocOffset( 0 )
    , m_maxDecodedBytes( 0x40000000ULL )
    , m_codecMissing( false )
    , m_hasUnknownTypes( false )
    , m_error()
    , m_tokens()
    , m_strings()
    , m_fieldTokens()
    , m_fieldReps()
    , m_fieldSets()
    , m_paths()
    , m_specPaths()
    , m_specFieldSets()
    , m_specTypes()
    , m_warnings()
{GUCEF_TRACE;

    for ( UInt32 s=0; s<SECTION_COUNT; ++s )
    {
        m_sectionIsPresent[ s ] = false;
        m_sectionStart[ s ] = 0;
        m_sectionSize[ s ] = 0;
    }
}

/*-------------------------------------------------------------------------*/

CUsdCrateReader::~CUsdCrateReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::IsCrate( const UInt8* bytes, UInt64 size )
{GUCEF_TRACE;

    return GUCEF_NULL != bytes && size >= 8 && 0 == memcmp( bytes, "PXR-USDC", 8 );
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::IsCodecMissing( void ) const
{GUCEF_TRACE;

    return m_codecMissing;
}

/*-------------------------------------------------------------------------*/

void
CUsdCrateReader::SetMaxDecodedBytes( UInt64 maxBytes )
{GUCEF_TRACE;

    m_maxDecodedBytes = maxBytes;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    if ( m_error.IsNULLOrEmpty() )
        m_error = message;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::Need( UInt64 position, UInt64 count ) const
{GUCEF_TRACE;

    return position <= m_size && count <= m_size - position;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::IsVersionBelow( UInt32 major, UInt32 minor, UInt32 patch ) const
{GUCEF_TRACE;

    if ( m_major != major )
        return m_major < major;
    if ( m_minor != minor )
        return m_minor < minor;
    return m_patch < patch;
}

/*-------------------------------------------------------------------------*/

UInt16
CUsdCrateReader::U16At( UInt64 position ) const
{GUCEF_TRACE;

    return (UInt16) ( m_data[ position ] | ( m_data[ position + 1 ] << 8 ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdCrateReader::U32At( UInt64 position ) const
{GUCEF_TRACE;

    return (UInt32) m_data[ position ] | ( (UInt32) m_data[ position + 1 ] << 8 ) | ( (UInt32) m_data[ position + 2 ] << 16 ) | ( (UInt32) m_data[ position + 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

UInt64
CUsdCrateReader::U64At( UInt64 position ) const
{GUCEF_TRACE;

    return (UInt64) U32At( position ) | ( (UInt64) U32At( position + 4 ) << 32 );
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadU32( UInt64& position, UInt32& value )
{GUCEF_TRACE;

    if ( !Need( position, 4 ) )
        return Fail( "The file ends in the middle of a value" );
    value = U32At( position );
    position += 4;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadU64( UInt64& position, UInt64& value )
{GUCEF_TRACE;

    if ( !Need( position, 8 ) )
        return Fail( "The file ends in the middle of a value" );
    value = U64At( position );
    position += 8;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadDouble( UInt64& position, Float64& value )
{GUCEF_TRACE;

    UInt64 bits = 0;
    if ( !ReadU64( position, bits ) )
        return false;
    value = DoubleBitsToDouble( bits );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::Read( const CORE::CDynamicBuffer& bytes, CUsdLayer& out, CORE::CString& error )
{GUCEF_TRACE;

    return Read( static_cast< const UInt8* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize(), out, error );
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::Read( const UInt8* bytes, UInt64 size, CUsdLayer& out, CORE::CString& error )
{GUCEF_TRACE;

    out.Clear();
    m_data = bytes;
    m_size = size;
    m_error.Clear();
    m_codecMissing = false;
    m_hasUnknownTypes = false;
    m_tokens.clear();
    m_strings.clear();
    m_fieldTokens.clear();
    m_fieldReps.clear();
    m_fieldSets.clear();
    m_paths.clear();
    m_specPaths.clear();
    m_specFieldSets.clear();
    m_specTypes.clear();
    m_warnings.clear();
    for ( UInt32 s=0; s<SECTION_COUNT; ++s )
        m_sectionIsPresent[ s ] = false;

    const bool ok = ReadBootstrap() && ReadTableOfContents() && ReadTokens() && ReadStrings() && ReadFields() &&
                    ReadFieldSets() && ReadPaths() && ReadSpecs() && BuildLayer( out );
    if ( ok )
    {
        out.SetIsCrate( true );
        out.SetCrateVersion( (UInt8) m_major, (UInt8) m_minor, (UInt8) m_patch );
        for ( size_t w=0; w<m_warnings.size(); ++w )
            out.AddWarning( m_warnings[ w ] );
        return true;
    }
    out.Clear();
    error = m_error.IsNULLOrEmpty() ? CORE::CString( "The crate file cannot be read" ) : m_error;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadBootstrap( void )
{GUCEF_TRACE;

    // identifier (8), version (8: major, minor, patch, 5 unused), table of contents offset (8), reserved (64)
    if ( m_size < 88 )
        return Fail( "The file is too small to hold the bootstrap of a crate file" );
    if ( !IsCrate( m_data, m_size ) )
        return Fail( "The file does not start with the crate identifier PXR-USDC" );
    m_major = m_data[ 8 ];
    m_minor = m_data[ 9 ];
    m_patch = m_data[ 10 ];
    const CORE::CString version = CORE::UInt32ToString( m_major ) + "." + CORE::UInt32ToString( m_minor ) + "." + CORE::UInt32ToString( m_patch );
    if ( 0 != m_major || m_minor > NewestMinorVersion )
        return Fail( "The crate file has version " + version + ", this reader reads versions 0.0.1 to 0." + CORE::UInt32ToString( NewestMinorVersion ) + ".0" );
    if ( 3 == m_minor )
        return Fail( "The crate file has version " + version + ", a version that was never in use" );
    const UInt64 toc = U64At( 16 );
    if ( toc < 88 || toc >= m_size )
        return Fail( "The table of contents of the crate file is at offset " + CORE::UInt64ToString( toc ) + " of a file of " + CORE::UInt64ToString( m_size ) + " bytes: the file is cut off or damaged" );
    m_tocOffset = toc;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadTableOfContents( void )
{GUCEF_TRACE;

    UInt64 at = m_tocOffset;
    UInt64 count = 0;
    if ( !ReadU64( at, count ) )
        return false;
    // a section is a name (16 bytes), a start (8) and a size (8)
    if ( count > ( m_size - at ) / 32 )
        return Fail( "The table of contents names " + CORE::UInt64ToString( count ) + " sections, more than fit in the file" );
    for ( UInt64 i=0; i<count; ++i, at += 32 )
    {
        char name[ 17 ];
        memcpy( name, m_data + at, 16 );
        name[ 16 ] = '\0';
        const UInt64 start = U64At( at + 16 );
        const UInt64 size = U64At( at + 24 );
        for ( UInt32 s=0; s<SECTION_COUNT; ++s )
        {
            if ( 0 != strcmp( name, SectionNames[ s ] ) )
                continue;
            if ( !Need( start, size ) )
                return Fail( CORE::CString( "The section " ) + name + " lies outside the file" );
            m_sectionIsPresent[ s ] = true;
            m_sectionStart[ s ] = start;
            m_sectionSize[ s ] = size;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadCompressedIntegers32( UInt64& position, UInt64 count, GUCEF::vector< UInt32 >& out )
{GUCEF_TRACE;

    UInt64 compressedSize = 0;
    if ( !ReadU64( position, compressedSize ) )
        return false;
    if ( !Need( position, compressedSize ) )
        return Fail( "The compressed integers are larger than the file" );
    CORE::CString error;
    if ( !CUsdIntegerDecoder::Decode32( m_data + position, compressedSize, count, out, m_codecMissing, error ) )
        return Fail( error );
    position += compressedSize;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadCompressedIntegers64( UInt64& position, UInt64 count, GUCEF::vector< UInt64 >& out )
{GUCEF_TRACE;

    UInt64 compressedSize = 0;
    if ( !ReadU64( position, compressedSize ) )
        return false;
    if ( !Need( position, compressedSize ) )
        return Fail( "The compressed integers are larger than the file" );
    CORE::CString error;
    if ( !CUsdIntegerDecoder::Decode64( m_data + position, compressedSize, count, out, m_codecMissing, error ) )
        return Fail( error );
    position += compressedSize;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadTokens( void )
{GUCEF_TRACE;

    if ( !m_sectionIsPresent[ SECTION_TOKENS ] )
        return true;
    UInt64 at = m_sectionStart[ SECTION_TOKENS ];
    UInt64 tokenCount = 0;
    if ( !ReadU64( at, tokenCount ) )
        return false;
    GUCEF::vector< UInt8 > chars;
    const UInt8* characters = GUCEF_NULL;
    UInt64 characterCount = 0;
    if ( IsVersionBelow( 0, 4, 0 ) )
    {
        if ( !ReadU64( at, characterCount ) || !Need( at, characterCount ) )
            return Fail( "The token data is larger than the file" );
        characters = m_data + at;
    }
    else
    {
        UInt64 uncompressedSize = 0, compressedSize = 0;
        if ( !ReadU64( at, uncompressedSize ) || !ReadU64( at, compressedSize ) )
            return false;
        if ( !Need( at, compressedSize ) )
            return Fail( "The compressed token data is larger than the file" );
        CORE::CString error;
        if ( !CUsdFastDecompressor::Decompress( m_data + at, compressedSize, uncompressedSize, m_maxDecodedBytes, chars, m_codecMissing, error ) )
            return Fail( "The tokens cannot be decompressed: " + error );
        characters = chars.empty() ? GUCEF_NULL : &chars[ 0 ];
        characterCount = chars.size();
    }
    if ( tokenCount > characterCount )
        return Fail( "The file names " + CORE::UInt64ToString( tokenCount ) + " tokens but holds " + CORE::UInt64ToString( characterCount ) + " bytes of token text" );
    m_tokens.reserve( (size_t) tokenCount );
    UInt64 from = 0;
    for ( UInt64 t=0; t<tokenCount; ++t )
    {
        UInt64 to = from;
        while ( to < characterCount && 0 != characters[ to ] )
            ++to;
        if ( to >= characterCount )
            return Fail( "The token text ends before token " + CORE::UInt64ToString( t ) + " ends" );
        m_tokens.push_back( CORE::CString( reinterpret_cast< const char* >( characters ) + from, (UInt32) ( to - from ) ) );
        from = to + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadStrings( void )
{GUCEF_TRACE;

    if ( !m_sectionIsPresent[ SECTION_STRINGS ] )
        return true;
    UInt64 at = m_sectionStart[ SECTION_STRINGS ];
    UInt64 count = 0;
    if ( !ReadU64( at, count ) )
        return false;
    if ( count > ( m_size - at ) / 4 )
        return Fail( "The string table is larger than the file" );
    m_strings.reserve( (size_t) count );
    for ( UInt64 i=0; i<count; ++i, at += 4 )
        m_strings.push_back( U32At( at ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadFields( void )
{GUCEF_TRACE;

    if ( !m_sectionIsPresent[ SECTION_FIELDS ] )
        return true;
    UInt64 at = m_sectionStart[ SECTION_FIELDS ];
    UInt64 count = 0;
    if ( !ReadU64( at, count ) )
        return false;
    if ( IsVersionBelow( 0, 4, 0 ) )
    {
        // 16 bytes each: 4 bytes of padding, the token index, the value representation
        if ( count > ( m_size - at ) / 16 )
            return Fail( "The field table is larger than the file" );
        for ( UInt64 i=0; i<count; ++i, at += 16 )
        {
            m_fieldTokens.push_back( U32At( at + 4 ) );
            m_fieldReps.push_back( U64At( at + 8 ) );
        }
        return true;
    }
    if ( count > m_maxDecodedBytes / 12 )
        return Fail( "The file names " + CORE::UInt64ToString( count ) + " fields, more than this reader accepts" );
    if ( !ReadCompressedIntegers32( at, count, m_fieldTokens ) )
        return false;
    UInt64 repsSize = 0;
    if ( !ReadU64( at, repsSize ) || !Need( at, repsSize ) )
        return Fail( "The compressed value representations are larger than the file" );
    GUCEF::vector< UInt8 > reps;
    CORE::CString error;
    if ( count > 0 && !CUsdFastDecompressor::Decompress( m_data + at, repsSize, count * 8, m_maxDecodedBytes, reps, m_codecMissing, error ) )
        return Fail( "The value representations cannot be decompressed: " + error );
    for ( UInt64 i=0; i<count; ++i )
    {
        UInt64 bits = 0;
        for ( UInt32 b=0; b<8; ++b )
            bits |= ( (UInt64) reps[ (size_t) ( i * 8 + b ) ] ) << ( 8 * b );
        m_fieldReps.push_back( bits );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadFieldSets( void )
{GUCEF_TRACE;

    if ( !m_sectionIsPresent[ SECTION_FIELDSETS ] )
        return true;
    UInt64 at = m_sectionStart[ SECTION_FIELDSETS ];
    UInt64 count = 0;
    if ( !ReadU64( at, count ) )
        return false;
    if ( IsVersionBelow( 0, 4, 0 ) )
    {
        if ( count > ( m_size - at ) / 4 )
            return Fail( "The field set table is larger than the file" );
        for ( UInt64 i=0; i<count; ++i, at += 4 )
            m_fieldSets.push_back( U32At( at ) );
    }
    else
    {
        if ( count > m_maxDecodedBytes / 8 )
            return Fail( "The file names " + CORE::UInt64ToString( count ) + " field set entries, more than this reader accepts" );
        if ( !ReadCompressedIntegers32( at, count, m_fieldSets ) )
            return false;
    }
    if ( !m_fieldSets.empty() && NoIndex != m_fieldSets.back() )
        return Fail( "The field sets are not terminated" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadPaths( void )
{GUCEF_TRACE;

    if ( !m_sectionIsPresent[ SECTION_PATHS ] )
        return true;
    UInt64 at = m_sectionStart[ SECTION_PATHS ];
    UInt64 count = 0;
    if ( !ReadU64( at, count ) )
        return false;
    if ( count > m_maxDecodedBytes / 8 )
        return Fail( "The file names " + CORE::UInt64ToString( count ) + " paths, more than this reader accepts" );
    m_paths.assign( (size_t) count, CORE::CString() );
    if ( IsVersionBelow( 0, 4, 0 ) )
        return ReadPathsUncompressed( at );
    return ReadPathsCompressed( at );
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadPathsUncompressed( UInt64 position )
{GUCEF_TRACE;

    // a tree in depth first order: a header per node (the path index, the token index of the element, flag bits:
    // 1 has a child, 2 has a sibling, 4 the element is a property), 16 bytes in 0.0.1 (4 bytes of padding first) and 12
    // after, then for a node with both a child and a sibling the absolute offset of the sibling
    const UInt32 headerSize = ( 0 == m_minor && 1 == m_patch ) ? 16 : 12;
    const UInt32 headerShift = 16 == headerSize ? 4 : 0;
    GUCEF::vector< UInt64 > pendingOffsets;
    GUCEF::vector< CORE::CString > pendingParents;
    UInt64 at = position;
    CORE::CString parent;
    UInt64 visited = 0;
    for ( ;; )
    {
        bool hasChild = false, hasSibling = false;
        do
        {
            if ( ++visited > m_paths.size() * 2 + 2 || !Need( at, headerSize ) )
                return Fail( "The path tree is damaged" );
            const UInt32 index = U32At( at + headerShift );
            const UInt32 token = U32At( at + headerShift + 4 );
            const UInt8 bits = m_data[ at + headerShift + 8 ];
            at += headerSize;
            if ( index >= m_paths.size() )
                return Fail( "A path index of the path tree is outside the table" );
            if ( parent.IsNULLOrEmpty() )
                m_paths[ index ] = "/";
            else
            {
                if ( token >= m_tokens.size() )
                    return Fail( "A token index of the path tree is outside the token table" );
                const CUsdPath parentPath( parent );
                m_paths[ index ] = ( 0 != ( bits & 4 ) ? parentPath.AppendProperty( m_tokens[ token ] ) : parentPath.AppendElementToken( m_tokens[ token ] ) ).GetText();
            }
            hasChild = 0 != ( bits & 1 );
            hasSibling = 0 != ( bits & 2 );
            if ( hasChild )
            {
                if ( hasSibling )
                {
                    if ( !Need( at, 8 ) )
                        return Fail( "The path tree is cut off" );
                    pendingOffsets.push_back( U64At( at ) );
                    pendingParents.push_back( parent );
                    at += 8;
                }
                parent = m_paths[ index ];
            }
        }
        while ( hasChild || hasSibling );
        if ( pendingOffsets.empty() )
            break;
        at = pendingOffsets.back();
        parent = pendingParents.back();
        pendingOffsets.pop_back();
        pendingParents.pop_back();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadPathsCompressed( UInt64 position )
{GUCEF_TRACE;

    UInt64 at = position;
    UInt64 encodedCount = 0;
    if ( !ReadU64( at, encodedCount ) )
        return false;
    if ( encodedCount > m_paths.size() )
        return Fail( "The path tree has more nodes than there are paths" );
    GUCEF::vector< UInt32 > pathIndexes, elementTokens, jumps;
    if ( !ReadCompressedIntegers32( at, encodedCount, pathIndexes ) || !ReadCompressedIntegers32( at, encodedCount, elementTokens ) ||
         !ReadCompressedIntegers32( at, encodedCount, jumps ) )
        return false;

    // nodes in depth first order; the jump of a node: > 0 both a child (the next node) and a sibling that many nodes
    // on, 0 a sibling (the next node), -1 a child (the next node), -2 neither
    GUCEF::vector< UInt64 > pendingNodes;
    GUCEF::vector< CORE::CString > pendingParents;
    UInt64 next = 0;
    UInt64 visited = 0;
    CORE::CString parent;
    if ( 0 == encodedCount )
        return true;
    for ( ;; )
    {
        bool hasChild = false, hasSibling = false;
        do
        {
            if ( next >= encodedCount || ++visited > encodedCount )
                return Fail( "The path tree is damaged" );
            const UInt64 node = next++;
            const UInt32 pathIndex = pathIndexes[ (size_t) node ];
            const Int32 token = (Int32) elementTokens[ (size_t) node ];
            const Int32 jump = (Int32) jumps[ (size_t) node ];
            if ( pathIndex >= m_paths.size() )
                return Fail( "A path index of the path tree is outside the table" );
            if ( parent.IsNULLOrEmpty() )
                m_paths[ pathIndex ] = "/";
            else
            {
                const bool isProperty = token < 0;
                const UInt32 tokenIndex = isProperty ? (UInt32) ( 0 - (Int64) token ) : (UInt32) token;
                if ( tokenIndex >= m_tokens.size() )
                    return Fail( "A token index of the path tree is outside the token table" );
                const CUsdPath parentPath( parent );
                m_paths[ pathIndex ] = ( isProperty ? parentPath.AppendProperty( m_tokens[ tokenIndex ] ) : parentPath.AppendElementToken( m_tokens[ tokenIndex ] ) ).GetText();
            }
            hasChild = jump > 0 || -1 == jump;
            hasSibling = jump >= 0;
            if ( hasChild )
            {
                if ( hasSibling )
                {
                    pendingNodes.push_back( node + (UInt64) jump );
                    pendingParents.push_back( parent );
                }
                parent = m_paths[ pathIndex ];
            }
        }
        while ( hasChild || hasSibling );
        if ( pendingNodes.empty() )
            break;
        next = pendingNodes.back();
        parent = pendingParents.back();
        pendingNodes.pop_back();
        pendingParents.pop_back();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadSpecs( void )
{GUCEF_TRACE;

    if ( !m_sectionIsPresent[ SECTION_SPECS ] )
        return true;
    UInt64 at = m_sectionStart[ SECTION_SPECS ];
    UInt64 count = 0;
    if ( !ReadU64( at, count ) )
        return false;
    if ( IsVersionBelow( 0, 4, 0 ) )
    {
        // the path index, the field set index and the spec type, 12 bytes; 16 in 0.0.1 with 4 bytes of padding first
        const UInt32 recordSize = ( 0 == m_minor && 1 == m_patch ) ? 16 : 12;
        const UInt32 shift = 16 == recordSize ? 4 : 0;
        if ( count > ( m_size - at ) / recordSize )
            return Fail( "The spec table is larger than the file" );
        for ( UInt64 i=0; i<count; ++i, at += recordSize )
        {
            m_specPaths.push_back( U32At( at + shift ) );
            m_specFieldSets.push_back( U32At( at + shift + 4 ) );
            m_specTypes.push_back( U32At( at + shift + 8 ) );
        }
        return true;
    }
    if ( count > m_maxDecodedBytes / 12 )
        return Fail( "The file names " + CORE::UInt64ToString( count ) + " specs, more than this reader accepts" );
    return ReadCompressedIntegers32( at, count, m_specPaths ) && ReadCompressedIntegers32( at, count, m_specFieldSets ) &&
           ReadCompressedIntegers32( at, count, m_specTypes );
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::GetToken( UInt32 index, CORE::CString& token )
{GUCEF_TRACE;

    if ( index >= m_tokens.size() )
        return Fail( "A token index (" + CORE::UInt32ToString( index ) + ") is outside the token table of " + CORE::UInt32ToString( (UInt32) m_tokens.size() ) );
    token = m_tokens[ index ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::GetString( UInt32 index, CORE::CString& text )
{GUCEF_TRACE;

    if ( index >= m_strings.size() )
        return Fail( "A string index (" + CORE::UInt32ToString( index ) + ") is outside the string table of " + CORE::UInt32ToString( (UInt32) m_strings.size() ) );
    return GetToken( m_strings[ index ], text );
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::GetPath( UInt32 index, CORE::CString& path )
{GUCEF_TRACE;

    if ( index >= m_paths.size() )
        return Fail( "A path index (" + CORE::UInt32ToString( index ) + ") is outside the path table of " + CORE::UInt32ToString( (UInt32) m_paths.size() ) );
    path = m_paths[ index ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::BuildLayer( CUsdLayer& out )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_specPaths.size(); ++s )
    {
        CORE::CString pathText;
        if ( !GetPath( m_specPaths[ s ], pathText ) )
            return false;
        if ( pathText.IsNULLOrEmpty() )
            return Fail( "Spec " + CORE::UInt32ToString( (UInt32) s ) + " has a path that the path tree does not define" );
        const CUsdPath path( pathText );
        if ( out.HasSpec( path ) )
        {
            m_warnings.push_back( "The spec " + pathText + " is in the file more than once, its fields are merged" );
        }
        CUsdSpec& spec = out.GetOrAddSpec( path, (CUsdSpec::ESpecType) m_specTypes[ s ] );
        spec.SetSpecType( (CUsdSpec::ESpecType) m_specTypes[ s ] );
        UInt32 at = m_specFieldSets[ s ];
        for ( ;; )
        {
            if ( at >= m_fieldSets.size() )
                return Fail( "The field set of spec " + pathText + " is outside the field set table" );
            const UInt32 field = m_fieldSets[ at++ ];
            if ( NoIndex == field )
                break;
            if ( field >= m_fieldTokens.size() )
                return Fail( "A field index of spec " + pathText + " is outside the field table" );
            CORE::CString name;
            if ( !GetToken( m_fieldTokens[ field ], name ) )
                return false;
            const CUsdValueRep rep( m_fieldReps[ field ] );
            if ( 0 == rep.GetType() || rep.GetType() > CUsdCrateTypes::MaxKnownType )
            {
                m_warnings.push_back( "The field " + name + " of " + pathText + " has the value type number " + CORE::UInt32ToString( rep.GetType() ) + ", which is not known: the field is not read" );
                continue;
            }
            CUsdValue value;
            if ( !UnpackValue( rep, value, 0 ) )
                return Fail( "The field " + name + " of " + pathText + " cannot be read (" + CORE::CString( CUsdCrateTypes::GetName( rep.GetType() ) ) + "): " + m_error );
            spec.SetField( name, value );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::UnpackInlinedNumeric( const CUsdValueRep& rep, CUsdValue& out )
{GUCEF_TRACE;

    CUsdValue::EScalarType scalar = CUsdValue::SCALAR_DOUBLE;
    CUsdValue::EShape shape = CUsdValue::SHAPE_SCALAR;
    UInt32 dimension = 1;
    if ( !DescribeNumeric( rep.GetType(), scalar, shape, dimension ) || CUsdValue::SHAPE_QUATERNION == shape )
        return Fail( CORE::CString( "A value of type " ) + CUsdCrateTypes::GetName( rep.GetType() ) + " cannot be stored in the value representation" );
    out.SetNumeric( scalar, shape, dimension, false );
    const UInt32 bits = rep.GetInlinedBits();
    if ( CUsdValue::SHAPE_VECTOR == shape )
    {
        // each component an 8 bit integer
        for ( UInt32 c=0; c<dimension; ++c )
            out.AppendInt( (Int8) ( ( bits >> ( 8 * c ) ) & 0xFF ) );
        return true;
    }
    if ( CUsdValue::SHAPE_MATRIX == shape )
    {
        // the diagonal as 8 bit integers, zero elsewhere
        for ( UInt32 row=0; row<dimension; ++row )
            for ( UInt32 column=0; column<dimension; ++column )
                out.AppendReal( row == column ? (Float64) (Int8) ( ( bits >> ( 8 * row ) ) & 0xFF ) : 0.0 );
        return true;
    }
    switch ( scalar )
    {
        case CUsdValue::SCALAR_BOOL: out.AppendInt( 0 != ( bits & 0xFF ) ? 1 : 0 ); break;
        case CUsdValue::SCALAR_UCHAR: out.AppendInt( bits & 0xFF ); break;
        case CUsdValue::SCALAR_INT:
        case CUsdValue::SCALAR_INT64: out.AppendInt( (Int32) bits ); break;
        case CUsdValue::SCALAR_UINT:
        case CUsdValue::SCALAR_UINT64: out.AppendInt( (Int64) bits ); break;
        case CUsdValue::SCALAR_HALF: out.AppendReal( HalfToDouble( (UInt16) ( bits & 0xFFFF ) ) ); break;
        default: out.AppendReal( FloatBitsToDouble( bits ) ); break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadNumericComponents( UInt64& position, UInt64 elementCount, CUsdValue& out )
{GUCEF_TRACE;

    const CUsdValue::EScalarType scalar = out.GetScalarType();
    const UInt32 tuple = out.GetTupleSize();
    const UInt32 bytes = ComponentBytes( scalar );
    const UInt64 total = elementCount * tuple;
    if ( elementCount > m_size || !Need( position, total * bytes ) )
        return Fail( "A numeric value or array is larger than the file" );
    const bool isQuaternion = CUsdValue::SHAPE_QUATERNION == out.GetShape();
    for ( UInt64 e=0; e<elementCount; ++e )
    {
        Float64 quaternion[ 4 ] = { 0, 0, 0, 0 };
        for ( UInt32 c=0; c<tuple; ++c )
        {
            Float64 real = 0;
            Int64 integer = 0;
            switch ( scalar )
            {
                case CUsdValue::SCALAR_BOOL:
                case CUsdValue::SCALAR_UCHAR: integer = m_data[ position ]; break;
                case CUsdValue::SCALAR_INT:
                case CUsdValue::SCALAR_INT64:
                    integer = 4 == bytes ? (Int64) (Int32) U32At( position ) : (Int64) U64At( position );
                    break;
                case CUsdValue::SCALAR_UINT: integer = (Int64) U32At( position ); break;
                case CUsdValue::SCALAR_UINT64: integer = (Int64) U64At( position ); break;
                case CUsdValue::SCALAR_HALF: real = HalfToDouble( U16At( position ) ); break;
                case CUsdValue::SCALAR_FLOAT: real = FloatBitsToDouble( U32At( position ) ); break;
                default: real = DoubleBitsToDouble( U64At( position ) ); break;
            }
            position += bytes;
            if ( isQuaternion )
                quaternion[ c ] = real;
            else
            if ( out.HasIntegerStorage() )
                out.AppendInt( integer );
            else
                out.AppendReal( real );
        }
        if ( isQuaternion )
        {
            // in the file the imaginary part comes first, the value keeps the real part first
            out.AppendReal( quaternion[ 3 ] );
            out.AppendReal( quaternion[ 0 ] );
            out.AppendReal( quaternion[ 1 ] );
            out.AppendReal( quaternion[ 2 ] );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadStringIndexes( UInt64& position, UInt64 count, UInt32 type, CUsdValue& out )
{GUCEF_TRACE;

    if ( count > m_size || !Need( position, count * 4 ) )
        return Fail( "An array of strings is larger than the file" );
    for ( UInt64 i=0; i<count; ++i, position += 4 )
    {
        CORE::CString text;
        const UInt32 index = U32At( position );
        if ( !( CUsdCrateTypes::TYPE_STRING == type || CUsdCrateTypes::TYPE_PATH_EXPRESSION == type ? GetString( index, text ) : GetToken( index, text ) ) )
            return false;
        out.AppendString( text );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::UnpackArray( const CUsdValueRep& rep, CUsdValue& out )
{GUCEF_TRACE;

    const UInt32 type = rep.GetType();
    CUsdValue::EScalarType scalar = CUsdValue::SCALAR_DOUBLE;
    CUsdValue::EShape shape = CUsdValue::SHAPE_SCALAR;
    UInt32 dimension = 1;
    const bool isNumeric = DescribeNumeric( type, scalar, shape, dimension );
    if ( isNumeric )
        out.SetNumeric( scalar, shape, dimension, true );
    else
    {
        CUsdValue::EKind kind = CUsdValue::KIND_TOKEN;
        if ( CUsdCrateTypes::TYPE_STRING == type ) kind = CUsdValue::KIND_STRING;
        else
        if ( CUsdCrateTypes::TYPE_ASSET_PATH == type ) kind = CUsdValue::KIND_ASSET_PATH;
        else
        if ( CUsdCrateTypes::TYPE_PATH_EXPRESSION == type ) kind = CUsdValue::KIND_PATH_EXPRESSION;
        out.SetStringArray( kind );
    }
    if ( 0 == rep.GetPayload() )
        return true;        // an empty array has no data

    UInt64 at = rep.GetPayload();
    UInt32 rank = 0;
    if ( IsVersionBelow( 0, 5, 0 ) && !ReadU32( at, rank ) )
        return false;
    UInt64 count = 0;
    if ( IsVersionBelow( 0, 7, 0 ) )
    {
        UInt32 small = 0;
        if ( !ReadU32( at, small ) )
            return false;
        count = small;
    }
    else
    if ( !ReadU64( at, count ) )
        return false;

    if ( !isNumeric )
        return ReadStringIndexes( at, count, type, out );
    if ( count > m_maxDecodedBytes / 4 )
        return Fail( "An array has " + CORE::UInt64ToString( count ) + " elements, more than this reader accepts" );

    const bool isIntegerArray = CUsdCrateTypes::TYPE_INT == type || CUsdCrateTypes::TYPE_UINT == type || CUsdCrateTypes::TYPE_INT64 == type || CUsdCrateTypes::TYPE_UINT64 == type;
    const bool isRealArray = CUsdCrateTypes::TYPE_HALF == type || CUsdCrateTypes::TYPE_FLOAT == type || CUsdCrateTypes::TYPE_DOUBLE == type;
    if ( isIntegerArray && rep.IsCompressed() && !IsVersionBelow( 0, 5, 0 ) && count >= MinCompressedArraySize )
    {
        if ( 4 == ComponentBytes( scalar ) )
        {
            GUCEF::vector< UInt32 > values;
            if ( !ReadCompressedIntegers32( at, count, values ) )
                return false;
            for ( size_t i=0; i<values.size(); ++i )
                out.AppendInt( CUsdCrateTypes::TYPE_INT == type ? (Int64) (Int32) values[ i ] : (Int64) values[ i ] );
        }
        else
        {
            GUCEF::vector< UInt64 > values;
            if ( !ReadCompressedIntegers64( at, count, values ) )
                return false;
            for ( size_t i=0; i<values.size(); ++i )
                out.AppendInt( (Int64) values[ i ] );
        }
        return true;
    }
    if ( isRealArray && rep.IsCompressed() && !IsVersionBelow( 0, 6, 0 ) && count >= MinCompressedArraySize )
    {
        if ( !Need( at, 1 ) )
            return Fail( "The file ends in the middle of a compressed array" );
        const char code = (char) m_data[ at++ ];
        if ( 'i' == code )
        {
            GUCEF::vector< UInt32 > values;
            if ( !ReadCompressedIntegers32( at, count, values ) )
                return false;
            for ( size_t i=0; i<values.size(); ++i )
                out.AppendReal( (Float64) (Int32) values[ i ] );
            return true;
        }
        if ( 't' == code )
        {
            UInt32 tableSize = 0;
            if ( !ReadU32( at, tableSize ) )
                return false;
            CUsdValue table;
            table.SetNumeric( scalar, CUsdValue::SHAPE_SCALAR, 1, true );
            if ( !ReadNumericComponents( at, tableSize, table ) )
                return false;
            GUCEF::vector< UInt32 > indexes;
            if ( !ReadCompressedIntegers32( at, count, indexes ) )
                return false;
            for ( size_t i=0; i<indexes.size(); ++i )
            {
                if ( indexes[ i ] >= tableSize )
                    return Fail( "An index of a compressed array is outside its table of values" );
                out.AppendReal( table.GetReal( indexes[ i ] ) );
            }
            return true;
        }
        return Fail( "A compressed array has the unknown form " + CORE::Int32ToString( (Int32) code ) );
    }
    return ReadNumericComponents( at, count, out );
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::UnpackArrayEdit( const CUsdValueRep& rep, CUsdValue& out, UInt32 depth )
{GUCEF_TRACE;

    CUsdValue values, indexes;
    if ( 0 == rep.GetPayload() )
    {
        out.SetArrayEdit( values, indexes );
        return true;
    }
    UInt64 at = rep.GetPayload();
    UInt64 valuesRep = 0, indexesRep = 0;
    if ( !ReadU64( at, valuesRep ) || !ReadU64( at, indexesRep ) || !Need( at, 1 ) )
        return Fail( "The array edit is cut off" );
    if ( !UnpackValue( CUsdValueRep( valuesRep ), values, depth + 1 ) || !UnpackValue( CUsdValueRep( indexesRep ), indexes, depth + 1 ) )
        return false;
    out.SetArrayEdit( values, indexes );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadNestedValue( UInt64& position, CUsdValue& out, UInt32 depth )
{GUCEF_TRACE;

    // a signed offset, relative to the offset itself, to the value representation; whatever lies between belongs to the value
    if ( !Need( position, 8 ) )
        return Fail( "The file ends in the middle of a value" );
    const Int64 offset = (Int64) U64At( position );
    if ( offset < 8 || (UInt64) offset > m_size - position )
        return Fail( "A nested value points outside the file" );
    const UInt64 repAt = position + (UInt64) offset;
    if ( !Need( repAt, 8 ) )
        return Fail( "A nested value points outside the file" );
    const CUsdValueRep rep( U64At( repAt ) );
    position = repAt + 8;
    if ( 0 == rep.GetType() || rep.GetType() > CUsdCrateTypes::MaxKnownType )
        return Fail( "A nested value has the unknown type number " + CORE::UInt32ToString( rep.GetType() ) );
    return UnpackValue( rep, out, depth + 1 );
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadDictionary( UInt64& position, CUsdValue& out, UInt32 depth )
{GUCEF_TRACE;

    UInt64 count = 0;
    if ( !ReadU64( position, count ) )
        return false;
    // an entry is a key (4 bytes) and a nested value (16 bytes at least)
    if ( count > ( m_size - position ) / 12 )
        return Fail( "A dictionary is larger than the file" );
    out.SetDictionary();
    for ( UInt64 i=0; i<count; ++i )
    {
        UInt32 keyIndex = 0;
        CORE::CString key;
        CUsdValue value;
        if ( !ReadU32( position, keyIndex ) || !GetString( keyIndex, key ) || !ReadNestedValue( position, value, depth ) )
            return false;
        out.AddEntry( key, value );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadVariantSelections( UInt64 position, CUsdValue& out )
{GUCEF_TRACE;

    UInt64 count = 0;
    if ( !ReadU64( position, count ) )
        return false;
    if ( count > ( m_size - position ) / 8 )
        return Fail( "A variant selection map is larger than the file" );
    out.SetVariantSelections();
    for ( UInt64 i=0; i<count; ++i )
    {
        UInt32 keyIndex = 0, valueIndex = 0;
        CORE::CString key, selection;
        if ( !ReadU32( position, keyIndex ) || !ReadU32( position, valueIndex ) || !GetString( keyIndex, key ) || !GetString( valueIndex, selection ) )
            return false;
        CUsdValue value;
        value.SetString( CUsdValue::KIND_STRING, selection );
        out.AddEntry( key, value );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadReference( UInt64& position, bool isPayload, CUsdValue& out, UInt32 depth )
{GUCEF_TRACE;

    UInt32 assetIndex = 0, primIndex = 0;
    CORE::CString assetPath, primPath;
    Float64 offset = 0, scale = 1;
    if ( !ReadU32( position, assetIndex ) || !ReadU32( position, primIndex ) || !GetString( assetIndex, assetPath ) || !GetPath( primIndex, primPath ) )
        return false;
    if ( !isPayload || !IsVersionBelow( 0, 8, 0 ) )
    {
        if ( !ReadDouble( position, offset ) || !ReadDouble( position, scale ) )
            return false;
    }
    out.SetReference( isPayload ? CUsdValue::KIND_PAYLOAD : CUsdValue::KIND_REFERENCE, assetPath, primPath, offset, scale );
    if ( !isPayload )
    {
        CUsdValue customData;
        if ( !ReadDictionary( position, customData, depth ) )
            return false;
        out.SetCustomData( customData );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadListOpItem( UInt32 type, UInt64& position, CUsdValue& item, UInt32 depth )
{GUCEF_TRACE;

    UInt32 index = 0;
    CORE::CString text;
    switch ( type )
    {
        case CUsdCrateTypes::TYPE_TOKEN_LIST_OP:
            if ( !ReadU32( position, index ) || !GetToken( index, text ) ) return false;
            item.SetString( CUsdValue::KIND_TOKEN, text );
            return true;
        case CUsdCrateTypes::TYPE_STRING_LIST_OP:
            if ( !ReadU32( position, index ) || !GetString( index, text ) ) return false;
            item.SetString( CUsdValue::KIND_STRING, text );
            return true;
        case CUsdCrateTypes::TYPE_PATH_LIST_OP:
            if ( !ReadU32( position, index ) || !GetPath( index, text ) ) return false;
            item.SetString( CUsdValue::KIND_PATH, text );
            return true;
        case CUsdCrateTypes::TYPE_INT_LIST_OP:
        case CUsdCrateTypes::TYPE_UINT_LIST_OP:
            if ( !ReadU32( position, index ) ) return false;
            item.SetNumeric( CUsdCrateTypes::TYPE_INT_LIST_OP == type ? CUsdValue::SCALAR_INT : CUsdValue::SCALAR_UINT, CUsdValue::SHAPE_SCALAR, 1, false );
            item.AppendInt( CUsdCrateTypes::TYPE_INT_LIST_OP == type ? (Int64) (Int32) index : (Int64) index );
            return true;
        case CUsdCrateTypes::TYPE_INT64_LIST_OP:
        case CUsdCrateTypes::TYPE_UINT64_LIST_OP:
        {
            UInt64 wide = 0;
            if ( !ReadU64( position, wide ) ) return false;
            item.SetNumeric( CUsdCrateTypes::TYPE_INT64_LIST_OP == type ? CUsdValue::SCALAR_INT64 : CUsdValue::SCALAR_UINT64, CUsdValue::SHAPE_SCALAR, 1, false );
            item.AppendInt( (Int64) wide );
            return true;
        }
        case CUsdCrateTypes::TYPE_REFERENCE_LIST_OP: return ReadReference( position, false, item, depth );
        case CUsdCrateTypes::TYPE_PAYLOAD_LIST_OP: return ReadReference( position, true, item, depth );
        case CUsdCrateTypes::TYPE_UNREGISTERED_VALUE_LIST_OP: return ReadNestedValue( position, item, depth );
        default: return Fail( "An unknown list operation type" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadListOp( UInt32 type, UInt64 position, CUsdValue& out, UInt32 depth )
{GUCEF_TRACE;

    if ( !Need( position, 1 ) )
        return Fail( "A list operation is cut off" );
    const UInt8 header = m_data[ position++ ];
    CUsdValue::EKind itemKind = CUsdValue::KIND_NUMERIC;
    switch ( type )
    {
        case CUsdCrateTypes::TYPE_TOKEN_LIST_OP: itemKind = CUsdValue::KIND_TOKEN; break;
        case CUsdCrateTypes::TYPE_STRING_LIST_OP: itemKind = CUsdValue::KIND_STRING; break;
        case CUsdCrateTypes::TYPE_PATH_LIST_OP: itemKind = CUsdValue::KIND_PATH; break;
        case CUsdCrateTypes::TYPE_REFERENCE_LIST_OP: itemKind = CUsdValue::KIND_REFERENCE; break;
        case CUsdCrateTypes::TYPE_PAYLOAD_LIST_OP: itemKind = CUsdValue::KIND_PAYLOAD; break;
        case CUsdCrateTypes::TYPE_UNREGISTERED_VALUE_LIST_OP: itemKind = CUsdValue::KIND_NONE; break;
        default: break;
    }
    out.SetListOp( itemKind, 0 != ( header & 1 ) );
    // the sections in file order; bit 1 explicit items, 2 added, 3 deleted, 4 ordered, 5 prepended, 6 appended
    static const UInt8 sectionBits[ CUsdValue::LISTOP_SECTION_COUNT ] = { 2, 4, 32, 64, 8, 16 };
    for ( UInt32 s=0; s<CUsdValue::LISTOP_SECTION_COUNT; ++s )
    {
        if ( 0 == ( header & sectionBits[ s ] ) )
            continue;
        UInt64 count = 0;
        if ( !ReadU64( position, count ) )
            return false;
        if ( count > ( m_size - position ) / 4 )
            return Fail( "A list operation is larger than the file" );
        for ( UInt64 i=0; i<count; ++i )
        {
            CUsdValue item;
            if ( !ReadListOpItem( type, position, item, depth ) )
                return false;
            out.AddListOpItem( (CUsdValue::EListOpSection) s, item );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadVector( UInt32 type, UInt64 position, CUsdValue& out )
{GUCEF_TRACE;

    UInt64 count = 0;
    if ( !ReadU64( position, count ) )
        return false;
    const UInt64 itemBytes = ( CUsdCrateTypes::TYPE_DOUBLE_VECTOR == type ) ? 8 : ( CUsdCrateTypes::TYPE_LAYER_OFFSET_VECTOR == type ? 16 : 4 );
    if ( count > ( m_size - position ) / itemBytes )
        return Fail( "A list is larger than the file" );
    CUsdValue::EKind itemKind = CUsdValue::KIND_TOKEN;
    if ( CUsdCrateTypes::TYPE_PATH_VECTOR == type ) itemKind = CUsdValue::KIND_PATH;
    else
    if ( CUsdCrateTypes::TYPE_STRING_VECTOR == type ) itemKind = CUsdValue::KIND_STRING;
    else
    if ( CUsdCrateTypes::TYPE_DOUBLE_VECTOR == type ) itemKind = CUsdValue::KIND_NUMERIC;
    else
    if ( CUsdCrateTypes::TYPE_LAYER_OFFSET_VECTOR == type ) itemKind = CUsdValue::KIND_LAYER_OFFSET;
    out.SetList( itemKind );
    for ( UInt64 i=0; i<count; ++i )
    {
        CUsdValue item;
        CORE::CString text;
        UInt32 index = 0;
        Float64 first = 0, second = 1;
        switch ( type )
        {
            case CUsdCrateTypes::TYPE_PATH_VECTOR:
                if ( !ReadU32( position, index ) || !GetPath( index, text ) ) return false;
                item.SetString( CUsdValue::KIND_PATH, text );
                break;
            case CUsdCrateTypes::TYPE_TOKEN_VECTOR:
                if ( !ReadU32( position, index ) || !GetToken( index, text ) ) return false;
                item.SetString( CUsdValue::KIND_TOKEN, text );
                break;
            case CUsdCrateTypes::TYPE_STRING_VECTOR:
                if ( !ReadU32( position, index ) || !GetString( index, text ) ) return false;
                item.SetString( CUsdValue::KIND_STRING, text );
                break;
            case CUsdCrateTypes::TYPE_DOUBLE_VECTOR:
                if ( !ReadDouble( position, first ) ) return false;
                item.SetNumeric( CUsdValue::SCALAR_DOUBLE, CUsdValue::SHAPE_SCALAR, 1, false );
                item.AppendReal( first );
                break;
            default:
                if ( !ReadDouble( position, first ) || !ReadDouble( position, second ) ) return false;
                item.SetLayerOffset( first, second );
                break;
        }
        out.AddListItem( item );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadTimeSamples( UInt64 position, CUsdValue& out, UInt32 depth )
{GUCEF_TRACE;

    // an offset to the representation of the times, then an offset to the number of values followed by their representations
    if ( !Need( position, 8 ) )
        return Fail( "The time samples are cut off" );
    const Int64 timesOffset = (Int64) U64At( position );
    if ( timesOffset < 8 || (UInt64) timesOffset > m_size - position )
        return Fail( "The times of time samples point outside the file" );
    UInt64 at = position + (UInt64) timesOffset;
    UInt64 timesBits = 0;
    if ( !ReadU64( at, timesBits ) || !Need( at, 8 ) )
        return Fail( "The time samples are cut off" );
    const Int64 valuesOffset = (Int64) U64At( at );
    if ( valuesOffset < 8 || (UInt64) valuesOffset > m_size - at )
        return Fail( "The values of time samples point outside the file" );
    UInt64 valuesAt = at + (UInt64) valuesOffset;
    UInt64 valueCount = 0;
    if ( !ReadU64( valuesAt, valueCount ) || valueCount > ( m_size - valuesAt ) / 8 )
        return Fail( "The values of time samples are larger than the file" );

    GUCEF::vector< Float64 > times;
    const CUsdValueRep timesRep( timesBits );
    if ( CUsdCrateTypes::TYPE_DOUBLE_VECTOR == timesRep.GetType() && !timesRep.IsArray() )
    {
        UInt64 timesAt = timesRep.GetPayload();
        UInt64 timeCount = 0;
        if ( !ReadU64( timesAt, timeCount ) || timeCount > ( m_size - timesAt ) / 8 )
            return Fail( "The times of time samples are larger than the file" );
        for ( UInt64 i=0; i<timeCount; ++i, timesAt += 8 )
            times.push_back( DoubleBitsToDouble( U64At( timesAt ) ) );
    }
    else
    if ( CUsdCrateTypes::TYPE_DOUBLE == timesRep.GetType() && timesRep.IsArray() )
    {
        CUsdValue timeValues;
        if ( !UnpackArray( timesRep, timeValues ) )
            return false;
        for ( UInt32 i=0; i<timeValues.GetNumberCount(); ++i )
            times.push_back( timeValues.GetReal( i ) );
    }
    else
        return Fail( "The times of time samples are not a list of doubles" );
    if ( times.size() != valueCount )
        return Fail( "The time samples have " + CORE::UInt32ToString( (UInt32) times.size() ) + " times and " + CORE::UInt64ToString( valueCount ) + " values" );

    out.SetTimeSamples();
    for ( UInt64 i=0; i<valueCount; ++i, valuesAt += 8 )
    {
        const CUsdValueRep rep( U64At( valuesAt ) );
        CUsdValue value;
        if ( 0 == rep.GetType() || rep.GetType() > CUsdCrateTypes::MaxKnownType )
            return Fail( "A time sample has the unknown value type number " + CORE::UInt32ToString( rep.GetType() ) );
        if ( !UnpackValue( rep, value, depth + 1 ) )
            return false;
        out.AddTimeSample( times[ (size_t) i ], value );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadSpline( UInt64 position, CUsdValue& out, UInt32 depth )
{GUCEF_TRACE;

    UInt64 blobSize = 0;
    if ( !ReadU64( position, blobSize ) || !Need( position, blobSize ) )
        return Fail( "The data of a spline are larger than the file" );
    GUCEF::vector< UInt8 > blob( m_data + position, m_data + position + blobSize );
    position += blobSize;
    out.SetSpline( blob );
    UInt64 count = 0;
    if ( !ReadU64( position, count ) || count > ( m_size - position ) / 16 )
        return Fail( "The custom data of a spline are larger than the file" );
    for ( UInt64 i=0; i<count; ++i )
    {
        Float64 time = 0;
        CUsdValue customData;
        if ( !ReadDouble( position, time ) || !ReadDictionary( position, customData, depth ) )
            return false;
        out.AddSplineCustomData( time, customData );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::ReadRelocates( UInt64 position, CUsdValue& out )
{GUCEF_TRACE;

    UInt64 count = 0;
    if ( !ReadU64( position, count ) || count > ( m_size - position ) / 8 )
        return Fail( "The relocates are larger than the file" );
    out.SetRelocates();
    for ( UInt64 i=0; i<count; ++i )
    {
        UInt32 sourceIndex = 0, targetIndex = 0;
        CORE::CString source, target;
        if ( !ReadU32( position, sourceIndex ) || !ReadU32( position, targetIndex ) || !GetPath( sourceIndex, source ) || !GetPath( targetIndex, target ) )
            return false;
        out.AddRelocate( source, target );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdCrateReader::UnpackValue( const CUsdValueRep& rep, CUsdValue& out, UInt32 depth )
{GUCEF_TRACE;

    if ( depth > MaxValueDepth )
        return Fail( "Values are nested too deep" );
    const UInt32 type = rep.GetType();
    if ( 0 == type || type > CUsdCrateTypes::MaxKnownType )
        return Fail( "The value has the unknown type number " + CORE::UInt32ToString( type ) );
    if ( rep.IsArrayEdit() )
        return UnpackArrayEdit( rep, out, depth );
    if ( rep.IsArray() )
    {
        if ( !CUsdCrateTypes::SupportsArray( type ) )
            return Fail( CORE::CString( "The type " ) + CUsdCrateTypes::GetName( type ) + " is marked as an array but has no arrays" );
        return UnpackArray( rep, out );
    }

    CORE::CString text;
    UInt64 at = rep.GetPayload();
    CUsdValue::EScalarType scalar = CUsdValue::SCALAR_DOUBLE;
    CUsdValue::EShape shape = CUsdValue::SHAPE_SCALAR;
    UInt32 dimension = 1;
    if ( DescribeNumeric( type, scalar, shape, dimension ) )
    {
        if ( rep.IsInlined() )
            return UnpackInlinedNumeric( rep, out );
        out.SetNumeric( scalar, shape, dimension, false );
        return ReadNumericComponents( at, 1, out );
    }
    switch ( type )
    {
        case CUsdCrateTypes::TYPE_STRING:
            if ( !GetString( rep.GetInlinedBits(), text ) ) return false;
            out.SetString( CUsdValue::KIND_STRING, text );
            return true;
        case CUsdCrateTypes::TYPE_TOKEN:
            if ( !GetToken( rep.GetInlinedBits(), text ) ) return false;
            out.SetString( CUsdValue::KIND_TOKEN, text );
            return true;
        case CUsdCrateTypes::TYPE_ASSET_PATH:
            if ( !GetToken( rep.GetInlinedBits(), text ) ) return false;
            out.SetString( CUsdValue::KIND_ASSET_PATH, text );
            return true;
        case CUsdCrateTypes::TYPE_PATH_EXPRESSION:
        {
            UInt32 index = rep.GetInlinedBits();
            if ( !rep.IsInlined() && !ReadU32( at, index ) ) return false;
            if ( !GetString( index, text ) ) return false;
            out.SetString( CUsdValue::KIND_PATH_EXPRESSION, text );
            return true;
        }
        case CUsdCrateTypes::TYPE_SPECIFIER:
            out.SetEnumeration( CUsdValue::KIND_SPECIFIER, (Int32) rep.GetInlinedBits() );
            return true;
        case CUsdCrateTypes::TYPE_PERMISSION:
            out.SetEnumeration( CUsdValue::KIND_PERMISSION, (Int32) rep.GetInlinedBits() );
            return true;
        case CUsdCrateTypes::TYPE_VARIABILITY:
            // 2 is the legacy "config" variability, read as uniform
            out.SetEnumeration( CUsdValue::KIND_VARIABILITY, 2 == rep.GetInlinedBits() ? 1 : (Int32) rep.GetInlinedBits() );
            return true;
        case CUsdCrateTypes::TYPE_VALUE_BLOCK: out.SetBlock(); return true;
        case CUsdCrateTypes::TYPE_ANIMATION_BLOCK: out.SetAnimationBlock(); return true;
        case CUsdCrateTypes::TYPE_DICTIONARY:
            if ( rep.IsInlined() )
            {
                out.SetDictionary();
                return true;
            }
            return ReadDictionary( at, out, depth );
        case CUsdCrateTypes::TYPE_TOKEN_LIST_OP:
        case CUsdCrateTypes::TYPE_STRING_LIST_OP:
        case CUsdCrateTypes::TYPE_PATH_LIST_OP:
        case CUsdCrateTypes::TYPE_REFERENCE_LIST_OP:
        case CUsdCrateTypes::TYPE_INT_LIST_OP:
        case CUsdCrateTypes::TYPE_INT64_LIST_OP:
        case CUsdCrateTypes::TYPE_UINT_LIST_OP:
        case CUsdCrateTypes::TYPE_UINT64_LIST_OP:
        case CUsdCrateTypes::TYPE_UNREGISTERED_VALUE_LIST_OP:
        case CUsdCrateTypes::TYPE_PAYLOAD_LIST_OP:
            return ReadListOp( type, at, out, depth );
        case CUsdCrateTypes::TYPE_PATH_VECTOR:
        case CUsdCrateTypes::TYPE_TOKEN_VECTOR:
        case CUsdCrateTypes::TYPE_DOUBLE_VECTOR:
        case CUsdCrateTypes::TYPE_LAYER_OFFSET_VECTOR:
        case CUsdCrateTypes::TYPE_STRING_VECTOR:
            return ReadVector( type, at, out );
        case CUsdCrateTypes::TYPE_VARIANT_SELECTION_MAP: return ReadVariantSelections( at, out );
        case CUsdCrateTypes::TYPE_TIME_SAMPLES: return ReadTimeSamples( at, out, depth );
        case CUsdCrateTypes::TYPE_PAYLOAD: return ReadReference( at, true, out, depth );
        case CUsdCrateTypes::TYPE_VALUE:
        case CUsdCrateTypes::TYPE_UNREGISTERED_VALUE:
            return ReadNestedValue( at, out, depth );
        case CUsdCrateTypes::TYPE_RELOCATES: return ReadRelocates( at, out );
        case CUsdCrateTypes::TYPE_SPLINE: return ReadSpline( at, out, depth );
        default:
            return Fail( CORE::CString( "The type " ) + CUsdCrateTypes::GetName( type ) + " is not handled" );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
