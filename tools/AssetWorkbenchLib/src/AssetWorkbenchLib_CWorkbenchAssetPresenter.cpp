/*
 *  AssetWorkbenchLib: the presenter of the workbench: opens an asset into the stage and fills the views and the inspector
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#include "gucefCORE_CNativeFileSystemAccess.h"
#define GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#endif /* GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H ? */

#ifndef GUCEF_GUI_CFILEOPENDIALOGFORM_H
#include "gucefGUI_CFileOpenDialogForm.h"
#define GUCEF_GUI_CFILEOPENDIALOGFORM_H
#endif /* GUCEF_GUI_CFILEOPENDIALOGFORM_H ? */

#ifndef GUCEF_GUI_CDIRECTORYOPENDIALOGFORM_H
#include "gucefGUI_CDirectoryOpenDialogForm.h"
#define GUCEF_GUI_CDIRECTORYOPENDIALOGFORM_H
#endif /* GUCEF_GUI_CDIRECTORYOPENDIALOGFORM_H ? */

#ifndef GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#include "gucefVFS_CVfsFileSystemAccess.h"
#define GUCEF_VFS_CVFSFILESYSTEMACCESS_H
#endif /* GUCEF_VFS_CVFSFILESYSTEMACCESS_H ? */

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_AUTH_CWEBSESSIONSIGNIN_H
#include "gucefAUTH_CWebSessionSignIn.h"
#define GUCEF_AUTH_CWEBSESSIONSIGNIN_H
#endif /* GUCEF_AUTH_CWEBSESSIONSIGNIN_H ? */

#ifndef GUCEF_GUI_UTILS_H
#include "gucefGUI_Utils.h"
#define GUCEF_GUI_UTILS_H
#endif /* GUCEF_GUI_UTILS_H ? */

#ifndef GUCEF_GUI_CMENUBAR_H
#include "gucefGUI_CMenuBar.h"
#define GUCEF_GUI_CMENUBAR_H
#endif /* GUCEF_GUI_CMENUBAR_H ? */

#ifndef GUCEF_GUI_CPOPUPMENU_H
#include "gucefGUI_CPopupMenu.h"
#define GUCEF_GUI_CPOPUPMENU_H
#endif /* GUCEF_GUI_CPOPUPMENU_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHHELP_H
#include "AssetWorkbenchLib_CWorkbenchHelp.h"
#define ASSETWORKBENCHLIB_CWORKBENCHHELP_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHHELP_H ? */

#ifndef ASSETWORKBENCHLIB_CRESOURCEVIEWTHUMBNAILPROVIDER_H
#include "AssetWorkbenchLib_CResourceViewThumbnailProvider.h"
#define ASSETWORKBENCHLIB_CRESOURCEVIEWTHUMBNAILPROVIDER_H
#endif /* ASSETWORKBENCHLIB_CRESOURCEVIEWTHUMBNAILPROVIDER_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKINDEXJOB_H
#include "AssetWorkbenchLib_CPackIndexJob.h"
#define ASSETWORKBENCHLIB_CPACKINDEXJOB_H
#endif /* ASSETWORKBENCHLIB_CPACKINDEXJOB_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#include "AssetWorkbenchLib_CPhotoboothMode.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#include "AssetWorkbenchLib_CRigEditOperations.h"
#define ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#include "AssetWorkbenchLib_CWorkbenchMaterials.h"
#define ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#include "AssetWorkbenchLib_CWorkbenchWeightPaint.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWEIGHTPAINT_H ? */

#include "AssetWorkbenchLib_CWorkbenchAssetPresenter.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefASSETSTORE_CPackStorageLayout.h"
#include "AssetWorkbenchLib_CPackPresentationJob.h"
#include "AssetConverterLib_CRigEditDocument.h"
#include "AssetConverterLib_CRigEditPostProcessor.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "AssetWorkbenchLib_CPackAssetConverter.h"
#ifndef ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#include "AssetWorkbenchLib_CSourceModelReader.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#include "AssetWorkbenchLib_CWorkbenchReduction.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H
#include "AssetWorkbenchLib_CWorkbenchSurfaceInspection.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#include "AssetWorkbenchLib_CWorkbenchStageView.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H ? */

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** An effect fills this part of the narrower side of every view, and is framed as if it were at least this big when it has not run (or is smaller) */
const Float32 EffectFillFraction = 0.4f;
const Float32 MinimumEffectFrame = 0.1f;

/** A model of the showcase is at least this part of the biggest footprint, scaled up for it */
const Float32 ShowcaseMinimumShare = 0.55f;

/** The camera of the showcase of many models: turned 20 degrees, 35 degrees above the ground */
const Float32 ShowcaseYaw = 0.3490659f;
const Float32 ShowcasePitch = 0.6108652f;
const Float32 EffectObserveSeconds = 2.0f;

/** The field of view of the camera of the workbench, which a portrait changes for its own */
const Float32 DefaultFieldOfView = 45.0f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchAssetPresenter::CWorkbenchAssetPresenter( CWorkbenchShell& shell )
    : CORE::CObservingNotifier()
    , m_shell( shell )
    , m_packSummary()
    , m_material( shell.m_stage )
    , m_texture()
    , m_scene( shell.m_stage )
    , m_particles( GUCEF_NULL )
    , m_particleClip( false )
    , m_particleTimeInMs( 0 )
    , m_particleInspectorMs( 0 )
    , m_knownCooked()
    , m_knownCookedFor()
    , m_openStepFailed( false )
    , m_openingPath()
    , m_showcase( shell.m_stage )
    , m_presentationOverride( -1 )
    , m_presentation()
    , m_hasPresentation( false )
    , m_packRoot()
    , m_packKey()
    , m_packSource()
    , m_offered()
    , m_presentationJobActive( false )
    , m_presentationJobKind( CPackPresentation::KIND_SUMMARY )
    , m_presentationRetries( 0 )
    , m_presentationMaxAssets( 48 )
    , m_autoCaptureFrames( 0 )
    , m_autoThumbnails()
    , m_autoCaptureCountdownInMs( 0 )
    , m_autoCapturePending( false )
    , m_autoCaptureKey()
    , m_presentationStartTick( 0 )
    , m_kindOverride()
    , m_conversion()
    , m_hasConversion( false )
    , m_indexLoader( &shell.m_activity )
    , m_folderSummaryLoader( &shell.m_activity )
    , m_presentationSummaryLoader( &shell.m_activity )
    , m_resourceViewOverride( -1 )
    , m_indexingFolder()
    , m_indexAutoSwitch( false )
    , m_lastIndexResult()
    , m_resourceStartPath()
    , m_sourceText()
    , m_ownSourceText()
    , m_showsVariant( false )
    , m_shownIsCooked( false )
    , m_cooked()
    , m_hasCooked( false )
    , m_cookedFor()
    , m_cookPending( false )
    , m_cookPendingPath()
    , m_cookForPresentation( false )
{GUCEF_TRACE;

    CIWorkbenchStageBackend* stageBackend = shell.m_stageOwner.GetBackend();
    if ( GUCEF_NULL != stageBackend && GUCEF_NULL != stageBackend->GetEffectsFeature() )
        m_particles = stageBackend->GetEffectsFeature()->CreateParticlePreview( shell.m_stage );

}

/*-------------------------------------------------------------------------*/

