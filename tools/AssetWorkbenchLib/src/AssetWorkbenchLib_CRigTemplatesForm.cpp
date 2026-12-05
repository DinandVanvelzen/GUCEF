/*
 *  AssetWorkbenchLib: the rig templates and clip candidates of the clip harvest, as a form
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */



#include "AssetWorkbenchLib_CRigTemplatesForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CRigTemplatesForm::TemplateSelectedEvent = "GUCEF::ASSETWORKBENCH::CRigTemplatesForm::TemplateSelectedEvent";
const CORE::CEvent CRigTemplatesForm::CandidateSelectedEvent = "GUCEF::ASSETWORKBENCH::CRigTemplatesForm::CandidateSelectedEvent";
const CORE::CEvent CRigTemplatesForm::ActionRequestedEvent = "GUCEF::ASSETWORKBENCH::CRigTemplatesForm::ActionRequestedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const TemplateColumns = "Template\nProfile\nClips";
const char* const CandidateColumns = "Clip\nLength\nState";
const char* const Buttons[] = { "Refresh", "Preview", "Accept", "Reject", "Tag", "Reset" };
const UInt32 ButtonCount = 6;

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

CORE::CDataNode*
AddButton( CORE::CDataNode& parent, const char* name, const char* text, const char* position, const char* size, const CORE::CString& tooltip )
{
    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( parent, "Button", name, position, size );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
    return button;
}

CORE::CString
Seconds( Float32 seconds )
{
    const Int32 ms = (Int32) ( seconds * 1000.0f + 0.5f );
    const Int32 hundredths = ( ms % 1000 ) / 10;
    return CORE::Int32ToString( ms / 1000 ) + "." + ( hundredths < 10 ? "0" : "" ) + CORE::Int32ToString( hundredths ) + " s";
}

CORE::CString
Join( const CORE::CString::StringVector& items, const char* separator )
{
    CORE::CString text;
    for ( size_t i=0; i<items.size(); ++i )
        text += ( 0 == i ? CORE::CString::Empty : CORE::CString( separator ) ) + items[ i ];
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRigTemplatesForm::RegisterEvents( void )
{GUCEF_TRACE;

    TemplateSelectedEvent.Initialize();
    CandidateSelectedEvent.Initialize();
    ActionRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CRigTemplatesForm::CRigTemplatesForm( void )
    : GUI::CFormEx()
    , m_showing( false )
    , m_shownCandidate()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigTemplatesForm::CRigTemplatesForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_showing( false )
    , m_shownCandidate()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigTemplatesForm::~CRigTemplatesForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigTemplatesForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CRigTemplatesForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplatesForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    // top down: the title with Refresh, the templates (30 %), the candidates, the sources of the selected one, the tags, two rows of actions, the status
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "RigTemplates", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* title = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Title", "0,8 0,4", "1,-104 0,26" );
    Set( title, GUI::EWidgetProperty_Text, "Rig templates" );
    Set( title, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( title, GUI::EWidgetProperty_Tooltip, "The skeletons of the packs of the store grouped by similarity (clip harvest); each template offers the clips of its models as candidates for the library" );
    AddButton( *root, "Refresh", "Refresh", "1,-92 0,4", "0,84 0,26", "Reads the rig templates of the last harvest again (a harvest is started in Import and Conversion)" );
    CORE::CDataNode* templates = GUI::CFormLayout::AddWidgetNode( *root, "GridView", "Templates", "0,8 0,34", "1,-16 0.3,-20" );
    Set( templates, GUI::EWidgetProperty_FitColumns, "true" );
    Set( templates, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( templates, GUI::EWidgetProperty_Tooltip, "The rig templates (named after the pack of the representative model): the profile the auto mapper proposes and the number of clip candidates; select one to list its candidates" );
    CORE::CDataNode* candidates = GUI::CFormLayout::AddWidgetNode( *root, "GridView", "Candidates", "0,8 0.3,18", "1,-16 0.7,-222" );
    Set( candidates, GUI::EWidgetProperty_FitColumns, "true" );
    Set( candidates, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( candidates, GUI::EWidgetProperty_Tooltip, "The clip candidates of the template: identical clips of several packs are one row; select one to see its sources, double click to preview it" );
    CORE::CDataNode* details = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Details", "0,8 1,-200", "1,-16 0,58" );
    Set( details, GUI::EWidgetProperty_WordWrap, "true" );
    Set( details, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( details, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( details, GUI::EWidgetProperty_TextColour, "176,182,196,255" );
    CORE::CDataNode* tags = GUI::CFormLayout::AddWidgetNode( *root, "Editbox", "Tags", "0,8 1,-138", "1,-16 0,28" );
    Set( tags, GUI::EWidgetProperty_Tooltip, "The tag paths of the clip, separated by commas (humanoid/locomotion/run); Accept and Tag use them" );
    AddButton( *root, "Preview", "Preview", "0,8 1,-106", "0.333,-11 0,28", "Plays the candidate on the representative model of the template (retargeted when it is in role space)" );
    AddButton( *root, "Accept", "Accept", "0.333,3 1,-106", "0.333,-6 0,28", "Bakes the candidate to role space and stores it as a clip of the library with these tags and its licence" );
    AddButton( *root, "Reject", "Reject", "0.667,3 1,-106", "0.333,-11 0,28", "Marks the candidate as not wanted; a later harvest keeps the mark" );
    AddButton( *root, "Tag", "Set tags", "0,8 1,-74", "0.5,-12 0,28", "Gives the candidate the tags of the field (before it is accepted)" );
    AddButton( *root, "Reset", "Reset", "0.5,4 1,-74", "0.5,-12 0,28", "Back to pending; the library clip of an accepted candidate is removed" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,8 1,-42", "1,-16 0,36" );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CRigTemplatesForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CRigTemplatesForm::OnButtonActivated );
    for ( UInt32 i=0; i<ButtonCount; ++i )
    {
        GUI::CWidget* widget = GetWidget( Buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    GUI::CGridView* templates = GetWidgetAs< GUI::CGridView >( "Templates" );
    if ( GUCEF_NULL != templates )
    {
        templates->SetProperty( GUI::EWidgetProperty_Columns, TemplateColumns );
        TEventCallback selectCallback( this, &CRigTemplatesForm::OnTemplateSelected );
        SubscribeTo( templates, GUI::CGridView::SelectionChangedEvent, selectCallback );
    }
    GUI::CGridView* candidates = GetWidgetAs< GUI::CGridView >( "Candidates" );
    if ( GUCEF_NULL != candidates )
    {
        candidates->SetProperty( GUI::EWidgetProperty_Columns, CandidateColumns );
        TEventCallback selectCallback( this, &CRigTemplatesForm::OnCandidateSelected );
        SubscribeTo( candidates, GUI::CGridView::SelectionChangedEvent, selectCallback );
        SubscribeTo( candidates, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigTemplatesForm::Show( const CRigTemplateHarvest& harvest )
{GUCEF_TRACE;

    m_showing = true;
    const CRigTemplateHarvest::TTemplateVector& templates = harvest.GetTemplates();
    GUI::CGridView* templateGrid = GetWidgetAs< GUI::CGridView >( "Templates" );
    if ( GUCEF_NULL != templateGrid )
    {
        GUI::CGridView::TRowVector rows;
        for ( size_t t=0; t<templates.size(); ++t )
        {
            const CRigTemplateHarvest::STemplate& entry = templates[ t ];
            GUI::CGridView::TStringVector cells;
            cells.push_back( entry.representativePack.IsNULLOrEmpty() ? entry.id : entry.representativePack );
            cells.push_back( entry.profile.IsNULLOrEmpty() ? CORE::CString( "custom" ) : entry.profile + " " + CORE::UInt32ToString( (UInt32) ( entry.profileFit * 100.0f + 0.5f ) ) + "%" );
            cells.push_back( CORE::UInt32ToString( entry.candidates ) );
            rows.push_back( cells );
        }
        templateGrid->SetRows( rows );
        if ( harvest.GetSelectedTemplate() >= 0 )
            templateGrid->SetSelectedRow( harvest.GetSelectedTemplate() );
    }
    const CRigTemplateHarvest::TCandidateVector& candidates = harvest.GetCandidates();
    GUI::CGridView* candidateGrid = GetWidgetAs< GUI::CGridView >( "Candidates" );
    if ( GUCEF_NULL != candidateGrid )
    {
        GUI::CGridView::TRowVector rows;
        for ( size_t c=0; c<candidates.size(); ++c )
        {
            const CRigTemplateHarvest::SCandidate& candidate = candidates[ c ];
            GUI::CGridView::TStringVector cells;
            cells.push_back( candidate.name );
            cells.push_back( Seconds( candidate.duration ) );
            cells.push_back( candidate.state );
            rows.push_back( cells );
        }
        candidateGrid->SetRows( rows );
        if ( harvest.GetSelectedCandidate() >= 0 )
            candidateGrid->SetSelectedRow( harvest.GetSelectedCandidate() );
    }

    // the selected candidate: its template, where it comes from and under which licence
    const CRigTemplateHarvest::SCandidate* candidate = harvest.GetSelectedCandidateData();
    const CRigTemplateHarvest::STemplate* entry = harvest.GetSelectedTemplateData();
    CORE::CString details;
    if ( GUCEF_NULL != entry )
        details = "Template " + entry->id + ": " + CORE::UInt32ToString( entry->bones ) + " bones, " + CORE::UInt32ToString( entry->members ) + " models, " +
                  CORE::UInt32ToString( entry->accepted ) + " accepted, " + CORE::UInt32ToString( entry->rejected ) + " rejected, shown on " + entry->representativePack + " " + entry->representativeResource +
                  ( entry->customProfileSeed ? "; no profile fits well: a custom profile can be seeded from it" : CORE::CString::Empty );
    if ( GUCEF_NULL != candidate )
    {
        details += "\n" + candidate->name + ( candidate->loop ? ", loops" : CORE::CString::Empty ) + ", root motion " + candidate->rootMotion + ", " +
                   CORE::UInt32ToString( (UInt32) candidate->sources.size() ) + " sources" + ( candidate->clip.IsNULLOrEmpty() ? CORE::CString::Empty : ", in the library as " + candidate->clip );
        for ( size_t s=0; s<candidate->sources.size(); ++s )
            details += "\n" + candidate->sources[ s ].packTitle + " (" + candidate->sources[ s ].space + "), licence " + candidate->sources[ s ].licence +
                       ( candidate->sources[ s ].noMachineLearning ? ", no machine learning" : CORE::CString::Empty );
    }
    GUI::CWidget* label = GetWidget( "Details" );
    if ( GUCEF_NULL != label )
    {
        label->SetProperty( GUI::EWidgetProperty_Text, details );
        label->SetProperty( GUI::EWidgetProperty_Tooltip, details );
    }
    // the tags field follows the selection, not every change of the lists (the user may be typing)
    const CORE::CString candidateId = GUCEF_NULL != candidate ? candidate->id : CORE::CString::Empty;
    if ( candidateId != m_shownCandidate )
    {
        m_shownCandidate = candidateId;
        SetTagsText( GUCEF_NULL != candidate ? Join( candidate->tags, ", " ) : CORE::CString::Empty );
    }
    const bool pending = GUCEF_NULL != candidate && "accepted" != candidate->state;
    const bool idle = !harvest.IsBusy();
    const char* const needCandidate[] = { "Preview", "Reset" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* button = GetWidget( needCandidate[ i ] );
        if ( GUCEF_NULL != button )
            button->SetEnabled( GUCEF_NULL != candidate && idle );
    }
    const char* const needPending[] = { "Accept", "Reject", "Tag" };
    for ( UInt32 i=0; i<3; ++i )
    {
        GUI::CWidget* button = GetWidget( needPending[ i ] );
        if ( GUCEF_NULL != button )
            button->SetEnabled( pending && idle );
    }
    m_showing = false;
    SetStatus( harvest.GetStatus() );
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CRigTemplatesForm::GetTags( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector tags;
    GUI::CWidget* field = const_cast< CRigTemplatesForm* >( this )->GetWidget( "Tags" );
    if ( GUCEF_NULL == field )
        return tags;
    const CORE::CString::StringVector parts = field->GetProperty( GUI::EWidgetProperty_Text ).ParseElements( ',', false );
    for ( size_t i=0; i<parts.size(); ++i )
    {
        const CORE::CString tag = parts[ i ].Trim( true ).Trim( false );
        if ( !tag.IsNULLOrEmpty() )
            tags.push_back( tag );
    }
    return tags;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplatesForm::SetTagsText( const CORE::CString& text )
{GUCEF_TRACE;

    GUI::CWidget* field = GetWidget( "Tags" );
    if ( GUCEF_NULL != field )
        field->SetProperty( GUI::EWidgetProperty_Text, text );
}

/*-------------------------------------------------------------------------*/

void
CRigTemplatesForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigTemplatesForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CRigTemplatesForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplatesForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( button );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplatesForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CORE::CString action;
    if ( notifier == GetWidget( "Candidates" ) )
        action = "preview";
    for ( UInt32 i=0; i<ButtonCount && action.IsNULLOrEmpty(); ++i )
        if ( notifier == GetWidget( Buttons[ i ] ) )
            action = CORE::CString( Buttons[ i ] ).Lowercase();
    if ( action.IsNULLOrEmpty() )
        return;
    CORE::TCloneableString data( action );
    NotifyObservers( ActionRequestedEvent, &data );
}

/*-------------------------------------------------------------------------*/

void
CRigTemplatesForm::OnTemplateSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Templates" );
    if ( GUCEF_NULL == grid || grid->GetSelectedRow() < 0 )
        return;
    CORE::TCloneableString data( CORE::Int32ToString( grid->GetSelectedRow() ) );
    NotifyObservers( TemplateSelectedEvent, &data );
}

/*-------------------------------------------------------------------------*/

void
CRigTemplatesForm::OnCandidateSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Candidates" );
    if ( GUCEF_NULL == grid || grid->GetSelectedRow() < 0 )
        return;
    CORE::TCloneableString data( CORE::Int32ToString( grid->GetSelectedRow() ) );
    NotifyObservers( CandidateSelectedEvent, &data );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
