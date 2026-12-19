/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CInputSettingsForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CInputSettingsForm::PageTitle = "Input";

namespace {

/** The device classes of the selector at the top of the page in action profile mode */
const char* const DeviceButtons[ 4 ] = { "DeviceKeyboard", "DeviceMouse", "DeviceGamepad", "DeviceTouch" };
const char* const DeviceTexts[ 4 ] = { "Keyboard", "Mouse", "Gamepad", "Touch" };

/** What the line under the list says when there is nothing else to say */
const char* const ProfileHintText = "Click a binding to change it, then press the key or button you want. Escape cancels, Backspace clears.";

/** The columns of a row as parts of its width: the name of the action, a chip per slot, the reset */
const Float32 NameColumnWidth = 0.46f;
const Float32 ChipColumnWidth = 0.22f;
const Int32 RowHeight = 40;

/** The status line under the list, alone and with the answers to a conflict on its right */
const char* const StatusSizeAlone = "1,-48 0,48";
const char* const StatusSizeWithAnswers = "1,-460 0,48";

/** The tooltip of the chip of a control the application handles itself */
const char* const FixedControlTooltip = "Always works; cannot be changed";

CString
ColumnPosition( Float32 left, Int32 top )
{GUCEF_TRACE;

    return CORE::FloatToString( left ) + ",0 0," + CORE::Int32ToString( top );
}

CString
ColumnSize( Float32 width, Int32 height )
{GUCEF_TRACE;

    return CORE::FloatToString( width ) + ",-8 0," + CORE::Int32ToString( height );
}

}


/*-------------------------------------------------------------------------*/

