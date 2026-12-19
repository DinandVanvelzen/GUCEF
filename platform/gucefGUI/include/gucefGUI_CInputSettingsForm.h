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

#ifndef GUCEF_GUI_CINPUTSETTINGSFORM_H
#define GUCEF_GUI_CINPUTSETTINGSFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#include "gucefGUI_CKeyboardShortcutMap.h"
#define GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H
#endif /* GUCEF_GUI_CKEYBOARDSHORTCUTMAP_H ? */

#ifndef GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H
#include "gucefGUI_CActionProfileBindingModel.h"
#define GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H
#endif /* GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H ? */

#ifndef GUCEF_GUI_CSETTINGSPAGEFORM_H
#include "gucefGUI_CSettingsPageForm.h"
#define GUCEF_GUI_CSETTINGSPAGEFORM_H
#endif /* GUCEF_GUI_CSETTINGSPAGEFORM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The input settings: a prebaked page that shows the key chords of an application (a CKeyboardShortcutMap) and lets the person
 *  rebind them. The application declares its actions with AddAction() before the form that holds the page is built: the id of
 *  the action as the map has it, the text the list shows and the chord of the action as the application ships it.
 *
 *  Rebinding: the person selects an action and presses Change, then the chord (a key with the modifiers that are held) that
 *  the action gets; Escape alone cancels. A chord that another action has is refused, with the name of that action in the Status
 *  line, so no chord is ever taken from an action silently. Reset puts the shipped chord back on the action that is selected and
 *  Reset all on every action; they too are refused when the chord is taken by another action that has been rebound.
 *  Apply binds the chords in the map of the application and notifies SettingsAppliedEvent, for the application to keep them.
 *
 *  Groups: an application with scopes of keys (the modes of a window, each with its own map) declares a group per scope with
 *  AddGroup() and its actions with AddGroupAction(). The actions of AddAction() are the global group, bound in the map of
 *  SetShortcutMap(). A chord is unique within a group and against the global group; two groups other than the global one may
 *  bind the same chord to different actions without a conflict. While there are groups the list shows a line with the title of
 *  each group above its actions (the global ones first, under "Global"); Apply binds every group in its own map.
 *
 *  Widgets (by name): Actions (the list, a line per action: its text and its chord), Change, Reset, ResetAll, Status.
 *
 *  Action profile mode (SetActionProfile()): the page shows the actions of a binding set of gucefINPUT with their controls on
 *  one device class, as a CActionProfileBindingModel keeps them. At the top a selector of the device class (the buttons
 *  DeviceKeyboard, DeviceMouse, DeviceGamepad and DeviceTouch, the one shown in the Primary style) and a field to find actions
 *  (Filter), then the headers of the columns and a list that scrolls (Bindings): a group box per context with its title
 *  (SetContextTitle()), a row per action with its name and a button per slot that shows the control ("chip", style class
 *  Chip; an empty slot "+ Add" in style class ChipEmpty). A click on a chip waits for the control of the person (keys through the page, other controls through the bridge of
 *  SetCaptureSource()); Escape cancels, Backspace clears. A row that differs from the shipped one has a Reset button. A control
 *  that another action has is offered as Swap, Replace or CancelConflict next to the Status line. ResetAll puts every control
 *  back. A control the application handles itself for an action (SetFixedControlText()) is a locked chip (style class
 *  ChipFixed, disabled) in the first column; the second column then holds one slot that adds a control to it.
 *  The basic view shows the actions that have a control on the device class (set, shipped or fixed); the advanced view adds the
 *  actions without one, the actions of axes (sticks), the contexts of SetContextAdvanced(), a Reset per group, ResetDevice and
 *  the files: SaveProfile, LoadProfile and ImportMap work on the files that SetProfilePath() and SetImportPath() name. When the
 *  view shows no row, EmptyNote says why. The profile gets the changes with Apply, like every page.
 *  Widgets of a row (by row index of the binding model at the time the rows were made): Row<i>, RowName<i>, RowFixed<i>,
 *  RowSlot<i>_<slot>, RowReset<i>; of a group: Group_<context>, GroupReset_<context>.
 */
class GUCEF_GUI_PUBLIC_CPP CInputSettingsForm : public CSettingsPageForm
{
    public:

    static const CString PageTitle;     /**< "Input" */

    CInputSettingsForm( void );

    virtual ~CInputSettingsForm();

    /** The map whose chords the page shows and rebinds; not owned, it has to be there as long as the page */
    void SetShortcutMap( CKeyboardShortcutMap* shortcuts );

    CKeyboardShortcutMap* GetShortcutMap( void ) const;

