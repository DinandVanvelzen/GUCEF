/*
 *  AssetWorkbenchLib: the item or the step that is selected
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H
#include "AssetConverterLib_CPackBuildPlanOutput.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANOUTPUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#include "AssetConverterLib_CPackBuildPlanView.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#include "AssetConverterLib_CPackProjectVariant.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#include "AssetConverterLib_CPackProjectVariantSelector.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#include "AssetConverterLib_CPlatformProfileValue.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#include "AssetWorkbenchLib_CIPackPageHost.h"
#define ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#endif /* ASSETWORKBENCHLIB_CIPACKPAGEHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H
#include "AssetWorkbenchLib_CPackItemTableModel.h"
#define ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H ? */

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

#include "AssetWorkbenchLib_CPackItemInspectorForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

namespace {

const char* const SettingPrefix = "step.";

/** The rows of the single values and the lists of a document */
void
AddSettings( CPackValueTableModel& model, const CORE::CDataNode& settings, const CORE::CString& prefix, const CORE::CString& origin, bool isEditable )
{GUCEF_TRACE;

    const GUCEF::vector< CORE::CString > free;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = settings.AttributeBegin(); a != settings.AttributeEnd(); ++a )
    {
        const CORE::CString path = prefix + (*a).first;
        model.AddRow( SettingPrefix + path, path, CPackValueTableModel::GetValueText( (*a).second ), origin );
        if ( isEditable )
            model.SetEditable( free );
    }
    for ( CORE::CDataNode::const_iterator c = settings.ConstBegin(); c != settings.ConstEnd(); ++c )
    {
        if ( GUCEF_DATATYPE_ARRAY == (*c)->GetNodeType() )
        {
            model.AddRow( SettingPrefix + prefix + (*c)->GetName(), prefix + (*c)->GetName(), ASSETCONVERTER::CCanonicalJson::ToJson( *(*c) ), origin );
            if ( isEditable )
                model.SetEditable( free );
        }
        else
            AddSettings( model, *(*c), prefix + (*c)->GetName() + ".", origin, isEditable );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
SizeText( UInt64 size )
{GUCEF_TRACE;

    if ( size < 10240 )
        return CORE::UInt64ToString( size ) + " bytes";
    return size < 10485760 ? CORE::UInt64ToString( size / 1024 ) + " KB" : CORE::UInt64ToString( size / 1048576 ) + " MB";
}

} /* anonymous namespace */
/*-------------------------------------------------------------------------*/


CPackItemInspectorForm::CPackItemInspectorForm( GUI::CIGUIContext* context, CPackProjectSession& session )
    : CPackPageForm( context, session )
    , CIPackValueEditor()
    , m_grid( GUCEF_NULL )
    , m_title( GUCEF_NULL )
    , m_model( GUCEF_NULL )
    , m_modelPtr()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

CPackItemInspectorForm::~CPackItemInspectorForm()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_model )
        m_model->SetEditor( GUCEF_NULL );
}
/*-------------------------------------------------------------------------*/

CPackValueTableModel*
CPackItemInspectorForm::GetModel( void ) const
{GUCEF_TRACE;

    return m_model;
}
/*-------------------------------------------------------------------------*/


bool
CPackItemInspectorForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( !Begin( placeholder ) )
        return false;
    m_title = CWorkbenchWidgets::MakeTitle( *m_gui, "pack.Inspector.Title", placeholder, "0,8 0,0", "1,-16 0,24", CORE::CString::Empty );
    m_model = GUCEF_NEW CPackValueTableModel( this, "Property", "Value", "From", CORE::CString::Empty );
    m_modelPtr = GUI::TTableViewModelPtr( m_model );
    m_grid = CWorkbenchWidgets::MakeGrid( *m_gui, "pack.Inspector.Grid", placeholder, "0,4 0,26", "1,-8 1,-128", "What the item or the step has; an empty value takes that of the layer below" );
    if ( GUCEF_NULL == m_title || GUCEF_NULL == m_grid )
        return false;
    m_grid->SetModel( m_modelPtr );
    /* a table set up with aggregate initialisation */
    struct SPart { const char* name; const char* text; const char* tooltip; const CORE::CString* action; };
    const SPart parts[] = {
        { "pack.Inspector.Find", "Find a source", "Looks for a source in the packs: the bar at the top keeps this item (Ctrl+F)", &CPackWorkspace::ActionFindSource },
        { "pack.Inspector.GoTo", "Go to source", "Shows the source in the packs", &CPackWorkspace::ActionGoToSource },
        { "pack.Inspector.Accept", "Accept change", "Takes the original as it is now", &CPackWorkspace::ActionAcceptChange },
        { "pack.Inspector.Unlink", "Unlink", "Takes the source away from this item", &CPackWorkspace::ActionUnlink },
        { "pack.Inspector.RunStep", "Run step", "Makes the result of the selected step of the workflow", &CPackWorkspace::ActionRunStep },
        { "pack.Inspector.Result", "Open result", "Shows the file that the selected step made", &CPackWorkspace::ActionOpenResult }
    };
    for ( UInt32 b=0; b<6; ++b )
    {
        const CORE::CString position = CORE::CString( 0 == b % 2 ? "0,4 1,-" : "0.5,2 1,-" ) + CORE::UInt32ToString( 96 - 32 * ( b / 2 ) );
        if ( GUCEF_NULL == MakeActionButton( parts[ b ].name, placeholder, position, "0.5,-6 0,28", parts[ b ].text, parts[ b ].tooltip, *parts[ b ].action ) )
            return false;
    }
    Refresh();
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackItemInspectorForm::Refresh( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_model )
        return;
    const CORE::CString itemId = GUCEF_NULL != m_host ? m_host->GetShownItem() : CORE::CString();
    const CORE::CString stepId = GUCEF_NULL != m_host ? m_host->GetShownStep() : CORE::CString();
    const bool hasItem = GUCEF_NULL != m_session->GetProject().FindItem( itemId );
    const bool hasStep = hasItem && GUCEF_NULL != m_session->GetPlan().FindStep( stepId );
    CWorkbenchWidgets::SetText( m_title, hasStep ? "Step " + stepId : ( hasItem ? "Item " + itemId : CORE::CString( "Nothing is selected" ) ) );
    m_model->Begin();
    if ( hasStep )
        AddStepRows( stepId );
    else
    if ( hasItem )
        AddItemRows();
    m_model->End();
    UpdateButtons();
}
/*-------------------------------------------------------------------------*/

