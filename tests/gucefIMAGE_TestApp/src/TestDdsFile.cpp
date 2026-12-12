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

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#include "TestDdsFile.h"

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

/** Fills every level of every slice with bytes that differ per slice, level and position */
void
FillTexture( IMAGE::CDdsFile& file )
{
    UInt32 state = 2463534242u;
    for ( UInt32 slice=0; slice<file.GetSliceCount(); ++slice )
    {
        for ( UInt32 level=0; level<file.GetMipCount(); ++level )
        {
            UInt8* data = file.GetLevelData( slice, level );
            for ( UInt64 i=0; i<file.GetLevelSize( level ); ++i )
            {
                state = state * 1664525u + 1013904223u;
                data[ i ] = (UInt8) ( state >> 24 );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
SaveToBuffer( const IMAGE::CDdsFile& file, CORE::CDynamicBuffer& buffer )
{
    buffer.Clear();
    CORE::CDynamicBufferAccess access( &buffer, false );
    return file.Save( access );
}

/*-------------------------------------------------------------------------*/

bool
LoadFromBuffer( IMAGE::CDdsFile& file, const CORE::CDynamicBuffer& buffer )
{
    CORE::CDynamicBuffer copy( buffer );
    CORE::CDynamicBufferAccess access( &copy, false );
    return file.Load( access );
}

/*-------------------------------------------------------------------------*/

bool
SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{
    return a.GetDataSize() == b.GetDataSize() && 0 == memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
SameTexture( const IMAGE::CDdsFile& a, const IMAGE::CDdsFile& b )
{
    if ( a.GetFormat() != b.GetFormat() || a.GetWidth() != b.GetWidth() || a.GetHeight() != b.GetHeight() ||
         a.GetDepth() != b.GetDepth() || a.GetMipCount() != b.GetMipCount() || a.GetArraySize() != b.GetArraySize() ||
         a.IsCube() != b.IsCube() || a.GetAlphaMode() != b.GetAlphaMode() || a.GetTotalSize() != b.GetTotalSize() )
        return false;
    for ( UInt32 slice=0; slice<a.GetSliceCount(); ++slice )
        for ( UInt32 level=0; level<a.GetMipCount(); ++level )
            if ( 0 != memcmp( a.GetLevelData( slice, level ), b.GetLevelData( slice, level ), (size_t) a.GetLevelSize( level ) ) )
                return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
ReadU32( const CORE::CDynamicBuffer& buffer, UInt32 offset )
{
    const UInt8* p = static_cast< const UInt8* >( buffer.GetConstBufferPtr( offset ) );
    return (UInt32) p[ 0 ] | ( (UInt32) p[ 1 ] << 8 ) | ( (UInt32) p[ 2 ] << 16 ) | ( (UInt32) p[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

struct SLayout
{
    IMAGE::CDdsFile::TFormat format;
    UInt32 width, height, depth, mips, arraySize;
    bool isCube;
};

/** Create, fill, save, load and save again: the texture and the bytes survive, with the given header style */
bool
RoundTrips( const SLayout& layout, IMAGE::CDdsFile::THeaderStyle style )
{
    IMAGE::CDdsFile file;
    file.SetHeaderStyle( style );
    if ( !file.Create( layout.format, layout.width, layout.height, layout.depth, layout.mips, layout.arraySize, layout.isCube ) )
        return false;
    FillTexture( file );

    CORE::CDynamicBuffer first, second;
    if ( !SaveToBuffer( file, first ) )
        return false;
    IMAGE::CDdsFile loaded;
    if ( !LoadFromBuffer( loaded, first ) || loaded.GetHeaderStyle() != style )
        return false;
    if ( !SameTexture( file, loaded ) )
        return false;
    return SaveToBuffer( loaded, second ) && SameBytes( first, second );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestDdsFileRoundTrips( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DdsFile: every layout round trips with identical bytes (DX10 header)" )
    try
    {
        const SLayout layouts[] =
        {
            { IMAGE::CDdsFile::FORMAT_RGBA16F, 13, 7, 1, 0, 1, false },        // 2D, full chain, odd sizes
            { IMAGE::CDdsFile::FORMAT_RGBA16F, 16, 16, 1, 0, 1, true },        // cube, full chain
            { IMAGE::CDdsFile::FORMAT_RGBA16F, 8, 8, 1, 4, 3, true },          // array of cubes
            { IMAGE::CDdsFile::FORMAT_RGBA16F, 8, 4, 4, 0, 1, false },         // volume
            { IMAGE::CDdsFile::FORMAT_RGBA8, 9, 5, 1, 3, 1, false },
            { IMAGE::CDdsFile::FORMAT_RGBA8_SRGB, 4, 4, 1, 0, 2, false },      // array of 2D
            { IMAGE::CDdsFile::FORMAT_BGRA8, 4, 8, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_BGRA8_SRGB, 2, 2, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_R11G11B10F, 16, 16, 1, 0, 1, true },
            { IMAGE::CDdsFile::FORMAT_R11G11B10F, 5, 3, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_G8, 7, 3, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_R16F, 6, 6, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RG16F, 6, 2, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_R32F, 3, 3, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RG32F, 3, 3, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RGBA32F, 4, 4, 1, 0, 1, true },
            { IMAGE::CDdsFile::FORMAT_BC1, 10, 6, 1, 0, 1, false },            // blocks round up
            { IMAGE::CDdsFile::FORMAT_BC3, 8, 8, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_BC6H, 16, 16, 1, 0, 1, true },
            { IMAGE::CDdsFile::FORMAT_BC7_SRGB, 4, 4, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RGBA8, 1, 1, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RGBA16F, 1, 1, 1, 0, 1, true }
        };
        for ( UInt32 i=0; i<sizeof( layouts ) / sizeof( layouts[ 0 ] ); ++i )
        {
            ASSERT_TRUE( RoundTrips( layouts[ i ], IMAGE::CDdsFile::HEADER_DX10 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DdsFile: layouts with a legacy description round trip with the legacy header" )
    try
    {
        const SLayout layouts[] =
        {
            { IMAGE::CDdsFile::FORMAT_RGBA16F, 13, 7, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RGBA16F, 16, 16, 1, 0, 1, true },
            { IMAGE::CDdsFile::FORMAT_RGBA16F, 8, 4, 4, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RGBA32F, 4, 4, 1, 0, 1, true },
            { IMAGE::CDdsFile::FORMAT_RGBA8, 9, 5, 1, 3, 1, false },
            { IMAGE::CDdsFile::FORMAT_BGRA8, 4, 8, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_G8, 7, 3, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_R16F, 6, 6, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RG16F, 6, 2, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_R32F, 3, 3, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RG32F, 3, 3, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_BC1, 10, 6, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_BC2, 8, 8, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_BC3, 8, 8, 1, 0, 1, true },
            { IMAGE::CDdsFile::FORMAT_BC4, 8, 8, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_BC5, 8, 8, 1, 0, 1, false }
        };
        for ( UInt32 i=0; i<sizeof( layouts ) / sizeof( layouts[ 0 ] ); ++i )
        {
            ASSERT_TRUE( RoundTrips( layouts[ i ], IMAGE::CDdsFile::HEADER_LEGACY ) );
        }

        // what the legacy header cannot describe is refused on save
        const SLayout refused[] =
        {
            { IMAGE::CDdsFile::FORMAT_R11G11B10F, 4, 4, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RGBA8_SRGB, 4, 4, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_BC7, 4, 4, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_BC6H, 4, 4, 1, 0, 1, false },
            { IMAGE::CDdsFile::FORMAT_RGBA8, 4, 4, 1, 0, 2, false }               // array
        };
        for ( UInt32 i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
        {
            IMAGE::CDdsFile file;
            file.SetHeaderStyle( IMAGE::CDdsFile::HEADER_LEGACY );
            ASSERT_TRUE( file.Create( refused[ i ].format, refused[ i ].width, refused[ i ].height, refused[ i ].depth, refused[ i ].mips, refused[ i ].arraySize, refused[ i ].isCube ) );
            CORE::CDynamicBuffer buffer;
            ASSERT_FALSE( SaveToBuffer( file, buffer ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDdsFileLayout( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DdsFile: level sizes, slices and offsets" )
    try
    {
        IMAGE::CDdsFile file;
        ASSERT_FALSE( file.IsValid() );
        ASSERT_TRUE( file.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 13, 7, 1, 0, 1, false ) );
        ASSERT_TRUE( file.IsValid() && 4 == file.GetMipCount() );
        ASSERT_TRUE( 13 * 7 * 8 == file.GetLevelSize( 0 ) && 6 * 3 * 8 == file.GetLevelSize( 1 ) );
        ASSERT_TRUE( 3 * 1 * 8 == file.GetLevelSize( 2 ) && 1 * 1 * 8 == file.GetLevelSize( 3 ) && 0 == file.GetLevelSize( 4 ) );
        ASSERT_TRUE( 6 == file.GetLevelWidth( 1 ) && 3 == file.GetLevelHeight( 1 ) && 1 == file.GetLevelHeight( 2 ) && 0 == file.GetLevelWidth( 4 ) );
        ASSERT_TRUE( file.GetSliceSize() == file.GetTotalSize() );
        ASSERT_TRUE( file.GetLevelData( 0, 1 ) == file.GetLevelData( 0, 0 ) + file.GetLevelSize( 0 ) );
        ASSERT_TRUE( GUCEF_NULL == file.GetLevelData( 1, 0 ) && GUCEF_NULL == file.GetLevelData( 0, 4 ) );

        IMAGE::CDdsFile cube;
        ASSERT_TRUE( cube.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 8, 8, 1, 0, 2, true ) );
        ASSERT_TRUE( cube.IsCube() && 6 == cube.GetFaceCount() && 12 == cube.GetSliceCount() && 4 == cube.GetMipCount() );
        ASSERT_TRUE( cube.GetTotalSize() == 12 * cube.GetSliceSize() );
        ASSERT_TRUE( cube.GetLevelData( 5, 0 ) == cube.GetLevelData( 0, 0 ) + 5 * cube.GetSliceSize() );

        IMAGE::CDdsFile volume;
        ASSERT_TRUE( volume.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 8, 8, 4, 0, 1, false ) );
        ASSERT_TRUE( volume.IsVolume() && 4 == volume.GetLevelDepth( 0 ) && 2 == volume.GetLevelDepth( 1 ) && 1 == volume.GetLevelDepth( 2 ) );
        ASSERT_TRUE( 8 * 8 * 4 * 4 == volume.GetLevelSize( 0 ) && 4 * 4 * 2 * 4 == volume.GetLevelSize( 1 ) );

        IMAGE::CDdsFile blocks;
        ASSERT_TRUE( blocks.Create( IMAGE::CDdsFile::FORMAT_BC1, 10, 6, 1, 0, 1, false ) );
        ASSERT_TRUE( 3 * 2 * 8 == blocks.GetLevelSize( 0 ) && 2 * 1 * 8 == blocks.GetLevelSize( 1 ) && 8 == blocks.GetLevelSize( 3 ) );

        ASSERT_TRUE( 8 == IMAGE::CDdsFile::GetBytesPerPixel( IMAGE::CDdsFile::FORMAT_RGBA16F ) );
        ASSERT_TRUE( 4 == IMAGE::CDdsFile::GetBytesPerPixel( IMAGE::CDdsFile::FORMAT_R11G11B10F ) );
        ASSERT_TRUE( 1 == IMAGE::CDdsFile::GetBytesPerPixel( IMAGE::CDdsFile::FORMAT_G8 ) );
        ASSERT_TRUE( 0 == IMAGE::CDdsFile::GetBytesPerPixel( IMAGE::CDdsFile::FORMAT_BC7 ) && IMAGE::CDdsFile::IsBlockCompressed( IMAGE::CDdsFile::FORMAT_BC7 ) );
        ASSERT_TRUE( 10 == IMAGE::CDdsFile::GetDxgiFormat( IMAGE::CDdsFile::FORMAT_RGBA16F ) && 26 == IMAGE::CDdsFile::GetDxgiFormat( IMAGE::CDdsFile::FORMAT_R11G11B10F ) );
        for ( UInt32 f=1; f<(UInt32) IMAGE::CDdsFile::FORMAT_COUNT; ++f )
            ASSERT_TRUE( (IMAGE::CDdsFile::TFormat) f == IMAGE::CDdsFile::GetFormatOfDxgi( IMAGE::CDdsFile::GetDxgiFormat( (IMAGE::CDdsFile::TFormat) f ) ) );
        ASSERT_TRUE( 1 == IMAGE::CDdsFile::GetFullMipCount( 1, 1, 1 ) && 11 == IMAGE::CDdsFile::GetFullMipCount( 1024, 3, 1 ) && 9 == IMAGE::CDdsFile::GetFullMipCount( 3, 3, 256 ) );

        const UInt8 bytes[ 8 ] = { 1, 2, 3, 4, 5, 6, 7, 8 };
        IMAGE::CDdsFile single;
        ASSERT_TRUE( single.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 1, 1, 1, 0, 1, false ) );
        ASSERT_TRUE( single.SetLevelData( 0, 0, bytes, 8 ) && 0 == memcmp( single.GetLevelData( 0, 0 ), bytes, 8 ) );
        ASSERT_FALSE( single.SetLevelData( 0, 0, bytes, 7 ) || single.SetLevelData( 1, 0, bytes, 8 ) || single.SetLevelData( 0, 1, bytes, 8 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DdsFile: Create refuses what cannot be a texture" )
    try
    {
        IMAGE::CDdsFile file;
        ASSERT_FALSE( file.Create( IMAGE::CDdsFile::FORMAT_UNKNOWN, 4, 4, 1, 0, 1, false ) );
        ASSERT_FALSE( file.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 0, 4, 1, 0, 1, false ) );
        ASSERT_FALSE( file.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 4, 4, 1, 0, 0, false ) );
        ASSERT_FALSE( file.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 4, 8, 1, 0, 1, true ) );          // cube, not square
        ASSERT_FALSE( file.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 4, 4, 1, 4, 1, false ) );         // more than the full chain of 3
        ASSERT_FALSE( file.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 4, 4, 4, 0, 2, false ) );         // array of volumes
        ASSERT_FALSE( file.Create( IMAGE::CDdsFile::FORMAT_RGBA32F, 0xFFFFFFFFu, 0xFFFFFFFFu, 1, 1, 1, false ) );   // does not fit
        ASSERT_FALSE( file.IsValid() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDdsFileHeaders( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "DdsFile: header bytes of a half float cube" )
    try
    {
        IMAGE::CDdsFile file;
        ASSERT_TRUE( file.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 8, 8, 1, 0, 1, true ) );
        file.SetAlphaMode( IMAGE::CDdsFile::ALPHAMODE_OPAQUE );
        CORE::CDynamicBuffer buffer;
        ASSERT_TRUE( SaveToBuffer( file, buffer ) );
        ASSERT_TRUE( 4 + 124 + 20 + file.GetTotalSize() == buffer.GetDataSize() );
        ASSERT_TRUE( 0 == memcmp( buffer.GetConstBufferPtr(), "DDS ", 4 ) );
        ASSERT_TRUE( 124 == ReadU32( buffer, 4 ) );
        const UInt32 flags = ReadU32( buffer, 8 );
        ASSERT_TRUE( 0x1 == ( flags & 0x1 ) && 0x2 == ( flags & 0x2 ) && 0x4 == ( flags & 0x4 ) && 0x1000 == ( flags & 0x1000 ) && 0x20000 == ( flags & 0x20000 ) );
        ASSERT_TRUE( 8 == ReadU32( buffer, 12 ) && 8 == ReadU32( buffer, 16 ) );        // height, width
        ASSERT_TRUE( 4 == ReadU32( buffer, 28 ) );                                       // mip count
        ASSERT_TRUE( 32 == ReadU32( buffer, 76 ) && 0x4 == ReadU32( buffer, 80 ) && 0x30315844 == ReadU32( buffer, 84 ) );   // pixel format: FourCC DX10
        ASSERT_TRUE( ( 0x1000 | 0x8 | 0x400000 ) == ReadU32( buffer, 108 ) );          // caps
        ASSERT_TRUE( 0xFE00 == ReadU32( buffer, 112 ) );                                 // caps 2: cube map, all six faces
        ASSERT_TRUE( 10 == ReadU32( buffer, 128 ) && 3 == ReadU32( buffer, 132 ) );     // R16G16B16A16_FLOAT, 2D
        ASSERT_TRUE( 0x4 == ReadU32( buffer, 136 ) && 1 == ReadU32( buffer, 140 ) && 3 == ReadU32( buffer, 144 ) );   // cube flag, array size, opaque

        file.SetHeaderStyle( IMAGE::CDdsFile::HEADER_LEGACY );
        ASSERT_TRUE( SaveToBuffer( file, buffer ) );
        ASSERT_TRUE( 4 + 124 + file.GetTotalSize() == buffer.GetDataSize() );
        ASSERT_TRUE( 0x4 == ReadU32( buffer, 80 ) && 113 == ReadU32( buffer, 84 ) );    // FourCC D3DFMT_A16B16G16R16F
        ASSERT_TRUE( 0xFE00 == ReadU32( buffer, 112 ) );

        // volume
        IMAGE::CDdsFile volume;
        ASSERT_TRUE( volume.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 4, 4, 2, 1, 1, false ) );
        ASSERT_TRUE( SaveToBuffer( volume, buffer ) );
        ASSERT_TRUE( 0x800000 == ( ReadU32( buffer, 8 ) & 0x800000 ) && 2 == ReadU32( buffer, 24 ) && 0x200000 == ReadU32( buffer, 112 ) );
        ASSERT_TRUE( 28 == ReadU32( buffer, 128 ) && 4 == ReadU32( buffer, 132 ) );     // R8G8B8A8_UNORM, 3D

        // the legacy header of 8 bit RGBA: bit masks
        IMAGE::CDdsFile eightBit;
        eightBit.SetHeaderStyle( IMAGE::CDdsFile::HEADER_LEGACY );
        ASSERT_TRUE( eightBit.Create( IMAGE::CDdsFile::FORMAT_BGRA8, 2, 2, 1, 1, 1, false ) );
        ASSERT_TRUE( SaveToBuffer( eightBit, buffer ) );
        ASSERT_TRUE( 0x41 == ReadU32( buffer, 80 ) && 32 == ReadU32( buffer, 88 ) );
        ASSERT_TRUE( 0x00FF0000 == ReadU32( buffer, 92 ) && 0x0000FF00 == ReadU32( buffer, 96 ) && 0x000000FF == ReadU32( buffer, 100 ) && 0xFF000000 == ReadU32( buffer, 104 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DdsFile: damaged input is refused and the object is unchanged" )
    try
    {
        IMAGE::CDdsFile original;
        ASSERT_TRUE( original.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 8, 8, 1, 0, 1, true ) );
        FillTexture( original );
        CORE::CDynamicBuffer good;
        ASSERT_TRUE( SaveToBuffer( original, good ) );

        IMAGE::CDdsFile target;
        ASSERT_TRUE( target.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 2, 2, 1, 1, 1, false ) );
        IMAGE::CDdsFile reference( target );

        // truncated pixels
        CORE::CDynamicBuffer truncated;
        truncated.CopyFrom( good.GetDataSize() - 1, good.GetConstBufferPtr() );
        ASSERT_FALSE( LoadFromBuffer( target, truncated ) );
        ASSERT_TRUE( SameTexture( target, reference ) );

        // truncated header
        CORE::CDynamicBuffer shortHeader;
        shortHeader.CopyFrom( 100, good.GetConstBufferPtr() );
        ASSERT_FALSE( LoadFromBuffer( target, shortHeader ) );

        // wrong magic
        CORE::CDynamicBuffer wrongMagic( good );
        static_cast< char* >( wrongMagic.GetBufferPtr() )[ 0 ] = 'X';
        ASSERT_FALSE( LoadFromBuffer( target, wrongMagic ) );

        // a DXGI format outside of the supported set (R32G32B32_FLOAT, 6)
        CORE::CDynamicBuffer unknownFormat( good );
        static_cast< UInt8* >( unknownFormat.GetBufferPtr() )[ 128 ] = 6;
        ASSERT_FALSE( LoadFromBuffer( target, unknownFormat ) );

        // more levels than the full chain
        CORE::CDynamicBuffer tooManyLevels( good );
        static_cast< UInt8* >( tooManyLevels.GetBufferPtr() )[ 28 ] = 9;
        ASSERT_FALSE( LoadFromBuffer( target, tooManyLevels ) );

        // a size that would need more bytes than the file has
        CORE::CDynamicBuffer hugeSize( good );
        static_cast< UInt8* >( hugeSize.GetBufferPtr() )[ 19 ] = 0x40;       // width
        static_cast< UInt8* >( hugeSize.GetBufferPtr() )[ 15 ] = 0x40;       // height
        ASSERT_FALSE( LoadFromBuffer( target, hugeSize ) );
        ASSERT_TRUE( SameTexture( target, reference ) );

        // the undamaged file still loads
        ASSERT_TRUE( LoadFromBuffer( target, good ) && SameTexture( target, original ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DdsFile: files go through a path" )
    try
    {
        IMAGE::CDdsFile file;
        ASSERT_TRUE( file.Create( IMAGE::CDdsFile::FORMAT_R11G11B10F, 8, 8, 1, 0, 1, true ) );
        FillTexture( file );
        file.SetAlphaMode( IMAGE::CDdsFile::ALPHAMODE_STRAIGHT );

        CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( path, "gucefIMAGE_TestApp_DdsFile.dds" );
        ASSERT_TRUE( file.Save( path ) );
        IMAGE::CDdsFile loaded;
        ASSERT_TRUE( loaded.Load( path ) );
        ASSERT_TRUE( SameTexture( file, loaded ) && IMAGE::CDdsFile::ALPHAMODE_STRAIGHT == loaded.GetAlphaMode() );
        CORE::DeleteFile( path );
        ASSERT_FALSE( loaded.Load( path ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformDdsFileTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.DdsFile" );

    TestDdsFileRoundTrips();
    TestDdsFileLayout();
    TestDdsFileHeaders();
}

/*-------------------------------------------------------------------------*/
