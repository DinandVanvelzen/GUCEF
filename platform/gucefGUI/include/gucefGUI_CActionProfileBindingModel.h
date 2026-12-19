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

#ifndef GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H
#define GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_INPUT_CINPUTPLAYERPROFILE_H
#include "gucefINPUT_CInputPlayerProfile.h"
#define GUCEF_INPUT_CINPUTPLAYERPROFILE_H
#endif /* GUCEF_INPUT_CINPUTPLAYERPROFILE_H ? */

#ifndef GUCEF_INPUT_CIINPUTCONTROLLISTENER_H
#include "gucefINPUT_CIInputControlListener.h"
#define GUCEF_INPUT_CIINPUTCONTROLLISTENER_H
#endif /* GUCEF_INPUT_CIINPUTCONTROLLISTENER_H ? */

#ifndef GUCEF_GUI_CACTIONBINDINGROW_H
#include "gucefGUI_CActionBindingRow.h"
#define GUCEF_GUI_CACTIONBINDINGROW_H
#endif /* GUCEF_GUI_CACTIONBINDINGROW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT { class CInputControllerBridge; }
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What came of a change of a binding */
enum EBindingResult
{
    BINDINGRESULT_APPLIED   = 0 ,   /**< the binding is changed (not yet applied to the profile of the player) */
    BINDINGRESULT_UNCHANGED     ,   /**< the slot had that control already */
    BINDINGRESULT_CONFLICT      ,   /**< another action has the control: ResolveConflict() decides */
    BINDINGRESULT_REFUSED           /**< not allowed: GetStatusText() says why */
};
typedef enum EBindingResult TBindingResult;

/** The answers to a conflict */
enum EBindingConflictResolution
{
    BINDINGCONFLICT_SWAP    = 0 ,   /**< the other action gets the control this slot had */
    BINDINGCONFLICT_REPLACE     ,   /**< the other action is left without the control */
    BINDINGCONFLICT_CANCEL          /**< nothing changes */
};
typedef enum EBindingConflictResolution TBindingConflictResolution;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The bindings of one player as the input page shows and edits them: the actions of the binding set per context with the
 *  controls of their slots on one device class, over a binding set (the defaults) and a CInputPlayerProfile (the changes
 *  of the player). Changes are made on a copy of the profile; Apply() gives them to the profile, Revert() takes them back.
 *
 *  Rebinding: Rebind() sets the control of a slot, and answers BINDINGRESULT_CONFLICT when another action in a context that
 *  is active at the same time has the control (CInputBindingConflict): the person decides with ResolveConflict() to swap,
 *  replace or cancel. The actions that keep the interface reachable (RequiredActions) cannot be left without a control on
 *  the keyboard or the pad. A control that the system owns (the guide button) cannot be bound.
 *
 *  Capture: BeginCapture() waits for the person to use a control of the device class; the model is the listener of a
 *  CInputControllerBridge (SetCaptureSource()) or is told by CaptureControl(). The capture ends with the first control of
 *  the class that can be bound, Escape on the keyboard (cancel), Backspace (clears), Cancel, or after 8 seconds (Update()).
 *
 *  Files: profiles are loaded and saved through CInputPlayerProfile (the codec of the extension), files of the earlier
 *  CInputActionMap are imported as a context of their own.
 *
 *  ChangedEvent is raised after every change of the rows, the capture state or the status text.
 */
