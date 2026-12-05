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

#ifndef GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H
#define GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H
#include "gucefASSETSTORE_CAssetRevisionMaterializer.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONMATERIALIZER_H ? */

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
 *  Applies the target entries of the current revisions (CAssetRevisionMaterializer) onto the cooked files of a target
 *  after a cook, whole files, in the cooked folder of each asset:
 *
 *  - an entry that replaces a file is applied when the SHA-256 of the cooked file is its base digest; a cooked file that
 *    differs or is not there withholds it ("base-changed", "base-missing");
 *  - an entry without a base digest adds a file, for a kind that adds files: it is written when the cook wrote no file of
 *    that name, else withheld ("cook-writes-file"); for another kind it is withheld ("no-base-digest");
 *  - an entry whose cooker is not the cooker of the target is withheld ("cooker-mismatch"); another cooker version with
 *    the same base digest is applied, the version is reported;
 *  - a material script ("*.material") must define the script names its base file defines ("script-name-mismatch").
 *
 *  A file that already has the content of its entry stays. A file an earlier revision of the asset added that its current
 *  revision does not have is deleted when it still has the content of that entry. An asset with a withheld entry needs
 *  review; the caller records it (CAssetRevisionWriter::RecordReviewState()).
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetTargetOverlay
{
    public:

    typedef CAssetRevisionStore::TRevisionVector TRevisionVector;

    static const CORE::CString ProblemTargetBaseChanged;    /**< "TARGET_BASE_CHANGED" */
    static const CORE::CString ProblemScriptNameMismatch;   /**< "SCRIPT_NAME_MISMATCH" */
    static const CORE::CString ReasonBaseChanged;           /**< "base-changed" */
    static const CORE::CString ReasonBaseMissing;           /**< "base-missing" */
    static const CORE::CString ReasonNoBaseDigest;          /**< "no-base-digest" */
    static const CORE::CString ReasonCookWritesFile;        /**< "cook-writes-file" */
    static const CORE::CString ReasonCookerMismatch;        /**< "cooker-mismatch" */
    static const CORE::CString ReasonScriptNameMismatch;    /**< "script-name-mismatch" */

    /** 'revisions' is loaded (CAssetRevisionMaterializer::Load()) and outlives the overlay */
    explicit CAssetTargetOverlay( const CAssetRevisionMaterializer& revisions );

    /**
     *  Applies the entries of the target 'targetId' of the current revisions onto 'cookedFolder' (the cooked folder of the
     *  target of the pack, or a staged copy of it) for the assets whose path in the pack 'assetGlobs' selects (empty: all).
     *  'cookCookerVersion' is the version of the cooker that cooked (-1: not known). 'report' gets "target", "applied",
     *  "withheld", "removed", "cookerVersion" and an array "withheldEntries" (assetId, assetPath, revision, entry, kind,
     *  reason, cookerVersion, cookCookerVersion, baseDigest, cookedDigest). 'needsReview' gets the assets with a withheld
     *  entry, 'reviewed' the other assets in scope that have revisions
     */
    TAssetStoreStatus Apply( const CORE::CString& targetId                  ,
                             const CORE::CString& cookedFolder              ,
                             const CORE::CString::StringVector& assetGlobs  ,
                             Int64 cookCookerVersion                        ,
                             CORE::CDataNode& report                        ,
                             CORE::CString::StringSet& needsReview          ,
                             CORE::CString::StringSet& reviewed             ,
                             CORE::CString& problem                         ) const;

    /**
     *  For entries applied without a cook: every entry of the target of the revisions that replaces a file must have its
     *  base in 'cookedFolder' now. FAILED with the problem code TARGET_BASE_CHANGED for the first that does not,
     *  INVALID_ARGUMENT with the problem code SCRIPT_NAME_MISMATCH for a material script that names other scripts than its base
     */
    TAssetStoreStatus CheckBases( const TRevisionVector& revisions           ,
                                  const CORE::CString& targetId              ,
                                  const CORE::CString& cookedFolder          ,
                                  CORE::CString& problemCode                 ,
                                  CORE::CString& problem                     ) const;

    /** The names of the "material <name>" definitions of a material script, quotes taken off */
    static void ReadScriptNames( const CORE::CString& text, CORE::CString::StringSet& names );

    /** Whether the entry defines the same material script names as its base; false with the difference */
    static bool HaveSameScriptNames( const CORE::CString& baseText, const CORE::CString& entryText, CORE::CString& problem );

    private:

    bool IsScript( const CAssetRevisionEntry& entry ) const;
    bool ReadText( const CORE::CString& vfsPath, CORE::CString& text ) const;

    const CAssetRevisionMaterializer& m_revisions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETTARGETOVERLAY_H ? */
