/*
 *  AssetConverterLib: the clip harvest from the packs of a store: rig templates and clip candidates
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

#ifndef ASSETCONVERTERLIB_CCLIPHARVESTER_H
#define ASSETCONVERTERLIB_CCLIPHARVESTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKINDEXOBSERVER_H
#include "AssetConverterLib_CIPackIndexObserver.h"
#define ASSETCONVERTERLIB_CIPACKINDEXOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKINDEXOBSERVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The clip harvest: the skeletons and clips that the conversions of the packs
 *  wrote to the intermediate (<stem>.gucskel.json, <stem>.clips/*.gucanim, listed by the pack index as resources of kind
 *  "animation-clip") are grouped into rig templates (CRigTemplateCatalogue), and every clip of a template becomes a clip
 *  candidate. Identical clips (the same content hash of the resampled curves) of several packs are one candidate with
 *  every source; each source carries the licence of its pack. Original files are never read.
 *
 *  Harvest() writes the document "rig-templates.json" (format "gucef.rigTemplates"). It is incremental: per pack the
 *  document keeps the generation of the pack index (its document hash) and what was read of the pack; a pack whose
 *  generation is the same is not read again (only its skeleton files, which are small, to build the templates).
 *
 *  Decide() carries out a decision on a candidate: accept bakes the clip to role space (CRetargeter, with the mapping
 *  file of the source skeleton or else the proposal of the auto mapper when it reaches the threshold) and writes it as a
 *  ".gucanim" clip of the library below the clips folder, "<profile>/<tag path>/<name>.gucanim", with its tags, its
 *  licence and its provenance; reject, tag and reset only change the decision. The decisions are a document of their
 *  own ("gucef.rigTemplateDecisions", keyed by candidate id), so a harvest that runs again keeps them. Nothing is ever
 *  accepted without a call to Decide().
 *
 *  The harvester takes the paths it is given: where they are in a store is decided by the store (CPackStorageLayout).
 *  Runs on the calling thread; Harvest() reports progress and takes cancellation through the observer. Decide() is not
 *  safe to run at the same time for the same decisions document: the caller serialises it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CClipHarvester
{
    public:

    static const CORE::CString FormatId;            /**< "gucef.rigTemplates" */
    static const CORE::CString DecisionsFormatId;   /**< "gucef.rigTemplateDecisions" */
    static const UInt32 Version = 1;                /**< raised whenever the document of the same packs changes */

    static const CORE::CString ActionAccept;        /**< "accept" */
    static const CORE::CString ActionReject;        /**< "reject" */
    static const CORE::CString ActionTag;           /**< "tag" */
    static const CORE::CString ActionReset;         /**< "reset" */

    static const CORE::CString StatePending;        /**< "pending" */
    static const CORE::CString StateAccepted;       /**< "accepted" */
    static const CORE::CString StateRejected;       /**< "rejected" */

    /** A pack to harvest, as the store knows it */
    class ASSETCONVERTERLIB_PUBLIC_CPP SPack
    {
        public:

        CORE::CString packId;
        CORE::CString title;
        CORE::CString indexPath;                    /**< VFS path of the pack index document; its folder is the intermediate folder of the pack */
        CORE::CString generation;                   /**< the document hash of the pack index */
        CORE::CString licenceId;
        CORE::CString licenceName;
        CORE::CString licenceClass;
        CORE::CString::StringVector restrictions;   /**< the restriction flags of the licence of the pack, "noMachineLearning" among them */

        SPack( void );
    };
    typedef GUCEF::vector< SPack > TPackVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SHarvestResult
    {
        public:

        UInt32 packs;
        UInt32 packsRead;                           /**< read: new or of another generation */
        UInt32 packsReused;                         /**< of the same generation: taken from the previous document */
        UInt32 packsFailed;
        UInt32 packsWithoutClips;
        UInt32 members;                             /**< skeletons with clips */
        UInt32 templates;
        UInt32 candidates;
        UInt32 clips;
        UInt32 clipsFailed;
        bool cancelled;
        CORE::CString::StringVector problems;

        SHarvestResult( void );
        void Serialize( CORE::CDataNode& node ) const;
        CORE::CString ToSummaryText( void ) const;
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SDecision
    {
        public:

        CORE::CString action;                       /**< accept, reject, tag, reset */
        CORE::CString candidateId;
        CORE::CString templateId;                   /**< may be empty: the first template with the candidate */
        Int32 source;                               /**< accept: the index of the source, -1 for the best (a role space clip, else the first) */
        CORE::CString::StringVector tags;           /**< accept and tag: the tag paths, empty for those proposed */
        CORE::CString name;                         /**< accept: the name of the clip, empty for that of the candidate */
        Float32 mappingThreshold;                   /**< accept of a skeleton space clip without mapping file: the least confidence of the proposal */
        CORE::CString principal;                    /**< who decided */

        SDecision( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SDecisionResult
    {
        public:

        CORE::CString state;                        /**< the state after the decision (pending, accepted, rejected) */
        CORE::CString clipPath;                     /**< accept: the VFS path of the library clip */
        CORE::CString profileId;                    /**< accept: the profile of the role space clip */
        CORE::CString::StringVector tags;
        CORE::CString sourceClip;                   /**< accept: the VFS path of the clip that was baked */
        CORE::CString message;
        bool applied;                               /**< false for a preview */

        SDecisionResult( void );
        void Serialize( CORE::CDataNode& node ) const;
    };

    CClipHarvester( void );
    ~CClipHarvester();

    /**
     *  Harvests the packs and writes the document to 'templatesPath' (atomically). The previous document at that path,
     *  if any, is the cache of the packs whose generation is the same. 'observer' may be NULL.
     *  @return false when the document cannot be written or the run was cancelled (nothing is written then)
     */
    bool Harvest( const TPackVector& packs                 ,
                  const CORE::CString& templatesPath       ,
                  CIPackIndexObserver* observer            ,
                  SHarvestResult& result                   );

    /**
     *  A decision on a candidate of the document at 'templatesPath'; without 'apply' only what it would do (nothing is
     *  written). An accepted candidate is written below 'clipsFolder'; the decision goes into the document at 'decisionsPath'.
     */
    static bool Decide( const SDecision& decision              ,
                        const CORE::CString& templatesPath     ,
                        const CORE::CString& decisionsPath     ,
                        const CORE::CString& clipsFolder       ,
                        bool apply                             ,
                        SDecisionResult& result                ,
                        CORE::CString& problem                 );

    /** The content hash of a candidate as its id: 16 hexadecimal characters */
    static CORE::CString MakeCandidateId( UInt64 contentHash );

    /** Loads a JSON document of the VFS; false when it is not there or cannot be parsed */
    static bool LoadDocument( const CORE::CString& vfsPath, CORE::CDataNode& document );

    /** Stores a JSON document in the VFS as a whole or not at all */
    static bool StoreDocument( const CORE::CString& vfsPath, const CORE::CDataNode& document );

    private:

    CClipHarvester( const CClipHarvester& src );              /**< not implemented */
    CClipHarvester& operator=( const CClipHarvester& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CCLIPHARVESTER_H ? */
