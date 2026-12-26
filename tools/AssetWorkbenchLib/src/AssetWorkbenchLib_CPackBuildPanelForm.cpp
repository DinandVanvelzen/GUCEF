/*
 *  AssetWorkbenchLib: what a build would do, its problems and the build that runs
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#ifndef GUCEF_GUI_CCOMBOBOX_H
#include "gucefGUI_CCombobox.h"
#define GUCEF_GUI_CCOMBOBOX_H
#endif /* GUCEF_GUI_CCOMBOBOX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#include "AssetWorkbenchLib_CIPackPageHost.h"
#define ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#endif /* ASSETWORKBENCHLIB_CIPACKPAGEHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#include "AssetWorkbenchLib_CPackValueTableModel.h"
#define ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#include "AssetWorkbenchLib_CWorkbenchWidgets.h"
#define ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHWIDGETS_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#include "AssetWorkbenchLib_CPackWorkspace.h"
#define ASSETWORKBENCHLIB_CPACKWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CPACKWORKSPACE_H ? */

#include "AssetWorkbenchLib_CPackBuildPanelForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

namespace {

void
AddProblems( CPackValueTableModel& model, const ASSETCONVERTER::TPackProjectProblemVector& problems, const char* origin )
{GUCEF_TRACE;

    for ( UInt32 severity=ASSETCONVERTER::PACKPROBLEMSEVERITY_COUNT; severity>0; --severity )
    {
        for ( size_t p=0; p<problems.size(); ++p )
        {
            if ( (UInt32) problems[ p ].GetSeverity() + 1 != severity )
                continue;
            model.AddRow( problems[ p ].GetItemId(), problems[ p ].GetText(), problems[ p ].GetItemId(), problems[ p ].GetVariant(), CORE::CString( ASSETCONVERTER::PackProblemSeverityToString( problems[ p ].GetSeverity() ) ) + origin );
            if ( ASSETCONVERTER::PACKPROBLEMSEVERITY_ERROR == problems[ p ].GetSeverity() )
                model.SetStatus( GUI::SCellContent::STATUS_NEGATIVE );
            else
                model.SetStatus( ASSETCONVERTER::PACKPROBLEMSEVERITY_WARNING == problems[ p ].GetSeverity() ? GUI::SCellContent::STATUS_ATTENTION : GUI::SCellContent::STATUS_MUTED );
        }
    }
}

} /* anonymous namespace */
/*-------------------------------------------------------------------------*/

CPackBuildPanelForm::CPackBuildPanelForm( GUI::CIGUIContext* context, CPackProjectSession& session )
    : CPackPageForm( context, session )
    , m_plan( GUCEF_NULL )
    , m_progress( GUCEF_NULL )
    , m_scopeBox( GUCEF_NULL )
    , m_kindBox( GUCEF_NULL )
    , m_problems( GUCEF_NULL )
    , m_model( GUCEF_NULL )
    , m_modelPtr()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CPackBuildPanelForm::~CPackBuildPanelForm()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