void
CPackItemInspectorForm::AddItemRows( void )
{GUCEF_TRACE;

    const ASSETCONVERTER::CPackProject& project = m_session->GetProject();
    const ASSETCONVERTER::CPackProjectItem& item = *project.FindItem( m_host->GetShownItem() );
    const CORE::CString pack = m_host->GetShownPack();
    const CORE::CString variant = m_host->GetShownVariant();
    GUCEF::vector< CORE::CString > choices;
    GUCEF::vector< CORE::CString > free;
    GUCEF::vector< CORE::CString > answers;
    answers.push_back( "yes" );
    answers.push_back( "no" );

    m_model->AddGroup( "Item" );
    CPackItemTableModel::GetTypes( choices );
    m_model->AddRow( "type", "Kind", item.GetType() );
    m_model->SetEditable( choices );
    CPackItemTableModel::GetUsages( item.GetType(), choices );
    m_model->AddRow( "usage", "Usage", item.GetUsage() );
    m_model->SetEditable( choices );
    m_model->AddRow( "required", "Required", item.IsRequired() ? "yes" : "no" );
    m_model->SetEditable( answers );
    m_model->AddRow( "notes", "Notes", item.GetNotes() );
    m_model->SetEditable( free );

    m_model->AddGroup( variant.IsNULLOrEmpty() ? CORE::CString( "In the pack, all variants" ) : "In the pack, " + variant );
    m_model->AddRow( "path", "Path", CPackItemTableModel::GetPlacementValue( project, item, pack, variant, true ) );
    m_model->SetEditable( free );
    CPackItemTableModel::GetFormats( item.GetType(), choices );
    m_model->AddRow( "format", "Format", CPackItemTableModel::GetPlacementValue( project, item, pack, variant, false ) );
    m_model->SetEditable( choices );
    m_model->AddRow( "status", "Status", ASSETCONVERTER::PackItemStatusToString( m_session->GetItemStatus( item.GetId() ) ) );
    const ASSETCONVERTER::CPackBuildPlan& plan = m_session->GetPlan();
    for ( size_t p=0; p<plan.GetProblems().size(); ++p )
        if ( plan.GetProblems()[ p ].GetItemId() == item.GetId() )
        {
            m_model->AddRow( CORE::CString::Empty, "Problem", plan.GetProblems()[ p ].GetText(), plan.GetProblems()[ p ].GetVariant() );
            m_model->SetStatus( ASSETCONVERTER::PACKPROBLEMSEVERITY_ERROR == plan.GetProblems()[ p ].GetSeverity() ? GUI::SCellContent::STATUS_NEGATIVE : GUI::SCellContent::STATUS_ATTENTION );
        }
    UInt64 size = 0;
    UInt32 files = 0;
    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
    {
        const ASSETCONVERTER::CPackBuildPlanOutput& output = plan.GetOutputs()[ o ];
        if ( ( !pack.IsNULLOrEmpty() && output.GetPackId() != pack ) || ( !variant.IsNULLOrEmpty() && output.GetVariant() != variant ) )
            continue;
        for ( size_t e=0; e<output.GetEntries().size(); ++e )
        {
            const ASSETCONVERTER::CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
            if ( entry.GetItemId() != item.GetId() )
                continue;
            size += entry.GetSize();
            ++files;
            if ( files <= 12 )
                m_model->AddRow( CORE::CString::Empty, "File", entry.GetPackPath(), output.GetVariant() );
        }
    }
    if ( files > 0 )
        m_model->AddRow( CORE::CString::Empty, "Size", size > 0 ? SizeText( size ) + " in " + CORE::UInt32ToString( files ) + ( 1 == files ? " file" : " files" ) : CORE::CString( "known after the first build" ) );

    m_model->AddGroup( "Source" );
    if ( !item.GetLink().IsLinked() )
        m_model->AddRow( CORE::CString::Empty, "Original", "no source is chosen" );
    else
    {
        m_model->AddRow( "original", "Original", item.GetLink().GetAssetPath(), item.GetLink().GetMount() );
        if ( item.GetLink().GetPickedPath() != item.GetLink().GetAssetPath() )
            m_model->AddRow( "picked", "Picked", item.GetLink().GetPickedPath(), ASSETCONVERTER::PackAssetStageToString( item.GetLink().GetPickedStage() ) );
        if ( !item.GetLink().GetSourcePack().IsNULLOrEmpty() )
            m_model->AddRow( CORE::CString::Empty, "Source pack", item.GetLink().GetSourcePack() );
        m_model->AddRow( "exactFile", "Use exactly this file", item.GetLink().IsExactFile() ? "yes" : "no" );
        m_model->AddRow( CORE::CString::Empty, "Licence", item.GetLink().GetLicence().IsNULLOrEmpty() ? CORE::CString( "not known" ) : item.GetLink().GetLicence() );
        if ( item.GetLink().GetLicence().IsNULLOrEmpty() )
            m_model->SetStatus( GUI::SCellContent::STATUS_UNKNOWN );
        m_model->AddRow( CORE::CString::Empty, "Digest", item.GetLink().GetSha256() );
    }

    // the settings that the converters get, for the variant that is shown
    CORE::CString target;
    CORE::CString variantId;
    if ( !ASSETCONVERTER::CPackProjectVariantSelector::SplitVariantName( variant, target, variantId ) )
        return;
    const ASSETCONVERTER::CPackProjectVariant* projectVariant = project.FindVariant( target, variantId );
    if ( GUCEF_NULL == projectVariant )
        return;
    ASSETCONVERTER::TPlatformProfileValueVector values;
    ASSETCONVERTER::TPackProjectProblemVector problems;
    ASSETCONVERTER::CPlatformProfileResolver( m_session->GetProfiles() ).GetEffectiveValues( *projectVariant, GUCEF_NULL, item.FindPlacement( pack, target, variantId ), values, problems );
    const CORE::CString kind = "defaults." + ( "texture" == item.GetType() ? CORE::CString( "image" ) : item.GetType() ) + ".";
    bool isFirst = true;
    for ( size_t v=0; v<values.size(); ++v )
    {
        const bool isCook = "defaults.engine" == values[ v ].GetPath() || "defaults.cookProfile" == values[ v ].GetPath();
        if ( 0 != values[ v ].GetPath().HasSubstr( kind, true ) && !( isCook && ( "model" == item.GetType() || "material" == item.GetType() || "scene" == item.GetType() ) ) )
            continue;
        if ( isFirst )
            m_model->AddGroup( "Settings of " + projectVariant->GetProfileId() );
        isFirst = false;
        m_model->AddRow( CORE::CString::Empty, values[ v ].GetPath().SubstrFromRange( 9, values[ v ].GetPath().Length() ), CPackValueTableModel::GetValueText( values[ v ].GetValue() ), values[ v ].GetOrigin() );
    }
}
/*-------------------------------------------------------------------------*/

void
CPackItemInspectorForm::AddStepRows( const CORE::CString& stepId )
{GUCEF_TRACE;

    const ASSETCONVERTER::CPackBuildStep& step = *m_session->GetPlan().FindStep( stepId );
    m_model->AddGroup( "Step" );
    m_model->AddRow( CORE::CString::Empty, "Does", step.GetOperation() );
    ASSETCONVERTER::EPackBuildStepState state = step.GetState();
    CORE::CString text;
    m_session->GetBuildStepState( stepId, state, text );
    m_model->AddRow( CORE::CString::Empty, "State", ASSETCONVERTER::CPackBuildPlanView::GetStateText( ASSETCONVERTER::PackBuildStepStateToString( state ) ) );
    if ( !step.GetReason().IsNULLOrEmpty() )
        m_model->AddRow( CORE::CString::Empty, "Because", step.GetReason() );
    if ( !text.IsNULLOrEmpty() && text != step.GetReason() )
        m_model->AddRow( CORE::CString::Empty, "Build", text );
    CORE::CString variants;
    for ( size_t v=0; v<step.GetVariants().size(); ++v )
        variants += ( v > 0 ? ", " : "" ) + step.GetVariants()[ v ];
    m_model->AddRow( CORE::CString::Empty, "For", variants );
    if ( step.GetDurationInMs() > 0 )
        m_model->AddRow( CORE::CString::Empty, "Took", CORE::UInt64ToString( step.GetDurationInMs() ) + " ms" );
    if ( step.GetEstimatedSize() > 0 )
        m_model->AddRow( CORE::CString::Empty, "Size", SizeText( step.GetEstimatedSize() ) );
    m_model->AddGroup( step.IsPinned() ? "Settings, set by hand" : "Settings" );
    const bool hasSettings = ASSETCONVERTER::CPackBuildStep::OperationSource != step.GetOperation() && ASSETCONVERTER::CPackBuildStep::OperationFetch != step.GetOperation() &&
                             ASSETCONVERTER::CPackBuildStep::OperationCopy != step.GetOperation() && ASSETCONVERTER::CPackBuildStep::OperationRewrite != step.GetOperation() &&
                             step.GetItemId() == m_host->GetShownItem();
    AddSettings( *m_model, step.GetSettings(), CORE::CString::Empty, step.IsPinned() ? "this step" : "profile", hasSettings );
    m_model->AddGroup( "Files" );
    for ( size_t i=0; i<step.GetInputFiles().size() && i<12; ++i )
        m_model->AddRow( CORE::CString::Empty, "In", step.GetInputFiles()[ i ] );
    for ( size_t i=0; i<step.GetInputSteps().size(); ++i )
        m_model->AddRow( CORE::CString::Empty, "After", step.GetInputSteps()[ i ] );
    for ( size_t r=0; r<step.GetResultFiles().size() && r<12; ++r )
        m_model->AddRow( CORE::CString::Empty, "Out", step.GetResultFiles()[ r ] );
}
/*-------------------------------------------------------------------------*/