    /** Declares an action of the application, before the page is built; false for an id that is empty or declared already */
    bool AddAction( const CString& actionId, const CString& title, INPUT::KeyCode defaultKey, UInt32 defaultModifiers );

    /** Declares a group of actions with the map they are bound in (not owned); false for an id that is empty or declared already */
    bool AddGroup( const CString& groupId, const CString& title, CKeyboardShortcutMap* shortcuts );

    /** The groups declared with AddGroup() (the global group not counted) */
    UInt32 GetGroupCount( void ) const;

    /** Declares an action of a group; false for a group that is not declared, or an id that is empty or in the group already */
    bool AddGroupAction( const CString& groupId, const CString& actionId, const CString& title, INPUT::KeyCode defaultKey, UInt32 defaultModifiers );

    /** As GetPendingChord(), SelectAction(), Rebind() and ResetAction(), for an action of a group (an empty group id: the global group) */
    bool GetPendingGroupChord( const CString& groupId, const CString& actionId, INPUT::KeyCode& key, UInt32& modifiers ) const;

    bool SelectGroupAction( const CString& groupId, const CString& actionId );

    bool RebindGroupAction( const CString& groupId, const CString& actionId, INPUT::KeyCode key, UInt32 modifiers );

    bool ResetGroupAction( const CString& groupId, const CString& actionId );

    /** The lines of the list as it shows them, the titles of the groups included */
    CString::StringVector GetListLines( void ) const;

    UInt32 GetActionCount( void ) const;

    /** The line of the list for the action at the index, for tests: "title  chord" */
    CString GetActionLine( UInt32 index ) const;

    /** The chord of the action as the page has it now, not yet applied; false for an action that is not declared */
    bool GetPendingChord( const CString& actionId, INPUT::KeyCode& key, UInt32& modifiers ) const;

    /** Selects the action in the list */
    bool SelectAction( const CString& actionId );

    /** Starts the rebinding of the selected action: the next chord is its chord. False without a selection */
    bool BeginRebind( void );

    bool IsRebinding( void ) const;

    /**
     *  Gives the chord to the action; false (and the reason in the Status line, the chord that was there stays) when another
     *  action has the chord or the action is not declared
     */
    bool Rebind( const CString& actionId, INPUT::KeyCode key, UInt32 modifiers );

    /** The shipped chord back on the action, or on every action; false when another action has it */
    bool ResetAction( const CString& actionId );
    bool ResetAll( void );

    /** What the Status line says */
    CString GetStatusText( void );

    /*
     *  Action profile mode
     */

    /** Shows the actions of the binding set with the changes of the profile (not owned, it gets them on Apply); before the page is built */
    void SetActionProfile( const INPUT::CInputBindingSet& defaults, INPUT::CInputPlayerProfile* profile );

    bool IsActionProfileMode( void ) const;

    CActionProfileBindingModel& GetBindingModel( void );

    /** The bridge that tells the controls used while a capture waits (the pad); not owned */
    void SetCaptureSource( INPUT::CInputControllerBridge* bridge );

    /** The file the SaveProfile and LoadProfile buttons use, and the file of ImportMap, with the context the imported actions go into */
    void SetProfilePath( const CString& path );
    void SetImportPath( const CString& path, const CString& contextName );

    bool SaveProfile( void );
    bool LoadProfile( void );
    bool ImportMap( void );

    /** The time of a frame, for the timeout of a capture */
    void UpdateCapture( Float64 deltaSeconds );

    /** Shows the device class of the rows */
    bool SelectDeviceClass( const CString& deviceClass );

    /** The line of the list for a row of the binding model */
    CString GetRowLine( UInt32 row ) const;

    /** The title of a context in the list and in the texts of the page; before the page is built */
    void SetContextTitle( const CString& contextName, const CString& title );

    /** A context whose actions the advanced view shows only; before the page is built */
    void SetContextAdvanced( const CString& contextName, bool advanced );

    bool IsContextAdvanced( const CString& contextName ) const;

    /**
     *  The controls the application handles itself for the action on the device class, as the person reads them ("Up arrow"):
     *  they work whatever the profile binds. Empty text removes them
     */
    void SetFixedControlText( const CString& actionName, const CString& deviceClass, const CString& text );

    /** The fixed controls of the action of the row on the device class shown, empty for none */
    CString GetFixedControlText( UInt32 row ) const;

    /** Shows the rows whose action name has the text (any case); empty shows every row */
    void SetFilterText( const CString& text );

    const CString& GetFilterText( void ) const;

    /** Whether the row of the binding model is in the list as the view and the filter have it */
    bool IsRowShown( UInt32 row ) const;

    /** Whether only the advanced view shows the row: an action of axes, of an advanced context, or without a control on the device class */
    bool IsRowAdvanced( UInt32 row ) const;

