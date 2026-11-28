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

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS { class CVFS; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Ed25519 key of a publisher (design section 5.4) and its files. The key is the 32 byte RFC 8032 seed that
 *  CSignedDocument::Sign() takes; the public key and its key id follow from it. The crypto is DRN::CDRNCrypto over
 *  the "ed25519" SignatureCodec (codecspluginMONOCYPHER).
 *
 *  The private key file is a file of the operating system, not of the VFS: it is made with CORE::CreateOwnerOnlyFile()
 *  (POSIX mode 0600, a protected ACL for the current user on Windows, never over an existing file or a link) and read
 *  with CORE::ReadOwnerOnlyFile(), which refuses a file that others may read. Its text:
 *
 *      gucef-patcher-private-key-v1
 *      seed <64 lower case hex digits>
 *      public <64 lower case hex digits>
 *
 *  The public key file is public and goes through the VFS: one key per line as 64 hex digits, optionally after
 *  "public "; empty lines and lines starting with '#' are ignored. It is what a client ships as its trusted keys.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleaseSigningKey
{
    public:

    static const char* PrivateKeyFileHeader;    /**< "gucef-patcher-private-key-v1" */
    static const UInt32 MaxKeyFileSize = 64 * 1024;

    /** A new key pair from the randomness of the operating system, as hex. False without the signature codec or randomness */
    static bool GenerateKeyPair( CORE::CString& privateSeedHex, CORE::CString& publicKeyHex );

    /** The public key of a seed, as hex; false for a malformed seed or without the signature codec */
    static bool GetPublicKey( const CORE::CString& privateSeedHex, CORE::CString& publicKeyHex );

    /** Writes a new private key file; refuses an existing path */
    static bool WritePrivateKeyFile( const CORE::CString& filePath, const CORE::CString& privateSeedHex, CORE::CString& error );

    /**
     *  Reads a private key file into the seed (CSignedDocument::PrivateKeySeedSize bytes) and checks that the public key
     *  in it is the one of the seed. The caller wipes the seed (CORE::SecureWipe) when done
     */
    static bool ReadPrivateKeyFile( const CORE::CString& filePath, UInt8* privateSeed, CORE::CString& publicKeyHex, CORE::CString& error );

    /** The text of a public key file of one key */
    static void MakePublicKeyFile( const CORE::CString& publicKeyHex, CORE::CDynamicBuffer& fileBytes );

    /** The keys of the text of a public key file, lower case; false for a line that is not a key */
    static bool ParsePublicKeyFile( const void* fileBytes, UInt32 fileSize, CORE::CString::StringVector& publicKeysHex );

    /** Writes a public key file at a path of the VFS, replacing one that is there */
    static bool WritePublicKeyFile( VFS::CVFS& vfs, const CORE::CString& vfsPath, const CORE::CString& publicKeyHex, CORE::CString& error );

    /** Reads a public key file from a path of the VFS and adds its keys to the set */
    static bool ReadPublicKeyFile( VFS::CVFS& vfs, const CORE::CString& vfsPath, CTrustedKeySet& keys, CORE::CString& error );

    private:

    CReleaseSigningKey( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */
