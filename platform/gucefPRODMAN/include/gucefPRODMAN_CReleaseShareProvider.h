/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H
#define GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_DRN_CDRNFILESYSTEMACCESSRESOURCEPROVIDER_H
#include "gucefDRN_CDRNFileSystemAccessResourceProvider.h"
#define GUCEF_DRN_CDRNFILESYSTEMACCESSRESOURCEPROVIDER_H
#endif /* GUCEF_DRN_CDRNFILESYSTEMACCESSRESOURCEPROVIDER_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A release repository (the layout of gucefPATCHER, as its publisher writes it) as a DRN share, for instance the
 *  repository a fleet hub shares with its nodes (DRNUTILS::CRemoteServiceHost::RegisterShare()): the files below a
 *  mount of the VFS, served read only (the nature of the provider) through the VFS: the names, sizes and listings
 *  through a VFS file system access and the bytes through "vfs://". The mount (a directory of the repository, mounted by
 *  the owner of the provider, not writeable) is the owner's to make and to take away; the VFS loads a mount outside its
 *  lock, so a share does not stall behind the mount of a remote archive of the serving process.
 *
 *  The names of the repository layout of gucefPATCHER carry the SHA-256 of the files that are stored as they are, so
 *  the share tells the digest without reading the file: a blob stored without encoding
 *  ("blobs/<2 hex>/<sha256>") and a manifest ("<product>/manifests/<sequence>-<sha256>.json"). A blob stored zlib
 *  encoded (".z") is named by the digest of its decoded content, which is not that of the file: no digest. A file
 *  whose bytes differ from its name fails the check of the receiver, as it would fail the check of the update engine.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CReleaseShareProvider : public DRN::CDRNFileSystemAccessResourceProvider
{
    public:

    /** @param mountName the mount point in the VFS where the directory of the repository is mounted, as "name" for "/name" */
    explicit CReleaseShareProvider( const CORE::CString& mountName );

    /** The file URI of a directory: "file:///C:/dir" or "file:///dir" */
    static CORE::CString FileUriOf( const CORE::CString& directory );

    virtual ~CReleaseShareProvider() GUCEF_VIRTUAL_OVERRIDE;

    /** How often a digest was told from a name */
    UInt64 GetKnownDigestCount( void ) const;

    /** The SHA-256 the name of a file of the repository layout carries, as 64 lower case hex digits; false for none */
    static bool DigestOfName( const CORE::CString& name, CORE::CString& sha256Hex );

    protected:

    virtual bool GetKnownSha256( const CORE::CString& name, const DRN::CDRNNamespaceEntry& entry, UInt8* digest ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CReleaseShareProvider( const CReleaseShareProvider& src );
    CReleaseShareProvider& operator=( const CReleaseShareProvider& src );

    mutable MT::CTAtomic< UInt64 > m_knownDigests;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H ? */