CInputSettingsForm::CInputSettingsForm( void )
    : CSettingsPageForm()
    , m_shortcuts( GUCEF_NULL )
    , m_actions()
    , m_rebindingActionId()
    , m_status()
    , m_groups()
    , m_rebindingGroupId()
    , m_lineActions()
    , m_model()
    , m_profileMode( false )
    , m_profilePath()
    , m_importPath()
    , m_importContext( "imported" )
    , m_filterText()
    , m_advancedContexts()
    , m_rowKeys()
    , m_rowPanels()
    , m_rowChips()
    , m_rowResets()
    , m_rowFixed()
    , m_groupBoxes()
    , m_groupResets()
    , m_groupContexts()
    , m_selectedRow( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputSettingsForm::~CInputSettingsForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetShortcutMap( CKeyboardShortcutMap* shortcuts )
{GUCEF_TRACE;

    m_shortcuts = shortcuts;
}

/*-------------------------------------------------------------------------*/

CKeyboardShortcutMap*
CInputSettingsForm::GetShortcutMap( void ) const
{GUCEF_TRACE;

    return m_shortcuts;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::AddAction( const CString& actionId, const CString& title, INPUT::KeyCode defaultKey, UInt32 defaultModifiers )
{GUCEF_TRACE;

    if ( actionId.IsNULLOrEmpty() || GUCEF_NULL != FindAction( actionId ) )
        return false;
    TAction action;
    action.groupId.Clear();
    action.actionId = actionId;
    action.title = title.IsNULLOrEmpty() ? actionId : title;
    action.defaultKey = defaultKey;
    action.defaultModifiers = CKeyboardShortcutMap::NormalizeModifiers( defaultModifiers );
    action.key = defaultKey;
    action.modifiers = action.defaultModifiers;
    m_actions.push_back( action );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputSettingsForm::GetActionCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_actions.size();
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::MakeLine( const TAction& action ) const
{GUCEF_TRACE;

    const CString chord = INPUT::KEYCODE_UNASSIGNED == action.key ? CString( "(none)" ) : CKeyboardShortcutMap::DescribeChord( action.key, action.modifiers );
    return action.title + "    " + chord;
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::GetActionLine( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_actions.size() ? MakeLine( m_actions[ index ] ) : CString::Empty;
}

/*-------------------------------------------------------------------------*/

CInputSettingsForm::TAction*
CInputSettingsForm::FindAction( const CString& actionId )
{GUCEF_TRACE;

    return FindGroupAction( CString::Empty, actionId );
}

/*-------------------------------------------------------------------------*/

const CInputSettingsForm::TAction*
CInputSettingsForm::FindAction( const CString& actionId ) const
{GUCEF_TRACE;

    return FindGroupAction( CString::Empty, actionId );
}

/*-------------------------------------------------------------------------*/

CInputSettingsForm::TAction*
CInputSettingsForm::FindGroupAction( const CString& groupId, const CString& actionId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
        if ( m_actions[ i ].actionId == actionId && m_actions[ i ].groupId == groupId )
            return &m_actions[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CInputSettingsForm::TAction*
CInputSettingsForm::FindGroupAction( const CString& groupId, const CString& actionId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
        if ( m_actions[ i ].actionId == actionId && m_actions[ i ].groupId == groupId )
            return &m_actions[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CInputSettingsForm::TGroup*
CInputSettingsForm::FindGroup( const CString& groupId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_groups.size(); ++i )
        if ( m_groups[ i ].groupId == groupId )
            return &m_groups[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CKeyboardShortcutMap*
CInputSettingsForm::GetMapOfGroup( const CString& groupId ) const
{GUCEF_TRACE;

    if ( groupId.IsNULLOrEmpty() )
        return m_shortcuts;
    const TGroup* group = FindGroup( groupId );
    return GUCEF_NULL != group ? group->shortcuts : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::AddGroup( const CString& groupId, const CString& title, CKeyboardShortcutMap* shortcuts )
{GUCEF_TRACE;

    if ( groupId.IsNULLOrEmpty() || GUCEF_NULL != FindGroup( groupId ) )
        return false;
    TGroup group;
    group.groupId = groupId;
    group.title = title.IsNULLOrEmpty() ? groupId : title;
    group.shortcuts = shortcuts;
    m_groups.push_back( group );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputSettingsForm::GetGroupCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_groups.size();
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::AddGroupAction( const CString& groupId, const CString& actionId, const CString& title, INPUT::KeyCode defaultKey, UInt32 defaultModifiers )
{GUCEF_TRACE;

    if ( groupId.IsNULLOrEmpty() )
        return AddAction( actionId, title, defaultKey, defaultModifiers );
    if ( actionId.IsNULLOrEmpty() || GUCEF_NULL == FindGroup( groupId ) || GUCEF_NULL != FindGroupAction( groupId, actionId ) )
        return false;
    TAction action;
    action.groupId = groupId;
    action.actionId = actionId;
    action.title = title.IsNULLOrEmpty() ? actionId : title;
    action.defaultKey = defaultKey;
    action.defaultModifiers = CKeyboardShortcutMap::NormalizeModifiers( defaultModifiers );
    action.key = defaultKey;
    action.modifiers = action.defaultModifiers;
    m_actions.push_back( action );
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::FindOwner( const CString& exceptActionId, INPUT::KeyCode key, UInt32 modifiers ) const
{GUCEF_TRACE;

    const TAction* except = FindAction( exceptActionId );
    if ( GUCEF_NULL != except )
        return FindOwner( *except, key, modifiers );
    for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
        if ( m_actions[ i ].key == key && m_actions[ i ].modifiers == modifiers )
            return m_actions[ i ].title;
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::FindOwner( const TAction& except, INPUT::KeyCode key, UInt32 modifiers ) const
{GUCEF_TRACE;

    // a chord is unique within a group and against the global group; two other groups may share it
    for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
    {
        const TAction& other = m_actions[ i ];
        if ( &other == &except || other.key != key || other.modifiers != modifiers )
            continue;
        if ( other.groupId != except.groupId && !other.groupId.IsNULLOrEmpty() && !except.groupId.IsNULLOrEmpty() )
            continue;
        const TGroup* group = FindGroup( other.groupId );
        return GUCEF_NULL != group ? other.title + " (" + group->title + ")" : other.title;
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::GetPendingChord( const CString& actionId, INPUT::KeyCode& key, UInt32& modifiers ) const
{GUCEF_TRACE;

    return GetPendingGroupChord( CString::Empty, actionId, key, modifiers );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::GetPendingGroupChord( const CString& groupId, const CString& actionId, INPUT::KeyCode& key, UInt32& modifiers ) const
{GUCEF_TRACE;

    const TAction* action = FindGroupAction( groupId, actionId );
    if ( GUCEF_NULL == action )
        return false;
    key = action->key;
    modifiers = action->modifiers;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CInputSettingsForm::GetSelectedActionIndex( void )
{GUCEF_TRACE;

    // the rows of the binding model have chips: the row of the chip that was clicked last
    if ( m_profileMode )
        return m_selectedRow >= 0 && m_selectedRow < (Int32) m_model.GetRowCount() ? m_selectedRow : -1;
    CListbox* list = GetWidgetAs< CListbox >( "Actions" );
    const Int32 selected = GUCEF_NULL != list ? list->GetSelectedIndex() : -1;
    return selected >= 0 && selected < (Int32) m_lineActions.size() ? m_lineActions[ (UInt32) selected ] : -1;
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::GetSelectedActionId( void )
{GUCEF_TRACE;

    const Int32 index = GetSelectedActionIndex();
    return index >= 0 ? m_actions[ (UInt32) index ].actionId : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::SelectAction( const CString& actionId )
{GUCEF_TRACE;

    return SelectGroupAction( CString::Empty, actionId );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::SelectGroupAction( const CString& groupId, const CString& actionId )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Actions" );
    const TAction* action = FindGroupAction( groupId, actionId );
    if ( GUCEF_NULL == list || GUCEF_NULL == action )
        return false;
    const Int32 index = (Int32) ( action - &m_actions[ 0 ] );
    for ( UInt32 line=0; line<(UInt32) m_lineActions.size(); ++line )
        if ( m_lineActions[ line ] == index )
            return list->SetSelectedIndex( (Int32) line );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::BuildLines( CString::StringVector& lines, GUCEF::vector< Int32 >& lineActions ) const
{GUCEF_TRACE;

    lines.clear();
    lineActions.clear();

    // the actions of a binding set: a line per row, a title line per context when there are several
    if ( m_profileMode )
    {
        UInt32 contextCount = 0;
        CString lastContext;
        for ( UInt32 r=0; r<m_model.GetRowCount(); ++r )
        {
            if ( 0 == r || m_model.GetRow( r ).GetContextName() != lastContext )
                ++contextCount;
            lastContext = m_model.GetRow( r ).GetContextName();
        }
        lastContext.Clear();
        for ( UInt32 r=0; r<m_model.GetRowCount(); ++r )
        {
            const CActionBindingRow& row = m_model.GetRow( r );
            if ( contextCount > 1 && ( 0 == r || row.GetContextName() != lastContext ) )
            {
                lines.push_back( "[" + m_model.GetContextTitle( row.GetContextName() ) + "]" );
                lineActions.push_back( -1 );
            }
            lastContext = row.GetContextName();
            lines.push_back( m_model.GetRowText( r ) );
            lineActions.push_back( (Int32) r );
        }
        return;
    }

    // without groups a line per action; with groups the global actions under "Global", then each group under its title
    const bool titled = !m_groups.empty();
    for ( Int32 g=-1; g<(Int32) m_groups.size(); ++g )
    {
        const CString groupId = g < 0 ? CString::Empty : m_groups[ (UInt32) g ].groupId;
        bool titleShown = false;
        for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
        {
            if ( m_actions[ i ].groupId != groupId )
                continue;
            if ( titled && !titleShown )
            {
                lines.push_back( "[" + ( g < 0 ? CString( "Global" ) : m_groups[ (UInt32) g ].title ) + "]" );
                lineActions.push_back( -1 );
                titleShown = true;
            }
            lines.push_back( titled ? "    " + MakeLine( m_actions[ i ] ) : MakeLine( m_actions[ i ] ) );
            lineActions.push_back( (Int32) i );
        }
    }
}

/*-------------------------------------------------------------------------*/

CString::StringVector
CInputSettingsForm::GetListLines( void ) const
{GUCEF_TRACE;

    CString::StringVector lines;
    GUCEF::vector< Int32 > lineActions;
    BuildLines( lines, lineActions );
    return lines;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::ShowStatus( const CString& text )
{GUCEF_TRACE;

    m_status = text;
    SetWidgetProperty( "Status", EWidgetProperty_Text, text );
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::GetStatusText( void )
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetActionProfile( const INPUT::CInputBindingSet& defaults, INPUT::CInputPlayerProfile* profile )
{GUCEF_TRACE;

    m_profileMode = true;
    m_model.SetActionProfile( defaults, profile );
    TEventCallback callback( this, &CInputSettingsForm::OnModelChanged );
    SubscribeTo( &m_model, CActionProfileBindingModel::ChangedEvent, callback );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::IsActionProfileMode( void ) const
{GUCEF_TRACE;

    return m_profileMode;
}

/*-------------------------------------------------------------------------*/

CActionProfileBindingModel&
CInputSettingsForm::GetBindingModel( void )
{GUCEF_TRACE;

    return m_model;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetCaptureSource( INPUT::CInputControllerBridge* bridge )
{GUCEF_TRACE;

    m_model.SetCaptureSource( bridge );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetProfilePath( const CString& path )
{GUCEF_TRACE;

    m_profilePath = path;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetImportPath( const CString& path, const CString& contextName )
{GUCEF_TRACE;

    m_importPath = path;
    if ( !contextName.IsNULLOrEmpty() )
        m_importContext = contextName;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::SaveProfile( void )
{GUCEF_TRACE;

    if ( !m_profileMode || m_profilePath.IsNULLOrEmpty() )
        return false;
    return m_model.SaveProfile( m_profilePath );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::LoadProfile( void )
{GUCEF_TRACE;

    if ( !m_profileMode || m_profilePath.IsNULLOrEmpty() )
        return false;
    CActionProfileBindingModel::TStringVector errors;
    return m_model.LoadProfile( m_profilePath, errors );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::ImportMap( void )
{GUCEF_TRACE;

    if ( !m_profileMode || m_importPath.IsNULLOrEmpty() )
        return false;
    CActionProfileBindingModel::TStringVector errors;
    return m_model.ImportActionMap( m_importPath, m_importContext, errors );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::UpdateCapture( Float64 deltaSeconds )
{GUCEF_TRACE;

    if ( m_profileMode )
        m_model.Update( deltaSeconds );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::SelectDeviceClass( const CString& deviceClass )
{GUCEF_TRACE;

    return m_profileMode && m_model.SetDeviceClass( deviceClass );
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::GetRowLine( UInt32 row ) const
{GUCEF_TRACE;

    return m_model.GetRowText( row );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::RefreshProfilePage( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetRootWidget() )
        return;
    ShowRows();
    ShowDeviceSelection();
    ShowStatus( m_model.GetStatusText().IsNULLOrEmpty() ? CString( ProfileHintText ) : m_model.GetStatusText() );
    const bool conflict = m_model.IsConflictPending();
    SetWidgetProperty( "Swap", EWidgetProperty_Visible, conflict ? "true" : "false" );
    SetWidgetProperty( "Replace", EWidgetProperty_Visible, conflict ? "true" : "false" );
    SetWidgetProperty( "CancelConflict", EWidgetProperty_Visible, conflict ? "true" : "false" );
    SetWidgetProperty( "Status", EWidgetProperty_Size, conflict ? StatusSizeWithAnswers : StatusSizeAlone );
    if ( m_model.HasChanges() && !HasChanges() )
    {
        SetHasChanges( true );
        NotifyObservers( PageChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnModelChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    RefreshProfilePage();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::ShowActions( void )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Actions" );
    if ( GUCEF_NULL == list )
        return;
    const Int32 selected = list->GetSelectedIndex();
    CString::StringVector built;
    BuildLines( built, m_lineActions );
    CListbox::TStringVector lines;
    for ( UInt32 i=0; i<(UInt32) built.size(); ++i )
        lines.push_back( built[ i ] );
    list->SetItems( lines );
    if ( selected >= 0 && selected < (Int32) lines.size() )
        list->SetSelectedIndex( selected );
    else
    if ( !lines.empty() )
        list->SetSelectedIndex( m_lineActions.empty() || m_lineActions[ 0 ] >= 0 || lines.size() < 2 ? 0 : 1 );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::BeginRebind( void )
{GUCEF_TRACE;

    const Int32 index = GetSelectedActionIndex();
    if ( index < 0 )
        return false;
    if ( m_profileMode )
        return m_model.BeginCapture( (UInt32) index, 0 );
    const TAction* action = &m_actions[ (UInt32) index ];
    m_rebindingActionId = action->actionId;
    m_rebindingGroupId = action->groupId;
    // the keys that follow come through this page: its button holds the focus
    CWidget* change = GetWidget( "Change" );
    if ( GUCEF_NULL != change && !change->HasFocus() )
        change->SetFocus();
    ShowStatus( "Press the new key for " + action->title + ", with Ctrl, Alt or Shift if you want. Escape cancels." );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::IsRebinding( void ) const
{GUCEF_TRACE;

    return m_profileMode ? m_model.IsCapturing() : !m_rebindingActionId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::Rebind( const CString& actionId, INPUT::KeyCode key, UInt32 modifiers )
{GUCEF_TRACE;

    return RebindGroupAction( CString::Empty, actionId, key, modifiers );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::RebindGroupAction( const CString& groupId, const CString& actionId, INPUT::KeyCode key, UInt32 modifiers )
{GUCEF_TRACE;

    TAction* action = FindGroupAction( groupId, actionId );
    if ( GUCEF_NULL == action || INPUT::KEYCODE_UNASSIGNED == key )
        return false;
    const UInt32 normalized = CKeyboardShortcutMap::NormalizeModifiers( modifiers );
    const CString owner = FindOwner( *action, key, normalized );
    const CString chord = CKeyboardShortcutMap::DescribeChord( key, normalized );
    if ( !owner.IsNULLOrEmpty() )
    {
        ShowStatus( chord + " is the key of " + owner + " already: choose another key, or change that one first." );
        return false;
    }
    action->key = key;
    action->modifiers = normalized;
    ShowActions();
    SetHasChanges( true );
    NotifyObservers( PageChangedEvent );
    ShowStatus( action->title + " is on " + chord + ". Apply keeps it." );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::ResetAction( const CString& actionId )
{GUCEF_TRACE;

    return ResetGroupAction( CString::Empty, actionId );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::ResetGroupAction( const CString& groupId, const CString& actionId )
{GUCEF_TRACE;

    const TAction* action = FindGroupAction( groupId, actionId );
    return GUCEF_NULL != action && RebindGroupAction( groupId, actionId, action->defaultKey, action->defaultModifiers );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::ResetAll( void )
{GUCEF_TRACE;

    // the shipped chords are free of conflicts among themselves: all of them go back together
    for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
    {
        m_actions[ i ].key = m_actions[ i ].defaultKey;
        m_actions[ i ].modifiers = m_actions[ i ].defaultModifiers;
    }
    ShowActions();
    SetHasChanges( true );
    NotifyObservers( PageChangedEvent );
    ShowStatus( "Every key is back on the one that came with the program. Apply keeps them." );
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::GetTitle( void ) const
{GUCEF_TRACE;

    return PageTitle;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::BuildLayout( CORE::CDataNode& layout )
{GUCEF_TRACE;

    CORE::CDataNode* page = CFormLayout::AddWidgetNode( layout, "Panel", "InputSettings", "0,0 0,0", "1,0 1,0" );

    if ( m_profileMode )
    {
        // the device whose controls the list shows, as one control of four parts; the one shown has the Primary style
        for ( UInt32 d=0; d<4; ++d )
        {
            CORE::CDataNode* device = CFormLayout::AddWidgetNode( *page, "Button", DeviceButtons[ d ], "0," + CORE::Int32ToString( 24 + (Int32) d * 146 ) + " 0,12", "0,142 0,40" );
            CFormLayout::SetWidgetNodeProperty( *device, EWidgetProperty_Text, DeviceTexts[ d ] );
            CFormLayout::SetWidgetNodeProperty( *device, EWidgetProperty_Tooltip, CString( "The controls of the " ) + CString( DeviceTexts[ d ] ).Lowercase() );
        }

        // a field that keeps the rows whose action has what is typed in it
        CORE::CDataNode* filterLabel = CFormLayout::AddWidgetNode( *page, "Label", "FilterLabel", "1,-404 0,18", "0,64 0,28" );
        CFormLayout::SetWidgetNodeProperty( *filterLabel, EWidgetProperty_Text, "Find" );
        CORE::CDataNode* filter = CFormLayout::AddWidgetNode( *page, "Editbox", "Filter", "1,-336 0,12", "0,312 0,40" );
        CFormLayout::SetWidgetNodeProperty( *filter, EWidgetProperty_Tooltip, "Shows the actions whose name has what you type" );
        MarkNotASetting( "Filter" );

        // the headers of the columns, over the rows in the group boxes (their frame and padding: 10 pixels, the scroll bar: 16)
        CORE::CDataNode* header = CFormLayout::AddWidgetNode( *page, "Panel", "ColumnHeaders", "0,34 0,62", "1,-84 0,28" );
        static const char* const headerNames[ 3 ] = { "HeaderAction", "HeaderMain", "HeaderAlternate" };
        static const char* const headerTexts[ 3 ] = { "Action", "Main", "Alternate" };
        const Float32 headerLeft[ 3 ] = { 0.0f, NameColumnWidth, NameColumnWidth + ChipColumnWidth };
        for ( UInt32 h=0; h<3; ++h )
        {
            CORE::CDataNode* column = CFormLayout::AddWidgetNode( *header, "Label", headerNames[ h ], 0 == h ? CString( "0,8 0,0" ) : ColumnPosition( headerLeft[ h ], 0 ), "0.2,0 0,28" );
            CFormLayout::SetWidgetNodeProperty( *column, EWidgetProperty_Text, headerTexts[ h ] );
            CFormLayout::SetWidgetNodeProperty( *column, EWidgetProperty_StyleClass, "Dim" );
        }

        // the rows, a group box per context; they are made from the binding model (BuildRowWidgets())
        CORE::CDataNode* bindings = CFormLayout::AddWidgetNode( *page, "ScrollPanel", "Bindings", "0,24 0,94", "1,-48 1,-206" );
        CFormLayout::SetWidgetNodeProperty( *bindings, EWidgetProperty_ScrollBarWidth, "16" );
        CFormLayout::SetWidgetNodeProperty( *bindings, EWidgetProperty_BottomPadding, "8" );
        CORE::CDataNode* groups = CFormLayout::AddWidgetNode( *bindings, "VBox", "BindingGroups", "0,0 0,0", "1,0 0,0" );
        CFormLayout::SetWidgetNodeProperty( *groups, EWidgetProperty_AutoHeight, "true" );
        CFormLayout::SetWidgetNodeProperty( *groups, EWidgetProperty_Spacing, "12" );
        CORE::CDataNode* emptyNote = CFormLayout::AddWidgetNode( *page, "Label", "EmptyNote", "0,32 0,110", "1,-64 0,64" );
        CFormLayout::SetWidgetNodeProperty( *emptyNote, EWidgetProperty_WordWrap, "true" );
        CFormLayout::SetWidgetNodeProperty( *emptyNote, EWidgetProperty_Visible, "false" );

        // under the list: what happens, as wide as the page; narrower while the answers to a conflict are on its right
        CORE::CDataNode* profileStatus = CFormLayout::AddWidgetNode( *page, "Label", "Status", "0,24 1,-104", StatusSizeAlone );
        CFormLayout::SetWidgetNodeProperty( *profileStatus, EWidgetProperty_WordWrap, "true" );
        static const char* const conflictNames[ 3 ] = { "Swap", "Replace", "CancelConflict" };
        static const char* const conflictTexts[ 3 ] = { "Swap", "Use it here", "Cancel" };
        static const char* const conflictTips[ 3 ] = { "The other action gets the control this one had",
                                                       "This action gets the control, the other action is left without it",
                                                       "Nothing changes" };
        for ( UInt32 c=0; c<3; ++c )
        {
            CORE::CDataNode* answer = CFormLayout::AddWidgetNode( *page, "Button", conflictNames[ c ], "1," + CORE::Int32ToString( -428 + (Int32) c * 136 ) + " 1,-100", "0,128 0,40" );
            CFormLayout::SetWidgetNodeProperty( *answer, EWidgetProperty_Text, conflictTexts[ c ] );
            CFormLayout::SetWidgetNodeProperty( *answer, EWidgetProperty_Tooltip, conflictTips[ c ] );
            CFormLayout::SetWidgetNodeProperty( *answer, EWidgetProperty_Visible, "false" );
            if ( 0 == c )
                CFormLayout::SetWidgetNodeProperty( *answer, EWidgetProperty_StyleClass, "Primary" );
        }

        // the resets on the left; in the advanced view the device and the files of the profile
        CORE::CDataNode* resetAll = CFormLayout::AddWidgetNode( *page, "Button", "ResetAll", "0,24 1,-52", "0,230 0,44" );
        CFormLayout::SetWidgetNodeProperty( *resetAll, EWidgetProperty_Text, "Reset all to defaults" );
        CFormLayout::SetWidgetNodeProperty( *resetAll, EWidgetProperty_Tooltip, "Every action of every device gets the controls it came with" );
        CORE::CDataNode* resetDevice = CFormLayout::AddWidgetNode( *page, "Button", "ResetDevice", "0,262 1,-52", "0,190 0,44" );
        CFormLayout::SetWidgetNodeProperty( *resetDevice, EWidgetProperty_Text, "Reset this device" );
        CFormLayout::SetWidgetNodeProperty( *resetDevice, EWidgetProperty_Tooltip, "The actions get the controls they came with on the device that is shown" );
        MarkAdvanced( "ResetDevice" );
        static const char* const fileNames[ 3 ] = { "SaveProfile", "LoadProfile", "ImportMap" };
        static const char* const fileTexts[ 3 ] = { "Save profile", "Load profile", "Import key map" };
        static const char* const fileTips[ 3 ] = { "Writes the controls to the file of the profile", "Reads the controls from the file of the profile again",
                                                   "Adds the actions of a key map file of an earlier version" };
        for ( UInt32 f=0; f<3; ++f )
        {
            CORE::CDataNode* file = CFormLayout::AddWidgetNode( *page, "Button", fileNames[ f ], "1," + CORE::Int32ToString( -516 + (Int32) f * 164 ) + " 1,-52", "0,156 0,44" );
            CFormLayout::SetWidgetNodeProperty( *file, EWidgetProperty_Text, fileTexts[ f ] );
            CFormLayout::SetWidgetNodeProperty( *file, EWidgetProperty_Tooltip, fileTips[ f ] );
            MarkAdvanced( fileNames[ f ] );
        }
        return;
    }

    CORE::CDataNode* hint = CFormLayout::AddWidgetNode( *page, "Label", "Hint", "0,24 0,10", "1,-48 0,48" );
    CFormLayout::SetWidgetNodeProperty( *hint, EWidgetProperty_Text, "Select an action, press Change and then the key it gets" );
    CFormLayout::AddWidgetNode( *page, "Listbox", "Actions", "0,24 0,64", "1,-48 1,-188" );
    CORE::CDataNode* change = CFormLayout::AddWidgetNode( *page, "Button", "Change", "0,24 1,-116", "0.22,-12 0,48" );
    CFormLayout::SetWidgetNodeProperty( *change, EWidgetProperty_Text, "Change" );
    CORE::CDataNode* reset = CFormLayout::AddWidgetNode( *page, "Button", "Reset", "0.22,24 1,-116", "0.22,-12 0,48" );
    CFormLayout::SetWidgetNodeProperty( *reset, EWidgetProperty_Text, "Reset" );
    CORE::CDataNode* resetAll = CFormLayout::AddWidgetNode( *page, "Button", "ResetAll", "0.44,24 1,-116", "0.26,-12 0,48" );
    CFormLayout::SetWidgetNodeProperty( *resetAll, EWidgetProperty_Text, "Reset all" );
    CORE::CDataNode* status = CFormLayout::AddWidgetNode( *page, "Label", "Status", "0,24 1,-60", "1,-48 0,52" );
    CFormLayout::SetWidgetNodeProperty( *status, EWidgetProperty_WordWrap, "true" );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CSettingsPageForm::OnPostLayoutLoad();

    CWidget* widget = GetWidget( "Change" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CInputSettingsForm::OnChangeActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    widget = GetWidget( "Reset" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CInputSettingsForm::OnResetActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    widget = GetWidget( "ResetAll" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CInputSettingsForm::OnResetAllActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    CWidget* root = GetRootWidget();
    if ( GUCEF_NULL != root )
    {
        TEventCallback callback( this, &CInputSettingsForm::OnRootKeyDown );
        SubscribeTo( root, CWidget::KeyDownEvent, callback );
    }
    if ( m_profileMode )
    {
        SubscribeButton( "ChangeSecondary", &CInputSettingsForm::OnChangeSecondaryActivated );
        SubscribeButton( "Clear", &CInputSettingsForm::OnClearActivated );
        SubscribeButton( "ResetContext", &CInputSettingsForm::OnResetContextActivated );
        SubscribeButton( "ResetDevice", &CInputSettingsForm::OnResetDeviceActivated );
        SubscribeButton( "DeviceKeyboard", &CInputSettingsForm::OnDeviceActivated );
        SubscribeButton( "DeviceMouse", &CInputSettingsForm::OnDeviceActivated );
        SubscribeButton( "DeviceGamepad", &CInputSettingsForm::OnDeviceActivated );
        SubscribeButton( "DeviceTouch", &CInputSettingsForm::OnDeviceActivated );
        SubscribeButton( "Swap", &CInputSettingsForm::OnSwapActivated );
        SubscribeButton( "Replace", &CInputSettingsForm::OnReplaceActivated );
        SubscribeButton( "CancelConflict", &CInputSettingsForm::OnCancelConflictActivated );
        SubscribeButton( "SaveProfile", &CInputSettingsForm::OnSaveProfileActivated );
        SubscribeButton( "LoadProfile", &CInputSettingsForm::OnLoadProfileActivated );
        SubscribeButton( "ImportMap", &CInputSettingsForm::OnImportMapActivated );
        RefreshProfilePage();
        return;
    }
    ShowActions();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::ReadSettings( void )
{GUCEF_TRACE;

    if ( m_profileMode )
    {
        m_model.Revert();
        if ( GUCEF_NULL != GetRootWidget() )
            RefreshProfilePage();
        SetHasChanges( false );
        return;
    }
    m_rebindingActionId.Clear();
    m_rebindingGroupId.Clear();
    for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
    {
        TAction& action = m_actions[ i ];
        INPUT::KeyCode key = INPUT::KEYCODE_UNASSIGNED;
        UInt32 modifiers = 0;
        CKeyboardShortcutMap* shortcuts = GetMapOfGroup( action.groupId );
        if ( GUCEF_NULL != shortcuts && shortcuts->GetChord( action.actionId, key, modifiers ) )
        {
            action.key = key;
            action.modifiers = modifiers;
        }
        else
        {
            action.key = action.defaultKey;
            action.modifiers = action.defaultModifiers;
        }
    }
    if ( GUCEF_NULL != GetRootWidget() )
    {
        ShowActions();
        ShowStatus( CString::Empty );
    }
    SetHasChanges( false );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::ApplySettings( void )
{GUCEF_TRACE;

    if ( m_profileMode )
    {
        if ( !m_model.Apply() )
            return false;
        SetHasChanges( false );
        NotifyObservers( SettingsAppliedEvent );
        return true;
    }
    if ( GUCEF_NULL == m_shortcuts && m_groups.empty() )
        return false;
    // unbound first, then bound: actions may have taken each other's chords; every group in its own map
    for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
    {
        CKeyboardShortcutMap* shortcuts = GetMapOfGroup( m_actions[ i ].groupId );
        if ( GUCEF_NULL != shortcuts )
            shortcuts->Unbind( m_actions[ i ].actionId );
    }
    for ( UInt32 i=0; i<(UInt32) m_actions.size(); ++i )
    {
        CKeyboardShortcutMap* shortcuts = GetMapOfGroup( m_actions[ i ].groupId );
        if ( GUCEF_NULL != shortcuts && INPUT::KEYCODE_UNASSIGNED != m_actions[ i ].key )
            shortcuts->Bind( m_actions[ i ].actionId, m_actions[ i ].key, m_actions[ i ].modifiers );
    }
    SetHasChanges( false );
    NotifyObservers( SettingsAppliedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnChangeActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    BeginRebind();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnResetActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_profileMode )
    {
        const Int32 row = GetSelectedActionIndex();
        if ( row >= 0 )
            m_model.ResetRow( (UInt32) row );
        return;
    }
    m_rebindingActionId.Clear();
    const Int32 index = GetSelectedActionIndex();
    if ( index >= 0 )
        ResetGroupAction( m_actions[ (UInt32) index ].groupId, m_actions[ (UInt32) index ].actionId );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnResetAllActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_profileMode )
    {
        m_model.ResetAll();
        return;
    }
    m_rebindingActionId.Clear();
    ResetAll();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SubscribeButton( const char* widgetName, void (CInputSettingsForm::*handler)( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* ) )
{GUCEF_TRACE;

    CWidget* widget = GetWidget( widgetName );
    if ( GUCEF_NULL == widget )
        return;
    TEventCallback callback( this, handler );
    SubscribeTo( widget, CWidget::ActivatedEvent, callback );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::BeginProfileCapture( UInt32 slot )
{GUCEF_TRACE;

    const Int32 row = GetSelectedActionIndex();
    if ( row >= 0 )
        BeginRowCapture( (UInt32) row, slot );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::BeginRowCapture( UInt32 row, UInt32 slot )
{GUCEF_TRACE;

    if ( !m_profileMode || row >= m_model.GetRowCount() )
        return false;
    m_selectedRow = (Int32) row;
    if ( !m_model.BeginCapture( row, slot ) )
        return false;

    // the keys that follow come through this page: the chip holds the focus
    CWidget* chip = GUCEF_NULL;
    for ( UInt32 r=0; r<(UInt32) m_rowKeys.size() && GUCEF_NULL == chip; ++r )
        if ( m_rowKeys[ r ] == m_model.GetRow( row ).GetContextName() + "/" + m_model.GetRow( row ).GetMappableName() )
            chip = m_rowChips[ r * CActionBindingRow::SlotCount + ( slot < CActionBindingRow::SlotCount ? slot : 0 ) ];
    if ( GUCEF_NULL == chip )
        chip = GetWidget( 0 == slot ? "Change" : "ChangeSecondary" );
    if ( GUCEF_NULL != chip && !chip->HasFocus() )
        chip->SetFocus();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetContextTitle( const CString& contextName, const CString& title )
{GUCEF_TRACE;

    m_model.SetContextTitle( contextName, title );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetContextAdvanced( const CString& contextName, bool advanced )
{GUCEF_TRACE;

    if ( advanced )
        m_advancedContexts.insert( contextName );
    else
        m_advancedContexts.erase( contextName );
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::IsContextAdvanced( const CString& contextName ) const
{GUCEF_TRACE;

    return m_advancedContexts.find( contextName ) != m_advancedContexts.end();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetFilterText( const CString& text )
{GUCEF_TRACE;

    const CString filter = text.Trim( true ).Trim( false );
    if ( filter == m_filterText )
        return;
    m_filterText = filter;
    if ( GetWidgetProperty( "Filter", EWidgetProperty_Text ) != text )
    {
        CReadingSettingsScope readingSettings( *this );
        SetWidgetProperty( "Filter", EWidgetProperty_Text, text );
    }
    ShowRowVisibility();
}

/*-------------------------------------------------------------------------*/

const CString&
CInputSettingsForm::GetFilterText( void ) const
{GUCEF_TRACE;

    return m_filterText;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::IsRowAdvanced( UInt32 row ) const
{GUCEF_TRACE;

    if ( row >= m_model.GetRowCount() )
        return false;
    const CActionBindingRow& bindingRow = m_model.GetRow( row );
    if ( IsContextAdvanced( bindingRow.GetContextName() ) )
        return true;
    const INPUT::CInputActionDefinition* action = m_model.GetPendingProfile().GetDefaults().FindAction( bindingRow.GetActionName() );
    if ( GUCEF_NULL != action && INPUT::INPUTVALUETYPE_BOOL != action->valueType )
        return true;

    // an action without any control on the device class is one to add a control to, not one to look up
    for ( UInt32 slot=0; slot<CActionBindingRow::SlotCount; ++slot )
        if ( bindingRow.GetControl( slot ).IsValid() )
            return false;
    return !bindingRow.IsChanged() && GetFixedControlText( row ).IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::SetFixedControlText( const CString& actionName, const CString& deviceClass, const CString& text )
{GUCEF_TRACE;

    const CString key = deviceClass + "/" + actionName;
    if ( text.IsNULLOrEmpty() )
        m_fixedControlTexts.erase( key );
    else
        m_fixedControlTexts[ key ] = text;
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::GetFixedControlText( UInt32 row ) const
{GUCEF_TRACE;

    if ( row >= m_model.GetRowCount() )
        return CString::Empty;
    GUCEF::map< CString, CString >::const_iterator i = m_fixedControlTexts.find( m_model.GetDeviceClass() + "/" + m_model.GetRow( row ).GetActionName() );
    return i == m_fixedControlTexts.end() ? CString::Empty : (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CInputSettingsForm::IsRowShown( UInt32 row ) const
{GUCEF_TRACE;

    if ( row >= m_model.GetRowCount() )
        return false;
    if ( !IsAdvancedShown() && IsRowAdvanced( row ) )
        return false;
    if ( m_filterText.IsNULLOrEmpty() )
        return true;
    const CActionBindingRow& bindingRow = m_model.GetRow( row );
    const CString name = bindingRow.GetDisplayName().IsNULLOrEmpty() ? bindingRow.GetMappableName() : bindingRow.GetDisplayName();
    return name.Lowercase().HasSubstr( m_filterText.Lowercase() ) >= 0;
}

/*-------------------------------------------------------------------------*/

CString
CInputSettingsForm::GetSlotText( UInt32 row, UInt32 slot ) const
{GUCEF_TRACE;

    if ( row >= m_model.GetRowCount() || slot >= CActionBindingRow::SlotCount )
        return CString::Empty;
    if ( m_model.IsCapturing() && m_model.GetCaptureRow() == row && m_model.GetCaptureSlot() == slot )
    {
        const CString& deviceClass = m_model.GetDeviceClass();
        if ( deviceClass == "keyboard" )
            return "Press a key...";
        if ( deviceClass == "gamepad" )
            return "Press a button...";
        if ( deviceClass == "mouse" )
            return "Click a button...";
        return "Touch...";
    }
    const CActionBindingRow& bindingRow = m_model.GetRow( row );
    const CString text = CActionProfileBindingModel::DescribeControlForPlayer( bindingRow.GetControl( slot ) );
    if ( text.IsNULLOrEmpty() )
    {
        // next to a control the application handles itself an empty slot adds a control to that one
        if ( GetFixedControlText( row ).IsNULLOrEmpty() )
            return "+ Add";
        return m_model.GetDeviceClass() == "keyboard" ? "+ Add another key" : "+ Add another button";
    }
    return bindingRow.GetChordText( slot ).IsNULLOrEmpty() ? text : bindingRow.GetChordText( slot ) + "+" + text;
}

/*-------------------------------------------------------------------------*/

CWidget*
CInputSettingsForm::AddRowWidget( const CString& type, const CString& name, CWidget* parent, const CString& position, const CString& size )
{GUCEF_TRACE;

    CGUIContext* context = GUCEF_NULL != parent ? parent->GetContext() : GUCEF_NULL;
    if ( GUCEF_NULL == context )
        return GUCEF_NULL;
    CWidget* widget = context->CreateWidget( type, name, parent );
    if ( GUCEF_NULL == widget )
        return GUCEF_NULL;
    widget->SetProperty( EWidgetProperty_Position, position );
    widget->SetProperty( EWidgetProperty_Size, size );
    return widget;
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::DestroyRowWidgets( void )
{GUCEF_TRACE;

    CWidget* groups = GetWidget( "BindingGroups" );
    CGUIContext* context = GUCEF_NULL != groups ? groups->GetContext() : GUCEF_NULL;
    for ( UInt32 i=0; i<(UInt32) m_groupBoxes.size(); ++i )
    {
        UnsubscribeFrom( m_groupResets[ i ] );
        if ( GUCEF_NULL != context )
            context->DestroyWidget( m_groupBoxes[ i ] );
    }
    m_rowKeys.clear();
    m_rowPanels.clear();
    m_rowChips.clear();
    m_rowResets.clear();
    m_rowFixed.clear();
    m_groupBoxes.clear();
    m_groupResets.clear();
    m_groupContexts.clear();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::BuildRowWidgets( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_rowPanels.size(); ++i )
    {
        for ( UInt32 c=0; c<CActionBindingRow::SlotCount; ++c )
            UnsubscribeFrom( m_rowChips[ i * CActionBindingRow::SlotCount + c ] );
        UnsubscribeFrom( m_rowResets[ i ] );
    }
    DestroyRowWidgets();
    CWidget* groups = GetWidget( "BindingGroups" );
    if ( GUCEF_NULL == groups )
        return;

    // the widgets are made while the page reads them: their values are no changes of the person
    CReadingSettingsScope readingSettings( *this );
    CWidget* group = GUCEF_NULL;
    CString lastContext;
    for ( UInt32 r=0; r<m_model.GetRowCount(); ++r )
    {
        const CActionBindingRow& bindingRow = m_model.GetRow( r );
        const CString index = CORE::UInt32ToString( r );
        if ( GUCEF_NULL == group || bindingRow.GetContextName() != lastContext )
        {
            // a group box per context with its title, in the advanced view with a reset of its actions under them
            AddGroupTools( group, lastContext );
            lastContext = bindingRow.GetContextName();
            group = AddRowWidget( "GroupBox", "Group_" + lastContext, groups, "0,0 0,0", "1,0 0,0" );
            if ( GUCEF_NULL == group )
                return;
            group->SetProperty( EWidgetProperty_Caption, m_model.GetContextTitle( lastContext ) );
            group->SetProperty( EWidgetProperty_Spacing, "2" );
            m_groupBoxes.push_back( group );
            m_groupContexts.push_back( lastContext );
        }

        CWidget* row = AddRowWidget( "Panel", "Row" + index, group, "0,0 0,0", "1,0 0," + CORE::Int32ToString( RowHeight ) );
        CWidget* name = AddRowWidget( "Label", "RowName" + index, row, "0,8 0,6", ColumnSize( NameColumnWidth, 28 ) );
        if ( GUCEF_NULL != name )
            name->SetProperty( EWidgetProperty_Text, bindingRow.GetDisplayName().IsNULLOrEmpty() ? bindingRow.GetMappableName() : bindingRow.GetDisplayName() );
        // the control the application handles itself: a locked chip in the first column, which nothing changes
        CWidget* fixed = AddRowWidget( "Button", "RowFixed" + index, row, ColumnPosition( NameColumnWidth, 2 ), ColumnSize( ChipColumnWidth, 36 ) );
        if ( GUCEF_NULL != fixed )
        {
            fixed->SetProperty( EWidgetProperty_StyleClass, "ChipFixed" );
            fixed->SetProperty( EWidgetProperty_Tooltip, FixedControlTooltip );
            fixed->SetProperty( EWidgetProperty_Focusable, "false" );
            fixed->SetEnabled( false );
            fixed->SetVisibility( false );
        }
        m_rowFixed.push_back( fixed );
        m_rowKeys.push_back( bindingRow.GetContextName() + "/" + bindingRow.GetMappableName() );
        m_rowPanels.push_back( row );
        for ( UInt32 slot=0; slot<CActionBindingRow::SlotCount; ++slot )
        {
            CWidget* chip = AddRowWidget( "Button", "RowSlot" + index + "_" + CORE::UInt32ToString( slot ), row,
                                          ColumnPosition( NameColumnWidth + (Float32) slot * ChipColumnWidth, 2 ), ColumnSize( ChipColumnWidth, 36 ) );
            if ( GUCEF_NULL != chip )
            {
                TEventCallback callback( this, &CInputSettingsForm::OnChipActivated );
                SubscribeTo( chip, CWidget::ActivatedEvent, callback );
            }
            m_rowChips.push_back( chip );
        }
        CWidget* reset = AddRowWidget( "Button", "RowReset" + index, row,
                                       ColumnPosition( NameColumnWidth + 2.0f * ChipColumnWidth, 2 ), ColumnSize( 1.0f - NameColumnWidth - 2.0f * ChipColumnWidth, 36 ) );
        if ( GUCEF_NULL != reset )
        {
            reset->SetProperty( EWidgetProperty_Text, "Reset" );
            reset->SetProperty( EWidgetProperty_Tooltip, "The controls this action came with" );
            TEventCallback callback( this, &CInputSettingsForm::OnRowResetActivated );
            SubscribeTo( reset, CWidget::ActivatedEvent, callback );
        }
        m_rowResets.push_back( reset );
    }
    AddGroupTools( group, lastContext );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::AddGroupTools( CWidget* group, const CString& contextName )
{GUCEF_TRACE;

    if ( GUCEF_NULL == group )
        return;
    CWidget* tools = AddRowWidget( "Panel", "GroupTools_" + contextName, group, "0,0 0,0", "1,0 0,44" );
    CWidget* groupReset = AddRowWidget( "Button", "GroupReset_" + contextName, tools,
                                        ColumnPosition( NameColumnWidth + ChipColumnWidth, 6 ), ColumnSize( 1.0f - NameColumnWidth - ChipColumnWidth, 36 ) );
    if ( GUCEF_NULL != groupReset )
    {
        groupReset->SetProperty( EWidgetProperty_Text, "Reset this group" );
        groupReset->SetProperty( EWidgetProperty_Tooltip, "The actions of " + m_model.GetContextTitle( contextName ) + " get the controls they came with" );
        TEventCallback callback( this, &CInputSettingsForm::OnGroupResetActivated );
        SubscribeTo( groupReset, CWidget::ActivatedEvent, callback );
    }
    m_groupResets.push_back( groupReset );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::ShowRows( void )
{GUCEF_TRACE;

    // the widgets are made again when the rows are other rows (another device, an imported map), else their texts change
    bool sameRows = m_rowKeys.size() == (size_t) m_model.GetRowCount();
    for ( UInt32 r=0; r<m_model.GetRowCount() && sameRows; ++r )
        sameRows = m_rowKeys[ r ] == m_model.GetRow( r ).GetContextName() + "/" + m_model.GetRow( r ).GetMappableName();
    if ( !sameRows )
        BuildRowWidgets();

    CReadingSettingsScope readingSettings( *this );
    for ( UInt32 r=0; r<(UInt32) m_rowPanels.size(); ++r )
    {
        const CActionBindingRow& bindingRow = m_model.GetRow( r );

        // a row with a control the application handles itself shows that control locked in the first column and one slot
        // in the second: the slot that holds a control, else the first, which adds a control to the fixed one
        const CString fixedText = GetFixedControlText( r );
        const bool hasFixed = !fixedText.IsNULLOrEmpty();
        const UInt32 extraSlot = ( !bindingRow.GetControl( 0 ).IsValid() && bindingRow.GetControl( 1 ).IsValid() ) ? 1 : 0;
        CWidget* fixed = m_rowFixed[ r ];
        if ( GUCEF_NULL != fixed )
        {
            fixed->SetProperty( EWidgetProperty_Text, fixedText );
            fixed->SetVisibility( hasFixed );
        }
        for ( UInt32 slot=0; slot<CActionBindingRow::SlotCount; ++slot )
        {
            CWidget* chip = m_rowChips[ r * CActionBindingRow::SlotCount + slot ];
            if ( GUCEF_NULL == chip )
                continue;
            const bool capturingHere = m_model.IsCapturing() && m_model.GetCaptureRow() == r && m_model.GetCaptureSlot() == slot;
            const bool capturingRow = m_model.IsCapturing() && m_model.GetCaptureRow() == r;
            const bool shownSlot = !hasFixed || ( capturingRow ? capturingHere : slot == extraSlot );
            chip->SetVisibility( shownSlot );
            const UInt32 column = hasFixed ? 1 : slot;
            chip->SetProperty( EWidgetProperty_Position, ColumnPosition( NameColumnWidth + (Float32) column * ChipColumnWidth, 2 ) );
            const bool capturing = m_model.IsCapturing() && m_model.GetCaptureRow() == r && m_model.GetCaptureSlot() == slot;
            const bool bound = bindingRow.GetControl( slot ).IsValid();
            CString text = GetSlotText( r, slot );
            if ( !bindingRow.GetConflictText( slot ).IsNULLOrEmpty() && !capturing )
                text = "! " + text;
            chip->SetProperty( EWidgetProperty_Text, text );
            chip->SetProperty( EWidgetProperty_StyleClass, capturing ? "Primary" : ( bound ? "Chip" : "ChipEmpty" ) );
            chip->SetProperty( EWidgetProperty_Tooltip, !bindingRow.GetConflictText( slot ).IsNULLOrEmpty() ? bindingRow.GetConflictText( slot ) :
                                                        ( bindingRow.IsRemappable() ? CString( "Click to change, then press the new control" ) : CString( "This control cannot be changed" ) ) );
            chip->SetEnabled( bindingRow.IsRemappable() );
        }
        CWidget* reset = m_rowResets[ r ];
        if ( GUCEF_NULL != reset )
            reset->SetVisibility( bindingRow.IsChanged() );
    }
    ShowRowVisibility();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::ShowRowVisibility( void )
{GUCEF_TRACE;

    CReadingSettingsScope readingSettings( *this );
    bool anyRowShown = false;
    for ( UInt32 g=0; g<(UInt32) m_groupBoxes.size(); ++g )
    {
        bool anyShown = false;
        for ( UInt32 r=0; r<(UInt32) m_rowPanels.size(); ++r )
        {
            if ( m_model.GetRow( r ).GetContextName() != m_groupContexts[ g ] )
                continue;
            const bool shown = IsRowShown( r );
            if ( GUCEF_NULL != m_rowPanels[ r ] )
                m_rowPanels[ r ]->SetVisibility( shown );
            anyShown = anyShown || shown;
        }
        anyRowShown = anyRowShown || anyShown;
        if ( GUCEF_NULL != m_groupBoxes[ g ] )
            m_groupBoxes[ g ]->SetVisibility( anyShown );
        CWidget* tools = GUCEF_NULL != m_groupResets[ g ] ? m_groupResets[ g ]->GetParentWidget() : GUCEF_NULL;
        if ( GUCEF_NULL != tools )
            tools->SetVisibility( IsAdvancedShown() );
    }

    // a list without rows says why: the filter, or a device class without controls in the basic view
    CString note;
    if ( !anyRowShown )
    {
        const CString device = m_model.GetDeviceClass() == "touch" ? CString( "touch screen" ) : m_model.GetDeviceClass();
        if ( !m_filterText.IsNULLOrEmpty() )
            note = "No action has \"" + m_filterText + "\" in its name.";
        else
        if ( !IsAdvancedShown() )
            note = "Nothing is set for the " + device + ". Tick \"Show advanced settings\" to give actions a control of the " + device + ".";
        else
            note = "The " + device + " has no actions to set.";
    }
    SetWidgetProperty( "EmptyNote", EWidgetProperty_Text, note );
    SetWidgetProperty( "EmptyNote", EWidgetProperty_Visible, anyRowShown ? "false" : "true" );
    SetWidgetProperty( "ColumnHeaders", EWidgetProperty_Visible, anyRowShown ? "true" : "false" );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::ShowDeviceSelection( void )
{GUCEF_TRACE;

    CReadingSettingsScope readingSettings( *this );
    for ( UInt32 d=0; d<4; ++d )
        SetWidgetProperty( DeviceButtons[ d ], EWidgetProperty_StyleClass, CActionProfileBindingModel::GetDeviceClassName( d ) == m_model.GetDeviceClass() ? "Primary" : "" );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnAdvancedShownChanged( void )
{GUCEF_TRACE;

    CSettingsPageForm::OnAdvancedShownChanged();
    if ( m_profileMode )
        ShowRowVisibility();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnValueChanged( CWidget& widget )
{GUCEF_TRACE;

    if ( m_profileMode && widget.GetName() == "Filter" && !IsReadingSettings() )
        SetFilterText( widget.GetProperty( EWidgetProperty_Text ) );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnChipActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_rowChips.size(); ++i )
    {
        if ( GUCEF_NULL == m_rowChips[ i ] || notifier != static_cast< CORE::CNotifier* >( m_rowChips[ i ] ) )
            continue;
        const UInt32 row = i / CActionBindingRow::SlotCount;
        const UInt32 slot = i % CActionBindingRow::SlotCount;

        // a second click on the chip that waits stops the wait
        if ( m_model.IsCapturing() && m_model.GetCaptureRow() == row && m_model.GetCaptureSlot() == slot )
        {
            m_model.CancelCapture();
            return;
        }
        BeginRowCapture( row, slot );
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnRowResetActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 r=0; r<(UInt32) m_rowResets.size(); ++r )
    {
        if ( GUCEF_NULL != m_rowResets[ r ] && notifier == static_cast< CORE::CNotifier* >( m_rowResets[ r ] ) )
        {
            m_selectedRow = (Int32) r;
            m_model.ResetRow( r );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnGroupResetActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 g=0; g<(UInt32) m_groupResets.size(); ++g )
    {
        if ( GUCEF_NULL != m_groupResets[ g ] && notifier == static_cast< CORE::CNotifier* >( m_groupResets[ g ] ) )
        {
            m_model.ResetContext( m_groupContexts[ g ] );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnChangeSecondaryActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    BeginProfileCapture( 1 );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnClearActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const Int32 row = GetSelectedActionIndex();
    if ( row >= 0 )
        m_model.Clear( (UInt32) row, 0 );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnResetContextActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const Int32 row = GetSelectedActionIndex();
    if ( row >= 0 )
        m_model.ResetContext( m_model.GetRow( (UInt32) row ).GetContextName() );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnResetDeviceActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_model.ResetDeviceClass();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnDeviceActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 d=0; d<4; ++d )
        if ( notifier == GetWidget( DeviceButtons[ d ] ) )
            m_model.SetDeviceClass( CActionProfileBindingModel::GetDeviceClassName( d ) );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnSwapActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_model.ResolveConflict( BINDINGCONFLICT_SWAP );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnReplaceActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_model.ResolveConflict( BINDINGCONFLICT_REPLACE );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnCancelConflictActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_model.ResolveConflict( BINDINGCONFLICT_CANCEL );
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnSaveProfileActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    SaveProfile();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnLoadProfileActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    LoadProfile();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnImportMapActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ImportMap();
}

/*-------------------------------------------------------------------------*/

void
CInputSettingsForm::OnRootKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CKeyEventData* key = CORE::CICloneable::CloneableAs< CKeyEventData >( eventData );
    if ( m_profileMode )
    {
        // the keyboard tab takes a key of its own as the control; the other tabs wait for their devices
        INPUT::CInputControlPath control;
        if ( GUCEF_NULL == key || key->handled || EVENTPHASE_BUBBLE == key->phase || !m_model.IsCapturing() )
            return;
        if ( m_model.GetDeviceClass() != "keyboard" && INPUT::KEYCODE_ESCAPE == key->keyCode )
        {
            // Escape cancels a wait for another device too, it does not close the form
            key->handled = true;
            m_model.CancelCapture();
            return;
        }
        if ( m_model.GetDeviceClass() != "keyboard" || !INPUT::CInputControlPath::FromKeyCode( key->keyCode, control ) )
            return;
        key->handled = true;
        m_model.CaptureControl( control );
        return;
    }
    if ( GUCEF_NULL == key || key->handled || EVENTPHASE_BUBBLE == key->phase || m_rebindingActionId.IsNULLOrEmpty() )
        return;

    // the keys that are only a modifier wait for the key they go with
    switch ( key->keyCode )
    {
        case INPUT::KEYCODE_LSHIFT: case INPUT::KEYCODE_RSHIFT: case INPUT::KEYCODE_LCONTROL: case INPUT::KEYCODE_RCONTROL:
        case INPUT::KEYCODE_LMENU: case INPUT::KEYCODE_RMENU: case INPUT::KEYCODE_LWIN: case INPUT::KEYCODE_RWIN: case INPUT::KEYCODE_CAPITAL:
            return;
        default:
            break;
    }
    key->handled = true;
    const CString actionId = m_rebindingActionId;
    const CString groupId = m_rebindingGroupId;
    const UInt32 modifiers = CKeyboardShortcutMap::NormalizeModifiers( key->modifiers );
    m_rebindingActionId.Clear();
    m_rebindingGroupId.Clear();
    if ( INPUT::KEYCODE_ESCAPE == key->keyCode && 0 == modifiers )
    {
        ShowStatus( "The key was not changed." );
        return;
    }
    RebindGroupAction( groupId, actionId, key->keyCode, modifiers );
}

/*-------------------------------------------------------------------------*/

const CString&
CInputSettingsForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CInputSettingsForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
