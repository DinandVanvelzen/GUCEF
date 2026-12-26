/*
 *  AssetConverterLib_TestApp: Tests of the pack and folder outputs and the mount description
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

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#ifndef GUCEF_GUPPACK_H
#include "gucefGUPPACK.h"
#define GUCEF_GUPPACK_H
#endif /* GUCEF_GUPPACK_H ? */

#include "TestPackBuildOutputs.h"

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

/** Keys of the tests by name, or a signer that keeps its key */
class CTestKeySource : public CIPackBuildKeySource
{
    public:

    CORE::CString::StringSet names;   /**< the names it knows */
    bool signs;                       /**< signs and gives no secret of a signing key */
    bool signsWrong;
    UInt32 signCalls;

    CTestKeySource( void );

    virtual ~CTestKeySource() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual EPackKeyAnswer GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanSign( const CPackBuildKeyRequest& request ) GUCEF_VIRTUAL_OVERRIDE;

    virtual EPackKeyAnswer Sign( const CPackBuildKeyRequest& request, const UInt8* input, UInt32 inputSize, UInt8* signature64, UInt8* publicKey32, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

static void
MakeSeed( UInt8* seed32 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<32; ++i )
        seed32[ i ] = (UInt8) ( 40 + i );
}

/*-------------------------------------------------------------------------*/

static void
MakeContentKey( UInt8* key32 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<32; ++i )
        key32[ i ] = (UInt8) ( 90 + i );
}

/*-------------------------------------------------------------------------*/

CTestKeySource::CTestKeySource( void )
    : CIPackBuildKeySource()
    , names()
    , signs( false )
    , signsWrong( false )
    , signCalls( 0 )
{GUCEF_TRACE;

    names.insert( "test-signing" );
    names.insert( "test-content" );
}

/*-------------------------------------------------------------------------*/

CTestKeySource::~CTestKeySource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestKeySource::GetName( void ) const
{GUCEF_TRACE;

    return "test";
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CTestKeySource::GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason )
{GUCEF_TRACE;

    if ( names.find( request.GetName() ) == names.end() )
        return PACKKEYANSWER_UNKNOWN;
    if ( signs && PACKKEYPURPOSE_SIGNING == request.GetPurpose() )
    {
        reason = "The signing key is not given away";
        return PACKKEYANSWER_REFUSED;
    }
    UInt8 key[ 32 ];
    if ( PACKKEYPURPOSE_SIGNING == request.GetPurpose() )
        MakeSeed( key );
    else
        MakeContentKey( key );
    secret.SetCapacity( 32 );
    return secret.Assign( key, 32 ) ? PACKKEYANSWER_FOUND : PACKKEYANSWER_INVALID;
}

/*-------------------------------------------------------------------------*/

bool
CTestKeySource::CanSign( const CPackBuildKeyRequest& request )
{GUCEF_TRACE;

    return signs && PACKKEYPURPOSE_SIGNING == request.GetPurpose();
}

/*-------------------------------------------------------------------------*/

EPackKeyAnswer
CTestKeySource::Sign( const CPackBuildKeyRequest&, const UInt8* input, UInt32 inputSize, UInt8* signature64, UInt8* publicKey32, CORE::CString& )
{GUCEF_TRACE;

    UInt8 seed[ 32 ];
    MakeSeed( seed );
    ++signCalls;
    if ( !GUPPACK::CGupPackCrypto::SignaturePublicKey( seed, publicKey32 ) || !GUPPACK::CGupPackCrypto::Sign( seed, input, inputSize, signature64 ) )
        return PACKKEYANSWER_REFUSED;
    if ( signsWrong )
        signature64[ 5 ] = (UInt8) ( signature64[ 5 ] ^ 1 );
    return PACKKEYANSWER_FOUND;
}

/*-------------------------------------------------------------------------*/

/** Asks to stop after a number of files */
class CStoppingObserver : public CIPackBuildObserver
{
    public:

    UInt32 calls;
    UInt32 stopAfter;

    explicit CStoppingObserver( UInt32 stopAfterCalls );

    virtual ~CStoppingObserver() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

CStoppingObserver::CStoppingObserver( UInt32 stopAfterCalls )
    : CIPackBuildObserver()
    , calls( 0 )
    , stopAfter( stopAfterCalls )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoppingObserver::~CStoppingObserver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CStoppingObserver::IsCancelRequested( void )
{GUCEF_TRACE;

    return calls >= stopAfter;
}

/*-------------------------------------------------------------------------*/

void
CStoppingObserver::OnStepStateChanged( const CORE::CString&, EPackBuildStepState, const CORE::CString& )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStoppingObserver::OnProgress( UInt32, UInt32, const CORE::CString& )
{GUCEF_TRACE;

    ++calls;
}

/*-------------------------------------------------------------------------*/

/** The staged content, configuration and keys of a test, with its files below "work/<name>" */
class CPackOutputRig
{
    public:

    CORE::CString folder;                  /**< "work/<name>" */
    CPackBuildStagedContent content;
    CPackBuildConfiguration configuration;
    CTestKeySource keys;
    GUPPACK::CGupPackStaticKeyProvider provider;   /**< the one an application would register */
    CPackBuildOutputResult result;
    UInt32 maxThreads;
    CIPackBuildObserver* observer;

    explicit CPackOutputRig( const CORE::CString& name );

    ~CPackOutputRig();

    /** Writes a file and stages it, instead of the one that has the path */
    bool Stage( const CORE::CString& packPath, const void* data, UInt32 size, const CORE::CString& archiveType = CORE::CString::Empty );

    bool Stage( const CORE::CString& packPath, const CORE::CString& text );

    /** Text, a big compressible file, one that does not compress and an empty one */
    bool StageStandard( void );

    void Protect( EPackProtection protection );

    CPackBuildOutputRequest MakeRequest( const CORE::CString& fileName );

    bool Write( CIPackBuildOutput& output, const CORE::CString& fileName );

    CORE::CString GetProblems( void ) const;

    /** Mounts an output as an application does: the file beside the description, with what the description says */
    bool Mount( const CORE::CString& descriptionPath, const CORE::CString& mountPath, bool changeSetting = false, const CORE::CString& setting = CORE::CString::Empty, const CORE::CString& value = CORE::CString::Empty );

    /** Whether every staged file reads back from the mount, and nothing else is there */
    bool ReadsBack( const CORE::CString& mountPath ) const;

    private:

    CPackOutputRig( const CPackOutputRig& src );              /**< not implemented */
    CPackOutputRig& operator=( const CPackOutputRig& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

static VFS::CVFS&
GetVfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

CPackOutputRig::CPackOutputRig( const CORE::CString& name )
    : folder( "work/" + name )
    , content()
    , configuration()
    , keys()
    , provider()
    , result()
    , maxThreads( 0 )
    , observer( GUCEF_NULL )
{GUCEF_TRACE;

    MakeWorkFolder( name );
    configuration.SetPackName( "sample" );
    configuration.SetTitleId( "000102030405060708090a0b0c0d0e0f" );
    configuration.SetPackId( "100102030405060708090a0b0c0d0e0f" );
    configuration.SetGeneration( 3 );
    configuration.SetCreator( "test" );
    configuration.SetDefaultLevel( 3 );
    UInt8 seed[ 32 ];
    UInt8 publicKey[ 32 ];
    MakeSeed( seed );
    GUPPACK::CGupPackCrypto::SignaturePublicKey( seed, publicKey );
    configuration.GetSecurity().SetProtection( PACKPROTECTION_OPEN );
    configuration.GetSecurity().SetSigningKey( "test-signing" );
    configuration.GetSecurity().SetSigningPublicKey( CORE::ConvertBytesToLowerHexString( publicKey, 32 ) );
    configuration.GetSecurity().SetContentKey( "test-content" );
    configuration.GetSecurity().SetContentKeyId( "a00102030405060708090a0b0c0d0e0f" );
    configuration.GetSecurity().SetContentDomain( "b00102030405060708090a0b0c0d0e0f" );
    configuration.GetSecurity().SetContentKeyGeneration( 2 );
    configuration.GetSecurity().SetChannel( 7 );

    UInt8 key[ 32 ];
    UInt8 keyId[ 16 ];
    UInt8 domain[ 16 ];
    MakeContentKey( key );
    for ( UInt32 i=0; i<16; ++i )
        keyId[ i ] = domain[ i ] = (UInt8) i;
    keyId[ 0 ] = 0xa0;
    domain[ 0 ] = 0xb0;
    provider.AddKey( keyId, domain, 2, key );
    GUPPACK::CGupPackKeyProviderRegistry::Instance().Register( "test-content", &provider );
}

/*-------------------------------------------------------------------------*/

CPackOutputRig::~CPackOutputRig()
{GUCEF_TRACE;

    GUPPACK::CGupPackKeyProviderRegistry::Instance().Unregister( "test-content", &provider );
}

/*-------------------------------------------------------------------------*/

bool
CPackOutputRig::Stage( const CORE::CString& packPath, const void* data, UInt32 size, const CORE::CString& archiveType )
{GUCEF_TRACE;

    CPackBuildStagedFile file;
    file.SetPackPath( packPath );
    file.SetVfsPath( folder + "/staged/" + packPath );
    file.SetArchiveType( archiveType );
    file.SetSize( size );
    GetVfs().CreateDir( CVfsPaths::FolderOf( file.GetVfsPath() ) );
    CORE::CDynamicBuffer buffer( size + 1, true );
    if ( size > 0 )
        buffer.Append( data, size, true );
    if ( !GetVfs().StoreAsFile( file.GetVfsPath(), buffer, 0, true ) )
        return false;
    file.SetSha256( CContentHash::HashFile( file.GetVfsPath() ) );

    const TPackBuildStagedFileVector present = content.GetFiles();
    CORE::CString reason;
    content.Clear();
    for ( size_t i=0; i<present.size(); ++i )
        if ( present[ i ].GetPackPath() != packPath && !content.Add( present[ i ], reason ) )
            return false;
    return content.Add( file, reason );
}

/*-------------------------------------------------------------------------*/

bool
CPackOutputRig::Stage( const CORE::CString& packPath, const CORE::CString& text )
{GUCEF_TRACE;

    return Stage( packPath, text.C_String(), text.ByteSize() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CPackOutputRig::StageStandard( void )
{GUCEF_TRACE;

    CORE::CDynamicBuffer noise( 300000, true );
    CORE::CDynamicBuffer smooth( 300000, true );
    UInt32 state = 12345;
    for ( UInt32 i=0; i<300000; ++i )
    {
        state = state * 1103515245u + 12345u;
        const UInt8 random = (UInt8) ( state >> 16 );
        const UInt8 flat = (UInt8) ( i / 1000 );
        noise.Append( &random, 1, true );
        smooth.Append( &flat, 1, true );
    }
    return Stage( "readme.txt", CORE::CString( "a text of the sample" ) ) &&
           Stage( "scripts/first.json", CORE::CString( "{ \"name\": \"first\" }" ) ) &&
           Stage( "scripts/second.json", CORE::CString( "{ \"name\": \"second\" }" ) ) &&
           Stage( "sound/noise.ogg", noise.GetConstBufferPtr(), 300000 ) &&
           Stage( "models/smooth.mesh", smooth.GetConstBufferPtr(), 300000 ) &&
           Stage( "empty.dat", GUCEF_NULL, 0 );
}

/*-------------------------------------------------------------------------*/

void
CPackOutputRig::Protect( EPackProtection protection )
{GUCEF_TRACE;

    configuration.GetSecurity().SetProtection( protection );
}

/*-------------------------------------------------------------------------*/

CPackBuildOutputRequest
CPackOutputRig::MakeRequest( const CORE::CString& fileName )
{GUCEF_TRACE;

    CPackBuildOutputRequest request;
    request.SetContent( &content );
    request.SetConfiguration( &configuration );
    request.SetKeySource( &keys );
    request.SetObserver( observer );
    request.SetOutputVfsPath( folder + "/" + fileName );
    request.SetMaxThreads( maxThreads );
    return request;
}

/*-------------------------------------------------------------------------*/

bool
CPackOutputRig::Write( CIPackBuildOutput& output, const CORE::CString& fileName )
{GUCEF_TRACE;

    return output.Write( MakeRequest( fileName ), result );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackOutputRig::GetProblems( void ) const
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t i=0; i<result.GetProblems().size(); ++i )
        text += result.GetProblems()[ i ].GetCode() + ": " + result.GetProblems()[ i ].GetText() + "\n";
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CPackOutputRig::Mount( const CORE::CString& descriptionPath, const CORE::CString& mountPath, bool changeSetting, const CORE::CString& setting, const CORE::CString& value )
{GUCEF_TRACE;

    CPackBuildMountDescription description;
    if ( !description.Load( descriptionPath ) )
        return false;
    if ( changeSetting )
        description.GetSettings().SetAttribute( setting, value );
    VFS::CArchiveSettings settings;
    settings.SetArchiveName( mountPath );
    settings.SetMountPath( mountPath );
    settings.SetArchivePath( folder + "/" + description.GetFileName() );
    settings.SetAutoMountSubArchives( false );
    CORE::CString actualPath;
    if ( GetVfs().DirExists( settings.GetArchivePath() ) )
        settings.SetActualArchivePath( WorkDiskPath( settings.GetArchivePath().CutChars( 5, true ) ) );
    description.ApplyTo( settings );
    return GetVfs().MountArchive( settings );
}

/*-------------------------------------------------------------------------*/

bool
CPackOutputRig::ReadsBack( const CORE::CString& mountPath ) const
{GUCEF_TRACE;

    const TPackBuildStagedFileVector& files = content.GetFiles();
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CDynamicBuffer packed( true );
        CORE::CDynamicBuffer staged( true );
        if ( !GetVfs().LoadFile( packed, mountPath + "/" + files[ i ].GetPackPath() ) || !GetVfs().LoadFile( staged, files[ i ].GetVfsPath() ) )
            return false;
        if ( packed.GetDataSize() != staged.GetDataSize() || packed.GetDataSize() != files[ i ].GetSize() )
            return false;
        if ( packed.GetDataSize() > 0 && 0 != memcmp( packed.GetConstBufferPtr(), staged.GetConstBufferPtr(), packed.GetDataSize() ) )
            return false;
    }
    CORE::CString::StringVector listed;
    GetVfs().GetFileList( listed, mountPath, true, true, CORE::CString::EmptyStringSet );
    return listed.size() == files.size();
}

/*-------------------------------------------------------------------------*/

static bool
LoadPackPlugin( const char* moduleName )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + moduleName;
    return pluginControl.AddPluginFromDir( path + "_d", "PackBuildOutputTests", true ) || pluginControl.AddPluginFromDir( path, "PackBuildOutputTests", true );
}

/*-------------------------------------------------------------------------*/

/** Whether the bytes of a file hold a text */
static bool
FileHolds( const CORE::CString& vfsPath, const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( true );
    if ( !GetVfs().LoadFile( bytes, vfsPath ) )
        return false;
    const UInt8* data = bytes.AsConstTypePtr< UInt8 >();
    const UInt32 size = text.ByteSize() - 1;
    for ( UInt32 i=0; i + size <= bytes.GetDataSize(); ++i )
        if ( 0 == memcmp( data + i, text.C_String(), size ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Changes a byte in the middle of a file */
static bool
DamageFile( const CORE::CString& vfsPath, UInt32 divisor )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( true );
    if ( !GetVfs().LoadFile( bytes, vfsPath ) || bytes.GetDataSize() < 100 )
        return false;
    UInt8* data = bytes.AsTypePtr< UInt8 >();
    const UInt32 at = bytes.GetDataSize() / divisor;
    data[ at ] = (UInt8) ( data[ at ] ^ 0x55 );
    return GetVfs().StoreAsFile( vfsPath, bytes, 0, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackBuildOutputTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackBuildOutputs" );

    GUCEF_TESTFW_TESTCASE( "The plugins of the pack format and its codecs load" )
    try
    {
        ASSERT_TRUE( LoadPackPlugin( "codecspluginZSTD" ) );
        ASSERT_TRUE( LoadPackPlugin( "codecspluginLZ4" ) );
        ASSERT_TRUE( LoadPackPlugin( "codecspluginMONOCYPHER" ) );
        ASSERT_TRUE( LoadPackPlugin( "vfspluginGUPPACK" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "An open, a signed, a protected and a hidden pack are mounted from their description alone and read back" )
    try
    {
        for ( Int32 protection=0; protection<(Int32) PACKPROTECTION_COUNT; ++protection )
        {
            const CORE::CString name = PackProtectionToString( (EPackProtection) protection );
            CPackOutputRig rig( "packout" + name );
            ASSERT_TRUE( rig.StageStandard() );
            rig.Protect( (EPackProtection) protection );
            CPackBuildGupPackOutput output;
            TPackProjectProblemVector problems;
            ASSERT_TRUE( output.CheckKeys( rig.MakeRequest( "sample.guppack" ), problems ) );
            ASSERT_TRUE( rig.Write( output, "sample.guppack" ) );
            ASSERT_TRUE( rig.GetProblems().IsNULLOrEmpty() );
            ASSERT_TRUE( rig.result.IsSuccess() && rig.result.GetKind() == "guppack" && rig.result.GetEntryCount() == 6 );
            ASSERT_TRUE( rig.result.GetFiles().size() == 1 && rig.result.GetFiles()[ 0 ] == rig.folder + "/sample.guppack" );
            ASSERT_TRUE( rig.result.GetContentSize() == rig.content.GetTotalSize() );
            ASSERT_TRUE( rig.result.GetPackedSize() > 300000 && rig.result.GetPackedSize() < 420000 );
            ASSERT_TRUE( ( rig.result.GetRootDigest().Length() == 64 ) == ( protection > 0 ) );
            ASSERT_TRUE( !GetVfs().FileExists( rig.folder + "/sample.building.guppack" ) );

            // the description says what the mount has to demand and holds no secret
            CPackBuildMountDescription description;
            ASSERT_TRUE( description.Load( rig.result.GetMountDescriptionVfsPath() ) );
            ASSERT_TRUE( rig.result.GetMountDescriptionVfsPath() == rig.folder + "/sample.guppack.mount.json" );
            ASSERT_TRUE( description.GetArchiveType() == "guppack" && description.GetFileName() == "sample.guppack" );
            ASSERT_TRUE( description.GetSettings().GetAttributeValue( CPackBuildMountDescription::SettingRequiredProfile ).AsString() == name );
            ASSERT_TRUE( description.GetSettings().GetAttributeValue( CPackBuildMountDescription::SettingMinimumGeneration ).AsUInt64() == 3 );
            ASSERT_TRUE( ( description.GetSettings().GetAttributeValue( CPackBuildMountDescription::SettingKeyProvider ).AsString() == "test-content" ) == ( protection > 1 ) );
            UInt8 key[ 32 ];
            MakeContentKey( key );
            ASSERT_FALSE( FileHolds( rig.result.GetMountDescriptionVfsPath(), CORE::ConvertBytesToLowerHexString( key, 32 ) ) );
            MakeSeed( key );
            ASSERT_FALSE( FileHolds( rig.result.GetMountDescriptionVfsPath(), CORE::ConvertBytesToLowerHexString( key, 32 ) ) );

            ASSERT_TRUE( rig.Mount( rig.result.GetMountDescriptionVfsPath(), "packoutmount" ) );
            ASSERT_TRUE( rig.ReadsBack( "packoutmount" ) );
            ASSERT_TRUE( GetVfs().UnmountArchiveByName( "packoutmount" ) );

            // the names of a hidden pack are not in the file, those of the others are
            ASSERT_TRUE( FileHolds( rig.result.GetFiles()[ 0 ], "first.json" ) == ( protection < 3 ) );
            ASSERT_TRUE( FileHolds( rig.result.GetFiles()[ 0 ], "a text of the sample" ) == ( protection < 2 ) );

            const CORE::CString written = rig.result.GetRootDigest();
            ASSERT_TRUE( output.Verify( rig.MakeRequest( "sample.guppack" ), rig.result ) );
            ASSERT_TRUE( rig.result.GetRootDigest() == written );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A mount of an output fails with its reason: wrong key, unknown provider, other public key, too low a profile, damage" )
    try
    {
        CPackOutputRig rig( "packoutrefusals" );
        ASSERT_TRUE( rig.StageStandard() );
        CPackBuildGupPackOutput output;
        rig.Protect( PACKPROTECTION_PROTECTED );
        ASSERT_TRUE( rig.Write( output, "secret.guppack" ) );
        const CORE::CString secret = rig.result.GetMountDescriptionVfsPath();
        rig.Protect( PACKPROTECTION_OPEN );
        ASSERT_TRUE( rig.Write( output, "open.guppack" ) );
        const CORE::CString open = rig.result.GetMountDescriptionVfsPath();

        ASSERT_FALSE( rig.Mount( secret, "packrefused", true, CPackBuildMountDescription::SettingKeyProvider, "nobody" ) );
        ASSERT_TRUE( GetVfs().GetLastMountFailureDetail().HasSubstr( "nobody" ) >= 0 );
        {
            GUPPACK::CGupPackStaticKeyProvider wrong;
            UInt8 key[ 32 ];
            UInt8 keyId[ 16 ];
            UInt8 domain[ 16 ];
            memset( key, 9, 32 );
            for ( UInt32 i=0; i<16; ++i )
                keyId[ i ] = domain[ i ] = (UInt8) i;
            keyId[ 0 ] = 0xa0;
            domain[ 0 ] = 0xb0;
            wrong.AddKey( keyId, domain, 2, key );
            GUPPACK::CGupPackKeyProviderRegistry::Instance().Register( "test-wrong", &wrong );
            const bool mounted = rig.Mount( secret, "packrefused", true, CPackBuildMountDescription::SettingKeyProvider, "test-wrong" );
            const bool readsBack = mounted && rig.ReadsBack( "packrefused" );
            if ( mounted )
                GetVfs().UnmountArchiveByName( "packrefused" );
            GUPPACK::CGupPackKeyProviderRegistry::Instance().Unregister( "test-wrong", &wrong );
            ASSERT_FALSE( readsBack );
            ASSERT_FALSE( mounted );
            ASSERT_FALSE( GetVfs().GetLastMountFailureDetail().IsNULLOrEmpty() );
        }
        ASSERT_FALSE( rig.Mount( secret, "packrefused", true, CPackBuildMountDescription::SettingTrustAnchors, "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff" ) );
        ASSERT_FALSE( GetVfs().GetLastMountFailureDetail().IsNULLOrEmpty() );
        ASSERT_FALSE( rig.Mount( open, "packrefused", true, CPackBuildMountDescription::SettingRequiredProfile, "signed" ) );
        ASSERT_FALSE( GetVfs().GetLastMountFailureDetail().IsNULLOrEmpty() );
        ASSERT_FALSE( rig.Mount( secret, "packrefused", true, CPackBuildMountDescription::SettingRequiredProfile, "protectedHidden" ) );
        ASSERT_FALSE( rig.Mount( secret, "packrefused", true, CPackBuildMountDescription::SettingMinimumGeneration, "4" ) );
        ASSERT_TRUE( rig.Mount( secret, "packrefused" ) );
        ASSERT_TRUE( rig.ReadsBack( "packrefused" ) );
        GetVfs().UnmountArchiveByName( "packrefused" );

        // Verify() finds damage that came after the build
        rig.Protect( PACKPROTECTION_PROTECTED );
        ASSERT_TRUE( output.Verify( rig.MakeRequest( "secret.guppack" ), rig.result ) );
        ASSERT_TRUE( DamageFile( rig.folder + "/secret.guppack", 2 ) );
        ASSERT_FALSE( output.Verify( rig.MakeRequest( "secret.guppack" ), rig.result ) );
        ASSERT_FALSE( rig.result.IsSuccess() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A pack in volumes: files beside the index, and volumes that are left over go with the next build" )
    try
    {
        CPackOutputRig rig( "packoutvolumes" );
        ASSERT_TRUE( rig.StageStandard() );
        rig.Protect( PACKPROTECTION_PROTECTED );
        rig.configuration.SetMaxVolumeSize( 131072 );
        CPackBuildGupPackOutput output;
        ASSERT_TRUE( rig.Write( output, "split.guppack" ) );
        ASSERT_TRUE( rig.GetProblems().IsNULLOrEmpty() );
        const size_t fileCount = rig.result.GetFiles().size();
        ASSERT_TRUE( fileCount >= 4 );
        for ( size_t i=0; i<fileCount; ++i )
        {
            ASSERT_TRUE( GetVfs().FileExists( rig.result.GetFiles()[ i ] ) );
            ASSERT_TRUE( GetVfs().GetFileSize( rig.result.GetFiles()[ i ] ) <= 131072 + 65536 );
        }
        ASSERT_TRUE( rig.result.GetFiles()[ 1 ] == rig.folder + "/split.000.gupvol" );
        ASSERT_TRUE( rig.Mount( rig.result.GetMountDescriptionVfsPath(), "packsplit" ) );
        ASSERT_TRUE( rig.ReadsBack( "packsplit" ) );
        GetVfs().UnmountArchiveByName( "packsplit" );

        const CORE::CString::StringVector before = rig.result.GetFiles();
        rig.configuration.SetMaxVolumeSize( 1048576 );
        ASSERT_TRUE( rig.Write( output, "split.guppack" ) );
        ASSERT_TRUE( rig.result.GetFiles().size() == 2 );
        ASSERT_FALSE( GetVfs().FileExists( before.back() ) );
        rig.configuration.SetMaxVolumeSize( 0 );
        ASSERT_TRUE( rig.Write( output, "split.guppack" ) );
        ASSERT_TRUE( rig.result.GetFiles().size() == 1 );
        ASSERT_FALSE( GetVfs().FileExists( before[ 1 ] ) );
        ASSERT_TRUE( rig.Mount( rig.result.GetMountDescriptionVfsPath(), "packsplit" ) );
        ASSERT_TRUE( rig.ReadsBack( "packsplit" ) );
        GetVfs().UnmountArchiveByName( "packsplit" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Keys that are missing or are not those of the project stop a build before it writes" )
    try
    {
        CPackOutputRig rig( "packoutkeys" );
        ASSERT_TRUE( rig.StageStandard() );
        rig.Protect( PACKPROTECTION_PROTECTED );
        CPackBuildGupPackOutput output;

        rig.configuration.GetSecurity().SetSigningPublicKey( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff" );
        ASSERT_FALSE( rig.Write( output, "keys.guppack" ) );
        ASSERT_TRUE( rig.result.GetProblems().size() == 1 && rig.result.GetProblems()[ 0 ].GetCode() == CPackProjectProblem::CodeKey );
        ASSERT_TRUE( rig.result.GetProblems()[ 0 ].GetText().HasSubstr( "not the signing key" ) >= 0 );
        rig.configuration.GetSecurity().GetSigningPublicKey().Clear();

        rig.keys.names.erase( "test-content" );
        ASSERT_FALSE( rig.Write( output, "keys.guppack" ) );
        ASSERT_TRUE( rig.result.GetProblems().size() == 1 && rig.result.GetProblems()[ 0 ].GetText().HasSubstr( "test-content" ) >= 0 );
        rig.keys.names.erase( "test-signing" );
        ASSERT_FALSE( rig.Write( output, "keys.guppack" ) );
        ASSERT_TRUE( rig.result.GetProblems().size() == 2 );
        rig.Protect( PACKPROTECTION_OPEN );
        rig.configuration.SetPackId( "00000000000000000000000000000000" );
        ASSERT_FALSE( rig.Write( output, "keys.guppack" ) );
        ASSERT_FALSE( GetVfs().FileExists( rig.folder + "/keys.guppack" ) );
        ASSERT_FALSE( GetVfs().FileExists( rig.folder + "/keys.building.guppack" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A source that signs without giving its key away" )
    try
    {
        CPackOutputRig rig( "packoutsigner" );
        ASSERT_TRUE( rig.StageStandard() );
        rig.Protect( PACKPROTECTION_SIGNED );
        CPackBuildGupPackOutput output;
        ASSERT_TRUE( rig.Write( output, "seed.guppack" ) );
        const CORE::CString digest = rig.result.GetRootDigest();
        rig.keys.signs = true;
        ASSERT_TRUE( rig.Write( output, "signed.guppack" ) );
        ASSERT_TRUE( rig.GetProblems().IsNULLOrEmpty() );
        ASSERT_TRUE( rig.keys.signCalls >= 2 );
        ASSERT_TRUE( rig.result.GetRootDigest() == digest );
        ASSERT_TRUE( rig.Mount( rig.result.GetMountDescriptionVfsPath(), "packsigner" ) );
        GetVfs().UnmountArchiveByName( "packsigner" );
        rig.keys.signsWrong = true;
        ASSERT_FALSE( rig.Write( output, "wrong.guppack" ) );
        ASSERT_TRUE( rig.result.GetProblems()[ 0 ].GetCode() == CPackProjectProblem::CodeKey );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A pack that does not verify or is cancelled leaves the one before it in place" )
    try
    {
        CPackOutputRig rig( "packoutfailed" );
        ASSERT_TRUE( rig.StageStandard() );
        rig.Protect( PACKPROTECTION_SIGNED );
        CPackBuildGupPackOutput output;
        ASSERT_TRUE( rig.Write( output, "kept.guppack" ) );
        const CORE::CString before = CContentHash::HashFile( rig.folder + "/kept.guppack" );

        // a staged file that is not what the content says
        CPackBuildStagedContent good;
        CORE::CString reason;
        TPackBuildStagedFileVector files = rig.content.GetFiles();
        rig.content.Clear();
        for ( size_t i=0; i<files.size(); ++i )
        {
            ASSERT_TRUE( good.Add( files[ i ], reason ) );
            if ( files[ i ].GetPackPath() == "readme.txt" )
                files[ i ].SetSha256( files[ 0 ].GetSha256() );
            ASSERT_TRUE( rig.content.Add( files[ i ], reason ) );
        }
        rig.configuration.SetGeneration( 4 );
        ASSERT_FALSE( rig.Write( output, "kept.guppack" ) );
        ASSERT_TRUE( rig.result.GetProblems().size() == 1 && rig.result.GetProblems()[ 0 ].GetPath() == "readme.txt" );
        ASSERT_TRUE( CContentHash::HashFile( rig.folder + "/kept.guppack" ) == before );
        ASSERT_TRUE( GetVfs().FileExists( rig.folder + "/kept.failed.guppack" ) );
        ASSERT_FALSE( GetVfs().FileExists( rig.folder + "/kept.building.guppack" ) );
        ASSERT_FALSE( GetVfs().FileExists( rig.folder + "/kept.building.guppack.mount.json" ) );

        // a stop in the middle of writing, and one while the pack is checked
        rig.content = good;
        for ( UInt32 stop=3; stop<=9; stop+=6 )
        {
            CStoppingObserver observer( stop );
            rig.observer = &observer;
            rig.configuration.SetMaxVolumeSize( 131072 );
            ASSERT_FALSE( rig.Write( output, "kept.guppack" ) );
            ASSERT_TRUE( rig.result.GetProblems().size() == 1 && rig.result.GetProblems()[ 0 ].GetText().HasSubstr( "cancel" ) >= 0 );
            ASSERT_FALSE( GetVfs().FileExists( rig.folder + "/kept.building.guppack" ) );
            ASSERT_FALSE( GetVfs().FileExists( rig.folder + "/kept.building.000.gupvol" ) );
            ASSERT_TRUE( CContentHash::HashFile( rig.folder + "/kept.guppack" ) == before );
        }
        rig.observer = GUCEF_NULL;
        rig.configuration.SetMaxVolumeSize( 0 );
        ASSERT_TRUE( rig.Write( output, "kept.guppack" ) );
        ASSERT_FALSE( CContentHash::HashFile( rig.folder + "/kept.guppack" ) == before );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Two builds of one content give the same bytes, with one thread and with several" )
    try
    {
        CPackOutputRig rig( "packoutsame" );
        ASSERT_TRUE( rig.StageStandard() );
        CPackBuildGupPackOutput output;
        for ( Int32 protection=0; protection<(Int32) PACKPROTECTION_COUNT; ++protection )
        {
            rig.Protect( (EPackProtection) protection );
            rig.maxThreads = 1;
            ASSERT_TRUE( rig.Write( output, "one.guppack" ) );
            rig.maxThreads = 0;
            ASSERT_TRUE( rig.Write( output, "two.guppack" ) );
            ASSERT_TRUE( CContentHash::HashFile( rig.folder + "/one.guppack" ) == CContentHash::HashFile( rig.folder + "/two.guppack" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Compression rules: the last that matches, by type and path, with levels and a pack in the pack" )
    try
    {
        CPackOutputRig rig( "packoutrules" );
        ASSERT_TRUE( rig.StageStandard() );
        CPackBuildGupPackOutput output;
        rig.configuration.SetDefaultCodec( "store" );
        ASSERT_TRUE( rig.Write( output, "inner.guppack" ) );
        const UInt64 stored = rig.result.GetPackedSize();
        CORE::CDynamicBuffer inner( true );
        ASSERT_TRUE( GetVfs().LoadFile( inner, rig.folder + "/inner.guppack" ) );

        CPackBuildCompressionRule rule;
        rule.GetPaths().push_back( "models/**" );
        const char* const codecs[] = { "zstd", "lz4", "zlib" };
        for ( size_t i=0; i<3; ++i )
        {
            rule.SetCodec( codecs[ i ] );
            rule.SetLevel( 99 );
            rig.configuration.GetCompressionRules().clear();
            rig.configuration.GetCompressionRules().push_back( rule );
            ASSERT_TRUE( rig.Write( output, "rules.guppack" ) );
            ASSERT_TRUE( rig.GetProblems().IsNULLOrEmpty() );
            ASSERT_TRUE( rig.result.GetPackedSize() + 200000 < stored );
        }
        rule.SetCodec( "store" );
        rig.configuration.GetCompressionRules().push_back( rule );
        ASSERT_TRUE( rig.Write( output, "rules.guppack" ) );
        ASSERT_TRUE( rig.result.GetPackedSize() + 1000 > stored );
        rule.SetCodec( "squash" );
        rig.configuration.GetCompressionRules().push_back( rule );
        ASSERT_FALSE( rig.Write( output, "rules.guppack" ) );
        ASSERT_TRUE( rig.result.GetProblems()[ 0 ].GetText().HasSubstr( "squash" ) >= 0 );
        rig.configuration.GetCompressionRules().clear();

        // a pack in the pack can be mounted from it
        ASSERT_TRUE( rig.Stage( "nested/inner.guppack", inner.GetConstBufferPtr(), inner.GetDataSize(), "guppack" ) );
        ASSERT_TRUE( rig.Write( output, "outer.guppack" ) );
        ASSERT_TRUE( rig.GetProblems().IsNULLOrEmpty() );
        CPackBuildMountDescription outer;
        ASSERT_TRUE( outer.Load( rig.result.GetMountDescriptionVfsPath() ) );
        VFS::CArchiveSettings settings;
        settings.SetArchiveName( "packouter" );
        settings.SetMountPath( "packouter" );
        settings.SetArchivePath( rig.folder + "/outer.guppack" );
        settings.SetAutoMountSubArchives( true );
        outer.ApplyTo( settings );
        ASSERT_TRUE( GetVfs().MountArchive( settings ) );
        const bool nestedReads = GetVfs().FileExists( "packouter/nested/inner.guppack/scripts/first.json" );
        GetVfs().UnmountArchiveByName( "packouter" );
        ASSERT_TRUE( nestedReads );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Compression rules support stream scope and round-trip through serialize/deserialize and pack mount" )
    try
    {
        CPackBuildConfiguration cfg;
        cfg.SetDefaultScope( "stream" );
        CPackBuildCompressionRule streamRule;
        streamRule.GetPaths().push_back( "models/**" );
        streamRule.SetCodec( "zstd" );
        streamRule.SetLevel( 9 );
        streamRule.SetScope( "stream" );
        cfg.GetCompressionRules().push_back( streamRule );

        CORE::CDataNode node;
        CPackBuildConfiguration loaded;
        ASSERT_TRUE( cfg.Serialize( node ) && loaded.Deserialize( node ) );
        ASSERT_TRUE( "stream" == loaded.GetDefaultScope() );
        ASSERT_TRUE( 1 == loaded.GetCompressionRules().size() && "stream" == loaded.GetCompressionRules()[ 0 ].GetScope() );

        CPackOutputRig rig( "packoutstream" );
        ASSERT_TRUE( rig.StageStandard() );
        rig.configuration.SetDefaultCodec( "zstd" );
        rig.configuration.SetDefaultLevel( 9 );
        rig.configuration.SetDefaultScope( "stream" );
        CPackBuildGupPackOutput output;
        ASSERT_TRUE( rig.Write( output, "stream.guppack" ) );
        ASSERT_TRUE( rig.GetProblems().IsNULLOrEmpty() );

        CPackBuildMountDescription mountDesc;
        ASSERT_TRUE( mountDesc.Load( rig.result.GetMountDescriptionVfsPath() ) );
        VFS::CArchiveSettings settings;
        settings.SetArchiveName( "packstream" );
        settings.SetMountPath( "packstream" );
        settings.SetArchivePath( rig.folder + "/stream.guppack" );
        mountDesc.ApplyTo( settings );
        ASSERT_TRUE( GetVfs().MountArchive( settings ) );
        CORE::CDynamicBuffer readBack( true );
        const bool ok = GetVfs().LoadFile( readBack, "packstream/scripts/first.json" );
        GetVfs().UnmountArchiveByName( "packstream" );
        ASSERT_TRUE( ok && readBack.GetDataSize() > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A patch pack holds the difference to its base and is mounted over it" )
    try
    {
        CPackOutputRig rig( "packoutoverlay" );
        ASSERT_TRUE( rig.StageStandard() );
        rig.Protect( PACKPROTECTION_PROTECTED );
        CPackBuildGupPackOutput output;
        ASSERT_TRUE( rig.Write( output, "base.guppack" ) );
        CORE::CDataNode record;
        CORE::CDataNode outputNode( "output" );
        ASSERT_TRUE( rig.result.Serialize( outputNode ) );
        record.SetNodeType( GUCEF_DATATYPE_OBJECT );
        record.AddChild( outputNode );
        ASSERT_TRUE( CCanonicalJson::Store( rig.folder + "/base.build.json", record ) );
        const CORE::CString baseHash = CContentHash::HashFile( rig.folder + "/base.guppack" );

        rig.configuration.SetOverlayBase( rig.folder + "/base.build.json" );
        rig.configuration.SetPackId( "200102030405060708090a0b0c0d0e0f" );
        rig.configuration.SetGeneration( 4 );
        ASSERT_FALSE( rig.Write( output, "patch.guppack" ) );    // nothing changed

        CPackBuildStagedContent changed;
        CORE::CString reason;
        const TPackBuildStagedFileVector files = rig.content.GetFiles();
        for ( size_t i=0; i<files.size(); ++i )
            if ( files[ i ].GetPackPath() != "empty.dat" )
                ASSERT_TRUE( changed.Add( files[ i ], reason ) );
        rig.content = changed;
        ASSERT_TRUE( rig.Stage( "readme.txt", CORE::CString( "another text of the sample" ) ) );
        ASSERT_TRUE( rig.Stage( "scripts/third.json", CORE::CString( "{ \"name\": \"third\" }" ) ) );
        ASSERT_TRUE( rig.Write( output, "patch.guppack" ) );
        ASSERT_TRUE( rig.GetProblems().IsNULLOrEmpty() );
        ASSERT_TRUE( rig.result.GetPackedSize() < 100000 );
        ASSERT_TRUE( CContentHash::HashFile( rig.folder + "/base.guppack" ) == baseHash );
        CPackBuildMountDescription description;
        ASSERT_TRUE( description.Load( rig.result.GetMountDescriptionVfsPath() ) );
        ASSERT_TRUE( description.GetFileName() == "base.guppack" );
        ASSERT_TRUE( description.GetSettings().GetAttributeValue( CPackBuildMountDescription::SettingPatches ).AsString() == "patch.guppack" );
        ASSERT_TRUE( rig.Mount( rig.result.GetMountDescriptionVfsPath(), "packpatched" ) );
        ASSERT_TRUE( rig.ReadsBack( "packpatched" ) );
        ASSERT_FALSE( GetVfs().FileExists( "packpatched/empty.dat" ) );
        GetVfs().UnmountArchiveByName( "packpatched" );
        ASSERT_TRUE( output.Verify( rig.MakeRequest( "patch.guppack" ), rig.result ) );

        // not signed, with another root digest than the project expects, or in another folder
        rig.configuration.SetOverlayRootDigest( "00" );
        ASSERT_FALSE( rig.Write( output, "patch.guppack" ) );
        rig.configuration.GetOverlayRootDigest().Clear();
        ASSERT_FALSE( rig.Write( output, "elsewhere/patch.guppack" ) );
        rig.Protect( PACKPROTECTION_OPEN );
        ASSERT_FALSE( rig.Write( output, "patch.guppack" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The folder output is mounted from its description, replaces only what a build made and takes away old files" )
    try
    {
        CPackOutputRig rig( "packoutfolder" );
        ASSERT_TRUE( rig.StageStandard() );
        CPackBuildFolderOutput output;
        ASSERT_TRUE( rig.Write( output, "plain" ) );
        ASSERT_TRUE( rig.GetProblems().IsNULLOrEmpty() );
        ASSERT_TRUE( rig.result.GetKind() == "folder" && rig.result.GetEntryCount() == 6 && rig.result.GetFiles().size() == 1 );
        ASSERT_TRUE( rig.Mount( rig.result.GetMountDescriptionVfsPath(), "packplain" ) );
        ASSERT_TRUE( rig.ReadsBack( "packplain" ) );
        GetVfs().UnmountArchiveByName( "packplain" );
        ASSERT_TRUE( output.Verify( rig.MakeRequest( "plain" ), rig.result ) );

        CPackBuildStagedContent less;
        CORE::CString reason;
        ASSERT_TRUE( less.Add( *rig.content.Find( "readme.txt" ), reason ) );
        rig.content = less;
        ASSERT_FALSE( output.Verify( rig.MakeRequest( "plain" ), rig.result ) );    // files that were not staged
        ASSERT_TRUE( rig.Write( output, "plain" ) );
        ASSERT_FALSE( GetVfs().FileExists( rig.folder + "/plain/empty.dat" ) );
        ASSERT_FALSE( GetVfs().DirExists( rig.folder + "/plain.building" ) );
        ASSERT_FALSE( GetVfs().DirExists( rig.folder + "/plain.previous" ) );

        ASSERT_TRUE( WriteWorkFile( "packoutfolder/mine/notes.txt", "keep" ) );
        ASSERT_FALSE( rig.Write( output, "mine" ) );
        ASSERT_TRUE( ReadVfsText( rig.folder + "/mine/notes.txt" ) == "keep" );

        CStoppingObserver observer( 0 );
        rig.observer = &observer;
        ASSERT_FALSE( rig.Write( output, "plain" ) );
        ASSERT_TRUE( GetVfs().FileExists( rig.folder + "/plain/readme.txt" ) );
        ASSERT_FALSE( GetVfs().DirExists( rig.folder + "/plain.building" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The configuration of an output: preset, profile, pack, variant and the ids of the pack" )
    try
    {
        CPackProject project;
        project.SetName( "sample" );
        project.SetTitleId( "000102030405060708090a0b0c0d0e0f" );
        CPackProjectPack pack;
        pack.SetId( "main" );
        CPackProjectOutput projectOutput;
        projectOutput.SetVariant( "desktop/high" );
        projectOutput.SetPackId( "300102030405060708090a0b0c0d0e0f" );
        projectOutput.SetGeneration( 9 );
        pack.GetOutputs().push_back( projectOutput );
        CPlatformProfile profile;
        CPackBuildConfiguration configuration;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( CPackBuildConfigurationResolver::Resolve( project, pack, "desktop", "high", profile, configuration, problems ) );
        ASSERT_TRUE( configuration.GetSecurity().GetProtection() == PACKPROTECTION_PROTECTED );
        ASSERT_TRUE( configuration.GetPackId() == projectOutput.GetPackId() && configuration.GetGeneration() == 9 && configuration.GetTitleId() == project.GetTitleId() );
        ASSERT_TRUE( CPackBuildConfigurationResolver::FindRule( configuration, "audio", "a/b/tone.OGG" )->GetCodec() == "store" );
        ASSERT_TRUE( CPackBuildConfigurationResolver::FindRule( configuration, "file", "inner.guppack" )->GetCodec() == "passthrough" );
        ASSERT_TRUE( CPackBuildConfigurationResolver::FindRule( configuration, "mesh", "a/b/part.mesh" ) == GUCEF_NULL );
        ASSERT_FALSE( CPackBuildConfigurationResolver::Resolve( project, pack, "desktop", "low", profile, configuration, problems ) );
        ASSERT_TRUE( problems.size() == 1 );
        problems.clear();

        CORE::CDataNode packValues( "pack" );
        packValues.SetAttribute( "codec", CORE::CString( "lz4" ) );
        packValues.SetAttribute( "level", CORE::CString( "4" ) );
        packValues.SetAttribute( "blockSizeLog2", CORE::CString( "17" ) );
        profile.GetDefaults().AddChild( packValues );
        pack.GetConfiguration().SetAttribute( "extends", CORE::CString( "signed" ) );
        pack.GetConfiguration().SetAttribute( "blockSizeLog2", CORE::CString( "18" ) );
        ASSERT_TRUE( CPackBuildConfigurationResolver::Resolve( project, pack, "desktop", "high", profile, configuration, problems ) );
        ASSERT_TRUE( configuration.GetSecurity().GetProtection() == PACKPROTECTION_SIGNED );
        ASSERT_TRUE( configuration.GetDefaultCodec() == "lz4" && configuration.GetDefaultLevel() == 4 );
        pack.GetConfiguration().SetAttribute( "extends", CORE::CString( "other" ) );
        ASSERT_FALSE( CPackBuildConfigurationResolver::Resolve( project, pack, "desktop", "high", profile, configuration, problems ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
