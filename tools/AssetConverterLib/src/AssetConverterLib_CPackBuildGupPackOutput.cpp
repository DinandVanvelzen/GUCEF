/*
 *  AssetConverterLib: writes the staged content of an output as a GUPPACK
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
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#include "AssetConverterLib_CPackBuildOutputRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#include "AssetConverterLib_CPackBuildOutputResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CSECUREBUFFER_H
#include "gucefCORE_CSecureBuffer.h"
#define GUCEF_CORE_CSECUREBUFFER_H
#endif /* GUCEF_CORE_CSECUREBUFFER_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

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

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H
#include "gucefGUPPACK_CGupPackBuilderSettings.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#include "gucefGUPPACK_CGupPackCrypto.h"
#define GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H
#include "gucefGUPPACK_CGupPackEntrySettings.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYSETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#include "gucefGUPPACK_CGupPackFileVolumeSink.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#include "gucefGUPPACK_CGupPackKeyProviderRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLOADER_H
#include "gucefGUPPACK_CGupPackLoader.h"
#define GUCEF_GUPPACK_CGUPPACKLOADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKLOADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#include "gucefGUPPACK_CGupPackStaticKeyProvider.h"
#define GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKSIGNER_H
#include "gucefGUPPACK_IGupPackSigner.h"
#define GUCEF_GUPPACK_IGUPPACKSIGNER_H
#endif /* GUCEF_GUPPACK_IGUPPACKSIGNER_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#include "AssetConverterLib_CPackBuildSecurityConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCIPHER_H
#include "gucefGUPPACK_CGupPackCipher.h"
#define GUCEF_GUPPACK_CGUPPACKCIPHER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCIPHER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H
#include "gucefGUPPACK_CGupPackSecuritySettings.h"
#define GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#include "AssetConverterLib_CIPackBuildKeySource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#include "AssetConverterLib_CPackBuildConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#include "AssetConverterLib_CPackBuildConfigurationResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#include "AssetConverterLib_CPackBuildMountDescription.h"
#define ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#include "AssetConverterLib_CPackBuildStagedContent.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H
#include "AssetConverterLib_CPackBuildStagedFile.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H ? */

#include "AssetConverterLib_CPackBuildGupPackOutput.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PACKLIB = ::GUCEF::GUPPACK;

static const UInt32 IdSize = 16;
static const UInt32 KeySize = PACKLIB::CGupPackCrypto::KeySize;

/** numbers the key providers that a check registers */
static MT::CTAtomic< UInt32 > g_providerNumber( 0 );

/*-------------------------------------------------------------------------*/

/** Signs through a key source that does not give the secret away */
class CKeySourceSigner : public PACKLIB::IGupPackSigner
{
    public:

    CKeySourceSigner( CIPackBuildKeySource& source, const CPackBuildKeyRequest& request );

    virtual ~CKeySourceSigner() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Sign( const UInt8* signatureInput, UInt32 signatureInputSize, UInt8* signature64, UInt8* publicKey32 ) GUCEF_VIRTUAL_OVERRIDE;

    const CORE::CString& GetReason( void ) const;

    private:

    CKeySourceSigner( const CKeySourceSigner& src );              /**< not implemented */
    CKeySourceSigner& operator=( const CKeySourceSigner& src );   /**< not implemented */

    CIPackBuildKeySource& m_source;
    CPackBuildKeyRequest m_request;
    CORE::CString m_reason;
};

/*-------------------------------------------------------------------------*/

CKeySourceSigner::CKeySourceSigner( CIPackBuildKeySource& source, const CPackBuildKeyRequest& request )
    : PACKLIB::IGupPackSigner()
    , m_source( source )
    , m_request( request )
    , m_reason()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKeySourceSigner::~CKeySourceSigner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CKeySourceSigner::Sign( const UInt8* signatureInput, UInt32 signatureInputSize, UInt8* signature64, UInt8* publicKey32 )
{GUCEF_TRACE;

    m_reason.Clear();
    return PACKKEYANSWER_FOUND == m_source.Sign( m_request, signatureInput, signatureInputSize, signature64, publicKey32, m_reason );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CKeySourceSigner::GetReason( void ) const
{GUCEF_TRACE;

    return m_reason;
}

/*-------------------------------------------------------------------------*/

static bool
ReadHex( const CORE::CString& text, UInt8* bytes, UInt32 size )
{GUCEF_TRACE;

    return CPackBuildSecurityConfiguration::ReadHex( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0, bytes, size );
}

/*-------------------------------------------------------------------------*/

/** An id of 16 bytes that is not all zeros */
static bool
ReadId( const CORE::CString& text, UInt8* id16 )
{GUCEF_TRACE;

    if ( !ReadHex( text, id16, IdSize ) )
        return false;
    for ( UInt32 i=0; i<IdSize; ++i )
        if ( 0 != id16[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static CPackBuildKeyRequest
MakeSigningRequest( const CPackBuildSecurityConfiguration& security )
{GUCEF_TRACE;

    CPackBuildKeyRequest request;
    request.SetName( security.GetSigningKey() );
    request.SetPurpose( PACKKEYPURPOSE_SIGNING );
    request.SetPublicKey( security.GetSigningPublicKey() );
    return request;
}

/*-------------------------------------------------------------------------*/

static CPackBuildKeyRequest
MakeContentRequest( const CPackBuildSecurityConfiguration& security )
{GUCEF_TRACE;

    CPackBuildKeyRequest request;
    request.SetName( security.GetContentKey() );
    request.SetPurpose( PACKKEYPURPOSE_CONTENT );
    return request;
}

/*-------------------------------------------------------------------------*/

/** A key of the right size, or the reason that there is none */
static bool
GetKey( const CPackBuildOutputRequest& request, const CPackBuildKeyRequest& keyRequest, CORE::CSecureBuffer& secret, CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == request.GetKeySource() )
    {
        reason = "There is no source of keys for the key \"" + keyRequest.GetName() + "\"";
        return false;
    }
    if ( PACKKEYANSWER_FOUND != request.GetKeySource()->GetSecret( keyRequest, secret, reason ) )
    {
        secret.Clear();
        if ( reason.IsNULLOrEmpty() )
            reason = "No source has the key \"" + keyRequest.GetName() + "\"";
        return false;
    }
    if ( KeySize == secret.GetSize() )
        return true;
    secret.Clear();
    reason = "The key \"" + keyRequest.GetName() + "\" does not have 32 bytes";
    return false;
}

/*-------------------------------------------------------------------------*/

/** The public key that a signature of the build has, from the seed or from a signature that is checked */
static bool
GetPublicKey( const CPackBuildOutputRequest& request, UInt8* publicKey32, CORE::CString& reason )
{GUCEF_TRACE;

    const CPackBuildSecurityConfiguration& security = request.GetConfiguration()->GetSecurity();
    const CPackBuildKeyRequest keyRequest = MakeSigningRequest( security );
    if ( GUCEF_NULL != request.GetKeySource() && request.GetKeySource()->CanSign( keyRequest ) )
    {
        static const UInt8 probe[] = { 'g', 'u', 'c', 'e', 'f', '-', 'k', 'e', 'y', '-', 'c', 'h', 'e', 'c', 'k' };
        UInt8 signature[ PACKLIB::CGupPackCrypto::SignatureSize ];
        if ( PACKKEYANSWER_FOUND != request.GetKeySource()->Sign( keyRequest, probe, sizeof( probe ), signature, publicKey32, reason ) )
        {
            if ( reason.IsNULLOrEmpty() )
                reason = "The source of the key \"" + keyRequest.GetName() + "\" does not sign";
            return false;
        }
        if ( !PACKLIB::CGupPackCrypto::Verify( publicKey32, probe, sizeof( probe ), signature ) )
        {
            reason = "The signature that the source of the key \"" + keyRequest.GetName() + "\" gives does not verify with its public key";
            return false;
        }
    }
    else
    {
        CORE::CSecureBuffer seed;
        if ( !GetKey( request, keyRequest, seed, reason ) )
            return false;
        if ( !PACKLIB::CGupPackCrypto::SignaturePublicKey( seed.GetData(), publicKey32 ) )
        {
            reason = "The signature codec is not available";
            return false;
        }
    }
    UInt8 expected[ KeySize ];
    if ( security.GetSigningPublicKey().IsNULLOrEmpty() )
        return true;
    if ( !ReadHex( security.GetSigningPublicKey(), expected, KeySize ) )
    {
        reason = "The public key of the project is not a text of 64 hexadecimal digits";
        return false;
    }
    if ( 0 == memcmp( expected, publicKey32, KeySize ) )
        return true;
    reason = "The key \"" + keyRequest.GetName() + "\" is not the signing key of the project: its public key is " + CORE::ConvertBytesToLowerHexString( publicKey32, KeySize ) + " and the project has " + security.GetSigningPublicKey();
    return false;
}

/*-------------------------------------------------------------------------*/

/** The name of a codec of a configuration in the codec registry, and the highest level it has; false for another name */
static bool
GetCodecType( const CORE::CString& name, CORE::CString& type, Int32& maxLevel )
{GUCEF_TRACE;

    type = name;
    if ( name == "zstd" )
        maxLevel = 22;
    else
    if ( name == "lz4" )
        maxLevel = 12;
    else
    if ( name == "zlib" )
    {
        type = "deflate";
        maxLevel = 9;
    }
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** How a file is stored: by its own codec, else by the rule that applies, else as a nested archive or with the default codec */
static bool
MakeEntrySettings( const CPackBuildConfiguration& configuration, const CPackBuildStagedFile& file, PACKLIB::CGupPackEntrySettings& settings, CORE::CString& reason )
{GUCEF_TRACE;

    const CPackBuildCompressionRule* rule = CPackBuildConfigurationResolver::FindRule( configuration, file.GetItemType(), file.GetPackPath() );
    CORE::CString codec = file.GetCodec();
    Int32 level = 0;
    if ( codec.IsNULLOrEmpty() && GUCEF_NULL != rule )
    {
        codec = rule->GetCodec();
        level = rule->GetLevel();
    }
    if ( codec.IsNULLOrEmpty() && !file.GetArchiveType().IsNULLOrEmpty() )
        codec = "passthrough";
    if ( codec.IsNULLOrEmpty() )
        codec = configuration.GetDefaultCodec();
    if ( 0 == level && codec == configuration.GetDefaultCodec() )
        level = configuration.GetDefaultLevel();

    CORE::CString archiveType = file.GetArchiveType();
    if ( archiveType.IsNULLOrEmpty() && CORE::ExtractFileExtention( file.GetPackPath() ).Lowercase() == "guppack" )
        archiveType = "guppack";
    if ( !archiveType.IsNULLOrEmpty() )
    {
        settings.SetIsArchive( true );
        settings.SetArchiveType( archiveType );
    }
    settings.SetScope( PACKLIB::GUPPACK_SCOPE_NONE );
    settings.SetAllowSolid( GUCEF_NULL != rule ? rule->IsSolid() : configuration.UsesSolidSmallEntries() );
    if ( codec == "passthrough" )
    {
        // the format has it for packs in the pack, any other archive is stored as it is
        settings.SetPassthrough( archiveType == "guppack" );
        settings.SetAllowSolid( false );
        return true;
    }
    if ( codec == "store" )
        return true;

    CORE::CString type;
    Int32 maxLevel = 0;
    if ( !GetCodecType( codec, type, maxLevel ) )
    {
        reason = "\"" + codec + "\" is not a compression of a pack";
        return false;
    }
    const CORE::CString scope = ( GUCEF_NULL != rule && !rule->GetScope().IsNULLOrEmpty() )
        ? rule->GetScope().Lowercase()
        : configuration.GetDefaultScope().Lowercase();
    if ( scope.IsNULLOrEmpty() || "block" == scope )
    {
        settings.SetScope( PACKLIB::GUPPACK_SCOPE_BLOCK );
    }
    else
    if ( "stream" == scope )
    {
        settings.SetScope( PACKLIB::GUPPACK_SCOPE_STREAM );
        settings.SetAllowSolid( false );
    }
    else
    {
        reason = "\"" + scope + "\" is not a compression scope of a pack (use block or stream)";
        return false;
    }
    settings.SetCodecType( type );
    if ( level > maxLevel )
        level = maxLevel;
    if ( level > 0 )
        settings.SetCodecParamValue( "level", CORE::Int32ToString( level ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** "folder/name.ending.extension" for "folder/name.extension" */
static CORE::CString
MakeSiblingPath( const CORE::CString& path, const char* ending )
{GUCEF_TRACE;

    const CORE::CString extension = CORE::ExtractFileExtention( path );
    if ( extension.IsNULLOrEmpty() )
        return path + "." + ending;
    return path.CutChars( extension.Length() + 1, false ) + "." + ending + "." + extension;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GetVolumePath( const CORE::CString& indexPath, UInt32 volume )
{GUCEF_TRACE;

    return PACKLIB::CGupPackFileVolumeOpener( indexPath ).GetVolumePath( volume );
}

/*-------------------------------------------------------------------------*/

/** The volumes from 'first' on that are beside the index */
static void
FindVolumes( const CORE::CString& indexPath, UInt32 first, CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( UInt32 i=first; vfs.FileExists( GetVolumePath( indexPath, i ) ); ++i )
        paths.push_back( GetVolumePath( indexPath, i ) );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GetFolderPrefix( const CORE::CString& path )
{GUCEF_TRACE;

    return path.CutChars( CORE::ExtractFilename( path ).Length(), false );
}

/*-------------------------------------------------------------------------*/

/** What a mount has to demand of a pack of the configuration */
static void
Describe( const CPackBuildConfiguration& configuration, const CORE::CString& fileName, const CORE::CString& publicKey, CPackBuildMountDescription& description )
{GUCEF_TRACE;

    const CPackBuildSecurityConfiguration& security = configuration.GetSecurity();
    description.SetArchiveType( "guppack" );
    description.SetFileName( fileName );
    description.GetSettings().SetAttribute( CPackBuildMountDescription::SettingRequiredProfile, CORE::CString( PackProtectionToString( security.GetProtection() ) ) );
    description.GetSettings().SetAttribute( CPackBuildMountDescription::SettingPackId, configuration.GetPackId().Lowercase() );
    if ( !configuration.GetTitleId().IsNULLOrEmpty() )
        description.GetSettings().SetAttribute( CPackBuildMountDescription::SettingTitleId, configuration.GetTitleId().Lowercase() );
    description.GetSettings().SetAttribute( CPackBuildMountDescription::SettingMinimumGeneration, configuration.GetGeneration() );
    if ( security.GetProtection() >= PACKPROTECTION_SIGNED )
        description.GetSettings().SetAttribute( CPackBuildMountDescription::SettingTrustAnchors, publicKey + "@" + CORE::UInt32ToString( security.GetChannel() ) );
    if ( security.GetProtection() >= PACKPROTECTION_PROTECTED )
    {
        description.GetSettings().SetAttribute( CPackBuildMountDescription::SettingKeyProvider, security.GetContentKey() );
        description.SetContentKeyId( security.GetContentKeyId().Lowercase() );
        description.SetContentDomain( security.GetContentDomain().Lowercase() );
        description.SetContentKeyGeneration( security.GetContentKeyGeneration() );
    }
}

/*-------------------------------------------------------------------------*/

/** Adds a value to a setting that lists several, once */
static void
AddToList( CPackBuildMountDescription& description, const CORE::CString& setting, const CORE::CString& value )
{GUCEF_TRACE;

    const CORE::CString present = description.GetSettings().GetAttributeValue( setting ).AsString();
    const CORE::CString::StringVector values = present.ParseElements( ',', false );
    for ( size_t i=0; i<values.size(); ++i )
        if ( values[ i ] == value )
            return;
    description.GetSettings().SetAttribute( setting, present.IsNULLOrEmpty() ? value : present + "," + value );
}

/*-------------------------------------------------------------------------*/

/** The output that the build record of an overlay base describes: the member "output" of the record */
static bool
LoadBaseRecord( const CPackBuildOutputRequest& request, CPackBuildOutputResult& base, CPackBuildMountDescription& description, CORE::CString& basePath, CORE::CString& reason )
{GUCEF_TRACE;

    const CPackBuildConfiguration& configuration = *request.GetConfiguration();
    CORE::CDataNode record;
    const CORE::CDataNode* output = GUCEF_NULL;
    if ( CCanonicalJson::Load( configuration.GetOverlayBase(), record ) )
        output = record.FindChild( "output" );
    if ( GUCEF_NULL == output || !base.Deserialize( *output ) || base.GetFiles().empty() )
    {
        reason = "The build record \"" + configuration.GetOverlayBase() + "\" of the overlay base cannot be read or has no output";
        return false;
    }

    // a record holds names only: its output is beside it
    const CORE::CString recordFolder = GetFolderPrefix( configuration.GetOverlayBase() );
    for ( size_t f=0; f<base.GetFiles().size(); ++f )
        if ( GetFolderPrefix( base.GetFiles()[ f ] ).IsNULLOrEmpty() )
            base.GetFiles()[ f ] = recordFolder + base.GetFiles()[ f ];
    if ( GetFolderPrefix( base.GetMountDescriptionVfsPath() ).IsNULLOrEmpty() )
        base.SetMountDescriptionVfsPath( recordFolder + base.GetMountDescriptionVfsPath() );
    if ( base.GetRootDigest().IsNULLOrEmpty() )
    {
        reason = "The overlay base is not a signed pack";
        return false;
    }
    if ( !configuration.GetOverlayRootDigest().IsNULLOrEmpty() && configuration.GetOverlayRootDigest().Lowercase() != base.GetRootDigest().Lowercase() )
    {
        reason = "The overlay base has the root digest " + base.GetRootDigest() + " and the project expects " + configuration.GetOverlayRootDigest();
        return false;
    }
    if ( !description.Load( base.GetMountDescriptionVfsPath() ) )
    {
        reason = "The mount description \"" + base.GetMountDescriptionVfsPath() + "\" of the overlay base cannot be read";
        return false;
    }
    if ( GetFolderPrefix( base.GetFiles()[ 0 ] ) != GetFolderPrefix( request.GetOutputVfsPath() ) )
    {
        reason = "A pack has to be written beside its overlay base \"" + base.GetFiles()[ 0 ] + "\"";
        return false;
    }
    basePath = GetFolderPrefix( request.GetOutputVfsPath() ) + description.GetFileName();
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the root digest from the index of a pack that is known to be good; empty for a pack that is not signed */
static CORE::CString
ReadRootDigest( const CORE::CString& vfsPath, const CPackBuildMountDescription& description, PACKLIB::IGupPackKeyProvider* provider )
{GUCEF_TRACE;

    CORE::CString actualPath;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().GetActualFilePath( vfsPath, actualPath ) )
        return CORE::CString::Empty;
    PACKLIB::CGupPackTrustPolicy policy;
    const CORE::CString::StringVector anchors = description.GetSettings().GetAttributeValue( CPackBuildMountDescription::SettingTrustAnchors ).AsString().ParseElements( ',', false );
    for ( size_t i=0; i<anchors.size(); ++i )
    {
        UInt8 publicKey[ KeySize ];
        if ( ReadHex( anchors[ i ].SubstrToChar( '@', true ), publicKey, KeySize ) )
            policy.AddTrustAnchor( publicKey );
    }
    policy.SetKeyProvider( provider );
    PACKLIB::CGupPackLoader loader;
    loader.SetPolicy( policy );
    PACKLIB::TGupPackReaderPtr reader = loader.LoadReaderFromFile( actualPath );
    UInt8 digest[ 32 ];
    if ( reader.IsNULL() || !reader->GetIndex().GetRootDigest( digest ) )
        return CORE::CString::Empty;
    return CORE::ConvertBytesToLowerHexString( digest, 32 );
}

/*-------------------------------------------------------------------------*/

static UInt64
GetSizeOfFiles( const CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    UInt64 size = 0;
    for ( size_t i=0; i<paths.size(); ++i )
        size += VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( paths[ i ] );
    return size;
}

/*-------------------------------------------------------------------------*/

/** The provider of the content key of the request; without a key for an output that has none */
static bool
FillProvider( const CPackBuildOutputRequest& request, PACKLIB::CGupPackStaticKeyProvider& provider, CORE::CString& reason )
{GUCEF_TRACE;

    const CPackBuildSecurityConfiguration& security = request.GetConfiguration()->GetSecurity();
    if ( security.GetProtection() < PACKPROTECTION_PROTECTED )
        return true;
    UInt8 keyId[ IdSize ];
    UInt8 domain[ IdSize ];
    CORE::CSecureBuffer key;
    if ( !GetKey( request, MakeContentRequest( security ), key, reason ) )
        return false;
    if ( !ReadId( security.GetContentKeyId(), keyId ) || !ReadHex( security.GetContentDomain(), domain, IdSize ) )
    {
        reason = "The id or the domain of the content key is not a text of 32 hexadecimal digits";
        return false;
    }
    provider.AddKey( keyId, domain, security.GetContentKeyGeneration(), key.GetData() );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The protection of a pack; a signer of the key source is added by the caller */
static bool
FillSecurity( const CPackBuildOutputRequest& request, PACKLIB::CGupPackSecuritySettings& settings, CORE::CString& publicKeyText, CORE::CString& reason )
{GUCEF_TRACE;

    const CPackBuildSecurityConfiguration& security = request.GetConfiguration()->GetSecurity();
    settings.SetClaimedProfile( (UInt32) security.GetProtection() );
    settings.SetChannel( security.GetChannel() );
    if ( security.GetProtection() < PACKPROTECTION_SIGNED )
        return true;

    const CPackBuildKeyRequest keyRequest = MakeSigningRequest( security );
    UInt8 publicKey[ KeySize ];
    if ( !GetPublicKey( request, publicKey, reason ) )
        return false;
    publicKeyText = CORE::ConvertBytesToLowerHexString( publicKey, KeySize );
    settings.SetSign( true );
    if ( !request.GetKeySource()->CanSign( keyRequest ) )
    {
        CORE::CSecureBuffer seed;
        if ( !GetKey( request, keyRequest, seed, reason ) )
            return false;
        settings.SetSigningSeed( seed.GetData() );
    }
    if ( security.GetProtection() < PACKPROTECTION_PROTECTED )
        return true;

    UInt8 id[ IdSize ];
    CORE::CSecureBuffer key;
    if ( !GetKey( request, MakeContentRequest( security ), key, reason ) )
        return false;
    settings.SetEncryptBlocks( true );
    settings.SetContentKey( key.GetData() );
    settings.SetKeyGeneration( security.GetContentKeyGeneration() );
    if ( ReadId( security.GetContentKeyId(), id ) )
        settings.SetKeyId( id );
    if ( ReadHex( security.GetContentDomain(), id, IdSize ) )
        settings.SetContentDomainId( id );
    if ( PACKPROTECTION_PROTECTED_HIDDEN == security.GetProtection() )
    {
        // a holder of the key can list the files, which a mount in a folder tree needs
        settings.SetProtectSections( true );
        settings.SetHiddenNames( true );
        settings.SetListable( true );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Writes the pack and its volumes under a temporary name. Every access to the files is closed on return. */
static bool
WritePack( const CPackBuildOutputRequest& request, PACKLIB::CGupPackBuilderSettings& settings, const TPackBuildStagedFileVector& files, const CORE::CString::StringVector& removed, const CORE::CString& vfsPath, CORE::CString& rootDigest, UInt32& volumeCount, bool& cancelled, CORE::CString& reason )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CPackBuildConfiguration& configuration = *request.GetConfiguration();
    VFS::TBasicVfsResourcePtr output = vfs.GetFile( vfsPath, "wb", true );
    CORE::CString actualPath;
    if ( output.IsNULL() || !vfs.GetActualFilePath( vfsPath, actualPath ) )
    {
        reason = "The file \"" + vfsPath + "\" cannot be created";
        return false;
    }

    const CPackBuildKeyRequest signingRequest = MakeSigningRequest( configuration.GetSecurity() );
    CKeySourceSigner* signer = GUCEF_NULL;
    if ( settings.GetSecurity().GetSign() && request.GetKeySource()->CanSign( signingRequest ) )
        signer = GUCEF_NEW CKeySourceSigner( *request.GetKeySource(), signingRequest );
    settings.GetSecurity().SetSigner( signer );
    PACKLIB::CGupPackFileVolumeSink volumes( actualPath );
    if ( configuration.GetMaxVolumeSize() > 0 )
    {
        settings.SetVolumeSink( &volumes );
        settings.SetMaxVolumeSize( configuration.GetMaxVolumeSize() );
    }

    bool success = true;
    {
        PACKLIB::CGupPackBuilder builder( *output->GetAccess(), settings );
        for ( size_t i=0; i<files.size() && success; ++i )
        {
            if ( GUCEF_NULL != request.GetObserver() )
            {
                if ( request.GetObserver()->IsCancelRequested() )
                {
                    reason = "The output was cancelled";
                    cancelled = true;
                    success = false;
                    break;
                }
                request.GetObserver()->OnProgress( (UInt32) i, (UInt32) files.size(), "write " + files[ i ].GetPackPath() );
            }
            PACKLIB::CGupPackEntrySettings entry;
            success = MakeEntrySettings( configuration, files[ i ], entry, reason );
            if ( !success )
                break;
            VFS::TBasicVfsResourcePtr source = vfs.GetFile( files[ i ].GetVfsPath() );
            if ( source.IsNULL() )
            {
                reason = "The staged file \"" + files[ i ].GetVfsPath() + "\" cannot be read";
                success = false;
                break;
            }
            success = builder.AddEntry( files[ i ].GetPackPath(), *source->GetAccess(), entry );
            if ( !success )
                reason = "The entry \"" + files[ i ].GetPackPath() + "\" cannot be written: " + ( builder.GetError().IsNULLOrEmpty() ? builder.GetRefusal() : builder.GetError() );
        }
        for ( size_t i=0; i<removed.size() && success; ++i )
        {
            success = builder.AddTombstone( removed[ i ] );
            if ( !success )
                reason = "The removal of \"" + removed[ i ] + "\" cannot be written: " + ( builder.GetError().IsNULLOrEmpty() ? builder.GetRefusal() : builder.GetError() );
        }
        if ( success && !builder.Finish() )
        {
            reason = "The pack cannot be finished: " + builder.GetError();
            if ( GUCEF_NULL != signer && !signer->GetReason().IsNULLOrEmpty() )
                reason += ". " + signer->GetReason();
            success = false;
        }
        UInt8 digest[ 32 ];
        if ( success && builder.GetRootDigest( digest ) )
            rootDigest = CORE::ConvertBytesToLowerHexString( digest, 32 );
    }
    settings.GetSecurity().Wipe();
    settings.GetSecurity().SetSigner( GUCEF_NULL );
    settings.SetVolumeSink( GUCEF_NULL );
    GUCEF_DELETE signer;
    CORE::CString::StringVector volumePaths;
    FindVolumes( vfsPath, 0, volumePaths );
    volumeCount = (UInt32) volumePaths.size();
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildGupPackOutput::CPackBuildGupPackOutput( void )
    : CIPackBuildOutput()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildGupPackOutput::~CPackBuildGupPackOutput()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildGupPackOutput::GetName( void ) const
{GUCEF_TRACE;

    return "guppack";
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildGupPackOutput::CheckKeys( const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const size_t problemsBefore = problems.size();
    if ( GUCEF_NULL == request.GetConfiguration() )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "A pack needs a configuration" );
        return false;
    }
    const CPackBuildConfiguration& configuration = *request.GetConfiguration();
    const CPackBuildSecurityConfiguration& security = configuration.GetSecurity();
    UInt8 id[ IdSize ];
    if ( !ReadId( configuration.GetPackId(), id ) )
        AddError( problems, CPackProjectProblem::CodeOutput, "The pack \"" + configuration.GetPackName() + "\" has no id of 32 hexadecimal digits" );
    if ( !configuration.GetTitleId().IsNULLOrEmpty() && !ReadHex( configuration.GetTitleId(), id, IdSize ) )
        AddError( problems, CPackProjectProblem::CodeOutput, "The title id is not a text of 32 hexadecimal digits" );
    if ( configuration.GetBlockSizeLog2() < 14 || configuration.GetBlockSizeLog2() > 20 )
        AddError( problems, CPackProjectProblem::CodeOutput, "The block size of a pack is from 2^14 to 2^20 bytes" );
    if ( 0 != configuration.GetAlignment() && ( configuration.GetAlignment() < 512 || configuration.GetAlignment() > 2097152 || 0 != ( configuration.GetAlignment() & ( configuration.GetAlignment() - 1 ) ) ) )
        AddError( problems, CPackProjectProblem::CodeOutput, "The alignment of a pack is a power of two from 512 to 2097152 bytes" );

    // the plugin that mounts the pack and the codecs that write it
    VFS::CVFS::TAbstractArchiveFactory::TKeySet archiveTypes;
    VFS::CVfsGlobal::Instance()->GetVfs().GetListOfSupportedArchiveTypes( archiveTypes );
    if ( archiveTypes.find( "guppack" ) == archiveTypes.end() )
        AddError( problems, CPackProjectProblem::CodeCodecMissing, "The archive type \"guppack\", with which a pack is checked, is not registered" );
    CORE::CString::StringSet codecs;
    codecs.insert( configuration.GetDefaultCodec() );
    for ( size_t i=0; i<configuration.GetCompressionRules().size(); ++i )
        codecs.insert( configuration.GetCompressionRules()[ i ].GetCodec() );
    if ( GUCEF_NULL != request.GetContent() )
        for ( size_t i=0; i<request.GetContent()->GetFiles().size(); ++i )
            codecs.insert( request.GetContent()->GetFiles()[ i ].GetCodec() );
    for ( CORE::CString::StringSet::const_iterator i=codecs.begin(); i!=codecs.end(); ++i )
    {
        CORE::CString type;
        Int32 maxLevel = 0;
        if ( (*i).IsNULLOrEmpty() || (*i) == "store" || (*i) == "passthrough" )
            continue;
        if ( !GetCodecType( (*i), type, maxLevel ) )
            AddError( problems, CPackProjectProblem::CodeSchema, "\"" + (*i) + "\" is not a compression of a pack" );
        else
        if ( CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CORE::CoreCodecTypes::CompressionCodec, type ).IsNULL() )
            AddError( problems, CPackProjectProblem::CodeCodecMissing, "The compression codec \"" + type + "\" is not registered" );
    }

    CORE::CString reason;
    if ( security.GetProtection() >= PACKPROTECTION_SIGNED )
    {
        UInt8 publicKey[ KeySize ];
        if ( !GetPublicKey( request, publicKey, reason ) )
            AddError( problems, CPackProjectProblem::CodeKey, reason );
    }
    if ( security.GetProtection() >= PACKPROTECTION_PROTECTED )
    {
        PACKLIB::CGupPackStaticKeyProvider provider;
        if ( !FillProvider( request, provider, reason ) )
            AddError( problems, CPackProjectProblem::CodeKey, reason );
        UInt8 anyKey[ KeySize ];
        memset( anyKey, 1, KeySize );
        PACKLIB::CGupPackCipher cipher;
        if ( !cipher.Init( anyKey ) )
            AddError( problems, CPackProjectProblem::CodeCodecMissing, CORE::CString( "The cipher \"" ) + PACKLIB::CGupPackCrypto::CipherTypeName() + "\" is not registered" );
    }
    if ( !configuration.GetOverlayBase().IsNULLOrEmpty() && security.GetProtection() < PACKPROTECTION_SIGNED )
        AddError( problems, CPackProjectProblem::CodeOutput, "A pack with an overlay base has to be signed" );
    return problems.size() == problemsBefore;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildGupPackOutput::Write( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result )
{GUCEF_TRACE;

    result = CPackBuildOutputResult();
    result.SetKind( GetName() );
    if ( !CheckRequest( request, result.GetProblems() ) || !CheckKeys( request, result.GetProblems() ) )
        return false;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CPackBuildConfiguration& configuration = *request.GetConfiguration();
    const CPackBuildSecurityConfiguration& security = configuration.GetSecurity();
    const bool isOverlay = !configuration.GetOverlayBase().IsNULLOrEmpty();
    const CORE::CString temporary = MakeSiblingPath( request.GetOutputVfsPath(), "building" );
    const CORE::CString failed = MakeSiblingPath( request.GetOutputVfsPath(), "failed" );
    const CORE::CString descriptionPath = GetMountDescriptionPath( request.GetOutputVfsPath() );
    const CORE::CString temporaryDescription = GetMountDescriptionPath( temporary );

    CORE::CString::StringVector stale;
    FindVolumes( temporary, 0, stale );
    stale.push_back( temporary );
    stale.push_back( temporaryDescription );
    for ( size_t i=0; i<stale.size(); ++i )
    {
        if ( Remove( stale[ i ] ) )
            continue;
        AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The file \"" + stale[ i ] + "\" of an earlier build cannot be removed", stale[ i ] );
        return false;
    }

    // what goes into the pack: everything, or the difference to the base
    CPackBuildOutputResult base;
    CPackBuildMountDescription description;
    CORE::CString basePath;
    CORE::CString reason;
    TPackBuildStagedFileVector files;
    CORE::CString::StringVector removed;
    if ( isOverlay )
    {
        if ( !LoadBaseRecord( request, base, description, basePath, reason ) )
        {
            AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, reason, configuration.GetOverlayBase() );
            return false;
        }
        if ( !CompareWithBase( description, basePath, request, files, removed, result.GetProblems() ) )
            return false;
    }
    else
        files = request.GetContent()->GetFiles();

    // the settings and the keys
    PACKLIB::CGupPackBuilderSettings settings;
    UInt8 id[ IdSize ];
    UInt8 digest[ 32 ];
    CORE::CString publicKeyText;
    settings.SetPackName( configuration.GetPackName() );
    settings.SetCreatorTool( configuration.GetCreator() );
    ReadHex( configuration.GetPackId(), id, IdSize );
    settings.SetPackId( id );
    if ( !configuration.GetTitleId().IsNULLOrEmpty() && ReadHex( configuration.GetTitleId(), id, IdSize ) )
        settings.SetTitleId( id );
    settings.SetGeneration( configuration.GetGeneration() );
    settings.SetBlockSizeLog2( configuration.GetBlockSizeLog2() );
    for ( UInt32 log2=9; log2<=21; ++log2 )
        if ( ( (UInt32) 1 << log2 ) == configuration.GetAlignment() )
            settings.SetAlignmentLog2( log2 );
    settings.SetUseWorkers( 1 != request.GetMaxThreads() );
    settings.SetChunkingMode( configuration.UsesContentDefinedChunks() ? PACKLIB::GUPPACK_CHUNKING_CONTENT_DEFINED : PACKLIB::GUPPACK_CHUNKING_FIXED );
    bool useSolid = configuration.UsesSolidSmallEntries();
    for ( size_t i=0; i<configuration.GetCompressionRules().size() && !useSolid; ++i )
        useSolid = configuration.GetCompressionRules()[ i ].IsSolid();
    settings.SetUseSolidBlocks( useSolid );
    if ( isOverlay )
    {
        if ( !ReadId( base.GetPackId(), id ) || !ReadHex( base.GetRootDigest(), digest, 32 ) )
        {
            AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The build record of the overlay base has no pack id or root digest that can be read", configuration.GetOverlayBase() );
            return false;
        }
        settings.SetOverlay( true );
        settings.SetBasePackId( id );
        settings.SetBaseRootDigest( digest );
    }

    if ( !FillSecurity( request, settings.GetSecurity(), publicKeyText, reason ) )
    {
        AddError( result.GetProblems(), CPackProjectProblem::CodeKey, reason );
        return false;
    }

    UInt32 volumeCount = 0;
    bool cancelled = false;
    const bool finished = WritePack( request, settings, files, removed, temporary, result.GetRootDigest(), volumeCount, cancelled, reason );
    bool success = finished;
    if ( !success )
        AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, reason, request.GetOutputVfsPath() );

    // the description is checked as it is written, with the temporary name of this pack in it
    if ( success )
    {
        if ( isOverlay )
        {
            AddToList( description, CPackBuildMountDescription::SettingPackId, configuration.GetPackId().Lowercase() );
            AddToList( description, CPackBuildMountDescription::SettingTrustAnchors, publicKeyText + "@" + CORE::UInt32ToString( security.GetChannel() ) );
            CPackBuildMountDescription temporaryMount( description );
            AddToList( temporaryMount, CPackBuildMountDescription::SettingPatches, CORE::ExtractFilename( temporary ) );
            AddToList( description, CPackBuildMountDescription::SettingPatches, CORE::ExtractFilename( request.GetOutputVfsPath() ) );
            success = CompareWithKeys( temporaryMount, basePath, request, result.GetProblems() );
        }
        else
        {
            Describe( configuration, CORE::ExtractFilename( request.GetOutputVfsPath() ), publicKeyText, description );
            success = CompareWithKeys( description, temporary, request, result.GetProblems() );
        }
        if ( success && !description.Store( temporaryDescription ) )
        {
            AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The mount description cannot be written", descriptionPath );
            success = false;
        }
        cancelled = GUCEF_NULL != request.GetObserver() && request.GetObserver()->IsCancelRequested();
    }

    CORE::CString::StringVector from;
    CORE::CString::StringVector to;
    if ( success && !cancelled )
    {
        for ( UInt32 i=0; i<volumeCount; ++i )
        {
            from.push_back( GetVolumePath( temporary, i ) );
            to.push_back( GetVolumePath( request.GetOutputVfsPath(), i ) );
        }
        from.push_back( temporary );
        to.push_back( request.GetOutputVfsPath() );
        const CORE::CString::StringVector packFiles = to;
        from.push_back( temporaryDescription );
        to.push_back( descriptionPath );
        CORE::CString::StringVector surplus;
        FindVolumes( request.GetOutputVfsPath(), volumeCount, surplus );
        if ( Replace( from, to, surplus, reason ) )
        {
            // the index is the file that a mount names
            result.GetFiles().push_back( request.GetOutputVfsPath() );
            result.GetFiles().insert( result.GetFiles().end(), packFiles.begin(), packFiles.end() - 1 );
            result.SetMountDescriptionVfsPath( descriptionPath );
            result.SetPackId( configuration.GetPackId().Lowercase() );
            result.SetEntryCount( (UInt32) request.GetContent()->GetFiles().size() );
            result.SetContentSize( request.GetContent()->GetTotalSize() );
            result.SetPackedSize( GetSizeOfFiles( result.GetFiles() ) );
            result.SetIsSuccess( true );
            return true;
        }
        AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The output cannot be put in its place: " + reason, request.GetOutputVfsPath() );
    }
    else
    if ( success )
        AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The output was cancelled", request.GetOutputVfsPath() );

    // a pack that was finished is kept for study, anything else goes
    CORE::CString::StringVector volumes;
    FindVolumes( temporary, 0, volumes );
    Remove( temporaryDescription );
    const bool keep = finished && !cancelled;
    CORE::CString::StringVector failedVolumes;
    FindVolumes( failed, 0, failedVolumes );
    failedVolumes.push_back( failed );
    for ( size_t i=0; i<failedVolumes.size(); ++i )
        Remove( failedVolumes[ i ] );
    for ( size_t i=0; i<volumes.size(); ++i )
    {
        if ( !keep || !vfs.MoveFile( volumes[ i ], GetVolumePath( failed, (UInt32) i ), true ) )
            Remove( volumes[ i ] );
    }
    if ( !keep || !vfs.MoveFile( temporary, failed, true ) )
        Remove( temporary );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildGupPackOutput::Verify( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result )
{GUCEF_TRACE;

    result = CPackBuildOutputResult();
    result.SetKind( GetName() );
    if ( !CheckRequest( request, result.GetProblems() ) )
        return false;
    const CORE::CString descriptionPath = GetMountDescriptionPath( request.GetOutputVfsPath() );
    CPackBuildMountDescription description;
    if ( !description.Load( descriptionPath ) )
    {
        AddError( result.GetProblems(), CPackProjectProblem::CodeOutput, "The mount description \"" + descriptionPath + "\" cannot be read", descriptionPath );
        return false;
    }
    // the file that is mounted is the base when the output is a patch pack
    if ( !CompareWithKeys( description, GetFolderPrefix( request.GetOutputVfsPath() ) + description.GetFileName(), request, result.GetProblems() ) )
        return false;

    PACKLIB::CGupPackStaticKeyProvider provider;
    CORE::CString reason;
    if ( FillProvider( request, provider, reason ) )
        result.SetRootDigest( ReadRootDigest( request.GetOutputVfsPath(), description, &provider ) );
    result.GetFiles().push_back( request.GetOutputVfsPath() );
    FindVolumes( request.GetOutputVfsPath(), 0, result.GetFiles() );
    result.SetMountDescriptionVfsPath( descriptionPath );
    result.SetPackId( request.GetConfiguration()->GetPackId().Lowercase() );
    result.SetEntryCount( (UInt32) request.GetContent()->GetFiles().size() );
    result.SetContentSize( request.GetContent()->GetTotalSize() );
    result.SetPackedSize( GetSizeOfFiles( result.GetFiles() ) );
    result.SetIsSuccess( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildGupPackOutput::MakePublicKey( const CORE::CSecureBuffer& seed, CORE::CString& publicKey )
{GUCEF_TRACE;

    UInt8 key[ KeySize ];
    if ( KeySize != seed.GetSize() || !PACKLIB::CGupPackCrypto::SignaturePublicKey( seed.GetData(), key ) )
        return false;
    publicKey = CORE::ConvertBytesToLowerHexString( key, KeySize );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildGupPackOutput::CompareWithKeys( const CPackBuildMountDescription& description, const CORE::CString& vfsPath, const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    PACKLIB::CGupPackStaticKeyProvider provider;
    CPackBuildMountDescription checked( description );
    if ( !checked.GetSettings().GetAttributeValue( CPackBuildMountDescription::SettingKeyProvider ).AsString().IsNULLOrEmpty() )
    {
        CORE::CString reason;
        if ( !FillProvider( request, provider, reason ) )
        {
            AddError( problems, CPackProjectProblem::CodeKey, reason );
            return false;
        }
        const CORE::CString name = "gucef-pack-output-" + CORE::UInt32ToString( ++g_providerNumber );
        checked.GetSettings().SetAttribute( CPackBuildMountDescription::SettingKeyProvider, name );
        PACKLIB::CGupPackKeyProviderRegistry::Instance().Register( name, &provider );
        const bool success = CompareMounted( checked, vfsPath, request, problems );
        PACKLIB::CGupPackKeyProviderRegistry::Instance().Unregister( name, &provider );
        return success;
    }
    return CompareMounted( checked, vfsPath, request, problems );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildGupPackOutput::CompareWithBase( const CPackBuildMountDescription& baseDescription, const CORE::CString& baseVfsPath, const CPackBuildOutputRequest& request, TPackBuildStagedFileVector& changed, CORE::CString::StringVector& removed, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    PACKLIB::CGupPackStaticKeyProvider provider;
    CPackBuildMountDescription description( baseDescription );
    CORE::CString reason;
    if ( !FillProvider( request, provider, reason ) )
    {
        AddError( problems, CPackProjectProblem::CodeKey, reason );
        return false;
    }
    const CORE::CString name = "gucef-pack-output-" + CORE::UInt32ToString( ++g_providerNumber );
    if ( !description.GetSettings().GetAttributeValue( CPackBuildMountDescription::SettingKeyProvider ).AsString().IsNULLOrEmpty() )
        description.GetSettings().SetAttribute( CPackBuildMountDescription::SettingKeyProvider, name );
    PACKLIB::CGupPackKeyProviderRegistry::Instance().Register( name, &provider );

    CORE::CString mountPath;
    const bool mounted = Mount( description, baseVfsPath, mountPath, reason );
    if ( mounted )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const TPackBuildStagedFileVector& files = request.GetContent()->GetFiles();
        for ( size_t i=0; i<files.size(); ++i )
        {
            const CORE::CString inBase = mountPath + "/" + files[ i ].GetPackPath();
            if ( !vfs.FileExists( inBase ) || vfs.GetFileSize( inBase ) != files[ i ].GetSize() || CContentHash::HashFile( inBase ) != files[ i ].GetSha256() )
                changed.push_back( files[ i ] );
        }
        CORE::CString::StringVector baseFiles;
        GetMountedFiles( mountPath, baseFiles );
        for ( size_t i=0; i<baseFiles.size(); ++i )
            if ( GUCEF_NULL == request.GetContent()->Find( baseFiles[ i ] ) )
                removed.push_back( baseFiles[ i ] );
        std::sort( removed.begin(), removed.end() );
        Unmount( mountPath );
    }
    PACKLIB::CGupPackKeyProviderRegistry::Instance().Unregister( name, &provider );
    if ( !mounted )
    {
        AddError( problems, CPackProjectProblem::CodeOutput, "The overlay base \"" + baseVfsPath + "\" cannot be mounted: " + reason, baseVfsPath );
        return false;
    }
    if ( !changed.empty() || !removed.empty() )
        return true;
    AddError( problems, CPackProjectProblem::CodeOutput, "The content is that of the overlay base \"" + baseVfsPath + "\": there is nothing to write", baseVfsPath );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
