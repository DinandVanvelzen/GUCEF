/*
 *  AssetWorkbenchLib: the rig templates and clip candidates of the clip harvest of the asset store service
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

#ifndef ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H
#define ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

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
 *  What the workbench knows of the clip harvest of the asset store service, local or
 *  remote alike: the rig templates of the last harvest (the query harvest_templates, the summary first, the candidates of the
 *  selected template after), the selection, and the actions: start the job harvest-clips, and decide on the selected candidate
 *  (the write harvest_decide: accept, reject, tag, reset). Nothing is decided without a call of Decide().
 *
 *  A service in this process is asked on the calling thread; a remote one through its futures, which Update() takes in (one
 *  question at a time; another waits until it is answered). ChangedEvent tells that the lists, the selection or the status
 *  changed. No GUI: the form (CRigTemplatesForm) and the console show what it holds.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigTemplateHarvest : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent ChangedEvent;
    static const CORE::CEvent DecidedEvent;         /**< TCloneableString: the state after an applied decision; the clip of an accept is GetLastClip() */

    static void RegisterEvents( void );

    class ASSETWORKBENCHLIB_PUBLIC_CPP STemplate
    {
        public:

        CORE::CString id;
        CORE::CString profile;
        Float32 profileFit;
        bool customProfileSeed;
        UInt32 bones;
        UInt32 members;
        UInt32 candidates;
        UInt32 accepted;
        UInt32 rejected;
        CORE::CString representativePack;       /**< the title of the pack of the representative model */
        CORE::CString representativeResource;   /**< its path in the pack */
        CORE::CString representativeModel;      /**< the VFS path of its intermediate model (of the service) */

        STemplate( void );
    };
    typedef GUCEF::vector< STemplate > TTemplateVector;

    class ASSETWORKBENCHLIB_PUBLIC_CPP SSource
    {
        public:

        CORE::CString packTitle;
        CORE::CString resource;
        CORE::CString clip;                     /**< the VFS path of the clip file (of the service) */
        CORE::CString space;                    /**< role or skeleton */
        CORE::CString licence;                  /**< the name of the licence */
        bool noMachineLearning;

        SSource( void );
    };
    typedef GUCEF::vector< SSource > TSourceVector;

    class ASSETWORKBENCHLIB_PUBLIC_CPP SCandidate
    {
        public:

        CORE::CString id;
        CORE::CString name;
        Float32 duration;
        bool loop;
        CORE::CString rootMotion;
        CORE::CString proposedTag;
        CORE::CString state;                    /**< pending, accepted, rejected */
        CORE::CString::StringVector tags;
        CORE::CString clip;                     /**< the library clip of an accepted candidate */
        TSourceVector sources;

        SCandidate( void );

        /** The source whose clip a preview plays: a role space clip first, else the first; NULL without sources */
        const SSource* GetPreviewSource( void ) const;
    };
    typedef GUCEF::vector< SCandidate > TCandidateVector;

    CRigTemplateHarvest( void );
    virtual ~CRigTemplateHarvest() GUCEF_VIRTUAL_OVERRIDE;

    /** The service asked; NULL for none. Not owned */
    void SetService( ASSETSTORE::CIAssetStoreService* service );

    /** Takes in the answers of a remote service */
    void Update( void );

    /** Whether a question to the service waits for its answer */
    bool IsBusy( void ) const;

    /** Asks for the templates again, then the candidates of the selected one (the same id, else the first) */
    bool Refresh( CORE::CString& problem );

    /** Starts the job harvest-clips of the service; its progress is that of its job */
    bool StartHarvest( CORE::CString& message );

    const TTemplateVector& GetTemplates( void ) const;
    const TCandidateVector& GetCandidates( void ) const;
    bool IsHarvested( void ) const;
    const CORE::CString& GetProducedUtc( void ) const;
    const CORE::CString& GetClipsFolder( void ) const;

    /** Selects a template by its index or by its id (and asks for its candidates); false for none of that */
    bool SelectTemplate( UInt32 index );
    bool SelectTemplateById( const CORE::CString& idOrIndex );
    Int32 GetSelectedTemplate( void ) const;

    /** Selects a candidate of the selected template by its index, or by its id or a word of its name */
    bool SelectCandidate( UInt32 index );
    bool SelectCandidateByName( const CORE::CString& idOrName );
    Int32 GetSelectedCandidate( void ) const;
    const SCandidate* GetSelectedCandidateData( void ) const;
    const STemplate* GetSelectedTemplateData( void ) const;

    /**
     *  A decision on the selected candidate: "accept", "reject", "tag" or "reset". 'tags' empty keeps the tags it has (for
     *  accept the proposed one); 'source' -1 for the best source; 'mappingThreshold' below 0 for the default of the converter.
     */
    bool Decide( const CORE::CString& action, const CORE::CString::StringVector& tags, Int32 source, Float32 mappingThreshold, CORE::CString& message );

    /** The library clip of the last accept, empty when there was none */
    const CORE::CString& GetLastClip( void ) const;

    /** One line of the state, for the status line and the console */
    const CORE::CString& GetStatus( void ) const;

    /** A line per template and per candidate of the selected one, for the console */
    void Describe( CORE::CString::StringVector& lines ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EQuestion
    {
        QUESTION_NONE = 0   ,
        QUESTION_SUMMARY    ,
        QUESTION_TEMPLATE   ,
        QUESTION_DECIDE     ,
        QUESTION_START
    };

    bool AskSummary( CORE::CString& problem );
    bool AskTemplate( CORE::CString& problem );
    void TakeSummary( const ASSETSTORE::CAssetServiceDocument& answer );
    void TakeTemplate( const ASSETSTORE::CAssetServiceDocument& answer );
    void TakeDecision( ASSETSTORE::TAssetStoreStatus status, const ASSETSTORE::CAssetServiceDocument& answer );
    void SetStatus( const CORE::CString& status );

    CRigTemplateHarvest( const CRigTemplateHarvest& src );              /**< not implemented */
    CRigTemplateHarvest& operator=( const CRigTemplateHarvest& src );   /**< not implemented */

    ASSETSTORE::CIAssetStoreService* m_service;
    TTemplateVector m_templates;
    TCandidateVector m_candidates;
    Int32 m_selectedTemplate;
    Int32 m_selectedCandidate;
    CORE::CString m_wantedTemplate;
    CORE::CString m_wantedCandidate;
    bool m_harvested;
    CORE::CString m_producedUtc;
    CORE::CString m_clipsFolder;
    CORE::CString m_lastClip;
    CORE::CString m_status;
    EQuestion m_question;
    CORE::CFutureResult m_future;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGTEMPLATEHARVEST_H ? */
