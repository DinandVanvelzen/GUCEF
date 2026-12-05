/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#include "TestPatcherUtils.h"
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestReleaseManifest.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef CReleaseValidationReport TReport;

/*-------------------------------------------------------------------------*/

/** A manifest that uses every field: platforms, a store component, an optional one, zlib, attributes, an empty file */
static CReleaseManifest
BaseManifest( void )
{
    CReleaseManifest manifest = MakeManifest( "product.one", "stable", 7 );
    manifest.expiresUtc = manifest.createdUtc + 1000;
    manifest.platforms.push_back( CReleaseManifest::SPlatform( "linux", "x86_64" ) );
    manifest.platforms.push_back( CReleaseManifest::SPlatform( "mswin", "" ) );
    manifest.minimumEngineVersion = "2.1";

    CReleaseComponent& core = AddComponent( manifest, "core" );
    core.files.push_back( MakeEntry( "bin/game", "game binary", true ) );
    core.files.push_back( MakeEntry( "data/a.pak", "pak a" ) );
    CReleaseFileEntry zlibEntry = MakeEntry( "data/b.pak", "pak b, stored with zlib" );
    zlibEntry.encoding = CReleaseFileEntry::EncodingZlib;
    zlibEntry.storedSize = 9;
    zlibEntry.attributes[ "hidden" ] = "true";
    zlibEntry.attributes[ "note" ] = "a value with spaces";
    zlibEntry.btv2Root = Sha256Hex( "bittorrent v2 root" );
    core.files.push_back( zlibEntry );
    core.files.push_back( MakeEntry( "empty.txt", "" ) );

    CReleaseComponent& store = AddComponent( manifest, "store.base", CReleaseComponent::OwnershipStore );
    store.files.push_back( MakeEntry( "store/steam_api.dll", "steam api" ) );

    CReleaseComponent& dlc = AddComponent( manifest, "dlc.one", CReleaseComponent::OwnershipLauncher, true );
    dlc.files.push_back( MakeEntry( "dlc/one.pak", "dlc one" ) );
    dlc.files.push_back( MakeEntry( "donn\xC3\xA9" "es/\xC3\xA9t\xC3\xA9.txt", "unicode path" ) );
    return manifest;
}

/*-------------------------------------------------------------------------*/

static bool
Accepts( const CReleaseManifest& manifest )
{
    TReport report;
    manifest.Validate( report );
    if ( !report.IsValid() )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleaseManifest: unexpected rejection: " << report.GetFirstErrorDescription() );
    return report.IsValid();
}

/*-------------------------------------------------------------------------*/

static bool
Rejects( const CReleaseManifest& manifest, TReport::TIssueCode code, const CReleaseDocumentRules::SLimits& limits = CReleaseDocumentRules::SLimits() )
{
    TReport report;
    manifest.Validate( report, limits );
    return !report.IsValid() && report.HasError( code );
}

/*-------------------------------------------------------------------------*/

/** The base manifest with one more file of the given path in the first component */
static CReleaseManifest
WithPath( const CORE::CString& path )
{
    CReleaseManifest manifest = BaseManifest();
    manifest.components[ 0 ].files.push_back( MakeEntry( path, "file at " + path ) );
    return manifest;
}

/*-------------------------------------------------------------------------*/

