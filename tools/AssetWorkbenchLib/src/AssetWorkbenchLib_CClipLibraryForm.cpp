/*
 *  AssetWorkbenchLib: the clip library browser: clips by profile, tag and text, as a form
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

#include <algorithm>

#include "AssetWorkbenchLib_CClipLibraryForm.h"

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

const CORE::CEvent CClipLibraryForm::PreviewRequestedEvent = "GUCEF::ASSETWORKBENCH::CClipLibraryForm::PreviewRequestedEvent";
const CORE::CEvent CClipLibraryForm::RescanRequestedEvent = "GUCEF::ASSETWORKBENCH::CClipLibraryForm::RescanRequestedEvent";
const CORE::CEvent CClipLibraryForm::CloseRequestedEvent = "GUCEF::ASSETWORKBENCH::CClipLibraryForm::CloseRequestedEvent";
const CORE::CEvent CClipLibraryForm::EditRequestedEvent = "GUCEF::ASSETWORKBENCH::CClipLibraryForm::EditRequestedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const Columns = "Clip\nProfile\nTags\nLength\nLoop\nRoot motion";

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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CClipLibraryForm::RegisterEvents( void )
{GUCEF_TRACE;

    PreviewRequestedEvent.Initialize();
    RescanRequestedEvent.Initialize();
    CloseRequestedEvent.Initialize();
    EditRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CClipLibraryForm::CClipLibraryForm( void )
    : GUI::CFormEx()
    , m_library( GUCEF_NULL )
    , m_profiles()
    , m_tags()
    , m_shown()
    , m_profileId()
    , m_tagPrefix()
    , m_text()
    , m_selected( -1 )
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CClipLibraryForm::CClipLibraryForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_library( GUCEF_NULL )
    , m_profiles()
    , m_tags()
    , m_shown()
    , m_profileId()
    , m_tagPrefix()
    , m_text()
    , m_selected( -1 )
    , m_showing( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CClipLibraryForm::~CClipLibraryForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CClipLibraryForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CClipLibraryForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CClipLibraryForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "ClipLibrary", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* title = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Title", "0,8 0,4", "1,-16 0,26" );
    Set( title, GUI::EWidgetProperty_Text, "Clip library" );
    Set( title, GUI::EWidgetProperty_Tooltip, "The clips of the clip library: role space clips play retargeted on any model whose rig mapping binds their profile" );
    CORE::CDataNode* profile = GUI::CFormLayout::AddWidgetNode( *root, "Combobox", "Profile", "0,8 0,34", "0.5,-12 0,30" );
    Set( profile, GUI::EWidgetProperty_Tooltip, "Only the clips of this rig profile" );
    CORE::CDataNode* tag = GUI::CFormLayout::AddWidgetNode( *root, "Combobox", "Tag", "0.5,4 0,34", "0.5,-12 0,30" );
    Set( tag, GUI::EWidgetProperty_Tooltip, "Only the clips with this tag or one below it (the number of clips in brackets)" );
    CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( *root, "Editbox", "Text", "0,8 0,68", "1,-16 0,30" );
    Set( text, GUI::EWidgetProperty_Tooltip, "Words that each occur in the name, path, tags or source of a clip" );
    CORE::CDataNode* grid = GUI::CFormLayout::AddWidgetNode( *root, "GridView", "Clips", "0,8 0,104", "1,-16 1,-184" );
    Set( grid, GUI::EWidgetProperty_FitColumns, "true" );
    Set( grid, GUI::EWidgetProperty_Tooltip, "The clips the filters let through; select one and press Preview (or double click) to play it on the model" );
    Set( grid, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,8 1,-76", "1,-16 0,36" );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    AddButton( *root, "Preview", "Preview", "0,8 1,-36", "0.25,-11 0,30", "Plays the selected clip on the model, retargeted when it is in role space (a double click too)" );
    AddButton( *root, "Edit", "Edit copy", "0.25,3 1,-36", "0.25,-6 0,30", "Authors a copy of the selected clip on this model (baked onto its skeleton), to save under another name" );
    AddButton( *root, "Rescan", "Rescan", "0.5,3 1,-36", "0.25,-6 0,30", "Reads the folders of the library again" );
    AddButton( *root, "Close", "Close", "0.75,3 1,-36", "0.25,-11 0,30", "Closes the browser; a clip that plays goes on" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback buttonCallback( this, &CClipLibraryForm::OnButtonActivated );
    const char* const buttons[] = { "Preview", "Edit", "Rescan", "Close" };
    for ( UInt32 i=0; i<4; ++i )
    {
        GUI::CWidget* widget = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    TEventCallback filterCallback( this, &CClipLibraryForm::OnFilterChanged );
    const char* const filters[] = { "Profile", "Tag", "Text" };
    for ( UInt32 i=0; i<3; ++i )
    {
        GUI::CWidget* widget = GetWidget( filters[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ValueChangedEvent, filterCallback );
    }
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Clips" );
    if ( GUCEF_NULL != grid )
    {
        grid->SetProperty( GUI::EWidgetProperty_Columns, Columns );
        TEventCallback selectCallback( this, &CClipLibraryForm::OnRowSelected );
        SubscribeTo( grid, GUI::CGridView::SelectionChangedEvent, selectCallback );
        TEventCallback openCallback( this, &CClipLibraryForm::OnButtonActivated );
        SubscribeTo( grid, GUI::CWidget::ActivatedEvent, openCallback );
    }
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::SetLibrary( const ANIMATION::CAnimationClipLibrary* library )
{GUCEF_TRACE;

    m_library = library;
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::Refresh( void )
{GUCEF_TRACE;

    ShowProfiles();
    ShowTags();
    ShowClips();
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::ShowProfiles( void )
{GUCEF_TRACE;

    m_profiles.clear();
    if ( GUCEF_NULL != m_library )
        m_library->ObtainProfileIds( m_profiles );
    // a profile asked for that no clip has yet is a choice too: it lists nothing
    if ( !m_profileId.IsNULLOrEmpty() && m_profiles.end() == std::find( m_profiles.begin(), m_profiles.end(), m_profileId ) )
        m_profiles.push_back( m_profileId );
    GUI::CWidget* combo = GetWidget( "Profile" );
    if ( GUCEF_NULL == combo )
        return;
    CORE::CString items = "Any profile";
    Int32 selected = 0;
    for ( size_t p=0; p<m_profiles.size(); ++p )
    {
        items += "\n" + m_profiles[ p ];
        if ( m_profiles[ p ] == m_profileId )
            selected = (Int32) p + 1;
    }
    if ( 0 == selected )
        m_profileId.Clear();
    m_showing = true;
    combo->SetProperty( GUI::EWidgetProperty_Items, items );
    combo->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, selected );
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::ShowTags( void )
{GUCEF_TRACE;

    m_tags.clear();
    ANIMATION::CAnimationClipLibrary::TTagNodeVector nodes;
    if ( GUCEF_NULL != m_library )
        m_library->GetTagTree( m_profileId, nodes );
    GUI::CWidget* combo = GetWidget( "Tag" );
    if ( GUCEF_NULL == combo )
        return;
    CORE::CString items = "Any tag";
    Int32 selected = 0;
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        // the tags clips have; the empty ones of the vocabulary are left out
        if ( 0 == nodes[ n ].totalCount )
            continue;
        CORE::CString indent;
        for ( UInt32 d=0; d<nodes[ n ].depth; ++d )
            indent += "  ";
        items += "\n" + indent + nodes[ n ].name + " (" + CORE::UInt32ToString( nodes[ n ].totalCount ) + ")";
        m_tags.push_back( nodes[ n ].path );
        if ( nodes[ n ].path == m_tagPrefix )
            selected = (Int32) m_tags.size();
    }
    if ( 0 == selected )
        m_tagPrefix.Clear();
    m_showing = true;
    combo->SetProperty( GUI::EWidgetProperty_Items, items );
    combo->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, selected );
    m_showing = false;
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::ShowClips( void )
{GUCEF_TRACE;

    const CORE::CString selectedPath = GetSelectedPath();
    m_shown.clear();
    if ( GUCEF_NULL != m_library )
        m_library->Query( m_profileId, m_tagPrefix, 0, m_text, m_shown );
    GUI::CGridView::TRowVector rows;
    m_selected = -1;
    for ( size_t c=0; c<m_shown.size(); ++c )
    {
        const ANIMATION::CAnimationClipLibraryEntry& entry = *m_shown[ c ];
        CORE::CString tags;
        for ( size_t t=0; t<entry.tagPaths.size(); ++t )
            tags += ( 0 == t ? CORE::CString::Empty : CORE::CString( ", " ) ) + entry.tagPaths[ t ];
        GUI::CGridView::TStringVector cells;
        cells.push_back( entry.info.name.IsNULLOrEmpty() ? entry.path : entry.info.name );
        cells.push_back( entry.IsRoleSpace() ? entry.info.profileId : CORE::CString( "skeleton" ) );
        cells.push_back( tags );
        cells.push_back( Seconds( entry.info.duration ) );
        cells.push_back( entry.info.loop ? "loop" : "once" );
        cells.push_back( entry.HasRootMotion() ? "yes" : "no" );
        rows.push_back( cells );
        if ( entry.path == selectedPath )
            m_selected = (Int32) c;
    }
    m_showing = true;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Clips" );
    if ( GUCEF_NULL != grid )
    {
        grid->SetRows( rows );
        if ( m_selected >= 0 )
            grid->SetSelectedRow( m_selected );
    }
    m_showing = false;
    const UInt32 total = GUCEF_NULL != m_library ? m_library->GetClipCount() : 0;
    SetStatus( CORE::UInt32ToString( (UInt32) m_shown.size() ) + " of " + CORE::UInt32ToString( total ) + " clips" +
               ( 0 == total ? CORE::CString( ": the folders of the library hold no .gucanim files (anim library add <vfs folder>, anim placeholders write <vfs folder>)" ) : CORE::CString::Empty ) );
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::ReadFilters( void )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "Profile" );
    const Int32 profile = GUCEF_NULL != widget ? widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : 0;
    m_profileId = profile > 0 && profile <= (Int32) m_profiles.size() ? m_profiles[ profile - 1 ] : CORE::CString::Empty;
    widget = GetWidget( "Tag" );
    const Int32 tag = GUCEF_NULL != widget ? widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : 0;
    m_tagPrefix = tag > 0 && tag <= (Int32) m_tags.size() ? m_tags[ tag - 1 ] : CORE::CString::Empty;
    widget = GetWidget( "Text" );
    m_text = GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::SetFilter( const CORE::CString& profileId, const CORE::CString& tagPrefix, const CORE::CString& text )
{GUCEF_TRACE;

    m_profileId = profileId;
    m_tagPrefix = tagPrefix;
    m_text = text;
    ShowProfiles();
    // a tag that the tree does not list is still a filter: the library takes a tag without its profile
    const CORE::CString wanted = tagPrefix;
    ShowTags();
    m_tagPrefix = wanted;
    GUI::CWidget* widget = GetWidget( "Text" );
    if ( GUCEF_NULL != widget )
    {
        m_showing = true;
        widget->SetProperty( GUI::EWidgetProperty_Text, text );
        m_showing = false;
    }
    ShowClips();
}

/*-------------------------------------------------------------------------*/

