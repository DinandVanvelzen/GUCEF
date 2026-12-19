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
                lines.push_back( "[" + row.GetContextName() + "]" );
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
    ShowActions();
    ShowStatus( m_model.GetStatusText() );
    const bool conflict = m_model.IsConflictPending();
    SetWidgetProperty( "Swap", EWidgetProperty_Visible, conflict ? "true" : "false" );
    SetWidgetProperty( "Replace", EWidgetProperty_Visible, conflict ? "true" : "false" );
    SetWidgetProperty( "CancelConflict", EWidgetProperty_Visible, conflict ? "true" : "false" );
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
        CORE::CDataNode* profileHint = CFormLayout::AddWidgetNode( *page, "Label", "Hint", "0,24 0,10", "1,-48 0,48" );
        CFormLayout::SetWidgetNodeProperty( *profileHint, EWidgetProperty_Text, "Choose a device, select an action, press Change and then the control it gets" );
        static const char* const deviceButtons[ 4 ] = { "DeviceKeyboard", "DeviceMouse", "DeviceGamepad", "DeviceTouch" };
        static const char* const deviceTexts[ 4 ] = { "Keyboard", "Mouse", "Gamepad", "Touch" };
        static const char* const columns[ 4 ] = { "0,24", "0.25,24", "0.5,24", "0.75,24" };
        for ( UInt32 d=0; d<4; ++d )
        {
            CString position = columns[ d ];
            position += " 0,64";
            CORE::CDataNode* device = CFormLayout::AddWidgetNode( *page, "Button", deviceButtons[ d ], position, "0.25,-12 0,48" );
            CFormLayout::SetWidgetNodeProperty( *device, EWidgetProperty_Text, deviceTexts[ d ] );
        }
        CFormLayout::AddWidgetNode( *page, "Listbox", "Actions", "0,24 0,120", "1,-48 1,-428" );

        // the rows of buttons from the bottom: the conflict answers, the resets, the changes, the files
        static const char* const buttonNames[ 13 ] = { "SaveProfile", "LoadProfile", "ImportMap", "Change", "ChangeSecondary", "Clear", "Reset",
                                                       "ResetContext", "ResetDevice", "ResetAll", "Swap", "Replace", "CancelConflict" };
        static const char* const buttonTexts[ 13 ] = { "Save profile", "Load profile", "Import", "Change", "Change 2nd", "Clear", "Reset",
                                                       "Reset group", "Reset device", "Reset all", "Swap", "Replace", "Cancel" };
        static const char* const buttonPositions[ 13 ] = { "0,24 1,-288", "0.25,24 1,-288", "0.5,24 1,-288",
                                                           "0,24 1,-232", "0.25,24 1,-232", "0.5,24 1,-232", "0.75,24 1,-232",
                                                           "0,24 1,-176", "0.25,24 1,-176", "0.5,24 1,-176",
                                                           "0,24 1,-120", "0.25,24 1,-120", "0.5,24 1,-120" };
        for ( UInt32 b=0; b<13; ++b )
        {
            CORE::CDataNode* button = CFormLayout::AddWidgetNode( *page, "Button", buttonNames[ b ], buttonPositions[ b ], "0.25,-12 0,48" );
            CFormLayout::SetWidgetNodeProperty( *button, EWidgetProperty_Text, buttonTexts[ b ] );
            if ( b >= 10 )
                CFormLayout::SetWidgetNodeProperty( *button, EWidgetProperty_Visible, "false" );
        }
        CORE::CDataNode* profileStatus = CFormLayout::AddWidgetNode( *page, "Label", "Status", "0,24 1,-60", "1,-48 0,52" );
        CFormLayout::SetWidgetNodeProperty( *profileStatus, EWidgetProperty_WordWrap, "true" );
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
    if ( row < 0 )
        return;
    m_model.BeginCapture( (UInt32) row, slot );
    // the keys that follow come through this page: its root holds the focus
    CWidget* change = GetWidget( 0 == slot ? "Change" : "ChangeSecondary" );
    if ( GUCEF_NULL != change && !change->HasFocus() )
        change->SetFocus();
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

    static const char* const deviceButtons[ 4 ] = { "DeviceKeyboard", "DeviceMouse", "DeviceGamepad", "DeviceTouch" };
    for ( UInt32 d=0; d<4; ++d )
        if ( notifier == GetWidget( deviceButtons[ d ] ) )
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
        if ( GUCEF_NULL == key || key->handled || EVENTPHASE_BUBBLE == key->phase || !m_model.IsCapturing() ||
             m_model.GetDeviceClass() != "keyboard" || !INPUT::CInputControlPath::FromKeyCode( key->keyCode, control ) )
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
