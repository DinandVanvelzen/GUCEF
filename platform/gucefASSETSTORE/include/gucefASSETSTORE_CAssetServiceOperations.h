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

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  The names of the operations of the asset store service (CIAssetStoreService), one per method, in the form
 *  "<group>/<method>" of the method groups of the service. They are the operation of a
 *  CAssetServiceCall (the asynchronous forms and a remote transport carry them), the names a recording service keeps
 *  and the method names of the remote contract.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetServiceOperations
{
    public:

    // Info
    static const CORE::CString GetServiceInfo;              /**< "Info/GetServiceInfo" */
    static const CORE::CString GetCatalogueChanges;         /**< "Info/GetCatalogueChanges" */

    // Catalogue
    static const CORE::CString Search;                      /**< "Catalogue/Search" */
    static const CORE::CString Suggest;                     /**< "Catalogue/Suggest" */
    static const CORE::CString GetVocabulary;               /**< "Catalogue/GetVocabulary" */
    static const CORE::CString GetPack;                     /**< "Catalogue/GetPack" */
    static const CORE::CString GetAssets;                   /**< "Catalogue/GetAssets" */
    static const CORE::CString GetAsset;                    /**< "Catalogue/GetAsset" */
    static const CORE::CString GetRelations;                /**< "Catalogue/GetRelations" */
    static const CORE::CString GetIngestHistory;            /**< "Catalogue/GetIngestHistory" */
    static const CORE::CString GetSavedSearches;            /**< "Catalogue/GetSavedSearches" */
    static const CORE::CString SaveSearch;                  /**< "Catalogue/SaveSearch" */
    static const CORE::CString DeleteSavedSearch;           /**< "Catalogue/DeleteSavedSearch" */
    static const CORE::CString RunSavedSearch;              /**< "Catalogue/RunSavedSearch" */
    static const CORE::CString GetAssetFileSet;             /**< "Catalogue/GetAssetFileSet" */
    static const CORE::CString GetLicence;                  /**< "Catalogue/GetLicence" */
    static const CORE::CString GetPackIndex;                /**< "Catalogue/GetPackIndex": the pack index of a pack (identity, profile, licence flags, counts, groups, index key, state) */
    static const CORE::CString GetResourceGroups;           /**< "Catalogue/GetResourceGroups": the group summaries of the pack index of a pack */
    static const CORE::CString GetResources;                /**< "Catalogue/GetResources": a page of the resources of a pack index, of a group or sub-group */
    static const CORE::CString FindPackOfPath;              /**< "Catalogue/FindPackOfPath": the pack that holds a VFS path of the storage locations of the service */

    // Curation
    static const CORE::CString UpdatePackMetadata;          /**< "Curation/UpdatePackMetadata" */
    static const CORE::CString SetClassification;           /**< "Curation/SetClassification" */
    static const CORE::CString SetCategoryMapping;          /**< "Curation/SetCategoryMapping" */
    static const CORE::CString RemoveCategoryMapping;       /**< "Curation/RemoveCategoryMapping" */
    static const CORE::CString SetSynonym;                  /**< "Curation/SetSynonym" */
    static const CORE::CString SetCategoryRule;             /**< "Curation/SetCategoryRule" */
    static const CORE::CString RemoveCategoryRule;          /**< "Curation/RemoveCategoryRule" */
    static const CORE::CString CountRuleMatches;            /**< "Curation/CountRuleMatches" */
    static const CORE::CString Reclassify;                  /**< "Curation/Reclassify" */
    static const CORE::CString RemovePack;                  /**< "Curation/RemovePack" */
    static const CORE::CString SetAssetTags;                /**< "Curation/SetAssetTags": adds and removes tags of an asset in the catalogue */

    // Thumbnails
    static const CORE::CString GetThumbnails;               /**< "Thumbnails/Get" */
    static const CORE::CString PutThumbnail;                /**< "Thumbnails/Put" */
    static const CORE::CString GetMissingThumbnails;        /**< "Thumbnails/GetMissing" */

    // Files
    static const CORE::CString BeginUpload;                 /**< "Files/BeginUpload" */
    static const CORE::CString BeginUploadFiles;            /**< "Files/BeginUploadFiles": an upload with its file list (paths, sizes, SHA-256 digests) */
    static const CORE::CString WriteUploadBlock;            /**< "Files/WriteUpload" */
    static const CORE::CString QueryUpload;                 /**< "Files/QueryUpload" */
    static const CORE::CString CommitUpload;                /**< "Files/CommitUpload" */
    static const CORE::CString AbortUpload;                 /**< "Files/AbortUpload" */

    // Locations
    static const CORE::CString GetLocations;                /**< "Locations/List" */
    static const CORE::CString RefreshLocationStates;       /**< "Locations/Refresh" */
    static const CORE::CString RelocateLocation;            /**< "Locations/Relocate" */
    static const CORE::CString VerifyLocation;              /**< "Locations/Verify" */

    // Ingest
    static const CORE::CString Ingest;                      /**< "Ingest/Ingest" */
    static const CORE::CString ResumeIngest;                /**< "Ingest/Resume" */
    static const CORE::CString GetPendingIngests;           /**< "Ingest/ListPending" */
    static const CORE::CString ListImportRoots;             /**< "Ingest/ListImportRoots" */
    static const CORE::CString SetSourcePolicy;             /**< "Ingest/SetSourcePolicy" */

    // Jobs
    static const CORE::CString ListJobs;                    /**< "Jobs/List" */
    static const CORE::CString GetJob;                      /**< "Jobs/Get" */
    static const CORE::CString ControlJob;                  /**< "Jobs/Control" */
    static const CORE::CString GetJobResult;                /**< "Jobs/GetResult" */

    // Stores
    static const CORE::CString ListStores;                  /**< "Stores/List" */
    static const CORE::CString QueryLibrary;                /**< "Stores/QueryLibrary" */
    static const CORE::CString GetStoreItem;                /**< "Stores/GetItem" */
    static const CORE::CString EnqueueDownload;             /**< "Stores/EnqueueDownload" */

    // SignIn
    static const CORE::CString BeginSignIn;                 /**< "SignIn/Begin" */
    static const CORE::CString AnswerPrompt;                /**< "SignIn/Answer" */
    static const CORE::CString ImportWebSession;            /**< "SignIn/ImportSession": a secret, on the secret method only */
    static const CORE::CString CancelSignIn;                /**< "SignIn/Cancel" */
    static const CORE::CString SignOut;                     /**< "SignIn/SignOut" */
    static const CORE::CString GetSignInPrompts;            /**< "SignIn/ListPrompts" */

    // Conversion
    static const CORE::CString RequestConversion;           /**< "Conversion/Request" */
    static const CORE::CString RequestExport;               /**< "Conversion/Export" */

    // Pipeline
    static const CORE::CString RunPipelineQuery;            /**< "Pipeline/Query" */
    static const CORE::CString ApplyPipelineChange;         /**< "Pipeline/ApplyChange" */
    static const CORE::CString StartPipelineJob;            /**< "Pipeline/StartJob" */
    static const CORE::CString RenderSheet;                 /**< "Pipeline/RenderSheet" */

    // LocalCopy
    static const CORE::CString RequestLocalCopy;            /**< "LocalCopy/Request" */
    static const CORE::CString SetOfflinePin;               /**< "LocalCopy/SetOfflinePin" */

    // Admin
    static const CORE::CString UnlockKeyring;               /**< "Admin/UnlockKeyring" */
    static const CORE::CString LockKeyring;                 /**< "Admin/LockKeyring" */
    static const CORE::CString GetAuditRecords;             /**< "Admin/GetAuditRecords" */
    static const CORE::CString ReindexFromStorage;          /**< "Admin/ReindexFromStorage" */
    static const CORE::CString GetResourceStatus;           /**< "Admin/GetResourceStatus" */

    // Sync (the library sync; its runs are the pipeline job "sync-library")
    static const CORE::CString GetSyncMarks;                /**< "Sync/GetMarks": a page of the ignore and pin marks of a store */
    static const CORE::CString SetSyncMarks;                /**< "Sync/SetMarks": sets or removes marks of items of a store */
    static const CORE::CString GetSyncProfile;              /**< "Sync/GetProfile": the sync profile of a store, the defaults when none was set */
    static const CORE::CString SetSyncProfile;              /**< "Sync/SetProfile": replaces the sync profile of a store */

    // Settings (the run-time settings of the service)
    static const CORE::CString DescribeSettings;            /**< "Settings/Describe": the settings the caller may read, their values and whether changes are allowed */
    static const CORE::CString SetSettings;                 /**< "Settings/Set": changes settings, all or none */
    static const CORE::CString ResetSettings;               /**< "Settings/Reset": settings back to the value of the site settings */

    // Revisions (the adjusted revisions of assets and their change sets)
    static const CORE::CString PublishRevision;             /**< "Revisions/PublishRevision": preview or apply a change set of new revisions of assets of a pack */
    static const CORE::CString GetAssetRevisions;           /**< "Revisions/GetAssetRevisions": a page of the revisions of an asset, newest first */
    static const CORE::CString GetRevisionSet;              /**< "Revisions/GetRevisionSet": a change set with its revisions and the state of its job */
    static const CORE::CString GetRevisionFile;             /**< "Revisions/GetRevisionFile": a range of the content of a file of a revision */
    static const CORE::CString SetCurrentRevision;          /**< "Revisions/SetCurrentRevision": preview or apply making an earlier revision of assets current again */

    /** Whether the operation changes something and carries a command id */
    static bool IsMutation( const CORE::CString& operation );

    /** Whether the operation is one of this list */
    static bool IsKnown( const CORE::CString& operation );

    /** Every operation of this list */
    static void GetKnown( CORE::CString::StringSet& operations );

    /** Whether the operation is one of the group Revisions */
    static bool IsRevisionOperation( const CORE::CString& operation );

    /**
     *  Whether a server carries the operation out only when its service information lists it: the group Revisions and
     *  the operations that came after the list (SetAssetTags); a server without the list, or without the operation in
     *  it, is not asked
     */
    static bool NeedsListedOperation( const CORE::CString& operation );

    private:

    CAssetServiceOperations( void );    /**< not implemented: names only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */
