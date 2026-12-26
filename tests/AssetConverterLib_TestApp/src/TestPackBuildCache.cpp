/*
 *  AssetConverterLib_TestApp: Tests of the cache of the step results of a pack build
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#include "TestPackBuildCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE GUCEF_TESTFW_ERRORHERE

/** Ends the test case at the first failure: what follows uses the result */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------*/

static VFS::CVFS&
GetVfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

/** Makes an entry with two files, the first with the text */
static bool
MakeEntry( CPackBuildCache& cache, const CORE::CString& key, const CORE::CString& text, CPackBuildCacheEntry& entry )
{GUCEF_TRACE;

    CORE::CString folder;
    if ( !cache.BeginEntry( key, folder ) || folder.HasSubstr( "work/", true ) != 0 )
        return false;
    GetVfs().CreateDir( folder + "/sub" );
    if ( !WriteWorkFile( folder.CutChars( 5, true ) + "/main.txt", text ) || !WriteWorkFile( folder.CutChars( 5, true ) + "/sub/other.txt", "other" ) || !WriteWorkFile( folder.CutChars( 5, true ) + "/scrap.txt", "scrap" ) )
        return false;
    CPackBuildStepResult result;
    result.SetIsSuccess( true );
    result.SetMainFile( "main.txt" );
    result.GetFiles().push_back( "main.txt" );
    result.GetFiles().push_back( "sub/other.txt" );
    result.SetContentClass( "data" );
    CORE::CDataNode parts( "keyParts", GUCEF_DATATYPE_OBJECT );
    parts.SetAttribute( "op", "copy" );
    return cache.CommitEntry( key, folder, parts, result, entry );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
MakeKey( const char* text )
{GUCEF_TRACE;

    CORE::CDataNode node( "key", GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "text", text );
    return CCanonicalJson::Hash( node );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackBuildCacheTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackBuildCache" );

    GUCEF_TESTFW_TESTCASE( "An entry is found by its key with the files its result names, and an abandoned one never is" )
        try
        {
            MakeWorkFolder( "cachebasic" );
            CPackBuildCache cache;
            CPackBuildCacheEntry entry;
            CPackBuildCacheEntry found;
            CORE::CString folder;
            REQUIRE( !cache.Find( MakeKey( "a" ), found ) && !cache.BeginEntry( MakeKey( "a" ), folder ) );
            REQUIRE( cache.Open( "work/cachebasic/cache", 0 ) && !GetVfs().DirExists( "work/cachebasic/cache" ) );
            REQUIRE( !cache.BeginEntry( "../../escape", folder ) && !cache.Peek( MakeKey( "a" ), found ) );
            REQUIRE( MakeEntry( cache, MakeKey( "a" ), "text a", entry ) );
            REQUIRE( cache.Find( MakeKey( "a" ), found ) && found.GetVfsFolder() == entry.GetVfsFolder() && 2 == found.GetFiles().GetAttCount() && 11 == found.GetSizeInBytes() );
            REQUIRE( "text a" == ReadVfsText( found.GetVfsFolder() + "/main.txt" ) && "main.txt" == found.GetResult().GetMainFile() && !GetVfs().FileExists( found.GetVfsFolder() + "/scrap.txt" ) );
            REQUIRE( cache.BeginEntry( MakeKey( "b" ), folder ) && GetVfs().DirExists( folder ) );
            cache.AbandonEntry( folder );
            REQUIRE( !GetVfs().DirExists( folder ) && !cache.Find( MakeKey( "b" ), found ) );

            // who comes second gets the entry that is there
            CPackBuildCacheEntry second;
            REQUIRE( MakeEntry( cache, MakeKey( "a" ), "text of another run", second ) && second.GetVfsFolder() == entry.GetVfsFolder() && "text a" == ReadVfsText( second.GetVfsFolder() + "/main.txt" ) );

            // another object on the same folder
            CPackBuildCache again;
            REQUIRE( again.Open( "work/cachebasic/cache", 0 ) && again.Peek( MakeKey( "a" ), found ) && again.Find( MakeKey( "a" ), found ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A result that names a file it did not write is no entry; a damaged or incomplete entry is dropped" )
        try
        {
            MakeWorkFolder( "cachedamage" );
            CPackBuildCache cache;
            CPackBuildCacheEntry entry;
            CPackBuildCacheEntry found;
            CORE::CString folder;
            REQUIRE( cache.Open( "work/cachedamage/cache", 0 ) && cache.BeginEntry( MakeKey( "a" ), folder ) );
            CPackBuildStepResult result;
            result.SetIsSuccess( true );
            result.SetMainFile( "absent.txt" );
            result.GetFiles().push_back( "absent.txt" );
            REQUIRE( !cache.CommitEntry( MakeKey( "a" ), folder, CORE::CDataNode(), result, entry ) && !cache.Find( MakeKey( "a" ), found ) );

            // the same size with another byte: planning does not see it, a build does
            REQUIRE( MakeEntry( cache, MakeKey( "a" ), "text a", entry ) && WriteWorkFile( entry.GetVfsFolder().CutChars( 5, true ) + "/main.txt", "text b" ) );
            REQUIRE( cache.Peek( MakeKey( "a" ), found ) && !cache.Find( MakeKey( "a" ), found ) && !cache.Peek( MakeKey( "a" ), found ) );
            REQUIRE( MakeEntry( cache, MakeKey( "a" ), "text a", entry ) && WriteWorkFile( entry.GetVfsFolder().CutChars( 5, true ) + "/main.txt", "longer text" ) );
            REQUIRE( !cache.Peek( MakeKey( "a" ), found ) && !cache.Find( MakeKey( "a" ), found ) );
            REQUIRE( MakeEntry( cache, MakeKey( "a" ), "text a", entry ) && GetVfs().DeleteFile( entry.GetVfsFolder() + "/sub/other.txt", true ) );
            REQUIRE( !cache.Peek( MakeKey( "a" ), found ) && !cache.Find( MakeKey( "a" ), found ) );
            REQUIRE( MakeEntry( cache, MakeKey( "a" ), "text a", entry ) && cache.Find( MakeKey( "a" ), found ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The entries used longest ago go first when the limit is passed, never one that is in use" )
        try
        {
            MakeWorkFolder( "cachetrim" );
            CPackBuildCache cache;
            CPackBuildCacheEntry entry;
            CPackBuildCacheEntry found;
            REQUIRE( cache.Open( "work/cachetrim/cache", 30 ) );
            const char* const names[] = { "a", "b", "c", "d" };
            for ( UInt32 n=0; n<4; ++n )
            {
                REQUIRE( MakeEntry( cache, MakeKey( names[ n ] ), CORE::CString( "text " ) + names[ n ], entry ) );
                MT::PrecisionDelay( 20 );
            }
            cache.MarkUsed( MakeKey( "a" ) );
            CORE::CString::StringVector inUse;
            inUse.push_back( MakeKey( "b" ) );
            const UInt32 removed = cache.Trim( inUse );
            REQUIRE( 2 == removed );
            REQUIRE( cache.Find( MakeKey( "a" ), found ) && cache.Find( MakeKey( "b" ), found ) && !cache.Find( MakeKey( "c" ), found ) && !cache.Find( MakeKey( "d" ), found ) );
            CPackBuildCache open;
            REQUIRE( open.Open( "work/cachetrim/cache", 0 ) && 0 == open.Trim( CORE::CString::StringVector() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The parts of a key come back from the cache, and only a difference is told as one" )
        try
        {
            MakeWorkFolder( "cacheparts" );
            CPackBuildCache cache;
            REQUIRE( cache.Open( "work/cacheparts/cache", 0 ) );
            CPackBuildStep step;
            step.SetOperation( CPackBuildStep::OperationAudio );
            step.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
            step.GetSettings().SetAttribute( "quality", CORE::CVariant( (Float64) 1.0 ) );
            step.GetSettings().SetAttribute( "rate", CORE::CVariant( (Float64) 0.0 ) );
            step.GetSettings().SetAttribute( "format", "ogg" );
            CORE::CString::StringVector inputs;
            inputs.push_back( MakeKey( "input" ) );
            CORE::CDataNode plugins( "plugins", GUCEF_DATATYPE_OBJECT );
            plugins.SetAttribute( "encoder", "1.2.3" );
            CORE::CDataNode parts;
            CORE::CDataNode loaded;
            CORE::CString key;
            CORE::CString other;
            REQUIRE( CPackBuildStepKey::Make( step, 1, inputs, plugins, parts, key ) && 64 == key.Length() );
            REQUIRE( cache.StoreKeyParts( "sample|tone/audio", parts ) && cache.LoadKeyParts( "sample|tone/audio", loaded ) && !cache.LoadKeyParts( "sample|other/audio", loaded ) );
            REQUIRE( cache.LoadKeyParts( "sample|tone/audio", loaded ) );
            const CORE::CString none = CPackBuildStepKey::DescribeDifference( loaded, parts );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildCacheTests: difference \"" << none << "\"" );
            REQUIRE( none.IsNULLOrEmpty() );

            step.GetSettings().SetAttribute( "quality", CORE::CVariant( (Float64) 0.5 ) );
            REQUIRE( CPackBuildStepKey::Make( step, 1, inputs, plugins, parts, other ) && other != key );
            REQUIRE( "the settings changed: quality from 1 to 0.5" == CPackBuildStepKey::DescribeDifference( loaded, parts ) );
            step.GetSettings().SetAttribute( "quality", CORE::CVariant( (Float64) 1.0 ) );
            plugins.SetAttribute( "encoder", "1.2.4" );
            REQUIRE( CPackBuildStepKey::Make( step, 1, inputs, plugins, parts, other ) && other != key && CPackBuildStepKey::DescribeDifference( loaded, parts ).HasSubstr( "a tool changed", true ) >= 0 );
            plugins.SetAttribute( "encoder", "1.2.3" );
            REQUIRE( CPackBuildStepKey::Make( step, 2, inputs, plugins, parts, other ) && other != key );
            REQUIRE( CPackBuildStepKey::Make( step, 1, inputs, plugins, parts, other ) && other == key );
            inputs[ 0 ].Clear();
            REQUIRE( !CPackBuildStepKey::Make( step, 1, inputs, plugins, parts, other ) && other.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
