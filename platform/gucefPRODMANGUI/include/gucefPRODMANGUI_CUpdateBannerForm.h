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

#ifndef GUCEF_PRODMANGUI_CUPDATEBANNERFORM_H
#define GUCEF_PRODMANGUI_CUPDATEBANNERFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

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

#ifndef GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H
#include "gucefPRODMANGUI_CProductActionForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTACTIONFORM_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#include "gucefPRODMANGUI_CProductStatusBarForm.h"
#define GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H ? */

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
 *  A one line strip for the update of ONE product, normally the program that shows it (the self update of an application that
 *  is not a launcher): it is the compact composition of a CProductActionForm and a CProductStatusBarForm with the buttons that
 *  are specific to a banner. What it shows follows the status of the product:
 *
 *  | banner       | when                                              | the strip                                                   |
 *  | Available    | an update is known and not started               | the version, Update now, Later, What's new                  |
 *  | Downloading  | the update is queued, transfers, verifies, applies, or is paused | the sentence, the bar, the rate and the time left, Pause (Resume) |
 *  | Ready        | the update is fetched and waits for a restart    | the text and Restart now                                    |
 *  | Failed       | the update failed                                | the reason and Retry                                        |
 *  | Hidden       | nothing of the above                             | nothing                                                     |
 *
 *  Ready is known in two ways, as the status of the product does not tell a staged update from an available one: the version of
 *  the running program (SetRunningVersion()) differs from the installed version of the product, which is the case once the
 *  update has been applied under a program that still runs the old one, or the application says so (SetUpdateStaged()), or the
 *  banner saw the download of the newer release end.
 *
 *  Later hides the Available banner for a time (SetLaterDurationMs(), four hours by default) measured on a clock the application
 *  can give (SetClock(): the system monotonic clock by default, a fake one for tests); it shows again when the time has passed,
 *  when a newer release than the one hidden comes, or when the update starts by another way. What's new and Restart now do
 *  nothing themselves: they notify WhatsNewRequestedEvent and RestartRequestedEvent for the application to decide (open the
 *  release notes, ask the player, close the program). The buttons of the actions (Update now, Pause, Resume, Retry) are those
 *  of the action form and notify ActionInvokedEvent, ActionFailedEvent and call the action sink as the action form does.
 *
 *  The banner follows a CProductManager (SetProductManager() and SetProductId()) or is given the status (SetStatus()); the forms
 *  inside it follow the same. The texts come from the table of the module. The banner is for the thread of the GUI.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CUpdateBannerForm : public GUI::CFormEx
{
    public:

    static const CORE::CString ClassTypeName;

    static const CORE::CEvent WhatsNewRequestedEvent;   /**< TCloneableString: the product id; the player wants to know what is new */
    static const CORE::CEvent RestartRequestedEvent;    /**< TCloneableString: the product id; the player wants to restart to finish the update */
    static const CORE::CEvent LaterChosenEvent;         /**< TCloneableString: the product id; the player hid the banner for a while */
    static const CORE::CEvent ActionInvokedEvent;       /**< CProductActionEventData: the button of an action was used (as the action form says it) */
    static const CORE::CEvent ActionFailedEvent;        /**< CProductActionEventData: the action sink refused the action */
    static const CORE::CEvent BannerChangedEvent;       /**< no data: what the banner shows changed (state, shown or hidden) */

    static void RegisterEvents( void );

    enum EBannerState
    {
        BANNER_HIDDEN = 0   ,
        BANNER_AVAILABLE    ,
        BANNER_DOWNLOADING  ,
        BANNER_READY        ,
        BANNER_FAILED
    };
    typedef enum EBannerState TBannerState;

    static const UInt64 DefaultLaterDurationMs = 14400000;  /**< four hours */

    CUpdateBannerForm( void );

    explicit CUpdateBannerForm( GUI::CIGUIContext* context );

    virtual ~CUpdateBannerForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form as a widget of its own in the context; false when it has no context */
    bool Build( void );

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    // ---- the product ----------------------------------------------------------------------------------------------

    void SetProductManager( PRODMAN::CProductManager* manager );

    PRODMAN::CProductManager* GetProductManager( void ) const;

    void SetProductId( const CORE::CString& productId );

    const CORE::CString& GetProductId( void ) const;

    void SetStatus( const PRODMAN::CProductStatus& status );

    void ClearStatus( void );

    const PRODMAN::CProductStatus& GetStatus( void ) const;

    /** The version the program runs: an installed version that differs means the update is applied and waits for a restart */
    void SetRunningVersion( const CORE::CString& version );

    const CORE::CString& GetRunningVersion( void ) const;

    /** The application knows that the update is fetched and staged (it waits for the program to stop) */
    void SetUpdateStaged( bool staged );

    bool IsUpdateStaged( void ) const;

    /** Where the actions of the buttons go, see CProductActionForm; NULL for the sink over the manager */
    void SetActionSink( CIProductActionSink* sink );

    CIProductActionSink* GetActionSink( void ) const;

    void SetAccentColour( const CAccentColour& accent );

    bool SetAccentColourText( const CORE::CString& text );

    // ---- the banner -----------------------------------------------------------------------------------------------

    /** What the banner is for the status, without the effect of Later */
    TBannerState GetBannerState( void ) const;

    /** Whether the banner is shown: it has a state other than hidden and is not hidden by Later */
    bool IsBannerShown( void ) const;

    /** The banner for a status, without widgets */
    static TBannerState ComputeBannerState( const PRODMAN::CProductStatus& status, const CORE::CString& runningVersion, bool staged );

    /** The line of the banner: the version that is available, the update is ready, the update failed */
    const CORE::CString& GetMessageText( void ) const;

    // ---- the buttons ----------------------------------------------------------------------------------------------

    /** What Later does: hides the Available banner for the time; false in another state */
    bool Later( void );

    /** What What's new does: notifies WhatsNewRequestedEvent; false when no product is shown */
    bool WhatsNew( void );

    /** What Restart now does: notifies RestartRequestedEvent; false unless the banner is Ready */
    bool RestartNow( void );

    void SetLaterDurationMs( UInt64 durationMs );

    UInt64 GetLaterDurationMs( void ) const;

    bool IsLaterActive( void ) const;

    /** The clock of the Later time (not owned); NULL for the system monotonic clock */
    void SetClock( const CORE::CIMonotonicClock* clock );

    /** Lets the banner look at the clock: the Later time may have passed. The form calls it with the frame time of its context itself */
    void Update( UInt32 deltaInMs );

    // ---- the parts, for the shell and the tests -------------------------------------------------------------------

    CProductActionForm& GetActionForm( void );

    CProductStatusBarForm& GetStatusBarForm( void );

    bool IsWidgetShown( const CORE::CString& widgetName );

    GUI::CWidget* GetButton( const CORE::CString& widgetName );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The destruction of the manager: the form lets go of it */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CUpdateBannerForm > TEventCallback;

    void OnProductStatusChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductListChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPartAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void SubscribeToTexts( void );

    void BuildLayout( CORE::CDataNode& layout, bool asRoot );
    void PullStatus( void );
    void StatusTaken( void );
    void Refresh( bool force );
    void ApplyLayout( void );
    UInt64 Now( void ) const;
    Int32 TextWidth( GUI::CWidget* widget, const CORE::CString& text ) const;

    CUpdateBannerForm( const CUpdateBannerForm& src );              /**< not implemented */
    CUpdateBannerForm& operator=( const CUpdateBannerForm& src );   /**< not implemented */

    CProductActionForm m_actionForm;
    CProductStatusBarForm m_statusForm;
    PRODMAN::CProductManager* m_manager;
    CORE::CString m_productId;
    PRODMAN::CProductStatus m_status;
    bool m_hasStatus;
    CORE::CString m_runningVersion;
    bool m_staged;
    bool m_stagedByApplication;
    bool m_sawDownload;
    TBannerState m_state;
    bool m_shown;
    bool m_laterActive;
    UInt64 m_laterUntilMs;
    UInt64 m_laterAvailableSequence;
    UInt64 m_laterDurationMs;
    const CORE::CIMonotonicClock* m_clock;
    CORE::CString m_messageText;
    bool m_frameSubscribed;
    Int32 m_fontLineHeight;
    bool m_partsBuilt;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CUPDATEBANNERFORM_H ? */
