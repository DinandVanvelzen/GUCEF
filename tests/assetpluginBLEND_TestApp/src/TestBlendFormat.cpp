/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#include "assetpluginBLEND_CBlendFile.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H
#include "assetpluginBLEND_CBlendSdna.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSDNA_H ? */

#include "TestBlendSupport.h"
#include "TestBlendWriter.h"
#include "TestBlendFormat.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::BLEND;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

namespace {

/** The number of files with changed bytes that every layout gets */
const UInt32 DamageRounds = 150;

/** The box of the tests: a cube of six flat quads, 24 vertices and 12 triangles once read */
void
MakeBox( const CTestBlendOptions& options, CORE::CDynamicBuffer& bytes )
{
    MakeBoxBlend( options, CTestMeshData::Cube(), bytes );
}

/** Whether the scene holds the box of MakeBox */
bool
IsBox( const CAssetScene& scene )
{
    return 1 == scene.nodes.size() && "Box" == scene.nodes[ 0 ].name && 0 == scene.nodes[ 0 ].mesh && 1 == scene.meshes.size() &&
           1 == scene.meshes[ 0 ].subMeshes.size() && 24 == scene.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() && 12 == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestBlendHeaders( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Header: files of 32 and 64 bit pointers, both byte orders and the sized header with 64 bit block headers of 5.0 give the same box" )
    try
    {
        static const UInt32 pointerSizes[ 6 ] = { 4, 4, 8, 8, 8, 8 };
        static const bool littleEndian[ 6 ] = { true, false, true, false, true, false };
        static const bool largeHeader[ 6 ] = { false, false, false, false, true, true };
        static const UInt32 versions[ 6 ] = { 279, 306, 402, 293, 500, 500 };
        for ( UInt32 v=0; v<6; ++v )
        {
            CTestBlendOptions options;
            options.pointerSize = pointerSizes[ v ];
            options.isLittleEndian = littleEndian[ v ];
            options.isLargeHeader = largeHeader[ v ];
            options.version = versions[ v ];
            options.idNameLength = largeHeader[ v ] ? 258 : 66;
            CORE::CDynamicBuffer bytes;
            MakeBox( options, bytes );

            CBlendFile file;
            CORE::CString error;
            REQUIRE( file.LoadFromMemory( bytes.GetConstBufferPtr(), bytes.GetDataSize(), error ) );
            ASSERT_TRUE( options.pointerSize == file.GetPointerSize() && options.isLittleEndian == file.IsLittleEndian() );
            ASSERT_TRUE( options.isLargeHeader == file.IsLargeBlockHeader() && options.version == file.GetVersion() );
            ASSERT_TRUE( file.GetWrapping().IsNULLOrEmpty() );

            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBlendBytes( "header" + CORE::UInt32ToString( v ), "box.blend", bytes, scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            ASSERT_TRUE( IsBox( scene ) );
            ASSERT_TRUE( "blend" == scene.provenance.sourceFormat && "Blender" == scene.provenance.sourceEngine );
            ASSERT_TRUE( CORE::UInt32ToString( versions[ v ] / 100 ) + "." + CORE::UInt32ToString( versions[ v ] % 100 ) == scene.provenance.sourceFormatVersion );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendCompression( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Compression: a gzip file, and a zstd file of several blocks with a seek table behind it, are read as the plain file" )
    try
    {
        CTestBlendOptions options;
        CORE::CDynamicBuffer plain;
        MakeBox( options, plain );

        CORE::CDynamicBuffer gzip, zstd;
        REQUIRE( WrapGzip( plain, gzip ) );
        WrapZstdRaw( plain, zstd, 512 );
        ASSERT_TRUE( 0x1F == static_cast< const UInt8* >( gzip.GetConstBufferPtr() )[ 0 ] && 0x8B == static_cast< const UInt8* >( gzip.GetConstBufferPtr() )[ 1 ] );
        ASSERT_TRUE( 0x28 == static_cast< const UInt8* >( zstd.GetConstBufferPtr() )[ 0 ] && zstd.GetDataSize() > plain.GetDataSize() );

        CBlendFile plainFile, gzipFile, zstdFile;
        CORE::CString error;
        REQUIRE( plainFile.LoadFromMemory( plain.GetConstBufferPtr(), plain.GetDataSize(), error ) );
        REQUIRE( gzipFile.LoadFromMemory( gzip.GetConstBufferPtr(), gzip.GetDataSize(), error ) );
        REQUIRE( zstdFile.LoadFromMemory( zstd.GetConstBufferPtr(), zstd.GetDataSize(), error ) );
        ASSERT_TRUE( "gzip" == gzipFile.GetWrapping() && "zstd" == zstdFile.GetWrapping() && plainFile.GetWrapping().IsNULLOrEmpty() );
        ASSERT_TRUE( plainFile.GetBlockCount() == gzipFile.GetBlockCount() && plainFile.GetBlockCount() == zstdFile.GetBlockCount() && plainFile.GetSize() == zstdFile.GetSize() );

        const char* const names[ 2 ] = { "gzip", "zstd" };
        const CORE::CDynamicBuffer* wrapped[ 2 ] = { &gzip, &zstd };
        for ( UInt32 w=0; w<2; ++w )
        {
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBlendBytes( CORE::CString( "wrapped_" ) + names[ w ], "box.blend", *wrapped[ w ], scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && IsBox( scene ) );
            const CORE::CDataNode* facts = scene.extras.FindChild( "blend" );
            REQUIRE( GUCEF_NULL != facts );
            ASSERT_TRUE( names[ w ] == facts->GetAttributeValueOrChildValueByName( "wrapping" ).AsString() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendRefusals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Refusal: bad magic, a short file, a truncated block, a missing end block, a corrupt SDNA and a broken gzip stream are errors and give no scene" )
    try
    {
        CTestBlendOptions options;
        CORE::CDynamicBuffer plain;
        MakeBox( options, plain );
        const UInt8* data = static_cast< const UInt8* >( plain.GetConstBufferPtr() );
        const UInt32 size = plain.GetDataSize();

        GUCEF::vector< GUCEF::vector< UInt8 > > broken;
        GUCEF::vector< CORE::CString > names;

        broken.push_back( GUCEF::vector< UInt8 >( data, data + size ) );
        broken.back()[ 0 ] = 'X';
        names.push_back( "magic" );

        broken.push_back( GUCEF::vector< UInt8 >( data, data + 9 ) );
        names.push_back( "short" );

        broken.push_back( GUCEF::vector< UInt8 >( data, data + size * 6 / 10 ) );
        names.push_back( "truncated" );

        // the block header of ENDB is the last 24 bytes of a file of 8 byte pointers
        broken.push_back( GUCEF::vector< UInt8 >( data, data + size - 24 ) );
        names.push_back( "noend" );

        broken.push_back( GUCEF::vector< UInt8 >( data, data + size ) );
        for ( UInt32 i=12; i+8<size; ++i )
            if ( 0 == memcmp( data + i, "SDNA", 4 ) && 0 == memcmp( data + i + 4, "NAME", 4 ) )
            {
                broken.back()[ i + 4 ] = 'X';
                break;
            }
        names.push_back( "sdna" );

        CORE::CDynamicBuffer gzip;
        REQUIRE( WrapGzip( plain, gzip ) );
        const UInt8* gzipData = static_cast< const UInt8* >( gzip.GetConstBufferPtr() );
        broken.push_back( GUCEF::vector< UInt8 >( gzipData, gzipData + gzip.GetDataSize() / 2 ) );
        names.push_back( "gzipcut" );

        for ( size_t b=0; b<broken.size(); ++b )
        {
            CORE::CDynamicBuffer bytes;
            bytes.CopyFrom( (UInt32) broken[ b ].size(), &broken[ b ][ 0 ] );

            CBlendFile file;
            CORE::CString error;
            ASSERT_FALSE( file.LoadFromMemory( bytes.GetConstBufferPtr(), bytes.GetDataSize(), error ) );
            ASSERT_FALSE( error.IsNULLOrEmpty() );

            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( ImportBlendBytes( "refused_" + names[ b ], "broken.blend", bytes, scene, report ) );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 && scene.nodes.empty() && scene.meshes.empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendSdna( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SDNA: offsets are the sum of the sizes of the fields before; pointers, arrays of several dimensions, embedded structs and function pointers are described" )
    try
    {
        for ( UInt32 p=0; p<2; ++p )
        {
            const UInt32 pointerSize = 0 == p ? 4 : 8;
            for ( UInt32 e=0; e<2; ++e )
            {
                const bool isLittleEndian = 0 == e;
                CTestSdna sdna( pointerSize );
                sdna.AddStruct( "Vec", "float x; float y; float z;" );
                sdna.AddStruct( "Pt", "int a; short b; char c[3]; float f[2]; Vec pos; float m[4][4]; Pt *next; void **table; int (*callback)(void); double d;" );
                sdna.AddStruct( "Deep", "float t[2][4][2]; short u[3]; char (*names)[8];" );
                CORE::CDynamicBuffer bytes;
                sdna.Serialize( bytes, isLittleEndian );

                CBlendSdna parsed;
                CORE::CString error;
                REQUIRE( parsed.Parse( static_cast< const UInt8* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize(), pointerSize, isLittleEndian, error ) );
                const Int32 vec = parsed.FindStruct( "Vec" );
                const Int32 pt = parsed.FindStruct( "Pt" );
                REQUIRE( vec >= 0 && pt >= 0 && parsed.FindStruct( "Missing" ) < 0 );
                ASSERT_TRUE( 12 == parsed.GetStructSize( (UInt32) vec ) && "Pt" == parsed.GetStructName( (UInt32) pt ) );

                // 4 + 2 + 3 + 8 + 12 + 64 = 93 up to the pointers
                UInt32 expected = 93 + 3 * pointerSize + 8;
                ASSERT_TRUE( expected == parsed.GetStructSize( (UInt32) pt ) && 10 == parsed.GetFieldCount( (UInt32) pt ) );

                const CBlendField* a = parsed.FindField( (UInt32) pt, "a" );
                const CBlendField* b = parsed.FindField( (UInt32) pt, "b" );
                const CBlendField* c = parsed.FindField( (UInt32) pt, "c" );
                const CBlendField* f = parsed.FindField( (UInt32) pt, "f" );
                const CBlendField* pos = parsed.FindField( (UInt32) pt, "pos" );
                const CBlendField* m = parsed.FindField( (UInt32) pt, "m" );
                const CBlendField* next = parsed.FindField( (UInt32) pt, "next" );
                const CBlendField* table = parsed.FindField( (UInt32) pt, "table" );
                const CBlendField* callback = parsed.FindField( (UInt32) pt, "callback" );
                const CBlendField* d = parsed.FindField( (UInt32) pt, "d" );
                REQUIRE( GUCEF_NULL != a && GUCEF_NULL != b && GUCEF_NULL != c && GUCEF_NULL != f && GUCEF_NULL != pos && GUCEF_NULL != m &&
                         GUCEF_NULL != next && GUCEF_NULL != table && GUCEF_NULL != callback && GUCEF_NULL != d );
                ASSERT_TRUE( 0 == a->GetOffset() && 4 == a->GetSize() && !a->IsPointer() && !a->IsArray() );
                ASSERT_TRUE( 4 == b->GetOffset() && 2 == b->GetSize() );
                ASSERT_TRUE( 6 == c->GetOffset() && 3 == c->GetSize() && 3 == c->GetElementCount() && 1 == c->GetElementSize() && c->IsArray() && 1 == c->GetDimensionCount() && 3 == c->GetDimension( 0 ) );
                ASSERT_TRUE( 9 == f->GetOffset() && 8 == f->GetSize() && 2 == f->GetElementCount() && 4 == f->GetElementSize() );
                ASSERT_TRUE( 17 == pos->GetOffset() && 12 == pos->GetSize() && "Vec" == pos->GetTypeName() && pos->GetStructIndex() == vec );
                ASSERT_TRUE( 29 == m->GetOffset() && 64 == m->GetSize() && 16 == m->GetElementCount() && 2 == m->GetDimensionCount() && 4 == m->GetDimension( 0 ) && 4 == m->GetDimension( 1 ) );
                ASSERT_TRUE( 93 == next->GetOffset() && next->IsPointer() && 1 == next->GetPointerDepth() && pointerSize == next->GetSize() && "Pt" == next->GetTypeName() );
                ASSERT_TRUE( 93 + pointerSize == table->GetOffset() && 2 == table->GetPointerDepth() && "void" == table->GetTypeName() );
                ASSERT_TRUE( 93 + 2 * pointerSize == callback->GetOffset() && callback->IsFunctionPointer() && callback->IsPointer() && pointerSize == callback->GetSize() );
                ASSERT_TRUE( 93 + 3 * pointerSize == d->GetOffset() && 8 == d->GetSize() && "callback" == callback->GetName() );
                ASSERT_TRUE( GUCEF_NULL == parsed.FindField( (UInt32) pt, "missing" ) );

                // arrays of any number of dimensions
                const Int32 deep = parsed.FindStruct( "Deep" );
                REQUIRE( deep >= 0 );
                const CBlendField* t = parsed.FindField( (UInt32) deep, "t" );
                const CBlendField* u = parsed.FindField( (UInt32) deep, "u" );
                REQUIRE( GUCEF_NULL != t && GUCEF_NULL != u );
                ASSERT_TRUE( 0 == t->GetOffset() && 64 == t->GetSize() && 16 == t->GetElementCount() && 3 == t->GetDimensionCount() && 2 == t->GetDimension( 0 ) && 4 == t->GetDimension( 1 ) && 2 == t->GetDimension( 2 ) );
                ASSERT_TRUE( 64 == u->GetOffset() && 6 == u->GetSize() && 1 == u->GetDimensionCount() && 3 == u->GetDimension( 0 ) && 1 == u->GetDimension( 1 ) );
                ASSERT_TRUE( 70 + pointerSize == parsed.GetStructSize( (UInt32) deep ) && 3 == parsed.GetFieldCount( (UInt32) deep ) );

                // the writer and the reader agree on the places
                UInt32 offset = 0, elementSize = 0, elementCount = 0;
                CORE::CString typeName;
                REQUIRE( sdna.FindField( "Pt", "pos.z", offset, elementSize, elementCount, typeName ) );
                ASSERT_TRUE( 17 + 8 == offset );
            }
        }

        // an SDNA whose fields are longer than the struct that holds them is refused
        CTestSdna sdna( 8 );
        sdna.AddStruct( "Small", "int a; int b;" );
        CORE::CDynamicBuffer bytes;
        sdna.Serialize( bytes, true );
        GUCEF::vector< UInt8 > copy( static_cast< const UInt8* >( bytes.GetConstBufferPtr() ), static_cast< const UInt8* >( bytes.GetConstBufferPtr() ) + bytes.GetDataSize() );
        bool patched = false;
        for ( size_t i=0; i+8<copy.size() && !patched; ++i )
            if ( 0 == memcmp( &copy[ i ], "TLEN", 4 ) )
            {
                // the length of the struct type is the entry after the lengths of the 11 basic types
                const size_t at = i + 4 + 11 * 2;
                if ( 8 == copy[ at ] && 0 == copy[ at + 1 ] )
                {
                    copy[ at ] = 4;
                    patched = true;
                }
            }
        REQUIRE( patched );
        CBlendSdna refused;
        CORE::CString error;
        ASSERT_FALSE( refused.Parse( &copy[ 0 ], (UInt64) copy.size(), 8, true, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendSdnaUnnamedField( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SDNA: a field without a name (padding \"[3]\" of old files, an unnamed pointer) takes its room and cannot be found by name; a declaration that is nothing at all is refused" )
    try
    {
        for ( UInt32 p=0; p<2; ++p )
        {
            const UInt32 pointerSize = 0 == p ? 4 : 8;
            CTestSdna sdna( pointerSize );
            sdna.AddStruct( "ClothSimSettings", "float mingoal; float [3]; int tail; int *; short [2][2];" );
            CORE::CDynamicBuffer bytes;
            sdna.Serialize( bytes, true );

            CBlendSdna parsed;
            CORE::CString error;
            REQUIRE( parsed.Parse( static_cast< const UInt8* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize(), pointerSize, true, error ) );
            const Int32 cloth = parsed.FindStruct( "ClothSimSettings" );
            REQUIRE( cloth >= 0 && 5 == parsed.GetFieldCount( (UInt32) cloth ) );
            const CBlendField* tail = parsed.FindField( (UInt32) cloth, "tail" );
            REQUIRE( GUCEF_NULL != tail && GUCEF_NULL != parsed.FindField( (UInt32) cloth, "mingoal" ) );
            ASSERT_TRUE( 16 == tail->GetOffset() && 4 == tail->GetSize() );
            ASSERT_TRUE( 12 == parsed.GetField( (UInt32) cloth, 1 ).GetSize() && 4 == parsed.GetField( (UInt32) cloth, 1 ).GetOffset() );
            ASSERT_TRUE( parsed.GetField( (UInt32) cloth, 1 ).GetName().IsNULLOrEmpty() && parsed.GetField( (UInt32) cloth, 3 ).GetName().IsNULLOrEmpty() );
            ASSERT_TRUE( 20 == parsed.GetField( (UInt32) cloth, 3 ).GetOffset() && pointerSize == parsed.GetField( (UInt32) cloth, 3 ).GetSize() );
            ASSERT_TRUE( 20 + pointerSize == parsed.GetField( (UInt32) cloth, 4 ).GetOffset() && 8 == parsed.GetField( (UInt32) cloth, 4 ).GetSize() );
            ASSERT_TRUE( 28 + pointerSize == parsed.GetStructSize( (UInt32) cloth ) );
        }

        CTestSdna nothing( 8 );
        nothing.AddStruct( "Broken", "int a; int ;" );
        CORE::CDynamicBuffer bytes;
        nothing.Serialize( bytes, true );
        CBlendSdna refused;
        CORE::CString error;
        ASSERT_FALSE( refused.Parse( static_cast< const UInt8* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize(), 8, true, error ) );
        ASSERT_TRUE( error.HasSubstr( "Broken" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendBlocks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Blocks: pointers resolve through the old addresses of the blocks, also to the inside of a block; unknown addresses and ones past a block do not" )
    try
    {
        for ( UInt32 variant=0; variant<3; ++variant )
        {
            CTestBlendOptions options;
            options.pointerSize = 1 == variant ? 4 : 8;
            options.isLargeHeader = 2 == variant;
            options.version = 2 == variant ? 500 : 402;
            CORE::CDynamicBuffer bytes;
            MakeBox( options, bytes );

            CBlendFile file;
            CORE::CString error;
            REQUIRE( file.LoadFromMemory( bytes.GetConstBufferPtr(), bytes.GetDataSize(), error ) );
            GUCEF::vector< UInt32 > meshBlocks, objectBlocks, sceneBlocks, ends;
            file.FindBlocksByCode( "ME", meshBlocks );
            file.FindBlocksByCode( "OB", objectBlocks );
            file.FindBlocksByCode( "SC", sceneBlocks );
            file.FindBlocksByCode( "ENDB", ends );
            REQUIRE( 1 == meshBlocks.size() && 1 == objectBlocks.size() && 1 == sceneBlocks.size() && 1 == ends.size() );
            ASSERT_TRUE( file.GetBlock( meshBlocks[ 0 ] ).IsIdBlock() && file.GetBlock( meshBlocks[ 0 ] ).HasCode( "ME" ) );
            ASSERT_TRUE( 1 == file.GetBlock( meshBlocks[ 0 ] ).GetCount() && file.GetBlock( meshBlocks[ 0 ] ).GetLength() > 0 );
            ASSERT_TRUE( file.GetSdna().GetStructName( file.GetBlock( meshBlocks[ 0 ] ).GetSdnaIndex() ) == "Mesh" );

            const CBlendBlock& mesh = file.GetBlock( meshBlocks[ 0 ] );
            UInt64 offset = 0, available = 0;
            UInt32 index = 0;
            REQUIRE( file.ResolveAddress( mesh.GetOldAddress(), offset, available, index ) );
            ASSERT_TRUE( meshBlocks[ 0 ] == index && mesh.GetDataOffset() == offset && mesh.GetLength() == available );
            UInt64 insideOffset = 0, insideAvailable = 0;
            UInt32 insideIndex = 0;
            REQUIRE( file.ResolveAddress( mesh.GetOldAddress() + 10, insideOffset, insideAvailable, insideIndex ) );
            ASSERT_TRUE( meshBlocks[ 0 ] == insideIndex && offset + 10 == insideOffset && available - 10 == insideAvailable );
            ASSERT_TRUE( file.GetBytesToBlockEnd( offset + 10 ) == available - 10 && file.GetAddressOfOffset( offset + 10 ) == mesh.GetOldAddress() + 10 );
            ASSERT_FALSE( file.ResolveAddress( 0, offset, available, index ) );
            ASSERT_FALSE( file.ResolveAddress( 0x1234, offset, available, index ) );
            ASSERT_FALSE( file.ResolveAddress( mesh.GetOldAddress() + mesh.GetLength(), offset, available, index ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlendDamage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Damage: a file cut at any point or with bytes changed is read as far as it holds, or refused, and never reads outside the file" )
    try
    {
        static const ETestMeshLayout layouts[ 3 ] = { MESHLAYOUT_ATTRIBUTE, MESHLAYOUT_POLYGON, MESHLAYOUT_TESSFACE };
        UInt32 refused = 0, accepted = 0;
        UInt32 state = 12345;
        for ( UInt32 l=0; l<3; ++l )
        {
            CTestBlendOptions options;
            options.layout = layouts[ l ];
            if ( MESHLAYOUT_TESSFACE == options.layout )
            {
                options.version = 262;
                options.pointerSize = 4;
            }
            CTestMeshData cube = CTestMeshData::Cube();
            cube.uvs.assign( 48, 0.5f );
            cube.hasAutoSmooth = true;
            cube.customNormals.assign( 48, 100 );
            CORE::CDynamicBuffer plain;
            MakeBoxBlend( options, cube, plain );
            const UInt8* data = static_cast< const UInt8* >( plain.GetConstBufferPtr() );
            const UInt32 size = plain.GetDataSize();

            // cut off
            for ( UInt32 cut=0; cut<size; cut += 37 )
            {
                CORE::CDynamicBuffer bytes;
                if ( cut > 0 )
                    bytes.CopyFrom( cut, data );
                CAssetScene scene;
                CConversionReport report;
                if ( cut > 0 && ImportBlendBytes( "damage_cut", "cut.blend", bytes, scene, report ) )
                    ++accepted;
                else
                    ++refused;
            }

            // bytes changed: a simple generator picks the places and the values
            for ( UInt32 round=0; round<DamageRounds; ++round )
            {
                GUCEF::vector< UInt8 > copy( data, data + size );
                for ( UInt32 change=0; change<1 + round % 5; ++change )
                {
                    state = state * 1664525u + 1013904223u;
                    const UInt32 at = 12 + ( state >> 8 ) % ( size - 12 );
                    state = state * 1664525u + 1013904223u;
                    copy[ at ] = (UInt8) ( state >> 16 );
                }
                CORE::CDynamicBuffer bytes;
                bytes.CopyFrom( size, &copy[ 0 ] );
                CAssetScene scene;
                CConversionReport report;
                if ( ImportBlendBytes( "damage_flip", "flip.blend", bytes, scene, report ) )
                    ++accepted;
                else
                    ++refused;
            }
        }
        ASSERT_TRUE( accepted > 0 && refused > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformBlendFormatTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginBLEND.Format" );

    TestBlendHeaders();
    TestBlendCompression();
    TestBlendRefusals();
    TestBlendSdna();
    TestBlendSdnaUnnamedField();
    TestBlendBlocks();
    TestBlendDamage();
}

/*-------------------------------------------------------------------------*/
