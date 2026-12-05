/*
 *  GucefArchiver: GUCEF tool that lists, extracts and creates archives, and makes and inspects delta packs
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

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_GUPPACK_H
#include "gucefGUPPACK.h"
#define GUCEF_GUPPACK_H
#endif /* GUCEF_GUPPACK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#include "gucefGUPPACK_CGupPackDeltaGenerator.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H
#include "gucefGUPPACK_CGupPackNativeRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#include "gucefGUPPACK_CGupPackSingleFileSink.h"
#define GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKSINGLEFILESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#include "gucefGUPPACK_CGupPackStaticKeyProvider.h"
#define GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKSTATICKEYPROVIDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#include "gucefGUPPACK_CGupPackCrypto.h"
#define GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#include "gucefGUPPACK_CGupPackDeltaApplier.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H
#include "gucefGUPPACK_CGupPackCompactor.h"
#define GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H
#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATERUN_H
#include "gucefGUPPACK_CGupPackUpdateRun.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATERUN_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATERUN_H ? */

#ifndef GUCEFARCHIVER_CVFSROOTSOURCE_H
#include "GucefArchiver_CVfsRootSource.h"
#define GUCEFARCHIVER_CVFSROOTSOURCE_H
#endif /* GUCEFARCHIVER_CVFSROOTSOURCE_H ? */

