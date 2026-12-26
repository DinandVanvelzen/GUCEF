/*
 *  gucefGUI: a form around a diagram canvas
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

#ifndef GUCEF_GUI_CDIAGRAMFORM_H
#define GUCEF_GUI_CDIAGRAMFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEOPERATION_H
#include "gucefVECTORGFX_CSceneOperation.h"
#define GUCEF_VECTORGFX_CSCENEOPERATION_H
#endif /* GUCEF_VECTORGFX_CSCENEOPERATION_H ? */

#ifndef GUCEF_GUI_CDIAGRAMFORMOPTIONS_H
#include "gucefGUI_CDiagramFormOptions.h"
#define GUCEF_GUI_CDIAGRAMFORMOPTIONS_H
#endif /* GUCEF_GUI_CDIAGRAMFORMOPTIONS_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

namespace GUCEF { namespace VECTORGFX { class CBoardController; class CBoardElementType; class CSceneElement; } }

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

class CDiagramCanvas;
class CDiagramNodeSearchForm;
class CIGUIContext;
class CPopupMenu;
class CPropertyInspectorForm;
class CWidget;

/*-------------------------------------------------------------------------*/

/**
 *  A tool bar, a palette of the element types, the canvas, the list of the layers, an inspector for the selected element
 *  and the list of problems. The host leaves out what it does not want. It takes the place of a widget of another form
 *  (Build( placeholder )).
 *
 *  Palette: a click on a type and then on the canvas makes an element there, a drag of the type to the canvas as well; Enter or a double
 *  click makes it in the middle. The search that the canvas asks for (a double click on empty space, or a connection that is dropped there)
 *  and the menu of the right button belong to the canvas and are there with every choice of options.
 *
 *  Inspector: the values of the schema of the type, with the position and the size. A value is written to all selected elements of the
 *  type, as one change; the position and the size only to the element shown. With a layer selected in the list it shows the layer.
 */
class GUCEF_GUI_PUBLIC_CPP CDiagramForm : public CFormEx
{
    public:

    explicit CDiagramForm( CIGUIContext* context );

    virtual ~CDiagramForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Before Build() */
    void SetOptions( const CDiagramFormOptions& options );

    const CDiagramFormOptions& GetOptions( void ) const;

    bool Build( CWidget* placeholder );

    /** Not owned, NULL for none; before or after Build(). It has to live until another one is set or the form is gone */
    void SetBoard( VECTORGFX::CBoardController* board );

    /** NULL before Build() */
    CDiagramCanvas* GetCanvas( void ) const;

    /** NULL before Build() and without an inspector */
    CPropertyInspectorForm* GetInspector( void ) const;

    /** NULL before Build() */
    CDiagramNodeSearchForm* GetNodeSearch( void ) const;

    void SetDocumentTitle( const CString& title );

    /** The line below the canvas, until the next input */
    void SetMessage( const CString& message );

    /** The words of the palette, as the user types them */
    void SetPaletteWords( const CString& words );

    /** Shows the types again, after the application registered other ones */
    void RefreshPalette( void );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPreLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CDiagramForm > TEventCallback;
    typedef void ( CDiagramForm::*TEventMethod )( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void OnToolBarButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLayerButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLayerSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPaletteWords( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPalettePointer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPaletteActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProblemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnMenuItem( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTypeChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCanvasInput( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCanvasSelection( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCanvasChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCanvasMessage( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCanvasSearch( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnCanvasMenu( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void Observe( const char* widgetName, const CORE::CEvent& eventId, TEventMethod method );
    void BuildLayout( CORE::CDataNode& layout ) const;
    void UpdateAll( void );
    void UpdateToolBar( void );
    void UpdateLayers( void );
    void UpdateInspector( void );
    void UpdateProblems( void );
    bool Propose( const VECTORGFX::CSceneOperation& batch );
    bool ShowMenu( const char* const* items, Int32 x, Int32 y );
    UInt64 GetInspectedId( void ) const;
    void DeleteParts( void );

    CDiagramForm( const CDiagramForm& src );              /**< not implemented */
    CDiagramForm& operator=( const CDiagramForm& src );   /**< not implemented */

    CDiagramFormOptions m_options;
    VECTORGFX::CBoardController* m_board;
    CDiagramCanvas* m_canvas;
    CDiagramNodeSearchForm* m_search;        /**< owned */
    CPropertyInspectorForm* m_inspector;     /**< owned */
    CPopupMenu* m_menu;                      /**< owned; made when it is opened first */
    CString::StringVector m_menuActions;     /**< an action of the canvas per item */
    CString m_title;
    CString m_paletteWords;
    CString::StringVector m_paletteTypes;    /**< a type per row, empty for a heading */
    Int32 m_paletteRow;                      /**< where the button went down */
    GUCEF::vector< UInt64 > m_layerIds;
    UInt64 m_layerId;                        /**< the layer of the list that is selected, 0 for none */
    GUCEF::vector< UInt64 > m_problemIds;
    UInt64 m_inspectedId;
    CString::StringVector m_inspectedValues;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CDIAGRAMFORM_H ? */
