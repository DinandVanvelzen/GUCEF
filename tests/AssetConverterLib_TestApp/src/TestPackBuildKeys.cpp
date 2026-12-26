/*
 *  AssetConverterLib_TestApp: Tests of the key sources of a pack build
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

#include <string.h>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX || GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #include <sys/stat.h>
#endif

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#include "TestPackBuildKeys.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------*/

static bool
WriteKeyFile( const CORE::CString& relativePath, const void* data, UInt32 size )
{GUCEF_TRACE;

    CORE::CString problem;
    return CORE::CreateOwnerOnlyFile( WorkDiskPath( relativePath ), data, size, problem );
}

/*-------------------------------------------------------------------------*/

static bool
WriteKeyFile( const CORE::CString& relativePath, const CORE::CString& text )
{GUCEF_TRACE;

    return WriteKeyFile( relativePath, text.C_String(), text.ByteSize() - 1 );
}

/*-------------------------------------------------------------------------*/

static EPackKeyAnswer
Ask( CIPackBuildKeySource& source, const CORE::CString& name, CORE::CSecureBuffer& secret, CORE::CString& reason )
{GUCEF_TRACE;

    CPackBuildKeyRequest request;
    request.SetName( name );
    reason.Clear();
    return source.GetSecret( request, secret, reason );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackBuildKeyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackBuildKeys" );

    GUCEF_TESTFW_TESTCASE( "The name of the environment variable of a key" )
    try
    {
        ASSERT_TRUE( CPackBuildFileKeySource::MakeEnvironmentName( "release-signing" ) == "GUCEF_PACK_KEYFILE_RELEASE_SIGNING" );
        ASSERT_TRUE( CPackBuildFileKeySource::MakeEnvironmentName( "Key 2.b" ) == "GUCEF_PACK_KEYFILE_KEY_2_B" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A key file holds 32 bytes or 64 hexadecimal digits and is readable by its owner only" )
    try
    {
        MakeWorkFolder( "packkeys" );
        UInt8 raw[ 32 ];
        for ( UInt32 i=0; i<32; ++i )
            raw[ i ] = (UInt8) ( 200 + i );
        const CORE::CString hex = CORE::ConvertBytesToLowerHexString( raw, 32 );
        ASSERT_TRUE( WriteKeyFile( "packkeys/raw.key", raw, 32 ) );
        ASSERT_TRUE( WriteKeyFile( "packkeys/hex.key", hex + "\n" ) );
        ASSERT_TRUE( WriteKeyFile( "packkeys/upper.key", " " + hex.Uppercase() + "\r\n" ) );
        ASSERT_TRUE( WriteKeyFile( "packkeys/short.key", hex.CutChars( 2, false ) ) );
        ASSERT_TRUE( WriteKeyFile( "packkeys/text.key", CORE::CString( "zz" ) + hex.CutChars( 2, false ) ) );
        ASSERT_TRUE( WriteWorkFile( "packkeys/open.key", hex ) );

        CPackBuildFileKeySource source;
        source.SetUseEnvironment( false );
        source.AddKeyFile( "raw", WorkDiskPath( "packkeys/raw.key" ) );
        source.AddKeyFile( "hex", WorkDiskPath( "packkeys/hex.key" ) );
        source.AddKeyFile( "upper", WorkDiskPath( "packkeys/upper.key" ) );
        source.AddKeyFile( "short", WorkDiskPath( "packkeys/short.key" ) );
        source.AddKeyFile( "text", WorkDiskPath( "packkeys/text.key" ) );
        source.AddKeyFile( "open", WorkDiskPath( "packkeys/open.key" ) );
        source.AddKeyFile( "missing", WorkDiskPath( "packkeys/missing.key" ) );

        CORE::CSecureBuffer secret;
        CORE::CString reason;
        const char* const good[] = { "raw", "hex", "upper" };
        for ( size_t i=0; i<3; ++i )
        {
            ASSERT_TRUE( Ask( source, good[ i ], secret, reason ) == PACKKEYANSWER_FOUND );
            ASSERT_TRUE( secret.GetSize() == 32 && 0 == memcmp( secret.GetData(), raw, 32 ) );
        }
        ASSERT_TRUE( Ask( source, "short", secret, reason ) == PACKKEYANSWER_INVALID );
        ASSERT_TRUE( secret.GetSize() == 0 );
        ASSERT_TRUE( Ask( source, "text", secret, reason ) == PACKKEYANSWER_INVALID );
        // the reason names the key and holds nothing of the content
        ASSERT_TRUE( reason.HasSubstr( "\"text\"" ) >= 0 && reason.HasSubstr( hex.SubstrToIndex( 8, true ) ) < 0 );
        ASSERT_TRUE( Ask( source, "missing", secret, reason ) == PACKKEYANSWER_REFUSED );
        ASSERT_TRUE( reason.HasSubstr( "missing.key" ) >= 0 );
        ASSERT_TRUE( Ask( source, "other", secret, reason ) == PACKKEYANSWER_UNKNOWN );
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX || GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
        ASSERT_TRUE( 0 == chmod( WorkDiskPath( "packkeys/open.key" ).C_String(), 0644 ) );
        ASSERT_TRUE( Ask( source, "open", secret, reason ) == PACKKEYANSWER_REFUSED );
        ASSERT_TRUE( secret.GetSize() == 0 );
        #endif
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A key file from the environment, after the files that were named, and the chain of sources" )
    try
    {
        UInt8 first[ 32 ];
        UInt8 second[ 32 ];
        memset( first, 11, 32 );
        memset( second, 22, 32 );
        MakeWorkFolder( "packkeysenv" );
        ASSERT_TRUE( WriteKeyFile( "packkeysenv/first.key", first, 32 ) );
        ASSERT_TRUE( WriteKeyFile( "packkeysenv/second.key", second, 32 ) );
        CORE::SetEnv( "GUCEF_PACK_KEYFILE_TEST_ENV_KEY", WorkDiskPath( "packkeysenv/first.key" ) );
        CORE::CSecureBuffer secret;
        CORE::CString reason;
        CPackBuildFileKeySource* fileSource = GUCEF_NEW CPackBuildFileKeySource();
        TIPackBuildKeySourcePtr files( fileSource );
        ASSERT_TRUE( Ask( *files, "test-env-key", secret, reason ) == PACKKEYANSWER_FOUND );
        ASSERT_TRUE( 0 == memcmp( secret.GetData(), first, 32 ) );
        fileSource->AddKeyFile( "test-env-key", WorkDiskPath( "packkeysenv/second.key" ) );
        ASSERT_TRUE( Ask( *files, "test-env-key", secret, reason ) == PACKKEYANSWER_FOUND );
        ASSERT_TRUE( 0 == memcmp( secret.GetData(), second, 32 ) );

        // a refusal of the first source that knows the name stands, another source is not asked
        CPackBuildFileKeySource* refusing = GUCEF_NEW CPackBuildFileKeySource();
        refusing->AddKeyFile( "test-env-key", WorkDiskPath( "packkeysenv/none.key" ) );
        CPackBuildKeyChain chain;
        chain.AddSource( TIPackBuildKeySourcePtr( refusing ) );
        chain.AddSource( files );
        ASSERT_TRUE( Ask( chain, "test-env-key", secret, reason ) == PACKKEYANSWER_REFUSED );
        fileSource->AddKeyFile( "only-second", WorkDiskPath( "packkeysenv/second.key" ) );
        ASSERT_TRUE( Ask( chain, "only-second", secret, reason ) == PACKKEYANSWER_FOUND );
        CORE::UnsetEnv( "GUCEF_PACK_KEYFILE_TEST_ENV_KEY" );
        fileSource->SetUseEnvironment( false );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
