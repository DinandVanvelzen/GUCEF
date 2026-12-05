/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#include "gucefPATCHER_CReleaseSigningKey.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CReleaseSigningKey::PrivateKeyFileHeader = "gucef-patcher-private-key-v1";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The lines of a text file, without the line ends (LF or CR LF) */
void
SplitLines( const void* bytes, UInt32 size, CORE::CString::StringVector& lines )
{GUCEF_TRACE;

    lines.clear();
    const char* text = static_cast< const char* >( bytes );
    UInt32 start = 0;
    for ( UInt32 i=0; i<=size; ++i )
    {
        if ( i == size || '\n' == text[ i ] )
        {
            UInt32 end = i;
            if ( end > start && '\r' == text[ end-1 ] )
                --end;
            lines.push_back( CORE::CString( text + start, end - start ) );
            start = i + 1;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The value of a line "<name> <value>", false when the line is not of that name */
bool
LineValue( const CORE::CString& line, const char* name, CORE::CString& value )
{GUCEF_TRACE;

    const UInt32 nameLength = (UInt32) ::strlen( name );
    const UInt32 lineLength = line.ByteSize() > 0 ? line.ByteSize() - 1 : 0;
    if ( lineLength <= nameLength + 1 || 0 != ::strncmp( line.C_String(), name, nameLength ) || ' ' != line.C_String()[ nameLength ] )
        return false;
    value = CORE::CString( line.C_String() + nameLength + 1 );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CReleaseSigningKey::GenerateKeyPair( CORE::CString& privateSeedHex, CORE::CString& publicKeyHex )
{GUCEF_TRACE;

    privateSeedHex.Clear();
    publicKeyHex.Clear();
    UInt8 seed[ CSignedDocument::PrivateKeySeedSize ];
    UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
    if ( !DRN::CDRNCrypto::GenerateSignatureKeyPair( seed, publicKey ) )
    {
        CORE::SecureWipe( seed, sizeof( seed ) );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ReleaseSigningKey: no key pair could be made: is the ed25519 signature codec (codecspluginMONOCYPHER) there?" );
        return false;
    }
    privateSeedHex = CORE::ConvertBytesToLowerHexString( seed, sizeof( seed ) );
    publicKeyHex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
    CORE::SecureWipe( seed, sizeof( seed ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSigningKey::GetPublicKey( const CORE::CString& privateSeedHex, CORE::CString& publicKeyHex )
{GUCEF_TRACE;

    publicKeyHex.Clear();
    UInt8 seed[ CSignedDocument::PrivateKeySeedSize ];
    UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
    bool ok = DRN::CDRNCrypto::FromHex( privateSeedHex, seed, sizeof( seed ) ) && DRN::CDRNCrypto::GetSignaturePublicKey( seed, publicKey );
    CORE::SecureWipe( seed, sizeof( seed ) );
    if ( ok )
        publicKeyHex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSigningKey::WritePrivateKeyFile( const CORE::CString& filePath, const CORE::CString& privateSeedHex, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CString publicKeyHex;
    if ( !GetPublicKey( privateSeedHex, publicKeyHex ) )
    {
        error = "the private key is not 64 hex digits, or the ed25519 signature codec is not there";
        return false;
    }
    CORE::CString text = CORE::CString( PrivateKeyFileHeader ) + "\nseed " + privateSeedHex.Lowercase() + "\npublic " + publicKeyHex + "\n";
    CORE::CString problem;
    const bool ok = CORE::CreateOwnerOnlyFile( filePath, text.C_String(), ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ), problem );
    CORE::SecureWipeString( text );
    if ( !ok )
    {
        error = "cannot make the private key file \"" + filePath + "\": " + problem;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSigningKey::ReadPrivateKeyFile( const CORE::CString& filePath, UInt8* privateSeed, CORE::CString& publicKeyHex, CORE::CString& error )
{GUCEF_TRACE;

    publicKeyHex.Clear();
    CORE::CDynamicBuffer content;
    CORE::CString problem;
    if ( !CORE::ReadOwnerOnlyFile( filePath, content, problem ) )
    {
        error = "cannot read the private key file \"" + filePath + "\": " + problem;
        return false;
    }

    CORE::CString::StringVector lines;
    SplitLines( content.GetConstBufferPtr(), content.GetDataSize(), lines );
    CORE::SecureWipe( content.GetBufferPtr(), content.GetBufferSize() );

    CORE::CString seedHex;
    CORE::CString statedPublicKeyHex;
    bool headerSeen = false;
    for ( size_t i=0; i<lines.size(); ++i )
    {
        if ( lines[ i ].IsNULLOrEmpty() )
            continue;
        if ( lines[ i ] == PrivateKeyFileHeader )
            headerSeen = true;
        else if ( !LineValue( lines[ i ], "seed", seedHex ) && !LineValue( lines[ i ], "public", statedPublicKeyHex ) )
        {
            for ( size_t w=0; w<lines.size(); ++w )
                CORE::SecureWipeString( lines[ w ] );
            CORE::SecureWipeString( seedHex );
            error = "the private key file \"" + filePath + "\" has a line that is not part of a key file";
            return false;
        }
    }
    for ( size_t w=0; w<lines.size(); ++w )
        CORE::SecureWipeString( lines[ w ] );

    bool ok = headerSeen && DRN::CDRNCrypto::FromHex( seedHex, privateSeed, CSignedDocument::PrivateKeySeedSize );
    CORE::SecureWipeString( seedHex );
    if ( !ok )
    {
        CORE::SecureWipe( privateSeed, CSignedDocument::PrivateKeySeedSize );
        error = "the private key file \"" + filePath + "\" is not a key file of this format";
        return false;
    }

    UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
    if ( !DRN::CDRNCrypto::GetSignaturePublicKey( privateSeed, publicKey ) )
    {
        CORE::SecureWipe( privateSeed, CSignedDocument::PrivateKeySeedSize );
        error = "the public key cannot be made: is the ed25519 signature codec (codecspluginMONOCYPHER) there?";
        return false;
    }
    publicKeyHex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
    if ( !statedPublicKeyHex.IsNULLOrEmpty() && statedPublicKeyHex.Lowercase() != publicKeyHex )
    {
        CORE::SecureWipe( privateSeed, CSignedDocument::PrivateKeySeedSize );
        publicKeyHex.Clear();
        error = "the public key in \"" + filePath + "\" is not the one of its seed: the file is damaged";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CReleaseSigningKey::MakePublicKeyFile( const CORE::CString& publicKeyHex, CORE::CDynamicBuffer& fileBytes )
{GUCEF_TRACE;

    const CORE::CString text = publicKeyHex.Lowercase() + "\n";
    fileBytes.Clear( true );
    fileBytes.Append( text.C_String(), ( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 ), true );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSigningKey::ParsePublicKeyFile( const void* fileBytes, UInt32 fileSize, CORE::CString::StringVector& publicKeysHex )
{GUCEF_TRACE;

    publicKeysHex.clear();
    CORE::CString::StringVector lines;
    SplitLines( fileBytes, fileSize, lines );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        CORE::CString line = lines[ i ].Trim( true ).Trim( false );
        if ( line.IsNULLOrEmpty() || '#' == line.C_String()[ 0 ] )
            continue;
        CORE::CString value;
        if ( LineValue( line, "public", value ) )
            line = value;
        line = line.Lowercase();
        if ( !CORE::IsLowerHexDigest( line, 2 * CTrustedKeySet::PublicKeySize ) )
            return false;
        publicKeysHex.push_back( line );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSigningKey::WritePublicKeyFile( VFS::CVFS& vfs, const CORE::CString& vfsPath, const CORE::CString& publicKeyHex, CORE::CString& error )
{GUCEF_TRACE;

    if ( !CORE::IsLowerHexDigest( publicKeyHex.Lowercase(), 2 * CTrustedKeySet::PublicKeySize ) )
    {
        error = "the public key is not 64 hex digits";
        return false;
    }
    CORE::CDynamicBuffer bytes;
    MakePublicKeyFile( publicKeyHex, bytes );
    CReleaseRepository directory( vfs, CORE::CString::Empty );
    return directory.WriteFileAtomically( vfsPath, bytes, error );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSigningKey::ReadPublicKeyFile( VFS::CVFS& vfs, const CORE::CString& vfsPath, CTrustedKeySet& keys, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    if ( !vfs.FileExists( vfsPath ) || !vfs.GetFileMetaData( vfsPath, metaData ) || ( metaData.hasResourceSizeInBytes && metaData.resourceSizeInBytes > MaxKeyFileSize ) )
    {
        error = "the public key file \"" + vfsPath + "\" is not there or too large";
        return false;
    }
    CORE::CDynamicBuffer bytes;
    if ( !vfs.LoadFile( bytes, vfsPath, "rb" ) )
    {
        error = "cannot read the public key file \"" + vfsPath + "\"";
        return false;
    }
    CORE::CString::StringVector publicKeys;
    if ( !ParsePublicKeyFile( bytes.GetConstBufferPtr(), bytes.GetDataSize(), publicKeys ) || publicKeys.empty() )
    {
        error = "the public key file \"" + vfsPath + "\" holds no keys or a line that is not a key";
        return false;
    }
    for ( size_t i=0; i<publicKeys.size(); ++i )
    {
        // a key that is trusted already is added again: that keeps it, with no limit to its period
        if ( !keys.AddKey( publicKeys[ i ] ) )
        {
            error = "the key " + publicKeys[ i ] + " of \"" + vfsPath + "\" cannot be trusted";
            return false;
        }
    }
    error.Clear();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
