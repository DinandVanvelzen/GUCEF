/*
 *  AssetWorkbenchLib: the inspection of the surface of a model and of its reduced result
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H
#include "AssetWorkbenchLib_CWorkbenchSurfaceInspection.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSURFACEINSPECTION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#include "AssetWorkbenchLib_CCatalogWorkspace.h"
#define ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CCATALOGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#include "AssetWorkbenchLib_CPackValueTableModel.h"
#define ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H
#include "AssetWorkbenchLib_CSurfaceInspectionForm.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H
#include "AssetWorkbenchLib_CWorkbenchAssetPresenter.h"
#define ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHFRAME_H
#include "AssetWorkbenchLib_CWorkbenchFrame.h"
#define ASSETWORKBENCHLIB_CWORKBENCHFRAME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHFRAME_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#include "AssetWorkbenchLib_CWorkbenchReduction.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#include "AssetWorkbenchLib_CWorkbenchStageView.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEVIEW_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CREPORTVIEWFORM_H
#include "gucefGUI_CReportViewForm.h"
#define GUCEF_GUI_CREPORTVIEWFORM_H
#endif /* GUCEF_GUI_CREPORTVIEWFORM_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const FileMountPoint = "local-assetstore/surface-views";
const char* const FileMountName = "AssetWorkbench/surface-views";
const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;
const size_t MaxReportedSets = 4;
const UInt32 MaxWaitedFrames = 300;

/** A number that people read: no digits behind the point from ten on, two below */
CORE::CString
GetNumberText( Float32 value )
{GUCEF_TRACE;

    if ( value >= 10.0f )
        return CORE::UInt32ToString( (UInt32) ( value + 0.5f ) );
    return CPackValueTableModel::GetValueText( CORE::CVariant( floorf( value * 100.0f + 0.5f ) / 100.0f ) );
}

/*-------------------------------------------------------------------------*/

/** What was found on a side, in the view that is shown */
CORE::CString
DescribeFacts( const CSurfacePainter::CFacts& facts, CSurfacePainter::EView view )
{GUCEF_TRACE;

    CORE::CString text = CORE::UInt32ToString( facts.triangles ) + " triangles";
    if ( ( CSurfacePainter::VIEW_SHADED == view || CSurfacePainter::VIEW_DENSITY == view ) && facts.medianDensity > 0.0f )
        text += ", " + GetNumberText( facts.medianDensity ) + " texels per metre (most from " + GetNumberText( facts.lowDensity ) + " to " + GetNumberText( facts.highDensity ) + ")";
    if ( CSurfacePainter::VIEW_ISLANDS == view )
        text += ", " + CORE::UInt32ToString( facts.islands ) + ( 1 == facts.islands ? " island" : " islands" );
    if ( CSurfacePainter::VIEW_MISSED == view )
        text += facts.missedPart < 0.0f ? CORE::CString( ", no picture of missed texels" ) : ", rays missed on " + CSurfaceTransferReport::GetPercentText( facts.missedPart ) + " of the surface";
    if ( CSurfacePainter::VIEW_IMPORTANCE == view )
        text += ", importance from " + GetNumberText( facts.leastImportance ) + " to " + GetNumberText( facts.mostImportance );
    return text;
}

} // namespace

/*-------------------------------------------------------------------------*/

CWorkbenchSurfaceInspection::CWorkbenchSurfaceInspection( CWorkbenchShell& shell )
    : CORE::CObservingNotifier()
    , m_shell( shell )
    , m_loader( &shell.GetActivityService() )
    , m_view( shell.GetStage() )
    , m_job()
    , m_shownJob()
    , m_host( GUCEF_NULL )
    , m_form( GUCEF_NULL )
    , m_cacheFolder()
    , m_fileFolder()
    , m_subject()
    , m_waiting()
    , m_waitingPaint( CSurfacePainter::VIEW_SHADED )
    , m_paint( CSurfacePainter::VIEW_SHADED )
    , m_places()
    , m_named()
    , m_parts()
    , m_pickedPart( -1 )
    , m_distance( -1 )
    , m_elevation( 0 )
    , m_direction( 0 )
    , m_problem()
    , m_loadSerial( 0 )
    , m_fileSerial( 0 )
    , m_waitedFrames( 0 )
    , m_top( -1 )
    , m_isActive( false )
    , m_isStale( false )
{GUCEF_TRACE;

    TEventCallback callback( this, &CWorkbenchSurfaceInspection::OnJobFinished );
    SubscribeTo( &m_loader, CAssetLoader::LoadFinishedEvent, callback );
}

/*-------------------------------------------------------------------------*/

CWorkbenchSurfaceInspection::~CWorkbenchSurfaceInspection()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    Shutdown();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchSurfaceInspection::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchSurfaceInspection";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::Build( GUI::CGUIContext& context, GUI::CWidget* viewportHost, const CORE::CString& cacheFolder )
{GUCEF_TRACE;

    m_cacheFolder = cacheFolder;
    if ( GUCEF_NULL != m_form || GUCEF_NULL == viewportHost )
        return false;
    m_host = context.CreateWidget( "Panel", "SurfaceInspectionHost", viewportHost );
    if ( GUCEF_NULL == m_host )
        return false;
    m_host->SetProperty( GUI::EWidgetProperty_Position, "0,8 0,8" );
    m_host->SetProperty( GUI::EWidgetProperty_Size, "0,330 0,600" );
    m_host->SetProperty( GUI::EWidgetProperty_BackgroundColour, "24,26,32,235" );
    m_form = GUCEF_NEW CSurfaceInspectionForm( &context );
    if ( !m_form->Build( m_host, m_places.distances, m_places.elevations ) )
    {
        GUCEF_DELETE m_form;
        m_form = GUCEF_NULL;
        return false;
    }
    m_host->SetVisibility( false );
    m_view.SetShown( CSurfaceInspectionView::SHOWN_BOTH );
    TEventCallback callback( this, &CWorkbenchSurfaceInspection::OnFormAction );
    SubscribeTo( m_form, CSurfaceInspectionForm::ActionRequestedEvent, callback );
    CPackProjectSession* session = m_shell.GetPackProjectSession();
    if ( GUCEF_NULL != session )
    {
        TEventCallback projectCallback( this, &CWorkbenchSurfaceInspection::OnProjectChanged );
        SubscribeTo( session, CPackProjectSession::ProjectChangedEvent, projectCallback );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::SetJobRegistry( CWorkbenchJobRegistry* registry )
{GUCEF_TRACE;

    m_loader.SetJobRegistry( registry, "convert" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::Shutdown( void )
{GUCEF_TRACE;

    m_loader.Cancel();
    m_view.Unload();
    m_isActive = false;
    Forget();
    if ( !m_fileFolder.IsNULLOrEmpty() )
    {
        m_shell.GetMounter().Forget( m_fileFolder );
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( FileMountName );
        m_fileFolder.Clear();
    }
    GUCEF_DELETE m_form;
    m_form = GUCEF_NULL;
    m_host = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::FollowView( void )
{GUCEF_TRACE;

    // the modes of the workbench share the 3D view: the form goes to the one that has it
    GUI::CWidget* view = m_shell.GetStageView().GetHost();
    if ( GUCEF_NULL != m_host && GUCEF_NULL != view && view != m_host->GetParentWidget() && m_host->SetParentWidget( view ) )
        m_top = -1;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::MoveHome( void )
{GUCEF_TRACE;

    GUI::CWidget* home = m_shell.GetStageView().GetHomeHost();
    if ( GUCEF_NULL != m_host && GUCEF_NULL != home && home != m_host->GetParentWidget() )
        m_host->SetParentWidget( home );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::Report( const CORE::CString& message, const CORE::CString& details )
{GUCEF_TRACE;

    GUI::CReportViewForm* report = m_shell.GetReport();
    if ( GUCEF_NULL != report )
        report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_shell.GetShownPath(), message, details );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchSurfaceInspection: " << message << ": " << details );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::IsBusy( void ) const
{GUCEF_TRACE;

    return m_loader.IsBusy() || m_isStale || !m_waiting.GetSource().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::IsFormShown( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_host && m_host->IsVisible();
}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionForm*
CWorkbenchSurfaceInspection::GetForm( void ) const
{GUCEF_TRACE;

    return m_form;
}

/*-------------------------------------------------------------------------*/

const CSurfaceInspectionView&
CWorkbenchSurfaceInspection::GetStageModels( void ) const
{GUCEF_TRACE;

    return m_view;
}

/*-------------------------------------------------------------------------*/

const CSurfaceInspectionSubject&
CWorkbenchSurfaceInspection::GetSubject( void ) const
{GUCEF_TRACE;

    return m_subject;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::MakeSubjectOfShown( CSurfaceInspectionSubject& subject, CORE::CString& problem ) const
{GUCEF_TRACE;

    subject = CSurfaceInspectionSubject();
    problem.Clear();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() )
        problem = "Open a model first";
    else
    if ( m_shell.GetPresenter().HasPackPresentation() )
        problem = "A pack is shown: open the model itself";
    else
    if ( m_shell.GetRigEditSession().IsActive() || m_shell.GetRigEditSession().IsLoading() )
        problem = "The rig of the model is edited: save the edits and end the joint edit first";
    if ( !problem.IsNULLOrEmpty() )
        return false;
    const CORE::CString shown = CAssetMounter::NormalizePath( m_shell.GetShownPath() );
    const CPackProjectSession* session = m_shell.GetPackProjectSession();
    const CORE::CString itemId = GUCEF_NULL != session ? CSurfaceInspectionSubject::FindItemOfSource( *session, shown ) : CORE::CString::Empty;
    CORE::CString reason;
    if ( itemId.IsNULLOrEmpty() || !CSurfaceInspectionSubject::MakeOfItem( *session, itemId, CORE::CString::Empty, subject, reason ) )
        subject.SetSource( shown );
    // the reduction is what was asked for last
    const CWorkbenchReduction* reduction = m_shell.GetReduction();
    if ( GUCEF_NULL != reduction && reduction->HasResult() )
    {
        const CPackAssetConverter::SRequest& request = reduction->GetResultRequest();
        subject.SetResult( reduction->GetResultFile(), "/" + CPackAssetConverter::GetCacheMountPoint( request ) + "/intermediate", request.assetPath );
        ASSETCONVERTER::CSurfaceTransferSettings settings;
        const bool isRead = settings.Deserialize( request.transfer, reason );
        subject.SetWantedDensity( isRead && settings.m_pixelSizeAtNearest > 0.0f ? settings.m_quality / settings.m_pixelSizeAtNearest : 0.0f );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::OpenForm( CORE::CString& problem )
{GUCEF_TRACE;

    CSurfaceInspectionSubject subject;
    if ( !MakeSubjectOfShown( subject, problem ) )
        return false;
    OpenWhenShown( subject, m_paint );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::OpenWhenShown( const CSurfaceInspectionSubject& subject, CSurfacePainter::EView view )
{GUCEF_TRACE;

    m_waiting = subject;
    m_waiting.SetSource( CAssetMounter::NormalizePath( subject.GetSource() ) );
    m_waitingPaint = view;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::CloseForm( void )
{GUCEF_TRACE;

    m_waiting = CSurfaceInspectionSubject();
    m_loader.Cancel();
    Leave();
    Forget();
    if ( GUCEF_NULL != m_host )
        m_host->SetVisibility( false );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::Leave( void )
{GUCEF_TRACE;

    m_view.Unload();
    m_shownJob.Unlink();
    if ( !m_isActive )
        return;
    m_isActive = false;
    m_distance = -1;
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !m_shell.GetModelView().IsLoaded() )
        return;
    m_shell.GetModelView().GetStageModel().SetVisible( true );
    m_shell.GetController().SetFieldOfView( CWorkbenchAssetPresenter::GetDefaultFieldOfView() );
    m_shell.GetModelView().FrameInController( m_shell.GetController() );
    m_shell.GetStage().MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::Forget( void )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<(UInt32) CSurfaceInspectionJob::SIDE_COUNT; ++s )
        m_models[ s ].Unlink();
    m_shownJob.Unlink();
    m_subject = CSurfaceInspectionSubject();
    m_named.clear();
    m_parts.clear();
    m_pickedPart = -1;
    m_problem.Clear();
    m_isStale = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::OnModelChanged( void )
{GUCEF_TRACE;

    m_isStale = IsFormShown();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::OnViewUnloaded( void )
{GUCEF_TRACE;

    if ( m_loader.IsBusy() )
        m_loader.Cancel();
    m_view.Unload();
    m_shownJob.Unlink();
    m_isActive = false;
    m_isStale = IsFormShown();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::Update( Int32 top )
{GUCEF_TRACE;

    m_loader.Update();
    const bool isWaiting = !m_waiting.GetSource().IsNULLOrEmpty() && !m_shell.IsOpening() && !m_shell.IsRevealPending();
    const bool isThere = isWaiting && ASSETKIND_MODEL == m_shell.GetShownKind() && m_waiting.GetSource() == CAssetMounter::NormalizePath( m_shell.GetShownPath() );
    // an asset that is opened can take some frames before its loader starts
    m_waitedFrames = isWaiting && !isThere ? m_waitedFrames + 1 : 0;
    if ( isThere || m_waitedFrames > MaxWaitedFrames )
    {
        m_waitedFrames = 0;
        const CSurfaceInspectionSubject subject = m_waiting;
        m_waiting = CSurfaceInspectionSubject();
        if ( isThere && GUCEF_NULL != m_host )
        {
            // the grid of the catalog has a small preview only: the form belongs over the large view
            CCatalogWorkspace* catalog = m_shell.GetCatalogWorkspace();
            CWorkbenchFrame* frame = m_shell.GetFrame();
            if ( GUCEF_NULL != catalog && GUCEF_NULL != frame && CCatalogWorkspace::WorkspaceId == frame->GetWorkspaces().GetActiveId() && CCatalogWorkspace::STATE_VIEWER != catalog->GetState() )
                catalog->ShowViewer( m_shell.GetShownPath() );
            Forget();
            m_subject = subject;
            m_paint = m_waitingPaint;
            FollowView();
            m_host->SetVisibility( true );
            if ( !Start( m_problem ) )
                Report( "The surface cannot be inspected", m_problem );
        }
        else
            Report( "The surface cannot be inspected", "The model " + subject.GetSource() + " is not shown" );
        RefreshForm();
    }
    if ( !IsFormShown() )
        return;
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() )
    {
        if ( !m_shell.IsOpening() )
            CloseForm();
        return;
    }
    if ( m_isStale && !m_shell.IsOpening() )
    {
        m_isStale = false;
        const CWorkbenchReduction* reduction = m_shell.GetReduction();
        const bool isSameModel = m_subject.GetSource() == CAssetMounter::NormalizePath( m_shell.GetShownPath() );
        CSurfaceInspectionSubject subject = m_subject;
        const bool wasOfReduction = 0 == m_subject.GetResultFolder().HasSubstr( "/wbpw_reduce_", true );
        if ( !isSameModel || wasOfReduction || ( GUCEF_NULL != reduction && reduction->HasResult() ) )
            if ( !MakeSubjectOfShown( subject, m_problem ) )
            {
                const CORE::CString problem = m_problem;
                CloseForm();
                Report( "The surface cannot be inspected", problem );
                return;
            }
        if ( subject != m_subject || !m_isActive )
        {
            const TInspectedModelPtr source = m_models[ CSurfaceInspectionJob::SIDE_SOURCE ];
            const Int32 distance = m_distance;
            Forget();
            m_distance = distance;
            m_subject = subject;
            if ( isSameModel )
                m_models[ CSurfaceInspectionJob::SIDE_SOURCE ] = source;
            Start( m_problem );
            RefreshForm();
        }
    }
    if ( m_isActive && m_loadSerial != m_shell.GetModelView().GetLoadSerial() )
    {
        // the model that is reduced is loaded again: the view stays where it is
        const COrbitController::SCameraState camera = m_shell.GetController().GetState();
        HideShownModel();
        ApplyCamera();
        m_shell.GetController().SetTarget( camera.target );
        m_shell.GetController().SetAngles( camera.yaw, camera.pitch );
        m_shell.GetController().SetDistance( camera.distance );
    }
    FollowView();
    if ( top != m_top )
    {
        m_top = top;
        m_host->SetProperty( GUI::EWidgetProperty_Position, "0,8 0," + CORE::Int32ToString( top ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::HideShownModel( void )
{GUCEF_TRACE;

    m_shell.GetModelView().GetStageModel().SetVisible( false );
    m_loadSerial = m_shell.GetModelView().GetLoadSerial();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchSurfaceInspection::GetFileFolder( void )
{GUCEF_TRACE;

    if ( !m_fileFolder.IsNULLOrEmpty() )
        return m_fileFolder;
    const CORE::CString folder = CORE::CombinePath( m_cacheFolder, "surface-views" );
    if ( !CORE::DirExists( folder ) )
        CORE::CreateDirs( folder );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.MountArchive( FileMountName, folder, VFS::CVFS::FileSystemArchiveTypeName, FileMountPoint, true, false, folder ) )
        return CORE::CString::Empty;
    m_fileFolder = FileMountPoint;
    // the files of an earlier run
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, m_fileFolder, false, true, CORE::CString::Empty );
    for ( size_t f=0; f<files.size(); ++f )
        vfs.DeleteFile( ASSETCONVERTER::CVfsPaths::Join( m_fileFolder, ASSETCONVERTER::CVfsPaths::NameOf( files[ f ] ) ), true );
    m_shell.GetMounter().Adopt( m_fileFolder );
    return m_fileFolder;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::Start( CORE::CString& problem )
{GUCEF_TRACE;

    m_problem.Clear();
    if ( m_subject.GetSource().IsNULLOrEmpty() )
    {
        problem = "Open a model first";
        return false;
    }
    m_loader.Cancel();
    CSurfaceInspectionJob* job = GUCEF_NEW CSurfaceInspectionJob();
    TAssetLoadJobPtr made( job );
    job->SetPlace( CSurfaceInspectionJob::SIDE_SOURCE, m_subject.GetSource(), CORE::CString::Empty, CORE::CString::Empty );
    job->SetPlace( CSurfaceInspectionJob::SIDE_RESULT, m_subject.GetResult(), m_subject.GetResultFolder(), m_subject.GetAssetPath() );
    for ( UInt32 s=0; s<(UInt32) CSurfaceInspectionJob::SIDE_COUNT; ++s )
        job->SetModel( (CSurfaceInspectionJob::ESide) s, m_models[ s ] );
    CSurfacePainter::CInput input;
    input.wantedDensity = m_subject.GetWantedDensity();
    ReadParts();
    input.parts = m_named;
    input.hasPickedPart = m_pickedPart >= 0;
    if ( input.hasPickedPart )
        input.pickedPart = m_parts[ m_pickedPart ];
    // a stage that loads files itself shows the colours of the vertices as they are
    const bool loadsFiles = m_shell.GetBackend()->GetCapabilities().Has( CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT );
    input.isLinear = !loadsFiles;
    job->SetView( m_paint, input );
    if ( loadsFiles )
    {
        const CORE::CString folder = GetFileFolder();
        if ( folder.IsNULLOrEmpty() )
        {
            problem = "The cache folder " + m_cacheFolder + " cannot be written";
            return false;
        }
        job->SetExport( "/" + folder, "view" + CORE::UInt32ToString( ++m_fileSerial ) );
    }
    m_job = made;
    m_loader.DescribeNext( "convert", "inspect", m_subject.GetSource() );
    m_loader.Begin( m_job, "Looking at the surface of " + ASSETCONVERTER::CVfsPaths::NameOf( m_subject.GetSource() ) );
    RefreshForm();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::ShowSide( const CSurfaceInspectionJob& job, CSurfaceInspectionJob::ESide side )
{GUCEF_TRACE;

    if ( !job.HasShown( side ) )
    {
        if ( !job.GetProblemOfSide( side ).IsNULLOrEmpty() )
            m_problem = ( CSurfaceInspectionJob::SIDE_SOURCE == side ? "Source: " : "Result: " ) + job.GetProblemOfSide( side );
        return false;
    }
    CORE::CString problem;
    bool isShown = false;
    if ( m_shell.GetBackend()->GetCapabilities().Has( CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT ) )
    {
        const bool isPainted = CSurfacePainter::VIEW_SHADED != job.GetView();
        CORE::CString name;
        const CORE::CString group = m_shell.GetMounter().GetResourceGroup( job.GetShownFile( side ), name );
        if ( group.IsNULLOrEmpty() )
            problem = job.GetShownFile( side ) + " is not in a mount";
        else
            isShown = m_view.LoadFile( side, group, name, job.GetBounds( side ), isPainted, problem );
    }
    else
        isShown = m_view.LoadScene( side, job.GetShownScene( side ), job.GetBounds( side ), problem );
    if ( !isShown )
        m_problem = problem;
    return isShown;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::OnJobFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    TAssetLoadJobPtr finished = m_job;
    m_job.Unlink();
    if ( finished.IsNULL() )
        return;
    if ( CAssetLoader::OUTCOME_SUCCEEDED != m_loader.GetLastOutcome() )
    {
        m_problem = m_loader.GetLastProblem().IsNULLOrEmpty() ? CORE::CString( "Cancelled" ) : m_loader.GetLastProblem();
        if ( CAssetLoader::OUTCOME_FAILED == m_loader.GetLastOutcome() )
            Report( "The surface cannot be inspected", m_problem );
        RefreshForm();
        return;
    }
    const CSurfaceInspectionJob& job = static_cast< const CSurfaceInspectionJob& >( *finished );
    const bool wasActive = m_isActive;
    const bool wasSideBySide = m_view.IsSideBySide();
    m_view.Unload();
    m_shownJob = finished;
    // the files of both sides are new to the resource group they share; doing it for each would take away the first model
    if ( CSurfacePainter::VIEW_SHADED != job.GetView() && !m_fileFolder.IsNULLOrEmpty() )
        m_shell.GetMounter().InvalidateResourceGroup( m_fileFolder );
    for ( UInt32 s=0; s<(UInt32) CSurfaceInspectionJob::SIDE_COUNT; ++s )
    {
        m_models[ s ] = job.GetModel( (CSurfaceInspectionJob::ESide) s );
        ShowSide( job, (CSurfaceInspectionJob::ESide) s );
    }
    if ( !m_problem.IsNULLOrEmpty() )
        Report( "Not all of the surface can be shown", m_problem );
    ReadParts();
    if ( !m_view.IsLoaded() )
    {
        // nothing to look at: the model of the workbench is shown again
        const CORE::CString problem = m_problem;
        Leave();
        m_problem = problem;
        RefreshForm();
        return;
    }
    m_isActive = true;
    HideShownModel();
    if ( !wasActive || wasSideBySide != m_view.IsSideBySide() )
        ApplyCamera();
    m_view.Arrange( m_shell.GetController().GetYaw() );
    RefreshForm();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::ApplyCamera( void )
{GUCEF_TRACE;

    COrbitController& controller = m_shell.GetController();
    COrbitController::SVector3 center;
    Float32 radius = 1.0f;
    m_view.GetBoundingSphere( center, radius );
    const bool isPlaced = m_distance >= 0 && (size_t) m_distance < m_places.distances.size() && m_elevation < m_places.elevations.size();
    controller.SetFieldOfView( isPlaced ? m_places.verticalFieldOfView : CWorkbenchAssetPresenter::GetDefaultFieldOfView() );
    if ( isPlaced )
        controller.SetAngles( 360.0f * DegreesToRadians * (Float32) m_direction / (Float32) m_places.directions, m_places.elevations[ m_elevation ] * DegreesToRadians );
    controller.SetBounds( center, radius );
    controller.SetMinimumFarClip( 0.0f );
    if ( isPlaced )
        controller.SetDistance( m_places.distances[ m_distance ] );
    m_view.Arrange( controller.GetYaw() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::OnCameraMoved( const COrbitController& controller )
{GUCEF_TRACE;

    if ( !m_isActive )
        return;
    m_view.Arrange( controller.GetYaw() );
    if ( m_distance >= 0 && fabsf( controller.GetDistance() / m_places.distances[ m_distance ] - 1.0f ) > 0.001f )
    {
        // moved by hand
        m_distance = -1;
        RefreshForm();
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::SetView( CSurfacePainter::EView view, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsFormShown() )
    {
        problem = "The surface is not inspected";
        return false;
    }
    m_paint = view;
    const bool isStarted = Start( problem );
    RefreshForm();
    return isStarted;
}

/*-------------------------------------------------------------------------*/

CSurfacePainter::EView
CWorkbenchSurfaceInspection::GetView( void ) const
{GUCEF_TRACE;

    return m_paint;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::SetShown( CSurfaceInspectionView::EShown shown )
{GUCEF_TRACE;

    m_view.SetShown( shown );
    if ( m_isActive )
        ApplyCamera();
    RefreshForm();
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CSurfaceComparison::CSettings&
CWorkbenchSurfaceInspection::GetPlaces( void ) const
{GUCEF_TRACE;

    return m_places;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::LookFrom( Int32 distance, UInt32 elevation, UInt32 direction, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_isActive )
    {
        problem = "No surface is shown";
        return false;
    }
    if ( distance >= (Int32) m_places.distances.size() || elevation >= m_places.elevations.size() || direction >= m_places.directions )
    {
        problem = "The comparison does not look from there";
        return false;
    }
    m_distance = distance < 0 ? -1 : distance;
    m_elevation = elevation;
    m_direction = direction;
    if ( m_distance < 0 )
        m_shell.GetController().SetAngles( 360.0f * DegreesToRadians * (Float32) m_direction / (Float32) m_places.directions, m_places.elevations[ m_elevation ] * DegreesToRadians );
    ApplyCamera();
    RefreshForm();
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkbenchSurfaceInspection::GetDistance( void ) const
{GUCEF_TRACE;

    return m_distance;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchSurfaceInspection::GetElevation( void ) const
{GUCEF_TRACE;

    return m_elevation;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchSurfaceInspection::GetDirection( void ) const
{GUCEF_TRACE;

    return m_direction;
}

/*-------------------------------------------------------------------------*/

const CModelPartImportance::TPartVector&
CWorkbenchSurfaceInspection::GetParts( void ) const
{GUCEF_TRACE;

    return m_parts;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::ReadParts( void )
{GUCEF_TRACE;

    const bool hasPicked = m_pickedPart >= 0 && (size_t) m_pickedPart < m_parts.size();
    const CModelPartImportance::CPart picked = hasPicked ? m_parts[ m_pickedPart ] : CModelPartImportance::CPart();
    m_named.clear();
    m_parts.clear();
    m_pickedPart = -1;
    const CPackProjectSession* session = m_shell.GetPackProjectSession();
    const ASSETCONVERTER::CPackProjectItem* item = GUCEF_NULL != session && session->IsOpen() ? session->GetProject().FindItem( m_subject.GetItemId() ) : GUCEF_NULL;
    if ( GUCEF_NULL != item )
        m_named = item->GetParts();
    const TInspectedModelPtr& model = m_models[ CSurfaceInspectionJob::SIDE_SOURCE ];
    if ( model.IsNULL() )
        return;
    CModelPartImportance::GetPartsOfModel( model->GetScene(), m_named, m_parts );
    if ( hasPicked )
        m_pickedPart = CModelPartImportance::Find( m_parts, picked.m_kind, picked.m_name );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::PickPart( Int32 part, CORE::CString& problem )
{GUCEF_TRACE;

    if ( part >= (Int32) m_parts.size() )
    {
        problem = "The model has no such part";
        return false;
    }
    m_pickedPart = part < 0 ? -1 : part;
    if ( m_pickedPart >= 0 && GUCEF_NULL != m_form )
        m_form->SetImportance( CPackValueTableModel::GetValueText( CORE::CVariant( m_parts[ m_pickedPart ].m_importance ) ) );
    // the part is shown in the view of the importance only
    if ( m_pickedPart >= 0 )
        m_paint = CSurfacePainter::VIEW_IMPORTANCE;
    const bool isStarted = CSurfacePainter::VIEW_IMPORTANCE != m_paint || Start( problem );
    RefreshForm();
    return isStarted;
}

/*-------------------------------------------------------------------------*/

Int32
CWorkbenchSurfaceInspection::GetPickedPart( void ) const
{GUCEF_TRACE;

    return m_pickedPart;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::CanSetParts( void ) const
{GUCEF_TRACE;

    const CPackProjectSession* session = m_shell.GetPackProjectSession();
    return GUCEF_NULL != session && session->IsOpen() && GUCEF_NULL != session->GetProject().FindItem( m_subject.GetItemId() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::ChangeParts( const CModelPartImportance::TPartVector& parts, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CanSetParts() )
    {
        problem = "The model is no item of the open pack project, which keeps the importance of its parts: add it as an item first";
        return false;
    }
    CPackProjectSession* session = m_shell.GetPackProjectSession();
    CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
    CModelPartImportance::AddChange( *session->GetProject().FindItem( m_subject.GetItemId() ), parts, operations );
    return session->EditItems( operations, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::SetPartImportance( CModelPartImportance::TPartKind kind, const CORE::CString& name, Float32 importance, CORE::CString& problem )
{GUCEF_TRACE;

    CModelPartImportance::TPartVector parts = m_named;
    return CModelPartImportance::Set( parts, kind, name, importance, problem ) && ChangeParts( parts, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::RemovePartImportance( CModelPartImportance::TPartKind kind, const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    CModelPartImportance::TPartVector parts = m_named;
    if ( !CModelPartImportance::Remove( parts, kind, name ) )
    {
        problem = "The part has no importance of its own";
        return false;
    }
    return ChangeParts( parts, problem );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::OnProjectChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !IsFormShown() )
        return;
    // also an undo, and an edit by a tool
    ReadParts();
    if ( CSurfacePainter::VIEW_IMPORTANCE == m_paint && m_isActive )
        Start( m_problem );
    RefreshForm();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchSurfaceInspection::GetContactSheet( void ) const
{GUCEF_TRACE;

    const CSurfaceTransferReport* report = GetTransferReport();
    CORE::CString sheet;
    // the one that asks for a look goes first
    for ( size_t c=0; GUCEF_NULL != report && c<report->GetComparisons().size(); ++c )
        if ( !report->GetComparisons()[ c ].GetSheet().IsNULLOrEmpty() && ( sheet.IsNULLOrEmpty() || report->GetComparisons()[ c ].IsAboveLimit() ) )
            sheet = report->GetComparisons()[ c ].GetSheet();
    return sheet;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSurfaceInspection::ShowContactSheet( CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString sheet = GetContactSheet();
    if ( sheet.IsNULLOrEmpty() )
    {
        problem = "The conversion compared nothing";
        return false;
    }
    // a copy: the folder of a reduction goes when another asset is shown
    const CORE::CString folder = GetFileFolder();
    const CORE::CString copy = ASSETCONVERTER::CVfsPaths::Join( folder, ASSETCONVERTER::CVfsPaths::WithoutExtension( ASSETCONVERTER::CVfsPaths::NameOf( m_subject.GetSource() ) ) + "_comparison.png" );
    if ( folder.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().CopyFileContent( sheet, copy, true ) )
    {
        problem = "The contact sheet " + sheet + " cannot be read";
        return false;
    }
    CloseForm();
    return m_shell.OpenVfsSelection( copy );
}

/*-------------------------------------------------------------------------*/

const CSurfaceTransferReport*
CWorkbenchSurfaceInspection::GetTransferReport( void ) const
{GUCEF_TRACE;

    const TInspectedModelPtr& model = m_models[ CSurfaceInspectionJob::SIDE_RESULT ];
    return model.IsNULL() ? GUCEF_NULL : &model->GetReport();
}

/*-------------------------------------------------------------------------*/

const CSurfacePainter::CFacts*
CWorkbenchSurfaceInspection::GetFacts( CSurfaceInspectionJob::ESide side ) const
{GUCEF_TRACE;

    if ( m_shownJob.IsNULL() || !m_view.HasModel( side ) )
        return GUCEF_NULL;
    return &static_cast< const CSurfaceInspectionJob& >( *m_shownJob ).GetFacts( side );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchSurfaceInspection::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchSurfaceInspection::GetReport( void ) const
{GUCEF_TRACE;

    if ( !m_isActive )
        return m_problem.IsNULLOrEmpty() ? CORE::CString( "No surface is inspected" ) : m_problem;
    CORE::CString text;
    const CSurfacePainter::CFacts* source = GetFacts( CSurfaceInspectionJob::SIDE_SOURCE );
    const CSurfacePainter::CFacts* result = GetFacts( CSurfaceInspectionJob::SIDE_RESULT );
    if ( GUCEF_NULL != source )
        text = "Source: " + DescribeFacts( *source, m_paint );
    if ( GUCEF_NULL != result )
        text += ( text.IsNULLOrEmpty() ? "" : "\n" ) + ( "Result: " + DescribeFacts( *result, m_paint ) );
    if ( !m_problem.IsNULLOrEmpty() )
        text += "\n" + m_problem;
    if ( m_subject.GetResult().IsNULLOrEmpty() )
        text += "\nThe model was not converted: reduce it, or build its pack item, to compare it with the result";
    const CSurfaceTransferReport* report = GetTransferReport();
    if ( GUCEF_NULL == report )
        return text;
    CSurfaceTransferReport::CView view;
    if ( m_distance >= 0 && report->FindView( m_places.distances[ m_distance ], m_places.elevations[ m_elevation ], m_direction, view ) )
        text += "\nFrom here: difference " + CSurfaceTransferReport::GetPercentText( view.GetDifference() ) + ", worst area " + CSurfaceTransferReport::GetPercentText( view.GetLocalDifference() ) +
                ( view.IsAboveLimit() ? ", above the limit" : "" );
    for ( size_t s=0; s<report->GetTextureSets().size() && s<MaxReportedSets; ++s )
        text += "\nBake: " + CSurfaceTransferReport::Describe( report->GetTextureSets()[ s ] );
    if ( report->GetTextureSets().size() > MaxReportedSets )
        text += "\nand " + CORE::UInt32ToString( (UInt32) ( report->GetTextureSets().size() - MaxReportedSets ) ) + " more bakes";
    for ( size_t c=0; c<report->GetComparisons().size() && c<MaxReportedSets; ++c )
        text += "\nAll places: " + CSurfaceTransferReport::Describe( report->GetComparisons()[ c ] ) + ( report->GetComparisons()[ c ].IsAboveLimit() ? ", above a limit" : "" );
    if ( report->IsEmpty() )
        text += "\nThe conversion baked no textures";
    return text;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::RefreshForm( void )
{GUCEF_TRACE;

    if ( !IsFormShown() || GUCEF_NULL == m_form )
        return;
    m_form->SetTitle( "Surface of " + ( m_subject.GetItemId().IsNULLOrEmpty() ? ASSETCONVERTER::CVfsPaths::NameOf( m_subject.GetSource() ) : "item " + m_subject.GetItemId() ) );
    m_form->SetView( m_paint );
    m_form->SetShown( m_view.GetShown() );
    m_form->SetCamera( m_distance, m_elevation );
    m_form->SetParts( m_parts, m_pickedPart );
    const bool hasPicked = m_pickedPart >= 0;
    m_form->SetState( hasPicked && CanSetParts(), hasPicked && CModelPartImportance::Find( m_named, m_parts[ m_pickedPart ].m_kind, m_parts[ m_pickedPart ].m_name ) >= 0, !GetContactSheet().IsNULLOrEmpty() );
    CORE::CString::StringVector scale;
    const CSurfacePainter::CFacts* facts = GetFacts( CSurfaceInspectionJob::SIDE_RESULT );
    if ( GUCEF_NULL == facts )
        facts = GetFacts( CSurfaceInspectionJob::SIDE_SOURCE );
    for ( UInt32 c=0; c<5 && GUCEF_NULL != facts; ++c )
    {
        if ( CSurfacePainter::VIEW_IMPORTANCE == m_paint )
            scale.push_back( CORE::UInt32ToString( c ) );
        else
        if ( CSurfacePainter::VIEW_DENSITY == m_paint )
            scale.push_back( GetNumberText( 0.25f * facts->usedDensity * (Float32) ( 1u << c ) ) );
    }
    m_form->SetScale( m_paint, scale );
    m_form->SetStatus( m_loader.IsBusy() ? CORE::CString( "Working ..." ) : GetReport() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSurfaceInspection::OnFormAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* data = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == data || GUCEF_NULL == m_form )
        return;
    const CORE::CString action = data->GetData();
    CORE::CString problem;
    bool isDone = true;
    if ( CSurfaceInspectionForm::ActionView == action )
        isDone = SetView( m_form->GetView(), problem );
    else
    if ( CSurfaceInspectionForm::ActionShown == action )
        SetShown( m_form->GetShown() );
    else
    if ( CSurfaceInspectionForm::ActionCamera == action )
        isDone = LookFrom( m_form->GetDistance(), m_form->GetElevation(), m_direction, problem );
    else
    if ( CSurfaceInspectionForm::ActionTurn == action )
        isDone = LookFrom( m_distance, m_elevation, ( m_direction + 1 ) % m_places.directions, problem );
    else
    if ( CSurfaceInspectionForm::ActionPart == action )
        isDone = PickPart( m_form->GetPart(), problem );
    else
    if ( CSurfaceInspectionForm::ActionSheet == action )
        isDone = ShowContactSheet( problem );
    else
    if ( CSurfaceInspectionForm::ActionClose == action )
        CloseForm();
    else
    if ( m_pickedPart >= 0 && (size_t) m_pickedPart < m_parts.size() )
    {
        const CModelPartImportance::CPart part = m_parts[ m_pickedPart ];
        if ( CSurfaceInspectionForm::ActionRemovePart == action )
            isDone = RemovePartImportance( part.m_kind, part.m_name, problem );
        else
            isDone = SetPartImportance( part.m_kind, part.m_name, CORE::StringToFloat( m_form->GetImportance(), -1.0f ), problem );
    }
    if ( !isDone )
    {
        Report( "Inspect the surface", problem );
        m_form->SetStatus( problem );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