static bool
SameManifest( const CReleaseManifest& a, const CReleaseManifest& b )
{
    if ( a.format != b.format || a.product != b.product || a.channel != b.channel || a.sequence != b.sequence || a.version != b.version ||
         a.createdUtc != b.createdUtc || a.expiresUtc != b.expiresUtc || a.platforms != b.platforms ||
         a.minimumEngineVersion != b.minimumEngineVersion || a.components.size() != b.components.size() )
        return false;
    for ( size_t c=0; c<a.components.size(); ++c )
    {
        const CReleaseComponent& ca = a.components[ c ];
        const CReleaseComponent& cb = b.components[ c ];
        if ( ca.name != cb.name || ca.ownership != cb.ownership || ca.optional != cb.optional || ca.files != cb.files )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The node of the first file of the first component of a serialised manifest */
static CORE::CDataNode*
FirstFileNode( CORE::CDataNode& root )
{
    CORE::CDataNode* components = root.FindChild( "components" );
    if ( GUCEF_NULL == components || 0 == components->GetNrOfDirectChildNodes() )
        return GUCEF_NULL;
    CORE::CDataNode* component = *components->Begin();
    CORE::CDataNode* files = GUCEF_NULL != component ? component->FindChild( "files" ) : GUCEF_NULL;
    if ( GUCEF_NULL == files || 0 == files->GetNrOfDirectChildNodes() )
        return GUCEF_NULL;
    return *files->Begin();
}

/*-------------------------------------------------------------------------*/

static bool
DeserializesWithFileField( const char* name, const char* value )
{
    CORE::CDataNode root;
    CORE::CDataNodeSerializableSettings settings;
    BaseManifest().Serialize( root, settings );
    CORE::CDataNode* file = FirstFileNode( root );
    if ( GUCEF_NULL == file )
        return true;    // fails the test that expects a refusal
    if ( GUCEF_NULL == value )
        file->DelAttribute( name );
    else
        file->SetAttribute( name, value );
    CReleaseManifest manifest;
    return manifest.Deserialize( root, settings );
}

/*-------------------------------------------------------------------------*/

static bool
DeserializesWithRootField( const char* name, const char* value )
{
    CORE::CDataNode root;
    CORE::CDataNodeSerializableSettings settings;
    BaseManifest().Serialize( root, settings );
    if ( GUCEF_NULL == value )
        root.DelAttribute( name );
    else
        root.SetAttribute( name, value );
    CReleaseManifest manifest;
    return manifest.Deserialize( root, settings );
}

/*-------------------------------------------------------------------------*/

static void
TestRoundTrips( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "RoundTrips" );

    const char* codecs[] = { BinaryCodec, JsonCodec };
    for ( UInt32 c=0; c<2; ++c )
    {
        CORE::CString caseName = CORE::CString( "manifest through " ) + codecs[ c ];
        GUCEF_TESTFW_TESTCASE( caseName.C_String() )
        GUCEF_TESTFW_SKIP_IF( !IsCodecAvailable( codecs[ c ] ), "the data store codec is not available" );
        try
        {

            CReleaseManifest manifest = BaseManifest();
            ASSERT_TRUE( Accepts( manifest ) );
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ToBytes( manifest, codecs[ c ], bytes ) );
            ASSERT_TRUE( bytes.GetDataSize() > 0 );

            CReleaseManifest back;
            ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), codecs[ c ], back ) );
            ASSERT_TRUE( SameManifest( manifest, back ) );
            ASSERT_TRUE( back.hasDeclaredTotalSize && back.declaredTotalSize == manifest.GetTotalSize() );
            for ( size_t i=0; i<back.components.size(); ++i )
                ASSERT_TRUE( back.components[ i ].hasDeclaredSize && back.components[ i ].declaredSize == manifest.components[ i ].GetTotalSize() );
            ASSERT_TRUE( Accepts( back ) );

            // the same model writes the same bytes
            CORE::CDynamicBuffer again;
            ASSERT_TRUE( ToBytes( back, codecs[ c ], again ) );
            ASSERT_TRUE( again == bytes );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END;

        caseName = CORE::CString( "empty manifest through " ) + codecs[ c ];
        GUCEF_TESTFW_TESTCASE( caseName.C_String() )
        GUCEF_TESTFW_SKIP_IF( !IsCodecAvailable( codecs[ c ] ), "the data store codec is not available" );
        try
        {

            CReleaseManifest manifest = MakeManifest( "empty", "beta", 1 );
            ASSERT_TRUE( Accepts( manifest ) );
            ASSERT_TRUE( 0 == manifest.GetFileCount() && 0 == manifest.GetTotalSize() );
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ToBytes( manifest, codecs[ c ], bytes ) );
            CReleaseManifest back;
            ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), codecs[ c ], back ) );
            ASSERT_TRUE( SameManifest( manifest, back ) );
            ASSERT_TRUE( back.components.empty() );
            ASSERT_TRUE( Accepts( back ) );

            // a component without files
            AddComponent( manifest, "nothing" );
            ASSERT_TRUE( ToBytes( manifest, codecs[ c ], bytes ) );
            ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), codecs[ c ], back ) );
            ASSERT_TRUE( 1 == back.components.size() && back.components[ 0 ].files.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END;

        caseName = CORE::CString( "extreme numbers and literal text through " ) + codecs[ c ];
        GUCEF_TESTFW_TESTCASE( caseName.C_String() )
        GUCEF_TESTFW_SKIP_IF( !IsCodecAvailable( codecs[ c ] ), "the data store codec is not available" );
        try
        {

            CReleaseManifest manifest = BaseManifest();
            manifest.sequence = GUCEF_UINT64MAX;
            manifest.createdUtc = GUCEF_UINT64MAX - 1;
            manifest.expiresUtc = 0;
            manifest.version = "$TEMPDIR$ is text, not a variable";
            manifest.components[ 0 ].files.push_back( MakeEntry( "$TEMPDIR$/x.txt", "dollar" ) );
            ASSERT_TRUE( Accepts( manifest ) );
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ToBytes( manifest, codecs[ c ], bytes ) );
            CReleaseManifest back;
            ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), codecs[ c ], back ) );
            ASSERT_TRUE( back.sequence == GUCEF_UINT64MAX );
            ASSERT_TRUE( back.createdUtc == GUCEF_UINT64MAX - 1 );
            ASSERT_TRUE( back.version == manifest.version );
            ASSERT_TRUE( GUCEF_NULL != back.FindFile( "$TEMPDIR$/x.txt" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END;
    }

    GUCEF_TESTFW_TESTCASE( "Clone and copy keep every field" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        CORE::CICloneable* clone = manifest.Clone();
        ASSERT_TRUE( GUCEF_NULL != clone );
        CReleaseManifest* cloned = dynamic_cast< CReleaseManifest* >( clone );
        ASSERT_TRUE( GUCEF_NULL != cloned && SameManifest( manifest, *cloned ) );
        GUCEF_DELETE clone;
        ASSERT_TRUE( manifest.GetClassTypeName() == "GUCEF::PATCHER::CReleaseManifest" );
        CReleaseFileEntry entry = manifest.components[ 0 ].files[ 2 ];
        ASSERT_TRUE( entry == manifest.components[ 0 ].files[ 2 ] );
        ASSERT_TRUE( entry != manifest.components[ 0 ].files[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestIdentityRules( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "IdentityRules" );

    GUCEF_TESTFW_TESTCASE( "format, product, channel, version" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        ASSERT_TRUE( Accepts( manifest ) );

        manifest = BaseManifest(); manifest.format = "gucef-patcher-manifest-v2";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_UNKNOWN_FORMAT ) );

        manifest = BaseManifest(); manifest.product = "";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_IDENTIFIER ) );
        manifest = BaseManifest(); manifest.product = "two words";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_IDENTIFIER ) );
        manifest = BaseManifest(); manifest.product = "a/b";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_IDENTIFIER ) );
        CORE::CString longId;
        for ( UInt32 i=0; i<CReleaseDocumentRules::MaxIdentifierBytes; ++i )
            longId += 'p';
        manifest = BaseManifest(); manifest.product = longId;
        ASSERT_TRUE( Accepts( manifest ) );
        manifest = BaseManifest(); manifest.product = longId + "p";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_IDENTIFIER ) );
        manifest = BaseManifest(); manifest.product = "Product_1.2-x";
        ASSERT_TRUE( Accepts( manifest ) );

        manifest = BaseManifest(); manifest.channel = "be ta";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_IDENTIFIER ) );
        manifest = BaseManifest(); manifest.channel = "beta-2";
        ASSERT_TRUE( Accepts( manifest ) );

        manifest = BaseManifest(); manifest.version = "";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_TEXT ) );
        manifest = BaseManifest(); manifest.version = "1.0\n2";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_TEXT ) );
        manifest = BaseManifest(); manifest.version = "1.0 \xC3\xA9 (release)";
        ASSERT_TRUE( Accepts( manifest ) );
        manifest = BaseManifest(); manifest.minimumEngineVersion = "2\t1";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_TEXT ) );
        manifest = BaseManifest(); manifest.minimumEngineVersion = "";
        ASSERT_TRUE( Accepts( manifest ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "sequence and times" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        manifest.sequence = 0;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_SEQUENCE ) );
        manifest.sequence = 1;
        ASSERT_TRUE( Accepts( manifest ) );

        manifest = BaseManifest(); manifest.createdUtc = 0; manifest.expiresUtc = 0;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_TIMES ) );
        manifest = BaseManifest(); manifest.expiresUtc = manifest.createdUtc;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_TIMES ) );
        manifest = BaseManifest(); manifest.expiresUtc = manifest.createdUtc - 1;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_TIMES ) );
        manifest = BaseManifest(); manifest.expiresUtc = manifest.createdUtc + 1;
        ASSERT_TRUE( Accepts( manifest ) );
        manifest = BaseManifest(); manifest.expiresUtc = 0;
        ASSERT_TRUE( Accepts( manifest ) );

        // expiry: never, before, at, after
        ASSERT_FALSE( manifest.IsExpired( GUCEF_UINT64MAX ) );
        manifest.expiresUtc = 5000;
        ASSERT_FALSE( manifest.IsExpired( 4999 ) );
        ASSERT_TRUE( manifest.IsExpired( 5000 ) );
        ASSERT_TRUE( manifest.IsExpired( 5001 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "platforms" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        ASSERT_TRUE( manifest.SupportsPlatform( "linux", "x86_64" ) );
        ASSERT_FALSE( manifest.SupportsPlatform( "linux", "arm64" ) );
        ASSERT_TRUE( manifest.SupportsPlatform( "mswin", "arm64" ) );     // any arch
        ASSERT_FALSE( manifest.SupportsPlatform( "macos", "arm64" ) );
        manifest.platforms.clear();
        ASSERT_TRUE( manifest.SupportsPlatform( "macos", "arm64" ) );     // no list: anywhere
        ASSERT_TRUE( Accepts( manifest ) );

        manifest = BaseManifest(); manifest.platforms.push_back( CReleaseManifest::SPlatform( "", "x86" ) );
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_IDENTIFIER ) );
        manifest = BaseManifest(); manifest.platforms.push_back( CReleaseManifest::SPlatform( "linux", "x 86" ) );
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_IDENTIFIER ) );
        manifest = BaseManifest(); manifest.platforms.push_back( CReleaseManifest::SPlatform( "macos", "arm64" ) );
        ASSERT_TRUE( Accepts( manifest ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "components" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        manifest.components[ 1 ].ownership = "steam";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_OWNERSHIP ) );
        manifest.components[ 1 ].ownership = CReleaseComponent::OwnershipStore;
        ASSERT_TRUE( Accepts( manifest ) );
        ASSERT_TRUE( manifest.components[ 1 ].IsStoreOwned() );
        ASSERT_FALSE( manifest.components[ 0 ].IsStoreOwned() );

        manifest = BaseManifest(); manifest.components[ 2 ].name = "core";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_DUPLICATE_COMPONENT ) );
        manifest = BaseManifest(); manifest.components[ 2 ].name = "";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_IDENTIFIER ) );
        manifest = BaseManifest(); manifest.components[ 2 ].name = "Core";
        ASSERT_TRUE( Accepts( manifest ) );

        manifest = BaseManifest();
        ASSERT_TRUE( GUCEF_NULL != manifest.FindComponent( "dlc.one" ) && manifest.FindComponent( "dlc.one" )->optional );
        ASSERT_TRUE( GUCEF_NULL == manifest.FindComponent( "dlc.two" ) );
        const CReleaseComponent* component = GUCEF_NULL;
        const CReleaseFileEntry* entry = manifest.FindFile( "store/steam_api.dll", &component );
        ASSERT_TRUE( GUCEF_NULL != entry && GUCEF_NULL != component && "store.base" == component->name );
        ASSERT_TRUE( GUCEF_NULL == manifest.FindFile( "STORE/steam_api.dll" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestPathRules( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "PathRules" );

    GUCEF_TESTFW_TESTCASE( "paths that are refused" )
    try
    {
        ASSERT_TRUE( Rejects( WithPath( "" ), TReport::ISSUE_PATH_EMPTY ) );
        CORE::CString longPath;
        for ( UInt32 i=0; i<103; ++i )
            longPath += "abcdefghi/";
        longPath += "x";
        ASSERT_TRUE( Rejects( WithPath( longPath ), TReport::ISSUE_PATH_TOO_LONG ) );
        ASSERT_TRUE( Rejects( WithPath( "/etc/passwd" ), TReport::ISSUE_PATH_ABSOLUTE ) );
        ASSERT_TRUE( Rejects( WithPath( "C:/Windows/x.dll" ), TReport::ISSUE_PATH_DRIVE_LETTER ) );
        ASSERT_TRUE( Rejects( WithPath( "c:x.dll" ), TReport::ISSUE_PATH_DRIVE_LETTER ) );
        ASSERT_TRUE( Rejects( WithPath( "bin\\game.exe" ), TReport::ISSUE_PATH_BACKSLASH ) );
        ASSERT_TRUE( Rejects( WithPath( "data/file.txt:stream" ), TReport::ISSUE_PATH_INVALID_CHARACTER ) );
        ASSERT_TRUE( Rejects( WithPath( "data/a\x01" "b" ), TReport::ISSUE_PATH_CONTROL_CHARACTER ) );
        ASSERT_TRUE( Rejects( WithPath( "data/a\x7F" "b" ), TReport::ISSUE_PATH_CONTROL_CHARACTER ) );
        ASSERT_TRUE( Rejects( WithPath( "data/a\tb" ), TReport::ISSUE_PATH_CONTROL_CHARACTER ) );
        ASSERT_TRUE( Rejects( WithPath( "data/\xFF\xFE.txt" ), TReport::ISSUE_PATH_INVALID_UTF8 ) );
        ASSERT_TRUE( Rejects( WithPath( "data//a.txt" ), TReport::ISSUE_PATH_EMPTY_SEGMENT ) );
        ASSERT_TRUE( Rejects( WithPath( "data/" ), TReport::ISSUE_PATH_EMPTY_SEGMENT ) );
        ASSERT_TRUE( Rejects( WithPath( "./a.txt" ), TReport::ISSUE_PATH_DOT_SEGMENT ) );
        ASSERT_TRUE( Rejects( WithPath( "data/../../a.txt" ), TReport::ISSUE_PATH_DOT_SEGMENT ) );
        ASSERT_TRUE( Rejects( WithPath( ".." ), TReport::ISSUE_PATH_DOT_SEGMENT ) );
        ASSERT_TRUE( Rejects( WithPath( "data/.." ), TReport::ISSUE_PATH_DOT_SEGMENT ) );
        CORE::CString longSegment;
        for ( UInt32 i=0; i<256; ++i )
            longSegment += 'a';
        ASSERT_TRUE( Rejects( WithPath( "data/" + longSegment ), TReport::ISSUE_PATH_SEGMENT_TOO_LONG ) );
        ASSERT_TRUE( Rejects( WithPath( ".patch/stage/x" ), TReport::ISSUE_PATH_RESERVED ) );
        ASSERT_TRUE( Rejects( WithPath( ".patch" ), TReport::ISSUE_PATH_RESERVED ) );

        // a NUL inside the text of a path
        CORE::CString withNul;
        withNul.Set( "data/a\0b.txt", 12 );
        ASSERT_TRUE( Rejects( WithPath( withNul ), TReport::ISSUE_PATH_CONTROL_CHARACTER ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "paths that are accepted" )
    try
    {
        CORE::CString longSegment;
        for ( UInt32 i=0; i<255; ++i )
            longSegment += 'a';
        ASSERT_TRUE( Accepts( WithPath( "data/" + longSegment ) ) );
        CORE::CString longPath;
        for ( UInt32 i=0; i<102; ++i )
            longPath += "abcdefghi/";
        longPath += "abc";      // 1023 bytes
        ASSERT_TRUE( Accepts( WithPath( longPath ) ) );
        ASSERT_TRUE( Accepts( WithPath( "a" ) ) );
        ASSERT_TRUE( Accepts( WithPath( "data/...three dots/x" ) ) );
        ASSERT_TRUE( Accepts( WithPath( "data/.hidden" ) ) );
        ASSERT_TRUE( Accepts( WithPath( ".patchy/x" ) ) );
        ASSERT_TRUE( Accepts( WithPath( "data/.patch/x" ) ) );
        ASSERT_TRUE( Accepts( WithPath( "data/with space.txt" ) ) );
        ASSERT_TRUE( Accepts( WithPath( "\xE6\x97\xA5\xE6\x9C\xAC/\xF0\x9F\x8E\xAE.txt" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "names Windows cannot store are a warning" )
    try
    {
        const char* unportable[] = { "data/a?.txt", "data/con", "data/NUL.txt", "data/com1.log", "data/trailing.", "data/trailing ", "lpt9/x", "a|b" };
        for ( UInt32 i=0; i<sizeof( unportable ) / sizeof( unportable[ 0 ] ); ++i )
        {
            TReport report;
            WithPath( unportable[ i ] ).Validate( report );
            ASSERT_TRUE( report.IsValid() );
            ASSERT_TRUE( report.HasWarning( TReport::WARNING_UNPORTABLE_NAME ) );
        }
        const char* portable[] = { "data/console.txt", "data/com.txt", "data/com10", "data/lpt0", "auxiliary/x" };
        for ( UInt32 i=0; i<sizeof( portable ) / sizeof( portable[ 0 ] ); ++i )
        {
            TReport report;
            WithPath( portable[ i ] ).Validate( report );
            ASSERT_TRUE( report.IsValid() );
            ASSERT_FALSE( report.HasWarning( TReport::WARNING_UNPORTABLE_NAME ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "duplicates, case collisions and file versus directory" )
    try
    {
        // the same path twice, also across components
        CReleaseManifest manifest = BaseManifest();
        manifest.components[ 2 ].files.push_back( MakeEntry( "data/a.pak", "other content" ) );
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_DUPLICATE_PATH ) );

        // differ only in case: valid, with the warning flag
        manifest = WithPath( "Data/A.pak" );
        TReport report;
        manifest.Validate( report );
        ASSERT_TRUE( report.IsValid() );
        ASSERT_TRUE( report.HasCaseCollisions() );
        report.Clear();
        BaseManifest().Validate( report );
        ASSERT_FALSE( report.HasCaseCollisions() );

        // a file and its own directory in another case
        manifest = WithPath( "DATA" );
        report.Clear();
        manifest.Validate( report );
        ASSERT_TRUE( report.IsValid() );
        ASSERT_TRUE( report.HasCaseCollisions() );

        // a file and its own directory
        ASSERT_TRUE( Rejects( WithPath( "data" ), TReport::ISSUE_FILE_DIRECTORY_CLASH ) );
        ASSERT_TRUE( Rejects( WithPath( "data/a.pak/inner" ), TReport::ISSUE_FILE_DIRECTORY_CLASH ) );
        ASSERT_TRUE( Accepts( WithPath( "data2/a.pak" ) ) );
        ASSERT_TRUE( Accepts( WithPath( "dat" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestEntryRules( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "EntryRules" );

    GUCEF_TESTFW_TESTCASE( "digests and blobs" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        CReleaseFileEntry& entry = manifest.components[ 0 ].files[ 1 ];
        CReleaseFileEntry original = entry;

        entry.sha256 = original.sha256.Uppercase();
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_DIGEST ) );
        entry.sha256 = original.sha256.CutChars( 1, false );
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_DIGEST ) );
        entry.sha256 = original.sha256.CutChars( 1, false ) + "g";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_DIGEST ) );
        entry = original;
        ASSERT_TRUE( Accepts( manifest ) );

        entry.merkleRoot = "";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_MERKLE_ROOT ) );
        entry = original;
        entry.blob = "x";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_BLOB ) );
        entry = original;
        entry.blob = Sha256Hex( "another blob" );
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BLOB_DIGEST_MISMATCH ) );
        entry = original;
        entry.btv2Root = "abc";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_BTV2_ROOT ) );
        entry.btv2Root = Sha256Hex( "root" );
        ASSERT_TRUE( Accepts( manifest ) );
        entry.btv2Root.Clear();
        ASSERT_TRUE( Accepts( manifest ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "encodings and sizes" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        CReleaseFileEntry& entry = manifest.components[ 0 ].files[ 1 ];
        CReleaseFileEntry original = entry;

        entry.encoding = "gzip";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_UNKNOWN_ENCODING ) );
        entry.encoding = "ZLIB";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_UNKNOWN_ENCODING ) );
        entry = original;
        entry.storedSize = entry.size + 1;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_STORED_SIZE_MISMATCH ) );
        entry.encoding = CReleaseFileEntry::EncodingZlib;
        ASSERT_TRUE( Accepts( manifest ) );         // a zlib blob of any size but 0
        entry.storedSize = 0;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_STORED_SIZE_MISMATCH ) );
        entry = original;

        // a file of no bytes has the digest of no bytes
        CReleaseFileEntry& empty = manifest.components[ 0 ].files[ 3 ];
        ASSERT_TRUE( 0 == empty.size && CReleaseDocumentRules::EmptySha256Hex == empty.sha256 );
        ASSERT_TRUE( Accepts( manifest ) );
        empty.sha256 = Sha256Hex( "something" );
        empty.blob = empty.sha256;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_EMPTY_FILE_DIGEST ) );
        empty = MakeEntry( "empty.txt", "" );
        empty.encoding = CReleaseFileEntry::EncodingZlib;
        empty.storedSize = 8;
        ASSERT_TRUE( Accepts( manifest ) );

        // too large for any product
        manifest = BaseManifest();
        manifest.components[ 0 ].files[ 1 ].size = CReleaseDocumentRules::MaxTotalSize + 1;
        manifest.components[ 0 ].files[ 1 ].storedSize = CReleaseDocumentRules::MaxTotalSize + 1;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_FILE_TOO_LARGE ) );
        manifest.components[ 0 ].files[ 1 ].size = CReleaseDocumentRules::MaxTotalSize / 2 + 1;
        manifest.components[ 0 ].files[ 1 ].storedSize = manifest.components[ 0 ].files[ 1 ].size;
        manifest.components[ 0 ].files[ 0 ].size = CReleaseDocumentRules::MaxTotalSize / 2 + 1;
        manifest.components[ 0 ].files[ 0 ].storedSize = manifest.components[ 0 ].files[ 0 ].size;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_TOTAL_TOO_LARGE ) );
        manifest.components[ 0 ].files[ 0 ].size = CReleaseDocumentRules::MaxTotalSize / 4;
        manifest.components[ 0 ].files[ 0 ].storedSize = manifest.components[ 0 ].files[ 0 ].size;
        ASSERT_TRUE( Accepts( manifest ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "entries of one blob agree" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        CReleaseFileEntry copy = manifest.components[ 0 ].files[ 1 ];
        copy.path = "data/copy-of-a.pak";
        manifest.components[ 2 ].files.push_back( copy );
        ASSERT_TRUE( Accepts( manifest ) );         // the same content twice is fine

        manifest.components[ 2 ].files.back().encoding = CReleaseFileEntry::EncodingZlib;
        manifest.components[ 2 ].files.back().storedSize = 3;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BLOB_INCONSISTENT ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "attributes" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        CReleaseFileEntry& entry = manifest.components[ 0 ].files[ 1 ];
        entry.attributes[ "bad name" ] = "x";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_ATTRIBUTE ) );
        entry.attributes.clear();
        entry.attributes[ "readonly" ] = "line\nbreak";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_ATTRIBUTE ) );
        entry.attributes.clear();
        for ( UInt32 i=0; i<CReleaseFileEntry::MaxAttributes; ++i )
            entry.attributes[ "a" + CORE::ToString( i ) ] = "v";
        ASSERT_TRUE( Accepts( manifest ) );
        entry.attributes[ "one.too.many" ] = "v";
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_BAD_ATTRIBUTE ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestRollupsAndLimits( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "RollupsAndLimits" );

    GUCEF_TESTFW_TESTCASE( "size roll-ups" )
    try
    {
        CReleaseManifest manifest = BaseManifest();
        UInt64 core = 0;
        UInt64 coreStored = 0;
        for ( size_t i=0; i<manifest.components[ 0 ].files.size(); ++i )
        {
            core += manifest.components[ 0 ].files[ i ].size;
            coreStored += manifest.components[ 0 ].files[ i ].storedSize;
        }
        ASSERT_TRUE( manifest.components[ 0 ].GetTotalSize() == core );
        ASSERT_TRUE( manifest.components[ 0 ].GetTotalStoredSize() == coreStored );
        ASSERT_TRUE( manifest.GetTotalSize() == core + manifest.components[ 1 ].GetTotalSize() + manifest.components[ 2 ].GetTotalSize() );
        ASSERT_TRUE( 7 == manifest.GetFileCount() );
        ASSERT_TRUE( manifest.GetTotalStoredSize() < manifest.GetTotalSize() );   // the zlib entry

        manifest.components[ 0 ].hasDeclaredSize = true;
        manifest.components[ 0 ].declaredSize = core;
        manifest.hasDeclaredTotalSize = true;
        manifest.declaredTotalSize = manifest.GetTotalSize();
        ASSERT_TRUE( Accepts( manifest ) );
        manifest.components[ 0 ].declaredSize = core + 1;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_SIZE_ROLLUP_MISMATCH ) );
        manifest.components[ 0 ].declaredSize = core;
        manifest.declaredTotalSize = manifest.GetTotalSize() - 1;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_SIZE_ROLLUP_MISMATCH ) );

        // a document that states other sizes than its files is refused once read
        manifest = BaseManifest();
        CORE::CDataNode root;
        CORE::CDataNodeSerializableSettings settings;
        ASSERT_TRUE( manifest.Serialize( root, settings ) );
        root.SetAttribute( "totalSize", "1" );
        CReleaseManifest read;
        ASSERT_TRUE( read.Deserialize( root, settings ) );
        ASSERT_TRUE( Rejects( read, TReport::ISSUE_SIZE_ROLLUP_MISMATCH ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "stops for absurd documents" )
    try
    {
        CReleaseDocumentRules::SLimits limits;
        ASSERT_TRUE( CReleaseDocumentRules::MaxFiles == limits.maxFiles );
        ASSERT_TRUE( CReleaseDocumentRules::MaxComponents == limits.maxComponents );
        ASSERT_TRUE( CReleaseDocumentRules::MaxTotalSize == limits.maxTotalSize );

        CReleaseManifest manifest = BaseManifest();     // 7 files, 3 components, 2 platforms
        limits.maxFiles = 6;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_TOO_MANY_FILES, limits ) );
        limits.maxFiles = 7;
        TReport report;
        manifest.Validate( report, limits );
        ASSERT_TRUE( report.IsValid() );

        limits = CReleaseDocumentRules::SLimits();
        limits.maxComponents = 2;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_TOO_MANY_COMPONENTS, limits ) );
        limits.maxComponents = 3;
        limits.maxPlatforms = 1;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_TOO_MANY_PLATFORMS, limits ) );
        limits.maxPlatforms = 2;
        limits.maxFileSize = 10;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_FILE_TOO_LARGE, limits ) );
        limits.maxFileSize = 100;
        limits.maxTotalSize = manifest.GetTotalSize() - 1;
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_TOTAL_TOO_LARGE, limits ) );
        limits.maxTotalSize = manifest.GetTotalSize();
        report.Clear();
        manifest.Validate( report, limits );
        ASSERT_TRUE( report.IsValid() );

        // with the default stops
        manifest = BaseManifest();
        for ( UInt32 i=0; i<=CReleaseDocumentRules::MaxComponents; ++i )
            AddComponent( manifest, "c" + CORE::ToString( i ) );
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_TOO_MANY_COMPONENTS ) );
        manifest = BaseManifest();
        for ( UInt32 i=0; i<=CReleaseDocumentRules::MaxPlatforms; ++i )
            manifest.platforms.push_back( CReleaseManifest::SPlatform( "os" + CORE::ToString( i ), "" ) );
        ASSERT_TRUE( Rejects( manifest, TReport::ISSUE_TOO_MANY_PLATFORMS ) );

        // the report keeps a bounded number of issues and counts them all
        manifest = BaseManifest();
        for ( UInt32 i=0; i<1000; ++i )
            manifest.components[ 0 ].files.push_back( MakeEntry( "/absolute" + CORE::ToString( i ), "x" ) );
        report.Clear();
        manifest.Validate( report );
        ASSERT_TRUE( report.GetErrorCount() >= 1000 );
        ASSERT_TRUE( report.GetErrors().size() == TReport::MaxKeptIssues );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestDeserializeRefusals( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "DeserializeRefusals" );

    GUCEF_TESTFW_TESTCASE( "malformed fields are refused" )
    try
    {
        ASSERT_TRUE( DeserializesWithFileField( "size", "5" ) );
        ASSERT_FALSE( DeserializesWithFileField( "size", "12a" ) );
        ASSERT_FALSE( DeserializesWithFileField( "size", "-1" ) );
        ASSERT_FALSE( DeserializesWithFileField( "size", " 5" ) );
        ASSERT_FALSE( DeserializesWithFileField( "size", "1.5" ) );
        ASSERT_FALSE( DeserializesWithFileField( "size", "18446744073709551616" ) );
        ASSERT_TRUE( DeserializesWithFileField( "size", "18446744073709551615" ) );
        ASSERT_FALSE( DeserializesWithFileField( "size", GUCEF_NULL ) );
        ASSERT_FALSE( DeserializesWithFileField( "storedSize", GUCEF_NULL ) );
        ASSERT_FALSE( DeserializesWithFileField( "executable", "yes" ) );
        ASSERT_TRUE( DeserializesWithFileField( "executable", "false" ) );
        ASSERT_TRUE( DeserializesWithFileField( "executable", GUCEF_NULL ) );
        ASSERT_FALSE( DeserializesWithFileField( "attributes", "not a map" ) );

        ASSERT_FALSE( DeserializesWithRootField( "format", "gucef-patcher-pointer-v1" ) );
        ASSERT_FALSE( DeserializesWithRootField( "format", GUCEF_NULL ) );
        ASSERT_FALSE( DeserializesWithRootField( "sequence", GUCEF_NULL ) );
        ASSERT_FALSE( DeserializesWithRootField( "sequence", "0x10" ) );
        ASSERT_FALSE( DeserializesWithRootField( "createdUtc", GUCEF_NULL ) );
        ASSERT_TRUE( DeserializesWithRootField( "expiresUtc", GUCEF_NULL ) );
        ASSERT_FALSE( DeserializesWithRootField( "expiresUtc", "never" ) );
        ASSERT_FALSE( DeserializesWithRootField( "totalSize", "lots" ) );

        // a value where a list of components belongs
        CORE::CDataNode root;
        CORE::CDataNodeSerializableSettings settings;
        root.SetAttribute( "format", CReleaseManifest::FormatName );
        root.SetAttribute( "product", "p" );
        root.SetAttribute( "channel", "c" );
        root.SetAttribute( "sequence", "1" );
        root.SetAttribute( "version", "1" );
        root.SetAttribute( "createdUtc", "1" );
        CReleaseManifest manifest;
        ASSERT_TRUE( manifest.Deserialize( root, settings ) );
        root.SetAttribute( "components", "none" );
        ASSERT_FALSE( manifest.Deserialize( root, settings ) );

        // a refused document leaves the model as it was
        CReleaseManifest kept = BaseManifest();
        ASSERT_FALSE( kept.Deserialize( root, settings ) );
        ASSERT_TRUE( SameManifest( kept, BaseManifest() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestMalformedDocuments( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "MalformedDocuments" );

    const char* codecs[] = { BinaryCodec, JsonCodec };
    for ( UInt32 c=0; c<2; ++c )
    {
        CORE::CString caseName = CORE::CString( "truncated and mutated documents through " ) + codecs[ c ];
        GUCEF_TESTFW_CLASSIFIED_TESTCASE( caseName.C_String(), caseName.HasSubstr( "through dnc" ) >= 0 ? GUCEF_TESTFW_LONG_RUNNING : GUCEF_TESTFW_FUNCTIONAL )
        GUCEF_TESTFW_SKIP_IF( !IsCodecAvailable( codecs[ c ] ), "the data store codec is not available" );
        try
        {

            CORE::CDynamicBuffer original;
            ASSERT_TRUE( ToBytes( BaseManifest(), codecs[ c ], original ) );
            const UInt32 size = original.GetDataSize();
            const UInt8* bytes = static_cast< const UInt8* >( original.GetConstBufferPtr() );

            // the signature of the original, so every changed document is shown to be refused before it is parsed
            bool haveSignature = IsSignatureCodecAvailable();
            CTrustedKeySet keys;
            CSignedDocument signedOriginal;
            if ( haveSignature )
            {
                UInt8 seed[ CSignedDocument::PrivateKeySeedSize ];
                for ( UInt32 i=0; i<sizeof( seed ); ++i )
                    seed[ i ] = (UInt8) ( 0x40 + i );
                UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
                ASSERT_TRUE( DRN::CDRNCrypto::GetSignaturePublicKey( seed, publicKey ) );
                ASSERT_TRUE( keys.AddKey( CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) ) ) );
                signedOriginal.SetDocument( original );
                ASSERT_TRUE( signedOriginal.Sign( CSignedDocument::DOCUMENTKIND_MANIFEST, seed ) );
                ASSERT_TRUE( CSignedDocument::VERIFY_OK == signedOriginal.Verify( CSignedDocument::DOCUMENTKIND_MANIFEST, keys, 1 ) );
            }

            UInt32 parsed = 0;
            UInt32 refused = 0;
            UInt32 signatureFailures = 0;
            UInt32 candidates = 0;
            CTestRandom random( 0x5eed + c );
            UInt32 truncationStep = size > 1500 ? size / 1500 : 1;
            UInt32 total = size / truncationStep + 1500;
            for ( UInt32 round=0; round<total; ++round )
            {
                CORE::CDynamicBuffer candidate;
                if ( round * truncationStep < size )
                {
                    candidate.Append( bytes, round * truncationStep );
                }
                else
                {
                    candidate.Append( bytes, size );
                    UInt8* mutable_bytes = static_cast< UInt8* >( candidate.GetBufferPtr() );
                    UInt32 changes = 1 + random.Below( 8 );
                    for ( UInt32 m=0; m<changes; ++m )
                    {
                        UInt32 position = random.Below( size );
                        UInt8 value = (UInt8) random.Next();
                        mutable_bytes[ position ] = value == bytes[ position ] ? (UInt8) ( value ^ 0x01 ) : value;
                    }
                }
                ++candidates;

                if ( haveSignature )
                {
                    CSignedDocument tampered;
                    tampered.SetDocument( candidate );
                    tampered.SetSignature( signedOriginal.GetKeyId(), signedOriginal.GetSignatureHex() );
                    if ( CSignedDocument::VERIFY_BAD_SIGNATURE == tampered.Verify( CSignedDocument::DOCUMENTKIND_MANIFEST, keys, 1 ) )
                        ++signatureFailures;
                }

                CReleaseManifest manifest;
                if ( FromBytes( candidate.GetConstBufferPtr(), candidate.GetDataSize(), codecs[ c ], manifest ) )
                {
                    TReport report;
                    manifest.Validate( report );
                    ++parsed;
                }
                else
                {
                    ++refused;
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleaseManifest: " << candidates << " malformed " << codecs[ c ] << " documents of " << size <<
                       " bytes: " << refused << " refused by the reader, " << parsed << " read (and validated), " << signatureFailures << " refused by the signature" );
            ASSERT_TRUE( parsed + refused == candidates );
            if ( haveSignature )
                ASSERT_TRUE( signatureFailures == candidates );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END;
    }
}

/*-------------------------------------------------------------------------*/

void
PerformReleaseManifestTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ReleaseManifest" );

    TestRoundTrips();
    TestIdentityRules();
    TestPathRules();
    TestEntryRules();
    TestRollupsAndLimits();
    TestDeserializeRefusals();
    TestMalformedDocuments();
}

/*-------------------------------------------------------------------------*/
