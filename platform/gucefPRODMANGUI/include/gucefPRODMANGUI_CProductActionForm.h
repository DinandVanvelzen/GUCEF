/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H
#define GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMANGUI_CACCENTCOLOUR_H
#include "gucefPRODMANGUI_CAccentColour.h"
#define GUCEF_PRODMANGUI_CACCENTCOLOUR_H
#endif /* GUCEF_PRODMANGUI_CACCENTCOLOUR_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTACTIONVIEW_H
#include "gucefPRODMANGUI_CProductActionView.h"
#define GUCEF_PRODMANGUI_CPRODUCTACTIONVIEW_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTACTIONVIEW_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTACTIONEVENTDATA_H
#include "gucefPRODMANGUI_CProductActionEventData.h"
#define GUCEF_PRODMANGUI_CPRODUCTACTIONEVENTDATA_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTACTIONEVENTDATA_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#include "gucefPRODMANGUI_CProductManagerActionSink.h"
#define GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The primary button of one product: its label and what it does follow the status of the product (CProductActionView
 *  has the rules): Install, Update, Play, Pause, Resume, Retry, Repair, Buy, and the states that offer no action
 *  (Launching, Playing, Applying, Locked, ...) as a disabled button that says why in its tooltip. While a transfer runs the
 *  progress bar is part of the button, along its lower edge.
 *
 *  The form takes the status from a CProductManager (SetProductManager() and SetProductId(): it follows
 *  ProductStatusChangedEvent for its product and the launch events, and does not poll) or from the application
 *  (SetStatus()). A press, Enter or Accept on the focused button, or Invoke(), does two things: it notifies
 *  ActionInvokedEvent with the product and the action for the shell around the form, and hands the action to the action
 *  sink (CIProductActionSink): the one set with SetActionSink(), else a CProductManagerActionSink over the manager of the
 *  form. A sink that refuses makes ActionFailedEvent with the reason. After a Play that the sink accepted the button says
 *  Launching until the product is seen running, the launch events say otherwise, or the launch timeout passes.
 *
 *  The accent colour (SetAccentColour(), the accent of the content pack of the product) is the fill of the button and the
 *  colour of the bar, with a text colour chosen for a contrast of at least 4.5 to 1 (CAccentColour); without an accent
 *  the theme decides. Keyboard focus is shown by a ring around the button that does not depend on the theme or the
 *  accent. The font is the one of the theme, so the text size follows it; the strip of the progress bar follows the line
 *  height of the font. The texts come from the table of the module (CProductTexts), an application can put its own word
 *  for an action with SetTextOverride() (the update banner says "Update now").
 *
 *  The form builds its layout in code and fills the placeholder it is given (Build( placeholder )) or is a widget of its own
 *  (Build()). The sink and the manager are not owned and have to outlive the form or be taken away.
 *  The form is for the thread of the GUI.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CProductActionForm : public GUI::CFormEx
{
    public:

    static const CORE::CString ClassTypeName;

    static const CORE::CEvent ActionInvokedEvent;       /**< CProductActionEventData: the player used the button; the sink is called after this */
    static const CORE::CEvent ActionFailedEvent;        /**< CProductActionEventData with the reason: the sink refused the action */

    static void RegisterEvents( void );

    /** How long Launching is shown before the form gives up waiting for the product to run, in milliseconds */
    static const UInt32 DefaultLaunchTimeoutMs = 30000;

    CProductActionForm( void );

    explicit CProductActionForm( GUI::CIGUIContext* context );

    virtual ~CProductActionForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form as a widget of its own in the context; false when it has no context */
    bool Build( void );

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    // ---- what the form shows ------------------------------------------------------------------------------------

    /** Follows the product of the manager (not owned, NULL for none); the status is read at once */
    void SetProductManager( PRODMAN::CProductManager* manager );

    PRODMAN::CProductManager* GetProductManager( void ) const;

    /** The product of the manager the form shows; with a manager the status is read at once */
    void SetProductId( const CORE::CString& productId );

    const CORE::CString& GetProductId( void ) const;

    /** Shows a status that the application has (also the product of the form: its id is taken over) */
    void SetStatus( const PRODMAN::CProductStatus& status );

    /** Shows no product: the button is hidden */
    void ClearStatus( void );

    const PRODMAN::CProductStatus& GetStatus( void ) const;

    /** What the button shows and does now */
    const CProductActionView& GetView( void ) const;

    // ---- the action -----------------------------------------------------------------------------------------------

    /** Where the actions go; NULL (the default) is the sink over the manager of the form. Not owned */
    void SetActionSink( CIProductActionSink* sink );

    CIProductActionSink* GetActionSink( void ) const;

    /**
     *  What a press of the button does: the event, then the sink. False when the button has no action now or the sink
     *  refused; a form without a sink and without a manager only notifies the event
     */
    bool Invoke( void );

    /** Whether Play was accepted and the product has not been seen running yet */
    bool IsLaunching( void ) const;

    /** Says that the product is being launched (an application that launches it itself), or that it is not */
    void SetLaunching( bool launching );

    void SetLaunchTimeoutMs( UInt32 timeoutMs );

    UInt32 GetLaunchTimeoutMs( void ) const;

    /** Lets time pass for the launch timeout; the form calls it with the frame time of its context itself */
    void Update( UInt32 deltaInMs );

    // ---- looks ----------------------------------------------------------------------------------------------------

    void SetAccentColour( const CAccentColour& accent );

    /** The accent as text ("#3366CC"); empty clears it. False for text that is not a colour */
    bool SetAccentColourText( const CORE::CString& text );

    const CAccentColour& GetAccentColour( void ) const;

    /** The word of the button for an action instead of the standard one; empty text takes the override away */
    void SetTextOverride( PRODMAN::CProductStatus::TProductAction action, const CORE::CString& text );

    /** Hides the button while it has no action (for a strip that has no room for a disabled button) */
    void SetHideWhenDisabled( bool hide );

    bool GetHideWhenDisabled( void ) const;

    // ---- what is shown, for the shell and the tests ---------------------------------------------------------------

    GUI::CWidget* GetButton( void );

    GUI::CWidget* GetProgressBar( void );

    /** The text of the button */
    CORE::CString GetButtonText( void );

    bool IsButtonEnabled( void );

    bool IsButtonVisible( void );

    bool IsProgressVisible( void );

    /** The value of the progress bar, 0 to 100 */
    Float32 GetProgressValue( void );

    CORE::CString GetButtonTooltip( void );

    /** Whether the ring that marks the keyboard focus is shown */
    bool IsFocusRingShown( void );

    /** How often the widgets were brought in line with a changed view */
    UInt32 GetApplyCount( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The destruction of the manager: the form lets go of it */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CProductActionForm > TEventCallback;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonInteraction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductStatusChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductListChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductLaunched( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductLaunchFailed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void SubscribeToTexts( void );

    void BuildLayout( CORE::CDataNode& layout, bool asRoot );
    void Initialize( void );
    void PullStatus( void );
    void Refresh( bool force );
    void ApplyView( void );
    void ApplyColours( void );
    void UpdateMetrics( void );
    CIProductActionSink* GetEffectiveSink( void );

    CProductActionForm( const CProductActionForm& src );                /**< not implemented */
    CProductActionForm& operator=( const CProductActionForm& src );     /**< not implemented */

    PRODMAN::CProductManager* m_manager;
    CIProductActionSink* m_sink;
    CProductManagerActionSink m_managerSink;
    CORE::CString m_productId;
    PRODMAN::CProductStatus m_status;
    bool m_hasStatus;
    CProductActionView m_view;
    bool m_viewApplied;
    CAccentColour m_accent;
    CORE::CString m_overrides[ 8 ];
    bool m_hideWhenDisabled;
    bool m_launching;
    UInt32 m_launchingMs;
    UInt32 m_launchTimeoutMs;
    bool m_hovered;
    bool m_pressed;
    bool m_focused;
    bool m_frameSubscribed;
    Int32 m_fontLineHeight;
    UInt32 m_applyCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H ? */