CWorkbenchAssetPresenter::~CWorkbenchAssetPresenter()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    CIWorkbenchStageBackend* stageBackend = m_shell.m_stageOwner.GetBackend();
    if ( GUCEF_NULL != m_particles && GUCEF_NULL != stageBackend && GUCEF_NULL != stageBackend->GetEffectsFeature() )
        stageBackend->GetEffectsFeature()->DestroyParticlePreview( m_particles );
    m_particles = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::Initialize( void )
{GUCEF_TRACE;

    TEventCallback loadFinishedCallback( this, &CWorkbenchAssetPresenter::OnLoadFinished );
    SubscribeTo( &m_shell.m_loader, CAssetLoader::LoadFinishedEvent, loadFinishedCallback );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::Shutdown( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ObserveBulkConversion( CBulkConversionController& controller )
{GUCEF_TRACE;

    TEventCallback notified( this, &CWorkbenchAssetPresenter::OnBulkNotification );
    SubscribeTo( &controller, CBulkConversionController::NotificationEvent, notified );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAssetPresenter::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchAssetPresenter";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/


void
CWorkbenchAssetPresenter::UnloadViews( void )
{GUCEF_TRACE;

    // a photo of what goes away is cancelled first: it holds on to the objects of the scene while it renders
    if ( GUCEF_NULL != m_shell.m_photobooth )
        m_shell.m_photobooth->OnSceneUnloading();
    if ( GUCEF_NULL != m_shell.m_reduction )
        m_shell.m_reduction->OnViewUnloaded();
    if ( GUCEF_NULL != m_shell.m_surfaceInspection )
        m_shell.m_surfaceInspection->OnViewUnloaded();

    m_shell.ClearViewMessage();
    if ( GUCEF_NULL != m_particles )
        m_particles->Clear();
    m_particleClip = false;
    // the time line goes to what is shown next; the Effects mode gives the effect its clip again where nothing else has one
    if ( GUCEF_NULL != m_shell.m_effects )
        m_shell.m_effects->SetOwnClip( false );
    m_showcase.Unload();
    m_hasPresentation = false;
    m_autoCapturePending = false;
    m_shell.m_controller.SetFieldOfView( DefaultFieldOfView );
    // the rig edits that were not saved go with the model (the interactive opens asked first)
    if ( m_shell.m_rigSession.IsActive() || m_shell.m_rigSession.IsLoading() )
    {
        if ( m_shell.m_rigSession.IsModified() )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The rig edits of " << m_shell.m_rigSession.GetPlace().sourceVfsPath << " that were not saved are dropped" );
        m_shell.m_rigSession.End();
    }
    m_shell.m_model.Unload();
    m_shell.m_jointEdit.ReleaseDisplay();
    m_material.Unload();
    m_scene.Unload();
    m_texture.Unload();
    if ( GUCEF_NULL != m_shell.m_imageView )
        m_shell.m_imageView->SetImage( GUCEF_NULL );
    if ( GUCEF_NULL != m_shell.m_uvView )
        m_shell.m_uvView->SetImage( GUCEF_NULL );
    m_shell.m_uvImage.Assign( IMAGE::CImage::TFrameList() );
    if ( GUCEF_NULL != m_shell.m_timeline )
        m_shell.m_timeline->ClearClips();
    if ( GUCEF_NULL != m_shell.m_sceneBrowser && m_shell.m_assetContext.GetShownKind() == ASSETKIND_SCENE )
        m_shell.m_sceneBrowser->Refresh();
    m_shell.m_assetContext.ClearShown( false );
    m_sourceText.Clear();
    m_ownSourceText.Clear();
    m_showsVariant = false;
    m_shownIsCooked = false;
    m_hasCooked = false;
    m_cooked = CCookedOutputResolver::SCookedOutput();
    m_cookedFor.Clear();
    m_shell.UpdateImageTabTitle();
    ReleaseConversion();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::CloseAsset( void )
{GUCEF_TRACE;

    UnloadViews();
    if ( GUCEF_NULL != m_shell.m_inspector )
        m_shell.m_inspector->SetDataCopy( CORE::CDataNode() );
    m_shell.m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

/** Reads the summary of a folder that holds archive files: listing what is inside them takes time and opens them */
class CWorkbenchAssetPresenter::CPackSummaryJob : public CIAssetLoadJob
{
    public:

    CPackSummaryJob( CWorkbenchAssetPresenter& shell, const CORE::CString& folder, bool forPresentation )
        : CIAssetLoadJob()
        , folder( folder )
        , forPresentation( forPresentation )
        , summary()
        , shownPath()
        , requestedId()
        , userChoice( false )
        , failedKind( CPackPresentation::KIND_SUMMARY )
        , failedReason()
        , m_shell( shell )
    {GUCEF_TRACE;

    }

    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( control.IsCancelled() )
            return false;
        summary.Read( folder );
        return !control.IsCancelled();
    }

    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_shell.OnPackSummaryRead( *this );
        return STEP_DONE;
    }

    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    CORE::CString folder;
    bool forPresentation;
    CAssetPackSummary summary;
    CORE::CString shownPath;                /**< for the inspector: what was shown when the summary was asked for */
    CORE::CString requestedId;              /**< for a presentation: what StartPackPresentation() was given */
    bool userChoice;
    CPackPresentation::EKind failedKind;
    CORE::CString failedReason;

    private:

    CPackSummaryJob( const CPackSummaryJob& src );
    CPackSummaryJob& operator=( const CPackSummaryJob& src );

    CWorkbenchAssetPresenter& m_shell;
};

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowFolderSummary( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized )
        return false;
    // a newer request takes the place of the one that is being read
    m_folderSummaryLoader.Cancel();
    const CORE::CString folder = CAssetMounter::NormalizePath( vfsFolder );
    CAssetPackSummary listed;
    const bool read = listed.Read( folder, CAssetPackSummary::DefaultMaxFiles, false );
    if ( read && listed.GetListing().HasArchivesToLookInto() )
    {
        CPackSummaryJob* summaryJob = GUCEF_NEW CPackSummaryJob( *this, folder, false );
        summaryJob->shownPath = m_shell.m_assetContext.GetShownPath();
        const TAssetLoadJobPtr job( summaryJob );
        return !m_folderSummaryLoader.Begin( job, "Looking into " + folder ).HasNoFuture();
    }
    m_packSummary = listed;
    return read && PresentFolderSummary();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::IsReadingFolderSummary( void ) const
{GUCEF_TRACE;

    return m_folderSummaryLoader.IsBusy();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::PresentFolderSummary( void )
{GUCEF_TRACE;

    if ( !m_packSummary.IsRecognisedPack() && ASSETKIND_OTHER != m_shell.m_assetContext.GetShownKind() )
        return false;
    CORE::CDataNode data;
    m_packSummary.WriteInspectorData( data );
    m_shell.SetInspector( data, GUI::CPropertyInspectorForm::TDescriptorMap() );
    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetPackSummary&
CWorkbenchAssetPresenter::GetPackSummary( void ) const
{GUCEF_TRACE;

    return m_packSummary;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::OpenAsset( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized )
        return false;
    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    const EAssetKind kind = CAssetTypeResolver::GetKind( path );
    // a package is a pack: it is presented, there is nothing to view
    if ( m_shell.IsPackageFile( path ) )
        return m_shell.OpenPackageFile( path );
    // an effect definition plays over what is shown, in the Effects mode; a sound plays over it too
    if ( ASSETKIND_EFFECT == kind || ASSETKIND_SPECIAL_EFFECT == kind || ASSETKIND_AUDIO_EFFECT == kind )
        return m_shell.OpenEffect( path );
    if ( ASSETKIND_AUDIO == kind )
        return m_shell.PlayAudioFile( path );
    // something else than the model that is waited for is opened: that model is not shown when it is ready
    if ( "/" + path != m_shell.m_modelPath )
    {
        m_shell.m_modelPath.Clear();
        m_shell.m_modelPhase = CWorkbenchShell::MODELPHASE_NONE;
    }
    // what is still loading (the presentation of a pack, another asset) does not take the view when it is ready
    m_presentationSummaryLoader.Cancel();
    m_shell.m_loader.Supersede();
    UnloadViews();

    bool shown = false;
    EAssetKind shownKind = kind;
    switch ( kind )
    {
        case ASSETKIND_MODEL:
        {
            // the cooked Ogre output of the asset when it exists and is current, else the quick look through the Assimp codec
            CCookedOutputResolver::SCookedOutput cooked;
            const bool probed = ProbeCooked( path, cooked );
            if ( probed )
                CCookedOutputResolver::Verify( cooked );
            const bool useCooked = probed && cooked.IsCurrent();
            NoteSource( path, cooked, probed, useCooked );
            if ( useCooked )
            {
                bool isScene = false;
                shown = ShowCooked( cooked, GUCEF_NULL, isScene );
                if ( shown && !isScene )
                    ShowModelFinish();
                if ( shown && isScene )
                    shownKind = ASSETKIND_SCENE;
                if ( !shown )
                {
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The cooked output of " << path << " cannot be shown: the quick look follows" );
                    UnloadViews();
                    NoteSource( path, cooked, probed, false );
                }
            }
            if ( !shown )
            {
                shownKind = kind;
                shown = ShowModel( path );
            }
            break;
        }
        case ASSETKIND_IMAGE:
        case ASSETKIND_TEXTURE:     { shown = ShowTexture( path ); break; }
        default:                    { shown = ShowOther( kind, path ); break; }
    }
    FinishOpen( shownKind, path, shown );
    return shown;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowOther( EAssetKind kind, const CORE::CString& path )
{GUCEF_TRACE;

    switch ( kind )
    {
        case ASSETKIND_MATERIAL:    return ShowMaterial( path );
        case ASSETKIND_SCENE:       return ShowScene( path );
        case ASSETKIND_SKELETON:    return ShowSkeleton( path );
        case ASSETKIND_PARTICLE:    return ShowParticles( path );
        default:
        {
            m_shell.ReportProblem( path, "There is no view for this kind of file" );
            return false;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      OPENING WITHOUT BLOCKING THE INTERFACE                             //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The two halves of opening an asset of the workbench (CIAssetLoadJob). Prepare() runs on a thread of a pool and touches nothing
 *  of the views: a model is read and imported (CIWorkbenchStageBackend::PrepareModel()), a picture is decoded into a view of its own, the other
 *  kinds are read ahead. Step() runs on the thread of the renderer: the first piece takes the previous asset away and makes the
 *  new one (the Ogre objects of a model, the picture of a texture), the second fills the panels.
 */
class CWorkbenchAssetPresenter::COpenJob : public CIAssetLoadJob
{
    public:

    COpenJob( CWorkbenchAssetPresenter& shell, const CORE::CString& path, EAssetKind kind )
        : CIAssetLoadJob()
        , m_shell( shell )
        , m_path( path )
        , m_kind( kind )
        , m_group()
        , m_relative()
        , m_backend( shell.m_shell.GetBackend() )
        , m_mesh( GUCEF_NULL )
        , m_scene()
        , m_hasScene( false )
        , m_texture()
        , m_step( 0 )
        , m_problem()
        , m_cooked()
        , m_probed( false )
        , m_useCooked( false )
        , m_cookedIsScene( false )
    {GUCEF_TRACE;

        // the mounts are read here, on the thread of the interface
        m_group = shell.m_shell.m_mounter.GetResourceGroup( path, m_relative );
        // the cooked output of a model: what is there is looked up here (the cache entry is small), the source is compared in Prepare()
        if ( ASSETKIND_MODEL == kind )
        {
            // a model that was double clicked has its cooked output located already (on a thread of a pool: for a remote store the folders are not listed for the thread
            // of the interface until they are fetched)
            if ( !shell.m_knownCookedFor.IsNULLOrEmpty() && shell.m_knownCookedFor == path && shell.m_knownCooked.IsLocated() )
            {
                m_cooked = shell.m_knownCooked;
                m_probed = true;
                shell.m_knownCookedFor.Clear();
            }
            else
                m_probed = shell.ProbeCooked( path, m_cooked );
            if ( m_probed )
            {
                m_cookedIsScene = CAssetTypeResolver::IsCookedScene( m_cooked.mainFile );
                // the group of the cooked file is made on this thread; the file is in the mount of the original (a store) or in one of its own
                m_cookedGroup = shell.m_shell.m_mounter.GetResourceGroup( m_cooked.mainFile, m_cookedRelative );
                // the scene and the materials name their meshes and pictures by file name: the folder of the cooked profile is a place of the group, before the preparation reads from it
                if ( !m_cooked.resourceRoot.IsNULLOrEmpty() && !m_cookedGroup.IsNULLOrEmpty() )
                    shell.m_shell.m_mounter.AddScopedResourceLocation( m_cooked.resourceRoot, m_cooked.resourceScope );
            }
        }
    }

    virtual ~COpenJob() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // what is left of the preparation was not loaded: the thread of the renderer lets go of it in Discard()
        GUCEF_DELETE m_mesh;
        m_mesh = GUCEF_NULL;
    }

    virtual bool Prepare( CAssetLoadControl& control ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        switch ( m_kind )
        {
            case ASSETKIND_MODEL:
            {
                if ( m_group.IsNULLOrEmpty() )
                {
                    m_problem = "The file is not in a mount";
                    return false;
                }
                if ( m_probed )
                {
                    // reads the source: here, not on the thread of the interface
                    CCookedOutputResolver::Verify( m_cooked );
                    m_useCooked = m_cooked.IsCurrent() && !m_cookedGroup.IsNULLOrEmpty();
                    if ( m_useCooked && !m_cookedIsScene )
                    {
                        if ( PrepareMesh( m_cookedGroup, m_cookedRelative, control ) )
                            return !control.IsCancelled();
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchShell: The cooked mesh " << m_cooked.mainFile << " cannot be prepared: the quick look follows" );
                        m_useCooked = false;
                    }
                    if ( m_useCooked )
                        return !control.IsCancelled();
                }
                if ( GUCEF_NULL != m_backend && CSourceModelReader::IsNeeded( *m_backend, m_path ) )
                {
                    m_hasScene = CSourceModelReader::Read( m_path, m_backend->GetCookTarget(), &control, m_scene, m_problem );
                    if ( !m_hasScene )
                    {
                        if ( control.IsCancelled() )
                            m_problem = "Cancelled";
                        return false;
                    }
                    return !control.IsCancelled();
                }
                if ( !PrepareMesh( m_group, m_relative, control ) )
                {
                    m_problem = control.IsCancelled() ? CORE::CString( "Cancelled" ) : CORE::CString( "The model cannot be loaded" );
                    return false;
                }
                return true;
            }
            case ASSETKIND_IMAGE:
            case ASSETKIND_TEXTURE:
            {
                if ( !m_texture.Load( m_path ) )
                {
                    m_problem = "The picture cannot be loaded: " + m_texture.GetInfo().note;
                    return false;
                }
                return !control.IsCancelled();
            }
            default:
            {
                // scripts and scenes are small; they are read once here so that the mount has them ready for the thread of the renderer
                if ( !m_group.IsNULLOrEmpty() && GUCEF_NULL != m_backend )
                {
                    // a file that cannot be read is reported by the view
                    CORE::CDynamicBuffer content;
                    m_backend->GetResourceLocations().Open( m_group, m_relative, content );
                }
                return !control.IsCancelled();
            }
        }
    }

    virtual EStepResult Step( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_shell.m_openStepFailed = false;
        switch ( m_kind )
        {
            case ASSETKIND_MODEL:
            {
                if ( m_useCooked && m_cookedIsScene )
                {
                    m_shell.UnloadViews();
                    m_shell.NoteSource( m_path, m_cooked, m_probed, true );
                    bool isScene = false;
                    if ( !m_shell.ShowCooked( m_cooked, GUCEF_NULL, isScene ) )
                        return Failed();
                    m_shell.FinishOpen( ASSETKIND_SCENE, m_path, true );
                    return STEP_DONE;
                }
                if ( 0 == m_step++ )
                {
                    m_shell.UnloadViews();
                    m_shell.NoteSource( m_path, m_cooked, m_probed, m_useCooked );
                    bool isScene = false;
                    const bool loaded = m_useCooked ? m_shell.ShowCooked( m_cooked, m_mesh, isScene ) : m_shell.ShowModelLoad( m_path, m_mesh, m_hasScene ? &m_scene : GUCEF_NULL );
                    ReleasePrepared();
                    if ( !loaded )
                        return Failed();
                    return STEP_MORE;
                }
                m_shell.ShowModelFinish();
                m_shell.FinishOpen( m_kind, m_path, true );
                return STEP_DONE;
            }
            case ASSETKIND_IMAGE:
            case ASSETKIND_TEXTURE:
            {
                if ( 0 == m_step++ )
                {
                    m_shell.UnloadViews();
                    m_shell.m_texture.Adopt( m_texture );
                    return STEP_MORE;
                }
                m_shell.ShowTextureFinish();
                m_shell.FinishOpen( m_kind, m_path, true );
                return STEP_DONE;
            }
            default:
            {
                m_shell.UnloadViews();
                const bool shown = m_shell.ShowOther( m_kind, m_path );
                m_shell.FinishOpen( m_kind, m_path, shown );
                if ( !shown )
                {
                    m_shell.m_openStepFailed = true;
                    m_problem = "The asset cannot be shown";
                    return STEP_FAILED;
                }
                return STEP_DONE;
            }
        }
    }

    virtual void Discard( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ReleasePrepared();
        m_texture.Unload();
        // a request that was ended between its pieces leaves a half made asset
        if ( m_step > 0 && m_shell.m_shell.m_initialized )
            m_shell.UnloadViews();
        m_step = 0;
    }

    virtual CORE::CString GetProblem( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_problem;
    }

    private:

    /** The preparation of a model on the backend of the window; false when it failed or was cancelled */
    bool PrepareMesh( const CORE::CString& group, const CORE::CString& name, CAssetLoadControl& control )
    {GUCEF_TRACE;

        ReleasePrepared();
        if ( GUCEF_NULL == m_backend )
            return false;
        m_mesh = m_backend->PrepareModel( group, name, &control );
        return GUCEF_NULL != m_mesh && m_mesh->IsValid();
    }

    /** What the preparation made and loading did not use goes back to the backend; on the thread of the renderer */
    void ReleasePrepared( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_mesh && GUCEF_NULL != m_backend )
            m_backend->DiscardPrepared( m_mesh );
        m_mesh = GUCEF_NULL;
    }

    EStepResult Failed( void )
    {GUCEF_TRACE;

        m_problem = "The asset cannot be shown";
        m_shell.m_openStepFailed = true;
        m_shell.FinishOpen( m_kind, m_path, false );
        return STEP_FAILED;
    }

    CWorkbenchAssetPresenter& m_shell;
    CORE::CString m_path;
    EAssetKind m_kind;
    CORE::CString m_group;
    CORE::CString m_relative;
    CIWorkbenchStageBackend* m_backend;
    CIStagePreparedModel* m_mesh;
    ASSETCONVERTER::CAssetScene m_scene;    /**< the model as a scene, for a backend that does not load source formats itself */
    bool m_hasScene;
    CTextureView m_texture;
    UInt32 m_step;
    CORE::CString m_problem;
    CCookedOutputResolver::SCookedOutput m_cooked;
    bool m_probed;
    bool m_useCooked;
    bool m_cookedIsScene;
    CORE::CString m_cookedGroup;
    CORE::CString m_cookedRelative;
};

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CWorkbenchAssetPresenter::OpenAssetAsync( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized )
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    const EAssetKind kind = CAssetTypeResolver::GetKind( path );
    // a pack has no asset to open in the background: the opening of its presentation is its own request of the loader (m_shell.OpenAssetInteractive() tells it apart)
    if ( m_shell.IsPackageFile( path ) )
    {
        m_shell.OpenPackageFile( path );
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    }
    // an effect definition is read on this thread (it is small) and plays over what is shown: there is no job
    if ( ASSETKIND_EFFECT == kind || ASSETKIND_SPECIAL_EFFECT == kind || ASSETKIND_AUDIO_EFFECT == kind )
    {
        m_shell.OpenEffect( path );
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    }
    // a sound plays over what is shown: there is no job either
    if ( ASSETKIND_AUDIO == kind )
    {
        m_shell.PlayAudioFile( path );
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    }
    if ( !CAssetTypeResolver::HasView( path ) )
    {
        m_shell.ReportProblem( path, "There is no view for this kind of file" );
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    }
    if ( "/" + path != m_shell.m_modelPath )
    {
        m_shell.m_modelPath.Clear();
        m_shell.m_modelPhase = CWorkbenchShell::MODELPHASE_NONE;
    }
    TAssetLoadJobPtr job( GUCEF_NEW COpenJob( *this, path, kind ) );
    // the label is what the user sees when it takes longer than the threshold: the name of the asset
    const Int32 slash = path.HasChar( '/', false );
    const CORE::CString label = "Opening " + ( slash < 0 ? path : path.SubstrFromRange( (UInt32) slash+1, path.Length() ) );
    // the request that is in flight is ended by this one (and told about); the new path is known after that
    m_presentationSummaryLoader.Cancel();
    m_shell.m_loader.DescribeNext( "open", CORE::CString::Empty, path );
    const CORE::CFutureResult future = m_shell.m_loader.Begin( job, label );
    if ( !future.HasNoFuture() )
        m_shell.m_assetContext.SetLoadState( CWorkbenchAssetContext::LOADSTATE_LOADING );
    m_openingPath = path;
    return future;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::CancelOpening( void )
{GUCEF_TRACE;

    m_presentationSummaryLoader.Cancel();
    m_shell.m_loader.Cancel();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::KeepShown( void )
{GUCEF_TRACE;

    m_presentationSummaryLoader.Cancel();
    if ( m_openingPath != m_shell.m_assetContext.GetShownPath() )
        m_shell.m_loader.Supersede();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::OnLoadFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    switch ( m_shell.m_loader.GetLastOutcome() )
    {
        case CAssetLoader::OUTCOME_FAILED:
        {
            // a failure of a piece of the renderer was reported where it happened
            if ( !m_openStepFailed )
            {
                m_shell.ReportProblem( m_openingPath, m_shell.m_loader.GetLastProblem() );
                m_shell.UpdateEmptyState();
            }
            // a presentation that did not work (a scene or a character that cannot be converted) gives way to the generated showcase, and says why
            if ( m_presentationJobActive && CPackPresentation::KIND_SUMMARY != m_presentationJobKind && CPackPresentation::KIND_MODEL_GRID != m_presentationJobKind && m_presentationRetries < 2 )
            {
                ++m_presentationRetries;
                m_presentationJobActive = false;
                const CORE::CString root = m_packRoot;
                StartPackPresentation( root, CORE::CString::Empty, false, m_presentationJobKind, m_shell.m_loader.GetLastProblem() );
                return;
            }
            break;
        }
        case CAssetLoader::OUTCOME_CANCELLED:
        {
            // another asset that was opened meanwhile is no news: the user did that
            if ( "Another asset was opened" != m_shell.m_loader.GetLastProblem() )
                m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_openingPath, "Opening was cancelled" );
            break;
        }
        default:
            break;
    }
    m_openStepFailed = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::FinishOpen( EAssetKind kind, const CORE::CString& path, bool shown )
{GUCEF_TRACE;

    if ( shown )
    {
        m_shell.m_assetContext.SetSource( GetShownSourceDescription(), m_hasCooked ? m_cooked.mainFile : CORE::CString::Empty );
        m_shell.m_assetContext.SetShown( path, kind, true );
        m_shell.m_anythingOpened = true;
        m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, path, "Opened as " + CAssetTypeResolver::GetKindName( kind ) );
        // the default view of a model is worth a thumbnail when it has none: taken when the view has settled
        if ( ASSETKIND_MODEL == kind && m_autoThumbnails.IsEnabled() )
        {
            m_autoCapturePending = true;
            m_autoCaptureKey = path;
            m_autoCaptureCountdownInMs = 0;
            m_autoCaptureFrames = 0;
        }
    }
    m_shell.m_assetContext.SetLoadState( shown ? CWorkbenchAssetContext::LOADSTATE_LOADED : CWorkbenchAssetContext::LOADSTATE_FAILED,
                                         shown ? CORE::CString::Empty : "The file could not be loaded as a " + CAssetTypeResolver::GetKindName( kind ).Lowercase() + "; the log names the cause" );
    m_shell.UpdateEmptyState();
    m_shell.m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowModel( const CORE::CString& path )
{GUCEF_TRACE;

    if ( !ShowModelLoad( path, GUCEF_NULL, GUCEF_NULL ) )
        return false;
    ShowModelFinish();
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CWorkbenchAssetPresenter::GetDefaultFieldOfView( void )
{GUCEF_TRACE;

    return DefaultFieldOfView;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowModelVariant( const CORE::CString& vfsPath, const CORE::CString& sourceText, const ASSETCONVERTER::CAssetScene* scene )
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL != m_shell.m_assetContext.GetShownKind() || m_hasPresentation )
        return false;
    if ( GUCEF_NULL != m_shell.m_photobooth )
        m_shell.m_photobooth->OnSceneUnloading();
    const COrbitController::SCameraState camera = m_shell.m_controller.GetState();
    if ( !m_showsVariant )
        m_ownSourceText = m_sourceText;
    if ( GUCEF_NULL != m_shell.m_surfaceInspection )
        m_shell.m_surfaceInspection->OnModelChanged();
    if ( GUCEF_NULL != m_shell.m_timeline )
        m_shell.m_timeline->ClearClips();
    m_shell.m_model.Unload();
    m_shell.m_jointEdit.ReleaseDisplay();

    bool shown = false;
    if ( !vfsPath.IsNULLOrEmpty() )
    {
        // the files of the variant are new: the resource group of their mount is made again to see them
        m_shell.m_mounter.InvalidateResourceGroup( vfsPath );
        shown = ShowModelLoad( vfsPath, GUCEF_NULL, scene );
    }
    m_showsVariant = shown;
    m_sourceText = shown ? sourceText : m_ownSourceText;
    bool ownShown = false;
    if ( !shown )
    {
        bool isScene = false;
        const CCookedOutputResolver::SCookedOutput cooked = m_cooked;
        ownShown = m_shownIsCooked ? ShowCooked( cooked, GUCEF_NULL, isScene ) : ShowModelLoad( m_shell.m_assetContext.GetShownPath(), GUCEF_NULL, vfsPath.IsNULLOrEmpty() ? scene : GUCEF_NULL );
    }
    if ( shown || ownShown )
    {
        ShowModelFinish();
        m_shell.m_controller.SetTarget( camera.target );
        m_shell.m_controller.SetAngles( camera.yaw, camera.pitch );
        m_shell.m_controller.SetDistance( camera.distance );
        m_shell.m_model.Update( m_shell.m_controller );
        m_shell.m_stage.ApplyController( m_shell.m_controller );
    }
    m_shell.m_stage.MarkDirty();
    return vfsPath.IsNULLOrEmpty() ? ownShown : shown;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::IsCookedShown( void ) const
{GUCEF_TRACE;

    return m_shownIsCooked;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowModelLoad( const CORE::CString& path, CIStagePreparedModel* prepared, const ASSETCONVERTER::CAssetScene* scene )
{GUCEF_TRACE;

    CORE::CString relative;
    const CORE::CString group = m_shell.m_mounter.GetResourceGroup( path, relative );
    if ( group.IsNULLOrEmpty() )
    {
        m_shell.ReportProblem( path, "The file is not in a mount" );
        return false;
    }
    if ( CSourceModelReader::IsNeeded( *m_shell.GetBackend(), path ) )
    {
        CORE::CString problem;
        ASSETCONVERTER::CAssetScene read;
        if ( ( GUCEF_NULL == scene && !CSourceModelReader::Read( path, m_shell.GetCookTarget(), GUCEF_NULL, read, problem ) ) ||
             !m_shell.m_model.LoadBuilt( GUCEF_NULL == scene ? read : *scene, relative, problem ) )
        {
            m_shell.ReportProblem( path, "The model cannot be loaded: " + problem );
            return false;
        }
        return true;
    }
    if ( "mesh" == CAssetTypeResolver::GetExtension( path ).Lowercase() )
        PrepareNativeMesh( path, group, relative );
    const bool loaded = m_shell.m_model.LoadMesh( group, relative, prepared );
    if ( !loaded )
    {
        m_shell.ReportProblem( path, "The model cannot be loaded" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::PrepareNativeMesh( const CORE::CString& path, const CORE::CString& group, const CORE::CString& relative )
{GUCEF_TRACE;

    if ( 0 == m_shell.GetBackend()->GetResourceLocations().LoadMaterialScriptsNear( group, relative ) )
        return;
    // the pictures of a cooked material are named from the folder of the cook profile: the ancestor of the mesh that holds them
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( relative );
    const CORE::CString pattern = ( folder.IsNULLOrEmpty() ? CORE::CString::Empty : folder + "/" ) + "*.material";
    GUCEF::set< CORE::CString > names;
    {
        CIStageResourceLocations& locations = m_shell.GetBackend()->GetResourceLocations();
        CORE::CString::StringVector scripts;
        locations.List( group, pattern, scripts );
        for ( size_t i=0; i<scripts.size(); ++i )
        {
            CORE::CDynamicBuffer content;
            if ( !locations.Open( group, scripts[ i ], content ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The material script " << scripts[ i ] << " beside " << path << " cannot be read" );
                return;
            }
            CWorkbenchMaterials::GetScriptTextureNames( CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() ), names );
        }
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString meshFolder = ASSETCONVERTER::CVfsPaths::FolderOf( CAssetMounter::NormalizePath( path ) );
    GUCEF::set< CORE::CString > added;
    for ( GUCEF::set< CORE::CString >::const_iterator n = names.begin(); n != names.end(); ++n )
    {
        // a picture beside the mesh is found already; one with a folder in its name is looked for from the ancestors of the mesh
        if ( (*n).HasChar( '/' ) < 0 )
            continue;
        CORE::CString ancestor = meshFolder;
        for ( UInt32 level=0; level<16 && !ancestor.IsNULLOrEmpty(); ++level )
        {
            if ( vfs.FileExists( "/" + ASSETCONVERTER::CVfsPaths::Join( ancestor, *n ) ) )
            {
                // a place of the group of the mesh itself: the folder can be in another mount than the mesh
                if ( added.insert( ancestor ).second && m_shell.m_mounter.AddResourceLocation( ancestor, group ) )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The pictures of the materials of " << path << " are named from " << ancestor << ": it is a place of the resource group" );
                break;
            }
            ancestor = ASSETCONVERTER::CVfsPaths::FolderOf( ancestor );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ShowModelFinish( void )
{GUCEF_TRACE;

    m_shell.m_model.FrameInController( m_shell.m_controller );
    m_shell.m_model.Update( m_shell.m_controller );
    m_shell.m_stage.ApplyController( m_shell.m_controller );
    m_shell.ResetViewPreset( ASSETKIND_MODEL );
    // a new skeleton starts without a selection, in the Model mode; its bone tree is in the Scene tab
    m_shell.m_rigSelection.Clear();
    m_shell.m_jointPick.SetActive( false );
    m_shell.SetModelToggles( false );
    m_shell.m_assetContext.SetShownKind( ASSETKIND_MODEL );
    if ( m_shell.m_model.GetSkeletonOverlay().IsAttached() )
    {
        m_shell.m_syncingJointTree = true;
        m_shell.m_sceneBrowser->Refresh();
        m_shell.m_sceneBrowser->NavigateTo( CWorkbenchShell::SkeletonRootName, "/" );
        m_shell.m_syncingJointTree = false;
    }
    m_shell.FillTimeline();
    m_shell.m_stage.SetWireframe( false );
    m_shell.RefreshInspector();
    m_shell.ShowCenterTab( CWorkbenchShell::CENTERTAB_3D );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowMaterial( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString relative;
    const CORE::CString group = m_shell.m_mounter.GetResourceGroup( path, relative );
    if ( group.IsNULLOrEmpty() || !m_material.LoadScript( group, relative ) )
    {
        m_shell.ReportProblem( path, "The material script cannot be loaded" );
        return false;
    }
    m_material.GetPreview().FrameInController( m_shell.m_controller );
    m_shell.m_stage.ApplyController( m_shell.m_controller );
    m_shell.ResetViewPreset( ASSETKIND_MATERIAL );
    m_shell.SetModelToggles( true );
    m_shell.m_timeline->ClearClips();
    m_shell.m_assetContext.SetShownKind( ASSETKIND_MATERIAL );
    m_shell.RefreshInspector();
    m_shell.ShowCenterTab( CWorkbenchShell::CENTERTAB_3D );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowScene( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString relative;
    const CORE::CString group = m_shell.m_mounter.GetResourceGroup( path, relative );
    // a scene of the cooked area of a pack names its meshes and pictures from that area, whichever way it is opened
    const CORE::CString normalised = CAssetMounter::NormalizePath( path );
    // the area of the cook target of the window; the default area when that target is not enabled
    CORE::CString cookedArea = ASSETSTORE::CPackStorageLayout::GetTargetArea( m_shell.GetCookTarget() );
    if ( cookedArea.IsNULLOrEmpty() )
        cookedArea = ASSETSTORE::CPackStorageLayout::CookedArea;
    const Int32 cookedAt = normalised.HasSubstr( "/" + cookedArea + "/", true );
    CORE::CString area, packFolder, below;
    if ( !group.IsNULLOrEmpty() && cookedAt > 0 &&
         ASSETSTORE::CPackStorageLayout::SplitAreaPath( normalised.CutChars( (UInt32) cookedAt + 1, true ), area, packFolder, below ) )
    {
        m_shell.m_mounter.AddScopedResourceLocation( normalised.SubstrToIndex( (UInt32) cookedAt, true ) + "/" + cookedArea, packFolder );
        m_shell.GetBackend()->GetResourceLocations().LoadMaterialScriptsNear( group, relative );
    }
    if ( group.IsNULLOrEmpty() || !m_scene.Load( group, relative ) )
    {
        m_shell.ReportProblem( path, "The scene cannot be loaded" );
        return false;
    }
    COrbitController::SVector3 center;
    Float32 radius = 1.0f;
    m_scene.GetBoundingSphere( center, radius );
    COrbitController::SVector3 low, high;
    if ( m_scene.GetBoundingBox( low, high ) )
        m_shell.m_controller.SetBoundsBox( low, high );
    else
        m_shell.m_controller.SetBounds( center, radius );
    // a sky or other background that is left out of the frame stays in view
    m_shell.m_controller.SetMinimumFarClip( 1.5f * m_scene.GetReach() );
    m_shell.m_stage.SetGridUnit( radius > 0.0f ? radius / 4.0f : 0.2f );
    m_shell.m_stage.ApplyController( m_shell.m_controller );
    m_shell.ResetViewPreset( ASSETKIND_SCENE );
    m_shell.SetModelToggles( true );
    m_shell.m_timeline->ClearClips();
    if ( GUCEF_NULL != m_particles && m_particles->CollectFromScene( m_scene.GetScene() ) > 0 )
        StartParticleClip();
    m_shell.m_sceneBrowser->Refresh();
    m_shell.m_sceneBrowser->NavigateTo( "Scene", "/" );
    m_scene.Select( "/" );
    m_shell.m_assetContext.SetShownKind( ASSETKIND_SCENE );
    m_shell.RefreshInspector();
    m_shell.ShowCenterTab( CWorkbenchShell::CENTERTAB_3D );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowTexture( const CORE::CString& path )
{GUCEF_TRACE;

    if ( !m_texture.Load( path ) )
    {
        m_shell.ReportProblem( path, "The picture cannot be loaded: " + m_texture.GetInfo().note );
        return false;
    }
    ShowTextureFinish();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ShowTextureFinish( void )
{GUCEF_TRACE;

    m_shell.m_imageView->SetFrameMeaning( m_texture.GetInfo().isCube ? GUI::CImageViewForm::FRAMEMEANING_CUBE_FACES : GUI::CImageViewForm::FRAMEMEANING_FRAMES );
    m_shell.m_imageView->SetImage( m_texture.GetImage() );
    m_shell.m_imageView->FitToView();
    m_shell.m_assetContext.SetShownKind( ASSETKIND_TEXTURE == CAssetTypeResolver::GetKind( m_texture.GetInfo().path ) ? ASSETKIND_TEXTURE : ASSETKIND_IMAGE );
    m_shell.UpdateImageTabTitle();
    m_shell.RefreshInspector();
    m_shell.ShowCenterTab( CWorkbenchShell::CENTERTAB_IMAGE );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowSkeleton( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString relative;
    const CORE::CString group = m_shell.m_mounter.GetResourceGroup( path, relative );
    if ( group.IsNULLOrEmpty() )
    {
        m_shell.ReportProblem( path, "The file is not in a mount" );
        return false;
    }
    CORE::CDataNode data;
    CORE::CString problem;
    if ( !m_shell.GetBackend()->DescribeSkeleton( group, relative, path, data, problem ) )
    {
        m_shell.ReportProblem( path, "The skeleton cannot be loaded: " + problem );
        return false;
    }
    m_shell.SetInspector( data, GUI::CPropertyInspectorForm::TDescriptorMap() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::StartParticleClip( void )
{GUCEF_TRACE;

    GUI::CTimelineForm::TClipVector clips;
    clips.push_back( GUI::CTimelineForm::TClip( "particles", m_particles->GetLengthInMs() ) );
    m_shell.m_timeline->SetClips( clips );
    m_shell.m_timeline->SelectClip( 0 );
    m_shell.m_timeline->SetLooping( true );
    m_particleClip = true;
    m_particleTimeInMs = 0;
    m_particleInspectorMs = 0;
    m_shell.m_timeline->Play();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowParticles( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString relative;
    const CORE::CString group = m_shell.m_mounter.GetResourceGroup( path, relative );
    CORE::CString::StringVector templates;
    if ( GUCEF_NULL == m_particles || group.IsNULLOrEmpty() || !m_particles->ReadParticleScript( group, relative, templates ) )
    {
        m_shell.ReportProblem( path, "The particle script cannot be loaded (is the Ogre plugin OgrePlugin_ParticleFX loaded?)" );
        return false;
    }
    if ( 0 == m_particles->CreateFromTemplates( templates ) )
    {
        m_shell.ReportProblem( path, "No particle system of the script can be made" );
        return false;
    }
    m_particles->Advance( 2.0f );
    COrbitController::SVector3 center;
    Float32 radius = 1.0f;
    if ( !m_particles->GetBoundingSphere( center, radius ) )
        center = COrbitController::SVector3();
    m_shell.m_controller.SetBounds( center, radius );
    FrameEffectExtent();
    if ( !m_shell.m_controller.HasBoundsBox() )
        m_shell.m_stage.SetGridUnit( radius > 0.0f ? radius / 4.0f : 0.2f );
    m_shell.m_stage.ApplyController( m_shell.m_controller );
    m_shell.ResetViewPreset( ASSETKIND_PARTICLE );
    m_shell.SetModelToggles( true );
    m_shell.m_timeline->ClearClips();
    StartParticleClip();
    m_particles->SetTime( 0.0f );
    m_shell.m_assetContext.SetShown( path, ASSETKIND_PARTICLE );
    m_shell.RefreshInspector();
    m_shell.ShowCenterTab( CWorkbenchShell::CENTERTAB_3D );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkbenchAssetPresenter::PickShowcaseModel( Int32 surfaceX, Int32 surfaceY )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized || GUCEF_NULL == m_shell.m_viewport || !m_showcase.IsLoaded() )
        return -1;
    UInt32 surfaceWidth = 0, surfaceHeight = 0;
    m_shell.m_viewport->GetSurfaceSize( surfaceWidth, surfaceHeight );
    GEOMETRY::CTRay3D< Float32 > ray;
    if ( !m_shell.m_stage.GetPickRay( m_shell.m_controller, surfaceX, surfaceY, surfaceWidth, surfaceHeight, ray ) )
        return -1;
    const Int32 index = m_showcase.FindModelAtRay( ray );
    if ( m_showcase.GetSelectedModel() != index && m_showcase.SetSelectedModel( index ) )
        m_shell.RefreshInspector();
    return index;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ReleaseConversion( void )
{GUCEF_TRACE;

    // the folder of a conversion is a mount while what it made is shown (the pictures of a model load when it is drawn first)
    if ( !m_hasConversion )
        return;
    m_shell.m_mounter.Forget( CPackAssetConverter::GetCacheMountPoint( m_conversion ) );
    CPackAssetConverter::Unmount( m_conversion );
    m_hasConversion = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::KeepConversion( const CPackAssetConverter::SRequest& request )
{GUCEF_TRACE;

    ReleaseConversion();
    m_conversion = request;
    m_hasConversion = true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::IsPackPresentationEnabled( void ) const
{GUCEF_TRACE;

    return m_presentationOverride >= 0 ? 0 != m_presentationOverride : m_shell.m_preferences->openPackPresentation;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::SetPackPresentationEnabled( bool enabled )
{GUCEF_TRACE;

    m_shell.m_preferences->openPackPresentation = enabled;
    // a switch of the user in this run, from the menu or the console, is the last word
    m_presentationOverride = -1;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The presentation of a pack that is opened is " << ( enabled ? "on" : "off" ) );
    m_shell.RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

void CWorkbenchAssetPresenter::SetPackPresentationOverride( Int32 value ) { m_presentationOverride = value; }
Int32 CWorkbenchAssetPresenter::GetPackPresentationOverride( void ) const { return m_presentationOverride; }
void CWorkbenchAssetPresenter::SetPresentationKindOverride( const CORE::CString& kindId ) { m_kindOverride = kindId; }

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::SetAutomaticThumbnailsEnabled( bool enabled )
{GUCEF_TRACE;

    m_shell.m_preferences->automaticThumbnails = enabled;
    m_autoThumbnails.SetEnabled( enabled );
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: Automatic thumbnails are " << ( enabled ? "on" : "off" ) );
    m_shell.RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAssetPresenter::GetPackKey( const CORE::CString& vfsFolder ) const
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsFolder );
    CAssetMounter::SMount mount;
    CORE::CString relative;
    if ( m_shell.m_mounter.FindMount( path, mount, relative ) )
        return CPackPresentationResolver::MakePackKey( mount.source + ( relative.IsNULLOrEmpty() ? CORE::CString::Empty : "/" + relative ) );
    return CPackPresentationResolver::MakePackKey( path );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::OpenPack( const CORE::CString& vfsFolder, bool explicitRequest )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized )
        return false;
    // the index of the pack for the resource view is got whatever the switch of the presentation says; a folder that is no pack ends it at once
    StartPackIndex( vfsFolder, false );
    if ( !explicitRequest && !IsPackPresentationEnabled() )
        return false;
    return ShowPackPresentation( vfsFolder, CORE::CString::Empty, false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowPackPresentation( const CORE::CString& vfsFolder, const CORE::CString& kindId, bool userChoice )
{GUCEF_TRACE;

    m_presentationRetries = 0;
    m_presentationMaxAssets = 48;
    return StartPackPresentation( vfsFolder, kindId, userChoice, CPackPresentation::KIND_SUMMARY, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ResetPackPresentation( void )
{GUCEF_TRACE;

    if ( m_packRoot.IsNULLOrEmpty() )
        return false;
    m_shell.m_preferences->ClearPackPresentation( m_packKey );
    m_shell.RaisePreferencesChanged();
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The presentation of " << m_packRoot << " is back to its default" );
    return ShowPackPresentation( m_packRoot, CORE::CString::Empty, false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::StartPackPresentation( const CORE::CString& vfsFolder, const CORE::CString& requestedId, bool userChoice, CPackPresentation::EKind failedKind, const CORE::CString& failedReason )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized )
        return false;
    const CORE::CString root = CAssetMounter::NormalizePath( vfsFolder );
    if ( root.IsNULLOrEmpty() )
        return false;
    // a newer request takes the place of a pack that is still being read
    m_presentationSummaryLoader.Cancel();
    CAssetPackSummary listed;
    const bool read = listed.Read( root, CAssetPackSummary::DefaultMaxFiles, false );
    if ( read && listed.GetListing().HasArchivesToLookInto() )
    {
        // what is inside the archive files is listed on a thread of a pool, with the activity indicator
        CPackSummaryJob* summaryJob = GUCEF_NEW CPackSummaryJob( *this, root, true );
        summaryJob->requestedId = requestedId;
        summaryJob->userChoice = userChoice;
        summaryJob->failedKind = failedKind;
        summaryJob->failedReason = failedReason;
        const TAssetLoadJobPtr job( summaryJob );
        return !m_presentationSummaryLoader.Begin( job, "Opening " + root ).HasNoFuture();
    }
    m_packSummary = listed;
    if ( !read || !m_packSummary.IsRecognisedPack() )
        return false;
    return BeginPackPresentation( root, requestedId, userChoice, failedKind, failedReason );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::OnPackSummaryRead( CPackSummaryJob& job )
{GUCEF_TRACE;

    if ( job.forPresentation )
    {
        m_packSummary = job.summary;
        if ( m_packSummary.IsRecognisedPack() )
            BeginPackPresentation( job.folder, job.requestedId, job.userChoice, job.failedKind, job.failedReason );
        return;
    }
    // something else that was opened meanwhile has the inspector
    if ( job.shownPath != m_shell.m_assetContext.GetShownPath() )
        return;
    m_packSummary = job.summary;
    PresentFolderSummary();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::BeginPackPresentation( const CORE::CString& root, const CORE::CString& requestedId, bool userChoice, CPackPresentation::EKind failedKind, const CORE::CString& failedReason )
{GUCEF_TRACE;

    const CORE::CString key = GetPackKey( root );
    CAssetMounter::SMount mount;
    CORE::CString relative;
    const bool inMount = m_shell.m_mounter.FindMount( root, mount, relative );

    // what the user chose before, until something else is asked for; a user choice is kept for the next time
    CORE::CString kindId = requestedId;
    if ( kindId.IsNULLOrEmpty() && failedReason.IsNULLOrEmpty() && !m_shell.m_preferences->GetPackPresentation( key, kindId ) )
        kindId = m_kindOverride;
    if ( userChoice && !requestedId.IsNULLOrEmpty() )
    {
        m_shell.m_preferences->SetPackPresentation( key, requestedId );
        m_shell.RaisePreferencesChanged();
    }
    CPackPresentationResolver::SOptions options;
    CPackPresentationResolver::DetectCapabilities( options.capabilities, m_shell.GetCookTarget() );
    options.maxAssets = m_presentationMaxAssets;
    options.requestedId = kindId;
    options.failedKind = failedKind;
    options.failedReason = failedReason;

    // the scene of the pack converts whatever its size: the conversion reports its progress, it can be cancelled, and its result is kept
    // for the next open of the pack
    const ASSETCONVERTER::CAssetPackProfile& profile = m_packSummary.GetProfile();
    CPackPresentation presentation;
    CPackPresentationResolver::Resolve( m_packSummary.GetListing(), profile, root, options, presentation );
    m_offered.clear();
    CPackPresentationResolver::GetOffered( m_packSummary.GetListing(), profile, root, options, m_offered );
    m_packRoot = root;
    m_packKey = key;
    m_packSource = inMount ? mount.source : CORE::CString::Empty;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: Presentation of " << root << ": " << CPackPresentation::GetKindName( presentation.kind ) << ". " << presentation.why );

    TAssetLoadJobPtr job( GUCEF_NEW CPackPresentationJob( m_shell, presentation, m_packSource, m_shell.m_packCacheFolder ) );
    const CORE::CString label = "Opening " + ( inMount ? mount.mountPoint : root );
    m_presentationJobActive = true;
    m_presentationJobKind = presentation.kind;
    m_presentationStartTick = MT::PrecisionTickCount();
    m_openingPath = root;
    // a presentation always loads in the background: a pack takes time, and the interface goes on with the activity indicator
    m_shell.m_loader.DescribeNext( "presentation", CORE::CString::Empty, root );
    return !m_shell.m_loader.Begin( job, label ).HasNoFuture();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::LoadMoreOfPresentation( void )
{GUCEF_TRACE;

    if ( !m_hasPresentation || 0 == m_presentation.moreAssets )
        return false;
    m_presentationMaxAssets += 48;
    return StartPackPresentation( m_packRoot, CPackPresentation::GetKindId( m_presentation.kind ), false, CPackPresentation::KIND_SUMMARY, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool CWorkbenchAssetPresenter::HasPackPresentation( void ) const { return m_hasPresentation; }
const CPackPresentation& CWorkbenchAssetPresenter::GetPackPresentation( void ) const { return m_presentation; }
const GUCEF::vector< CPackPresentation::EKind >& CWorkbenchAssetPresenter::GetOfferedPresentations( void ) const { return m_offered; }
const CORE::CString& CWorkbenchAssetPresenter::GetPackRoot( void ) const { return m_packRoot; }
CShowcaseView& CWorkbenchAssetPresenter::GetShowcase( void ) { return m_showcase; }
const CORE::CString& CWorkbenchAssetPresenter::GetPackCacheFolder( void ) const { return m_shell.m_packCacheFolder; }
CAutoThumbnailStore& CWorkbenchAssetPresenter::GetAutoThumbnails( void ) { return m_autoThumbnails; }

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ApplyPresentationView( const CORE::CString& presetName )
{GUCEF_TRACE;

    // an effect is framed by the box it filled while it ran, so that a small flame fills a good part of every view
    FrameEffectExtent();
    CViewPresetTracker::EPreset preset = CViewPresetTracker::PRESET_FRAME;
    if ( !presetName.IsNULLOrEmpty() && CViewPresetTracker::TryParsePreset( presetName, preset ) && CViewPresetTracker::PRESET_CUSTOM != preset )
    {
        m_shell.m_viewPreset.Apply( preset, m_shell.m_controller );
        m_shell.ApplyViewLayout();
        m_shell.m_stage.ApplyController( m_shell.m_controller );
        m_shell.ShowViewPresetLabel();
    }
    m_shell.m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::FrameEffectExtent( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_particles || 0 == m_particles->GetSystemCount() || m_shell.m_model.IsLoaded() )
        return;
    COrbitController::SVector3 minimum, maximum;
    // how far the effect reaches is seen by running it for a moment, once: the time goes back to where it was
    if ( !m_particles->HasObservedRun() )
        m_particles->ObserveRun( EffectObserveSeconds );
    if ( !m_particles->GetBoundingBox( minimum, maximum, MinimumEffectFrame ) )
        return;
    m_shell.m_controller.SetBoundsBox( minimum, maximum, EffectFillFraction );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The effect is framed by the box (" << minimum.x << ", " << minimum.y << ", " << minimum.z << ") to (" << maximum.x << ", " << maximum.y << ", " << maximum.z << ")" );
    m_shell.m_stage.SetGridUnit( m_shell.m_controller.GetBoundsRadius() > 0.0f ? m_shell.m_controller.GetBoundsRadius() / 2.0f : 0.1f );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ApplyPresentationCamera( const CPackPresentation& presentation )
{GUCEF_TRACE;

    if ( CPackPresentation::KIND_PORTRAIT != presentation.kind )
        return;
    // the lights of a studio, whatever the character was shown with before
    // index 1 of the seeded rigs is "Three point"
    const UInt32 ThreePointRigIndex = 1;
    CStageLightRig studio;
    if ( CStageLightRig::MakeSeeded( ThreePointRigIndex, studio ) )
        m_shell.m_stage.SetLightRig( studio );
    m_shell.ShowLightRigLabel();
    if ( !presentation.camera.valid )
        return;
    const CPackPresentation::SCameraHint& hint = presentation.camera;
    const Float32 dx = hint.eye[ 0 ] - hint.target[ 0 ], dy = hint.eye[ 1 ] - hint.target[ 1 ], dz = hint.eye[ 2 ] - hint.target[ 2 ];
    const Float32 distance = sqrtf( dx * dx + dy * dy + dz * dz );
    if ( distance < 1e-5f )
        return;
    m_shell.m_controller.SetFieldOfView( hint.fovDegrees );
    m_shell.m_controller.SetTarget( COrbitController::SVector3( hint.target[ 0 ], hint.target[ 1 ], hint.target[ 2 ] ) );
    m_shell.m_controller.SetAngles( atan2f( dx, dz ), asinf( dy / distance ) );
    m_shell.m_controller.SetDistance( distance );
    m_shell.m_stage.ApplyController( m_shell.m_controller );
    m_shell.m_stage.MarkDirty();
    m_shell.UpdateViewPreset();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::PlayFirstClip( void )
{GUCEF_TRACE;

    const CModelAnimator::TSourceVector& sources = m_shell.m_model.GetAnimator().GetSources();
    if ( m_shell.m_model.GetClips().empty() || GUCEF_NULL == m_shell.m_timeline || sources.empty() || CModelAnimator::SOURCEKIND_MODEL_CLIP != sources[ 0 ].kind )
        return;
    m_shell.m_timeline->SelectClip( 0 );
    m_shell.m_timeline->SetLooping( true );
    m_shell.m_timeline->Play();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::FinishShowcase( void )
{GUCEF_TRACE;

    CPackShowcaseLayout::SOptions options;
    options.minShare = ShowcaseMinimumShare;
    m_showcase.Arrange( options );
    // the box of the arrangement (the ground it stands on, the tallest model and the names in front of the first row) fills the view
    Float32 minX = 0.0f, maxX = 0.0f, minZ = 0.0f, maxZ = 0.0f, maxHeight = 0.0f;
    m_showcase.GetLayout().GetExtent( minX, maxX, minZ, maxZ, maxHeight );
    const Float32 pitch = m_showcase.GetLayout().GetPitch();
    m_shell.m_controller.SetBoundsBox( COrbitController::SVector3( minX, 0.0f, minZ ), COrbitController::SVector3( maxX, maxHeight, maxZ + 0.2f * pitch ), 0.95f, true );
    m_shell.m_timeline->ClearClips();
    m_shell.m_assetContext.SetShownKind( ASSETKIND_FOLDER );
    ApplyPresentationView( "Three quarter" );
    // a wide, flat arrangement fills a wide view better from a flatter angle and with the corner turned less than the three quarter view
    // does (that view is limited by the height of the arrangement): the names in front of the models also face the camera more
    m_shell.m_controller.SetAngles( ShowcaseYaw, ShowcasePitch );
    m_shell.m_controller.Frame();
    m_shell.m_stage.ApplyController( m_shell.m_controller );
    m_shell.UpdateViewPreset();
    m_shell.SetModelToggles( false );
    m_shell.ShowCenterTab( CWorkbenchShell::CENTERTAB_3D );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      COOKED OUTPUT                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::IsCookedOutputPreferred( void ) const
{GUCEF_TRACE;

    return m_shell.m_preferences->preferCookedOutput;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::SetCookedOutputPreferred( bool preferred )
{GUCEF_TRACE;

    m_shell.m_preferences->preferCookedOutput = preferred;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The cooked output is " << ( preferred ? "preferred over the quick look" : "not preferred: the quick look is shown" ) );
    m_shell.RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAssetPresenter::GetShownSourceDescription( void ) const
{GUCEF_TRACE;

    if ( m_hasPresentation )
        return m_presentation.GetSourceDescription();
    if ( ASSETKIND_MODEL == m_shell.m_assetContext.GetShownKind() && m_shell.m_model.IsLoaded() )
        return m_sourceText.IsNULLOrEmpty() ? CModelView::GetSourceDescription( m_shell.m_model.GetMeshName() ) : m_sourceText;
    if ( ASSETKIND_SCENE == m_shell.m_assetContext.GetShownKind() )
        return m_sourceText;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CCookedOutputResolver::SCookedOutput&
CWorkbenchAssetPresenter::GetShownCookedOutput( void ) const
{GUCEF_TRACE;

    return m_cooked;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::IsConvertForOgrePending( void ) const
{GUCEF_TRACE;

    return m_cookPending;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAssetPresenter::GetSourceReport( void ) const
{GUCEF_TRACE;

    const CORE::CString shown = m_hasPresentation ? m_packRoot : m_shell.m_assetContext.GetShownPath();
    const CORE::CString setting = CORE::CString( "Prefer cooked output is " ) + ( m_shell.m_preferences->preferCookedOutput ? "on" : "off" );
    if ( shown.IsNULLOrEmpty() )
        return "Nothing is shown. " + setting;
    const CORE::CString source = GetShownSourceDescription();
    CORE::CString text = shown + ": source: " + ( source.IsNULLOrEmpty() ? CORE::CString( "not a model, scene or pack" ) : source );
    if ( m_hasCooked && m_cookedFor == shown )
        text += ". " + CCookedOutputResolver::Describe( m_cooked );
    return text + ". " + setting;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ProbeCooked( const CORE::CString& vfsPath, CCookedOutputResolver::SCookedOutput& cooked ) const
{GUCEF_TRACE;

    cooked = CCookedOutputResolver::SCookedOutput();
    if ( !m_shell.m_preferences->preferCookedOutput )
        return false;
    if ( CCookedOutputResolver::IsCookedMainFile( vfsPath ) )
        return false;
    CCookedOutputResolver::LocateInStore( vfsPath, CORE::CString::Empty, m_shell.GetCookedOutputOptions(), cooked );
    return cooked.IsLocated();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::NoteSource( const CORE::CString& vfsPath, const CCookedOutputResolver::SCookedOutput& cooked, bool probed, bool usedCooked )
{GUCEF_TRACE;

    m_cooked = cooked;
    m_hasCooked = true;
    m_shownIsCooked = usedCooked;
    m_cookedFor = vfsPath;
    if ( usedCooked )
    {
        m_sourceText = CCookedOutputResolver::GetCookedLabel( m_shell.GetCookTarget() );
        return;
    }
    m_sourceText.Clear();
    if ( CCookedOutputResolver::IsCookedMainFile( vfsPath ) )
        return;
    const CORE::CString base = CSourceModelReader::IsNeeded( *m_shell.GetBackend(), vfsPath ) ? CSourceModelReader::GetSourceDescription( m_shell.GetCookTarget() ) : CModelView::GetSourceDescription( vfsPath );
    if ( !m_shell.m_preferences->preferCookedOutput )
    {
        m_sourceText = base + "; Prefer cooked output is off";
        return;
    }
    if ( !probed && cooked.reason.IsNULLOrEmpty() )
    {
        m_sourceText = base;
        return;
    }
    if ( !probed && "not in the layout of a store" == cooked.reason )
    {
        // not in a pack of a store: there is nothing to convert, what is shown is the quick look and says so
        m_sourceText = "Quick look (not converted); " + base;
        return;
    }
    const bool convertible = "store" == cooked.origin && !cooked.IsCurrent();
    m_sourceText = base + "; " + CCookedOutputResolver::Describe( cooked ) + ( convertible ? ", use " + CCookedOutputResolver::GetConvertCommandText( m_shell.GetCookTarget() ) : CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ShowCooked( const CCookedOutputResolver::SCookedOutput& cooked, CIStagePreparedModel* prepared, bool& isScene )
{GUCEF_TRACE;

    isScene = CAssetTypeResolver::IsCookedScene( cooked.mainFile );
    CORE::CString relative;
    const CORE::CString group = m_shell.m_mounter.GetResourceGroup( cooked.mainFile, relative );
    if ( group.IsNULLOrEmpty() )
    {
        m_shell.ReportProblem( cooked.mainFile, "The cooked file is not in a mount" );
        return false;
    }
    // the scene and the materials name their meshes and pictures by file name: the folder of the cooked profile is a place of the group
    if ( !cooked.resourceRoot.IsNULLOrEmpty() )
    {
        m_shell.m_mounter.AddScopedResourceLocation( cooked.resourceRoot, cooked.resourceScope );
        // the materials the meshes name: the scripts of the cooked files, by their names in that place
        m_shell.GetBackend()->GetResourceLocations().LoadCookedMaterialScripts( group, cooked.resourceRoot, cooked.files );
    }
    if ( isScene )
        return ShowScene( cooked.mainFile );
    // the materials of the cooked files are scripts next to the mesh
    m_shell.GetBackend()->GetResourceLocations().LoadMaterialScriptsNear( group, relative );
    return ShowModelLoad( cooked.mainFile, prepared, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ReopenShown( const CORE::CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;
    // the cooked files are new: the resource group of their mount is made again to see them
    m_shell.m_mounter.InvalidateResourceGroup( path );
    // a file of a remote store: the new files are fetched first, then the views open it (the page asks for it)
    if ( GUCEF_NULL != m_shell.m_sources && m_shell.m_sources->IsUsingRemoteService() && !( m_hasPresentation && path == m_packRoot ) && m_shell.m_sources->ReopenRemotePath( path ) )
        return true;
    if ( m_hasPresentation && path == m_packRoot )
        return ShowPackPresentation( path, CPackPresentation::GetKindId( m_presentation.kind ), false );
    return m_shell.OpenAssetInteractive( path );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::OnBulkNotification( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_cookPending )
        return;
    const CORE::TCloneableString* text = static_cast< const CORE::TCloneableString* >( eventData );
    m_cookPending = false;
    const CORE::CString path = m_cookPendingPath;
    m_cookPendingPath.Clear();
    m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, path, CCookedOutputResolver::GetConvertCommandText( m_shell.GetCookTarget() ) + " finished", GUCEF_NULL != text ? text->GetData() : CORE::CString::Empty );
    // the view switches to the cooked output when it is there and current; else it shows what it shows (the report has the job)
    ReopenShown( path );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ConvertForOgre( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized )
        return false;
    const CORE::CString engine = cookTarget.IsNULLOrEmpty() ? m_shell.GetCookTarget() : cookTarget;
    const CORE::CString command = CCookedOutputResolver::GetConvertCommandText( engine );
    const CORE::CString target = m_hasPresentation ? m_packRoot : m_shell.m_assetContext.GetShownPath();
    if ( target.IsNULLOrEmpty() )
    {
        m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, CORE::CString::Empty, command + ": nothing is shown", "Open a model, scene or pack first" );
        return false;
    }
    CORE::CString root, packFolder, relative;
    if ( CCookedOutputResolver::SplitStorePath( target, root, packFolder, relative ) )
    {
        // a pack of the primary store: a convert_pack job of the service (the bulk conversion), scope the shown asset or the pack
        ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != m_shell.m_sources ? m_shell.m_sources->GetService() : GUCEF_NULL;
        CORE::CString packId = GUCEF_NULL != m_shell.m_sources ? m_shell.m_sources->GetSelectedPackId() : CORE::CString::Empty;
        ASSETSTORE::CAssetPackRecord pack;
        if ( GUCEF_NULL == service || GUCEF_NULL == m_shell.m_bulkController || packId.IsNULLOrEmpty() ||
             ASSETSTORE::ASSETSTORE_STATUS_OK != service->GetPack( packId, pack ) || ASSETSTORE::CPackStorageLayout( pack.m_rootPath ).GetPackFolder() != packFolder )
        {
            m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, target, command + ": the pack is not known", "Select the pack in the Sources tab: the conversion is a job of the asset store service" );
            return false;
        }
        CBulkConversionSettings settings;
        settings.packId = packId;
        settings.scopeKind = relative.IsNULLOrEmpty() ? CBulkConversionSettings::ScopePack : CBulkConversionSettings::ScopeSelection;
        if ( !relative.IsNULLOrEmpty() )
            settings.assets.push_back( relative );
        settings.intermediate = true;
        settings.ogreRuntime = "ogre" == engine;
        settings.ogrenextRuntime = "ogrenext" == engine;
        settings.cookProfile = CCookedOutputResolver::SOptions().profile;
        if ( !m_shell.m_bulkController->RequestPlan( settings ) || !m_shell.m_bulkController->CanStart() || 0 == m_shell.m_bulkController->Start() )
        {
            m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, target, command + " was not started", m_shell.m_bulkController->GetProblem() );
            return false;
        }
        m_cookPending = true;
        m_cookPendingPath = target;
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << command << ": the job of the pack " << packId << " is started, the view switches to the cooked output when it is done" );
        return true;
    }
    // a pack of a local source with an importer: converted into the cache folder, shown when it is done
    if ( m_hasPresentation && !m_presentation.converter.IsNULLOrEmpty() )
    {
        if ( engine != m_shell.GetCookTarget() )
        {
            m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, target, command + " is not possible here", "A pack of a local source is converted for the cook target of the window only (" + m_shell.GetCookTarget() + ")" );
            return false;
        }
        m_cookForPresentation = true;
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << command << ": converting " << target << " with the " << m_presentation.converter << " converter" );
        const CORE::CString kind = CPackPresentation::GetKindId( m_presentation.kind );
        return StartPackPresentation( target, kind, false, CPackPresentation::KIND_SUMMARY, CORE::CString::Empty );
    }
    m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, target, command + " is not possible here", "The asset is not in a pack of the primary store and no converter plugin reads its pack" );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::FinishPackPresentation( const CPackPresentation& presentation )
{GUCEF_TRACE;

    m_presentation = presentation;
    m_hasPresentation = true;
    m_shell.m_assetContext.SetShown( m_packRoot, ASSETKIND_OTHER == m_shell.m_assetContext.GetShownKind() ? ASSETKIND_FOLDER : m_shell.m_assetContext.GetShownKind() );
    m_shell.m_anythingOpened = true;
    m_shell.SetModelToggles( m_shell.m_toggleForMaterial );
    m_shell.RefreshInspector();
    CORE::CString detail = presentation.why;
    if ( presentation.moreAssets > 0 )
        detail += ". " + CORE::UInt32ToString( presentation.moreAssets ) + " more can be loaded";
    detail += ". Source: " + presentation.GetSourceDescription();
    m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, m_packRoot, "Presentation: " + CPackPresentation::GetKindName( presentation.kind ), detail );
    if ( !presentation.fallbackReason.IsNULLOrEmpty() && presentation.kind != presentation.wantedKind )
        m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_packRoot, CPackPresentation::GetKindName( presentation.wantedKind ) + " is not shown", presentation.fallbackReason );
    m_shell.UpdateEmptyState();
    m_shell.m_stage.MarkDirty();
    // a picture worth keeping is taken when the presentation has settled
    const bool is3D = CPackPresentation::KIND_PORTRAIT == presentation.kind || CPackPresentation::KIND_EFFECT_FOUR_VIEW == presentation.kind ||
                      CPackPresentation::KIND_SCENE_DEMO == presentation.kind || CPackPresentation::KIND_MODEL_GRID == presentation.kind ||
                      CPackPresentation::KIND_ANIMATION_PLAYER == presentation.kind;
    m_autoCapturePending = is3D && m_autoThumbnails.IsEnabled();
    m_autoCaptureKey.Clear();
    m_autoCaptureCountdownInMs = 0;
    m_autoCaptureFrames = 0;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::AppendPresentationInspector( CORE::CDataNode& data ) const
{GUCEF_TRACE;

    if ( !m_hasPresentation )
        return;
    CORE::CDataNode* node = data.AddChild( "Presentation" );
    node->SetAttribute( "Kind", CPackPresentation::GetKindName( m_presentation.kind ) );
    node->SetAttribute( "Why", m_presentation.why );
    node->SetAttribute( "Needs", m_presentation.requirement );
    node->SetAttribute( "Chosen by", m_presentation.userChoice ? "you" : "default of the pack type" );
    node->SetAttribute( "Source", m_presentation.GetSourceDescription() );
    if ( !m_presentation.fallbackReason.IsNULLOrEmpty() )
        node->SetAttribute( "Note", m_presentation.fallbackReason );
    node->SetAttribute( "Assets", (UInt32) m_presentation.assets.size() );
    if ( m_presentation.moreAssets > 0 )
        node->SetAttribute( "More to load", m_presentation.moreAssets );
    if ( m_showcase.IsLoaded() )
        m_showcase.WriteInspectorData( data );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::AddPresentationToggle( GUI::CViewportForm::TToggleVector& toggles )
{GUCEF_TRACE;

    if ( !m_hasPresentation || m_offered.size() < 2 )
        return;
    GUI::CViewportForm::TToggle present( CWorkbenchStageView::TogglePresentation, "Present", "What this pack shows: the default of its type, or another presentation; the first choice puts the default back (the choice is remembered per pack)" );
    present.choices.push_back( "Default" );
    Int32 choice = 0;
    for ( size_t i=0; i<m_offered.size(); ++i )
    {
        present.choices.push_back( CPackPresentation::GetKindName( m_offered[ i ] ) );
        if ( m_presentation.userChoice && m_offered[ i ] == m_presentation.kind )
            choice = (Int32) i + 1;
    }
    present.choice = choice;
    toggles.push_back( present );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::UpdateAutoThumbnailCapture( UInt32 deltaInMs )
{GUCEF_TRACE;

    // the view of the photobooth shows the background of a photo, which is no thumbnail of the asset
    if ( GUCEF_NULL != m_shell.m_photobooth && m_shell.m_photobooth->IsOn() )
        return;

    if ( !m_autoCapturePending )
        return;
    if ( m_shell.IsOpening() || ( GUCEF_NULL != m_shell.GetActivityIndicator() && m_shell.GetActivityIndicator()->IsIndicatorShown() ) )
    {
        m_autoCaptureCountdownInMs = 0;
        m_autoCaptureFrames = 0;
        return;
    }
    m_autoCaptureCountdownInMs += deltaInMs;
    ++m_autoCaptureFrames;
    if ( m_autoCaptureFrames < 6 || m_autoCaptureCountdownInMs < 60 )
        return;
    m_autoCapturePending = false;
    CaptureAutoThumbnail();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::CaptureAutoThumbnail( void )
{GUCEF_TRACE;

    m_autoCapturePending = false;
    if ( !m_autoThumbnails.IsEnabled() || !m_shell.m_stage.IsInitialized() )
        return false;
    const bool forPack = m_hasPresentation && m_autoCaptureKey.IsNULLOrEmpty();
    const CORE::CString hash = forPack ? CAutoThumbnailStore::HashPack( m_packRoot ) : CThumbnailProvider::HashContent( m_autoCaptureKey );
    if ( hash.IsNULLOrEmpty() )
        return false;
    const UInt32 thumbnailJob = m_shell.m_jobRegistry.Begin( "thumbnail", CORE::CString::Empty, "Thumbnail of " + ( forPack ? m_packRoot : m_autoCaptureKey ), forPack ? m_packRoot : m_autoCaptureKey, false );
    IMAGE::TPixelMapPtr pixels;
    if ( !m_shell.m_stage.ReadPixels( pixels ) )
    {
        m_shell.m_jobRegistry.End( thumbnailJob, ASSETSTORE::ASSETJOB_STATE_FAILED, "The render cannot be read" );
        return false;
    }
    const bool loadFailed = CAssetLoader::OUTCOME_FAILED == m_shell.m_loader.GetLastOutcome() || CAssetLoader::OUTCOME_CANCELLED == m_shell.m_loader.GetLastOutcome();
    // what the views show of a file of a remote store is the picture of it on the service as well (once per run), so that the other devices have it
    if ( !forPack && !loadFailed && CAutoThumbnailStore::IsWorthwhile( pixels ) && GUCEF_NULL != m_shell.m_sources && GUCEF_NULL != m_shell.m_sources->GetRemoteThumbnails() && m_shell.m_sources->GetRemoteThumbnails()->IsRemotePath( m_autoCaptureKey ) )
    {
        IMAGE::TPixelMapPtr fitted;
        if ( CAutoThumbnailStore::FitToSquare( pixels, CAutoThumbnailStore::DefaultSize, fitted ) )
            m_shell.m_sources->GetRemoteThumbnails()->UploadRender( m_autoCaptureKey, fitted );
    }
    CORE::CString reason;
    const bool stored = m_autoThumbnails.Store( hash, pixels, CAssetLoader::OUTCOME_FAILED == m_shell.m_loader.GetLastOutcome() || CAssetLoader::OUTCOME_CANCELLED == m_shell.m_loader.GetLastOutcome(), reason );
    m_shell.m_jobRegistry.End( thumbnailJob, stored ? ASSETSTORE::ASSETJOB_STATE_DONE : ASSETSTORE::ASSETJOB_STATE_FAILED, stored ? CORE::CString( "kept" ) : reason );
    if ( stored )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: Kept the render of " << ( forPack ? m_packRoot : m_autoCaptureKey ) << " as its automatic thumbnail" );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: No automatic thumbnail of " << ( forPack ? m_packRoot : m_autoCaptureKey ) << ": " << reason << " (the last request ended as " << (Int32) m_shell.m_loader.GetLastOutcome() << ": " << m_shell.m_loader.GetLastProblem() << ")" );
    }
    return stored;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchAssetPresenter::ClearAutoThumbnails( void )
{GUCEF_TRACE;

    const UInt32 cleared = m_autoThumbnails.Clear();
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: " << cleared << " automatic thumbnails were cleared" );
    if ( GUCEF_NULL != m_shell.m_browser )
        m_shell.m_browser->Refresh();
    return cleared;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::SetOpenPacksInResourceView( bool enabled )
{GUCEF_TRACE;

    m_shell.m_preferences->openPacksInResourceView = enabled;
    // a switch of the user in this run is the last word
    m_resourceViewOverride = -1;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: A pack that is opened starts in the " << ( enabled ? "resource view" : "files view" ) );
    m_shell.RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

void CWorkbenchAssetPresenter::SetResourceViewOverride( Int32 value ) { m_resourceViewOverride = value; }
void CWorkbenchAssetPresenter::SetResourceViewStartPath( const CORE::CString& path ) { m_resourceStartPath = path; }
Int32 CWorkbenchAssetPresenter::GetResourceViewOverride( void ) const { return m_resourceViewOverride; }
CResourceViewFileSystemAccess& CWorkbenchAssetPresenter::GetResourceView( void ) { return *m_shell.m_resourceView; }
const CORE::CString& CWorkbenchAssetPresenter::GetResourceViewPack( void ) const { return m_shell.m_resourceViewPack; }
bool CWorkbenchAssetPresenter::IsIndexing( void ) const { return m_indexLoader.IsBusy(); }
CAssetLoader& CWorkbenchAssetPresenter::GetIndexLoader( void ) { return m_indexLoader; }
const ASSETCONVERTER::CPackIndexRunResult& CWorkbenchAssetPresenter::GetLastIndexResult( void ) const { return m_lastIndexResult; }

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::IsResourceViewShown( void ) const
{GUCEF_TRACE;

    return m_shell.m_initialized && GUCEF_NULL != m_shell.m_browser && m_shell.m_browser->IsAlternateViewActive();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ShowResourceView( bool shown )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized )
        return;
    m_shell.m_browser->SetAlternateViewActive( shown );
    m_shell.m_preferences->resourceViewShown = shown;
    m_shell.RaisePreferencesChanged();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::StartPackIndex( const CORE::CString& vfsFolder, bool redo )
{GUCEF_TRACE;

    if ( !m_shell.m_initialized )
        return false;
    const CORE::CString root = CAssetMounter::NormalizePath( vfsFolder );
    if ( root.IsNULLOrEmpty() )
        return false;
    ASSETCONVERTER::CPackRedoRequest request;
    request.reindex = redo;
    TAssetLoadJobPtr job( GUCEF_NEW CPackIndexJob( m_shell, root, request ) );
    CAssetMounter::SMount mount;
    CORE::CString relative;
    const CORE::CString label = "Indexing " + ( m_shell.m_mounter.FindMount( root, mount, relative ) ? mount.mountPoint : root );
    m_indexingFolder = root;
    m_indexAutoSwitch = !redo;
    m_indexLoader.DescribeNext( "index", CORE::CString::Empty, root );
    return !m_indexLoader.Begin( job, label ).HasNoFuture();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::ReIndexPack( void )
{GUCEF_TRACE;

    if ( m_shell.m_resourceViewPack.IsNULLOrEmpty() )
        return false;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchShell: The index of " << m_shell.m_resourceViewPack << " is built again" );
    return StartPackIndex( m_shell.m_resourceViewPack, true );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ApplyPackIndex( const CORE::CString& vfsFolder, ASSETCONVERTER::CPackIndexDocument& document, const ASSETCONVERTER::CPackIndexRunResult& result )
{GUCEF_TRACE;

    m_lastIndexResult = result;
    const bool wasShown = IsResourceViewShown();
    m_shell.m_resourceView->AdoptPack( document, result.indexFolder, vfsFolder );
    m_shell.m_resourceView->SetSearch( m_shell.m_browser->GetFilter() );
    m_shell.m_resourceViewPack = vfsFolder;
    m_shell.m_hasSelectedResource = false;
    m_shell.m_report->AddEntry( GUI::CReportViewForm::SEVERITY_INFO, vfsFolder, "Pack index", result.ToSummaryText() );
    // what the user selected in the folders while the index was made is not taken away by the other view
    if ( m_indexAutoSwitch && m_shell.IsOpenPacksInResourceView() && !wasShown && m_shell.m_browser->GetSelectedPaths().empty() )
        m_shell.m_browser->SetAlternateViewActive( true );
    else
    if ( wasShown )
        m_shell.m_browser->NavigateTo( CWorkbenchShell::ResourcesRootName, CORE::CString::Empty );
    if ( !m_resourceStartPath.IsNULLOrEmpty() && m_shell.m_browser->IsAlternateViewActive() )
    {
        m_shell.m_browser->NavigateTo( CWorkbenchShell::ResourcesRootName, m_resourceStartPath );
        m_resourceStartPath.Clear();
    }
    m_indexAutoSwitch = false;
    if ( CWorkbenchShell::ResourcesRootName == m_shell.m_browser->GetCurrentRootName() )
        m_shell.m_browser->Refresh();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetPresenter::GetResourceOfPath( const CORE::CString& browserPath, ASSETCONVERTER::CPackIndexResource& resource ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_shell.m_resourceView && m_shell.m_resourceView->TryResolve( browserPath, resource );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAssetPresenter::ResolveBrowserPath( const CORE::CString& path ) const
{GUCEF_TRACE;

    ASSETCONVERTER::CPackIndexResource resource;
    if ( CWorkbenchShell::ResourcesRootName == m_shell.m_browser->GetCurrentRootName() && GetResourceOfPath( path, resource ) )
        return CAssetMounter::NormalizePath( m_shell.m_resourceView->GetVfsPathOf( resource ) );
    return path;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::ShowResourceFolderSummary( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString text;
    UInt32 count = 0;
    UInt64 bytes = 0;
    if ( !m_shell.m_resourceView->GetFolderSummary( path, text, count, bytes ) )
        return;
    CORE::CDataNode data;
    data.SetName( "Resources" );
    data.SetAttribute( "Group", text );
    data.SetAttribute( "Resources", CORE::UInt32ToString( count ) );
    data.SetAttribute( "Size", CAssetPackSummary::FormatSize( bytes ) );
    const ASSETCONVERTER::CPackIndexDocument& manifest = m_shell.m_resourceView->GetManifest();
    data.SetAttribute( "Pack", manifest.identity.name );
    if ( !manifest.profile.packTypeName.IsNULLOrEmpty() )
        data.SetAttribute( "Type", manifest.profile.packTypeName );
    m_shell.SetInspector( data, GUI::CPropertyInspectorForm::TDescriptorMap() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetPresenter::AppendResourceInspector( CORE::CDataNode& data ) const
{GUCEF_TRACE;

    if ( !m_shell.m_hasSelectedResource || m_shell.m_selectedResourcePath != m_shell.m_assetContext.GetShownPath() )
        return;
    CORE::CDataNode* node = data.AddChild( "Resource" );
    node->SetAttribute( "Group", m_shell.m_resourceView->GetGroupTextOf( m_shell.m_selectedResource ) );
    node->SetAttribute( "Pack path", m_shell.m_selectedResource.path );
    node->SetAttribute( "Kind", m_shell.m_selectedResource.kind );
    if ( !m_shell.m_selectedResource.format.IsNULLOrEmpty() )
        node->SetAttribute( "Format", m_shell.m_selectedResource.format );
    node->SetAttribute( "File size", CAssetPackSummary::FormatSize( m_shell.m_selectedResource.size ) );
    UInt64 width = 0, height = 0, triangles = 0;
    if ( m_shell.m_selectedResource.GetStat( "width", width ) && m_shell.m_selectedResource.GetStat( "height", height ) )
        node->SetAttribute( "Pixels", CORE::UInt64ToString( width ) + " x " + CORE::UInt64ToString( height ) );
    if ( m_shell.m_selectedResource.GetStat( "triangles", triangles ) )
        node->SetAttribute( "Triangles", CORE::UInt64ToString( triangles ) );
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
