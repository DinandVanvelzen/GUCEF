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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#include "TestPatcherUtils.h"
#include "TestChannelPointer.h"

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

static CChannelPointer
BasePointer( void )
{
    CChannelPointer pointer;
    pointer.product = "product.one";
    pointer.channel = "stable";
    pointer.sequence = 7;
    pointer.manifestSha256 = Sha256Hex( "the manifest bytes" );
    pointer.manifestName = "7-" + pointer.manifestSha256 + ".json";
    pointer.createdUtc = 1764000000123ULL;
    return pointer;
}

/*-------------------------------------------------------------------------*/

static bool
Rejects( const CChannelPointer& pointer, TReport::TIssueCode code )
{
    TReport report;
    pointer.Validate( report );
    return !report.IsValid() && report.HasError( code );
}

/*-------------------------------------------------------------------------*/

void
PerformChannelPointerTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ChannelPointer" );

    const char* codecs[] = { BinaryCodec, JsonCodec };
    for ( UInt32 c=0; c<2; ++c )
    {
        CORE::CString caseName = CORE::CString( "round trip through " ) + codecs[ c ];
        GUCEF_TESTFW_TESTCASE( caseName.C_String() )
        GUCEF_TESTFW_SKIP_IF( !IsCodecAvailable( codecs[ c ] ), "the data store codec is not available" );
        try
        {
            CChannelPointer pointer = BasePointer();
            pointer.sequence = GUCEF_UINT64MAX;
            ASSERT_TRUE( pointer.IsValid() );
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ToBytes( pointer, codecs[ c ], bytes ) );
            CChannelPointer back;
            ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), codecs[ c ], back ) );
            ASSERT_TRUE( back == pointer );
            ASSERT_TRUE( back.IsValid() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END;
    }

    GUCEF_TESTFW_TESTCASE( "validation rules" )
    try
    {
        CChannelPointer pointer = BasePointer();
        ASSERT_TRUE( pointer.IsValid() );

        pointer = BasePointer(); pointer.format = "gucef-patcher-manifest-v1";
        ASSERT_TRUE( Rejects( pointer, TReport::ISSUE_UNKNOWN_FORMAT ) );
        pointer = BasePointer(); pointer.product = "a b";
        ASSERT_TRUE( Rejects( pointer, TReport::ISSUE_BAD_IDENTIFIER ) );
        pointer = BasePointer(); pointer.channel = "";
        ASSERT_TRUE( Rejects( pointer, TReport::ISSUE_BAD_IDENTIFIER ) );
        pointer = BasePointer(); pointer.sequence = 0;
        ASSERT_TRUE( Rejects( pointer, TReport::ISSUE_BAD_SEQUENCE ) );
        pointer.sequence = 1;
        ASSERT_TRUE( pointer.IsValid() );
        pointer = BasePointer(); pointer.createdUtc = 0;
        ASSERT_TRUE( Rejects( pointer, TReport::ISSUE_BAD_TIMES ) );
        pointer = BasePointer(); pointer.manifestSha256 = pointer.manifestSha256.Uppercase();
        ASSERT_TRUE( Rejects( pointer, TReport::ISSUE_BAD_DIGEST ) );
        pointer = BasePointer(); pointer.manifestSha256 = "";
        ASSERT_TRUE( Rejects( pointer, TReport::ISSUE_BAD_DIGEST ) );

        const char* badNames[] = { "", "../7.json", "/abs/7.json", "C:/7.json", "a\\7.json", "a//7.json", ".patch/7.json", "7.json:x" };
        for ( UInt32 i=0; i<sizeof( badNames ) / sizeof( badNames[ 0 ] ); ++i )
        {
            pointer = BasePointer();
            pointer.manifestName = badNames[ i ];
            ASSERT_TRUE( Rejects( pointer, TReport::ISSUE_BAD_MANIFEST_NAME ) );
        }
        pointer = BasePointer(); pointer.manifestName = "sub/7-x.json";
        ASSERT_TRUE( pointer.IsValid() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "malformed fields are refused" )
    try
    {
        CORE::CDataNode root;
        CORE::CDataNodeSerializableSettings settings;
        ASSERT_TRUE( BasePointer().Serialize( root, settings ) );
        CChannelPointer pointer;
        ASSERT_TRUE( pointer.Deserialize( root, settings ) );

        CORE::CDataNode broken( root );
        broken.SetAttribute( "sequence", "seven" );
        ASSERT_FALSE( pointer.Deserialize( broken, settings ) );
        broken = root;
        broken.DelAttribute( "sequence" );
        ASSERT_FALSE( pointer.Deserialize( broken, settings ) );
        broken = root;
        broken.DelAttribute( "createdUtc" );
        ASSERT_FALSE( pointer.Deserialize( broken, settings ) );
        broken = root;
        broken.SetAttribute( "format", "gucef-patcher-manifest-v1" );
        ASSERT_FALSE( pointer.Deserialize( broken, settings ) );
        ASSERT_TRUE( pointer == BasePointer() );    // a refused document changes nothing
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "consistency with the manifest pointed at" )
    try
    {
        CChannelPointer pointer = BasePointer();
        CReleaseManifest manifest = MakeManifest( "product.one", "stable", 7 );
        ASSERT_TRUE( pointer.IsConsistentWith( manifest, pointer.manifestSha256 ) );
        ASSERT_FALSE( pointer.IsConsistentWith( manifest, Sha256Hex( "other bytes" ) ) );
        manifest.sequence = 8;
        ASSERT_FALSE( pointer.IsConsistentWith( manifest, pointer.manifestSha256 ) );
        manifest.sequence = 6;
        ASSERT_FALSE( pointer.IsConsistentWith( manifest, pointer.manifestSha256 ) );
        manifest = MakeManifest( "product.two", "stable", 7 );
        ASSERT_FALSE( pointer.IsConsistentWith( manifest, pointer.manifestSha256 ) );
        manifest = MakeManifest( "product.one", "beta", 7 );
        ASSERT_FALSE( pointer.IsConsistentWith( manifest, pointer.manifestSha256 ) );

        // an empty digest in the pointer matches nothing, not even an empty one
        manifest = MakeManifest( "product.one", "stable", 7 );
        pointer.manifestSha256.Clear();
        ASSERT_FALSE( pointer.IsConsistentWith( manifest, CORE::CString::Empty ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