bool
CPackItemInspectorForm::OnValueEdited( CPackValueTableModel& model, const CORE::CString& key, const CORE::CString& value, CORE::CString& message )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_host )
        return false;
    const ASSETCONVERTER::CPackProjectItem* item = m_session->GetProject().FindItem( m_host->GetShownItem() );
    if ( GUCEF_NULL == item )
        return false;
    CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
    if ( 0 == key.HasSubstr( SettingPrefix, true ) )
    {
        // the step of the workflow of the item that the step of the plan is of
        CORE::CDataNode flow;
        CORE::CString workflowStep;
        ASSETCONVERTER::CPackBuildPlanView::DescribeFlow( m_session->GetProject(), m_session->GetPlan(), item->GetId(), flow );
        const CORE::CDataNode* nodes = flow.FindChild( "nodes" );
        for ( CORE::CDataNode::const_iterator n = GUCEF_NULL != nodes ? nodes->ConstBegin() : flow.ConstEnd(); GUCEF_NULL != nodes && n != nodes->ConstEnd(); ++n )
            if ( ASSETCONVERTER::CPackProject::ReadText( *(*n), "id" ) == m_host->GetShownStep() )
                workflowStep = ASSETCONVERTER::CPackProject::ReadText( *(*n), "workflowStep" );
        if ( workflowStep.IsNULLOrEmpty() )
        {
            message = "The step is no longer in the workflow";
            return false;
        }
        CORE::CDataNode* operation = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        operation->SetAttribute( "action", CORE::CString( "pin" ) );
        operation->SetAttribute( "id", item->GetId() );
        operation->SetAttribute( "stepId", workflowStep );
        CPackValueTableModel::SetPatchValue( *operation->AddChild( "settings", GUCEF_DATATYPE_OBJECT ), key.SubstrFromRange( 5, key.Length() ), value, false );
        return m_session->EditItems( operations, message );
    }
    ASSETCONVERTER::CPackProjectItem edited( *item );
    if ( "type" == key )
        edited.SetType( value );
    else
    if ( "usage" == key )
        edited.SetUsage( value );
    else
    if ( "notes" == key )
        edited.SetNotes( value );
    else
    if ( "required" == key )
        edited.SetIsRequired( "no" != value );
    else
    if ( "format" == key )
        CPackItemTableModel::SetPlacementValue( edited, m_host->GetShownPack(), m_host->GetShownVariant(), false, value.IsNULLOrEmpty() ? ASSETCONVERTER::CPackProjectPlacement::FormatAuto : value );
    else
    if ( "path" == key )
    {
        CORE::CString path;
        if ( !ASSETCONVERTER::CPackProjectPathRules::Normalise( value, path ) )
        {
            message = "\"" + value + "\" is not a path in a pack";
            return false;
        }
        CPackItemTableModel::SetPlacementValue( edited, m_host->GetShownPack(), m_host->GetShownVariant(), true, path );
    }
    return !CPackItemTableModel::AddItemChange( *item, edited, operations ) || m_session->EditItems( operations, message );
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackItemInspectorForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackItemInspectorForm";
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