class GUCEF_GUI_PUBLIC_CPP CActionProfileBindingModel : public CORE::CNotifier ,
                                                        public INPUT::CIInputControlListener
{
    public:

    static const CORE::CEvent ChangedEvent;

    static const Float32 CaptureTimeoutSeconds;     /**< 8 */

    static void RegisterEvents( void );

    typedef CString::StringVector TStringVector;

    CActionProfileBindingModel( void );

    virtual ~CActionProfileBindingModel();

    /** The defaults and the profile whose changes are edited; the profile is not owned and is given the changes by Apply() */
    void SetActionProfile( const INPUT::CInputBindingSet& defaults, INPUT::CInputPlayerProfile* profile );

    /** The device classes of the tabs: keyboard, mouse, gamepad, touch */
    static UInt32 GetDeviceClassCount( void );
    static const CString& GetDeviceClassName( UInt32 index );

    /** The class of device whose controls the rows show; keyboard at first */
    bool SetDeviceClass( const CString& deviceClass );
    const CString& GetDeviceClass( void ) const;

    UInt32 GetRowCount( void ) const;
    const CActionBindingRow& GetRow( UInt32 index ) const;
    bool FindRow( const CString& contextName, const CString& mappableName, UInt32& index ) const;

    /** The line of the page for a row: the name, then the controls of the slots */
    CString GetRowText( UInt32 index ) const;

    /** The text of a control: a key as the shortcut texts show it, a pad control by its name, "none" for no control */
    static CString DescribeControl( const INPUT::CInputControlPath& control );

    /**
     *  The text of a control for a person: a key as the shortcut texts show it, a pad control in words ("Bottom button (A)",
     *  "Left stick up", "D-pad left"), empty for no control
     */
    static CString DescribeControlForPlayer( const INPUT::CInputControlPath& control );

    /** The name of a context for a person ("Menus and navigation"); the texts of the model use it. Empty: the name of the context */
    void SetContextTitle( const CString& contextName, const CString& title );

    /** The title of SetContextTitle(), else the name of the context with a capital */
    CString GetContextTitle( const CString& contextName ) const;

    TBindingResult Rebind( UInt32 rowIndex, UInt32 slot, const INPUT::CInputControlPath& control );
    TBindingResult Clear( UInt32 rowIndex, UInt32 slot );

    bool IsConflictPending( void ) const;
    CString GetPendingConflictText( void ) const;

    /** Answers the conflict that Rebind() reported; false when there is none or the answer is not allowed */
    bool ResolveConflict( TBindingConflictResolution resolution );

    /** Actions that cannot be left unbound on the keyboard and the pad; the interface actions until changed */
    void SetRequiredActions( const TStringVector& actionNames );
    bool IsRequiredAction( const CString& actionName ) const;

    /** Control paths of the system that cannot be bound, the guide button */
    bool IsSystemControl( const INPUT::CInputControlPath& control ) const;

    /*
     *  Capture
     */

    /** The bridge that tells the controls the person uses while a capture runs; not owned */
    void SetCaptureSource( INPUT::CInputControllerBridge* bridge );

    bool BeginCapture( UInt32 rowIndex, UInt32 slot );
    void CancelCapture( void );
    bool IsCapturing( void ) const;

    /** The row and the slot a capture waits for; meaningful while IsCapturing() */
    UInt32 GetCaptureRow( void ) const;
    UInt32 GetCaptureSlot( void ) const;

    void Update( Float64 deltaSeconds );

    /** A control was used; the capture takes it when it fits the class, whatever tells it */
    void CaptureControl( const INPUT::CInputControlPath& control );

    virtual void OnInputControlUsed( const INPUT::CInputControlPath& control ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Resets
     */

    void ResetRow( UInt32 rowIndex );
    void ResetContext( const CString& contextName );
    void ResetDeviceClass( void );
    void ResetAll( void );

    /*
     *  Profile and files
     */

    bool HasChanges( void ) const;

    /** Gives the changes to the profile */
    bool Apply( void );

    /** Takes the profile again, the changes are gone */
    void Revert( void );

    /** The profile with the changes, for a test area that tries them before they are applied */
    const INPUT::CInputPlayerProfile& GetPendingProfile( void ) const;

    bool SaveProfile( const CString& path );
    bool LoadProfile( const CString& path, TStringVector& errors );

    /** Adds the entries of a CInputActionMap file as a context with that name, and its actions */
    bool ImportActionMap( const CString& path, const CString& contextName, TStringVector& errors );

    /** The conflicts of the profile with the changes */
    UInt32 GetConflictCount( void ) const;

    const CString& GetStatusText( void ) const;

    private:

    CActionProfileBindingModel( const CActionProfileBindingModel& src );
    CActionProfileBindingModel& operator=( const CActionProfileBindingModel& src );

    typedef GUCEF::vector< CActionBindingRow > TRowVector;

    void RebuildRows( void );
    void Changed( void );
    void SetStatus( const CString& text );
    void EndCapture( void );
    bool FindOtherRow( const INPUT::CInputBindingConflict& conflict, UInt32& rowIndex, UInt32& slot ) const;
    CString TitleOf( const CString& contextName, const CString& actionName ) const;
    INPUT::CInputControlPath FitToAction( const CActionBindingRow& row, const INPUT::CInputControlPath& control ) const;
    bool Commit( const INPUT::CInputPlayerProfile& trial, const CString& status, bool alwaysChanged = false );

    private:

    INPUT::CInputPlayerProfile m_pending;
    INPUT::CInputPlayerProfile* m_profile;
    INPUT::CInputControllerBridge* m_captureSource;
    TRowVector m_rows;
    TStringVector m_requiredActions;
    CString m_deviceClass;
    CString m_status;
    UInt32 m_conflictCount;
    bool m_changed;
    bool m_alwaysChanged;
    bool m_capturing;
    UInt32 m_captureRow;
    UInt32 m_captureSlot;
    Float64 m_captureElapsed;
    bool m_conflictPending;
    UInt32 m_conflictRow;
    UInt32 m_conflictSlot;
    UInt32 m_conflictOtherRow;
    UInt32 m_conflictOtherSlot;
    INPUT::CInputControlPath m_conflictControl;
    CString m_conflictText;
    GUCEF::map< CString, CString > m_contextTitles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CACTIONPROFILEBINDINGMODEL_H ? */
