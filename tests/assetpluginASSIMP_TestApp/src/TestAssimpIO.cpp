/*
 *  assetpluginASSIMP_TestApp: tests of the file system of assimp over the VFS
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

#include "assetpluginASSIMP_CAssimpVfsIOSystem.h"
#include "assetpluginASSIMP_CAssimpVfsIOStream.h"
#include "TestAssimpSupport.h"
#include "TestAssimpIO.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::ASSIMP;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

/*-------------------------------------------------------------------------*/

static void
TestPaths( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "IO system: paths are collapsed, names are found in any case, missing files are not found" )
    try
    {
        MakeWorkFolder( "io" );
        REQUIRE( WriteWorkText( "io/Model.TXT", "0123456789" ) );
        REQUIRE( WriteWorkText( "io/sub/Other.dat", "abc" ) );

        CAssimpVfsIOSystem files;
        ASSERT_TRUE( files.Exists( "work/io/Model.TXT" ) );
        ASSERT_TRUE( files.Exists( "work/io/model.txt" ) );
        ASSERT_TRUE( files.Exists( "work/io/MODEL.txt" ) );
        ASSERT_TRUE( files.Exists( "work/io/sub/../Model.TXT" ) );
        ASSERT_TRUE( files.Exists( "work/io/./sub/other.DAT" ) );
        ASSERT_TRUE( files.Exists( "work\\io\\sub\\Other.dat" ) );
        ASSERT_FALSE( files.Exists( "work/io/missing.txt" ) );
        ASSERT_FALSE( files.Exists( "work/nofolder/model.txt" ) );
        ASSERT_FALSE( files.Exists( "" ) );
        ASSERT_FALSE( files.Exists( GUCEF_NULL ) );

        ASSERT_TRUE( '/' == files.getOsSeparator() );
        ASSERT_TRUE( "work/io/Model.TXT" == CAssimpVfsIOSystem::ResolveFile( "work/io/model.txt" ) );
        ASSERT_TRUE( CAssimpVfsIOSystem::ResolveFile( "work/io/nope.txt" ).IsNULLOrEmpty() );
        ASSERT_TRUE( "a/c" == CAssimpVfsIOSystem::Collapse( "a/b/../c" ) );
        ASSERT_TRUE( "a/b" == CAssimpVfsIOSystem::Collapse( "./a//b/." ) );
        ASSERT_TRUE( "c" == CAssimpVfsIOSystem::Collapse( "../c" ) );

        ASSERT_TRUE( files.ComparePaths( "work/io/Model.TXT", "WORK/io/../io/model.txt" ) );
        ASSERT_FALSE( files.ComparePaths( "work/io/Model.TXT", "work/io/Other.TXT" ) );
        ASSERT_FALSE( files.ComparePaths( GUCEF_NULL, "work/io/Model.TXT" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStream( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "IO stream: reads, seeks, tells and has a size; a file that is missing is no stream; a file is never opened for writing" )
    try
    {
        MakeWorkFolder( "io_stream" );
        REQUIRE( WriteWorkText( "io_stream/Data.bin", "0123456789" ) );

        CAssimpVfsIOSystem files;
        Assimp::IOStream* stream = files.Open( "work/io_stream/data.BIN", "rb" );
        REQUIRE( GUCEF_NULL != stream );
        ASSERT_TRUE( 10 == stream->FileSize() );
        ASSERT_TRUE( 0 == stream->Tell() );

        char buffer[ 16 ];
        memset( buffer, 0, sizeof( buffer ) );
        ASSERT_TRUE( 4 == stream->Read( buffer, 1, 4 ) );
        ASSERT_TRUE( 0 == memcmp( buffer, "0123", 4 ) );
        ASSERT_TRUE( 4 == stream->Tell() );

        // elements of 2 bytes: 2 elements are 4 bytes
        ASSERT_TRUE( 2 == stream->Read( buffer, 2, 2 ) );
        ASSERT_TRUE( 0 == memcmp( buffer, "4567", 4 ) );
        ASSERT_TRUE( 8 == stream->Tell() );

        ASSERT_TRUE( aiReturn_SUCCESS == stream->Seek( 2, aiOrigin_SET ) );
        ASSERT_TRUE( 2 == stream->Tell() );
        ASSERT_TRUE( 1 == stream->Read( buffer, 1, 1 ) && '2' == buffer[ 0 ] );
        ASSERT_TRUE( aiReturn_SUCCESS == stream->Seek( 3, aiOrigin_CUR ) );
        ASSERT_TRUE( 6 == stream->Tell() );
        ASSERT_TRUE( aiReturn_SUCCESS == stream->Seek( 0, aiOrigin_END ) );
        ASSERT_TRUE( 10 == stream->Tell() );
        ASSERT_TRUE( 0 == stream->Read( buffer, 1, 1 ) );

        // more than the file holds: what is there is read
        ASSERT_TRUE( aiReturn_SUCCESS == stream->Seek( 8, aiOrigin_SET ) );
        ASSERT_TRUE( 2 == stream->Read( buffer, 1, 6 ) );
        ASSERT_TRUE( 0 == memcmp( buffer, "89", 2 ) );

        // nothing is written
        ASSERT_TRUE( 0 == stream->Write( "xx", 1, 2 ) );
        stream->Flush();
        ASSERT_TRUE( 10 == stream->FileSize() );
        files.Close( stream );

        ASSERT_TRUE( GUCEF_NULL == files.Open( "work/io_stream/nope.bin", "rb" ) );
        ASSERT_TRUE( GUCEF_NULL == files.Open( "work/io_stream/Data.bin", "wb" ) );
        ASSERT_TRUE( GUCEF_NULL == files.Open( "work/io_stream/Data.bin", "r+" ) );
        ASSERT_TRUE( GUCEF_NULL == files.Open( "work/io_stream/Data.bin", "ab" ) );
        ASSERT_TRUE( GUCEF_NULL == files.Open( "work/io_stream/new.bin", "wb" ) );
        ASSERT_FALSE( files.Exists( "work/io_stream/new.bin" ) );

        // the file is as it was
        CORE::CString content;
        ASSERT_TRUE( CORE::FileExists( WorkDiskPath( "io_stream/Data.bin" ) ) );
        CAssimpVfsIOSystem again;
        Assimp::IOStream* reopened = again.Open( "work/io_stream/Data.bin" );
        REQUIRE( GUCEF_NULL != reopened );
        ASSERT_TRUE( 10 == reopened->FileSize() );
        again.Close( reopened );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLargeRead( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "IO stream: a file of a few MB reads whole, in one request and in pieces, with the bytes in place" )
    try
    {
        MakeWorkFolder( "io_large" );
        const UInt32 size = 3 * 1024 * 1024 + 17;
        GUCEF::vector< UInt8 > bytes( size );
        for ( UInt32 i=0; i<size; ++i )
            bytes[ i ] = (UInt8) ( ( i * 7 + ( i >> 8 ) ) & 0xFF );
        REQUIRE( WriteWorkFile( "io_large/big.bin", &bytes[ 0 ], size ) );

        CAssimpVfsIOSystem files;
        Assimp::IOStream* stream = files.Open( "work/io_large/big.bin", "rb" );
        REQUIRE( GUCEF_NULL != stream );
        ASSERT_TRUE( size == stream->FileSize() );

        GUCEF::vector< UInt8 > whole( size );
        ASSERT_TRUE( size == stream->Read( &whole[ 0 ], 1, size ) );
        ASSERT_TRUE( 0 == memcmp( &whole[ 0 ], &bytes[ 0 ], size ) );

        ASSERT_TRUE( aiReturn_SUCCESS == stream->Seek( 0, aiOrigin_SET ) );
        GUCEF::vector< UInt8 > pieces( size );
        UInt32 done = 0;
        while ( done < size )
        {
            const UInt32 step = size - done < 4096 ? size - done : 4096;
            const size_t read = stream->Read( &pieces[ done ], 1, step );
            if ( read != step )
                break;
            done += step;
        }
        ASSERT_TRUE( size == done );
        ASSERT_TRUE( 0 == memcmp( &pieces[ 0 ], &bytes[ 0 ], size ) );
        files.Close( stream );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOpenedFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "IO system: the opened files are kept once each, under the name of the file" )
    try
    {
        MakeWorkFolder( "io_opened" );
        REQUIRE( WriteWorkText( "io_opened/First.txt", "1" ) );
        REQUIRE( WriteWorkText( "io_opened/second.txt", "2" ) );

        CAssimpVfsIOSystem files;
        ASSERT_TRUE( files.GetOpenedFiles().empty() );
        files.Close( files.Open( "work/io_opened/first.TXT" ) );
        files.Close( files.Open( "work/io_opened/First.txt" ) );
        files.Close( files.Open( "work/io_opened/second.txt" ) );
        files.Close( files.Open( "work/io_opened/missing.txt" ) );
        ASSERT_TRUE( 2 == files.GetOpenedFiles().size() );
        ASSERT_TRUE( "work/io_opened/First.txt" == files.GetOpenedFiles()[ 0 ] );
        ASSERT_TRUE( "work/io_opened/second.txt" == files.GetOpenedFiles()[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestInvalidStream( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "IO stream: a stream without a file reads nothing, has no size and cannot seek" )
    try
    {
        const VFS::TBasicVfsResourcePtr nothing;
        CAssimpVfsIOStream stream( nothing );
        ASSERT_FALSE( stream.IsValid() );
        char buffer[ 4 ];
        ASSERT_TRUE( 0 == stream.Read( buffer, 1, 4 ) );
        ASSERT_TRUE( 0 == stream.FileSize() && 0 == stream.Tell() );
        ASSERT_TRUE( aiReturn_FAILURE == stream.Seek( 0, aiOrigin_SET ) );
        ASSERT_TRUE( 0 == stream.Write( "x", 1, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssimpIOTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginASSIMP.IO" );
    TestPaths();
    TestStream();
    TestLargeRead();
    TestOpenedFiles();
    TestInvalidStream();
}

/*-------------------------------------------------------------------------*/
