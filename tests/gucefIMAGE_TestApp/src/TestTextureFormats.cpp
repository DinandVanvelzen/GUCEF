/*
 *  gucefIMAGE_TestApp: Test application for the gucefIMAGE module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#include "TestTextureFormats.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const TextureFormatsPluginGroup = "textureformattests";

/*-------------------------------------------------------------------------*/

bool
LoadImagePlugin( const CORE::CString& pluginName )
{
    CORE::CPluginMetaData pluginMetaData;
    pluginMetaData.SetPluginType( "GucefImageCodecPlugin" );
    pluginMetaData.SetFullModulePath( "$MODULEDIR$" );
    pluginMetaData.SetModuleFilename( pluginName );
    pluginMetaData.SetAltModuleFilename( pluginName + "_d" );
    pluginMetaData.SetAllLinkBackModules( "gucefCORE,gucefIMAGE" );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( pluginMetaData, TextureFormatsPluginGroup, true, true );
}

/*-------------------------------------------------------------------------*/

void
PutU8( CORE::CDynamicBuffer& buffer, UInt32 value )
{
    const UInt8 byte = (UInt8) value;
    buffer.Append( &byte, 1 );
}

/*-------------------------------------------------------------------------*/

void
PutU16( CORE::CDynamicBuffer& buffer, UInt32 value, bool isBigEndian )
{
    const UInt8 bytes[ 2 ] = { (UInt8) ( isBigEndian ? value >> 8 : value ), (UInt8) ( isBigEndian ? value : value >> 8 ) };
    buffer.Append( bytes, 2 );
}

/*-------------------------------------------------------------------------*/

void
PutU32( CORE::CDynamicBuffer& buffer, UInt32 value, bool isBigEndian )
{
    PutU16( buffer, isBigEndian ? value >> 16 : value, isBigEndian );
    PutU16( buffer, isBigEndian ? value : value >> 16, isBigEndian );
}

/*-------------------------------------------------------------------------*/

void
PutU64( CORE::CDynamicBuffer& buffer, UInt64 value )
{
    PutU32( buffer, (UInt32) value, false );
    PutU32( buffer, (UInt32) ( value >> 32 ), false );
}

/*-------------------------------------------------------------------------*/

void
PutText( CORE::CDynamicBuffer& buffer, const char* text )
{
    buffer.Append( text, (UInt32) strlen( text ) );
}

/*-------------------------------------------------------------------------*/

/** The pixels of a test picture: 4 bytes a pixel, red, green, blue and alpha, the top row first. Noise or a gradient */
struct SReference
{
    UInt32 width;
    UInt32 height;
    CORE::CDynamicBuffer rgba;

    SReference( UInt32 w, UInt32 h, bool noise, UInt32 seed = 0 )
        : width( w )
        , height( h )
    {
        rgba.SetDataSize( w * h * 4 );
        UInt8* data = static_cast< UInt8* >( rgba.GetBufferPtr() );
        UInt32 state = 99991 + seed * 7919;
        for ( UInt32 y=0; y<h; ++y )
        {
            for ( UInt32 x=0; x<w; ++x )
            {
                UInt8* p = data + ( y * w + x ) * 4;
                if ( noise )
                {
                    for ( UInt32 c=0; c<4; ++c )
                    {
                        state = state * 1664525u + 1013904223u;
                        p[ c ] = (UInt8) ( state >> 24 );
                    }
                }
                else
                {
                    p[ 0 ] = (UInt8) ( 20 + x * 50 + y );
                    p[ 1 ] = (UInt8) ( 200 - y * 60 + x );
                    p[ 2 ] = (UInt8) ( 10 + x * 30 + y * 40 );
                    p[ 3 ] = (UInt8) ( 255 - x * 20 - y * 30 );
                }
            }
        }
    }

    const UInt8* Pixel( UInt32 x, UInt32 y ) const { return static_cast< const UInt8* >( rgba.GetConstBufferPtr() ) + ( y * width + x ) * 4; }
};

/*-------------------------------------------------------------------------*/

