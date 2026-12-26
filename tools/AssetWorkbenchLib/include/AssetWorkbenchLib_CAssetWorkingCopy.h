/*
 *  AssetWorkbenchLib: the working copy of one store asset: its adjustment files that are not published yet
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

#ifndef ASSETWORKBENCHLIB_CASSETWORKINGCOPY_H
#define ASSETWORKBENCHLIB_CASSETWORKINGCOPY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISION_H
#include "gucefASSETSTORE_CAssetRevision.h"
#define GUCEF_ASSETSTORE_CASSETREVISION_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISION_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The manifest of the working copy of one asset of a store pack (working.json in its folder, CAssetWorkingCopyStore): which
 *  service and asset it is of, the revision of the asset it is based on with the entries of that revision, and the entries the
 *  copy holds now. The files of the entries are in the folder of the copy below intermediate/<relativePath> and
 *  target/<targetId>/<relativePath>, those of the base below base/. A revision holds the complete set of adjustment files of
 *  its asset: an entry of the base the copy does not hold is removed by a publication.
 *
 *  The service key says which service the asset is of ("local", or the remote service); the service path is the path of the
 *  asset in the VFS of that service. The pack and asset ids and the base are known once the service answered; a base of -1 is
 *  not known yet (the copy was made while the service could not be asked).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAssetWorkingCopy : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString StateEditing;        /**< "editing" */
    static const CORE::CString StatePublishing;     /**< "publishing": a change set of the copy is with the service, its job has not ended */
    static const CORE::CString ChangeNew;           /**< "new" */
    static const CORE::CString ChangeModified;      /**< "modified" */
    static const CORE::CString ChangeRemoved;       /**< "removed" */

    /** An entry of the copy and when it was written */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SFile
    {
        public:

        ASSETSTORE::CAssetRevisionEntry entry;
        Int64 modifiedMs;

        SFile( void );
    };
    typedef GUCEF::vector< SFile > TFileVector;

    /** An entry that differs from the base */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SChange
    {
        public:

        CORE::CString entryKey;
        CORE::CString kind;
        CORE::CString tier;
        CORE::CString targetId;
        CORE::CString relativePath;
        CORE::CString change;               /**< ChangeNew, ChangeModified or ChangeRemoved */
        CORE::CString sha256;               /**< empty for a removed entry */
        UInt64 sizeBytes;
        CORE::CString baseSha256;           /**< empty for a new entry */
        UInt64 baseSizeBytes;
        Int64 modifiedMs;

        SChange( void );
    };
    typedef GUCEF::vector< SChange > TChangeVector;

    CORE::CString serviceKey;
    CORE::CString servicePath;
    CORE::CString assetPath;                /**< the path of the asset in its pack */
    CORE::CString packId;
    CORE::CString assetId;
    Int64 baseRevision;                     /**< -1: not known yet */
    Int64 openedRevision;                   /**< the current revision when the content the copy was made from was read: the base it takes; -1: not noted */
    bool identityUnchecked;                 /**< a copy without changes was changed again: whether the service still has its asset id is to be asked */
    ASSETSTORE::CAssetRevision::TEntryVector baseEntries;
    TFileVector files;
    CORE::CString state;
    CORE::CString setId;                    /**< the change set of the last publication */
    CORE::CString jobId;
    ASSETSTORE::CAssetRevision::TEntryVector publishedEntries;     /**< the entries the last publication sent */
    Int64 publishedRevision;                /**< the revision the last publication made, 0 for none */
    CORE::CString problem;                  /**< why the last publication failed */
    Int64 createdMs;
    Int64 modifiedMs;

    CAssetWorkingCopy( void );

    virtual ~CAssetWorkingCopy() GUCEF_VIRTUAL_OVERRIDE;

    void Clear( void );

    /** The file name of the asset without its extension: "{stem}" of the placements of the kind table */
    CORE::CString GetAssetStem( void ) const;

    const SFile* FindFile( const CORE::CString& entryKey ) const;
    SFile* FindFile( const CORE::CString& entryKey );

    const ASSETSTORE::CAssetRevisionEntry* FindBaseEntry( const CORE::CString& entryKey ) const;

    /** Puts the entry in, in the place of one with the same key */
    void SetFile( const ASSETSTORE::CAssetRevisionEntry& entry, Int64 nowMs );

    /** Takes the entry out; false when the copy has none of that key */
    bool RemoveFile( const CORE::CString& entryKey );

    /** The entries that differ from the base, in the order of the copy, then the removed ones in the order of the base */
    void GetChanges( TChangeVector& changes ) const;

    bool HasChanges( void ) const;

    /** The bytes of the entries the copy holds */
    UInt64 GetTotalBytes( void ) const;

    /** The entries of the copy as the entries of a revision */
    void GetEntries( ASSETSTORE::CAssetRevision::TEntryVector& entries ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

typedef GUCEF::vector< CAssetWorkingCopy > TAssetWorkingCopyVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CASSETWORKINGCOPY_H ? */
