/*
 *  gucefGUI: chooses a type of nodes by words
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

#ifndef GUCEF_GUI_CDIAGRAMNODESEARCHFORM_H
#define GUCEF_GUI_CDIAGRAMNODESEARCHFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CEVENT_H
#include "CEvent.h"
#define GUCEF_CORE_CEVENT_H
#endif /* GUCEF_CORE_CEVENT_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#include "gucefVECTORGFX_CBoardConnectorEnd.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOREND_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

namespace GUCEF { namespace VECTORGFX { class CBoardController; } }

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

class CIGUIContext;
class CWidget;

/*-------------------------------------------------------------------------*/

/**
 *  A text field with the types of nodes that fit the words, shown at a place of a diagram canvas. With a connection that
 *  was dropped on empty space only the types that fit it are listed.
 *
 *  Keys: up and down go through the list while the words are typed, Enter takes the type, Escape closes. A click on a type takes it.
 *  The widget that had the focus gets it back.
 */
class GUCEF_GUI_PUBLIC_CPP CDiagramNodeSearchForm : public CFormEx
{
    public:

    static const CORE::CEvent TypeChosenEvent;   /**< TCloneableString: the id of the type. The form is closed already */

    explicit CDiagramNodeSearchForm( CIGUIContext* context );

    virtual ~CDiagramNodeSearchForm() GUCEF_VIRTUAL_OVERRIDE;

    static void RegisterEvents( void );

    /** Makes the form, closed, above what is in the widget */
    bool Build( CWidget* placeholder );

    /**
     *  At a position of the context. The controller is asked for the types until the form is closed, and is not owned. 'from' is the
     *  end that the new node gets a connection with, NULL or an end without an element for none
     */
    void Open( VECTORGFX::CBoardController& board, const VECTORGFX::CBoardConnectorEnd* from, bool fromIsSource, Int32 x, Int32 y );

    void Close( void );

    bool IsOpen( void ) const;

    /** As the user types them */
    void SetWords( const CString& words );

    /** What is listed */
    const CString::StringVector& GetTypeIds( void ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CDiagramNodeSearchForm > TEventCallback;

    void OnWordsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTypeClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void UpdateTypes( void );
    void Choose( Int32 index );

    CDiagramNodeSearchForm( const CDiagramNodeSearchForm& src );              /**< not implemented */
    CDiagramNodeSearchForm& operator=( const CDiagramNodeSearchForm& src );   /**< not implemented */

    VECTORGFX::CBoardController* m_board;      /**< NULL while the form is closed */
    VECTORGFX::CBoardConnectorEnd m_from;
    bool m_fromIsSource;
    CString::StringVector m_typeIds;
    const CWidget* m_previousFocus;            /**< gets the focus back; it can be gone and is looked for first */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CDIAGRAMNODESEARCHFORM_H ? */
