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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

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
 *  A change set: one publication (or one make-current) of new revisions of assets of one pack, with the notes of its author.
 *  It names, per asset, the revision it was based on, the new revision it made and the path of the asset in the pack, and
 *  which of its assets were left in "needs-review" by the cook. The author fields are set by the service, never taken from a
 *  client; the notes are untrusted text, stored and shown, never interpreted.
 *
 *  The set id is "rs" and the first 20 hexadecimal characters of the SHA-256 of the pack id, the creation time and 64 random bits.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionSet : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::map< CORE::CString, Int64 > TRevisionMap;

    static const CORE::CString KindPublish;         /**< "publish" */
    static const CORE::CString KindMakeCurrent;     /**< "make-current" */
    static const CORE::CString KindRollback;        /**< "rollback": a rollback of the outputs of the pack made the revisions of the previous generation current again */
    static const CORE::CString StatePending;        /**< "pending" */
    static const CORE::CString StateCooking;        /**< "cooking" */
    static const CORE::CString StateApplied;        /**< "applied" */
    static const CORE::CString StateFailed;         /**< "failed" */
    static const CORE::CString AuthorOwner;         /**< "owner" */
    static const CORE::CString AuthorAgent;         /**< "agent" */
    static const UInt32 MaxNotesBytes = 4000;

    CORE::CString setId;
    CORE::CString packId;
    CORE::CString groupId;
    CORE::CString kind;
    CORE::CString state;
    CORE::CString authorKind;
    CORE::CString authorDevice;
    CORE::CString authorClient;
    CORE::CString authorCaller;
    CORE::CString notes;
    Int64 createdUtcMs;
    Int64 finishedUtcMs;
    Int64 appliedSequence;                       /**< the place of the set in the order in which the sets of the pack were applied, from 1 (CAssetRevisionStore::WriteSet()); 0: not applied */
    CORE::CString jobId;
    CORE::CString commandId;
    CORE::CString problem;
    CORE::CString reportPath;
    TRevisionMap baseRevisions;                  /**< asset id to the revision the new one was based on */
    TRevisionMap revisions;                      /**< asset id to the new revision */
    CORE::CString::StringMap assetPaths;         /**< asset id to the path of the asset in the pack */
    CORE::CString::StringSet needsReviewAssets;  /**< the assets whose new revision was left in "needs-review" */

    CAssetRevisionSet( void );
    virtual ~CAssetRevisionSet() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

    /** A new set id for the pack and the creation time */
    static CORE::CString MakeSetId( const CORE::CString& packId, Int64 createdUtcMs );

    /**
     *  The order of the sets of a pack in which they took effect: by appliedSequence (a set without one first), then by
     *  creation time and set id. The clock of the host does not decide between two applied sets
     */
    static bool IsAppliedBefore( const CAssetRevisionSet& a, const CAssetRevisionSet& b );

    /** Whether the text has the form of a set id: "rs" and 20 lower case hexadecimal characters */
    static bool IsValidSetId( const CORE::CString& setId );

    /**
     *  The notes as they are stored: control characters other than line feed and tab removed. False with the problem when
     *  what is left is empty or longer than MaxNotesBytes bytes
     */
    static bool CleanNotes( const CORE::CString& notes, CORE::CString& cleaned, CORE::CString& problem );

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

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */
