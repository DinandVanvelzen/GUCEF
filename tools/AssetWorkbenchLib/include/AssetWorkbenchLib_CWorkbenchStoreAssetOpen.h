/*
 *  AssetWorkbenchLib: the open of an asset of the store in the session, converted first when it needs to be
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H
#define ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILESET_H
#include "gucefASSETSTORE_CAssetFileSet.h"
#define GUCEF_ASSETSTORE_CASSETFILESET_H
#endif /* GUCEF_ASSETSTORE_CASSETFILESET_H ? */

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

class CWorkbenchShell;
class CWorkbenchAutomation;

/**
 *  One open of a store asset, of the service of this process or of a remote one, carried over turns of the main thread; nothing
 *  waits. A model without a converted file is converted first by the service (asset_regenerate_intermediate) when the request
 *  asks for it. The files of a remote store come into the block cache through the sources page, as an open of a person does,
 *  and the views open them from there. The open has worked only when the views show the very file that was asked for, so that
 *  what a picture shows is what the licence of the asset was asked about.
 *
 *  What is opened (stage "intermediate") unless the original is asked for: the converted file when it is of the kind the
 *  original is (a model file of a model, a scene of a scene). Where the converted file of a model is something else, such as
 *  the cooked scene of the store, the glTF the converter keeps in the intermediate area at the path of the asset, so that the
 *  session works on a model: its skeleton, its rig edits and its clips. A model that has no such file, and stage "source",
 *  open the original; the preference for cooked output is off while those two are opened. Stage "cooked" opens the file of
 *  the cooked area that the catalogue names for the asset (its scene or mesh), and fails when the asset was not cooked.
 *  A cooked scene that is one skinned mesh is followed by that mesh, so that the views show the model with the animations
 *  of its cooked skeleton and the clip tools play them; the documents of the original are not read for it, so what plays
 *  is what was cooked.
 *
 *  Update(), Cancel() and the readers belong to the main thread. The request is made on any thread (it is kept as a data node
 *  between the thread that asks the service and the main thread).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchStoreAssetOpen
{
    public:

    enum EState
    {
        STATE_RUNNING = 0 ,
        STATE_OPENED      ,
        STATE_FAILED
    };

    /** A file of the service the open can show */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SCandidate
    {
        public:

        CORE::CString path;                 /**< in the VFS of the service */
        CORE::CString stage;                /**< "intermediate", "cooked" or "source" */
        bool converted;                     /**< it stands for the original of the asset */
        bool model;                         /**< shown as the model it is, never from cooked output */

        SCandidate( void );
    };

    class ASSETWORKBENCHLIB_PUBLIC_CPP SRequest
    {
        public:

        CORE::CString assetId;
        bool sourceStage;                   /**< the original is asked for, not the converted file */
        bool cookedStage;                   /**< the cooked file is asked for; nothing else stands in for it */
        bool convertIfNeeded;
        CORE::CString caller;               /**< who asks, for the record of a conversion */
        Int64 revision;                     /**< the current revision of the asset when it was asked, -1 unknown */
        ASSETSTORE::CAssetFileSet files;

        SRequest( void );

        void Save( CORE::CDataNode& node ) const;
        bool Load( const CORE::CDataNode& node );

        /** Whether the converted file asked for is not there and the service can make it */
        bool NeedsConversion( void ) const;

        /** Whether one of the files the request can open is there, or a conversion can make one */
        bool CanOpen( void ) const;

        /** What can be opened, the best first; false when no file is there */
        bool GetCandidates( GUCEF::vector< SCandidate >& candidates ) const;
    };

    CWorkbenchStoreAssetOpen( const SRequest& request, const ASSETSTORE::TAssetStoreServicePtr& service );

    /**
     *  Splits the path of an original of a pack of a store ("<location>/original/<site>/<pack>/<asset path>") by the layout
     *  alone, for a path of a service whose files this process does not have. False for a path of another form
     */
    static bool SplitOriginalPath( const CORE::CString& vfsPath, CORE::CString& locationRoot, CORE::CString& packFolder, CORE::CString& assetPath );

    /**
     *  The paths where a file that a cooked scene names can be, the nearest first: a cooked scene names its mesh either
     *  beside itself or from a folder above it, the root of the cooked output
     */
    static void ListSceneResourcePaths( const CORE::CString& scenePath, const CORE::CString& resourceName, CORE::CString::StringVector& paths );

    ~CWorkbenchStoreAssetOpen();

    /** The VFS path the views will show, as it can be told before the files are there; empty when it cannot be told */
    CORE::CString GetExpectedPath( CWorkbenchShell& shell ) const;

    EState Update( CWorkbenchShell& shell, CWorkbenchAutomation& automation );

    /** Stops the conversion job and the fetch that run */
    void Cancel( CWorkbenchShell& shell );

    const SRequest& GetRequest( void ) const;

    /** Whether the views were asked to show the file: they are not what they were before */
    bool HasTouchedViews( void ) const;

    const CORE::CString& GetOpenedPath( void ) const;

    /** "intermediate", "cooked" or "source": what was opened */
    const CORE::CString& GetStage( void ) const;

    const CORE::CString& GetErrorCode( void ) const;
    const CORE::CString& GetProblem( void ) const;

    /** Whether a conversion was asked of the service; its job, its state ("running", "completed", "failed") and what it said */
    bool HasConverted( void ) const;
    const CORE::CString& GetConversionJobId( void ) const;
    const CORE::CString& GetConversionState( void ) const;
    const CORE::CString& GetConversionMessage( void ) const;

    /** What the open does now, for the progress of a job */
    CORE::CString GetProgressNote( void ) const;

    private:

    enum EPhase
    {
        PHASE_START = 0          ,
        PHASE_CONVERT_STARTING   ,
        PHASE_CONVERTING         ,
        PHASE_REFRESHING         ,
        PHASE_OPEN               ,
        PHASE_FETCHING           ,
        PHASE_SETTLING           ,
        PHASE_ENDED
    };

    CWorkbenchStoreAssetOpen( const CWorkbenchStoreAssetOpen& src );
    CWorkbenchStoreAssetOpen& operator=( const CWorkbenchStoreAssetOpen& src );

    EState Fail( const CORE::CString& code, const CORE::CString& problem );
    /** The next candidate when there is one, else the failure */
    EState FailCandidate( CWorkbenchShell& shell, const CORE::CString& code, const CORE::CString& problem );
    void HoldCookedPreference( CWorkbenchShell& shell, bool hold );
    void StartConversion( void );
    EState Open( CWorkbenchShell& shell, CWorkbenchAutomation& automation );
    EState Settle( CWorkbenchShell& shell );
    /** For a cooked scene of one skinned mesh: opens the mesh in its place; false when the shown file is another thing */
    bool OpenSkinnedMeshOfScene( CWorkbenchShell& shell );

    private:

    SRequest m_request;
    ASSETSTORE::TAssetStoreServicePtr m_service;
    EPhase m_phase;
    EState m_state;
    CORE::CFutureResult m_future;
    UInt64 m_askedMs;                       /**< when the service was asked last */
    UInt32 m_refreshes;
    UInt32 m_ticket;                        /**< of the remote open of the sources page */
    UInt64 m_quietSinceMs;
    UInt64 m_settleSinceMs;
    bool m_skinnedMeshOpened;           /**< the mesh of a cooked scene is opened in its place */
    bool m_touchedViews;
    GUCEF::vector< SCandidate > m_candidates;
    size_t m_candidate;
    CWorkbenchShell* m_preferenceHeld;      /**< the shell whose preference for cooked output is off for the open */
    CORE::CString m_openedPath;
    CORE::CString m_stage;
    CORE::CString m_errorCode;
    CORE::CString m_problem;
    CORE::CString m_conversionJobId;
    CORE::CString m_conversionState;
    CORE::CString m_conversionMessage;
};

typedef CORE::CTSharedPtr< CWorkbenchStoreAssetOpen, MT::CMutex > TWorkbenchStoreAssetOpenPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTOREASSETOPEN_H ? */
