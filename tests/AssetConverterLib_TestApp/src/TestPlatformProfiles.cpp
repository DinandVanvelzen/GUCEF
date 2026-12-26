/*
 *  AssetConverterLib_TestApp: Tests of the platform profiles, their inheritance and the shipped set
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

#include <exception>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H
#include "AssetConverterLib_CPackProjectPlacement.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#include "AssetConverterLib_CPackProjectSchema.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#include "AssetConverterLib_CPackProjectVariant.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#include "TestPlatformProfiles.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const FileHead = "{\"format\":\"gucef-platform-profile\",\"formatVersion\":1,";

/** The profile of the members, which stand without the outer braces */
CPlatformProfile
MakeProfile( const CORE::CString& members )
{GUCEF_TRACE;

    CORE::CDataNode document;
    CPlatformProfile profile;
    if ( CCanonicalJson::Parse( FileHead + members + "}", document ) )
        profile.Deserialize( document, CORE::CDataNodeSerializableSettings() );
    return profile;
}

/*-------------------------------------------------------------------------*/

/** A base and two profiles over it */
void
RegisterFamily( CPlatformProfileRegistry& registry )
{GUCEF_TRACE;

    registry.Register( MakeProfile( "\"id\":\"base\",\"base\":true,\"class\":\"pc\",\"platforms\":[\"windows\",\"linux\"],"
                                    "\"facts\":{\"display\":{\"width\":100,\"height\":50},\"gpu\":{\"textureFamilies\":[\"s3tc\",\"bptc\"]}},"
                                    "\"defaults\":{\"engine\":\"ogre\",\"cookProfile\":\"desktop\",\"image\":{\"ui\":\"png\",\"maxSize\":1024}},"
                                    "\"sources\":{\"facts.display\":{\"kind\":\"source\",\"ref\":\"a document\"}}" ) );
    registry.Register( MakeProfile( "\"id\":\"middle\",\"extends\":\"base\",\"tier\":\"mid\",\"year\":2026,"
                                    "\"facts\":{\"display\":{\"width\":200},\"gpu\":{\"textureFamilies\":[\"astc\"]}},"
                                    "\"defaults\":{\"image\":{\"maxSize\":2048}},\"ratios\":{\"colour\":{\"bitsPerPixel\":3.56}}" ) );
}

/*-------------------------------------------------------------------------*/

const CPlatformProfileValue*
FindEffective( const TPlatformProfileValueVector& values, const CORE::CString& path )
{GUCEF_TRACE;

    for ( size_t i=0; i<values.size(); ++i )
        if ( values[ i ].GetPath() == path )
            return &values[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
IsEffective( const TPlatformProfileValueVector& values, const CORE::CString& path, const CORE::CString& text, TPackValueLayer layer, const CORE::CString& origin )
{GUCEF_TRACE;

    const CPlatformProfileValue* value = FindEffective( values, path );
    return GUCEF_NULL != value && value->GetValue().AsString() == text && value->GetLayer() == layer && value->GetOrigin() == origin;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
MakeList( const char* a, const char* b = GUCEF_NULL )
{GUCEF_TRACE;

    CORE::CString::StringVector list;
    list.push_back( a );
    if ( GUCEF_NULL != b )
        list.push_back( b );
    return list;
}

/*-------------------------------------------------------------------------*/

bool
IsRegisteredCookPreset( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString::StringVector presets = CCookProfile::GetPresetNames();
    for ( size_t i=0; i<presets.size(); ++i )
        if ( presets[ i ] == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
TestDocument( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "a profile reads and writes all of its members" )
        try
        {
            const CORE::CString text = CORE::CString( FileHead ) + "\"id\":\"p\",\"extends\":\"b\",\"displayName\":\"P\",\"class\":\"console\",\"tier\":\"low\",\"year\":2020,"
                "\"platforms\":[\"x\"],\"architectures\":[\"arm64\"],\"authoringOnly\":true,\"base\":true,\"facts\":{\"cpu\":{\"cores\":4}},\"defaults\":{\"engine\":\"none\"},"
                "\"ratios\":{\"music\":{\"kilobitsPerSecond\":96}},\"sources\":{\"facts.cpu\":{\"kind\":\"measured\"}},\"added\":{\"by\":\"a later version\"}}";
            CORE::CDataNode document;
            ASSERT_TRUE( CCanonicalJson::Parse( text, document ) );
            TPackProjectProblemVector problems;
            ASSERT_TRUE( CPackProjectSchema::Validate( CPackProjectSchema::GetPlatformProfileSchema(), document, problems ) );
            CPlatformProfile profile;
            ASSERT_TRUE( profile.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( profile.IsAuthoringOnly() && profile.IsBase() && 2020 == profile.GetYear() && "console" == profile.GetDeviceClass() );
            CORE::CDataNode written;
            ASSERT_TRUE( profile.Serialize( written, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( CCanonicalJson::ToJson( document ) == CCanonicalJson::ToJson( written ) );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestInheritance( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "objects merge by member, lists are replaced and the digest follows what counts" )
        try
        {
            CPlatformProfileRegistry registry;
            RegisterFamily( registry );
            const CPlatformProfileResolver resolver( registry );
            CPlatformProfile resolved;
            CORE::CString digest;
            TPackProjectProblemVector problems;
            ASSERT_TRUE( resolver.Resolve( "middle", resolved, digest, problems ) && problems.empty() && 64 == digest.Length() );
            ASSERT_TRUE( "pc" == resolved.GetDeviceClass() && "mid" == resolved.GetTier() && 2 == resolved.GetPlatforms().size() && !resolved.IsBase() );
            CORE::CVariant value;
            ASSERT_TRUE( CPlatformProfileResolver::FindValue( resolved.GetFacts(), "display.width", value ) && 200 == value.AsUInt32() );
            ASSERT_TRUE( CPlatformProfileResolver::FindValue( resolved.GetFacts(), "display.height", value ) && 50 == value.AsUInt32() );
            ASSERT_TRUE( CPlatformProfileResolver::FindValue( resolved.GetDefaults(), "image.ui", value ) && "png" == value.AsString() );
            ASSERT_FALSE( CPlatformProfileResolver::FindValue( resolved.GetDefaults(), "image", value ) );
            ASSERT_FALSE( CPlatformProfileResolver::FindValue( resolved.GetDefaults(), "image.none", value ) );
            CORE::CString::StringVector families;
            ASSERT_TRUE( CPlatformProfileResolver::FindList( resolved.GetFacts(), "gpu.textureFamilies", families ) );
            ASSERT_TRUE( 1 == families.size() && "astc" == families[ 0 ] );

            CORE::CString again;
            CPlatformProfile changed = *registry.Find( "middle" );
            changed.SetDisplayName( "Another name" );
            registry.Register( changed );
            ASSERT_TRUE( resolver.Resolve( "middle", resolved, again, problems ) && again == digest );
            changed = *registry.Find( "base" );
            changed.GetDefaults().FindChild( "image" )->SetAttribute( "ui", CORE::CString( "dds" ) );
            registry.Register( changed );
            ASSERT_TRUE( resolver.Resolve( "middle", resolved, again, problems ) && again != digest );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a value without a mark is an estimate, also when the value it replaces has one" )
        try
        {
            CPlatformProfileRegistry registry;
            RegisterFamily( registry );
            CPackProjectVariant variant;
            variant.SetId( "v" );
            variant.SetProfileId( "middle" );
            TPlatformProfileValueVector values;
            TPackProjectProblemVector problems;
            ASSERT_TRUE( CPlatformProfileResolver( registry ).GetEffectiveValues( variant, GUCEF_NULL, GUCEF_NULL, values, problems ) );
            const CPlatformProfileValue* width = FindEffective( values, "facts.display.width" );
            const CPlatformProfileValue* height = FindEffective( values, "facts.display.height" );
            const CPlatformProfileValue* engine = FindEffective( values, "defaults.engine" );
            ASSERT_TRUE( GUCEF_NULL != width && GUCEF_NULL != height && GUCEF_NULL != engine );
            ASSERT_TRUE( PLATFORMVALUESOURCE_ESTIMATE == width->GetSource() && width->GetReference().IsNULLOrEmpty() );
            ASSERT_TRUE( PLATFORMVALUESOURCE_SOURCE == height->GetSource() && "a document" == height->GetReference() );
            ASSERT_TRUE( PLATFORMVALUESOURCE_ESTIMATE == engine->GetSource() );

            CPlatformProfile resolved;
            CORE::CString digest;
            ASSERT_TRUE( CPlatformProfileResolver( registry ).Resolve( "middle", resolved, digest, problems ) );
            ASSERT_TRUE( GUCEF_NULL != resolved.GetSources().FindChild( "facts.display.height" ) && GUCEF_NULL == resolved.GetSources().FindChild( "facts.display.width" ) );

            CORE::CDataNode node;
            CPlatformProfileValue read;
            ASSERT_TRUE( height->Serialize( node ) && read.Deserialize( node ) );
            ASSERT_TRUE( read.GetPath() == height->GetPath() && read.GetValue().AsUInt32() == 50 && read.GetLayer() == height->GetLayer() && read.GetOrigin() == "base" && read.GetSource() == height->GetSource() && read.GetReference() == height->GetReference() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a cycle, a missing parent and a missing profile are errors" )
        try
        {
            CPlatformProfileRegistry registry;
            registry.Register( MakeProfile( "\"id\":\"a\",\"extends\":\"b\"" ) );
            registry.Register( MakeProfile( "\"id\":\"b\",\"extends\":\"a\"" ) );
            registry.Register( MakeProfile( "\"id\":\"orphan\",\"extends\":\"nobody\"" ) );
            const CPlatformProfileResolver resolver( registry );
            CPlatformProfile resolved;
            CORE::CString digest;
            const char* const ids[ 4 ] = { "a", "orphan", "none", "" };
            const char* const texts[ 4 ] = { "a -> b -> a", "nobody", "none", "No platform profile" };
            for ( UInt32 i=0; i<4; ++i )
            {
                TPackProjectProblemVector problems;
                ASSERT_FALSE( resolver.Resolve( ids[ i ], resolved, digest, problems ) );
                ASSERT_TRUE( 1 == problems.size() && CPackProjectProblem::CodeProfile == problems[ 0 ].GetCode() && PACKPROBLEMSEVERITY_ERROR == problems[ 0 ].GetSeverity() );
                ASSERT_TRUE( problems[ 0 ].GetText().HasSubstr( texts[ i ], true ) >= 0 );
            }
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestOverrides( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "every layer replaces the one before and is named as the origin" )
        try
        {
            CPlatformProfileRegistry registry;
            RegisterFamily( registry );
            CPackProjectVariant variant;
            variant.SetId( "small" );
            variant.SetProfileId( "middle" );
            ASSERT_TRUE( CCanonicalJson::Parse( "{\"cookProfile\":{\"preset\":\"web\"},\"image\":{\"maxSize\":512},\"pack\":{\"codec\":\"lz4\",\"level\":1}}", variant.GetOverrides() ) );
            CORE::CDataNode packRules;
            ASSERT_TRUE( CCanonicalJson::Parse( "{\"pack\":{\"codec\":\"store\"}}", packRules ) );
            CPackProjectPlacement placement;
            placement.SetPackId( "main" );
            placement.SetPath( "ui/frame.png" );
            placement.SetFormat( "dds:bc7" );

            const CPlatformProfileResolver resolver( registry );
            TPlatformProfileValueVector values;
            TPackProjectProblemVector problems;
            ASSERT_TRUE( resolver.GetEffectiveValues( variant, &packRules, &placement, values, problems ) && problems.empty() );
            ASSERT_TRUE( IsEffective( values, "defaults.image.ui", "png", PACKVALUELAYER_PROFILE_BASE, "base" ) );
            ASSERT_TRUE( IsEffective( values, "ratios.colour.bitsPerPixel", "3.56", PACKVALUELAYER_PROFILE, "middle" ) || IsEffective( values, "ratios.colour.bitsPerPixel", "3.560000", PACKVALUELAYER_PROFILE, "middle" ) );
            ASSERT_TRUE( IsEffective( values, "defaults.image.maxSize", "512", PACKVALUELAYER_VARIANT, "small" ) );
            ASSERT_TRUE( IsEffective( values, "defaults.pack.level", "1", PACKVALUELAYER_VARIANT, "small" ) );
            ASSERT_TRUE( IsEffective( values, "defaults.pack.codec", "store", PACKVALUELAYER_PACK, "main" ) );
            ASSERT_TRUE( IsEffective( values, "format", "dds:bc7", PACKVALUELAYER_ITEM, "ui/frame.png" ) );
            ASSERT_TRUE( IsEffective( values, "defaults.cookProfile.preset", "web", PACKVALUELAYER_VARIANT, "small" ) );
            ASSERT_TRUE( GUCEF_NULL == FindEffective( values, "defaults.cookProfile" ) );
            placement.SetFormat( CPackProjectPlacement::FormatAuto );
            ASSERT_TRUE( resolver.GetEffectiveValues( variant, GUCEF_NULL, &placement, values, problems ) );
            ASSERT_TRUE( GUCEF_NULL == FindEffective( values, "format" ) );

            CPlatformProfile plain;
            CPlatformProfile overridden;
            CORE::CString plainDigest;
            CORE::CString digest;
            ASSERT_TRUE( resolver.Resolve( "middle", plain, plainDigest, problems ) );
            ASSERT_TRUE( resolver.ResolveVariant( variant, overridden, digest, problems ) );
            ASSERT_TRUE( digest == plainDigest );
            CORE::CVariant value;
            ASSERT_TRUE( CPlatformProfileResolver::FindValue( overridden.GetDefaults(), "image.maxSize", value ) && 512 == value.AsUInt32() );
            ASSERT_TRUE( CPlatformProfileResolver::FindValue( overridden.GetDefaults(), "cookProfile.preset", value ) && "web" == value.AsString() );
            ASSERT_FALSE( CPlatformProfileResolver::FindValue( overridden.GetDefaults(), "cookProfile", value ) );
            ASSERT_TRUE( CPlatformProfileResolver::FindValue( plain.GetDefaults(), "image.maxSize", value ) && 2048 == value.AsUInt32() );
            ASSERT_TRUE( CCanonicalJson::ToJson( plain.GetFacts() ) == CCanonicalJson::ToJson( overridden.GetFacts() ) );

            variant.SetProfileId( "base" );
            ASSERT_FALSE( resolver.ResolveVariant( variant, overridden, digest, problems ) );
            ASSERT_TRUE( 1 == problems.size() && CPackProjectProblem::CodeProfile == problems[ 0 ].GetCode() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestRegistry( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "the last loaded profile of an id wins and a bad file is left out with its path" )
        try
        {
            MakeWorkFolder( "profiles-a" );
            MakeWorkFolder( "profiles-b" );
            ASSERT_TRUE( WriteWorkFile( "profiles-a/one.platformprofile.json", CORE::CString( FileHead ) + "\"id\":\"one\",\"year\":2020}" ) );
            ASSERT_TRUE( WriteWorkFile( "profiles-a/two.platformprofile.json", CORE::CString( FileHead ) + "\"id\":\"two\",\"base\":true}" ) );
            ASSERT_TRUE( WriteWorkFile( "profiles-a/other.json", "{\"id\":\"other\"}" ) );
            ASSERT_TRUE( WriteWorkFile( "profiles-b/one.platformprofile.json", CORE::CString( FileHead ) + "\"id\":\"one\",\"year\":2028}" ) );
            ASSERT_TRUE( WriteWorkFile( "profiles-b/schema.platformprofile.json", CORE::CString( FileHead ) + "\"id\":\"bad\",\"class\":\"toaster\"}" ) );
            ASSERT_TRUE( WriteWorkFile( "profiles-b/text.platformprofile.json", "no json" ) );
            ASSERT_TRUE( WriteWorkFile( "profiles-b/version.platformprofile.json", "{\"format\":\"gucef-platform-profile\",\"formatVersion\":2,\"id\":\"later\"}" ) );

            CPlatformProfileRegistry registry;
            TPackProjectProblemVector problems;
            ASSERT_TRUE( 2 == registry.LoadFolder( "work/profiles-a", problems ) && problems.empty() );
            ASSERT_TRUE( GUCEF_NULL != registry.Find( "one" ) && 2020 == registry.Find( "one" )->GetYear() );
            ASSERT_TRUE( 1 == registry.LoadFolder( "work/profiles-b", problems ) );
            ASSERT_TRUE( GUCEF_NULL != registry.Find( "one" ) && 2028 == registry.Find( "one" )->GetYear() && registry.Find( "one" )->GetFile().HasSubstr( "profiles-b", true ) >= 0 );
            CORE::CString::StringVector ids;
            registry.GetIds( ids, false );
            ASSERT_TRUE( 1 == ids.size() && "one" == ids[ 0 ] );
            registry.GetIds( ids, true );
            ASSERT_TRUE( 2 == ids.size() && "two" == ids[ 1 ] );
            bool hasSchema = false;
            bool hasText = false;
            bool hasVersion = false;
            for ( size_t i=0; i<problems.size(); ++i )
            {
                hasSchema = hasSchema || ( CPackProjectProblem::CodeSchema == problems[ i ].GetCode() && problems[ i ].GetPath().HasSubstr( "schema.platformprofile", true ) >= 0 );
                hasText = hasText || ( CPackProjectProblem::CodeUnreadable == problems[ i ].GetCode() && problems[ i ].GetPath().HasSubstr( "text.platformprofile", true ) >= 0 );
                hasVersion = hasVersion || ( CPackProjectProblem::CodeVersion == problems[ i ].GetCode() && problems[ i ].GetPath().HasSubstr( "version.platformprofile", true ) >= 0 );
            }
            ASSERT_TRUE( hasSchema && hasText && hasVersion );
            ASSERT_FALSE( registry.Register( CPlatformProfile() ) );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestTextureFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "the block format nearest to the rate is chosen from the families" )
        try
        {
            const CORE::CString::StringVector astc = MakeList( "astc" );
            const CORE::CString::StringVector mobile = MakeList( "etc2", "astc" );
            const CORE::CString::StringVector desktop = MakeList( "s3tc", "bptc" );
            const CORE::CString::StringVector s3tc = MakeList( "s3tc" );
            const CORE::CString::StringVector etc2 = MakeList( "etc2" );
            ASSERT_TRUE( "ktx:astc_6x6" == CPlatformProfileResolver::SelectTextureFormat( 3.56, mobile, true, false ) );
            ASSERT_TRUE( "ktx:astc_5x5" == CPlatformProfileResolver::SelectTextureFormat( 5.12, mobile, true, false ) );
            ASSERT_TRUE( "ktx:astc_4x4" == CPlatformProfileResolver::SelectTextureFormat( 8.0, astc, true, false ) );
            ASSERT_TRUE( "ktx:astc_12x12" == CPlatformProfileResolver::SelectTextureFormat( 0.1, astc, false, false ) );
            ASSERT_TRUE( "ktx:astc_4x4" == CPlatformProfileResolver::SelectTextureFormat( 32.0, astc, false, false ) );
            ASSERT_TRUE( "dds:bc7" == CPlatformProfileResolver::SelectTextureFormat( 8.0, desktop, true, false ) );
            ASSERT_TRUE( "dds:bc5" == CPlatformProfileResolver::SelectTextureFormat( 8.0, desktop, false, true ) );
            ASSERT_TRUE( "dds:bc1" == CPlatformProfileResolver::SelectTextureFormat( 4.0, s3tc, false, false ) );
            ASSERT_TRUE( "dds:bc3" == CPlatformProfileResolver::SelectTextureFormat( 4.0, s3tc, true, false ) );
            ASSERT_TRUE( "dds:bc3" == CPlatformProfileResolver::SelectTextureFormat( 4.0, s3tc, false, true ) );
            ASSERT_TRUE( "ktx:etc2_rgb" == CPlatformProfileResolver::SelectTextureFormat( 4.0, etc2, false, false ) );
            ASSERT_TRUE( "ktx:etc2_rgba" == CPlatformProfileResolver::SelectTextureFormat( 4.0, etc2, true, false ) );
            ASSERT_TRUE( "ktx:eac_rg11" == CPlatformProfileResolver::SelectTextureFormat( 4.0, etc2, false, true ) );
            ASSERT_TRUE( CPlatformProfileResolver::SelectTextureFormat( 4.0, MakeList( "pvrtc" ), false, false ).IsNULLOrEmpty() );
            ASSERT_TRUE( CPlatformProfileResolver::SelectTextureFormat( 4.0, CORE::CString::StringVector(), false, false ).IsNULLOrEmpty() );
            ASSERT_TRUE( CPlatformProfileResolver::SelectTextureFormat( 0.0, astc, false, false ).IsNULLOrEmpty() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "every rate gives a format that the encoder can write in the container" )
        try
        {
            const char* const families[ 4 ] = { "astc", "bptc", "etc2", "s3tc" };
            for ( UInt32 f=0; f<4; ++f )
            {
                for ( UInt32 rate=1; rate<=40; ++rate )
                {
                    for ( UInt32 kind=0; kind<3; ++kind )
                    {
                        const CORE::CString format = CPlatformProfileResolver::SelectTextureFormat( rate * 0.25, MakeList( families[ f ] ), 1 == kind, 2 == kind );
                        const CORE::CString::StringVector parts = format.ParseElements( ':', false );
                        ASSERT_TRUE( 2 == parts.size() );
                        const CORE::CString container = parts.front();
                        const CORE::CString encoding = parts.back().Uppercase();     // the encoder knows "ASTC_6X6" as "ASTC_6x6"
                        ASSERT_TRUE( CTextureEncoder::IsBlockFormat( encoding ) );
                        ASSERT_TRUE( CTextureEncoder::GetContainer( encoding, "dds" ) == container );
                    }
                }
            }
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestShippedProfiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "every shipped profile is valid, resolves and names a cook profile that exists" )
        try
        {
            CPlatformProfileRegistry registry;
            TPackProjectProblemVector problems;
            const UInt32 count = registry.LoadShipped( problems );
            for ( size_t i=0; i<problems.size(); ++i )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, problems[ i ].GetPath() << ": " << problems[ i ].GetText() );
            ASSERT_TRUE( problems.empty() );
            CORE::CString::StringVector files;
            VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, "AssetConverterLib/platformprofiles", false, true, "*.json" );
            ASSERT_TRUE( count > 0 && files.size() == count );

            const char* const expected[ 26 ] = { "android-phone-low-2026", "android-phone-mid-2026", "android-phone-high-2026", "android-tablet-low-2026", "android-tablet-mid-2026",
                "android-tablet-high-2026", "ios-phone-2026", "ios-tablet-2026", "web-desktop-2026", "web-mobile-2026", "pc-low-2026", "pc-mid-2026", "pc-high-2026", "steam-deck-2022",
                "xbox-one-2013", "xbox-one-x-2017", "xbox-series-s-2020", "xbox-series-s-uwp-2020", "xbox-series-x-2020", "playstation-4-2013", "playstation-4-pro-2016",
                "playstation-5-2020", "playstation-5-pro-2024", "switch-2017", "switch-2-2025", "headless" };
            CORE::CString::StringVector ids;
            registry.GetIds( ids, false );
            ASSERT_TRUE( 26 == ids.size() );
            for ( UInt32 i=0; i<26; ++i )
                ASSERT_TRUE( GUCEF_NULL != registry.Find( expected[ i ] ) && !registry.Find( expected[ i ] )->IsBase() );

            const CPlatformProfileResolver resolver( registry );
            for ( size_t i=0; i<ids.size(); ++i )
            {
                CPlatformProfile profile;
                CORE::CString digest;
                ASSERT_TRUE( resolver.Resolve( ids[ i ], profile, digest, problems ) );
                ASSERT_TRUE( !profile.GetDisplayName().IsNULLOrEmpty() && !profile.GetDeviceClass().IsNULLOrEmpty() && !profile.GetPlatforms().empty() && !profile.GetArchitectures().empty() );
                ASSERT_TRUE( ( "console" == profile.GetDeviceClass() ) == profile.IsAuthoringOnly() );
                CORE::CVariant value;
                ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetDefaults(), "engine", value ) );
                const CORE::CString engine = value.AsString();
                ASSERT_TRUE( "ogre" == engine || "ogrenext" == engine || CPlatformProfile::EngineNone == engine );
                if ( CPlatformProfile::EngineNone != engine )
                    ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetDefaults(), "cookProfile", value ) && IsRegisteredCookPreset( value.AsString() ) );

                // the desired rate gives a format that the chosen families hold
                CORE::CString::StringVector families;
                ASSERT_TRUE( CPlatformProfileResolver::FindList( profile.GetFacts(), "gpu.textureFamilies", families ) );
                ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetRatios(), "colour.bitsPerPixel", value ) );
                ASSERT_FALSE( CPlatformProfileResolver::SelectTextureFormat( value.AsFloat64(), families, true, false ).IsNULLOrEmpty() );
                ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetRatios(), "normal.bitsPerPixel", value ) );
                ASSERT_FALSE( CPlatformProfileResolver::SelectTextureFormat( value.AsFloat64(), families, false, true ).IsNULLOrEmpty() );
                ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetRatios(), "music.kilobitsPerSecond", value ) && value.AsFloat64() > 0.0 );
                ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetRatios(), "speech.kilobitsPerSecond", value ) && value.AsFloat64() > 0.0 );

                // a default that the device cannot decode would stop every build
                CORE::CString::StringVector codecs;
                ASSERT_TRUE( CPlatformProfileResolver::FindList( profile.GetFacts(), "runtimeCodecs", codecs ) );
                const char* const formats[ 5 ] = { "image.ui", "audio.effect.format", "audio.music.format", "audio.speech.format", "pack.codec" };
                for ( UInt32 f=0; f<5; ++f )
                {
                    ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetDefaults(), formats[ f ], value ) );
                    bool isListed = false;
                    for ( size_t c=0; c<codecs.size(); ++c )
                        isListed = isListed || codecs[ c ] == value.AsString();
                    ASSERT_TRUE( isListed );
                }
            }

            CPlatformProfile phone;
            CORE::CString digest;
            ASSERT_TRUE( resolver.Resolve( "android-phone-low-2026", phone, digest, problems ) );
            CORE::CVariant value;
            ASSERT_TRUE( CPlatformProfileResolver::FindValue( phone.GetDefaults(), "audio.effect.quality", value ) && value.AsFloat64() < 0.4 );
            ASSERT_TRUE( CPlatformProfileResolver::FindValue( phone.GetDefaults(), "audio.effect.sampleRate", value ) && 44100 == value.AsUInt32() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the shipped files are in the form the program writes" )
        try
        {
            CORE::CString::StringVector files;
            VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, "AssetConverterLib/platformprofiles", false, true, "*.json" );
            for ( size_t i=0; i<files.size(); ++i )
            {
                CORE::CDataNode document;
                ASSERT_TRUE( CCanonicalJson::Load( files[ i ], document ) );
                ASSERT_TRUE( ReadVfsText( files[ i ] ).Trim( true ).Trim( false ) == CCanonicalJson::ToJson( document ).Trim( true ).Trim( false ) );
            }
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

void
PerformPlatformProfileTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PlatformProfiles" );

    TestDocument();
    TestInheritance();
    TestOverrides();
    TestRegistry();
    TestTextureFormats();
    TestShippedProfiles();
}

/*-------------------------------------------------------------------------*/
