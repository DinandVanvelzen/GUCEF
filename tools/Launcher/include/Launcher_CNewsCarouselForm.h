/*
 *  Launcher: product launcher and updater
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

#ifndef LAUNCHER_CNEWSCAROUSELFORM_H
#define LAUNCHER_CNEWSCAROUSELFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CCAROUSEL_H
#include "gucefGUI_CCarousel.h"
#define GUCEF_GUI_CCAROUSEL_H
#endif /* GUCEF_GUI_CCAROUSEL_H ? */

#ifndef LAUNCHER_CNEWSCAROUSELMODEL_H
#include "Launcher_CNewsCarouselModel.h"
#define LAUNCHER_CNEWSCAROUSELMODEL_H
#endif /* LAUNCHER_CNEWSCAROUSELMODEL_H ? */

#ifndef LAUNCHER_NEWSACTIONRUNNER_H
#include "Launcher_CNewsActionRunner.h"
#define LAUNCHER_NEWSACTIONRUNNER_H
#endif /* LAUNCHER_NEWSACTIONRUNNER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The news area of the launcher shell (PatcherLauncher design sections 3.1 and 6.3): a carousel of cards, one per news item
 *  that the content feed selected, with the image, the title, the text and a button for the action of the item. The form
 *  composes a GUI::CCarousel and a CNewsCarouselModel, shows a line of text in place of the carousel while there is no news, and
 *  hands the action of a pressed button to a CNewsActionRunner, which allows the fixed set of actions only.
 *
 *  The carousel advances by itself every AdvanceInterval milliseconds and waits while the pointer or the focus is in it; with
 *  reduced motion it does not advance and does not animate (the player moves with the arrows and the dots). An application
 *  pauses it while its window is hidden (SetPaused()).
 *
 *  ActionInvokedEvent (the id of the item) follows an action that the runner accepted, ActionRefusedEvent (the reason) one that
 *  it refused, so the shell can show why nothing happened. A form without a runner refuses every action.
 *
 *  Built in code in the place of a placeholder (Build( placeholder )) or as a widget of its own. For the thread of the GUI.
 */
class CNewsCarouselForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent ActionInvokedEvent;       /**< CORE::TCloneableString: the id of the item whose action ran */
    static const CORE::CEvent ActionRefusedEvent;       /**< CORE::TCloneableString: the reason, the action was not run */

    static void RegisterEvents( void );

    CNewsCarouselForm( void );

    explicit CNewsCarouselForm( GUI::CIGUIContext* context );

    virtual ~CNewsCarouselForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form as a widget of its own in the context; false when it has no context */
    bool Build( void );

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** The news shown: the items the content feed selected, in their order */
    void SetItems( const PRODMAN::CResolvedNewsItem::TVector& items );

    UInt32 GetItemCount( void ) const;

    /** The item with the id; false when it is not shown */
    bool GetItem( const CORE::CString& itemId, PRODMAN::CResolvedNewsItem& item ) const;

    /** The id of the item whose card is the active slide, empty without news */
    CORE::CString GetActiveItemId( void ) const;

    /** The VFS folder the images of the items are in */
    void SetArtBasePath( const CORE::CString& vfsFolder );

    /** Where the actions of the items go; not owned, it has to outlive the form or be taken away */
    void SetActionRunner( CNewsActionRunner* runner );

    CNewsActionRunner* GetActionRunner( void ) const;

    /** Reduced motion: no advance and no transition */
    void SetReducedMotion( bool reduced );

    bool GetReducedMotion( void ) const;

    /** Milliseconds between two slides; 0 for no advance */
    void SetAdvanceIntervalMs( UInt32 intervalMs );

    UInt32 GetAdvanceIntervalMs( void ) const;

    /** The window is hidden: the carousel does not advance */
    void SetPaused( bool paused );

    /**
     *  Does what the item says (the button of its card does this): false with the reason when the item is not shown, or
     *  the runner refuses the action. The events follow
     */
    bool InvokeAction( const CORE::CString& itemId, CORE::CString& reason );

    /** The carousel widget, GUCEF_NULL before Build() */
    GUI::CCarousel* GetCarousel( void );

    /** Whether the line that says there is no news is shown */
    bool IsEmptyStateShown( void );

    const CNewsCarouselModel& GetModel( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CNewsCarouselForm > TEventCallback;

    void OnActionRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSlidesChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void BuildLayout( CORE::CDataNode& layout, bool asRoot );
    void ApplyState( void );

    CNewsCarouselForm( const CNewsCarouselForm& src );                  /**< not implemented */
    CNewsCarouselForm& operator=( const CNewsCarouselForm& src );       /**< not implemented */

    CNewsCarouselModel m_model;
    CNewsActionRunner* m_runner;
    bool m_reducedMotion;
    UInt32 m_advanceIntervalMs;
    bool m_paused;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CNEWSCAROUSELFORM_H ? */