    /** What the chip of a slot of a row says: the control, what to press while it waits for one, else "+ Add" ("+ Add another
     *  key" or "+ Add another button" next to a fixed control) */
    CString GetSlotText( UInt32 row, UInt32 slot ) const;

    /** As a click on the chip: waits for the control of the slot of the row; false for a row that cannot be changed */
    bool BeginRowCapture( UInt32 row, UInt32 slot );

    virtual CString GetTitle( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReadSettings( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ApplySettings( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void BuildLayout( CORE::CDataNode& layout ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnAdvancedShownChanged( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnValueChanged( CWidget& widget ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CInputSettingsForm > TEventCallback;

    struct SAction
    {
        CString groupId;            /**< empty: the global group */
        CString actionId;
        CString title;
        INPUT::KeyCode defaultKey;
        UInt32 defaultModifiers;
        INPUT::KeyCode key;
        UInt32 modifiers;
    };
    typedef struct SAction TAction;
    typedef GUCEF::vector< TAction > TActionVector;

    struct SGroup
    {
        CString groupId;
        CString title;
        CKeyboardShortcutMap* shortcuts;
    };
    typedef struct SGroup TGroup;
    typedef GUCEF::vector< TGroup > TGroupVector;

    void OnChangeActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnResetActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnResetAllActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRootKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChangeSecondaryActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnClearActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnResetContextActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnResetDeviceActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnDeviceActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSwapActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnReplaceActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCancelConflictActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSaveProfileActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLoadProfileActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnImportMapActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnModelChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChipActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRowResetActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnGroupResetActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void BeginProfileCapture( UInt32 slot );
    void RefreshProfilePage( void );
    void BuildRowWidgets( void );
    void AddGroupTools( CWidget* group, const CString& contextName );
    void DestroyRowWidgets( void );
    void ShowRows( void );
    void ShowRowVisibility( void );
    void ShowDeviceSelection( void );
    CWidget* AddRowWidget( const CString& type, const CString& name, CWidget* parent, const CString& position, const CString& size );
    void SubscribeButton( const char* widgetName, void (CInputSettingsForm::*handler)( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* ) );

    TAction* FindAction( const CString& actionId );
    const TAction* FindAction( const CString& actionId ) const;
    TAction* FindGroupAction( const CString& groupId, const CString& actionId );
    const TAction* FindGroupAction( const CString& groupId, const CString& actionId ) const;
    const TGroup* FindGroup( const CString& groupId ) const;
    CKeyboardShortcutMap* GetMapOfGroup( const CString& groupId ) const;
    CString FindOwner( const CString& exceptActionId, INPUT::KeyCode key, UInt32 modifiers ) const;
    CString FindOwner( const TAction& except, INPUT::KeyCode key, UInt32 modifiers ) const;
    Int32 GetSelectedActionIndex( void );
    void BuildLines( CString::StringVector& lines, GUCEF::vector< Int32 >& lineActions ) const;
    CString GetSelectedActionId( void );
    CString MakeLine( const TAction& action ) const;
    void ShowActions( void );
    void ShowStatus( const CString& text );

    CInputSettingsForm( const CInputSettingsForm& src );
    CInputSettingsForm& operator=( const CInputSettingsForm& src );

    private:

    CKeyboardShortcutMap* m_shortcuts;
    TActionVector m_actions;
    CString m_rebindingActionId;
    CString m_status;
    TGroupVector m_groups;
    CString m_rebindingGroupId;
    GUCEF::vector< Int32 > m_lineActions;   /**< per line of the list: the index of its action, -1 for the title of a group */
    CActionProfileBindingModel m_model;
    bool m_profileMode;
    CString m_profilePath;
    CString m_importPath;
    CString m_importContext;
    CString m_filterText;
    CString::StringSet m_advancedContexts;
    GUCEF::map< CString, CString > m_fixedControlTexts;
    CString::StringVector m_rowKeys;          /**< per row of the widgets: context and mappable name of the binding model row */
    GUCEF::vector< CWidget* > m_rowPanels;    /**< per row of the widgets */
    GUCEF::vector< CWidget* > m_rowChips;     /**< per row of the widgets the chip of every slot */
    GUCEF::vector< CWidget* > m_rowResets;    /**< per row of the widgets */
    GUCEF::vector< CWidget* > m_rowFixed;     /**< per row of the widgets */
    GUCEF::vector< CWidget* > m_groupBoxes;   /**< per context that has rows */
    GUCEF::vector< CWidget* > m_groupResets;  /**< per context that has rows */
    CString::StringVector m_groupContexts;    /**< per group box: the context */
    Int32 m_selectedRow;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CINPUTSETTINGSFORM_H ? */