const ANIMATION::CAnimationClipLibrary::TEntryVector&
CClipLibraryForm::GetShownClips( void ) const
{GUCEF_TRACE;

    return m_shown;
}

/*-------------------------------------------------------------------------*/

bool
CClipLibraryForm::SelectClip( const CORE::CString& pathOrName )
{GUCEF_TRACE;

    Int32 found = -1;
    const CORE::CString lower = pathOrName.Lowercase();
    for ( size_t c=0; c<m_shown.size() && found < 0; ++c )
        if ( m_shown[ c ]->path == pathOrName )
            found = (Int32) c;
    for ( size_t c=0; c<m_shown.size() && found < 0; ++c )
        if ( m_shown[ c ]->info.name.Lowercase().HasSubstr( lower ) >= 0 || m_shown[ c ]->path.Lowercase().HasSubstr( lower ) >= 0 )
            found = (Int32) c;
    if ( found < 0 )
        return false;
    m_selected = found;
    m_showing = true;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Clips" );
    if ( GUCEF_NULL != grid )
    {
        grid->SetSelectedRow( found );
        grid->ScrollToRow( found );
    }
    m_showing = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipLibraryForm::GetSelectedPath( void ) const
{GUCEF_TRACE;

    return m_selected >= 0 && m_selected < (Int32) m_shown.size() ? m_shown[ m_selected ]->path : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipLibraryForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CClipLibraryForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CClipLibraryForm::Press( const CORE::CString& button )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( button );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::OnFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    const CORE::CString profile = m_profileId;
    ReadFilters();
    if ( profile != m_profileId )
        ShowTags();
    ShowClips();
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::OnRowSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    GUI::CGridView* grid = GetWidgetAs< GUI::CGridView >( "Clips" );
    if ( GUCEF_NULL != grid )
        m_selected = grid->GetSelectedRow();
}

/*-------------------------------------------------------------------------*/

void
CClipLibraryForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == GetWidget( "Preview" ) || notifier == GetWidget( "Clips" ) || notifier == GetWidget( "Edit" ) )
    {
        const CORE::CString path = GetSelectedPath();
        if ( path.IsNULLOrEmpty() )
        {
            SetStatus( "Select a clip first" );
            return;
        }
        CORE::TCloneableString data( path );
        NotifyObservers( notifier == GetWidget( "Edit" ) ? EditRequestedEvent : PreviewRequestedEvent, &data );
    }
    else
    if ( notifier == GetWidget( "Rescan" ) )
        NotifyObservers( RescanRequestedEvent );
    else
    if ( notifier == GetWidget( "Close" ) )
        NotifyObservers( CloseRequestedEvent );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
