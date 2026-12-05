/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#define GUCEF_PATCHER_CRELEASEPLANNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATE_H
#include "gucefPATCHER_CInstallState.h"
#define GUCEF_PATCHER_CINSTALLSTATE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The release planner (design section 6.3): a pure function from the target manifest, the install state, the scan of
 *  the install and the ownership policy to an ordered list of operations. No I/O, no threads, no clock: the same
 *  inputs give the same plan, in any order of the scan results or of the files of the manifest.
 *
 *  Operations:
 *  - KEEP: the file is there with the target content and attributes.
 *  - SET_ATTRIBUTES: the content is the target's, the executable bit or the attributes are not.
 *  - FETCH: the content is nowhere at hand; one fetch per distinct content in the plan.
 *  - LOCAL_COPY: the content is at hand: in a file of the install (SOURCE_INSTALL), at a location the caller knows
 *    (SOURCE_KNOWN_LOCAL: a cache, a backup), or in what an earlier FETCH of the same plan stages (SOURCE_STAGED_FETCH).
 *  - MOVE: the content is in a file of the product the target no longer wants there; it is renamed into place.
 *  - DELETE: a file of the product (it has a record in the install state) that the target does not have.
 *
 *  How a plan is carried out: first the preparation stages the content of every FETCH and LOCAL_COPY, reading the
 *  sources as the install is before anything changes (SOURCE_STAGED_FETCH after its fetch); then the apply step runs
 *  the list in order: every MOVE, every DELETE, the placement of the staged FETCH and LOCAL_COPY content, every
 *  SET_ATTRIBUTES. FETCH, LOCAL_COPY and MOVE place the target executable bit and attributes with the content. Within
 *  each of these phases the operations are sorted by path (byte order). Deleting the last file of a directory removes
 *  the directory, so a path that changes from directory to file, or back, is cleared by the DELETE phase before the
 *  placement phase needs it. A MOVE is planned only into a path that nothing blocks and that is not itself moved away,
 *  so the moves never depend on each other.
 *
 *  Ownership is respected: nothing of a protected component (a store-managed install, owner decision 7) is changed,
 *  moved or deleted, and no file without a record in the install state is ever moved or deleted. Where the target
 *  needs to change what may not be changed, the plan holds a conflict instead of an operation. Notices are
 *  situations the plan handles but the caller may want to report.
 *
 *  A scan result gives the digest of a file, or UnknownDigest (or nothing) when the scanner did not hash it; the
 *  verified digest of the install state record stands in for an unknown one when the size and modification time
 *  match the record. A file of unknown content is never a source and is replaced when the target has the path.
 *  A recorded file without a scan result is taken to exist with unknown content.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePlanner
{
    public:

    enum TOperationType
    {
        OPERATION_KEEP = 0          ,
        OPERATION_FETCH             ,
        OPERATION_LOCAL_COPY        ,
        OPERATION_MOVE              ,
        OPERATION_DELETE            ,
        OPERATION_SET_ATTRIBUTES
    };

    enum TSourceKind
    {
        SOURCE_NONE = 0             ,
        SOURCE_INSTALL              ,   /**< a file of the install, as it is before the apply step */
        SOURCE_KNOWN_LOCAL          ,   /**< a location from the known local digests of the caller */
        SOURCE_STAGED_FETCH             /**< the staged content of the FETCH at the source path */
    };

    enum TIssueKind
    {
        // conflicts: the target path gets no operation
        CONFLICT_PROTECTED_COMPONENT_DIFFERS = 0    ,   /**< a file of a protected component is missing or differs */
        CONFLICT_PROTECTED_COMPONENT_UNVERIFIED     ,   /**< a file of a protected component whose content is unknown */
        CONFLICT_PATH_OWNED_BY_PROTECTED            ,   /**< the path holds a file of a protected component */
        CONFLICT_PATH_BLOCKED_BY_UNOWNED            ,   /**< a file the product does not own is in the way (file versus directory) */
        CONFLICT_PATH_BLOCKED_BY_PROTECTED          ,   /**< a file of a protected component is in the way */
        CONFLICT_CASE_COLLISION_IN_MANIFEST         ,   /**< case insensitive target: target paths that are one file there */

        // notices: handled, for the record
        NOTICE_CASE_COLLISION_WITH_EXISTING             /**< case insensitive target: a file that differs only in case from a target path is that file; it is not deleted */
    };

    /** The digest of a scan result that was not hashed */
    static const CORE::CString UnknownDigest;

    struct GUCEF_PATCHER_EXPORT_CPP SScanResult
    {
        CORE::CString path;
        bool exists;
        UInt64 size;
        UInt64 modifiedUtc;                         /**< 0 when not known: then the record digest does not stand in */
        CORE::CString sha256;                       /**< 64 lower case hex digits, or UnknownDigest / empty */

        SScanResult( void );
        SScanResult( const CORE::CString& path, bool exists, UInt64 size, const CORE::CString& sha256, UInt64 modifiedUtc = 0 );
    };
    typedef GUCEF::vector< SScanResult > TScanResultVector;

    struct GUCEF_PATCHER_EXPORT_CPP SPolicy
    {
        CORE::CString::StringSet protectedComponents;           /**< component names nothing of which may be changed */
        CORE::CString::StringSet deselectedOptionalComponents;  /**< optional components that are not to be installed */
        CORE::CString::StringSet excludedComponents;            /**< components that are no part of this install: nothing of them is planned or protected; a file of one with a record in the install state is a file the target no longer has */
        bool caseInsensitiveTarget;                             /**< the install is on a case insensitive file system */

        SPolicy( void );

        /**
         *  Leaves out every component of the manifest the store owns: the policy of an install root that is a content root
         *  next to a store-managed install, which holds the components of the launcher only
         */
        void ExcludeStoreOwnedComponents( const CReleaseManifest& manifest );

        /** Whether the component is no part of the install: excluded, or optional and deselected */
        bool IsComponentLeftOut( const CReleaseComponent& component ) const;

        /** Protects every component of the manifest the store owns: the policy of a store-managed install */
        void ProtectStoreOwnedComponents( const CReleaseManifest& manifest );
    };

    struct GUCEF_PATCHER_EXPORT_CPP SOperation
    {
        TOperationType type;
        CORE::CString path;                         /**< the file the operation is about: the destination of FETCH, LOCAL_COPY and MOVE */
        CORE::CString component;
        CReleaseFileEntry entry;                    /**< the target entry; for DELETE the path, size and digest as recorded */
        TSourceKind sourceKind;
        CORE::CString sourcePath;                   /**< MOVE, LOCAL_COPY: the install path or known location */

        SOperation( void );
        bool operator==( const SOperation& other ) const;
    };
    typedef GUCEF::vector< SOperation > TOperationVector;

    struct GUCEF_PATCHER_EXPORT_CPP SIssue
    {
        TIssueKind kind;
        CORE::CString path;
        CORE::CString otherPath;                    /**< the other file involved, or the component of a protected file */
        CORE::CString component;                    /**< the target component of path, empty for none */

        SIssue( void );
        SIssue( TIssueKind kind, const CORE::CString& path, const CORE::CString& otherPath, const CORE::CString& component );
        bool operator==( const SIssue& other ) const;
    };
    typedef GUCEF::vector< SIssue > TIssueVector;

    struct GUCEF_PATCHER_EXPORT_CPP STotals
    {
        UInt64 fetchStoredBytes;                    /**< what the fetches transfer: the stored sizes of their blobs */
        UInt64 fetchContentBytes;                   /**< the decoded sizes of the fetched content */
        UInt64 localCopyBytes;
        UInt64 moveBytes;
        UInt32 keepCount;
        UInt32 fetchCount;
        UInt32 localCopyCount;
        UInt32 moveCount;
        UInt32 deleteCount;
        UInt32 setAttributesCount;

        STotals( void );
        bool operator==( const STotals& other ) const;
    };

    struct GUCEF_PATCHER_EXPORT_CPP SPlan
    {
        TOperationVector operations;
        TIssueVector conflicts;
        TIssueVector notices;
        STotals totals;

        SPlan( void );
        void Clear( void );
        bool HasConflicts( void ) const;
        bool operator==( const SPlan& other ) const;
    };

    /** Content digest to a location where a verified copy of that content is, outside the install */
    typedef GUCEF::map< CORE::CString, CORE::CString > TKnownDigestMap;

    /**
     *  Plans the way from what is installed to the target. False, with the reasons in the report, when the target
     *  manifest is not valid or the scan holds one path twice; the plan is empty then. A scan result or record of a
     *  path that is not a valid relative path is left alone
     */
    static bool Plan( const CReleaseManifest& target                ,
                      const CInstallState& installState             ,
                      const TScanResultVector& scanResults          ,
                      const SPolicy& policy                         ,
                      const TKnownDigestMap& knownLocalDigests      ,
                      SPlan& plan                                   ,
                      CReleaseValidationReport* report = GUCEF_NULL );

    /** The phase of an operation in the apply step: MOVE 0, DELETE 1, FETCH and LOCAL_COPY 2, SET_ATTRIBUTES 3, KEEP 4 */
    static UInt32 GetApplyPhase( TOperationType type );

    static const char* OperationTypeToString( TOperationType type );

    static const char* SourceKindToString( TSourceKind kind );

    static const char* IssueKindToString( TIssueKind kind );

    private:

    CReleasePlanner( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */
