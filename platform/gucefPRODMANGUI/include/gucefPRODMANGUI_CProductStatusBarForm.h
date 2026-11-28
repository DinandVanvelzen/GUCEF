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

#ifndef GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H
#define GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H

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

#ifndef GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#include "gucefPRODMANGUI_CProductTexts.h"
#define GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTTEXTS_H ? */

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
 *  What is going on with one product in plain words: the version and the channel, the size of the download, a progress
 *  bar, the rate and the time left, and a sentence for the phase the product is in: "Waiting for a source, retry in 5 s",
 *  "Applying the update", "Failed: no space left", "Paused". The status comes from a CProductManager (SetProductManager()
 *  and SetProductId(): the form follows ProductStatusChangedEvent for its product) or from the application (SetStatus()).
 *
 *  Two layouts: the full one has the version and the size on a line, the sentence below it, the progress bar and the
 *  details (bytes done of total, rate, time left) below that; the compact one is a single line (sentence, bar, rate and
 *  time left) for a strip such as the update banner. All text comes from the table of the module (CProductTexts) and is cut
 *  with an ellipsis, with the whole text as tooltip, when it does not fit. The sizes follow the font of the theme. The
 *  sentence is never carried by colour alone: a failure also says "Failed".
 *
 *  The sentences and the details are made by static functions (ComposeMessage() and its siblings) of the status alone, so
 *  every phase can be checked without a widget.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CProductStatusBarForm : public GUI::CFormEx
{
    public:

    static const CORE::CString ClassTypeName;

    static void RegisterEvents( void );

    enum ELayoutMode
    {
        LAYOUT_FULL = 0     ,   /**< version and size, the sentence, the progress bar, the details */
        LAYOUT_COMPACT          /**< one line: the sentence, the progress bar, rate and time left */
    };
    typedef enum ELayoutMode TLayoutMode;

    CProductStatusBarForm( void );

    explicit CProductStatusBarForm( GUI::CIGUIContext* context );

    virtual ~CProductStatusBarForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form as a widget of its own in the context; false when it has no context */
    bool Build( void );

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    // ---- what the form shows ------------------------------------------------------------------------------------

    /** Follows the product of the manager (not owned, NULL for none); the status is read at once */
    void SetProductManager( PRODMAN::CProductManager* manager );

    PRODMAN::CProductManager* GetProductManager( void ) const;

    void SetProductId( const CORE::CString& productId );

    const CORE::CString& GetProductId( void ) const;

    /** Shows a status that the application has */
    void SetStatus( const PRODMAN::CProductStatus& status );

    /** Shows no product */
    void ClearStatus( void );

    const PRODMAN::CProductStatus& GetStatus( void ) const;

    void SetLayoutMode( TLayoutMode mode );

    TLayoutMode GetLayoutMode( void ) const;

    /** The colour of the bar follows the accent of the product; without one the theme decides */
    void SetAccentColour( const CAccentColour& accent );

    bool SetAccentColourText( const CORE::CString& text );

    /** The height the layout needs with the font of the theme, in pixels; 0 before the form is built */
    Int32 GetPreferredHeight( void );

    // ---- the texts, as shown --------------------------------------------------------------------------------------

    const CORE::CString& GetVersionText( void ) const;

    const CORE::CString& GetSizeText( void ) const;

    const CORE::CString& GetMessageText( void ) const;

    const CORE::CString& GetDetailText( void ) const;

    bool IsProgressShown( void );

    /** The value of the bar, 0 to 100 */
    Float32 GetProgressValue( void );

    /** How often the widgets were brought in line with a changed status */
    UInt32 GetApplyCount( void ) const;

    // ---- the words for a status, without widgets ------------------------------------------------------------------

    /** "Version 1.2, channel stable"; empty for a product that is not installed and has no channel */
    static CORE::CString ComposeVersion( const PRODMAN::CProductStatus& status, const CProductTexts& texts );

    /** "Download size 1.20 GB" while there is something to download, empty otherwise */
    static CORE::CString ComposeSize( const PRODMAN::CProductStatus& status, const CProductTexts& texts );

    /** The sentence for the phase of the product */
    static CORE::CString ComposeMessage( const PRODMAN::CProductStatus& status, const CProductTexts& texts );

    /** "12.4 MB of 1.20 GB, 3.1 MB/s, 2 min 10 s left" (compact: the rate and the time left); empty while nothing transfers */
    static CORE::CString ComposeDetail( const PRODMAN::CProductStatus& status, const CProductTexts& texts, bool compact );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The destruction of the manager: the form lets go of it */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CProductStatusBarForm > TEventCallback;

    void OnProductStatusChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductListChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void SubscribeToTexts( void );

    void BuildLayout( CORE::CDataNode& layout, bool asRoot );
    void PullStatus( void );
    void Refresh( void );
    void ApplyTexts( void );
    void ApplyLayout( void );
    void SetLabel( const char* widgetName, const CORE::CString& text, bool shown );

    CProductStatusBarForm( const CProductStatusBarForm& src );              /**< not implemented */
    CProductStatusBarForm& operator=( const CProductStatusBarForm& src );   /**< not implemented */

    PRODMAN::CProductManager* m_manager;
    CORE::CString m_productId;
    PRODMAN::CProductStatus m_status;
    bool m_hasStatus;
    TLayoutMode m_layoutMode;
    CAccentColour m_accent;
    CORE::CString m_versionText;
    CORE::CString m_sizeText;
    CORE::CString m_messageText;
    CORE::CString m_detailText;
    bool m_progressShown;
    Float32 m_progressValue;
    bool m_failedLook;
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

#endif /* GUCEF_PRODMANGUI_CPRODUCTSTATUSBARFORM_H ? */
