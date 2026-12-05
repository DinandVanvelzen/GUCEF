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

#ifndef GUCEF_ASSETSTORE_CASSETREVISION_H
#define GUCEF_ASSETSTORE_CASSETREVISION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H
#include "gucefASSETSTORE_CAssetRevisionEntry.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H ? */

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
 *  One revision of an asset: the complete set of its adjustment files (not a delta against its parent), the revision it was
 *  based on, the change set that made it and, for a revision that makes an earlier one current again, the revision whose
 *  entries it copies. Revision numbers count per asset from 1 and are never reused; revision 0 is the plain conversion of
 *  the original and has no document. The asset path is the path of the asset in its pack, which places the revision
 *  document in the revision store.
 *
 *  The state is not part of the document: it follows from the change sets (CAssetRevisionRecords). 'documentDigest' is the
 *  SHA-256 of the stored document as the revision store read or wrote it and is not serialised either.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevision : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CAssetRevisionEntry > TEntryVector;

    static const CORE::CString StatePending;        /**< "pending" */
    static const CORE::CString StateCooking;        /**< "cooking" */
    static const CORE::CString StateCurrent;        /**< "current" */
    static const CORE::CString StateSuperseded;     /**< "superseded" */
    static const CORE::CString StateFailed;         /**< "failed" */
    static const CORE::CString StateNeedsReview;    /**< "needs-review" */

    CORE::CString assetId;
    CORE::CString assetPath;
    CORE::CString packId;
    Int64 revision;
    Int64 parentRevision;
    CORE::CString setId;
    Int64 revertsTo;                             /**< -1: not a make-current revision */
    Int64 createdUtcMs;
    TEntryVector entries;
    CORE::CString state;                         /**< not serialised */
    CORE::CString documentDigest;                /**< not serialised */

    CAssetRevision( void );
    virtual ~CAssetRevision() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

    /** The entry with the key (CAssetRevisionEntry::GetEntryKey()), GUCEF_NULL when there is none */
    const CAssetRevisionEntry* FindEntry( const CORE::CString& entryKey ) const;

    /** The sum of the sizes of the entries that have content */
    UInt64 GetTotalBytes( void ) const;

    /** Whether the revision has at least one entry with content: a revision greater than 0 that adjusts the asset */
    bool HasContent( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETREVISION_H ? */