/** The loaded picture has the pixels of the reference: the alpha only if 'hasAlpha', each channel within 'tolerance' */
bool
MatchesReference( const IMAGE::CImage& image, const SReference& reference, bool hasAlpha, UInt32 tolerance )
{
    if ( 1 != image.GetFrameCount() || image.GetMipmapLevels( 0 ) < 1 )
        return false;
    const IMAGE::CPixelMap& picture = *image.GetPixelMap( 0, 0 );
    if ( reference.width != picture.GetWidthInPixels() || reference.height != picture.GetHeightInPixels() || GUCEF::DATATYPE_UINT8 != picture.GetPixelComponentDataType() )
        return false;
    UInt32 channels = 0;
    bool swapped = false;
    switch ( picture.GetPixelStorageFormat() )
    {
        case IMAGE::PSF_BGR : swapped = true; channels = 3; break;
        case IMAGE::PSF_RGB : channels = 3; break;
        case IMAGE::PSF_BGRA : swapped = true; channels = 4; break;
        case IMAGE::PSF_RGBA : channels = 4; break;
        default : return false;
    }
    if ( hasAlpha && 4 != channels )
        return false;
    const UInt8* data = static_cast< const UInt8* >( picture.GetDataPtr() );
    for ( UInt32 y=0; y<reference.height; ++y )
    {
        for ( UInt32 x=0; x<reference.width; ++x )
        {
            const UInt8* p = data + ( (UInt64) y * reference.width + x ) * channels;
            const UInt8* e = reference.Pixel( x, y );
            for ( UInt32 c=0; c<( hasAlpha ? 4u : 3u ); ++c )
            {
                const UInt32 index = swapped && c < 3 ? 2 - c : c;
                const UInt32 difference = p[ index ] > e[ c ] ? p[ index ] - e[ c ] : e[ c ] - p[ index ];
                if ( difference > tolerance )
                    return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
LoadAs( const CORE::CDynamicBuffer& file, const char* type, IMAGE::CImage& image )
{
    CORE::CDynamicBuffer copy( file );
    CORE::CDynamicBufferAccess access( &copy, false );
    return image.Load( access, type, true, false ) && 1 == image.GetFrameCount() && image.GetMipmapLevels( 0 ) >= 1;
}

/*-------------------------------------------------------------------------*/

/** One 8 bit sample as the 16 bit value that has the same colour */
UInt32
Widen( UInt8 value )
{
    return ( (UInt32) value << 8 ) | value;
}

/*-------------------------------------------------------------------------*/

/** The loaded picture has 16 bit channels that hold the reference widened to 16 bits */
bool
MatchesReference16( const IMAGE::CImage& image, const SReference& reference, UInt32 channelCount )
{
    if ( 1 != image.GetFrameCount() || image.GetMipmapLevels( 0 ) < 1 )
        return false;
    const IMAGE::CPixelMap& picture = *image.GetPixelMap( 0, 0 );
    if ( reference.width != picture.GetWidthInPixels() || reference.height != picture.GetHeightInPixels() || GUCEF::DATATYPE_LE_UINT16 != picture.GetPixelComponentDataType() )
        return false;
    if ( ( 3 == channelCount && IMAGE::PSF_RGB != picture.GetPixelStorageFormat() ) || ( 4 == channelCount && IMAGE::PSF_RGBA != picture.GetPixelStorageFormat() ) )
        return false;
    const UInt16* data = static_cast< const UInt16* >( picture.GetDataPtr() );
    for ( UInt32 y=0; y<reference.height; ++y )
    {
        for ( UInt32 x=0; x<reference.width; ++x )
        {
            for ( UInt32 c=0; c<channelCount; ++c )
            {
                if ( data[ ( (UInt64) y * reference.width + x ) * channelCount + c ] != Widen( reference.Pixel( x, y )[ c ] ) )
                    return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Compresses with the codec of the compression family of the registry, as 'type' ( "zlib" ) names it */
bool
Compress( const char* type, const UInt8* data, UInt32 size, CORE::CDynamicBuffer& compressed )
{
    CORE::CCodecRegistry::TICodecPtrVector codecs;
    if ( !CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, type, codecs ) || codecs.empty() )
        return false;
    CORE::CDynamicBuffer copy;
    copy.Append( data, size );
    CORE::CDynamicBufferAccess source( &copy, false );
    compressed.Clear( true );
    CORE::CDynamicBufferAccess destination( &compressed, false );
    return codecs.front()->Encode( source, destination );
}

/*-------------------------------------------------------------------------*/

bool
LoadCompressionPlugin( const char* name )
{
    CORE::CPluginMetaData metaData;
    metaData.SetFullModulePath( CORE::RelativePath( "$MODULEDIR$" ) );
    metaData.SetPluginType( "GucefStandardCodecPlugin" );
    metaData.SetModuleFilename( name );
    CORE::CPluginControl& plugins = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( plugins.AddPluginMetaData( metaData, TextureFormatsPluginGroup, true ) )
        return true;
    metaData.SetModuleFilename( CORE::CString( name ) + "_d" );
    return plugins.AddPluginMetaData( metaData, TextureFormatsPluginGroup, true );
}

/*-------------------------------------------------------------------------*/

/** PackBits: runs of 2 or more equal bytes as ( 1 - count, byte ), the rest as ( count - 1, bytes ), at most 128 bytes a packet */
void
PackBits( const UInt8* data, UInt32 size, CORE::CDynamicBuffer& out )
{
    UInt32 i = 0;
    while ( i < size )
    {
        UInt32 run = 1;
        while ( i + run < size && run < 128 && data[ i + run ] == data[ i ] )
            ++run;
        if ( run >= 2 )
        {
            PutU8( out, 257 - run );
            PutU8( out, data[ i ] );
            i += run;
        }
        else
        {
            UInt32 literal = 1;
            while ( i + literal < size && literal < 128 && !( i + literal + 1 < size && data[ i + literal ] == data[ i + literal + 1 ] ) )
                ++literal;
            PutU8( out, literal - 1 );
            out.Append( data + i, literal );
            i += literal;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Writes codes of changing width, the first bit of a code the most significant */
struct SBitWriter
{
    CORE::CDynamicBuffer& out;
    UInt32 accumulator;
    UInt32 bitCount;

    explicit SBitWriter( CORE::CDynamicBuffer& buffer ) : out( buffer ), accumulator( 0 ), bitCount( 0 ) {}

    void Write( UInt32 code, UInt32 width )
    {
        accumulator = ( accumulator << width ) | code;
        bitCount += width;
        while ( bitCount >= 8 )
        {
            PutU8( out, ( accumulator >> ( bitCount - 8 ) ) & 0xFF );
            bitCount -= 8;
        }
        accumulator &= ( 1u << bitCount ) - 1;
    }

    void Flush( void )
    {
        if ( bitCount > 0 )
            PutU8( out, ( accumulator << ( 8 - bitCount ) ) & 0xFF );
        bitCount = 0;
    }
};

/*-------------------------------------------------------------------------*/

/** The width of the codes after the table has 'next' entries: it grows one code before the entry that needs the wider codes, as the decoder is a code behind */
UInt32
LzwWidth( UInt32 next )
{
    if ( next > 2047 )
        return 12;
    if ( next > 1023 )
        return 11;
    if ( next > 511 )
        return 10;
    return 9;
}

/*-------------------------------------------------------------------------*/

/** The LZW of TIFF: codes of 9 to 12 bits, clear code 256 and end code 257, the table is reset when it is full */
void
LzwTiff( const UInt8* data, UInt32 size, CORE::CDynamicBuffer& out )
{
    SBitWriter writer( out );
    // the code of ( code of the prefix, next byte ) is at the index ( prefix << 8 ) | byte, 0 for a string that has none
    CORE::CDynamicBuffer table;
    table.SetDataSize( 4096 * 256 * sizeof( UInt16 ) );
    UInt16* codes = static_cast< UInt16* >( table.GetBufferPtr() );
    memset( codes, 0, table.GetDataSize() );
    UInt32 next = 258;
    UInt32 width = 9;
    writer.Write( 256, width );
    if ( size > 0 )
    {
        UInt32 current = data[ 0 ];
        for ( UInt32 i=1; i<size; ++i )
        {
            const UInt32 key = ( current << 8 ) | data[ i ];
            if ( 0 != codes[ key ] )
            {
                current = codes[ key ];
                continue;
            }
            writer.Write( current, width );
            codes[ key ] = (UInt16) next++;
            if ( next >= 4094 )
            {
                writer.Write( 256, width );
                memset( codes, 0, table.GetDataSize() );
                next = 258;
            }
            width = LzwWidth( next );
            current = data[ i ];
        }
        writer.Write( current, width );
        // the decoder adds an entry for this last code too
        ++next;
        if ( next >= 4094 )
        {
            writer.Write( 256, width );
            next = 258;
        }
        width = LzwWidth( next );
    }
    writer.Write( 257, width );
    writer.Flush();
}

/*-------------------------------------------------------------------------*/

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A Truevision TGA file of the reference in the pixel size and the coding the arguments ask for: 16 bits are 1:5:5:5 */
static void
MakeTga( CORE::CDynamicBuffer& file, const SReference& reference, UInt32 bits, bool isRle, bool isTopDown )
{GUCEF_TRACE;

    file.Clear();
    PutU8( file, 0 );                                                   // no image id
    PutU8( file, 0 );                                                   // no colour map
    PutU8( file, isRle ? 10 : 2 );                                      // true colour
    PutU16( file, 0, false ); PutU16( file, 0, false ); PutU8( file, 0 );
    PutU16( file, 0, false ); PutU16( file, 0, false );                 // origin
    PutU16( file, reference.width, false ); PutU16( file, reference.height, false );
    PutU8( file, bits );
    PutU8( file, ( 32 == bits ? 8 : ( 16 == bits ? 1 : 0 ) ) | ( isTopDown ? 0x20 : 0 ) );
    const UInt32 bytes = bits / 8;
    for ( UInt32 row=0; row<reference.height; ++row )
    {
        const UInt32 y = isTopDown ? row : reference.height - 1 - row;
        UInt8 pixel[ 4 ];
        for ( UInt32 x=0; x<reference.width; ++x )
        {
            const UInt8* c = reference.Pixel( x, y );
            if ( 16 == bits )
            {
                const UInt32 v = ( ( c[ 3 ] >= 128 ? 1u : 0u ) << 15 ) | ( ( c[ 0 ] >> 3 ) << 10 ) | ( ( c[ 1 ] >> 3 ) << 5 ) | ( c[ 2 ] >> 3 );
                pixel[ 0 ] = (UInt8) v;
                pixel[ 1 ] = (UInt8) ( v >> 8 );
            }
            else
            {
                pixel[ 0 ] = c[ 2 ]; pixel[ 1 ] = c[ 1 ]; pixel[ 2 ] = c[ 0 ]; pixel[ 3 ] = c[ 3 ];
            }
            if ( !isRle )
            {
                file.Append( pixel, bytes );
            }
            else
            {
                // a pair of equal neighbours is a run packet of 2, any other pixel a raw packet of 1
                const UInt8* next = x + 1 < reference.width ? reference.Pixel( x + 1, y ) : GUCEF_NULL;
                if ( GUCEF_NULL != next && 0 == memcmp( c, next, 4 ) )
                {
                    PutU8( file, 0x80 | 1 );
                    file.Append( pixel, bytes );
                    ++x;
                }
                else
                {
                    PutU8( file, 0 );
                    file.Append( pixel, bytes );
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
TestTga( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture formats: TGA files of 16, 24 and 32 bits, raw and run length coded, either row order" )
        GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
        try
        {
            ASSERT_TRUE( LoadImagePlugin( "imgpluginFreeImage" ) );
            SReference gradient( 9, 5, false );
            SReference noise( 11, 7, true );
            for ( UInt32 variant=0; variant<16; ++variant )
            {
                const SReference& reference = ( variant & 8 ) ? noise : gradient;
                const UInt32 bits = ( variant & 1 ) ? 32 : 24;
                CORE::CDynamicBuffer file;
                MakeTga( file, reference, bits, 0 != ( variant & 2 ), 0 != ( variant & 4 ) );
                IMAGE::CImage image;
                ASSERT_TRUE( LoadAs( file, "tga", image ) );
                ASSERT_TRUE( MatchesReference( image, reference, 32 == bits, 0 ) );
            }

            // a changed pixel is not the picture of the reference
            CORE::CDynamicBuffer damaged;
            MakeTga( damaged, gradient, 24, false, true );
            static_cast< UInt8* >( damaged.GetBufferPtr() )[ 18 + 10 ] ^= 0x40;
            IMAGE::CImage damagedImage;
            ASSERT_TRUE( LoadAs( damaged, "tga", damagedImage ) );
            ASSERT_FALSE( MatchesReference( damagedImage, gradient, false, 0 ) );

            // the runs: equal neighbours are coded as a run
            SReference flat( 8, 2, false );
            UInt8* flatData = static_cast< UInt8* >( flat.rgba.GetBufferPtr() );
            for ( UInt32 i=0; i<8 * 2; i+=2 )
                memcpy( flatData + ( i + 1 ) * 4, flatData + i * 4, 4 );
            CORE::CDynamicBuffer runFile;
            MakeTga( runFile, flat, 32, true, true );
            IMAGE::CImage runImage;
            ASSERT_TRUE( LoadAs( runFile, "tga", runImage ) );
            ASSERT_TRUE( MatchesReference( runImage, flat, true, 0 ) );

            // 1:5:5:5, the alpha is one bit
            SReference small( 6, 4, false );
            CORE::CDynamicBuffer file16;
            MakeTga( file16, small, 16, false, true );
            IMAGE::CImage image16;
            ASSERT_TRUE( LoadAs( file16, "tga", image16 ) );
            ASSERT_TRUE( MatchesReference( image16, small, false, 8 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The value of a pixel of the picture of the float formats: the bytes of a Radiance RGBE pixel with the exponent 136 are the value */
static UInt8
HdrByte( UInt32 x, UInt32 y, UInt32 channel )
{
    return (UInt8) ( 100 + ( x * 7 + y * 13 + channel * 29 ) % 150 );
}

/*-------------------------------------------------------------------------*/

/** A Radiance file. The coded variant has runs of equal bytes in the right half of every row and distinct bytes in the left */
static void
MakeHdr( CORE::CDynamicBuffer& file, UInt32 width, UInt32 height, bool isRle )
{GUCEF_TRACE;

    file.Clear();
    PutText( file, "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y " );
    PutText( file, CORE::UInt32ToString( height ).C_String() );
    PutText( file, " +X " );
    PutText( file, CORE::UInt32ToString( width ).C_String() );
    PutText( file, "\n" );
    for ( UInt32 y=0; y<height; ++y )
    {
        if ( !isRle )
        {
            for ( UInt32 x=0; x<width; ++x )
            {
                PutU8( file, HdrByte( x, y, 0 ) );
                PutU8( file, HdrByte( x, y, 1 ) );
                PutU8( file, HdrByte( x, y, 2 ) );
                PutU8( file, 136 );
            }
            continue;
        }
        PutU8( file, 2 );
        PutU8( file, 2 );
        PutU8( file, width >> 8 );
        PutU8( file, width & 0xFF );
        for ( UInt32 channel=0; channel<4; ++channel )
        {
            UInt8 row[ 256 ];
            for ( UInt32 x=0; x<width; ++x )
                row[ x ] = 3 == channel ? 136 : HdrByte( x < width / 2 ? x : width / 2, y, channel );
            const UInt32 literal = width / 2;
            PutU8( file, literal );                             // a literal packet of distinct bytes
            file.Append( row, literal );
            PutU8( file, 128 + ( width - literal ) );           // a run
            PutU8( file, row[ literal ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
TestHdr( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture formats: Radiance HDR files, flat and run length coded, read as float pictures" )
        GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
        try
        {
            ASSERT_TRUE( LoadImagePlugin( "imgpluginFreeImage" ) );
            for ( UInt32 variant=0; variant<2; ++variant )
            {
                const UInt32 width = 0 == variant ? 5 : 16;
                const UInt32 height = 3;
                CORE::CDynamicBuffer file;
                MakeHdr( file, width, height, 1 == variant );
                IMAGE::CImage image;
                ASSERT_TRUE( LoadAs( file, "hdr", image ) );
                const IMAGE::CPixelMap& picture = *image.GetPixelMap( 0, 0 );
                ASSERT_TRUE( width == picture.GetWidthInPixels() && height == picture.GetHeightInPixels() );
                ASSERT_TRUE( GUCEF::DATATYPE_LE_FLOAT32 == picture.GetPixelComponentDataType() && IMAGE::PSF_RGB == picture.GetPixelStorageFormat() );
                const Float32* data = static_cast< const Float32* >( picture.GetDataPtr() );
                for ( UInt32 y=0; y<height; ++y )
                {
                    for ( UInt32 x=0; x<width; ++x )
                    {
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            const UInt32 sourceX = 1 == variant && x >= width / 2 ? width / 2 : x;
                            const Float32 expected = (Float32) HdrByte( sourceX, y, c );
                            const Float32 value = data[ ( y * width + x ) * 3 + c ];
                            // an RGBE byte is read as that value or the middle of its step
                            ASSERT_TRUE( value > expected - 0.6f && value < expected + 0.6f );
                        }
                    }
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The value of channel 0..3 ( red, green, blue, alpha ) of a pixel of the EXR pictures: exact in a half */
static Float32
ExrValue( UInt32 x, UInt32 y, UInt32 channel, bool isSmooth )
{
    return (Float32) ( y + 1 ) * 0.5f + (Float32) channel * 0.25f + ( isSmooth ? ( 3 == x ? 1.0f : 0.0f ) : (Float32) ( x % 5 ) * 0.125f );
}

/*-------------------------------------------------------------------------*/

// plain data: the layout of a file that the writer makes
struct SExrFile
{
    UInt32 width;
    UInt32 height;
    bool hasAlpha;
    bool isFloat;               /**< 32 bit floats, else halves */
    UInt32 compression;         /**< 0 none, 2 zip a line, 3 zip 16 lines */
    bool isTiled;
    bool isSmooth;

    SExrFile( void ) : width( 6 ), height( 5 ), hasAlpha( true ), isFloat( false ), compression( 0 ), isTiled( false ), isSmooth( false ) {}
};

/*-------------------------------------------------------------------------*/

static void
PutExrAttribute( CORE::CDynamicBuffer& file, const char* name, const char* type, const CORE::CDynamicBuffer& value )
{GUCEF_TRACE;

    PutText( file, name ); PutU8( file, 0 );
    PutText( file, type ); PutU8( file, 0 );
    PutU32( file, value.GetDataSize(), false );
    file.Append( value );
}

/*-------------------------------------------------------------------------*/

/** The bytes of the pixels x0..x1 of the rows y0..y1 as the format has them: a row at a time, each row a channel at a time ( alphabetical: A, B, G, R ) */
static void
ExrPixels( const SExrFile& exr, UInt32 x0, UInt32 x1, UInt32 y0, UInt32 y1, CORE::CDynamicBuffer& out )
{GUCEF_TRACE;

    static const UInt32 order[ 4 ] = { 3, 2, 1, 0 };
    for ( UInt32 y=y0; y<=y1; ++y )
    {
        for ( UInt32 o=exr.hasAlpha ? 0 : 1; o<4; ++o )
        {
            for ( UInt32 x=x0; x<=x1; ++x )
            {
                const Float32 value = ExrValue( x, y, order[ o ], exr.isSmooth );
                if ( exr.isFloat )
                {
                    UInt32 bits;
                    memcpy( &bits, &value, 4 );
                    PutU32( out, bits, false );
                }
                else
                    PutU16( out, MATH::CFloat16::FromFloat32( value ).GetBits(), false );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The compression of ZIP: the bytes ordered even ones first, then the differences of neighbours, then a zlib stream */
static bool
ExrZip( const CORE::CDynamicBuffer& raw, CORE::CDynamicBuffer& packed )
{GUCEF_TRACE;

    const UInt32 size = raw.GetDataSize();
    const UInt8* source = static_cast< const UInt8* >( raw.GetConstBufferPtr() );
    CORE::CDynamicBuffer reordered;
    reordered.SetDataSize( size );
    UInt8* t = static_cast< UInt8* >( reordered.GetBufferPtr() );
    for ( UInt32 i=0; i<size; ++i )
        t[ ( i & 1 ) ? ( size + 1 ) / 2 + i / 2 : i / 2 ] = source[ i ];
    UInt32 previous = size > 0 ? t[ 0 ] : 0;
    for ( UInt32 i=1; i<size; ++i )
    {
        const UInt32 current = t[ i ];
        t[ i ] = (UInt8) ( current - previous + 128 );
        previous = current;
    }
    if ( !Compress( "zlib", t, size, packed ) )
        return false;
    return packed.GetDataSize() < size;         // otherwise the data is stored as it is
}

/*-------------------------------------------------------------------------*/

static bool
MakeExr( CORE::CDynamicBuffer& file, const SExrFile& exr )
{GUCEF_TRACE;

    file.Clear();
    PutU32( file, 20000630, false );
    PutU32( file, 2 | ( exr.isTiled ? 0x200 : 0 ), false );

    CORE::CDynamicBuffer value;
    static const char* const names[ 4 ] = { "A", "B", "G", "R" };
    for ( UInt32 i=exr.hasAlpha ? 0 : 1; i<4; ++i )
    {
        PutText( value, names[ i ] ); PutU8( value, 0 );
        PutU32( value, exr.isFloat ? 2 : 1, false );
        PutU32( value, 0, false );                      // not perceptually linear, and three reserved bytes
        PutU32( value, 1, false ); PutU32( value, 1, false );
    }
    PutU8( value, 0 );
    PutExrAttribute( file, "channels", "chlist", value );

    value.Clear();
    PutU8( value, exr.compression );
    PutExrAttribute( file, "compression", "compression", value );

    value.Clear();
    PutU32( value, 0, false ); PutU32( value, 0, false ); PutU32( value, exr.width - 1, false ); PutU32( value, exr.height - 1, false );
    PutExrAttribute( file, "dataWindow", "box2i", value );
    PutExrAttribute( file, "displayWindow", "box2i", value );

    value.Clear();
    PutU8( value, 0 );
    PutExrAttribute( file, "lineOrder", "lineOrder", value );

    value.Clear();
    PutU32( value, 0x3F800000, false );
    PutExrAttribute( file, "pixelAspectRatio", "float", value );
    PutExrAttribute( file, "screenWindowWidth", "float", value );

    value.Clear();
    PutU32( value, 0, false ); PutU32( value, 0, false );
    PutExrAttribute( file, "screenWindowCenter", "v2f", value );

    const UInt32 tileSize = 4;
    if ( exr.isTiled )
    {
        value.Clear();
        PutU32( value, tileSize, false ); PutU32( value, tileSize, false );
        PutU8( value, 0 );                              // one level
        PutExrAttribute( file, "tiles", "tiledesc", value );
    }
    PutU8( file, 0 );                                   // the end of the header

    // the chunks: lines for the scanline files, tiles for the tiled
    CORE::CDynamicBuffer chunks[ 64 ];
    UInt32 chunkCount = 0;
    if ( exr.isTiled )
    {
        const UInt32 tilesX = ( exr.width + tileSize - 1 ) / tileSize;
        const UInt32 tilesY = ( exr.height + tileSize - 1 ) / tileSize;
        for ( UInt32 ty=0; ty<tilesY; ++ty )
        {
            for ( UInt32 tx=0; tx<tilesX; ++tx )
            {
                CORE::CDynamicBuffer pixels;
                const UInt32 x1 = ( tx + 1 ) * tileSize < exr.width ? ( tx + 1 ) * tileSize - 1 : exr.width - 1;
                const UInt32 y1 = ( ty + 1 ) * tileSize < exr.height ? ( ty + 1 ) * tileSize - 1 : exr.height - 1;
                ExrPixels( exr, tx * tileSize, x1, ty * tileSize, y1, pixels );
                CORE::CDynamicBuffer& chunk = chunks[ chunkCount++ ];
                PutU32( chunk, tx, false ); PutU32( chunk, ty, false ); PutU32( chunk, 0, false ); PutU32( chunk, 0, false );
                PutU32( chunk, pixels.GetDataSize(), false );
                chunk.Append( pixels );
            }
        }
    }
    else
    {
        const UInt32 linesPerBlock = 3 == exr.compression ? 16 : 1;
        for ( UInt32 y=0; y<exr.height; y+=linesPerBlock )
        {
            CORE::CDynamicBuffer pixels;
            const UInt32 last = y + linesPerBlock - 1 < exr.height ? y + linesPerBlock - 1 : exr.height - 1;
            ExrPixels( exr, 0, exr.width - 1, y, last, pixels );
            CORE::CDynamicBuffer& chunk = chunks[ chunkCount++ ];
            PutU32( chunk, y, false );
            if ( 0 != exr.compression )
            {
                CORE::CDynamicBuffer packed;
                if ( ExrZip( pixels, packed ) )
                {
                    PutU32( chunk, packed.GetDataSize(), false );
                    chunk.Append( packed );
                    continue;
                }
                if ( 0 == packed.GetDataSize() )
                    return false;                       // no zlib codec
            }
            PutU32( chunk, pixels.GetDataSize(), false );
            chunk.Append( pixels );
        }
    }
    UInt64 offset = file.GetDataSize() + 8 * chunkCount;
    for ( UInt32 i=0; i<chunkCount; ++i )
    {
        PutU64( file, offset );
        offset += chunks[ i ].GetDataSize();
    }
    for ( UInt32 i=0; i<chunkCount; ++i )
        file.Append( chunks[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

static void
TestExr( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture formats: OpenEXR files with half and float channels, scanlines, tiles and ZIP compression, read as float pictures" )
        GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
        try
        {
            ASSERT_TRUE( LoadImagePlugin( "imgpluginFreeImage" ) );
            ASSERT_TRUE( LoadCompressionPlugin( "codecspluginZLIB" ) );
            for ( UInt32 variant=0; variant<10; ++variant )
            {
                SExrFile exr;
                exr.hasAlpha = 0 == ( variant & 1 );
                exr.isFloat = 0 != ( variant & 2 );
                exr.isTiled = 4 == ( variant & 12 );
                exr.compression = 8 == ( variant & 12 ) ? 2 : 0;
                if ( 9 == variant || 8 == variant )
                {
                    exr.compression = 9 == variant ? 3 : 2;
                    exr.width = 24;
                    exr.height = 20;
                    exr.isSmooth = true;
                }
                CORE::CDynamicBuffer file;
                ASSERT_TRUE( MakeExr( file, exr ) );
                if ( 0 != exr.compression )
                {
                    // the chunks are smaller than their pixels: they are compressed
                    SExrFile plain( exr );
                    plain.compression = 0;
                    CORE::CDynamicBuffer plainFile;
                    ASSERT_TRUE( MakeExr( plainFile, plain ) );
                    ASSERT_TRUE( file.GetDataSize() < plainFile.GetDataSize() );
                }
                IMAGE::CImage image;
                ASSERT_TRUE( LoadAs( file, "exr", image ) );
                const IMAGE::CPixelMap& picture = *image.GetPixelMap( 0, 0 );
                ASSERT_TRUE( exr.width == picture.GetWidthInPixels() && exr.height == picture.GetHeightInPixels() );
                ASSERT_TRUE( GUCEF::DATATYPE_LE_FLOAT32 == picture.GetPixelComponentDataType() );
                ASSERT_TRUE( ( exr.hasAlpha ? IMAGE::PSF_RGBA : IMAGE::PSF_RGB ) == picture.GetPixelStorageFormat() );
                const UInt32 channels = exr.hasAlpha ? 4 : 3;
                const Float32* data = static_cast< const Float32* >( picture.GetDataPtr() );
                bool same = true;
                for ( UInt32 y=0; y<exr.height; ++y )
                    for ( UInt32 x=0; x<exr.width; ++x )
                        for ( UInt32 c=0; c<channels; ++c )
                            same = same && ExrValue( x, y, c, exr.isSmooth ) == data[ ( y * exr.width + x ) * channels + c ];
                ASSERT_TRUE( same );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A Photoshop file of the reference: 8 or 16 bits a channel, 1, 3 or 4 channels, raw or coded with PackBits */
static void
MakePsd( CORE::CDynamicBuffer& file, const SReference& reference, UInt32 depth, UInt32 channels, bool isRle )
{GUCEF_TRACE;

    file.Clear();
    PutText( file, "8BPS" );
    PutU16( file, 1, true );
    PutU32( file, 0, true ); PutU16( file, 0, true );               // reserved
    PutU16( file, channels, true );
    PutU32( file, reference.height, true );
    PutU32( file, reference.width, true );
    PutU16( file, depth, true );
    PutU16( file, 1 == channels ? 1 : 3, true );                    // greyscale or RGB
    PutU32( file, 0, true );                                        // no colour mode data
    PutU32( file, 0, true );                                        // no image resources
    PutU32( file, 0, true );                                        // no layers
    PutU16( file, isRle ? 1 : 0, true );

    // planes: a channel at a time, a row at a time
    CORE::CDynamicBuffer rows[ 4 * 64 ];
    for ( UInt32 c=0; c<channels; ++c )
    {
        for ( UInt32 y=0; y<reference.height; ++y )
        {
            CORE::CDynamicBuffer plain;
            for ( UInt32 x=0; x<reference.width; ++x )
            {
                const UInt8 sample = reference.Pixel( x, y )[ c ];
                if ( 16 == depth )
                    PutU16( plain, Widen( sample ), true );
                else
                    PutU8( plain, sample );
            }
            if ( isRle )
                PackBits( static_cast< const UInt8* >( plain.GetConstBufferPtr() ), plain.GetDataSize(), rows[ c * 64 + y ] );
            else
                rows[ c * 64 + y ] = plain;
        }
    }
    if ( isRle )
    {
        for ( UInt32 c=0; c<channels; ++c )
            for ( UInt32 y=0; y<reference.height; ++y )
                PutU16( file, rows[ c * 64 + y ].GetDataSize(), true );
    }
    for ( UInt32 c=0; c<channels; ++c )
        for ( UInt32 y=0; y<reference.height; ++y )
            file.Append( rows[ c * 64 + y ] );
}

/*-------------------------------------------------------------------------*/

static void
TestPsd( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture formats: Photoshop files of 8 and 16 bits a channel, raw and PackBits coded, grey, RGB and RGB with alpha" )
        GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
        try
        {
            ASSERT_TRUE( LoadImagePlugin( "imgpluginFreeImage" ) );
            SReference gradient( 9, 6, false );
            SReference noise( 10, 7, true, 3 );
            for ( UInt32 variant=0; variant<8; ++variant )
            {
                const SReference& reference = ( variant & 4 ) ? noise : gradient;
                const bool isRle = 0 != ( variant & 1 );
                const UInt32 channels = ( variant & 2 ) ? 4 : 3;
                CORE::CDynamicBuffer file;
                MakePsd( file, reference, 8, channels, isRle );
                IMAGE::CImage image;
                ASSERT_TRUE( LoadAs( file, "psd", image ) );
                ASSERT_TRUE( MatchesReference( image, reference, 4 == channels, 0 ) );
            }

            SReference small( 7, 5, false );
            for ( UInt32 variant=0; variant<2; ++variant )
            {
                CORE::CDynamicBuffer file;
                MakePsd( file, small, 16, 3, 1 == variant );
                IMAGE::CImage image;
                ASSERT_TRUE( LoadAs( file, "psd", image ) );
                ASSERT_TRUE( MatchesReference16( image, small, 3 ) );
            }

            CORE::CDynamicBuffer grey;
            MakePsd( grey, small, 8, 1, false );
            IMAGE::CImage greyImage;
            ASSERT_TRUE( LoadAs( grey, "psd", greyImage ) );
            ASSERT_TRUE( 7 == greyImage.GetPixelMap( 0, 0 )->GetWidthInPixels() && 5 == greyImage.GetPixelMap( 0, 0 )->GetHeightInPixels() );
            const UInt8* greyData = static_cast< const UInt8* >( greyImage.GetPixelMap( 0, 0 )->GetDataPtr() );
            bool greyOk = GUCEF::DATATYPE_UINT8 == greyImage.GetPixelMap( 0, 0 )->GetPixelComponentDataType();
            const UInt32 greyChannels = greyImage.GetPixelMap( 0, 0 )->GetTotalSizeInBytes() / ( 7 * 5 );
            for ( UInt32 y=0; greyOk && y<5; ++y )
                for ( UInt32 x=0; greyOk && x<7; ++x )
                    greyOk = greyData[ ( y * 7 + x ) * greyChannels ] == small.Pixel( x, y )[ 0 ];
            ASSERT_TRUE( greyOk );

            // a changed sample is not the picture of the reference
            CORE::CDynamicBuffer damaged;
            MakePsd( damaged, gradient, 8, 3, false );
            static_cast< UInt8* >( damaged.GetBufferPtr() )[ damaged.GetDataSize() - 5 ] ^= 0x20;
            IMAGE::CImage damagedImage;
            ASSERT_TRUE( LoadAs( damaged, "psd", damagedImage ) );
            ASSERT_FALSE( MatchesReference( damagedImage, gradient, false, 0 ) );

            // a file that stops early is not read
            CORE::CDynamicBuffer cut;
            MakePsd( cut, small, 8, 3, false );
            cut.SetDataSize( cut.GetDataSize() - 20 );
            IMAGE::CImage cutImage;
            CORE::CDynamicBufferAccess cutAccess( &cut, false );
            ASSERT_FALSE( cutImage.Load( cutAccess, "psd", true, false ) && MatchesReference( cutImage, small, false, 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

enum ETiffCoding
{
    TIFF_NONE = 1, TIFF_LZW = 5, TIFF_DEFLATE = 8, TIFF_PACKBITS = 32773
};

/** A TIFF file of the reference with one strip: RGB or RGBA, 8 or 16 bits a sample, in the coding asked for, with or without the horizontal predictor ( 8 bit only ) */
static bool
MakeTiff( CORE::CDynamicBuffer& file, const SReference& reference, UInt32 depth, UInt32 samples, ETiffCoding coding, bool predictor, bool isBigEndian )
{GUCEF_TRACE;

    const UInt32 width = reference.width;
    const UInt32 height = reference.height;
    const UInt32 bytesPerSample = depth / 8;
    CORE::CDynamicBuffer plain;
    for ( UInt32 y=0; y<height; ++y )
    {
        CORE::CDynamicBuffer row;
        for ( UInt32 x=0; x<width; ++x )
        {
            for ( UInt32 c=0; c<samples; ++c )
            {
                const UInt8 sample = reference.Pixel( x, y )[ c ];
                if ( 16 == depth )
                    PutU16( row, Widen( sample ), isBigEndian );
                else
                    PutU8( row, sample );
            }
        }
        if ( predictor )
        {
            UInt8* r = static_cast< UInt8* >( row.GetBufferPtr() );
            for ( UInt32 i=row.GetDataSize(); i>=samples * bytesPerSample + 1; --i )
                r[ i - 1 ] = (UInt8) ( r[ i - 1 ] - r[ i - 1 - samples ] );
        }
        if ( TIFF_PACKBITS == coding )
            PackBits( static_cast< const UInt8* >( row.GetConstBufferPtr() ), row.GetDataSize(), plain );
        else
            plain.Append( row );
    }
    CORE::CDynamicBuffer strip;
    if ( TIFF_LZW == coding )
        LzwTiff( static_cast< const UInt8* >( plain.GetConstBufferPtr() ), plain.GetDataSize(), strip );
    else
    if ( TIFF_DEFLATE == coding )
    {
        if ( !Compress( "zlib", static_cast< const UInt8* >( plain.GetConstBufferPtr() ), plain.GetDataSize(), strip ) )
            return false;
    }
    else
        strip = plain;

    const UInt32 entryCount = 10 + ( predictor ? 1 : 0 ) + ( 4 == samples ? 1 : 0 );
    const UInt32 ifdSize = 2 + entryCount * 12 + 4;
    const UInt32 bitsOffset = 8 + ifdSize;
    const UInt32 dataOffset = bitsOffset + samples * 2;

    file.Clear();
    PutText( file, isBigEndian ? "MM" : "II" );
    PutU16( file, 42, isBigEndian );
    PutU32( file, 8, isBigEndian );
    PutU16( file, entryCount, isBigEndian );
    // plain data: the writer of one directory entry has no state
    struct SEntry
    {
        static void Put( CORE::CDynamicBuffer& f, UInt32 tag, UInt32 type, UInt32 count, UInt32 value, bool be )
        {
            PutU16( f, tag, be ); PutU16( f, type, be ); PutU32( f, count, be );
            if ( 3 == type && 1 == count )
            {
                PutU16( f, value, be ); PutU16( f, 0, be );
            }
            else
                PutU32( f, value, be );
        }
    };
    SEntry::Put( file, 256, 4, 1, width, isBigEndian );
    SEntry::Put( file, 257, 4, 1, height, isBigEndian );
    SEntry::Put( file, 258, 3, samples, bitsOffset, isBigEndian );
    SEntry::Put( file, 259, 3, 1, coding, isBigEndian );
    SEntry::Put( file, 262, 3, 1, 2, isBigEndian );
    SEntry::Put( file, 273, 4, 1, dataOffset, isBigEndian );
    SEntry::Put( file, 277, 3, 1, samples, isBigEndian );
    SEntry::Put( file, 278, 4, 1, height, isBigEndian );
    SEntry::Put( file, 279, 4, 1, strip.GetDataSize(), isBigEndian );
    SEntry::Put( file, 284, 3, 1, 1, isBigEndian );
    if ( predictor )
        SEntry::Put( file, 317, 3, 1, 2, isBigEndian );
    if ( 4 == samples )
        SEntry::Put( file, 338, 3, 1, 2, isBigEndian );                 // unassociated alpha
    PutU32( file, 0, isBigEndian );
    for ( UInt32 c=0; c<samples; ++c )
        PutU16( file, depth, isBigEndian );
    file.Append( strip );
    return true;
}

/*-------------------------------------------------------------------------*/

static void
TestTiff( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Texture formats: TIFF files of both byte orders in 8 and 16 bits, uncompressed, PackBits, LZW with and without predictor and deflate" )
        GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
        try
        {
            ASSERT_TRUE( LoadImagePlugin( "imgpluginFreeImage" ) );
            ASSERT_TRUE( LoadCompressionPlugin( "codecspluginZLIB" ) );
            SReference gradient( 21, 13, false );
            SReference noise( 64, 40, true, 5 );         // enough different strings to fill the table of LZW
            // plain data: the rows of the table that follows, filled as an aggregate
            struct SCase { ETiffCoding coding; bool predictor; UInt32 samples; bool noise; bool bigEndian; };
            const SCase cases[] =
            {
                { TIFF_NONE, false, 3, false, false }, { TIFF_NONE, false, 4, false, false }, { TIFF_NONE, false, 3, false, true },
                { TIFF_PACKBITS, false, 3, false, false }, { TIFF_PACKBITS, false, 3, true, true },
                { TIFF_LZW, false, 3, false, false }, { TIFF_LZW, false, 3, true, false }, { TIFF_LZW, true, 3, false, false },
                { TIFF_LZW, false, 4, true, true }, { TIFF_DEFLATE, false, 3, false, false }, { TIFF_DEFLATE, true, 3, true, false }
            };
            for ( UInt32 c=0; c<sizeof( cases ) / sizeof( SCase ); ++c )
            {
                const SCase& test = cases[ c ];
                const SReference& reference = test.noise ? noise : gradient;
                CORE::CDynamicBuffer file;
                ASSERT_TRUE( MakeTiff( file, reference, 8, test.samples, test.coding, test.predictor, test.bigEndian ) );
                IMAGE::CImage image;
                ASSERT_TRUE( LoadAs( file, "tiff", image ) );
                ASSERT_TRUE( MatchesReference( image, reference, 4 == test.samples, 0 ) );
            }

            // the codings do code: a flat picture takes less bytes in all three, the noise more in LZW ( which has to reset its table to code it )
            SReference flat( 32, 24, false );
            memset( flat.rgba.GetBufferPtr(), 0x40, flat.rgba.GetDataSize() );
            CORE::CDynamicBuffer rawFile, lzwFile, packFile, deflateFile, lzwNoise, rawNoise;
            ASSERT_TRUE( MakeTiff( rawFile, flat, 8, 3, TIFF_NONE, false, false ) && MakeTiff( lzwFile, flat, 8, 3, TIFF_LZW, false, false ) );
            ASSERT_TRUE( MakeTiff( deflateFile, flat, 8, 3, TIFF_DEFLATE, false, false ) && MakeTiff( packFile, flat, 8, 3, TIFF_PACKBITS, false, false ) );
            ASSERT_TRUE( lzwFile.GetDataSize() < rawFile.GetDataSize() && deflateFile.GetDataSize() < rawFile.GetDataSize() && packFile.GetDataSize() < rawFile.GetDataSize() );
            IMAGE::CImage flatImage;
            ASSERT_TRUE( LoadAs( lzwFile, "tiff", flatImage ) && MatchesReference( flatImage, flat, false, 0 ) );
            ASSERT_TRUE( LoadAs( packFile, "tiff", flatImage ) && MatchesReference( flatImage, flat, false, 0 ) );
            ASSERT_TRUE( LoadAs( deflateFile, "tiff", flatImage ) && MatchesReference( flatImage, flat, false, 0 ) );
            ASSERT_TRUE( MakeTiff( lzwNoise, noise, 8, 3, TIFF_LZW, false, false ) && MakeTiff( rawNoise, noise, 8, 3, TIFF_NONE, false, false ) );
            ASSERT_TRUE( lzwNoise.GetDataSize() > rawNoise.GetDataSize() );

            // a changed sample is not the picture of the reference
            CORE::CDynamicBuffer damaged( rawFile );
            static_cast< UInt8* >( damaged.GetBufferPtr() )[ damaged.GetDataSize() - 3 ] ^= 0x10;
            IMAGE::CImage damagedImage;
            ASSERT_TRUE( LoadAs( damaged, "tiff", damagedImage ) );
            ASSERT_FALSE( MatchesReference( damagedImage, gradient, false, 0 ) );

            // 16 bits a sample
            for ( UInt32 order=0; order<2; ++order )
            {
                CORE::CDynamicBuffer file;
                ASSERT_TRUE( MakeTiff( file, gradient, 16, 3, TIFF_NONE, false, 1 == order ) );
                IMAGE::CImage image;
                ASSERT_TRUE( LoadAs( file, "tiff", image ) );
                ASSERT_TRUE( MatchesReference16( image, gradient, 3 ) );
                ASSERT_TRUE( MakeTiff( file, gradient, 16, 3, TIFF_LZW, false, 1 == order ) );
                ASSERT_TRUE( LoadAs( file, "tiff", image ) );
                ASSERT_TRUE( MatchesReference16( image, gradient, 3 ) );
            }

            // the codec is known under both names
            CORE::CDynamicBuffer file;
            ASSERT_TRUE( MakeTiff( file, gradient, 8, 3, TIFF_NONE, false, false ) );
            IMAGE::CImage image;
            ASSERT_TRUE( LoadAs( file, "tif", image ) );
            ASSERT_TRUE( MatchesReference( image, gradient, false, 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformTextureFormatTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.TextureFormats" );

    TestTga();
    TestHdr();
    TestExr();
    TestPsd();
    TestTiff();

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( TextureFormatsPluginGroup );
}

/*-------------------------------------------------------------------------*/
