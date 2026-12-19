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

#include <string.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginUSD_CUsdPackage.h"
#include "assetpluginUSD_CUsdLayerFile.h"
#include "assetpluginUSD_CUsdTextReader.h"

#include "TestUsdSupport.h"
#include "TestUsdCrateWriter.h"
#include "TestUsdZipWriter.h"
#include "TestUsdPackage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::USD;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

static const char* const g_innerText = "#usda 1.0\ndef Scope \"Inner\" { double x = 4 }\n";
static const char* const g_sceneText = "#usda 1.0\n( defaultPrim = \"Root\" )\ndef Xform \"Root\" ( references = @sub/inner.usda@ )\n{\n    asset tex = @textures/a.png@\n}\n";

/*-------------------------------------------------------------------------*/

static TByteVector
Pattern( size_t size, UInt32 seed )
{
    TByteVector bytes( size );
    UInt32 state = seed;
    for ( size_t i=0; i<size; ++i )
    {
        state = state * 1664525u + 1013904223u;
        bytes[ i ] = (UInt8) ( state >> 24 );
    }
    return bytes;
}

/*-------------------------------------------------------------------------*/

static TByteVector
TextBytes( const char* text )
{
    return TByteVector( text, text + strlen( text ) );
}

/*-------------------------------------------------------------------------*/

/** A layer of a few prims, as the crate of the version */
static TByteVector
MakeCrateBytes( UInt8 minor )
{
    CUsdLayer layer;
    UsdStartLayer( layer );
    UsdAddPrim( layer, "/Root", 0, "Xform" );
    UsdAddPrim( layer, "/Root/Mesh", 0, "Mesh" );
    UsdAddAttribute( layer, "/Root/Mesh", "points", "float3[]", UsdNumberArray( CUsdValue::SCALAR_FLOAT, 30, 0.5, 0.25 ) );
    CTestCrateWriter writer;
    writer.SetVersion( minor, 0 );
    TByteVector bytes;
    CORE::CString error;
    writer.Write( layer, bytes, error );
    return bytes;
}

/*-------------------------------------------------------------------------*/

static bool
SameBytes( const CORE::CDynamicBuffer& buffer, const TByteVector& bytes )
{
    return buffer.GetDataSize() == bytes.size() && ( bytes.empty() || 0 == memcmp( buffer.GetConstBufferPtr(), &bytes[ 0 ], bytes.size() ) );
}

/*-------------------------------------------------------------------------*/