#include "GucefArchiver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Param( const CORE::CValueList& params, const char* name )
{
    return params.GetValueAlways( name ).AsString().Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

static bool
ParseHex( const CORE::CString& text, GUPPACK::UInt8* bytes, GUPPACK::UInt32 count )
{
    if ( CORE::CString( text ).Trim( true ).Trim( false ).Length() != count * 2 )
        return false;
    const char* p = text.C_String();
    for ( GUPPACK::UInt32 i = 0; i < count; ++i )
    {
        GUPPACK::UInt32 value = 0;
        for ( int n = 0; n < 2; ++n )
        {
            const char c = p[ i * 2 + n ];
            GUPPACK::UInt32 digit = 0;
            if ( c >= '0' && c <= '9' )
                digit = (GUPPACK::UInt32) ( c - '0' );
            else if ( c >= 'a' && c <= 'f' )
                digit = (GUPPACK::UInt32) ( c - 'a' + 10 );
            else if ( c >= 'A' && c <= 'F' )
                digit = (GUPPACK::UInt32) ( c - 'A' + 10 );
            else
                return false;
            value = ( value << 4 ) | digit;
        }
        bytes[ i ] = (GUPPACK::UInt8) value;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** a key from a file: its hexadecimal text, or the raw bytes themselves; the file is the way secrets are given, not the command line */
static bool
ReadKeyFile( const CORE::CString& path, GUPPACK::UInt8* key32 )
{
    CORE::CFileAccess file( path, "rb" );
    if ( !file.Opened() )
        return false;
    CORE::CDynamicBuffer bytes( true );
    if ( bytes.Append( file ) != file.GetSize() )
        return false;
    if ( bytes.GetDataSize() == 32 )
    {
        memcpy( key32, bytes.GetConstBufferPtr(), 32 );
        return true;
    }
    // the text of a key file may have a line end after the digits: white space is not part of the key
    CORE::CString text;
    const char* chars = static_cast< const char* >( bytes.GetConstBufferPtr() );
    for ( GUPPACK::UInt32 i = 0; i < bytes.GetDataSize(); ++i )
        if ( (unsigned char) chars[ i ] > ' ' )
            text += CORE::CString( chars + i, 1 );
    return ParseHex( text, key32, 32 );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
HexText( const GUPPACK::UInt8* bytes, GUPPACK::UInt32 count )
{
    static const char digits[] = "0123456789abcdef";
    CORE::CString text;
    for ( GUPPACK::UInt32 i = 0; i < count; ++i )
    {
        text += CORE::CString( digits + ( bytes[ i ] >> 4 ), 1 );
        text += CORE::CString( digits + ( bytes[ i ] & 15 ), 1 );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

/** the keys, the trust and the identity that the options of a command give */
struct SDeltaOptions
{
    GUPPACK::CGupPackTrustPolicy policy;
    GUPPACK::CGupPackStaticKeyProvider provider;
    GUPPACK::UInt8 seed[ 32 ];
    GUPPACK::UInt8 contentKey[ 32 ];
    GUPPACK::UInt8 keyId[ 16 ];
    GUPPACK::UInt8 domainId[ 16 ];
    GUPPACK::UInt32 keyGeneration;
    bool haveSeed;
    bool haveContentKey;
    bool haveKeyId;

    SDeltaOptions( void ) : keyGeneration( 1 ), haveSeed( false ), haveContentKey( false ), haveKeyId( false )
    {
        memset( seed, 0, sizeof( seed ) );
        memset( contentKey, 0, sizeof( contentKey ) );
        memset( keyId, 0, sizeof( keyId ) );
        memset( domainId, 0, sizeof( domainId ) );
    }

    ~SDeltaOptions()
    {
        CORE::SecureWipe( seed, sizeof( seed ) );
        CORE::SecureWipe( contentKey, sizeof( contentKey ) );
    }

    bool Parse( const CORE::CValueList& params, CORE::CString& error )
    {
        const CORE::CString signingKeyFile = Param( params, "signingKeyFile" );
        if ( !signingKeyFile.IsNULLOrEmpty() )
        {
            if ( !ReadKeyFile( signingKeyFile, seed ) )
            {
                error = "The signing key file cannot be read, it holds 64 hexadecimal digits or 32 bytes: " + signingKeyFile;
                return false;
            }
            haveSeed = true;
        }
        const CORE::CString contentKeyFile = Param( params, "contentKeyFile" );
        if ( !contentKeyFile.IsNULLOrEmpty() )
        {
            if ( !ReadKeyFile( contentKeyFile, contentKey ) )
            {
                error = "The content key file cannot be read, it holds 64 hexadecimal digits or 32 bytes: " + contentKeyFile;
                return false;
            }
            haveContentKey = true;
        }
        const CORE::CString keyIdText = Param( params, "keyId" );
        if ( !keyIdText.IsNULLOrEmpty() )
        {
            if ( !ParseHex( keyIdText, keyId, 16 ) )
            {
                error = "keyId is 32 hexadecimal digits";
                return false;
            }
            haveKeyId = true;
        }
        const CORE::CString domainText = Param( params, "contentDomain" );
        if ( !domainText.IsNULLOrEmpty() && !ParseHex( domainText, domainId, 16 ) )
        {
            error = "contentDomain is 32 hexadecimal digits";
            return false;
        }
        keyGeneration = params.GetValueAlways( "keyGeneration", 1 ).AsUInt32( 1 );

        // what the application trusts: the keys of the signatures and the profile; the key provider has the content key
        policy.SetRequiredProfile( params.GetValueAlways( "requireProfile", 0 ).AsUInt32( 0 ) );
        const CORE::CString trustKey = Param( params, "trustKey" );
        if ( !trustKey.IsNULLOrEmpty() )
        {
            GUPPACK::UInt8 publicKey[ 32 ];
            if ( !ParseHex( trustKey, publicKey, 32 ) )
            {
                error = "trustKey is the public key of a signature: 64 hexadecimal digits";
                return false;
            }
            policy.AddTrustAnchor( publicKey, params.GetValueAlways( "trustChannel", (GUPPACK::UInt32) GUPPACK::CGupPackTrustPolicy::AnyChannel ).AsUInt32( GUPPACK::CGupPackTrustPolicy::AnyChannel ) );
        }
        else if ( haveSeed )
        {
            // a key that signs is also trusted by the tool that holds it: the packs that it made are the ones that it reads
            GUPPACK::UInt8 publicKey[ 32 ];
            if ( GUPPACK::CGupPackCrypto::SignaturePublicKey( seed, publicKey ) )
                policy.AddTrustAnchor( publicKey, GUPPACK::CGupPackTrustPolicy::AnyChannel );
        }
        policy.SetAcceptUnverified( params.GetValueAlways( "acceptUnverified", false ).AsBool() );
        if ( haveContentKey && haveKeyId )
        {
            provider.AddKey( keyId, domainId, keyGeneration, contentKey );
            policy.SetKeyProvider( &provider );
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** the root that a path names: a directory, a guppack file, or an archive of another type that the VFS mounts. The pieces that the root needs are kept for as long as the holder lives */
class CRootHolder
{
    public:

    CRootHolder( void ) : m_source( GUCEF_NULL ), m_pack(), m_vfsRoot(), m_mounted() {}

    ~CRootHolder()
    {
        delete m_source;
        if ( !m_mounted.IsNULLOrEmpty() )
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_mounted );
    }

    GUPPACK::IGupPackRootSource* Get( void ) const { return m_source; }

    bool Open( const CORE::CString& path, const CORE::CString& alias, SDeltaOptions& options, CORE::CString& error )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        if ( CORE::DirExists( path ) )
        {
            m_source = GUCEF_NEW GUPPACK::CGupPackNativeRootSource( path );
            return true;
        }
        if ( !CORE::FileExists( path ) )
        {
            error = "The root does not exist: " + path;
            return false;
        }

        const CORE::CString extension = CORE::ExtractFileExtention( path ).Lowercase();
        if ( extension == "guppack" )
        {
            CORE::IOAccessPtr access = GUPPACK::CGupPackNativeFileAccess::Make()->OpenForRead( path );
            if ( access.IsNULL() )
            {
                error = "The pack cannot be opened: " + path;
                return false;
            }
            m_pack = GUPPACK::TGupPackReaderPtr( GUCEF_NEW GUPPACK::CGupPackReader() );
            GUPPACK::CGupPackFileVolumeOpener* opener = GUCEF_NEW GUPPACK::CGupPackFileVolumeOpener( path );
            if ( !m_pack->Load( access, GUPPACK::SGupPackLimits(), &options.policy, GUPPACK::TGupPackVolumeOpenerPtr( opener ) ) )
            {
                error = "The pack is not accepted: " + path + ": " + m_pack->GetErrorMessage();
                return false;
            }
            m_source = GUCEF_NEW GUPPACK::CGupPackPackRootSource( m_pack, "pack " + path );
            return true;
        }

        // another kind of archive: mounted through the VFS, with the plugin that has the type
        const CORE::CString dirAlias = alias + "dir";
        vfs.AddRoot( CORE::StripFilename( path ).IsNULLOrEmpty() ? CORE::RelativePath( "$CURWORKDIR$" ) : CORE::StripFilename( path ), alias + "Dir", false, false, dirAlias );
        const CORE::CString vfsFile = CORE::CombinePath( dirAlias, CORE::ExtractFilename( path ) );
        if ( !vfs.MountArchive( alias, vfsFile, extension, alias, false, false ) )
        {
            error = "The archive cannot be mounted as type \"" + extension + "\": " + vfs.GetLastMountFailureReason();
            return false;
        }
        m_mounted = alias;
        m_source = GUCEF_NEW CGucefArchiverVfsRootSource( vfs, alias, "archive " + path );
        return true;
    }

    private:

    GUPPACK::IGupPackRootSource* m_source;
    GUPPACK::TGupPackReaderPtr m_pack;
    CORE::CString m_vfsRoot;
    CORE::CString m_mounted;
};

/*-------------------------------------------------------------------------*/

void
GucefArchiver::Say( const CORE::CString& text )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_console || GUCEF_NULL == m_console->GetLogger() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, text );
        return;
    }
    // one message: the lines of a text then stay together and in order
    m_console->GetLogger()->SetFormatAsConsoleUI( true );
    GUCEF_CONSOLE_LOG( CORE::LOGLEVEL_NORMAL, text );
    m_console->GetLogger()->SetFormatAsConsoleUI( false );
}

/*-------------------------------------------------------------------------*/

void
GucefArchiver::PrintHelp( void )
{GUCEF_TRACE;

    Say( "GucefArchiver: lists, extracts and creates archives, makes, applies and inspects delta packs, and compacts packs and their layers\n"
         "\n"
         "  list or extract:  archive=<file> [archiveType=<type>] [list=true] [extract=true] [outputDir=<dir>] [overwrite=true]\n"
         "  create:           create=<archive file> input=<directory> [archiveType=<type>] [compression=none|deflate|<family/type>]\n"
         "                    [compressionLevel=<n>] [scope=block|stream]\n"
         "  delta:            delta=<output.guppackdelta> base=<root> result=<root> [options]\n"
         "                    a root is a directory, a .guppack file or an archive that the VFS has a plugin for; the delta pack holds what\n"
         "                    changes from the base to the result, for files the blocks that the base does not have\n"
         "    identity:       packId=<32 hex> titleId=<32 hex> packName=<text> baseGeneration=<n> resultGeneration=<n>   (for roots that are not packs)\n"
         "    blocks:         chunking=fixed|cdc blockSizeLog2=<14..20> cdcMin=<bytes> cdcMax=<bytes> compression=deflate|<family/type>\n"
         "                    compressionLevel=<n> scope=block|stream   (for content that is not a pack; a base pack gives its own)\n"
         "    protection:     signingKeyFile=<file> channel=<n> profile=<0..4> protect=true  contentKeyFile=<file> keyId=<32 hex>\n"
         "                    contentDomain=<32 hex> keyGeneration=<n> encrypt=true\n"
         "    trust (packs):  trustKey=<64 hex public key> trustChannel=<n> requireProfile=<0..4> acceptUnverified=true\n"
         "    other:          embedResultIndex=true|false compareModificationTimes=true useWorkers=true|false\n"
         "  inspect:          inspect=<pack or .guppackdelta> [trustKey=..] [contentKeyFile=.. keyId=..] [entries=true|false] [acceptUnverified=true]\n"
         "                    prints the header, the binding to the base and the result, the statistics and the entries; no key material\n"
         "  apply:            apply=<delta.guppackdelta> target=<pack file or directory> [out=<path>] trustKey=<64 hex> [requireProfile=<0..4>]\n"
         "                    the block level update: checks that the target is what the delta applies to before it writes anything, makes the\n"
         "                    new version beside it, verifies it (against the signed index of the result for a pack, against the content catalog\n"
         "                    digest for a directory), switches with a journal and removes the work files. A cut update is recovered first.\n"
         "                    A delta that makes a pack needs a pack as target; one that makes a directory takes a directory (in place, or\n"
         "                    out=<new directory>) or a pack (out=<new directory> is then needed). out=<path> leaves the target as it is\n"
         "                    contentKeyFile=<file> keyId=<32 hex> only for a directory that is made from a delta with sealed blocks\n"
         "  compact:          compact=<output pack> base=<pack> layers=<delta,delta,...> [mode=auto|reassemble|rebuild] [trustKey=..]\n"
         "                    one pack of the base and its layers, locally, no download. When the output is the base pack the pack is replaced and\n"
         "                    the layer files are removed in the same journaled switch. reassemble: the signed pack of the top layer, with the\n"
         "                    signature of its publisher (needs the signed index of the result); rebuild: through the builder, keeping the chunking,\n"
         "                    the block size, the compression and the protection of the base unless given (chunking=, blockSizeLog2=, compression=,\n"
         "                    encrypt=, protect=), signed with signingKeyFile=<file> channel=<n> profile=<0..4>; auto: reassemble when it can\n"
         "    policy:         evaluate=true prints the decision of the policy and the figures and compacts nothing; ifNeeded=true compacts only\n"
         "                    when the policy says so. maxLayers=<n> maxDeltaPercent=<n> maxReplacedPercent=<n> maxOutsidePercent=<n>\n"
         "                    maxReadAmplification=<hundredths> maxMountMs=<ms> measuredMountMs=<ms>   (0 switches a threshold off)\n"
         "  recover:          recover=<pack file or directory> completes or takes back an update that was cut, and says which\n"
         "\n"
         "Keys are read from files (64 hexadecimal digits, or 32 bytes), never from the command line." );
}

/*-------------------------------------------------------------------------*/

bool
GucefArchiver::DeltaArchive( void )
{GUCEF_TRACE;

    const CORE::CString deltaPath = Param( m_params, "delta" );
    const CORE::CString basePath = Param( m_params, "base" );
    const CORE::CString resultPath = Param( m_params, "result" );
    if ( deltaPath.IsNULLOrEmpty() || basePath.IsNULLOrEmpty() || resultPath.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: A delta pack needs the parameters delta=<output file>, base=<root> and result=<root>" );
        return false;
    }

    CORE::CString error;
    SDeltaOptions options;
    if ( !options.Parse( m_params, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + error );
        return false;
    }

    GUPPACK::CGupPackDeltaSettings settings;
    settings.GetBuilder().SetPackName( Param( m_params, "packName" ) );
    GUPPACK::UInt8 id[ 16 ];
    if ( !Param( m_params, "packId" ).IsNULLOrEmpty() )
    {
        if ( !ParseHex( Param( m_params, "packId" ), id, 16 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: packId is 32 hexadecimal digits" );
            return false;
        }
        settings.GetBuilder().SetPackId( id );
    }
    if ( !Param( m_params, "titleId" ).IsNULLOrEmpty() )
    {
        if ( !ParseHex( Param( m_params, "titleId" ), id, 16 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: titleId is 32 hexadecimal digits" );
            return false;
        }
        settings.GetBuilder().SetTitleId( id );
    }
    settings.SetBaseGeneration( m_params.GetValueAlways( "baseGeneration", 0 ).AsUInt64( 0 ) );
    settings.SetResultGeneration( m_params.GetValueAlways( "resultGeneration", 0 ).AsUInt64( 0 ) );
    settings.SetEmbedResultIndex( m_params.GetValueAlways( "embedResultIndex", true ).AsBool() );
    settings.SetCompareModificationTimes( m_params.GetValueAlways( "compareModificationTimes", false ).AsBool() );
    settings.SetUseWorkers( m_params.GetValueAlways( "useWorkers", true ).AsBool() );
    settings.GetBuilder().SetUseWorkers( settings.GetUseWorkers() );

    // how content that is not a pack is cut and stored
    const CORE::CString chunking = Param( m_params, "chunking" ).Lowercase();
    if ( chunking == "cdc" || chunking == "variable" )
        settings.GetBuilder().SetChunkingMode( GUPPACK::GUPPACK_CHUNKING_CONTENT_DEFINED );
    settings.GetBuilder().SetBlockSizeLog2( m_params.GetValueAlways( "blockSizeLog2", (GUPPACK::UInt32) GUPPACK::CGupPackFormat::DefaultBlockSizeLog2 ).AsUInt32( GUPPACK::CGupPackFormat::DefaultBlockSizeLog2 ) );
    settings.GetBuilder().SetCdcMinSize( m_params.GetValueAlways( "cdcMin", 0 ).AsUInt32( 0 ) );
    settings.GetBuilder().SetCdcMaxSize( m_params.GetValueAlways( "cdcMax", 0 ).AsUInt32( 0 ) );
    const CORE::CString compressionParam = Param( m_params, "compression" );
    const CORE::CString compression = compressionParam.Lowercase();
    if ( compression == "deflate" )
        settings.GetEntryDefaults().SetScope( GUPPACK::GUPPACK_SCOPE_BLOCK );
    else if ( 0 < compressionParam.HasChar( '/', true ) )
    {
        const CORE::Int32 slash = compressionParam.HasChar( '/', true );
        settings.GetEntryDefaults().SetCodecFamily( compressionParam.SubstrToIndex( (CORE::UInt32) slash, true ) );
        settings.GetEntryDefaults().SetCodecType( compressionParam.CutChars( (CORE::UInt32) slash + 1, true ) );
        settings.GetEntryDefaults().SetScope( GUPPACK::GUPPACK_SCOPE_BLOCK );
    }
    const CORE::CString level = Param( m_params, "compressionLevel" );
    if ( !level.IsNULLOrEmpty() )
        settings.GetEntryDefaults().SetCodecParamValue( "level", level );
    if ( Param( m_params, "scope" ).Lowercase() == "stream" && settings.GetEntryDefaults().GetScope() != GUPPACK::GUPPACK_SCOPE_NONE )
        settings.GetEntryDefaults().SetScope( GUPPACK::GUPPACK_SCOPE_STREAM );

    // protection of the delta: its signature, the protection of its sections and the keys of the blocks
    GUPPACK::CGupPackSecuritySettings& security = settings.GetBuilder().GetSecurity();
    security.SetSign( options.haveSeed );
    security.SetSigningSeed( options.seed );
    security.SetChannel( m_params.GetValueAlways( "channel", 0 ).AsUInt32( 0 ) );
    security.SetClaimedProfile( m_params.GetValueAlways( "profile", 0 ).AsUInt32( 0 ) );
    security.SetKeyId( options.keyId );
    security.SetContentDomainId( options.domainId );
    security.SetKeyGeneration( options.keyGeneration );
    security.SetContentKey( options.contentKey );
    security.SetProtectSections( m_params.GetValueAlways( "protect", false ).AsBool() );
    security.SetEncryptBlocks( m_params.GetValueAlways( "encrypt", false ).AsBool() );
    if ( !options.haveSeed && options.policy.GetRequiredProfile() >= 1 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The profile that is required needs a signature: give signingKeyFile=<file>" );
        return false;
    }
    if ( ( security.GetProtectSections() || security.GetEncryptBlocks() ) && !( options.haveContentKey && options.haveKeyId ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: Protected sections and encrypted blocks need contentKeyFile=<file> and keyId=<32 hex>" );
        return false;
    }

    CRootHolder base, result;
    if ( !base.Open( basePath, "archiverbase", options, error ) || !result.Open( resultPath, "archiverresult", options, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + error );
        return false;
    }

    GUPPACK::CGupPackSingleFileSink sink( deltaPath );
    GUPPACK::CGupPackDeltaGenerator generator;
    GUPPACK::CGupPackDeltaStatistics stats;
    Say( "Making the delta pack " + deltaPath + " from " + base.Get()->GetDescription() + " to " + result.Get()->GetDescription() );
    if ( !generator.Generate( *base.Get(), *result.Get(), settings, sink, stats ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The delta pack was not made: " + generator.GetErrorMessage() );
        CORE::DeleteFile( deltaPath );
        return false;
    }
    Say( stats.Describe() );
    Say( "Made " + deltaPath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
GucefArchiver::InspectArchive( void )
{GUCEF_TRACE;

    const CORE::CString path = Param( m_params, "inspect" );
    if ( path.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: Inspecting needs inspect=<pack or delta pack>" );
        return false;
    }
    CORE::CString error;
    SDeltaOptions options;
    if ( !options.Parse( m_params, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + error );
        return false;
    }
    const bool listEntries = m_params.GetValueAlways( "entries", true ).AsBool();

    CORE::IOAccessPtr access = GUPPACK::CGupPackNativeFileAccess::Make()->OpenForRead( path );
    if ( access.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The file cannot be opened: " + path );
        return false;
    }
    char magic[ 8 ];
    memset( magic, 0, sizeof( magic ) );
    access->Read( magic, 1, 8 );
    access->Setpos( 0 );

    if ( 0 == memcmp( magic, GUPPACK::CGupPackDeltaFormat::Magic(), 8 ) )
    {
        GUPPACK::CGupPackDeltaReader delta;
        if ( !delta.Load( access, &options.policy ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The delta pack is not accepted: " + delta.GetErrorMessage() );
            return false;
        }
        CORE::CString text = "delta pack " + path + "\n";
        text += "  format " + CORE::UInt32ToString( (GUPPACK::UInt32) ( delta.GetFormatVersion() >> 16 ) ) + "." + CORE::UInt32ToString( (GUPPACK::UInt32) ( delta.GetFormatVersion() & 0xFFFF ) ) + ", " + CORE::UInt64ToString( delta.GetSourceSize() ) + " bytes, made by " + delta.GetCreatorTool() + "\n";
        text += CORE::CString( "  signed: " ) + ( delta.IsSigned() ? "yes" : "no" ) + ", signature verified: " + ( delta.IsVerified() ? "yes" : "NO, not verified" ) +
                ", protected sections: " + ( delta.IsProtected() ? "yes" : "no" ) + ", encrypted blocks: " + ( delta.HasEncryptedBlocks() ? "yes" : "no" ) + "\n";
        text += "  channel " + CORE::UInt32ToString( delta.GetChannel() ) + ", claimed profile " + CORE::UInt32ToString( delta.GetClaimedProfile() ) + "\n";
        text += "  pack " + HexText( delta.GetBaseVersion().GetPackId(), 16 ) + ", title " + HexText( delta.GetBaseVersion().GetTitleId(), 16 ) + "\n";
        text += "  applies to  " + delta.GetBaseVersion().Describe() + "\n";
        text += "  makes       " + delta.GetResultVersion().Describe() + "\n";
        text += CORE::CString( "  blocks: " ) + ( delta.HasVariableBlocks() ? "content defined" : "fixed" ) + ", nominal size " + CORE::UInt32ToString( (GUPPACK::UInt32) 1 << delta.GetNominalBlockSizeLog2() ) + "\n";
        text += CORE::CString( "  carries the signed index of the result: " ) + ( delta.HasResultIndex() ? "yes" : "no" );
        if ( delta.HasResultIndex() )
        {
            CORE::CString reason;
            text += delta.VerifyResultIndex( reason ) ? ", and it verifies" : ", and it does NOT verify: " + reason;
        }
        text += "\n";
        GUPPACK::CGupPackDeltaStatistics stats;
        delta.GetStatistics( stats );
        text += stats.Describe();
        Say( text );
        if ( listEntries )
        {
            Say( "***** BEGIN DELTA INSTRUCTIONS *****" );
            for ( GUPPACK::UInt32 i = 0; i < delta.GetEntryCount(); ++i )
            {
                const GUPPACK::CGupPackDeltaEntry& entry = delta.GetEntry( i );
                GUPPACK::UInt32 carried = 0, referenced = 0;
                for ( GUPPACK::UInt32 b = 0; b < entry.GetBlockRefCount(); ++b )
                {
                    if ( 0 != ( delta.GetBlockRef( entry.GetFirstBlockRef() + b ).flags & GUPPACK::CGupPackDeltaFormat::BlockRefNew ) )
                        ++carried;
                    else
                        ++referenced;
                }
                const char* operation = entry.GetOperation() == GUPPACK::CGupPackDeltaFormat::OpAdd ? "add" : ( entry.GetOperation() == GUPPACK::CGupPackDeltaFormat::OpDelete ? "delete" : ( entry.GetOperation() == GUPPACK::CGupPackDeltaFormat::OpChange ? "change" : "attributes" ) );
                Say( CORE::CString( operation ) + "  " + ( entry.GetDirectory() ? "dir   " : "file  " ) + entry.GetName() + "  base " + CORE::UInt64ToString( entry.GetBaseSize() ) +
                     " result " + CORE::UInt64ToString( entry.GetResultSize() ) + "  blocks carried " + CORE::UInt32ToString( carried ) + " referenced " + CORE::UInt32ToString( referenced ) );
            }
            Say( "***** END DELTA INSTRUCTIONS *****" );
        }
        return true;
    }

    // a pack
    GUPPACK::TGupPackReaderPtr pack( GUCEF_NEW GUPPACK::CGupPackReader() );
    GUPPACK::CGupPackFileVolumeOpener* opener = GUCEF_NEW GUPPACK::CGupPackFileVolumeOpener( path );
    if ( !pack->Load( access, GUPPACK::SGupPackLimits(), &options.policy, GUPPACK::TGupPackVolumeOpenerPtr( opener ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The pack is not accepted: " + pack->GetErrorMessage() );
        return false;
    }
    const GUPPACK::CGupPackIndex& index = pack->GetIndex();
    const GUPPACK::SGupPackHeader& header = index.GetHeader();
    CORE::CString text = "pack " + path + "\n";
    text += "  format " + CORE::UInt32ToString( header.formatMajor ) + "." + CORE::UInt32ToString( header.formatMinor ) + ", " + CORE::UInt64ToString( index.GetSourceSize() ) + " bytes in the index file\n";
    text += "  pack " + HexText( header.packId, 16 ) + ", title " + HexText( header.titleId, 16 ) + ", generation " + CORE::UInt64ToString( header.generation ) + "\n";
    text += CORE::CString( "  signed: " ) + ( index.HasCompat( GUPPACK::CGupPackFormat::CompatSigned ) ? "yes" : "no" ) + ", signature verified: " + ( index.IsVerified() ? "yes" : "NO, not verified" ) +
            ", encrypted blocks: " + ( index.HasEncryptedBlocks() ? "yes" : "no" ) + ", hidden names: " + ( index.HasHiddenNames() ? "yes" : "no" ) + "\n";
    GUPPACK::UInt8 rootDigest[ 32 ];
    if ( index.GetRootDigest( rootDigest ) )
        text += "  root digest " + HexText( rootDigest, 32 ) + "\n";
    text += CORE::CString( "  layout: " ) + ( index.IsSplit() ? "split over " + CORE::UInt32ToString( index.GetVolumeCount() ) + " volumes" : "single file" ) +
            ", blocks: " + ( index.HasVariableBlocks() ? "content defined" : "fixed" ) + ", nominal size " + CORE::UInt32ToString( index.GetNominalBlockSize() ) + "\n";
    text += "  " + CORE::UInt32ToString( index.GetEntryCount() ) + " entries, " + CORE::UInt32ToString( index.GetBlockCount() ) + " blocks";
    if ( index.HasBase() )
        text += "\n  patch pack of the pack " + HexText( index.GetBasePackId(), 16 ) + " at the root digest " + HexText( index.GetBaseRootDigest(), 32 );
    Say( text );
    if ( listEntries )
    {
        Say( "***** BEGIN PACK ENTRIES *****" );
        for ( GUPPACK::UInt32 i = 0; i < index.GetEntryCount(); ++i )
        {
            const GUPPACK::SGupPackEntry& entry = index.GetEntry( i );
            CORE::CString name;
            if ( !index.GetEntryName( entry, name ) )
                name = "(name hidden)";
            const char* kind = 0 != ( entry.flags & GUPPACK::CGupPackFormat::EntryFlagTombstone ) ? "tombstone" :
                               ( 0 != ( entry.flags & GUPPACK::CGupPackFormat::EntryFlagDirectory ) ? "dir" : "file" );
            Say( CORE::CString( kind ) + "  " + name + "  " + CORE::UInt64ToString( entry.size ) + " bytes  " + CORE::UInt32ToString( entry.blockCount ) + " blocks" +
                 ( 0 != ( entry.flags & GUPPACK::CGupPackFormat::EntryFlagCompressed ) ? "  compressed" : "" ) );
        }
        Say( "***** END PACK ENTRIES *****" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

namespace {

/** says where an update is, one line per stage */
class CUpdateProgress : public GUPPACK::IGupPackUpdateObserver
{
    public:

    CUpdateProgress( GucefArchiver& tool ) : m_tool( tool ), m_last( 99 ) {}

    virtual bool OnProgress( GUPPACK::EGupPackUpdateStage stage, GUPPACK::UInt64 done, GUPPACK::UInt64 total ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( (int) stage != m_last )
        {
            m_last = (int) stage;
            static const char* names[] = { "recovering an update that was cut", "checking the installed version", "checking the delta pack",
                                           "making the new version beside the installed one", "verifying the new version", "switching to the new version", "cleaning up" };
            m_tool.Say( CORE::CString( "  " ) + names[ (int) stage ] );
        }
        return true;
    }

    private:

    GucefArchiver& m_tool;
    int m_last;
};

/*-------------------------------------------------------------------------*/

CORE::CString
DescribeOutcome( const GUPPACK::CGupPackUpdateOutcome& outcome )
{
    CORE::CString text;
    if ( outcome.GetRecovery() == GUPPACK::GUPPACK_RECOVERY_ROLLED_BACK )
        text += "recovered an update that was cut: taken back\n";
    else if ( outcome.GetRecovery() == GUPPACK::GUPPACK_RECOVERY_ROLLED_FORWARD )
        text += "recovered an update that was cut: completed\n";
    else if ( outcome.GetRecovery() == GUPPACK::GUPPACK_RECOVERY_FINISHED )
        text += "recovered an update that was cut: it was committed, its clean up was finished\n";
    if ( outcome.GetSuccess() && outcome.GetInstalledVersion().IsKnown() )
        text += "installed version: " + outcome.GetInstalledVersion().Describe() + "\n";
    if ( outcome.GetFilesWritten() > 0 || outcome.GetBytesWritten() > 0 )
    {
        text += "files made: " + CORE::UInt32ToString( outcome.GetFilesWritten() ) + ", bytes: " + CORE::UInt64ToString( outcome.GetBytesWritten() );
        if ( outcome.GetBlocksCopied() > 0 || outcome.GetBlocksFromDelta() > 0 )
            text += ", blocks taken from the installed pack: " + CORE::UInt32ToString( outcome.GetBlocksCopied() ) + ", blocks from the delta pack: " + CORE::UInt32ToString( outcome.GetBlocksFromDelta() );
        text += "\n";
    }
    text += "steps of the journal: " + CORE::UInt32ToString( outcome.GetJournalSteps() );
    return text;
}

/*-------------------------------------------------------------------------*/

GUPPACK::CGupPackUpdateSettings
MakeUpdateSettings( const SDeltaOptions& options, const CORE::CValueList& params, GUPPACK::IGupPackUpdateObserver* observer )
{
    GUPPACK::CGupPackUpdateSettings settings;
    settings.SetPolicy( options.policy );
    settings.SetUseWorkers( params.GetValueAlways( "useWorkers", true ).AsBool() );
    settings.SetObserver( observer );
    return settings;
}

}   // anonymous namespace

/*-------------------------------------------------------------------------*/

bool
GucefArchiver::ApplyDelta( void )
{GUCEF_TRACE;

    const CORE::CString deltaPath = Param( m_params, "apply" );
    const CORE::CString target = Param( m_params, "target" );
    const CORE::CString output = Param( m_params, "out" );
    if ( deltaPath.IsNULLOrEmpty() || target.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: Applying a delta pack needs the parameters apply=<delta pack> and target=<pack file or directory>" );
        return false;
    }
    CORE::CString error;
    SDeltaOptions options;
    if ( !options.Parse( m_params, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + error );
        return false;
    }

    CUpdateProgress progress( *this );
    const GUPPACK::CGupPackUpdateSettings settings = MakeUpdateSettings( options, m_params, &progress );
    GUPPACK::TGupPackDeltaReaderPtr delta = GUPPACK::CGupPackDeltaApplier::LoadDelta( deltaPath, settings, error );
    if ( delta.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + error );
        return false;
    }
    Say( "Applying " + deltaPath + " to " + target + ( output.IsNULLOrEmpty() ? CORE::CString( " in place" ) : " into " + output ) + "\n  it applies to " + delta->GetBaseVersion().Describe() + "\n  and makes     " + delta->GetResultVersion().Describe() );

    GUPPACK::CGupPackUpdateOutcome outcome;
    bool done = false;
    if ( delta->GetResultVersion().GetKind() == GUPPACK::GUPPACK_VERSION_SIGNED_ROOT )
    {
        done = GUPPACK::CGupPackDeltaApplier::ApplyToPack( delta, target, output, settings, outcome );
    }
    else if ( CORE::DirExists( target ) )
    {
        GUPPACK::CGupPackNativeRootSource base( target );
        done = GUPPACK::CGupPackDeltaApplier::ApplyToTree( delta, base, target, output, settings, outcome );
    }
    else
    {
        // a pack that becomes a directory
        CORE::CString loadError;
        GUPPACK::TGupPackReaderPtr pack = GUPPACK::CGupPackUpdateRun::LoadPack( GUPPACK::CGupPackNativeFileAccess::Make(), target, options.policy, loadError );
        if ( pack.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + loadError );
            return false;
        }
        GUPPACK::CGupPackPackRootSource base( pack, "pack " + target );
        done = GUPPACK::CGupPackDeltaApplier::ApplyToTree( delta, base, "", output, settings, outcome );
    }
    Say( DescribeOutcome( outcome ) );
    if ( !done )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The delta pack was not applied: " + outcome.GetReason() );
        return false;
    }
    Say( "Applied " + deltaPath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
GucefArchiver::RecoverUpdate( void )
{GUCEF_TRACE;

    const CORE::CString path = Param( m_params, "recover" );
    if ( path.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: Recovering needs recover=<pack file or directory>" );
        return false;
    }
    CORE::CString error;
    SDeltaOptions options;
    if ( !options.Parse( m_params, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + error );
        return false;
    }
    CUpdateProgress progress( *this );
    GUPPACK::CGupPackUpdateOutcome outcome;
    const bool done = GUPPACK::CGupPackDeltaApplier::Recover( path, MakeUpdateSettings( options, m_params, &progress ), outcome );
    if ( !done )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + outcome.GetReason() );
        return false;
    }
    Say( outcome.GetRecovery() == GUPPACK::GUPPACK_RECOVERY_NOTHING ? CORE::CString( "There is no update to recover for " + path ) : DescribeOutcome( outcome ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
GucefArchiver::CompactPack( void )
{GUCEF_TRACE;

    const CORE::CString output = Param( m_params, "compact" );
    const CORE::CString basePath = Param( m_params, "base" );
    const CORE::CString layerList = Param( m_params, "layers" );
    if ( output.IsNULLOrEmpty() || basePath.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: Compacting needs compact=<output pack>, base=<pack> and layers=<delta pack,delta pack,...>" );
        return false;
    }
    CORE::CString error;
    SDeltaOptions options;
    if ( !options.Parse( m_params, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + error );
        return false;
    }
    GUCEF::vector< CORE::CString > layerPaths;
    {
        const CORE::CString::StringVector elements = layerList.ParseElements( ',', false );
        for ( size_t i = 0; i < elements.size(); ++i )
            layerPaths.push_back( CORE::CString( elements[ i ] ).Trim( true ).Trim( false ) );
    }

    CUpdateProgress progress( *this );
    GUPPACK::CGupPackCompactionSettings compaction;
    compaction.SetUpdate( MakeUpdateSettings( options, m_params, &progress ) );
    const CORE::CString mode = Param( m_params, "mode" ).Lowercase();
    if ( mode == "reassemble" )
        compaction.SetMode( GUPPACK::GUPPACK_COMPACT_REASSEMBLE );
    else if ( mode == "rebuild" )
        compaction.SetMode( GUPPACK::GUPPACK_COMPACT_REBUILD );
    else if ( !mode.IsNULLOrEmpty() && mode != "auto" )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: mode is auto, reassemble or rebuild" );
        return false;
    }

    // what a rebuild signs with, and what it changes of the base pack
    GUPPACK::CGupPackBuilderSettings builder;
    GUPPACK::CGupPackSecuritySettings& security = builder.GetSecurity();
    security.SetSign( options.haveSeed );
    security.SetSigningSeed( options.seed );
    security.SetChannel( m_params.GetValueAlways( "channel", 0 ).AsUInt32( 0 ) );
    security.SetClaimedProfile( m_params.GetValueAlways( "profile", 0 ).AsUInt32( 0 ) );
    if ( m_params.HasKey( "chunking" ) || m_params.HasKey( "blockSizeLog2" ) || m_params.HasKey( "cdcMin" ) || m_params.HasKey( "cdcMax" ) )
    {
        compaction.SetOverrideChunking( true );
        const CORE::CString chunking = Param( m_params, "chunking" ).Lowercase();
        builder.SetChunkingMode( chunking == "cdc" || chunking == "variable" ? GUPPACK::GUPPACK_CHUNKING_CONTENT_DEFINED : GUPPACK::GUPPACK_CHUNKING_FIXED );
        builder.SetBlockSizeLog2( m_params.GetValueAlways( "blockSizeLog2", (GUPPACK::UInt32) GUPPACK::CGupPackFormat::DefaultBlockSizeLog2 ).AsUInt32( GUPPACK::CGupPackFormat::DefaultBlockSizeLog2 ) );
        builder.SetCdcMinSize( m_params.GetValueAlways( "cdcMin", 0 ).AsUInt32( 0 ) );
        builder.SetCdcMaxSize( m_params.GetValueAlways( "cdcMax", 0 ).AsUInt32( 0 ) );
    }
    if ( m_params.HasKey( "compression" ) )
    {
        compaction.SetOverrideCompression( true );
        GUPPACK::CGupPackEntrySettings defaults;
        const CORE::CString compressionParam = Param( m_params, "compression" );
        const CORE::CString compression = compressionParam.Lowercase();
        if ( compression == "none" )
            defaults.SetScope( GUPPACK::GUPPACK_SCOPE_NONE );
        else if ( compression == "deflate" )
            defaults.SetScope( GUPPACK::GUPPACK_SCOPE_BLOCK );
        else if ( 0 < compressionParam.HasChar( '/', true ) )
        {
            const CORE::Int32 slash = compressionParam.HasChar( '/', true );
            defaults.SetCodecFamily( compressionParam.SubstrToIndex( (CORE::UInt32) slash, true ) );
            defaults.SetCodecType( compressionParam.CutChars( (CORE::UInt32) slash + 1, true ) );
            defaults.SetScope( GUPPACK::GUPPACK_SCOPE_BLOCK );
        }
        compaction.SetEntryDefaults( defaults );
    }
    if ( m_params.HasKey( "encrypt" ) || m_params.HasKey( "protect" ) )
    {
        compaction.SetOverrideProtection( true );
        security.SetEncryptBlocks( m_params.GetValueAlways( "encrypt", false ).AsBool() );
        security.SetProtectSections( m_params.GetValueAlways( "protect", false ).AsBool() );
        security.SetKeyId( options.keyId );
        security.SetContentDomainId( options.domainId );
        security.SetKeyGeneration( options.keyGeneration );
        security.SetContentKey( options.contentKey );
    }
    if ( m_params.HasKey( "maxVolumeSize" ) )
    {
        compaction.SetOverrideLayout( true );
        builder.SetMaxVolumeSize( m_params.GetValueAlways( "maxVolumeSize", 0 ).AsUInt64( 0 ) );
    }
    compaction.SetBuilder( builder );

    // the chain of the base and its layers: every layer is checked against the version below it
    GUPPACK::CGupPackLayerChain chain;
    {
        CORE::CString loadError;
        GUPPACK::TGupPackReaderPtr pack = GUPPACK::CGupPackUpdateRun::LoadPack( GUPPACK::CGupPackNativeFileAccess::Make(), basePath, options.policy, loadError );
        if ( pack.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + loadError );
            return false;
        }
        if ( !chain.SetBase( pack, true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + chain.GetErrorMessage() );
            return false;
        }
        for ( size_t i = 0; i < layerPaths.size(); ++i )
        {
            GUPPACK::TGupPackDeltaReaderPtr layer = GUPPACK::CGupPackDeltaApplier::LoadDelta( layerPaths[ i ], compaction.GetUpdate(), loadError );
            if ( layer.IsNULL() || !chain.AddLayer( layer ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + ( layer.IsNULL() ? loadError : chain.GetErrorMessage() ) );
                return false;
            }
        }
        if ( !chain.Build() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: " + chain.GetErrorMessage() );
            return false;
        }
    }

    // the policy: what the chain costs, and whether that is a reason
    GUPPACK::CGupPackCompactionPolicy policy;
    policy.SetMaxLayerCount( m_params.GetValueAlways( "maxLayers", policy.GetMaxLayerCount() ).AsUInt32( policy.GetMaxLayerCount() ) );
    policy.SetMaxDeltaPercentOfBase( m_params.GetValueAlways( "maxDeltaPercent", policy.GetMaxDeltaPercentOfBase() ).AsUInt32( policy.GetMaxDeltaPercentOfBase() ) );
    policy.SetMaxReplacedPercentOfBase( m_params.GetValueAlways( "maxReplacedPercent", policy.GetMaxReplacedPercentOfBase() ).AsUInt32( policy.GetMaxReplacedPercentOfBase() ) );
    policy.SetMaxOutsideBasePercent( m_params.GetValueAlways( "maxOutsidePercent", policy.GetMaxOutsideBasePercent() ).AsUInt32( policy.GetMaxOutsideBasePercent() ) );
    policy.SetMaxReadAmplificationHundredths( m_params.GetValueAlways( "maxReadAmplification", policy.GetMaxReadAmplificationHundredths() ).AsUInt32( policy.GetMaxReadAmplificationHundredths() ) );
    policy.SetMaxMountMilliseconds( m_params.GetValueAlways( "maxMountMs", policy.GetMaxMountMilliseconds() ).AsUInt32( policy.GetMaxMountMilliseconds() ) );
    GUPPACK::CGupPackCompactionDecision decision;
    GUPPACK::CGupPackCompactor::Evaluate( chain, policy, m_params.GetValueAlways( "measuredMountMs", 0 ).AsUInt32( 0 ), decision );
    const GUPPACK::CGupPackLayerMetrics& metrics = decision.GetMetrics();
    Say( "The chain: " + CORE::UInt32ToString( metrics.GetLayerCount() ) + " layers, base " + CORE::UInt64ToString( metrics.GetBaseBytes() ) + " bytes, delta packs " + CORE::UInt64ToString( metrics.GetDeltaBytes() ) +
         " bytes (" + CORE::UInt32ToString( metrics.GetDeltaPercentOfBase() ) + "% of the base), replaced or deleted " + CORE::UInt32ToString( metrics.GetReplacedPercentOfBase() ) + "% of the base, " +
         CORE::UInt32ToString( metrics.GetOutsideBasePercent() ) + "% of the blocks of changed files outside the base, read amplification " + CORE::UInt32ToString( metrics.GetReadAmplificationHundredths() ) + " hundredths\n" +
         "The policy says: " + ( decision.GetShouldCompact() ? "compact: " : "not needed: " ) + decision.GetReason() );
    if ( m_params.GetValueAlways( "evaluate", false ).AsBool() )
        return true;
    if ( m_params.GetValueAlways( "ifNeeded", false ).AsBool() && !decision.GetShouldCompact() )
    {
        Say( "Nothing was compacted" );
        return true;
    }

    // the identity that is kept
    const GUPPACK::CGupPackVersionId top = chain.GetTopVersion();
    Say( "Compacting into " + output + ", the version that the pack stands for: " + top.Describe() );
    GUPPACK::CGupPackUpdateOutcome outcome;
    const bool inPlace = output == basePath;
    const bool done = GUPPACK::CGupPackCompactor::Compact( chain, basePath, inPlace ? CORE::CString::Empty : output, layerPaths, compaction, outcome );
    Say( DescribeOutcome( outcome ) );
    if ( !done )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefArchiver: The pack was not compacted: " + outcome.GetReason() );
        return false;
    }
    Say( inPlace ? CORE::CString( "Compacted " + basePath + ", the layers are removed" ) : CORE::CString( "Compacted into " + output ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
