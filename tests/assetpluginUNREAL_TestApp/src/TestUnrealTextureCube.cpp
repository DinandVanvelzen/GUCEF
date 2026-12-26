/*
 *  assetpluginUNREAL_TestApp: Tests of the TextureCube converter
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#include "assetpluginUNREAL_CUnrealPngWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureCubeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealTextureCube.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

/*-------------------------------------------------------------------------*/

/** A package with one TextureCube whose source is the given payload (all slices of mip 0) */
static void
BuildCubePackage( const char* compressionFormat, const char* format, UInt32 width, UInt32 height, UInt32 slices, const GUCEF::vector< UInt8 >& source, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1018 );
    writer.packageName = "/Game/Textures/TC_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "TextureCube" );
    const UInt32 payload = writer.AddPayload( source, true );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Source", StructType( "TextureSource" ) );
    {
        CTestPropertyWriter::SOpen a = p.Begin( "SizeX", T( "IntProperty" ) ); body.I32( (Int32) width ); p.End( a );
        a = p.Begin( "SizeY", T( "IntProperty" ) ); body.I32( (Int32) height ); p.End( a );
        a = p.Begin( "NumSlices", T( "IntProperty" ) ); body.I32( (Int32) slices ); p.End( a );
        a = p.Begin( "NumMips", T( "IntProperty" ) ); body.I32( 1 ); p.End( a );
        a = p.Begin( "CompressionFormat", T( "ByteProperty", T( "ETextureSourceCompressionFormat" ) ) ); writer.names.WriteName( body, compressionFormat ); p.End( a );
        a = p.Begin( "Format", T( "ByteProperty", T( "ETextureSourceFormat" ) ) ); writer.names.WriteName( body, format ); p.End( a );
        p.None();
    }
    p.End( o );
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();
    body.Bool32( false );
    body.U8( 0 ); body.U8( 0 );
    writer.WriteEditorBulkData( body, payload );
    body.Zero( 8 );
    writer.AddExport( -2, 0, "TC_Test", body, scriptEnd );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The pixels of a PNG file that CUnrealPngWriter made: the data of the stored deflate blocks without the filter bytes */
static bool
DecodeStoredPng( const GUCEF::vector< UInt8 >& png, UInt32 width, UInt32 height, UInt32 bytesPerPixel, GUCEF::vector< UInt8 >& pixels )
{
    size_t at = 8;
    GUCEF::vector< UInt8 > zlib;
    while ( at + 12 <= png.size() )
    {
        const UInt32 length = ( (UInt32) png[ at ] << 24 ) | ( (UInt32) png[ at + 1 ] << 16 ) | ( (UInt32) png[ at + 2 ] << 8 ) | png[ at + 3 ];
        if ( 0 == memcmp( &png[ at + 4 ], "IDAT", 4 ) )
            zlib.insert( zlib.end(), png.begin() + at + 8, png.begin() + at + 8 + length );
        at += 12 + length;
    }
    GUCEF::vector< UInt8 > scan;
    size_t z = 2;
    for ( ;; )
    {
        if ( z + 5 > zlib.size() )
            return false;
        const bool last = 0 != ( zlib[ z ] & 1 );
        const UInt32 length = zlib[ z + 1 ] | ( zlib[ z + 2 ] << 8 );
        z += 5;
        if ( z + length > zlib.size() )
            return false;
        scan.insert( scan.end(), zlib.begin() + z, zlib.begin() + z + length );
        z += length;
        if ( last )
            break;
    }
    const size_t rowBytes = (size_t) width * bytesPerPixel;
    if ( scan.size() != ( rowBytes + 1 ) * height )
        return false;
    pixels.clear();
    for ( UInt32 y=0; y<height; ++y )
        pixels.insert( pixels.end(), scan.begin() + y * ( rowBytes + 1 ) + 1, scan.begin() + ( y + 1 ) * ( rowBytes + 1 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The pixels (3 channels) of a face file of a cube texture of the scene */
static bool
ReadFace( const CAssetTexture& cube, UInt32 face, UInt32 channels, GUCEF::vector< UInt8 >& pixels )
{
    if ( face >= cube.faceFiles.size() )
        return false;
    CORE::CDynamicBuffer buffer;
    if ( !buffer.LoadContentFromFile( cube.faceFiles[ face ] ) )
    {
        // the work folder is mounted in the VFS: the file is on disk below the work folder
        const CORE::CString prefix = WorkVfsPath( "" );
        if ( 0 != cube.faceFiles[ face ].HasSubstr( prefix ) )
            return false;
        if ( !buffer.LoadContentFromFile( WorkDiskPath( cube.faceFiles[ face ].SubstrFromRange( prefix.Length(), cube.faceFiles[ face ].Length() ) ) ) )
            return false;
    }
    GUCEF::vector< UInt8 > png( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), static_cast< const UInt8* >( buffer.GetConstBufferPtr() ) + buffer.GetDataSize() );
    return DecodeStoredPng( png, cube.faceSize, cube.faceSize, channels, pixels );
}

/*-------------------------------------------------------------------------*/

/** The engine's direction of a texel of its face (TransformSideToWorldSpace of the texture compressor), Unreal world */
static void
EngineDirection( UInt32 face, Float32 u, Float32 v, Float32 ( &w )[ 3 ] )
{
    const Float32 x = u, y = v, z = 1.0f;
    Float32 r[ 3 ] = { 0, 0, 0 };
    switch ( face )
    {
        case 0: r[ 0 ] = z;  r[ 1 ] = -y; r[ 2 ] = -x; break;
        case 1: r[ 0 ] = -z; r[ 1 ] = -y; r[ 2 ] = x;  break;
        case 2: r[ 0 ] = x;  r[ 1 ] = z;  r[ 2 ] = y;  break;
        case 3: r[ 0 ] = x;  r[ 1 ] = -z; r[ 2 ] = -y; break;
        case 4: r[ 0 ] = x;  r[ 1 ] = -y; r[ 2 ] = z;  break;
        default: r[ 0 ] = -x; r[ 1 ] = -y; r[ 2 ] = -z; break;
    }
    w[ 0 ] = r[ 0 ]; w[ 1 ] = r[ 2 ]; w[ 2 ] = r[ 1 ];
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b )
{
    return fabs( a - b ) < 1e-4f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealTextureCubeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.TextureCube" );

    const CORE::CString folder = WorkVfsPath( "cube/out" );

    GUCEF_TESTFW_TESTCASE( "TextureCube: the direction of a face texel and the engine's face table are each other's inverse" )
    try
    {
        // the faces of the result in the order right, left, up, down, forward, backward look along +Y, -Y, +Z, -Z, +X, -X of the Unreal world
        const Float32 normals[ 6 ][ 3 ] = { { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 }, { 1, 0, 0 }, { -1, 0, 0 } };
        // the source faces (engine order +X, -X, +Y, -Y, +Z, -Z of its cube space) they come from, by hand: the engine's face 0 has the
        // direction (1,0,0) of the Unreal world, face 1 (-1,0,0), face 2 (0,0,1), face 3 (0,0,-1), face 4 (0,1,0), face 5 (0,-1,0)
        const UInt32 expectedSource[ 6 ] = { 4, 5, 2, 3, 0, 1 };
        for ( UInt32 f=0; f<6; ++f )
        {
            Float32 direction[ 3 ], u = 9.0f, v = 9.0f;
            CUnrealTextureCubeConverter::FaceDirection( f, 0.0f, 0.0f, direction );
            ASSERT_TRUE( Near( normals[ f ][ 0 ], direction[ 0 ] ) && Near( normals[ f ][ 1 ], direction[ 1 ] ) && Near( normals[ f ][ 2 ], direction[ 2 ] ) );
            ASSERT_TRUE( expectedSource[ f ] == CUnrealTextureCubeConverter::SourceFaceOfDirection( direction, u, v ) && Near( 0.0f, u ) && Near( 0.0f, v ) );
        }

        // every texel of every engine face: the engine's direction leads back to the face and the position
        for ( UInt32 f=0; f<6; ++f )
        {
            for ( Int32 iu=-3; iu<=3; ++iu )
            {
                for ( Int32 iv=-3; iv<=3; ++iv )
                {
                    const Float32 su = (Float32) iu / 4.0f, sv = (Float32) iv / 4.0f;
                    Float32 direction[ 3 ], u = 9.0f, v = 9.0f;
                    EngineDirection( f, su, sv, direction );
                    ASSERT_TRUE( f == CUnrealTextureCubeConverter::SourceFaceOfDirection( direction, u, v ) && Near( su, u ) && Near( sv, v ) );
                }
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextureCube: six solid slices give six solid faces in the colour of the source face of that direction" )
    try
    {
        // slice colours (R,G,B) in the engine order: red, green, blue, cyan, magenta, yellow; stored as BGRA8
        const UInt8 colours[ 6 ][ 3 ] = { { 255, 0, 0 }, { 0, 255, 0 }, { 0, 0, 255 }, { 0, 255, 255 }, { 255, 0, 255 }, { 255, 255, 0 } };
        const UInt32 size = 4;
        GUCEF::vector< UInt8 > raw;
        for ( UInt32 s=0; s<6; ++s )
            for ( UInt32 i=0; i<size*size; ++i )
            {
                raw.push_back( colours[ s ][ 2 ] ); raw.push_back( colours[ s ][ 1 ] ); raw.push_back( colours[ s ][ 0 ] ); raw.push_back( 255 );
            }
        GUCEF::vector< UInt8 > bytes;
        BuildCubePackage( "TSCF_None", "TSF_BGRA8", size, size, 6, raw, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
        Int32 index = -1;
        ASSERT_TRUE( CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, folder, scene, report, index ) );
        if ( scene.textures.empty() )
            throw 0;      // the assertion above has recorded the failure
        ASSERT_TRUE( 0 == index && 1 == scene.textures.size() && 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
        const CAssetTexture& cube = scene.textures[ 0 ];
        ASSERT_TRUE( cube.IsCube() && TEXTURESHAPE_CUBE == cube.shape && size == cube.faceSize && size == cube.width && size == cube.height && cube.sources.empty() );
        ASSERT_TRUE( TEXTUREUSAGE_COLOUR == cube.usage && IMAGE::WRAPMODE_CLAMP == cube.wrapS );
        // faces right, left, up, down, forward, backward come from the engine faces 4, 5, 2, 3, 0, 1
        const UInt32 source[ 6 ] = { 4, 5, 2, 3, 0, 1 };
        for ( UInt32 f=0; f<6; ++f )
        {
            ASSERT_TRUE( cube.faceFiles[ f ].HasSubstr( CORE::CString( "_" ) + CAssetTexture::GetFaceName( f ) + ".png" ) > 0 );
            GUCEF::vector< UInt8 > pixels;
            ASSERT_TRUE( ReadFace( cube, f, 3, pixels ) && pixels.size() == (size_t) size * size * 3 );
            bool solid = pixels.size() == (size_t) size * size * 3;
            for ( size_t i=0; solid && i<(size_t) size*size; ++i )
                solid = pixels[ i * 3 ] == colours[ source[ f ] ][ 0 ] && pixels[ i * 3 + 1 ] == colours[ source[ f ] ][ 1 ] && pixels[ i * 3 + 2 ] == colours[ source[ f ] ][ 2 ];
            ASSERT_TRUE( solid );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextureCube: the orientation of the images: forward mirrors the engine's +X face, up turns the engine's +Y face" )
    try
    {
        // every texel of every slice has its own value: red = slice * 40 + column * 4 + row (rows from the top)
        const UInt32 size = 4;
        GUCEF::vector< UInt8 > raw;
        for ( UInt32 s=0; s<6; ++s )
            for ( UInt32 y=0; y<size; ++y )
                for ( UInt32 x=0; x<size; ++x )
                {
                    raw.push_back( 0 ); raw.push_back( 0 ); raw.push_back( (UInt8) ( s * 40 + x * 4 + y ) ); raw.push_back( 255 );
                }
        GUCEF::vector< UInt8 > bytes;
        BuildCubePackage( "TSCF_None", "TSF_BGRA8", size, size, 6, raw, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
        Int32 index = -1;
        ASSERT_TRUE( CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, folder, scene, report, index ) );
        if ( scene.textures.empty() )
            throw 0;      // the assertion above has recorded the failure
        const CAssetTexture& cube = scene.textures[ 0 ];
        GUCEF::vector< UInt8 > forward, up;
        ASSERT_TRUE( ReadFace( cube, 4, 3, forward ) && ReadFace( cube, 2, 3, up ) );
        bool forwardOk = forward.size() == (size_t) size * size * 3, upOk = up.size() == (size_t) size * size * 3;
        for ( UInt32 y=0; forwardOk && upOk && y<size; ++y )
        {
            for ( UInt32 x=0; x<size; ++x )
            {
                // forward: engine face 0 (+X) with u = -(Unreal Y): the columns run the other way
                forwardOk = forwardOk && forward[ ( y * size + x ) * 3 ] == (UInt8) ( 0 * 40 + ( size - 1 - x ) * 4 + y );
                // up: engine face 2 (+Y), whose u is the forward direction (-v of the result) and whose v is the right direction (u of the result):
                // result texel (x, y) is source column size-1-y, row x
                upOk = upOk && up[ ( y * size + x ) * 3 ] == (UInt8) ( 2 * 40 + ( size - 1 - y ) * 4 + x );
            }
        }
        ASSERT_TRUE( forwardOk );
        ASSERT_TRUE( upOk );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextureCube: a long-lat panorama of a red left half and a blue right half" )
    try
    {
        // 16 x 8: the columns 0..7 red, 8..15 blue (stored as BGRA8); the face size is the next power of two of 16 / 4
        GUCEF::vector< UInt8 > raw;
        for ( UInt32 y=0; y<8; ++y )
            for ( UInt32 x=0; x<16; ++x )
            {
                if ( x < 8 ) { raw.push_back( 0 ); raw.push_back( 0 ); raw.push_back( 255 ); }
                else { raw.push_back( 255 ); raw.push_back( 0 ); raw.push_back( 0 ); }
                raw.push_back( 255 );
            }
        GUCEF::vector< UInt8 > bytes;
        BuildCubePackage( "TSCF_None", "TSF_BGRA8", 16, 8, 1, raw, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
        Int32 index = -1;
        ASSERT_TRUE( CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, folder, scene, report, index ) && 0 == index );
        if ( scene.textures.empty() )
            throw 0;      // the assertion above has recorded the failure
        const CAssetTexture& cube = scene.textures[ 0 ];
        ASSERT_TRUE( 4 == cube.faceSize && cube.IsCube() && 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
        GUCEF::vector< UInt8 > right, left, forward;
        ASSERT_TRUE( ReadFace( cube, 0, 3, right ) && ReadFace( cube, 1, 3, left ) && ReadFace( cube, 4, 3, forward ) );
        bool rightBlue = 48 == right.size(), leftRed = 48 == left.size(), forwardSplit = 48 == forward.size();
        for ( UInt32 i=0; rightBlue && leftRed && forwardSplit && i<16; ++i )
        {
            // +Y of the Unreal world is the right of the viewer: u = 0.75, the blue half; -Y is red
            rightBlue = rightBlue && 0 == right[ i * 3 ] && 255 == right[ i * 3 + 2 ];
            leftRed = leftRed && 255 == left[ i * 3 ] && 0 == left[ i * 3 + 2 ];
            // the face looking along +X: its left columns look at -Y (red), its right columns at +Y (blue)
            const UInt32 column = i % 4;
            forwardSplit = forwardSplit && ( column < 2 ? ( 255 == forward[ i * 3 ] && 0 == forward[ i * 3 + 2 ] ) : ( 0 == forward[ i * 3 ] && 255 == forward[ i * 3 + 2 ] ) );
        }
        ASSERT_TRUE( rightBlue );
        ASSERT_TRUE( leftRed );
        ASSERT_TRUE( forwardSplit );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextureCube: a panorama stored as a PNG file is decoded by an image codec plugin, without one the asset is reported" )
    try
    {
        UInt8 rgba[ 16 * 8 * 4 ];
        for ( UInt32 y=0; y<8; ++y )
            for ( UInt32 x=0; x<16; ++x )
            {
                UInt8* p = rgba + ( y * 16 + x ) * 4;
                // red on the left and blue on the right, as the PNG file of a BGRA8 source holds them
                p[ 0 ] = x < 8 ? 0 : 255; p[ 1 ] = 0; p[ 2 ] = x < 8 ? 255 : 0; p[ 3 ] = 255;
            }
        CORE::CDynamicBuffer png;
        ASSERT_TRUE( CUnrealPngWriter::Write( rgba, 16, 8, 4, 8, png ) );
        GUCEF::vector< UInt8 > source( static_cast< const UInt8* >( png.GetConstBufferPtr() ), static_cast< const UInt8* >( png.GetConstBufferPtr() ) + png.GetDataSize() ), bytes;
        BuildCubePackage( "TSCF_PNG", "TSF_BGRA8", 16, 8, 1, source, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
        Int32 index = -1;
        const bool added = CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, folder, scene, report, index );
        if ( added )
        {
            // an image codec plugin that decodes PNG is loaded: the faces are those of the raw panorama
            GUCEF::vector< UInt8 > right, left;
            ASSERT_TRUE( 0 == index && 1 == scene.textures.size() );
            ASSERT_TRUE( ReadFace( scene.textures[ 0 ], 0, 3, right ) && ReadFace( scene.textures[ 0 ], 1, 3, left ) );
            ASSERT_TRUE( 48 == right.size() && 0 == right[ 0 ] && 255 == right[ 2 ] && 48 == left.size() && 255 == left[ 0 ] && 0 == left[ 2 ] );
        }
        else
        {
            // the built-in PNG codec only encodes: a warning, no texture
            ASSERT_TRUE( -1 == index && scene.textures.empty() && 1 == report.GetItemCount( REPORTITEM_WARNING ) && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextureCube: shared exponent colours are reduced to 8 bits and reported as approximated, alpha makes four channels" )
    try
    {
        // a 2 x 1 panorama of shared exponent pixels: mantissa 128 with exponent 128 is 0.5; exponent 140 is far above 1 (clipped)
        const UInt8 raw[ 8 ] = { 128, 128, 128, 128,   128, 128, 128, 140 };   // BGRE8
        GUCEF::vector< UInt8 > source( raw, raw + 8 ), bytes;
        BuildCubePackage( "TSCF_None", "TSF_BGRE8", 2, 1, 1, source, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
        Int32 index = -1;
        ASSERT_TRUE( CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, folder, scene, report, index ) && 0 == index );
        if ( scene.textures.empty() )
            throw 0;      // the assertion above has recorded the failure
        ASSERT_TRUE( 1 == scene.textures[ 0 ].faceSize && TEXTUREUSAGE_HDR == scene.textures[ 0 ].usage && report.GetItemCount( REPORTITEM_APPROXIMATION ) >= 1 );
        GUCEF::vector< UInt8 > left, right;
        // 1 x 1 faces: -Y looks at u = 0.25 (the left pixel, 0.5 -> 128), +Y at u = 0.75 (the right pixel, clipped -> 255)
        ASSERT_TRUE( ReadFace( scene.textures[ 0 ], 1, 3, left ) && ReadFace( scene.textures[ 0 ], 0, 3, right ) );
        ASSERT_TRUE( 3 == left.size() && 128 == left[ 0 ] && 3 == right.size() && 255 == right[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TextureCube: sources that are not supported are skipped with the reason and add no texture" )
    try
    {
        GUCEF::vector< UInt8 > raw( 3 * 16 * 4, 7 ), bytes;
        CAssetScene scene;
        Int32 index = 5;
        {
            CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
            BuildCubePackage( "TSCF_None", "TSF_BGRA8", 4, 4, 3, raw, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
            ASSERT_FALSE( CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, folder, scene, report, index ) );
            ASSERT_TRUE( -1 == index && 1 == report.GetItemCount( REPORTITEM_SKIPPED ) && scene.textures.empty() );
        }
        {
            // six slices that are not square
            CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
            GUCEF::vector< UInt8 > wide( 6 * 8 * 4 * 4, 7 );
            BuildCubePackage( "TSCF_None", "TSF_BGRA8", 8, 4, 6, wide, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
            ASSERT_FALSE( CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, folder, scene, report, index ) );
            ASSERT_TRUE( 1 == report.GetItemCount( REPORTITEM_SKIPPED ) && scene.textures.empty() );
        }
        {
            // a source that is smaller than the sizes say is a warning
            CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
            GUCEF::vector< UInt8 > little( 10, 1 );
            BuildCubePackage( "TSCF_None", "TSF_BGRA8", 4, 4, 6, little, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
            ASSERT_FALSE( CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, folder, scene, report, index ) );
            ASSERT_TRUE( 1 == report.GetItemCount( REPORTITEM_WARNING ) && scene.textures.empty() );
        }
        {
            // no intermediate folder
            CConversionReport report;
        report.SelectAsset( "TC_Test.uasset" );
            BuildCubePackage( "TSCF_None", "TSF_BGRA8", 4, 4, 6, GUCEF::vector< UInt8 >( 6 * 64, 1 ), bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "TC_Test.uasset" ) );
            ASSERT_FALSE( CUnrealTextureCubeConverter::AddToScene( package, 0, GUCEF_NULL, CORE::CString::Empty, scene, report, index ) );
            ASSERT_TRUE( 1 == report.GetItemCount( REPORTITEM_WARNING ) && scene.textures.empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