void
PerformUsdPackageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUSD.Package" );

    GUCEF_TESTFW_TESTCASE( "Package: a usdz package (a zip of stored files aligned to 64 bytes) is mounted and its files are read" )
    try
    {
        GUCEF::vector< CORE::CString > names;
        GUCEF::vector< TByteVector > contents;
        names.push_back( "scene.usdc" );               contents.push_back( MakeCrateBytes( 8 ) );
        names.push_back( "textures/a.png" );           contents.push_back( Pattern( 70000, 1 ) );
        names.push_back( "sub/inner.usda" );           contents.push_back( TextBytes( g_innerText ) );
        names.push_back( "empty.bin" );                contents.push_back( TByteVector() );
        names.push_back( "textures/b.jpg" );           contents.push_back( Pattern( 5, 2 ) );
        TByteVector zip;
        BuildStoredZip( names, contents, true, zip );

        // every file starts at a multiple of 64 bytes
        CORE::CDynamicBuffer buffer;
        FillBuffer( buffer, zip );
        CUsdPackage package;
        ASSERT_TRUE( CUsdPackage::IsPackage( &zip[ 0 ], zip.size() ) && !package.IsOpen() );
        CORE::CString error;
        const bool opened = package.Open( buffer, error );
        if ( !opened )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << error );
        }
        ASSERT_TRUE( opened && package.IsOpen() );
        ASSERT_TRUE( "scene.usdc" == package.GetDefaultLayerPath() );

        CORE::CString::StringVector files;
        ASSERT_TRUE( package.GetFileList( files ) );
        UInt32 found = 0;
        for ( size_t i=0; i<files.size(); ++i )
            if ( files[ i ].HasSubstr( "scene.usdc" ) >= 0 || files[ i ].HasSubstr( "a.png" ) >= 0 || files[ i ].HasSubstr( "inner.usda" ) >= 0 || files[ i ].HasSubstr( "b.jpg" ) >= 0 )
                ++found;
        ASSERT_TRUE( 4 == found );

        CORE::CDynamicBuffer content;
        ASSERT_TRUE( package.ReadFile( "textures/a.png", content ) && SameBytes( content, contents[ 1 ] ) );
        ASSERT_TRUE( package.ReadFile( "sub/inner.usda", content ) && SameBytes( content, contents[ 2 ] ) );
        ASSERT_TRUE( package.ReadFile( "textures/b.jpg", content ) && SameBytes( content, contents[ 4 ] ) );
        ASSERT_TRUE( package.ReadFile( "scene.usdc", content ) && SameBytes( content, contents[ 0 ] ) );
        ASSERT_FALSE( package.ReadFile( "textures/missing.png", content ) );
        ASSERT_FALSE( package.ReadFile( "", content ) );

        package.Close();
        ASSERT_FALSE( package.IsOpen() );
        ASSERT_FALSE( package.ReadFile( "textures/a.png", content ) );
        ASSERT_TRUE( package.Open( buffer, error ) && package.IsOpen() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package: the zip data of a package without the alignment padding is read too" )
    try
    {
        GUCEF::vector< CORE::CString > names;
        GUCEF::vector< TByteVector > contents;
        names.push_back( "first.usda" );    contents.push_back( TextBytes( g_innerText ) );
        names.push_back( "data.bin" );      contents.push_back( Pattern( 1000, 3 ) );
        TByteVector zip;
        BuildStoredZip( names, contents, false, zip );
        CORE::CDynamicBuffer buffer;
        FillBuffer( buffer, zip );
        CUsdPackage package;
        CORE::CString error;
        ASSERT_TRUE( package.Open( buffer, error ) && "first.usda" == package.GetDefaultLayerPath() );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( package.ReadFile( "data.bin", content ) && SameBytes( content, contents[ 1 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package: the loader reads the default layer of a package, a crate or a text layer" )
    try
    {
        // a crate as the default layer
        GUCEF::vector< CORE::CString > names;
        GUCEF::vector< TByteVector > contents;
        names.push_back( "scene.usdc" );     contents.push_back( MakeCrateBytes( 8 ) );
        names.push_back( "textures/a.png" ); contents.push_back( Pattern( 100, 4 ) );
        TByteVector zip;
        BuildStoredZip( names, contents, true, zip );
        CORE::CDynamicBuffer buffer;
        FillBuffer( buffer, zip );
        ASSERT_TRUE( CUsdLayerFile::FORMAT_PACKAGE == CUsdLayerFile::Detect( &zip[ 0 ], zip.size() ) );
        CUsdLayer layer;
        CORE::CString error;
        ASSERT_TRUE( CUsdLayerFile::Read( buffer, layer, error ) );
        ASSERT_TRUE( layer.IsCrate() && layer.HasSpec( CUsdPath( "/Root/Mesh.points" ) ) );

        // a text layer
        names.clear(); contents.clear();
        names.push_back( "scene.usda" );     contents.push_back( TextBytes( g_sceneText ) );
        names.push_back( "sub/inner.usda" ); contents.push_back( TextBytes( g_innerText ) );
        BuildStoredZip( names, contents, true, zip );
        FillBuffer( buffer, zip );
        CUsdLayer textLayer;
        ASSERT_TRUE( CUsdLayerFile::Read( buffer, textLayer, error ) );
        ASSERT_TRUE( !textLayer.IsCrate() && textLayer.HasSpec( CUsdPath( "/Root.tex" ) ) );
        CUsdValue references;
        ASSERT_TRUE( textLayer.GetField( CUsdPath( "/Root" ), "references", references ) && 1 == references.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) );
        ASSERT_TRUE( "sub/inner.usda" == references.GetListOpItem( CUsdValue::LISTOP_EXPLICIT, 0 ).GetAssetPath() );

        // the asset a reference names is a file of the package
        CUsdPackage package;
        ASSERT_TRUE( package.Open( buffer, error ) );
        CORE::CDynamicBuffer inner;
        ASSERT_TRUE( package.ReadFile( references.GetListOpItem( CUsdValue::LISTOP_EXPLICIT, 0 ).GetAssetPath(), inner ) );
        CUsdLayer innerLayer;
        ASSERT_TRUE( CUsdLayerFile::Read( inner, innerLayer, error ) && innerLayer.HasSpec( CUsdPath( "/Inner.x" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package: a package on disk is read through the loader and through OpenFile" )
    try
    {
        GUCEF::vector< CORE::CString > names;
        GUCEF::vector< TByteVector > contents;
        names.push_back( "scene.usdc" );     contents.push_back( MakeCrateBytes( 15 ) );
        names.push_back( "x/y.bin" );        contents.push_back( Pattern( 3000, 5 ) );
        TByteVector zip;
        BuildStoredZip( names, contents, true, zip );
        ASSERT_TRUE( WriteWorkFile( "package/model.usdz", zip ) );

        CUsdLayer layer;
        CORE::CString error;
        ASSERT_TRUE( CUsdLayerFile::ReadFile( WorkDiskPath( "package/model.usdz" ), layer, error ) );
        ASSERT_TRUE( layer.IsCrate() && layer.HasSpec( CUsdPath( "/Root" ) ) );

        CUsdPackage package;
        ASSERT_TRUE( package.OpenFile( WorkDiskPath( "package/model.usdz" ), error ) && package.IsOpen() );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( package.ReadFile( "x/y.bin", content ) && SameBytes( content, contents[ 1 ] ) );
        package.Close();
        ASSERT_FALSE( package.OpenFile( WorkDiskPath( "package/missing.usdz" ), error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        DeleteWorkFile( "package/model.usdz" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package: several packages can be open at the same time, and opening and closing many times leaves nothing mounted" )
    try
    {
        GUCEF::vector< CORE::CString > names;
        GUCEF::vector< TByteVector > contentsA, contentsB;
        names.push_back( "scene.usda" );   contentsA.push_back( TextBytes( g_innerText ) ); contentsB.push_back( TextBytes( g_sceneText ) );
        names.push_back( "data.bin" );     contentsA.push_back( Pattern( 500, 6 ) );        contentsB.push_back( Pattern( 600, 7 ) );
        TByteVector zipA, zipB;
        BuildStoredZip( names, contentsA, true, zipA );
        BuildStoredZip( names, contentsB, true, zipB );
        CORE::CDynamicBuffer bufferA, bufferB;
        FillBuffer( bufferA, zipA );
        FillBuffer( bufferB, zipB );
        CUsdPackage a, b;
        CORE::CString error;
        ASSERT_TRUE( a.Open( bufferA, error ) && b.Open( bufferB, error ) );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( a.ReadFile( "data.bin", content ) && SameBytes( content, contentsA[ 1 ] ) );
        ASSERT_TRUE( b.ReadFile( "data.bin", content ) && SameBytes( content, contentsB[ 1 ] ) );

        for ( UInt32 round=0; round<25; ++round )
        {
            CUsdPackage cycle;
            ASSERT_TRUE( cycle.Open( bufferA, error ) && cycle.ReadFile( "data.bin", content ) && SameBytes( content, contentsA[ 1 ] ) );
        }
        // the mounts of the closed packages are gone: the open one still works
        ASSERT_TRUE( a.ReadFile( "scene.usda", content ) && SameBytes( content, contentsA[ 0 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Package: data that is not a usable package is refused with a message" )
    try
    {
        CUsdPackage package;
        CORE::CString error;
        CORE::CDynamicBuffer buffer;

        // not a zip, and the start of a zip that stops
        FillBufferWithText( buffer, "not a zip file at all" );
        ASSERT_FALSE( package.Open( buffer, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        ASSERT_TRUE( !package.IsOpen() );
        FillBufferWithText( buffer, "PK" );
        ASSERT_FALSE( package.Open( buffer, error ) );
        ASSERT_FALSE( CUsdPackage::IsPackage( (const UInt8*) "PK", 2 ) );
        TByteVector header( 20, 0 );
        header[ 0 ] = 'P'; header[ 1 ] = 'K'; header[ 2 ] = 3; header[ 3 ] = 4;
        FillBuffer( buffer, header );
        ASSERT_FALSE( package.Open( buffer, error ) );
        header.resize( 40, 0 );
        header[ 26 ] = 200;                          // a name longer than the data
        FillBuffer( buffer, header );
        ASSERT_FALSE( package.Open( buffer, error ) );

        // a package whose first file is not a layer
        GUCEF::vector< CORE::CString > names;
        GUCEF::vector< TByteVector > contents;
        names.push_back( "texture.png" );  contents.push_back( Pattern( 100, 8 ) );
        TByteVector zip;
        BuildStoredZip( names, contents, true, zip );
        FillBuffer( buffer, zip );
        CUsdLayer layer;
        ASSERT_FALSE( CUsdLayerFile::Read( buffer, layer, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );

        // a zip with a broken directory: cut at every length, never a crash
        names.clear(); contents.clear();
        names.push_back( "scene.usda" );   contents.push_back( TextBytes( g_innerText ) );
        BuildStoredZip( names, contents, true, zip );
        // the first file with its header is complete after 64 bytes of padding and header and the size of the text: shorter data is not a package
        const size_t firstFileEnd = 64 + strlen( g_innerText );
        UInt32 opened = 0;
        for ( size_t cut=0; cut<firstFileEnd && cut<zip.size(); ++cut )
        {
            TByteVector prefix( zip.begin(), zip.begin() + cut );
            FillBuffer( buffer, prefix );
            CUsdLayer prefixLayer;
            if ( CUsdLayerFile::Read( buffer, prefixLayer, error ) )
                ++opened;
        }
        ASSERT_TRUE( 0 == opened );

        // the loader on garbage
        FillBufferWithText( buffer, "garbage" );
        ASSERT_FALSE( CUsdLayerFile::Read( buffer, layer, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        CORE::CDynamicBuffer empty;
        ASSERT_FALSE( CUsdLayerFile::Read( empty, layer, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
