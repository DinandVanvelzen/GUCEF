/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H
#define GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_ETYPES_H
#include "gucefASSETSTORE_ETypes.h"
#define GUCEF_ASSETSTORE_ETYPES_H
#endif /* GUCEF_ASSETSTORE_ETYPES_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISION_H
#include "gucefASSETSTORE_CAssetRevision.h"
#define GUCEF_ASSETSTORE_CASSETREVISION_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#include "gucefASSETSTORE_CAssetRevisionSet.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The revision store of a pack of layout 2: every revision of every asset of the pack, kept in the area "revisions" of its
 *  storage location, apart from the areas that a regeneration swaps:
 *
 *    <location>/revisions/<pack folder>/objects/<aa>/<sha256>          the content of the adjustment files, by their SHA-256,
 *                                                                      written once ("aa" the first two digits)
 *    <location>/revisions/<pack folder>/assets/<asset path>/r0003.json the revision documents (CAssetRevision)
 *    <location>/revisions/<pack folder>/sets/<set id>.json             the change set documents (CAssetRevisionSet)
 *    <location>/revisions/<pack folder>/journal/<set id>.json          the marker of a change set that is being stored or applied
 *
 *  Objects are placed with VFS MoveFileAtomically without replacing: an object that is there already is kept after its size
 *  was compared (a different size is a damaged store: IO_ERROR). Documents are written with StoreAsFileAtomically; a revision
 *  document is never replaced by different content. The files are the source of truth of the revision tables of the
 *  catalogue (CAssetRevisionRecords). All file access goes through the VFS. Not thread safe: one job per pack at a time.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionStore
{
    public:

    typedef GUCEF::vector< CAssetRevision > TRevisionVector;
    typedef GUCEF::vector< CAssetRevisionSet > TSetVector;

    static const CORE::CString ObjectsFolderName;       /**< "objects" */
    static const CORE::CString AssetsFolderName;        /**< "assets" */
    static const CORE::CString SetsFolderName;          /**< "sets" */
    static const CORE::CString JournalFolderName;       /**< "journal" */
    static const CORE::CString JournalStoring;          /**< "storing": the files of the set are being written */
    static const CORE::CString JournalStored;           /**< "stored": the files and the catalogue rows are there, the set is not applied */
    static const CORE::CString JournalSwapped;          /**< "swapped": the outputs of the set are in place, the catalogue may not have it */

    CAssetRevisionStore( const CPackStorageLayout& layout, const CORE::CString& locationRoot );

    /** Whether the pack has a revision store: packs of layout 2 */
    bool IsSupported( void ) const;

    /** "<location>/revisions/<pack folder>" */
    const CORE::CString& GetRoot( void ) const;

    /** Whether the text is a SHA-256 in lower case hexadecimal */
    static bool IsValidDigest( const CORE::CString& sha256 );

    /** "r0003.json": the name of the document of a revision, at least four digits */
    static CORE::CString MakeRevisionFileName( Int64 revision );

    /** The VFS paths of an object, of a revision document, of a set document and of a journal marker; empty when the digest, path or id is not valid */
    CORE::CString GetObjectPath( const CORE::CString& sha256 ) const;
    CORE::CString GetRevisionDocumentPath( const CORE::CString& assetPath, Int64 revision ) const;
    CORE::CString GetSetDocumentPath( const CORE::CString& setId ) const;
    CORE::CString GetJournalPath( const CORE::CString& setId ) const;

    /** Whether the object is there; with a size other than 0 a stored object of another size is an IO_ERROR in 'status' */
    bool HasObject( const CORE::CString& sha256, UInt64 sizeBytes, TAssetStoreStatus& status ) const;

    /**
     *  Places the file at 'sourceVfsPath' as the object of the digest: its content must have the digest and the size. With
     *  'moveSource' the file is moved (it must be on the mount of the store), otherwise it is copied beside the object first.
     *  An object that is there already is kept and the source is left alone. The source is never the object itself.
     */
    TAssetStoreStatus PutObject( const CORE::CString& sourceVfsPath, const CORE::CString& sha256, UInt64 sizeBytes, bool moveSource, CORE::CString& problem );

    /** Writes the document of a revision; the same content again is fine, other content for a stored revision is ALREADY_EXISTS. Sets documentDigest */
    TAssetStoreStatus WriteRevision( CAssetRevision& revision, CORE::CString& problem );
    TAssetStoreStatus ReadRevision( const CORE::CString& assetPath, Int64 revision, CAssetRevision& result ) const;
    TAssetStoreStatus RemoveRevision( const CORE::CString& assetPath, Int64 revision );

    /** Every revision document of the pack, with documentDigest set */
    TAssetStoreStatus ListRevisions( TRevisionVector& revisions ) const;

    /** Writes the document of a set, replacing an earlier one of the set */
    TAssetStoreStatus WriteSet( const CAssetRevisionSet& set, CORE::CString& problem );
    TAssetStoreStatus ReadSet( const CORE::CString& setId, CAssetRevisionSet& set ) const;
    TAssetStoreStatus RemoveSet( const CORE::CString& setId );
    TAssetStoreStatus ListSets( TSetVector& sets ) const;

    /** The journal marker of a set: its state and a copy of the set with the revisions it writes */
    TAssetStoreStatus WriteJournal( const CAssetRevisionSet& set, const CORE::CString& state, CORE::CString& problem );
    TAssetStoreStatus ReadJournal( const CORE::CString& setId, CORE::CString& state, CAssetRevisionSet& set ) const;
    TAssetStoreStatus RemoveJournal( const CORE::CString& setId );

    /** The ids of the sets that have a journal marker */
    void ListJournal( CORE::CString::StringVector& setIds ) const;

    /** The bytes and the number of the objects of the store: the room the revisions of the pack take (every revision is kept) */
    TAssetStoreStatus MeasureObjects( UInt64& bytes, UInt32& count ) const;

    private:

    bool LoadDocument( const CORE::CString& vfsPath, CORE::CDataNode& document, CORE::CString* digest ) const;
    bool StoreDocument( const CORE::CString& vfsPath, const CORE::CDataNode& document, bool overwrite, CORE::CString* digest ) const;

    CPackStorageLayout m_layout;
    CORE::CString m_root;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H ? */