bool
CPackBuildPanelForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( !Begin( placeholder ) )
        return false;
    m_plan = CWorkbenchWidgets::MakeTitle( *m_gui, "pack.Build.Plan", placeholder, "0,8 0,2", "1,-16 0,24", CORE::CString::Empty );
    m_scopeBox = CWorkbenchWidgets::MakeCombobox( *m_gui, "pack.Build.Scope", placeholder, "0,8 0,30", "0,210 0,26", "What is built" );
    m_kindBox = CWorkbenchWidgets::MakeCombobox( *m_gui, "pack.Build.Kind", placeholder, "0,224 0,30", "0,180 0,26", "Development: with development keys. Release: refuses development keys and open items. Locked: only what the records have, and stops at a difference" );
    GUI::CWidget* start = MakeActionButton( "pack.Build.Start", placeholder, "0,410 0,29", "0,90 0,28", "Start", "Runs the steps of the plan and writes the packs, in the background", CPackWorkspace::ActionStartBuild );
    GUI::CWidget* cancel = MakeActionButton( "pack.Build.Cancel", placeholder, "0,504 0,29", "0,90 0,28", "Cancel", "Stops the build after the steps that run; their results are kept. A publication that is stopped changes nothing", CPackWorkspace::ActionCancelBuild );
    GUI::CWidget* publish = MakeActionButton( "pack.Build.Publish", placeholder, "0,598 0,29", "0,90 0,28", "Publish", "Puts the finished packs, the project and its own sources in the asset store. Files that differ there are replaced only when you say so", CPackWorkspace::ActionPublish );
    m_progress = CWorkbenchWidgets::MakeLabel( *m_gui, "pack.Build.Progress", placeholder, "0,698 0,30", "1,-706 0,26", CORE::CString::Empty );
    m_model = GUCEF_NEW CPackValueTableModel( GUCEF_NULL, "Problem", "Item", "Variant", "Severity" );
    m_modelPtr = GUI::TTableViewModelPtr( m_model );
    m_problems = CWorkbenchWidgets::MakeGrid( *m_gui, "pack.Build.Problems", placeholder, "0,4 0,62", "1,-8 1,-66", "The problems of the plan and of the last build; a click shows the item" );
    if ( GUCEF_NULL == m_plan || GUCEF_NULL == m_scopeBox || GUCEF_NULL == m_kindBox || GUCEF_NULL == start || GUCEF_NULL == cancel || GUCEF_NULL == publish || GUCEF_NULL == m_progress || GUCEF_NULL == m_problems )
        return false;
    m_problems->SetModel( m_modelPtr );
    GUI::CCombobox::TStringVector scopes;
    scopes.push_back( "All packs and variants" );
    scopes.push_back( "This pack, all variants" );
    scopes.push_back( "This pack and variant" );
    m_scopeBox->SetListItems( scopes );
    m_scopeBox->SetSelectedIndex( SCOPE_ALL );
    GUI::CCombobox::TStringVector kinds;
    kinds.push_back( "Development build" );
    kinds.push_back( "Release build" );
    kinds.push_back( "Locked build" );
    m_kindBox->SetListItems( kinds );
    m_kindBox->SetSelectedIndex( KIND_DEVELOPMENT );
    TEventCallback selectCallback( this, &CPackBuildPanelForm::OnProblemSelected );
    SubscribeTo( m_problems, GUI::CGridView::CellCursorChangedEvent, selectCallback );
    TEventCallback choiceCallback( this, &CPackBuildPanelForm::OnChoiceChanged );
    SubscribeTo( m_scopeBox, GUI::CCombobox::TextChangedEvent, choiceCallback );
    Refresh();
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackBuildPanelForm::SetScope( EScope scope )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_scopeBox )
        m_scopeBox->SetSelectedIndex( scope );
}
/*-------------------------------------------------------------------------*/

void
CPackBuildPanelForm::SetKind( EKind kind )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_kindBox )
        m_kindBox->SetSelectedIndex( kind );
}
/*-------------------------------------------------------------------------*/

void
CPackBuildPanelForm::GetScopeArguments( CORE::CDataNode& arguments ) const
{GUCEF_TRACE;

    arguments.Clear();
    arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    const Int32 scope = GUCEF_NULL != m_scopeBox ? m_scopeBox->GetSelectedIndex() : (Int32) SCOPE_ALL;
    CORE::CString::StringVector names;
    if ( scope >= SCOPE_PACK && GUCEF_NULL != m_host && !m_host->GetShownPack().IsNULLOrEmpty() )
    {
        names.push_back( m_host->GetShownPack() );
        ASSETCONVERTER::CPackProject::WriteTextList( arguments, "packs", names );
    }
    if ( SCOPE_SHOWN == scope && GUCEF_NULL != m_host && !m_host->GetShownVariant().IsNULLOrEmpty() )
    {
        names.assign( 1, m_host->GetShownVariant() );
        ASSETCONVERTER::CPackProject::WriteTextList( arguments, "variants", names );
    }
}
/*-------------------------------------------------------------------------*/

