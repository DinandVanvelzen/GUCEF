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
#ifndef GUCEF_GUI_CCOLOURFIELDFORM_H
#define GUCEF_GUI_CCOLOURFIELDFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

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
 *  A colour to fill in: a button with a swatch of the colour (over a checker, so that alpha is seen), a line of text with
 *  the colour ("r,g,b", "r,g,b,a" or "#rrggbb" / "#rrggbbaa", the syntax of the colour values of CPropertyRowDescriptor)
 *  and a popup, opened with the swatch button, with a slider and a spinner (0 to 255) per channel and the colour in hex.
 *  It takes the place of a widget of another form (Build( placeholder ) fills that widget); ComputeRowHeight() says how high
 *  a placeholder of one line wants to be for a font.
 *
 *  Events: ColourChangedEvent (TColourEventData) for every change by the user, also while a slider is dragged;
 *  ColourCommittedEvent (TColourEventData) when the user is done with a change: the popup closed after one, or a text with
 *  another colour was confirmed (Enter, or the line lost the keyboard). SetColour() is not a change by the user and
 *  notifies nothing.
 *
 *  Without alpha (the default, SetAlphaEnabled()) the colour is opaque: the popup has no row for alpha and the alpha of a
 *  text is ignored. The popup is shown in the context of the field; the form goes before that context, as forms do.
 */
class GUCEF_GUI_PUBLIC_CPP CColourFieldForm : public CFormEx
{
    public:

    static const CORE::CEvent ColourChangedEvent;       /**< the user changed the colour (live) */
    static const CORE::CEvent ColourCommittedEvent;     /**< the user is done: the popup closed after a change, or a text was confirmed */

    static void RegisterEvents( void );

    /** The data of the events: the colour as it is now */
    typedef CORE::CTCloneableObj< CColour > TColourEventData;

    /** The height of a line of the field, and of a row of its popup, for a font with lines of this height */
    static Int32 ComputeRowHeight( Int32 fontLineHeight );

    CColourFieldForm( void );

    explicit CColourFieldForm( CIGUIContext* context );

    virtual ~CColourFieldForm();

    /** Makes the field in 'placeholder', which it fills (as a settings page is built in its pane) */
    bool Build( CWidget* placeholder );

    /** Shows the colour; no events */
    void SetColour( const CColour& colour );

    const CColour& GetColour( void ) const;

    /** "r,g,b", or "r,g,b,a" with alpha */
    CString GetColourText( void ) const;

    /** "#rrggbb", or "#rrggbbaa" with alpha */
    CString GetColourHexText( void ) const;

    /** Whether the colour has an alpha channel the user can change */
    void SetAlphaEnabled( bool alphaEnabled );

    bool IsAlphaEnabled( void ) const;

    /**
     *  Takes a text as a confirmed entry of the user: the colour changes (ColourChangedEvent and ColourCommittedEvent when it
     *  is another colour). False, with the reason in 'problem' (may be NULL), for a text that is no colour
     */
    bool EnterColourText( const CString& text, CString* problem = GUCEF_NULL );

    /** Opens the popup below the field (above it when there is no room below), as the swatch button does */
    bool OpenPopup( void );

    /** Closes the popup; false when it was not open */
    bool ClosePopup( void );

    bool IsPopupOpen( void );

    /** A widget of the popup by name ("RedSlider", "RedSpinner", ... "Hex", "Done"), NULL before the popup was opened */
    CWidget* GetPopupWidget( const CString& widgetName );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPreLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CColourFieldForm > TEventCallback;

    static const UInt32 ChannelCount = 4;

    void OnSwatchActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextConfirmed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChannelChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnHexConfirmed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnDoneActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFormHidden( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    bool MakePopup( void );
    void DestroyPopup( void );
    /** Puts the widgets of the popup where the font wants them and gives the size of the popup */
    void LayoutPopup( Int32& width, Int32& height );
    void PlacePopup( Int32 width, Int32 height, Int32& x, Int32& y );
    void LayoutField( void );
    void ShowColour( bool includeText );
    void ShowPopupColour( void );
    void PaintSwatch( void );
    bool ParseText( const CString& text, CColour& colour, CString& problem ) const;
    void ChangeByUser( const CColour& colour );
    void Commit( void );
    Int32 GetFontLineHeight( void );

    CColourFieldForm( const CColourFieldForm& src );
    CColourFieldForm& operator=( const CColourFieldForm& src );

    private:

    CColour m_colour;
    CFormEx* m_popup;               /**< made when it is opened first, a root of its own */
    CRect m_paintedSwatch;          /**< the rectangle the swatch was painted for */
    Int32 m_fieldLineHeight;
    bool m_alphaEnabled;
    bool m_popupOpen;
    bool m_uncommitted;             /**< the user changed the colour and was not told done yet */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CCOLOURFIELDFORM_H ? */
