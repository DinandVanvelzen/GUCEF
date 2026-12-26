/*
 *  vfspluginGUPPACK_TestApp: Tests of the trust and key information in the settings of a mount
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#include "gucefGUPPACK_CGupPackCrypto.h"
#define GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#include "gucefGUPPACK_CGupPackKeyProviderRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "gucefGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#include "gucefGUPPACK_CGupPackStaticKeyProvider.h"
#define GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#include "vfspluginGUPPACK_CGupPackMountPolicy.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H ? */

#include "TestGupPackMountPolicy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

typedef VFSPLUGIN::GUPPACK::CGupPackMountPolicy TMountPolicy;

static bool
LoadPlugin( const CORE::CString& pluginName )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString first = "$MODULEDIR$/" + pluginName + "_d";
    const CORE::CString second = "$MODULEDIR$/" + pluginName;
    #else
    const CORE::CString first = "$MODULEDIR$/" + pluginName;
    const CORE::CString second = "$MODULEDIR$/" + pluginName + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, "test", true ) || pluginControl.AddPluginFromDir( second, "test", true );
}

/*-------------------------------------------------------------------------*/

/** the bytes of a test key or id: fixed values, they protect nothing */
static void
FillBytes( UInt8* bytes, UInt32 size, UInt8 first )
{GUCEF_TRACE;

    for ( UInt32 i = 0; i < size; ++i )
        bytes[ i ] = (UInt8) ( first + i );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Hex( const UInt8* bytes, UInt32 size )
{GUCEF_TRACE;

    return CORE::ConvertBytesToLowerHexString( bytes, size );
}

/*-------------------------------------------------------------------------*/

/** a pack of the given profile with one text file, and with the file 'nestedPath' as an archive in it when there is one */
static bool
BuildPolicyPack( const CORE::CString& path, UInt32 profile, const CORE::CString& nestedPath = CORE::CString::Empty )
{GUCEF_TRACE;

    UInt8 seed[ 32 ], contentKey[ 32 ], id[ 16 ];
    FillBytes( seed, 32, 11 );
    FillBytes( contentKey, 32, 160 );
    GUPPACK::CGupPackBuilderSettings settings;
    FillBytes( id, 16, 1 );
    settings.SetPackId( id );
    FillBytes( id, 16, 90 );
    settings.SetTitleId( id );
    settings.SetGeneration( 5 );
    GUPPACK::CGupPackSecuritySettings& security = settings.GetSecurity();
    security.SetSign( profile >= 1 );
    security.SetSigningSeed( seed );
    security.SetChannel( 3 );
    security.SetClaimedProfile( profile );
    FillBytes( id, 16, 20 );
    security.SetKeyId( id );
    FillBytes( id, 16, 40 );
    security.SetContentDomainId( id );
    security.SetContentKey( contentKey );
    security.SetEncryptBlocks( profile >= 2 );
    security.SetProtectSections( profile >= 3 );
    security.SetHiddenNames( profile >= 3 );

    CORE::CFileAccess output( path, "wb" );
    if ( !output.Opened() )
        return false;
    GUPPACK::CGupPackBuilder builder( output, settings );
    const CORE::CString text( "a line of text in a pack" );
    if ( !builder.AddEntry( "docs/note.txt", text.C_String(), text.ByteSize() - 1, GUPPACK::CGupPackEntrySettings() ) )
        return false;
    if ( !nestedPath.IsNULLOrEmpty() )
    {
        CORE::CDynamicBuffer nested;
        if ( !nested.LoadContentFromFile( nestedPath ) )
            return false;
        GUPPACK::CGupPackEntrySettings archive;
        archive.SetIsArchive( true );
        archive.SetArchiveType( "guppack" );
        if ( !builder.AddEntry( "inner.guppack", nested.GetConstBufferPtr(), nested.GetDataSize(), archive ) )
            return false;
    }
    return builder.Finish();
}

/*-------------------------------------------------------------------------*/

/** the settings of a mount that a program has not set a policy for */
static VFS::CArchiveSettings
MountOf( const CORE::CString& file )
{GUCEF_TRACE;

    VFS::CArchiveSettings settings;
    settings.SetArchiveName( "gpmp" );
    settings.SetArchivePath( "gpmptemp/" + file );
    settings.SetArchiveType( "guppack" );
    settings.SetMountPath( "gpmp" );
    return settings;
}

/*-------------------------------------------------------------------------*/

static void
Set( VFS::CArchiveSettings& settings, const char* key, const CORE::CString& value )
{GUCEF_TRACE;

    settings.GetArchiveSpecificSettings().Delete( key );
    settings.GetArchiveSpecificSettings().Set( key, CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

static bool
ReadText( const CORE::CString& path, CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, path ) )
        return false;
    text.Set( content.AsConstTypePtr< char >(), content.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

/** mounts, reads the text and unmounts */
static bool
MountsAndReads( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.MountArchive( settings ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The mount was refused: " << vfs.GetLastMountFailureReason() );
        return false;
    }
    CORE::CString text;
    const bool read = ReadText( "gpmp/docs/note.txt", text ) && text == "a line of text in a pack";
    return vfs.UnmountArchiveByName( "gpmp" ) && read;
}

/*-------------------------------------------------------------------------*/

/** the mount is refused and the reason has the words */
static bool
RefusedFor( const VFS::CArchiveSettings& settings, const CORE::CString& words )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.MountArchive( settings ) )
    {
        vfs.UnmountArchiveByName( "gpmp" );
        return false;
    }
    const CORE::CString reason = vfs.GetLastMountFailureReason() + " " + vfs.GetLastMountFailureDetail();
    if ( reason.HasSubstr( words ) >= 0 )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The mount was refused for another reason: " << reason );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackMountPolicyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "vfspluginGUPPACK.MountPolicy" );

    GUCEF_TESTFW_TESTCASE( "Mount policy: the guppack settings of a mount in a configuration reach the archive specific settings, without them the policy of the application is used as it is" )
    try
    {
        CORE::CDataNode node( "Archive" );
        node.SetAttribute( "path", CORE::CString( "a.guppack" ) );
        VFS::CArchiveSettings plain;
        ASSERT_TRUE( plain.LoadConfig( node ) );
        ASSERT_FALSE( TMountPolicy::HasSettings( plain.GetArchiveSpecificSettings() ) );
        node.SetAttribute( VFS::CArchiveSettings::ArchiveSpecificSettingsPrefix + TMountPolicy::SettingRequiredProfile, CORE::CString( "signed" ) );
        node.SetAttribute( VFS::CArchiveSettings::ArchiveSpecificSettingsPrefix + TMountPolicy::SettingKeyProvider, CORE::CString( "release" ) );
        VFS::CArchiveSettings settings;
        ASSERT_TRUE( settings.LoadConfig( node ) );
        const CORE::CValueList& specific = settings.GetArchiveSpecificSettings();
        ASSERT_TRUE( TMountPolicy::HasSettings( specific ) );
        ASSERT_TRUE( specific.GetValue( TMountPolicy::SettingRequiredProfile ).AsString() == "signed" && specific.GetValue( TMountPolicy::SettingKeyProvider ).AsString() == "release" );

        GUPPACK::CGupPackTrustPolicy code;
        code.SetRequiredProfile( 2 );
        code.SetMinimumGeneration( 7 );
        GUPPACK::CGupPackTrustPolicy policy;
        CORE::CString error;
        ASSERT_TRUE( TMountPolicy::Combine( plain.GetArchiveSpecificSettings(), &code, policy, error ) );
        ASSERT_TRUE( 2 == policy.GetRequiredProfile() && 7 == policy.GetMinimumGeneration() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool pluginsLoaded = LoadPlugin( "vfspluginGUPPACK" ) && LoadPlugin( "codecspluginMONOCYPHER" ) && LoadPlugin( "codecspluginZLIB" );
    const CORE::CString dir = CORE::CombinePath( CORE::TempDir(), "vfspluginGUPPACK_TestApp_MountPolicy" );
    CORE::DeleteDir( dir, true );
    CORE::CreateDirs( dir );
    vfs.AddRoot( dir, "GupPackMountPolicyTempDir", false, false, "gpmptemp" );

    UInt8 seed[ 32 ], publicKey[ 32 ], otherSeed[ 32 ], otherPublicKey[ 32 ], contentKey[ 32 ], keyId[ 16 ], domainId[ 16 ], titleId[ 16 ], packId[ 16 ];
    FillBytes( seed, 32, 11 );
    FillBytes( otherSeed, 32, 70 );
    FillBytes( contentKey, 32, 160 );
    FillBytes( keyId, 16, 20 );
    FillBytes( domainId, 16, 40 );
    FillBytes( titleId, 16, 90 );
    FillBytes( packId, 16, 1 );
    const bool keysReady = pluginsLoaded && GUPPACK::CGupPackCrypto::SignaturePublicKey( seed, publicKey ) && GUPPACK::CGupPackCrypto::SignaturePublicKey( otherSeed, otherPublicKey );
    const CORE::CString anchor = Hex( publicKey, 32 );
    const CORE::CString otherAnchor = Hex( otherPublicKey, 32 );
    static const char* const profileNames[] = { "open", "signed", "protected", "protectedHidden" };

    GUPPACK::CGupPackStaticKeyProvider provider;
    provider.AddKey( keyId, domainId, 1, contentKey );
    GUPPACK::CGupPackStaticKeyProvider wrongProvider;
    wrongProvider.AddKey( keyId, domainId, 1, otherSeed );
    GUPPACK::CGupPackKeyProviderRegistry::Instance().Register( "policytest", &provider );
    GUPPACK::CGupPackKeyProviderRegistry::Instance().Register( "policytest.wrong", &wrongProvider );

    GUCEF_TESTFW_TESTCASE( "Mount policy: a pack of every protection is mounted from settings alone, and refused without them or with too low a protection" )
    try
    {
        ASSERT_TRUE( keysReady );
        for ( UInt32 profile = 0; profile < 4; ++profile )
        {
            const CORE::CString file = CORE::CString( profileNames[ profile ] ) + ".guppack";
            ASSERT_TRUE( BuildPolicyPack( CORE::CombinePath( dir, file ), profile ) );
            VFS::CArchiveSettings settings = MountOf( file );
            ASSERT_TRUE( ( 0 == profile ) == MountsAndReads( settings ) );

            Set( settings, TMountPolicy::SettingRequiredProfile, profileNames[ profile ] );
            Set( settings, TMountPolicy::SettingTitleId, Hex( titleId, 16 ) );
            Set( settings, TMountPolicy::SettingPackId, Hex( titleId, 16 ) + ", " + Hex( packId, 16 ) );
            Set( settings, TMountPolicy::SettingMinimumGeneration, "5" );
            if ( profile >= 1 )
                Set( settings, TMountPolicy::SettingTrustAnchors, otherAnchor + "," + anchor + "@3" );
            if ( profile >= 2 )
            {
                ASSERT_TRUE( RefusedFor( settings, "no key provider" ) );
                Set( settings, TMountPolicy::SettingKeyProvider, "policytest" );
            }
            ASSERT_TRUE( MountsAndReads( settings ) );

            // the settings go through a configuration without a change, which names the file of the pack
            CORE::CDataNode node( "Archive" );
            settings.SetActualArchivePath( CORE::CombinePath( dir, file ) );
            ASSERT_TRUE( settings.SaveConfig( node ) );
            VFS::CArchiveSettings loaded;
            ASSERT_TRUE( loaded.LoadConfig( node ) );
            ASSERT_TRUE( MountsAndReads( loaded ) );

            // from the resource of another archive as well
            VFS::TBasicVfsResourcePtr resource = vfs.GetFile( "gpmptemp/" + file, "rb", false );
            ASSERT_FALSE( resource.IsNULL() );
            ASSERT_TRUE( vfs.MountArchive( settings, resource ) );
            ASSERT_TRUE( vfs.FileExists( "gpmp/docs/note.txt" ) );
            ASSERT_TRUE( vfs.UnmountArchiveByName( "gpmp" ) );

            if ( profile < 3 )
            {
                Set( settings, TMountPolicy::SettingRequiredProfile, profileNames[ profile + 1 ] );
                ASSERT_TRUE( RefusedFor( settings, "The policy requires" ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount policy: another key, channel, title, pack or generation, an unknown provider and settings that cannot be read refuse the mount with the reason" )
    try
    {
        ASSERT_TRUE( keysReady );
        VFS::CArchiveSettings good = MountOf( "protected.guppack" );
        Set( good, TMountPolicy::SettingTrustAnchors, anchor );
        Set( good, TMountPolicy::SettingKeyProvider, "policytest" );
        ASSERT_TRUE( MountsAndReads( good ) );

        const struct { const char* key; CORE::CString value; const char* words; } cases[] =
        {
            { TMountPolicy::SettingTrustAnchors, otherAnchor, "No signature" },
            { TMountPolicy::SettingTrustAnchors, anchor + "@4", "No signature" },
            { TMountPolicy::SettingTrustAnchors, anchor + "@", TMountPolicy::SettingTrustAnchors },
            { TMountPolicy::SettingTrustAnchors, anchor + "0", TMountPolicy::SettingTrustAnchors },
            { TMountPolicy::SettingTrustAnchors, "", TMountPolicy::SettingTrustAnchors },
            { TMountPolicy::SettingKeyProvider, "policytest.none", "policytest.none" },
            { TMountPolicy::SettingRequiredProfile, "hidden", TMountPolicy::SettingRequiredProfile },
            { TMountPolicy::SettingRequiredProfile, "", TMountPolicy::SettingRequiredProfile },
            { TMountPolicy::SettingTitleId, Hex( packId, 16 ), "title" },
            { TMountPolicy::SettingTitleId, "12", TMountPolicy::SettingTitleId },
            { TMountPolicy::SettingPackId, Hex( titleId, 16 ), "not one of the packs" },
            { TMountPolicy::SettingPackId, Hex( packId, 16 ) + ",zz", TMountPolicy::SettingPackId },
            { TMountPolicy::SettingMinimumGeneration, "6", "older" },
            { TMountPolicy::SettingMinimumGeneration, "-1", TMountPolicy::SettingMinimumGeneration },
            { TMountPolicy::SettingMinimumGeneration, "18446744073709551616", TMountPolicy::SettingMinimumGeneration }
        };
        for ( size_t i = 0; i < sizeof( cases ) / sizeof( cases[ 0 ] ); ++i )
        {
            VFS::CArchiveSettings settings( good );
            Set( settings, cases[ i ].key, cases[ i ].value );
            ASSERT_TRUE( RefusedFor( settings, cases[ i ].words ) );
        }

        // a list may be given in parts, a value that is no list may not
        VFS::CArchiveSettings parts = MountOf( "protected.guppack" );
        Set( parts, TMountPolicy::SettingTrustAnchors, otherAnchor );
        Set( parts, TMountPolicy::SettingKeyProvider, "policytest" );
        ASSERT_TRUE( RefusedFor( parts, "No signature" ) );
        parts.GetArchiveSpecificSettings().Set( TMountPolicy::SettingTrustAnchors, CORE::CVariant( anchor ) );
        ASSERT_TRUE( MountsAndReads( parts ) );
        Set( parts, TMountPolicy::SettingRequiredProfile, "signed" );
        parts.GetArchiveSpecificSettings().Set( TMountPolicy::SettingRequiredProfile, CORE::CVariant( "protectedHidden" ) );
        ASSERT_TRUE( RefusedFor( parts, "more than one value" ) );

        // the key of a block is wrong: the content cannot be had
        VFS::CArchiveSettings wrongKey( good );
        Set( wrongKey, TMountPolicy::SettingKeyProvider, "policytest.wrong" );
        ASSERT_FALSE( MountsAndReads( wrongKey ) );
        ASSERT_TRUE( MountsAndReads( good ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount policy: the settings of a mount cannot weaken a policy that the program set" )
    try
    {
        ASSERT_TRUE( keysReady );
        GUPPACK::CGupPackTrustPolicy code;
        code.SetRequiredProfile( 2 );
        code.AddTrustAnchor( otherPublicKey );
        GUPPACK::CGupPackPolicyRegistry::Instance().SetPolicy( "/gpmp", code );
        VFS::CArchiveSettings settings = MountOf( "protected.guppack" );
        Set( settings, TMountPolicy::SettingRequiredProfile, "open" );
        Set( settings, TMountPolicy::SettingKeyProvider, "policytest" );
        ASSERT_TRUE( RefusedFor( settings, "No signature" ) );
        Set( settings, TMountPolicy::SettingTrustAnchors, anchor );
        ASSERT_TRUE( RefusedFor( settings, "None of the trust anchors" ) );

        VFS::CArchiveSettings open = MountOf( "open.guppack" );
        Set( open, TMountPolicy::SettingRequiredProfile, "open" );
        ASSERT_TRUE( RefusedFor( open, "The policy requires" ) );

        // a policy without anchors refuses every signed pack
        GUPPACK::CGupPackPolicyRegistry::Instance().SetPolicy( "/gpmp", GUPPACK::CGupPackTrustPolicy() );
        ASSERT_TRUE( RefusedFor( settings, "no trust anchor" ) );

        // the program trusts the key: the settings add the provider and ask for more
        GUPPACK::CGupPackTrustPolicy trusting;
        trusting.SetRequiredProfile( 1 );
        trusting.AddTrustAnchor( publicKey );
        GUPPACK::CGupPackPolicyRegistry::Instance().SetPolicy( "/gpmp", trusting );
        ASSERT_TRUE( MountsAndReads( settings ) );
        Set( settings, TMountPolicy::SettingRequiredProfile, "protectedHidden" );
        ASSERT_TRUE( RefusedFor( settings, "The policy requires" ) );
        GUPPACK::CGupPackPolicyRegistry::Instance().RemovePolicy( "/gpmp" );
    }
    catch ( ... )
    {
        ERRORHERE;
        GUPPACK::CGupPackPolicyRegistry::Instance().RemovePolicy( "/gpmp" );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount policy: a pack inside a pack gets the demands of the outer mount, without its pack id and generation" )
    try
    {
        ASSERT_TRUE( keysReady );
        ASSERT_TRUE( BuildPolicyPack( CORE::CombinePath( dir, "outer.guppack" ), 2, CORE::CombinePath( dir, "protected.guppack" ) ) );
        ASSERT_TRUE( BuildPolicyPack( CORE::CombinePath( dir, "outeropen.guppack" ), 2, CORE::CombinePath( dir, "open.guppack" ) ) );
        VFS::CArchiveSettings settings = MountOf( "outer.guppack" );
        Set( settings, TMountPolicy::SettingRequiredProfile, "protected" );
        Set( settings, TMountPolicy::SettingTrustAnchors, anchor );
        Set( settings, TMountPolicy::SettingPackId, Hex( packId, 16 ) );
        Set( settings, TMountPolicy::SettingKeyProvider, "policytest" );
        settings.SetAutoMountSubArchives( true );
        settings.SetAutoMountSubArchivesIsRecursive( true );
        ASSERT_TRUE( vfs.MountArchive( settings ) );
        CORE::CString text;
        ASSERT_TRUE( ReadText( "gpmp/inner.guppack/docs/note.txt", text ) );
        ASSERT_TRUE( text == "a line of text in a pack" );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "gpmp" ) );

        settings.SetArchivePath( "gpmptemp/outeropen.guppack" );
        ASSERT_TRUE( vfs.MountArchive( settings ) );
        ASSERT_FALSE( vfs.IsMountedArchive( "gpmp/inner.guppack" ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "gpmp" ) );

        CORE::CValueList outer, nested;
        outer.Set( TMountPolicy::SettingPackId, CORE::CVariant( "a" ) );
        outer.Set( TMountPolicy::SettingMinimumGeneration, CORE::CVariant( "1" ) );
        outer.Set( TMountPolicy::SettingTitleId, CORE::CVariant( "b" ) );
        outer.Set( TMountPolicy::SettingRequiredProfile, CORE::CVariant( "signed" ) );
        outer.Set( TMountPolicy::SettingTrustAnchors, CORE::CVariant( "c" ) );
        outer.Set( TMountPolicy::SettingKeyProvider, CORE::CVariant( "d" ) );
        TMountPolicy::Inherit( outer, nested );
        ASSERT_TRUE( "signed" == nested.GetValueAlways( TMountPolicy::SettingRequiredProfile ).AsString() );
        ASSERT_TRUE( "c" == nested.GetValueAlways( TMountPolicy::SettingTrustAnchors ).AsString() );
        ASSERT_TRUE( "d" == nested.GetValueAlways( TMountPolicy::SettingKeyProvider ).AsString() );
        ASSERT_TRUE( nested.HasKey( TMountPolicy::SettingTitleId ) && !nested.HasKey( TMountPolicy::SettingPackId ) && !nested.HasKey( TMountPolicy::SettingMinimumGeneration ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUPPACK::CGupPackKeyProviderRegistry::Instance().Unregister( "policytest", &provider );
    GUPPACK::CGupPackKeyProviderRegistry::Instance().Unregister( "policytest.wrong", &wrongProvider );
    vfs.UnmountArchiveByName( "GupPackMountPolicyTempDir" );
    CORE::DeleteDir( dir, true );
}

/*-------------------------------------------------------------------------*/