void
CPackBuildPanelForm::GetBuildArguments( CORE::CDataNode& arguments ) const
{GUCEF_TRACE;

    GetScopeArguments( arguments );
    const Int32 kind = GUCEF_NULL != m_kindBox ? m_kindBox->GetSelectedIndex() : (Int32) KIND_DEVELOPMENT;
    if ( KIND_RELEASE == kind )
        arguments.SetAttribute( "release", true );
    if ( KIND_LOCKED == kind )
        arguments.SetAttribute( "locked", true );
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildPanelForm::GetPlanText( void ) const
{GUCEF_TRACE;

    if ( !m_session->IsOpen() )
        return CORE::CString();
    const ASSETCONVERTER::CPackBuildPlan& plan = m_session->GetPlan();
    if ( plan.GetProjectRevision().IsNULLOrEmpty() )
        return m_session->IsPlanning() ? CORE::CString( "Planning..." ) : CORE::CString( "No plan yet" );
    typedef GUCEF::map< CORE::CString, UInt32 > TCountMap;
    TCountMap toRun;
    UInt32 runs = 0;
    UInt32 reused = 0;
    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
    {
        const ASSETCONVERTER::CPackBuildStep& step = plan.GetSteps()[ s ];
        if ( ASSETCONVERTER::PACKBUILDSTEPSTATE_EXISTS == step.GetState() || ASSETCONVERTER::PACKBUILDSTEPSTATE_DONE == step.GetState() )
            ++reused;
        else
        if ( ASSETCONVERTER::PACKBUILDSTEPSTATE_WILL_RUN == step.GetState() || ASSETCONVERTER::PACKBUILDSTEPSTATE_STALE == step.GetState() )
        {
            ++runs;
            ++toRun[ step.GetOperation() ];
        }
    }
    CORE::CString text = CORE::UInt32ToString( (UInt32) plan.GetOutputs().size() ) + ( 1 == plan.GetOutputs().size() ? " output. " : " outputs. " );
    text += CORE::UInt32ToString( runs ) + ( 1 == runs ? " step to run" : " steps to run" );
    const char* separator = ": ";
    for ( TCountMap::const_iterator c = toRun.begin(); c != toRun.end(); ++c )
    {
        text += separator + CORE::UInt32ToString( (*c).second ) + " " + (*c).first;
        separator = ", ";
    }
    text += ". " + CORE::UInt32ToString( reused ) + ( 1 == reused ? " result is reused. " : " results are reused. " );
    const UInt32 problems = (UInt32) plan.GetProblems().size();
    const UInt32 errors = ASSETCONVERTER::CPackProjectProblem::CountErrors( plan.GetProblems() );
    text += 0 == problems ? CORE::CString( "No problems." ) : CORE::UInt32ToString( problems ) + ( 1 == problems ? " problem" : " problems" ) + ( errors > 0 ? ", " + CORE::UInt32ToString( errors ) + " of them stop the build." : CORE::CString( "." ) );
    if ( !m_session->IsPlanCurrent() )
        text += " Planning again...";
    return text;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildPanelForm::GetBuildText( void ) const
{GUCEF_TRACE;

    const bool isPublish = m_session->IsPublishing();
    if ( m_session->IsBuilding() )
    {
        UInt32 done = 0;
        UInt32 total = 0;
        CORE::CString activity;
        m_session->GetBuildProgress( done, total, activity );
        CORE::CString text = isPublish ? "Publishing" : "Building";
        if ( total > 0 )
            text += " " + CORE::UInt32ToString( done ) + " of " + CORE::UInt32ToString( total );
        return activity.IsNULLOrEmpty() ? text : text + ": " + activity;
    }
    const ASSETCONVERTER::CPackProjectOperationResult& result = isPublish ? m_session->GetPublishResult() : m_session->GetBuildResult();
    if ( isPublish && result.IsSuccess() )
        return ASSETCONVERTER::CPackProject::ReadText( result.GetDocument(), "summary" );
    if ( result.IsSuccess() )
        return "The last build succeeded";
    if ( result.GetCode().IsNULLOrEmpty() )
        return CORE::CString();
    if ( ASSETCONVERTER::CPackProjectOperationResult::CodeCancelled == result.GetCode() )
        return isPublish ? "The last publication was cancelled" : "The last build was cancelled";
    return ( isPublish ? CORE::CString( "Not published: " ) : CORE::CString( "The last build failed: " ) ) + result.GetMessage();
}
/*-------------------------------------------------------------------------*/

void
CPackBuildPanelForm::ShowProblems( void )
{GUCEF_TRACE;

    m_model->Begin();
    if ( m_session->IsOpen() )
    {
        AddProblems( *m_model, m_session->GetPlan().GetProblems(), "" );
        if ( !m_session->IsBuilding() && !m_session->GetBuildResult().IsSuccess() )
            AddProblems( *m_model, m_session->GetBuildResult().GetProblems(), " (build)" );
        if ( !m_session->IsBuilding() && m_session->IsPublishing() )
            AddProblems( *m_model, m_session->GetPublishResult().GetProblems(), " (publish)" );
    }
    m_model->End();
}
/*-------------------------------------------------------------------------*/

void
CPackBuildPanelForm::Refresh( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_plan )
        return;
    const CORE::CString plan = GetPlanText();
    CWorkbenchWidgets::SetText( m_plan, plan );
    if ( m_plan->GetProperty( GUI::EWidgetProperty_Tooltip ) != plan )
        m_plan->SetProperty( GUI::EWidgetProperty_Tooltip, plan );
    CWorkbenchWidgets::SetText( m_progress, GetBuildText() );
    ShowProblems();
    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

void
CPackBuildPanelForm::OnProblemSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const Int32 row = m_problems->GetCursorRow();
    const CORE::CString itemId = row >= 0 ? m_model->GetKey( (UInt32) row ) : CORE::CString();
    if ( !itemId.IsNULLOrEmpty() && GUCEF_NULL != m_host )
        m_host->SelectItem( itemId );
}
/*-------------------------------------------------------------------------*/

void
CPackBuildPanelForm::OnChoiceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackBuildPanelForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackBuildPanelForm";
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
