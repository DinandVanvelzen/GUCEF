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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H
#define GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#include "gucefASSETSTORE_CAssetRevisionWriter.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H ? */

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
 *  Puts the current revisions of the assets of a pack in place: the intermediate entries as authored inputs beside the
 *  intermediate of their asset, where the converter reads them. The current revision of an asset is that of the last
 *  applied set that holds it (the documents of the revision store decide, as CAssetRevisionRecords::DeriveStates()), or
 *  the one a caller names for it (the revisions of a set that is being applied).
 *
 *  An entry file is copied out of the store beside its place and renamed over it, so a reader never sees half a file. The
 *  files that earlier revisions of the asset placed and its current revision does not have, and the files its entries
 *  remove, are deleted; a revision 0 that is current leaves the asset without adjustment files. The paths follow the rules
 *  of CAssetRevisionWriter::ResolveEntryPath(); a path they refuse is an error and nothing more is placed.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionMaterializer
{
    public:

    typedef CAssetRevisionSet::TRevisionMap TRevisionMap;
    typedef CAssetRevisionStore::TRevisionVector TRevisionVector;

    CAssetRevisionMaterializer( const CPackStorageLayout& layout                  ,
                                const CORE::CString& locationRoot                 ,
                                const CAssetAdjustmentKindTable& kinds            ,
                                const CAssetTargetTable& targets                  );

    /**
     *  Reads the revision store of the pack. 'overrides' (asset id to revision) takes the place of the applied sets for
     *  those assets; 0 stands for revision 0. NOT_FOUND when an override names a revision the store does not have. OK
     *  with no revisions for a pack without a revision store
     */
    TAssetStoreStatus Load( const TRevisionMap& overrides, CORE::CString& problem );

    /** Whether the store has a revision document for any asset of the pack */
    bool HasRevisions( void ) const;

    /** The current revisions above 0, with state current or needs-review */
    const TRevisionVector& GetCurrentRevisions( void ) const;

    /** Every revision document of the pack */
    const TRevisionVector& GetAllRevisions( void ) const;

    /** The current revision of the asset, GUCEF_NULL when it is at revision 0 */
    const CAssetRevision* FindCurrent( const CORE::CString& assetId ) const;

    /** The asset ids with a revision document, with the path of the asset in the pack */
    void GetAssets( CORE::CString::StringMap& assetPaths ) const;

    /**
     *  The path of the entry of the asset relative to the folder of its tier of the pack: "<folder of the asset>/<path>" in
     *  the intermediate, "<asset path without extension>/<path>" in the area of a target; after the path rules
     */
    TAssetStoreStatus GetTierPath( const CORE::CString& assetPath, const CAssetRevisionEntry& entry, CORE::CString& tierPath, CORE::CString& problem ) const;

    /** Copies the object of the store beside 'vfsPath' and renames it over it; the folders on the way are made */
    TAssetStoreStatus PlaceObject( const CORE::CString& sha256, UInt64 sizeBytes, const CORE::CString& vfsPath, CORE::CString& problem ) const;

    /**
     *  Places the intermediate entries of the current revisions in 'intermediateFolder' (the intermediate folder of the
     *  pack or a staged copy of it) for the assets whose path in the pack 'assetGlobs' selects (empty: all), and deletes the
     *  files of earlier revisions of those assets that the current ones do not have. A file that has the content already
     *  stays as it is. 'placed' and 'removed' count the files written and deleted
     */
    TAssetStoreStatus MaterializeIntermediate( const CORE::CString& intermediateFolder         ,
                                               const CORE::CString::StringVector& assetGlobs   ,
                                               UInt32& placed                                  ,
                                               UInt32& removed                                 ,
                                               CORE::CString& problem                          ) const;

    const CAssetRevisionStore& GetStore( void ) const;
    const CAssetAdjustmentKindTable& GetKinds( void ) const;
    const CAssetTargetTable& GetTargets( void ) const;

    private:

    CPackStorageLayout m_layout;
    CORE::CString m_locationRoot;
    const CAssetAdjustmentKindTable& m_kinds;
    const CAssetTargetTable& m_targets;
    CAssetRevisionWriter m_writer;
    CAssetRevisionStore m_store;
    TRevisionVector m_all;
    TRevisionVector m_current;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H ? */
