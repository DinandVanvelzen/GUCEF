/*
 *  AssetWorkbenchLib: the handoff of an asset to a mode when the asset is not ready for it (not imported, its original gone)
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

#include "gucefMT_dvmtoswrap.h"
#include "dvcppstringutils.h"
#include "dvcppfileutils.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "gucefGUI_CWorkspaceManager.h"
#include "gucefGUI_CReportViewForm.h"
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#include "AssetWorkbenchLib_CAssetSourcesPane.h"
#include "AssetWorkbenchLib_CAssetStoreTransferModel.h"
#include "AssetWorkbenchLib_CImportWorkspace.h"
#include "AssetWorkbenchLib_CWorkbenchReprocessActions.h"
#include "AssetWorkbenchLib_CWorkbenchHandoff.h"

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

/** How often the jobs and the file of a continuation are looked at */
const UInt64 CheckIntervalInMs = 250;

/** How many lookups of an item after its import jobs ended before the import is taken as failed (the ingest registers the pack a moment later) */
const UInt32 MaxLookupsAfterImport = 40;

UInt64
NowInMs( void )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : MT::PrecisionTickCount() * 1000 / resolution;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchHandoff::CWorkbenchHandoff( CWorkbenchShell& shell )
    : CORE::CObserver()
    , m_shell( shell )
    , m_dialog( GUCEF_NULL )
    , m_lookup()
    , m_question( QUESTION_NONE )
    , m_questionText()
    , m_wait( WAIT_NONE )
    , m_modeId()
    , m_storeId()
    , m_itemId()
    , m_itemTitle()
    , m_path()
    , m_packId()
    , m_progressText()
    , m_problem()
    , m_activityId( 0 )
    , m_lastCheckMs( 0 )
    , m_sawImportJob( false )
    , m_lookupsAfterImport( 0 )
    , m_answering( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchHandoff::~CWorkbenchHandoff()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_lookup.Cancel();
    if ( 0 != m_activityId )
        m_shell.GetActivityService().End( m_activityId );
    m_activityId = 0;
    GUCEF_DELETE m_dialog;
    m_dialog = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHandoff::HandOffStoreItem( const CORE::CString& modeId, const CORE::CString& storeId, const CORE::CString& itemId, const CORE::CString& itemTitle )
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != pane ? pane->GetService() : GUCEF_NULL;
    if ( modeId.IsNULLOrEmpty() || storeId.IsNULLOrEmpty() || itemId.IsNULLOrEmpty() || GUCEF_NULL == service )
    {
        m_problem = "There is no item or no asset store service to hand over";
        return false;
    }
    Cancel();
    m_modeId = modeId;
    m_storeId = storeId;
    m_itemId = itemId;
    m_itemTitle = itemTitle.IsNULLOrEmpty() ? itemId : itemTitle;
    m_path.Clear();
    m_packId.Clear();
    m_problem.Clear();
    m_lookupsAfterImport = 0;
    // is it in the library? the answer comes without the window waiting for it (Update())
    if ( !m_lookup.StartForItem( service, storeId, itemId, m_itemTitle ) )
    {
        m_problem = "The library cannot be asked about " + m_itemTitle;
        return false;
    }
    m_wait = WAIT_LOOKUP;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHandoff::IsOriginalGone( const CORE::CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;
    return !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) && !CORE::FileExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHandoff::HandOff( const CORE::CString& modeId, const CORE::CString& path, const CORE::CString& packId )
{GUCEF_TRACE;

    if ( modeId.IsNULLOrEmpty() || path.IsNULLOrEmpty() )
    {
        m_problem = "There is no asset to hand over";
        return false;
    }
    Cancel();
    m_modeId = modeId;
    m_path = path;
    m_packId = packId;
    m_storeId.Clear();
    m_itemId.Clear();
    m_itemTitle = CORE::ExtractFilename( path );
    m_problem.Clear();
    if ( IsOriginalGone( path ) )
        return Ask( QUESTION_ORIGINAL_GONE );
    // ready: the asset opens (its loading state shows in the mode) and the mode is shown; the Catalog shows it in its viewer
    if ( "catalog" != m_modeId && path != m_shell.GetAssetContext().GetShownPath() && !m_shell.OpenAssetInteractive( path ) )
    {
        m_problem = m_shell.GetAssetContext().GetVetoReason().IsNULLOrEmpty() ? "The asset " + path + " cannot be opened" : m_shell.GetAssetContext().GetVetoReason();
        return false;
    }
    return ShowMode();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHandoff::Ask( TQuestion question )
{GUCEF_TRACE;

    m_question = question;
    const CORE::CString mode = GetModeTitle();
    if ( QUESTION_NOT_IMPORTED == question )
        m_questionText = m_itemTitle + " is not in the primary store. Import it and continue in " + mode + "?";
    else
        m_questionText = m_itemTitle + " has no converted file and its original is not kept. Download the original again and convert, then continue in " + mode + "?";
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Handoff: " << m_questionText );

    GUI::CGUIContext* context = m_shell.GetGUIContext();
    if ( GUCEF_NULL == m_dialog && GUCEF_NULL != context )
    {
        m_dialog = GUCEF_NEW GUI::CMessageBoxForm( context );
        if ( !m_dialog->Build() )
        {
            GUCEF_DELETE m_dialog;
            m_dialog = GUCEF_NULL;
        }
        else
        {
            TEventCallback callback( this, &CWorkbenchHandoff::OnDialogClosed );
            SubscribeTo( m_dialog, GUI::CMessageBoxForm::ClosedEvent, callback );
        }
    }
    if ( GUCEF_NULL == m_dialog )
        return true;        // the question stands without a window: Answer() answers it
    const bool notImported = QUESTION_NOT_IMPORTED == question;
    if ( !m_dialog->Open( notImported ? "Not in the primary store" : "Original not kept", m_questionText,
                          notImported ? GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO_CANCEL : GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO ) )
        return true;
    // the buttons say what they do
    GUI::CWidget* first = m_dialog->GetWidget( notImported ? "Button1" : "Button2" );
    GUI::CWidget* second = m_dialog->GetWidget( notImported ? "Button2" : "Button3" );
    GUI::CWidget* third = notImported ? m_dialog->GetWidget( "Button3" ) : GUCEF_NULL;
    if ( GUCEF_NULL != first )
        first->SetProperty( GUI::EWidgetProperty_Text, notImported ? "Import and continue" : "Reprocess and continue" );
    if ( GUCEF_NULL != second )
        second->SetProperty( GUI::EWidgetProperty_Text, notImported ? "Open in Import" : "Cancel" );
    if ( GUCEF_NULL != third )
        third->SetProperty( GUI::EWidgetProperty_Text, "Cancel" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHandoff::Answer( TAnswer answer )
{GUCEF_TRACE;

    if ( QUESTION_NONE == m_question )
        return false;
    const TQuestion question = m_question;
    m_question = QUESTION_NONE;
    m_questionText.Clear();
    if ( GUCEF_NULL != m_dialog && m_dialog->IsOpen() )
    {
        m_answering = true;
        m_dialog->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_CANCEL );
        m_answering = false;
    }
    CAssetSourcesPane* pane = m_shell.GetSources();
    CWorkbenchFrame* frame = m_shell.GetFrame();
    if ( ANSWER_CANCEL == answer || ( QUESTION_ORIGINAL_GONE == question && ANSWER_SHOW_IMPORT == answer && GUCEF_NULL == frame ) )
    {
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Handoff: cancelled" );
        return true;
    }
    if ( ANSWER_SHOW_IMPORT == answer )
    {
        // the item (or the pack of the asset) where it can be imported or reprocessed by hand
        if ( GUCEF_NULL == frame || !frame->GetWorkspaces().SwitchTo( CImportWorkspace::WorkspaceId ) )
        {
            m_problem = "Import and Conversion cannot be shown now";
            return false;
        }
        if ( QUESTION_NOT_IMPORTED == question && GUCEF_NULL != pane )
        {
            CImportWorkspace* import = m_shell.GetImportWorkspace();
            if ( GUCEF_NULL != import )
                import->SelectSource( m_storeId );
            pane->SelectItem( m_storeId, m_itemId );
        }
        return true;
    }

    // continue: the work is queued, the mode is shown at once and the asset follows when it is there
    if ( QUESTION_NOT_IMPORTED == question )
    {
        if ( GUCEF_NULL == pane || !pane->AddStoreItemToLibrary( m_storeId, m_itemId ) )
        {
            m_problem = "The import of " + m_itemTitle + " cannot be queued";
            GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Handoff: " << m_problem );
            return false;
        }
        m_sawImportJob = false;
        m_lookupsAfterImport = 0;
        BeginWait( WAIT_IMPORT, "Importing " + m_itemTitle );
    }
    else
    {
        CORE::CString message;
        if ( !m_shell.ReprocessPack( CWorkbenchReprocessActions::REPROCESS_ALL, m_packId, ASSETSTORE::CAssetReprocessRequest(), message ) )
        {
            m_problem = message.IsNULLOrEmpty() ? CORE::CString( "The reprocessing cannot be started" ) : message;
            GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Handoff: " << m_problem );
            return false;
        }
        BeginWait( WAIT_FILE, "Reprocessing " + m_itemTitle );
    }
    ShowMode();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHandoff::OnDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_answering || GUCEF_NULL == m_dialog || QUESTION_NONE == m_question )
        return;
    const GUI::CMessageBoxForm::EMessageBoxResult result = m_dialog->GetResult();
    if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES == result )
        Answer( ANSWER_CONTINUE );
    else
    if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO == result && QUESTION_NOT_IMPORTED == m_question )
        Answer( ANSWER_SHOW_IMPORT );
    else
        Answer( ANSWER_CANCEL );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHandoff::ShowMode( void )
{GUCEF_TRACE;

    CWorkbenchFrame* frame = m_shell.GetFrame();
    if ( GUCEF_NULL == frame )
    {
        m_problem = "The window has no modes";
        return false;
    }
    GUI::CWorkspaceManager& workspaces = frame->GetWorkspaces();
    const CORE::CString argument = "catalog" == m_modeId && !m_path.IsNULLOrEmpty() && WAIT_NONE == m_wait ? "viewer:" + m_path : CORE::CString( "handoff" );
    if ( workspaces.GetActiveId() == m_modeId && "catalog" != m_modeId )
        return true;
    if ( !workspaces.SwitchTo( m_modeId, argument ) )
    {
        m_problem = GetModeTitle() + " cannot be shown now";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchHandoff::OpenItemInMode( void )
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    if ( GUCEF_NULL == pane || !pane->OpenStoreItem( m_storeId, m_itemId ) )
    {
        m_problem = m_itemTitle + " cannot be opened";
        return false;
    }
    return ShowMode();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHandoff::BeginWait( TWait wait, const CORE::CString& label )
{GUCEF_TRACE;

    m_wait = wait;
    m_lastCheckMs = 0;
    m_progressText = label;
    GUI::CActivityService& activity = m_shell.GetActivityService();
    if ( 0 != m_activityId )
        activity.End( m_activityId );
    m_activityId = activity.Begin( label, 0, WAIT_IMPORT == wait, true );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHandoff::EndWait( const CORE::CString& problem )
{GUCEF_TRACE;

    if ( 0 != m_activityId )
        m_shell.GetActivityService().End( m_activityId );
    m_activityId = 0;
    m_wait = WAIT_NONE;
    m_progressText.Clear();
    m_problem = problem;
    if ( !problem.IsNULLOrEmpty() )
    {
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Handoff: " << problem );
        GUI::CReportViewForm* report = m_shell.GetReport();
        if ( GUCEF_NULL != report )
            report->AddEntry( GUI::CReportViewForm::SEVERITY_WARNING, m_itemTitle, "The handoff to " + GetModeTitle() + " did not end", problem );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHandoff::Cancel( void )
{GUCEF_TRACE;

    m_lookup.Cancel();
    if ( QUESTION_NONE != m_question )
    {
        m_question = QUESTION_NONE;
        m_questionText.Clear();
        if ( GUCEF_NULL != m_dialog && m_dialog->IsOpen() )
        {
            m_answering = true;
            m_dialog->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_CANCEL );
            m_answering = false;
        }
    }
    if ( WAIT_NONE != m_wait )
        EndWait( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHandoff::Update( void )
{GUCEF_TRACE;

    if ( WAIT_NONE == m_wait )
        return;
    // the cancel of the activity drops the continuation
    if ( 0 != m_activityId && m_shell.GetActivityService().IsCancelRequested( m_activityId ) )
    {
        EndWait( "Cancelled" );
        return;
    }
    if ( WAIT_LOOKUP == m_wait )
    {
        if ( !m_lookup.Update() )
            return;
        switch ( m_lookup.GetState() )
        {
            case CStoreItemOpenLookup::STATE_FOUND:
            {
                EndWait( CORE::CString::Empty );
                if ( !OpenItemInMode() )
                    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Handoff: " << m_problem );
                return;
            }
            case CStoreItemOpenLookup::STATE_NOT_IN_LIBRARY:
            {
                if ( m_lookupsAfterImport > 0 )
                {
                    // imported, and the ingest has not registered the pack yet: asked again in a moment
                    m_wait = WAIT_IMPORT;
                    return;
                }
                m_wait = WAIT_NONE;
                Ask( QUESTION_NOT_IMPORTED );
                return;
            }
            case CStoreItemOpenLookup::STATE_FAILED:
            {
                EndWait( m_lookup.GetProblem() );
                return;
            }
            default:
                return;
        }
    }
    const UInt64 now = NowInMs();
    if ( 0 != m_lastCheckMs && now - m_lastCheckMs < CheckIntervalInMs )
        return;
    m_lastCheckMs = now;
    if ( WAIT_IMPORT == m_wait )
        UpdateImport();
    else
    if ( WAIT_FILE == m_wait )
        UpdateFile();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHandoff::UpdateImport( void )
{GUCEF_TRACE;

    CAssetSourcesPane* pane = m_shell.GetSources();
    CAssetStoreTransferModel* model = GUCEF_NULL != pane ? pane->GetTransferModel() : GUCEF_NULL;
    ASSETSTORE::CIAssetStoreService* service = GUCEF_NULL != pane ? pane->GetService() : GUCEF_NULL;
    if ( GUCEF_NULL == model || GUCEF_NULL == service )
    {
        EndWait( "The asset store service went away" );
        return;
    }
    // the jobs of the item (the download, then its ingest and conversion): the progress of the one that runs
    ASSETSTORE::TAssetJobEntryVector jobs;
    model->GetJobs( jobs );
    bool running = false;
    bool failed = false;
    CORE::CString failure;
    Float32 fraction = -1.0f;
    for ( size_t i=0; i<jobs.size(); ++i )
    {
        const ASSETSTORE::CAssetJobEntry& job = jobs[ i ];
        if ( job.itemId != m_itemId )
            continue;
        m_sawImportJob = true;
        if ( !job.IsEnded() )
        {
            running = true;
            if ( job.fraction >= 0.0f )
                fraction = job.fraction;
            else
            if ( job.totalBytes > 0 )
                fraction = (Float32) ( (Float64) job.doneBytes / (Float64) job.totalBytes );
        }
        else
        if ( ASSETSTORE::ASSETJOB_STATE_FAILED == job.state || ASSETSTORE::ASSETJOB_STATE_CANCELLED == job.state )
        {
            failed = true;
            failure = job.message.IsNULLOrEmpty() ? "The import of " + m_itemTitle + " did not succeed" : job.message;
        }
    }
    if ( running )
    {
        const UInt32 percent = fraction < 0.0f ? 0 : (UInt32) ( fraction * 100.0f + 0.5f );
        m_progressText = "Importing " + m_itemTitle + ": " + CORE::UInt32ToString( percent ) + " %";
        if ( 0 != m_activityId )
        {
            m_shell.GetActivityService().SetLabel( m_activityId, m_progressText );
            if ( fraction >= 0.0f )
                m_shell.GetActivityService().SetProgress( m_activityId, fraction );
        }
        return;
    }
    if ( failed )
    {
        EndWait( failure );
        return;
    }
    if ( !m_sawImportJob && m_lookupsAfterImport == 0 )
    {
        // the job is not listed yet (a service out of process answers later): a lookup counts as a try
        ++m_lookupsAfterImport;
        return;
    }
    // the jobs ended: is the pack in the library now?
    if ( m_lookupsAfterImport >= MaxLookupsAfterImport )
    {
        EndWait( m_itemTitle + " was imported but is not in the library" );
        return;
    }
    ++m_lookupsAfterImport;
    if ( m_lookup.StartForItem( service, m_storeId, m_itemId, m_itemTitle ) )
        m_wait = WAIT_LOOKUP;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchHandoff::UpdateFile( void )
{GUCEF_TRACE;

    if ( IsOriginalGone( m_path ) )
        return;
    // the file is there again: it opens in the mode
    EndWait( CORE::CString::Empty );
    if ( !m_shell.OpenAssetInteractive( m_path ) )
        m_problem = "The asset " + m_path + " cannot be opened";
    ShowMode();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchHandoff::GetModeTitle( void ) const
{GUCEF_TRACE;

    CWorkbenchFrame* frame = m_shell.GetFrame();
    GUI::CWorkspace* workspace = GUCEF_NULL != frame ? frame->GetWorkspaces().Find( m_modeId ) : GUCEF_NULL;
    return GUCEF_NULL != workspace ? workspace->GetTitle() : m_modeId;
}

/*-------------------------------------------------------------------------*/

CWorkbenchHandoff::TQuestion CWorkbenchHandoff::GetQuestion( void ) const { return m_question; }
const CORE::CString& CWorkbenchHandoff::GetQuestionText( void ) const { return m_questionText; }
CWorkbenchHandoff::TWait CWorkbenchHandoff::GetWait( void ) const { return m_wait; }
const CORE::CString& CWorkbenchHandoff::GetProgressText( void ) const { return m_progressText; }
const CORE::CString& CWorkbenchHandoff::GetProblem( void ) const { return m_problem; }
const CORE::CString& CWorkbenchHandoff::GetModeId( void ) const { return m_modeId; }
GUI::CMessageBoxForm* CWorkbenchHandoff::GetDialog( void ) const { return m_dialog; }

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchHandoff::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchHandoff";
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
