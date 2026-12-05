/*
 *  AssetWorkbenchLib: weight painting of the workbench: the panel, the test strip, the legend and the glTF export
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#include "gucefCORE_CNativeFileSystemAccess.h"
#define GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H
#endif /* GUCEF_CORE_CNATIVEFILESYSTEMACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUI_CDIRECTORYSAVEDIALOGFORM_H
#include "gucefGUI_CDirectorySaveDialogForm.h"
#define GUCEF_GUI_CDIRECTORYSAVEDIALOGFORM_H
#endif /* GUCEF_GUI_CDIRECTORYSAVEDIALOGFORM_H ? */

#ifndef GUCEF_GUI_CVIEWPORTFORM_H
#include "gucefGUI_CViewportForm.h"
#define GUCEF_GUI_CVIEWPORTFORM_H
#endif /* GUCEF_GUI_CVIEWPORTFORM_H ? */

#ifndef GUCEF_GUI_CREPORTVIEWFORM_H
#include "gucefGUI_CReportViewForm.h"
#define GUCEF_GUI_CREPORTVIEWFORM_H
#endif /* GUCEF_GUI_CREPORTVIEWFORM_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPRESENTATIONJOB_H
#include "AssetWorkbenchLib_CPackPresentationJob.h"
#define ASSETWORKBENCHLIB_CPACKPRESENTATIONJOB_H
#endif /* ASSETWORKBENCHLIB_CPACKPRESENTATIONJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CJOINTPICKTOOL_H
#include "AssetWorkbenchLib_CJointPickTool.h"
#define ASSETWORKBENCHLIB_CJOINTPICKTOOL_H
#endif /* ASSETWORKBENCHLIB_CJOINTPICKTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#include "AssetWorkbenchLib_CSkeletonOverlay.h"
#define ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#endif /* ASSETWORKBENCHLIB_CSKELETONOVERLAY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#include "AssetWorkbenchLib_CWorkbenchWeightPaint.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DisplayToggle = "display";
const Int32 PanelWidth = 320;
const char* const LocalRootName = "This computer";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchWeightPaint::CWorkbenchWeightPaint( CWorkbenchShell& shell )
    : CORE::CObservingNotifier()
    , m_shell( shell )
    , m_tool( shell.GetStage(), shell.GetController(), shell.GetModelView(), shell.GetRigSelection(), shell.GetRigEditSession(), shell.GetJointEditTool(), &shell.GetActivityService() )
    , m_context( GUCEF_NULL )
    , m_panelHost( GUCEF_NULL )
    , m_legendHost( GUCEF_NULL )
    , m_homeHost( GUCEF_NULL )
    , m_settingsForm( GUCEF_NULL )
    , m_testForm( GUCEF_NULL )
    , m_legend( GUCEF_NULL )
    , m_exportDialog( GUCEF_NULL )
    , m_cacheFolder()
    , m_exportFolder()
    , m_pendingExport()
    , m_exportMount()
    , m_legendBones()
    , m_legendMode( -1 )
    , m_panelTop( -1 )
    , m_legendWidth( 0 )
    , m_exportSerial( 0 )
    , m_pending( false )
    , m_wasOn( false )
    , m_pickBefore( false )
    , m_panelDirty( true )
{GUCEF_TRACE;

    TEventCallback toolCallback( this, &CWorkbenchWeightPaint::OnToolEvent );
    SubscribeTo( &m_tool, CWeightPaintTool::StateChangedEvent, toolCallback );
    SubscribeTo( &m_tool, CWeightPaintTool::StrokeCommittedEvent, toolCallback );
    TEventCallback sessionCallback( this, &CWorkbenchWeightPaint::OnSessionEvent );
    SubscribeTo( &shell.GetRigEditSession(), CRigEditSession::LoadedEvent, sessionCallback );
    SubscribeTo( &shell.GetRigEditSession(), CRigEditSession::ChangedEvent, sessionCallback );
    SubscribeTo( &shell.GetRigEditSession(), CRigEditSession::EndedEvent, sessionCallback );
    SubscribeTo( &shell.GetRigEditSession(), CRigEditSession::ExportedEvent, sessionCallback );
}

/*-------------------------------------------------------------------------*/

CWorkbenchWeightPaint::~CWorkbenchWeightPaint()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWeightPaint::Build( GUI::CGUIContext& context, GUI::CWidget* viewportHost, const CORE::CString& cacheFolder )
{GUCEF_TRACE;

    // built already, or partly: Shutdown() first
    if ( GUCEF_NULL != m_settingsForm )
        return false;

    m_context = &context;
    m_cacheFolder = cacheFolder;
    if ( GUCEF_NULL == viewportHost )
        return false;
    // the paint panel over the 3D view at the right, while painting
    m_homeHost = viewportHost;
    m_panelHost = context.CreateWidget( "Panel", "WeightPaintHost", viewportHost );
    m_legendHost = context.CreateWidget( "Panel", "WeightLegendHost", viewportHost );
    if ( GUCEF_NULL == m_panelHost || GUCEF_NULL == m_legendHost )
        return false;
    m_panelHost->SetProperty( GUI::EWidgetProperty_Position, "1,-328 0,8" );
    m_panelHost->SetProperty( GUI::EWidgetProperty_Size, "0,320 1,-44" );
    m_panelHost->SetProperty( GUI::EWidgetProperty_BackgroundColour, "24,26,32,235" );
    m_settingsForm = GUCEF_NEW CWeightPaintSettingsForm( &context );
    if ( !m_settingsForm->Build( m_panelHost ) )
    {
        GUCEF_DELETE m_settingsForm;
        m_settingsForm = GUCEF_NULL;
        return false;
    }
    m_testForm = GUCEF_NEW CRigTestStripForm( &context );
    if ( !m_testForm->Build( m_settingsForm->GetExtensionPlace() ) )
    {
        GUCEF_DELETE m_testForm;
        m_testForm = GUCEF_NULL;
        return false;
    }
    m_panelHost->SetVisibility( false );
    // the legend at the bottom left, above the banner of the rig edit
    const CORE::CString width = CORE::Int32ToString( CWeightLegendForm::Width );
    const CORE::CString height = CORE::Int32ToString( CWeightLegendForm::Height );
    m_legendHost->SetProperty( GUI::EWidgetProperty_Position, "0,8 1,-" + CORE::Int32ToString( CWeightLegendForm::Height + 34 ) );
    m_legendHost->SetProperty( GUI::EWidgetProperty_Size, "0," + width + " 0," + height );
    m_legendHost->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    m_legend = GUCEF_NEW CWeightLegendForm( &context );
    if ( !m_legend->Build( m_legendHost ) )
    {
        GUCEF_DELETE m_legend;
        m_legend = GUCEF_NULL;
        return false;
    }
    m_legendHost->SetVisibility( false );

    TEventCallback formCallback( this, &CWorkbenchWeightPaint::OnFormEvent );
    SubscribeTo( m_settingsForm, CWeightPaintSettingsForm::SettingsChangedEvent, formCallback );
    SubscribeTo( m_settingsForm, CWeightPaintSettingsForm::BoneChosenEvent, formCallback );
    SubscribeTo( m_settingsForm, CWeightPaintSettingsForm::CompactChangedEvent, formCallback );
    SubscribeTo( m_settingsForm, CWeightPaintSettingsForm::ActionRequestedEvent, formCallback );
    SubscribeTo( m_testForm, CRigTestStripForm::SettingsChangedEvent, formCallback );
    SubscribeTo( m_testForm, CRigTestStripForm::ResetRequestedEvent, formCallback );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::Shutdown( void )
{GUCEF_TRACE;

    m_pending = false;
    m_pendingExport.Clear();
    m_tool.Shutdown();
    ReleaseExportMount();
    GUCEF_DELETE m_exportDialog;
    m_exportDialog = GUCEF_NULL;
    GUCEF_DELETE m_testForm;
    m_testForm = GUCEF_NULL;
    GUCEF_DELETE m_settingsForm;
    m_settingsForm = GUCEF_NULL;
    GUCEF_DELETE m_legend;
    m_legend = GUCEF_NULL;
    m_panelHost = GUCEF_NULL;
    m_legendHost = GUCEF_NULL;
    m_context = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWeightPaintTool&
CWorkbenchWeightPaint::GetTool( void )
{GUCEF_TRACE;

    return m_tool;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::Report( bool ok, const CORE::CString& message, const CORE::CString& details )
{GUCEF_TRACE;

    GUI::CReportViewForm* report = m_shell.GetReport();
    if ( GUCEF_NULL != report )
        report->AddEntry( ok ? GUI::CReportViewForm::SEVERITY_INFO : GUI::CReportViewForm::SEVERITY_WARNING, m_shell.GetShownPath(), message, details );
    if ( ok )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchWeightPaint: " << message << ": " << details );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchWeightPaint: " << message << ": " << details );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWeightPaint::Start( void )
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL != m_shell.GetShownKind() )
    {
        Report( false, "Weight painting is not possible here", "Open a model first" );
        return false;
    }
    if ( IsOn() )
        return true;
    m_shell.CancelBoneTool();
    m_pickBefore = m_shell.GetJointPickTool().IsActive();
    CRigEditSession& session = m_shell.GetRigEditSession();
    m_pending = true;
    if ( !session.IsActive() && !session.IsLoading() && !m_shell.StartJointEdit( CRigEditSession::MODE_BIND ) )
    {
        m_pending = false;
        return false;
    }
    m_panelDirty = true;
    if ( session.IsActive() && !session.IsBusy() )
    {
        StartPending();
        return IsOn();
    }
    m_shell.RefreshRigEditState();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::StartPending( void )
{GUCEF_TRACE;

    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( !m_pending || session.IsLoading() || session.IsBusy() )
        return;
    m_pending = false;
    m_panelDirty = true;
    if ( !session.IsActive() )
    {
        m_shell.RefreshRigEditState();
        return;
    }
    // a click paints: the joint pick rests; the joints are seen through the model, the painted one highlighted
    m_shell.GetJointPickTool().SetActive( false );
    CSkeletonOverlay& overlay = m_shell.GetModelView().GetSkeletonOverlay();
    if ( overlay.IsAttached() )
    {
        overlay.SetXRay( true );
        m_shell.GetModelView().SetSkeletonVisible( true );
    }
    CORE::CString problem;
    if ( !m_tool.Start( problem ) )
    {
        Report( false, "Weight painting cannot start", problem );
        RestorePick();
    }
    m_wasOn = m_tool.IsActive();
    m_shell.RefreshRigEditState();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::RestorePick( void )
{GUCEF_TRACE;

    if ( m_shell.GetRigEditSession().IsActive() || m_pickBefore )
        m_shell.SetJointSelectMode( true );
    m_pickBefore = false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::Stop( void )
{GUCEF_TRACE;

    const bool pending = m_pending;
    m_pending = false;
    m_panelDirty = true;
    if ( m_tool.IsActive() )
        m_tool.Stop();
    else if ( pending )
        m_shell.RefreshRigEditState();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWeightPaint::IsOn( void ) const
{GUCEF_TRACE;

    return m_pending || m_tool.IsActive();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWeightPaint::IsBusy( void ) const
{GUCEF_TRACE;

    return m_pending || !m_pendingExport.IsNULLOrEmpty() || CWeightPaintTool::STATE_PREPARING == m_tool.GetState();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::OnToolEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_panelDirty = true;
    if ( CWeightPaintTool::StrokeCommittedEvent == eventId )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchWeightPaint: " << m_tool.GetLastStrokeSummary() );
        return;
    }
    if ( m_wasOn && !m_tool.IsActive() )
    {
        // painting ended: Done, Esc, the session ended, or it could not go on
        m_wasOn = false;
        if ( !m_tool.GetProblem().IsNULLOrEmpty() )
            Report( false, "Weight painting", m_tool.GetProblem() );
        RestorePick();
    }
    else
        m_wasOn = m_tool.IsActive();
    m_shell.RefreshRigEditState();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::OnSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_panelDirty = true;
    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( CRigEditSession::LoadedEvent == eventId && !session.IsActive() )
    {
        m_pending = false;
        m_pendingExport.Clear();
        return;
    }
    if ( CRigEditSession::EndedEvent == eventId )
    {
        // a session that is started for painting ends the one before it
        if ( !session.IsLoading() )
            ReleaseExportMount();
        return;
    }
    if ( CRigEditSession::ExportedEvent != eventId )
        return;
    ReleaseExportMount();
    const CORE::CString::StringVector& files = session.GetExportedFiles();
    if ( files.empty() )
        Report( false, "The rigged glTF was not exported", session.GetProblem() );
    else
        Report( true, "Exported rigged glTF", CORE::CombinePath( m_exportFolder, files[ 0 ] ) + " (" + CORE::UInt32ToString( (UInt32) files.size() ) + " files)" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::OnFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_panelDirty = true;
    CORE::CString problem;
    if ( CWeightPaintSettingsForm::SettingsChangedEvent == eventId )
        m_tool.SetSettings( m_settingsForm->GetSettings() );
    else
    if ( CWeightPaintSettingsForm::BoneChosenEvent == eventId )
    {
        if ( !m_tool.SetBone( m_settingsForm->GetBone(), problem ) )
            Report( false, "The bone cannot be painted", problem );
    }
    else
    if ( CWeightPaintSettingsForm::CompactChangedEvent == eventId )
        m_shell.GetRigEditSession().SetCompactOnSave( m_settingsForm->GetCompact() );
    else
    if ( CWeightPaintSettingsForm::ActionRequestedEvent == eventId )
    {
        const CORE::TCloneableString* data = static_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL == data )
            return;
        const CORE::CString action = data->GetData();
        if ( "undo" == action )
            m_shell.GetRigEditSession().Undo();
        else if ( "redo" == action )
            m_shell.GetRigEditSession().Redo();
        else if ( "save" == action )
            m_shell.SaveRigEdits();
        else if ( "cook" == action )
            m_shell.CookRigEdits();
        else if ( "export" == action )
            ShowExportDialog();
        else if ( "done" == action )
            Stop();
    }
    else
    if ( CRigTestStripForm::SettingsChangedEvent == eventId )
    {
        if ( !m_tool.ApplyTest( m_testForm->GetSettings(), problem ) )
            m_testForm->SetSettings( CRigPoseTester::SSettings() );
        if ( !problem.IsNULLOrEmpty() )
            m_settingsForm->SetStatus( problem );
    }
    else
    if ( CRigTestStripForm::ResetRequestedEvent == eventId )
        m_tool.ResetTest();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWeightPaint::ShowExportDialog( void )
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || GUCEF_NULL == m_context )
    {
        Report( false, "Export rigged glTF is not possible here", "Open a model first" );
        return false;
    }
    if ( GUCEF_NULL == m_exportDialog )
    {
        m_exportDialog = GUCEF_NEW GUI::CDirectorySaveDialogForm( m_context );
        CORE::CString home;
        CORE::TryResolveSpecialDir( CORE::SPECIALDIR_HOME_DIR, home );
        m_exportDialog->AddRoot( LocalRootName, CORE::TFileSystemAccessPtr( GUCEF_NEW CORE::CNativeFileSystemAccess( LocalRootName ) ), home );
        GUI::CFileSystemDialogForm::TOptions& options = m_exportDialog->GetOptions();
        options.title = "Export rigged glTF into a folder";
        options.acceptLabel = "Export here";
        options.initialRoot = LocalRootName;
        options.mustExist = false;
        options.multiSelect = false;
        if ( !m_exportDialog->Build() )
        {
            GUCEF_DELETE m_exportDialog;
            m_exportDialog = GUCEF_NULL;
            return false;
        }
        TEventCallback callback( this, &CWorkbenchWeightPaint::OnExportFolderChosen );
        SubscribeTo( m_exportDialog, GUI::CFileSystemDialogForm::AcceptedEvent, callback );
    }
    return m_exportDialog->Open();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::OnExportFolderChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_exportDialog && !m_exportDialog->GetSelection().empty() )
        ExportRiggedGltf( m_exportDialog->GetSelection().front().path );
}

/*-------------------------------------------------------------------------*/

GUI::CFileSystemDialogForm*
CWorkbenchWeightPaint::GetExportDialog( void ) const
{GUCEF_TRACE;

    return m_exportDialog;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchWeightPaint::GetExportFolder( void ) const
{GUCEF_TRACE;

    return m_exportFolder;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWeightPaint::ExportRiggedGltf( const CORE::CString& folder )
{GUCEF_TRACE;

    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || folder.IsNULLOrEmpty() )
    {
        Report( false, "Export rigged glTF is not possible here", folder.IsNULLOrEmpty() ? CORE::CString( "No folder was named" ) : CORE::CString( "Open a model first" ) );
        return false;
    }
    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( !session.IsActive() )
    {
        m_pendingExport = folder;
        if ( !session.IsLoading() && !m_shell.StartJointEdit( CRigEditSession::MODE_BIND ) )
        {
            m_pendingExport.Clear();
            return false;
        }
        return true;
    }
    return StartExportNow( folder );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::StartPendingExport( void )
{GUCEF_TRACE;

    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( m_pendingExport.IsNULLOrEmpty() || session.IsLoading() || session.IsBusy() )
        return;
    const CORE::CString folder = m_pendingExport;
    m_pendingExport.Clear();
    if ( session.IsActive() )
        StartExportNow( folder );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::ReleaseExportMount( void )
{GUCEF_TRACE;

    if ( m_exportMount.IsNULLOrEmpty() )
        return;
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_exportMount );
    m_exportMount.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWeightPaint::StartExportNow( const CORE::CString& folder )
{GUCEF_TRACE;

    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( session.IsBusy() )
    {
        Report( false, "The export did not start", "The rig edit session is busy: wait for it" );
        return false;
    }
    const CORE::CString disk = CORE::RelativePath( folder );
    if ( !CORE::DirExists( disk ) && !CORE::CreateDirs( disk ) )
    {
        Report( false, "The export did not start", "The folder " + disk + " cannot be made" );
        return false;
    }
    ReleaseExportMount();
    const CORE::CString serial = CORE::UInt32ToString( ++m_exportSerial );
    const CORE::CString mountPoint = "local-assetstore/export/" + serial;
    const CORE::CString mountName = "AssetWorkbench/export/" + serial;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.MountArchive( mountName, disk, VFS::CVFS::FileSystemArchiveTypeName, mountPoint, true, false, disk ) )
    {
        Report( false, "The export did not start", "The folder " + disk + " cannot be written" );
        return false;
    }
    m_exportMount = mountName;
    // the conversion of the export, in a folder of its own of the cache: the document of the session is applied by the converter
    const CORE::CString path = CAssetMounter::NormalizePath( session.GetPlace().sourceVfsPath );
    CPackAssetConverter::SRequest request;
    request.id = "rigexport_" + CPackPresentationJob::MakeId( path );
    request.sourceFolder = "/" + ASSETCONVERTER::CVfsPaths::FolderOf( path );
    request.assetPath = ASSETCONVERTER::CVfsPaths::NameOf( path );
    request.cacheFolder = CORE::CombinePath( CORE::CombinePath( m_cacheFolder, "rigedit" ), request.id );
    if ( !session.StartExport( request, "/" + mountPoint ) )
    {
        ReleaseExportMount();
        Report( false, "The export did not start", session.GetProblem() );
        return false;
    }
    m_exportFolder = disk;
    m_panelDirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchWeightPaint::ToggleHeatMap( void )
{GUCEF_TRACE;

    CModelView& model = m_shell.GetModelView();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() )
        return false;
    const bool on = CModelView::IsWeightDisplayMode( model.GetDisplayMode() );
    model.SetDisplayMode( on ? CModelView::DISPLAYMODE_SHADED : CModelView::DISPLAYMODE_BONE_WEIGHTS );
    if ( !on && CModelView::DISPLAYMODE_BONE_WEIGHTS != model.GetDisplayMode() )
    {
        Report( false, "The heat map is not possible here", "The model has no skin weights" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchWeightPaint::GetBannerText( void ) const
{GUCEF_TRACE;

    if ( m_tool.IsActive() )
        return m_tool.GetInstruction();
    if ( m_pending )
        return "Weight paint: reading the rig ...";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::ShowPanel( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_panelHost || GUCEF_NULL == m_settingsForm )
        return;
    const bool shown = IsOn() && ASSETKIND_MODEL == m_shell.GetShownKind();
    if ( m_panelHost->IsVisible() != shown )
    {
        m_panelHost->SetVisibility( shown );
        m_panelDirty = true;
    }
    if ( !shown )
        return;
    CRigEditSession& session = m_shell.GetRigEditSession();
    const bool free = session.IsActive() && !session.IsBusy() && !m_tool.IsStroking();
    m_settingsForm->SetActionsEnabled( free && session.CanUndo(), free && session.CanRedo(), free && session.IsModified(), free, free );
    if ( !m_panelDirty )
        return;
    m_panelDirty = false;
    if ( m_tool.IsReady() )
        m_settingsForm->SetSettings( m_tool.GetSettings(), m_tool.GetMinimumRadius(), m_tool.GetMaximumRadius() );
    CORE::CString::StringVector bones;
    m_tool.GetBoneNames( bones );
    if ( !( bones == m_settingsForm->GetBones() ) )
        m_settingsForm->SetBones( bones );
    m_settingsForm->SetBone( m_tool.GetBone() );
    m_settingsForm->SetCompact( session.GetCompactOnSave() );
    CORE::CString status;
    if ( !m_tool.IsReady() )
        status = "Preparing the model ...";
    else if ( session.IsCooking() )
        status = "Converting and cooking ...";
    else if ( session.IsExporting() )
        status = "Exporting ...";
    else if ( m_tool.GetBone().IsNULLOrEmpty() )
        status = "Pick a bone above, or click the model to take the bone that owns that spot.";
    else if ( !m_tool.GetLastStrokeSummary().IsNULLOrEmpty() )
        status = m_tool.GetLastStrokeSummary();
    else
        status = "Drag on the model to paint, beside it to orbit.";
    m_settingsForm->SetStatus( status );
    if ( GUCEF_NULL != m_testForm )
    {
        CRigPoseTester::SSettings test = m_testForm->GetSettings();
        if ( m_tool.GetTester().IsPosed() )
            test = m_tool.GetTester().GetSettings();
        else
        {
            test.bendDegrees = 0.0f;
            test.twistDegrees = 0.0f;
            test.stretch = 1.0f;
        }
        m_testForm->SetSettings( test );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::ShowLegend( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_legendHost || GUCEF_NULL == m_legend )
        return;
    const CModelView& model = m_shell.GetModelView();
    const CModelView::EDisplayMode mode = model.GetDisplayMode();
    const bool shown = ASSETKIND_MODEL == m_shell.GetShownKind() && model.IsLoaded() && CModelView::IsWeightDisplayMode( mode );
    if ( m_legendHost->IsVisible() != shown )
    {
        m_legendHost->SetVisibility( shown );
        m_legendMode = -1;
    }
    if ( !shown )
        return;
    // beside the paint panel in a narrow view
    const GUI::CWidget* view = m_legendHost->GetParentWidget();
    if ( GUCEF_NULL != view && view->GetRect().width > 0 )
    {
        Int32 room = view->GetRect().width - 16 - ( IsPanelShown() ? PanelWidth + 8 : 0 );
        room = room > CWeightLegendForm::Width ? (Int32) CWeightLegendForm::Width : ( room < 180 ? 180 : room );
        if ( room != m_legendWidth )
        {
            m_legendWidth = room;
            m_legendHost->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::Int32ToString( room ) + " 0," + CORE::Int32ToString( CWeightLegendForm::Height ) );
        }
    }
    const CORE::CString::StringVector& bones = model.GetHeatBones();
    if ( (Int32) mode == m_legendMode && bones == m_legendBones )
        return;
    m_legendMode = (Int32) mode;
    m_legendBones = bones;
    if ( CModelView::DISPLAYMODE_DOMINANT_BONE == mode )
        m_legend->Show( "Strongest bone: one colour per bone", false );
    else if ( bones.empty() )
        m_legend->Show( "Bone weights: select a joint", true );
    else if ( 1 == bones.size() )
        m_legend->Show( "Weight of " + bones[ 0 ], true );
    else
        m_legend->Show( "Summed weight of " + CORE::UInt32ToString( (UInt32) bones.size() ) + " bones", true );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchWeightPaint::Update( Int32 top )
{GUCEF_TRACE;

    if ( m_pending )
        StartPending();
    if ( !m_pendingExport.IsNULLOrEmpty() )
        StartPendingExport();
    m_tool.Update();
    // below the tool bar of the view and above the banner
    if ( GUCEF_NULL != m_panelHost && top != m_panelTop && m_panelHost->GetParentWidget() == m_homeHost )
    {
        m_panelTop = top;
        m_panelHost->SetProperty( GUI::EWidgetProperty_Position, "1,-328 0," + CORE::Int32ToString( top ) );
        m_panelHost->SetProperty( GUI::EWidgetProperty_Size, "0,320 1," + CORE::Int32ToString( -( top + 36 ) ) );
    }
    ShowPanel();
    ShowLegend();
    // the display choice of the tool bar says what is shown
    const CModelView::EDisplayMode mode = m_shell.GetModelView().GetDisplayMode();
    GUI::CViewportForm* viewport = m_shell.GetViewport();
    if ( GUCEF_NULL != viewport && ASSETKIND_MODEL == m_shell.GetShownKind() )
    {
        const Int32 told = viewport->GetToggleChoice( DisplayToggle );
        if ( told >= 0 && told != (Int32) mode )
            viewport->SetToggleChoiceSilently( DisplayToggle, (Int32) mode );
    }
}

/*-------------------------------------------------------------------------*/

CWeightPaintSettingsForm* CWorkbenchWeightPaint::GetSettingsForm( void ) const { return m_settingsForm; }
CRigTestStripForm* CWorkbenchWeightPaint::GetTestForm( void ) const { return m_testForm; }
CWeightLegendForm* CWorkbenchWeightPaint::GetLegend( void ) const { return m_legend; }
bool CWorkbenchWeightPaint::IsPanelShown( void ) const { return GUCEF_NULL != m_panelHost && m_panelHost->IsVisible(); }
GUI::CWidget* CWorkbenchWeightPaint::GetPanelHost( void ) const { return m_panelHost; }
GUI::CWidget* CWorkbenchWeightPaint::GetLegendHost( void ) const { return m_legendHost; }
bool CWorkbenchWeightPaint::IsLegendShown( void ) const { return GUCEF_NULL != m_legendHost && m_legendHost->IsVisible(); }

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchWeightPaint::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchWeightPaint";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
