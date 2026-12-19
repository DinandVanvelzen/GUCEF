/*
 *  AssetWorkbenchLib: taking a photo without blocking the interface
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_GUI_CACTIVITYSERVICE_H
#include "gucefGUI_CActivityService.h"
#define GUCEF_GUI_CACTIVITYSERVICE_H
#endif /* GUCEF_GUI_CACTIVITYSERVICE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H
#include "AssetWorkbenchLib_CPhotoboothCapture.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMOTIONSTAGE_H
#include "AssetWorkbenchLib_CPhotoboothMotionStage.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMOTIONSTAGE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMOTIONSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H
#include "AssetWorkbenchLib_CPhotoboothShot.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#include "AssetWorkbenchLib_CPhotoboothControl.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchJobRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHJOBREGISTRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CModelView;
class CPhotoboothTaskData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Takes one photo at a time (as CAssetLoader opens one asset). Begin() checks the request, freezes the scene and starts an
 *  operation of the activity service (cancellable, with progress) and, with a registry, a job. Update(), called every frame on
 *  the thread of the renderer, renders one tile per call while fewer than the tiles allowed in flight are being processed by
 *  tasks of a thread pool; after the last tile the scene is given back and one finishing task assembles the picture, makes the
 *  mask and the mip levels, encodes and writes the files. PhotoTakenEvent follows, and GetLastResult() says what came of it.
 *
 *  Progress: rendering 40 %, processing 30 %, finishing 30 %. A cancel (Cancel(), the activity service, the job registry) stops
 *  the photo as long as no file was written; a photo is either absent or complete.
 *
 *  Settings with a motion give an animated photo: the same steps with the tiles of every frame of every direction, which the stage
 *  shows one after the other (CPhotoboothMotionStage) for one camera. A picture is let go of when the sizes that are written have
 *  been made from it, and the finishing task writes the clips and the sheets.
 *
 *  Run() is the synchronous form for the command line and the tests: the same steps on the calling thread.
 *  Nothing here waits for another thread, except the destructor, which waits for the tasks it started.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothJob : public CORE::CObservingNotifier
{
    public:

    /** A photo of Begin() is over: GetLastResult() */
    static const CORE::CEvent PhotoTakenEvent;

    static void RegisterEvents( void );

    static const CORE::CString ThreadPoolName;      /**< "AssetWorkbenchPhotobooth" */

    static const UInt32 DefaultMaxTilesInFlight = 2;
    static const UInt32 DefaultStitchBudgetMiB = 2048;

    /**
     *  The view of the model that the stage shows (not owned, NULL for none; it has to outlive the photos): an animated photo plays
     *  its clips and frames its vertices. A still does not need it
     */
    void SetModelView( CModelView* model );

    enum EPhase
    {
        PHASE_IDLE = 0      ,
        PHASE_RENDERING     ,   /**< the scene is frozen, tiles are rendered */
        PHASE_PROCESSING    ,   /**< all tiles are rendered, tasks process the rest of them */
        PHASE_FINISHING         /**< the finishing task assembles and writes */
    };

    /**
     *  The window whose frames draw the tiles (NULL: the Root of the backend alone), the backend of that window (it has to outlive
     *  the job) and the activity service (NULL: none); the activity service is not owned
     */
    CPhotoboothJob( CIWorkbenchStage& stage, GUI::TWindowContextPtr window, CIWorkbenchStageBackend& backend, GUI::CActivityService* activity );

    virtual ~CPhotoboothJob() GUCEF_VIRTUAL_OVERRIDE;

    /** The registry the photos are jobs of (kind "photo"; not owned, NULL for none) */
    void SetJobRegistry( CWorkbenchJobRegistry* registry );

    void SetMaxTilesInFlight( UInt32 maxTilesInFlight );

    /** The most memory the picture and its coverage may take, in MiB; a larger photo is refused with the reason */
    void SetStitchBudgetMiB( UInt32 stitchBudgetMiB );

    /**
     *  Whether a photo of these settings can be taken at all: valid settings, a file is asked for, the picture (or all that is
     *  held of an animated photo) fits in the budget (0: no budget). False with the reason
     */
    static bool CheckRequest( const CPhotoboothSettings& settings, UInt32 stitchBudgetMiB, CORE::CString& problem, UInt32 tilesInFlight = DefaultMaxTilesInFlight );

    /** What a photo of 'tiles' render tiles per picture is expected to take, which decides whether its activity shows at once */
    static UInt32 EstimateDurationMs( const CPhotoboothSettings& settings, UInt32 tiles );

    /**
     *  Starts a photo of what the stage shows, of the model at 'modelPath'. False with the reason in GetLastResult(), and no
     *  event: a photo runs already, the request cannot be made (CheckRequest()), the output folder cannot be written or the
     *  stage cannot be photographed. Nothing is rendered or written then
     */
    bool Begin( const CPhotoboothSettings& settings, const CORE::CString& modelPath );

    /** On the thread of the renderer, every frame */
    void Update( void );

    /** Stops the photo: nothing is written. False when none runs or its files are being written (it then completes) */
    bool Cancel( void );

    bool IsBusy( void ) const;

    /** Whether the scene is frozen for the photo that runs */
    bool IsRendering( void ) const;

    /** Photos that start after this get a small copy of their picture in the result (CPhotoboothResult::thumbnail) with this longest side; 0 (the default): none */
    void SetThumbnailSize( UInt32 longestSide );

    UInt32 GetThumbnailSize( void ) const;

    EPhase GetPhase( void ) const;

    /** 0 to 1; 1 after a photo that succeeded */
    Float32 GetProgress( void ) const;

    /** The activity operation of the photo that runs, 0 for none */
    UInt32 GetCurrentActivity( void ) const;

    /** The outcome of the last photo (the pixels are let go of once they are written) */
    const CPhotoboothResult& GetLastResult( void ) const;

    /** Whether the last photo was cancelled */
    bool WasLastCancelled( void ) const;

    /** Takes and writes a photo on the calling thread; the result keeps the picture. False with the reason in the result */
    bool Run( const CPhotoboothSettings& settings, const CORE::CString& modelPath, CPhotoboothResult& result );

    protected:

    /** The destruction of the activity service: the photo goes on without feedback */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPhotoboothJob > TEventCallback;
    typedef GUCEF::vector< CORE::CFutureResult > TFutureVector;

    bool CheckOutputFolder( const CPhotoboothSettings& settings, CORE::CString& problem ) const;
    bool Queue( const CPhotoboothTaskData& data, CORE::CFutureResult& future );

    /** Makes the shot of a photo and freezes the scene for it; an animated photo finds its camera and its number of frames. False with the reason in 'result' */
    bool Prepare( const CPhotoboothSettings& settings, const CORE::CString& modelPath, TPhotoboothShotPtr& shot, CPhotoboothResult& result );

    /** The tiles of all pictures of a shot */
    static UInt32 GetTileTotal( const CPhotoboothShot& shot );

    /** Renders one of the tiles of all pictures: 'picture' is the shot it belongs to, of an animated photo that of a frame, which the stage shows then */
    bool RenderTileOf( TPhotoboothShotPtr shot, UInt32 number, TPhotoboothShotPtr& picture, UInt32& tileIndex, IMAGE::TPixelMapPtr& overBlack, IMAGE::TPixelMapPtr& overWhite );

    /** Gives the scene back, also what a motion changed of it */
    void EndRendering( void );

    bool RunAnimation( const CPhotoboothSettings& settings, const CORE::CString& modelPath, CPhotoboothResult& result );
    void CollectTiles( void );
    void RenderNextTile( void );
    void UpdateProgress( void );
    void Fail( const CORE::CString& problem );
    void Abandon( void );
    void Conclude( ASSETSTORE::TAssetJobState state );
    UInt32 GetExpectedFileCount( void ) const;

    void OnCancelRequested( CORE::CNotifier* notifier    ,
                            const CORE::CEvent& eventId  ,
                            CORE::CICloneable* eventData );

    CPhotoboothJob( const CPhotoboothJob& src );
    CPhotoboothJob& operator=( const CPhotoboothJob& src );

    private:

    CPhotoboothCapture m_capture;
    CPhotoboothMotionStage m_motionStage;
    CModelView* m_model;            /**< not owned */
    GUI::CActivityService* m_activity;
    CWorkbenchJobRegistry* m_registry;
    UInt32 m_maxTilesInFlight;
    UInt32 m_stitchBudgetMiB;
    EPhase m_phase;
    TPhotoboothShotPtr m_shot;
    TPhotoboothShotPtr m_frameShot; /**< of an animated photo: the frame whose tiles are rendered */
    TPhotoboothControlPtr m_control;
    MT::CMutex m_writeLock;
    TFutureVector m_tiles;          /**< the tasks of the tiles in flight */
    CORE::CFutureResult m_finish;
    TFutureVector m_ended;          /**< tasks of photos that were given up, which may still run */
    UInt32 m_nextTile;              /**< counts on through all pictures */
    UInt32 m_activityId;
    UInt32 m_jobNumber;
    Float32 m_progress;
    CPhotoboothResult m_lastResult;
    bool m_lastCancelled;
    UInt32 m_thumbnailSize;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H ? */
