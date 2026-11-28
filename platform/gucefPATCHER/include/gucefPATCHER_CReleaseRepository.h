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

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

/* the Windows headers make DeleteFile a macro: the member of this class is DeleteFile on every platform */
#undef DeleteFile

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
 *  A release repository (layout of CRepositoryLayout) at a directory of the VFS, as the publisher and the repository
 *  checks see it: what products, channels, manifests and blobs it holds, its signed documents with their signatures,
 *  and the writes of the publisher, each to a temporary name first and then renamed into place in one atomic step.
 *
 *  Paths given to and returned by the functions are relative to the repository ('/' separated, as CRepositoryLayout
 *  makes them) unless a name says VFS path. Every access goes through the VFS. Const use from several threads at once is
 *  safe as far as the VFS is.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleaseRepository
{
    public:

    /** What a temporary file of the publisher has after the name of its target, followed by a random token */
    static const CORE::CString PartialSuffix;       /**< ".partial-" */

    /** The largest signed document read: CSignedDocument::DefaultMaxDocumentSize */
    static const UInt32 MaxDocumentSize;

    CReleaseRepository( VFS::CVFS& vfs, const CORE::CString& repositoryVfsPath );

    VFS::CVFS& GetVfs( void ) const;

    /** The VFS directory of the repository, without a '/' at either end */
    const CORE::CString& GetRepositoryVfsPath( void ) const;

    /** The VFS path of a path of the repository */
    CORE::CString GetVfsPath( const CORE::CString& repositoryPath ) const;

    /** Whether the repository directory is there and on a writeable mount */
    bool IsWriteable( void ) const;

    /** The products: the directories at the top that are identifiers, the blobs directory not counted */
    bool ListProducts( CORE::CString::StringVector& products ) const;

    /** The channels of a product that have a pointer */
    bool ListChannels( const CORE::CString& product, CORE::CString::StringVector& channels ) const;

    /** The names of the manifests of a product: <sequence>-<sha256>.json, without temporary and signature files */
    bool ListManifestNames( const CORE::CString& product, CORE::CString::StringVector& manifestNames ) const;

    /** The names (without a directory part) of the files directly in a directory of the repository; an absent directory has none */
    bool ListFileNames( const CORE::CString& directory, CORE::CString::StringVector& names ) const;

    /** Every file below the blobs directory, as paths of the repository */
    bool ListBlobDirectoryFiles( CORE::CString::StringVector& paths ) const;

    bool FileExists( const CORE::CString& path ) const;

    /** The size of a file; false when it is not there */
    bool GetFileSize( const CORE::CString& path, UInt64& size ) const;

    bool DeleteFile( const CORE::CString& path ) const;

    /** The bytes of a document, at most MaxDocumentSize */
    bool ReadDocument( const CORE::CString& path, CORE::CDynamicBuffer& bytes, CORE::CString& error ) const;

    /**
     *  A document and its signature file. 'hasSignature' says whether a signature file was there; when it is there but
     *  malformed the envelope of the document stays empty, so Verify() refuses it. False when the document is not there
     *  or cannot be read
     */
    bool ReadSignedDocument( const CORE::CString& path, CSignedDocument& document, bool& hasSignature, CORE::CString& error ) const;

    /** Writes the bytes to a temporary file beside the path and renames it into place; the target is replaced */
    bool WriteFileAtomically( const CORE::CString& path, const CORE::CDynamicBuffer& bytes, CORE::CString& error ) const;

    /** Writes the signature file and then the document, each atomically: a reader who sees the new document finds its signature */
    bool WriteSignedDocument( const CORE::CString& path, const CSignedDocument& document, CORE::CString& error ) const;

    /** The bytes of a document through a data store codec of the registry ("json"); false without the codec or when it refuses */
    static bool DocumentToBytes( const CORE::CIDataNodeSerializable& document, const CORE::CString& codecName, CORE::CDynamicBuffer& bytes );

    /** Reads a document from bytes through a data store codec; false when the codec or the document refuses them */
    static bool DocumentFromBytes( const CORE::CDynamicBuffer& bytes, const CORE::CString& codecName, CORE::CIDataNodeSerializable& document );

    /** The SHA-256 of the bytes as 64 lower case hex digits */
    static CORE::CString Sha256Hex( const CORE::CDynamicBuffer& bytes );

    /** A new temporary name for a file to be renamed to the path later: <path>.partial-<random hex> */
    static CORE::CString MakePartialPath( const CORE::CString& path );

    /** Whether the path is one of a temporary file of the publisher (PartialSuffix) or of another atomic writer (".tmp") */
    static bool IsTemporaryPath( const CORE::CString& path );

    /** The path with '\' as '/', without '/' at either end and without repeated '/' */
    static CORE::CString NormaliseVfsPath( const CORE::CString& path );

    /** Two VFS paths joined with one '/' */
    static CORE::CString JoinVfsPath( const CORE::CString& base, const CORE::CString& relative );

    /** The part of a VFS path below a base directory; false when it is not below it */
    static bool MakeRelativeVfsPath( const CORE::CString& path, const CORE::CString& baseDirectory, CORE::CString& relative );

    /** The names of a listing as paths below the directory listed, whatever form the mounts give them in */
    static void MakeRelativeList( const CORE::CString::StringVector& listed, const CORE::CString& baseDirectory, CORE::CString::StringVector& relative );

    private:

    VFS::CVFS* m_vfs;
    CORE::CString m_repositoryVfsPath;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */
