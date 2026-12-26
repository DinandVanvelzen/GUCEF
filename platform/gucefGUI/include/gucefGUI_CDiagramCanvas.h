/*
 *  gucefGUI: an unbounded canvas for diagrams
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

#ifndef GUCEF_GUI_CDIAGRAMCANVAS_H
#define GUCEF_GUI_CDIAGRAMCANVAS_H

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

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#include "gucefVECTORGFX_CBoardDrawingOptions.h"
#define GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMEASURE_H
#include "gucefVECTORGFX_CBoardMeasure.h"
#define GUCEF_VECTORGFX_CBOARDMEASURE_H
#endif /* GUCEF_VECTORGFX_CBOARDMEASURE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPLACE_H
#include "gucefVECTORGFX_CBoardPlace.h"
#define GUCEF_VECTORGFX_CBOARDPLACE_H
#endif /* GUCEF_VECTORGFX_CBOARDPLACE_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEOPERATION_H
#include "gucefVECTORGFX_CSceneOperation.h"
#define GUCEF_VECTORGFX_CSCENEOPERATION_H
#endif /* GUCEF_VECTORGFX_CSCENEOPERATION_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

namespace GUCEF { namespace VECTORGFX { class CBoardController; class CBoardTextTool; } }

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

class CDiagramDrawingCache;
class CTextEditor;
class CWidgetTypeRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  A plane with shapes, nodes and connections that can be moved, zoomed and edited: the view of a VECTORGFX::CBoardController,
 *  which holds the document, the rules and the tools. Widget type "DiagramCanvas", a draw surface.
 *
 *  Pointer and keys go to the controller (CBoardSelectTool lists them). The canvas adds the text field of the text tool, a click with the
 *  right button, which selects what is there and notifies MenuRequestedEvent, and the clipboard: Ctrl+C, Ctrl+X, Ctrl+V.
 *  Keys that the board does not use go to the application, as UnusedKeyEvent.
 *
 *  Nothing is drawn while nothing changes: neither in the document, nor in the view, the selection or the live states. Live states can be
 *  written from any thread (CBoardOverlayState::SetState()); they are applied once per frame, here.
 */
class GUCEF_GUI_PUBLIC_CPP CDiagramCanvas : public CDrawSurface
{
    public:

    static const CORE::CEvent SelectionChangedEvent;
    static const CORE::CEvent PlaceActivatedEvent;      /**< an element, a badge or a mark was activated: TCloneableUInt64 with the id of the element, and GetActivatedPlace() */
    static const CORE::CEvent MessageEvent;             /**< TCloneableString: why a change was refused */
    static const CORE::CEvent SearchRequestedEvent;     /**< a node is to be chosen and made: GetSearchRequest() */
    static const CORE::CEvent MenuRequestedEvent;       /**< the right button was clicked, or the menu key was pressed: GetMenuPosition() */
    static const CORE::CEvent UnusedKeyEvent;           /**< CKeyEventData: a key that the canvas does not use, for the selected element. An observer that takes it sets 'handled' */
    static const CORE::CEvent BoardChangedEvent;        /**< the document, the folding, the problems or the active tool changed; at most once per frame */

    CDiagramCanvas( void );

    virtual ~CDiagramCanvas() GUCEF_VIRTUAL_OVERRIDE;

    static void RegisterEvents( void );

    static bool RegisterWidgetType( CWidgetTypeRegistry& registry );

    /**
     *  Not owned, NULL for none; it has to live until another one is set. A controller without tools gets the built in ones, and
     *  a context without a font the one of GetDefaultFont()
     */
    void SetBoard( VECTORGFX::CBoardController* board );

    VECTORGFX::CBoardController* GetBoard( void ) const;

    /** The font of the user interface as outlines; NULL when no plugin that reads outlines is loaded or the font file is not there */
    static VECTORGFX::TGlyphOutlineFontPtr GetDefaultFont( void );

    /** Shows everything; before the canvas has a size this is done as soon as it has one */
    void FitAll( void );

    void FitSelection( void );

    /** Selects the element and brings it into view */
    bool GoTo( UInt64 elementId );

    /** Keeps the active element of the live state in view */
    void SetFollowActive( bool follow );

    /** The nodes move to their places after a layout for that long; 0, the default, for none. Input ends the movement */
    void SetLayoutTransition( UInt32 timeInMs );
    UInt32 GetLayoutTransition( void ) const;

    /** Draws again */
    void Refresh( void );

    /** The colours of the board; every drawing is made again */
    void SetTheme( const CORE::CDataNode& theme );
    const VECTORGFX::CBoardDrawingOptions& GetDrawingOptions( void ) const;

    void SetGridVisible( bool visible );
    bool IsGridVisible( void ) const;

    /**
     *  Actions by name, for buttons, menus and scripts: "undo", "redo", "cut", "copy", "paste", "duplicate", "delete", "selectAll",
     *  "group", "ungroup", "front", "back", "alignLeft", "alignRight", "alignTop", "alignBottom", "alignCenter", "layoutRight",
     *  "layoutDown", "treeRight", "treeDown", "fitAll", "fitSelection", "zoomIn", "zoomOut", "fold", "unfold", "unfoldAll",
     *  "earlier", "later", "connect", "search", "edit", "orderArrows", "follow", "grid", and "tool:" with the id of a tool.
     *  A layout is for the selected nodes when there is more than one, and the last selected one keeps its place on the screen
     */
    bool RunAction( const CString& actionId );
    bool IsActionAvailable( const CString& actionId ) const;
    /** Of an action that switches something */
    bool IsActionOn( const CString& actionId ) const;

    /**
     *  Something that is dropped at a position of the context: asks CIBoardDropHandler. False, with a message, when it is refused;
     *  CanDropAt() is for the pointer while it is over the canvas
     */
    bool CanDropAt( const CString& kind, const CORE::CDataNode& payload, Int32 x, Int32 y ) const;
    bool DropAt( const CString& kind, const CORE::CDataNode& payload, Int32 x, Int32 y );

    /** Makes an element of the type at a position of the context: a row in the zone there, a node in the connection there, else at the place */
    bool CreateAt( const CString& typeId, Int32 x, Int32 y );

    /** Makes a node of the type for the last search request, with its connection */
    bool CreateForSearch( const CString& typeId );

    /** The end is that of a connection that was dropped on empty space, or names no element */
    void GetSearchRequest( VECTORGFX::CBoardPlace& place, VECTORGFX::CBoardConnectorEnd& end, bool& endIsSource ) const;

    const VECTORGFX::CBoardPlace& GetActivatedPlace( void ) const;

    /** In the context */
    void GetMenuPosition( Int32& x, Int32& y ) const;

    /** Whether the text field is shown */
    bool IsEditingText( void ) const;

    /** NULL before a text was edited */
    CTextEditor* GetTextField( void ) const;

    /** How many times the elements were drawn, and what lies above them */
    UInt32 GetPaintCount( void ) const;
    UInt32 GetOverlayPaintCount( void ) const;

    /** How many drawings were made since the canvas exists */
    UInt32 GetMadeDrawingCount( void ) const;

    /** Whether elements are plain rectangles until a next frame */
    bool HasPendingDrawings( void ) const;

    static const char* GetRegisteredTypeName( void );

    static CWidget* Create( void );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** The input of the pointer and the keys */
    virtual bool OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsUpdate( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnUpdate( UInt32 deltaInMs ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CDiagramCanvas > TEventCallback;

    CDiagramCanvas( const CDiagramCanvas& src );              /**< not implemented */
    CDiagramCanvas& operator=( const CDiagramCanvas& src );   /**< not implemented */

    void OnKeyUp( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextFieldKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextFieldFocusLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    bool HandlePointer( const CORE::CEvent& eventId, const CPointerEventData& pointer );
    bool HandleKey( const CKeyEventData& key, bool isDown );
    bool PressKey( const char* key, bool control = false, bool shift = false );
    bool Propose( const VECTORGFX::CSceneOperation& batch, bool selectNew );
    bool CopySelection( bool cut );
    bool Paste( void );
    bool RunLayout( const CString& actionId );
    void UpdateTransition( UInt32 deltaInMs );
    void EndTransition( void );
    void UpdateViewSize( void );
    void ReportChanges( void );
    void UpdateTextField( void );
    void CloseTextField( bool commit );
    VECTORGFX::CBoardTextTool* GetTextTool( void ) const;
    bool HasBoardChanged( void ) const;
    bool HasOverlayChanged( UInt64 timeInMs ) const;

    VECTORGFX::CBoardController* m_board;
    CDiagramDrawingCache* m_drawings;   /**< owned */
    VECTORGFX::CBoardDrawingOptions m_options;
    bool m_dirty;
    bool m_fitWhenPlaced;
    bool m_showGrid;

    // what was drawn last
    UInt64 m_paintedRevision;
    UInt64 m_paintedSelection;
    UInt64 m_paintedFolding;
    UInt64 m_paintedOverlay;
    Float64 m_paintedX;
    Float64 m_paintedY;
    Float64 m_paintedZoom;
    CRect m_paintedArea;
    bool m_paintedFading;
    bool m_hasPending;
    UInt32 m_paintCount;
    UInt32 m_overlayPaintCount;

    // what was reported last
    UInt64 m_reportedSelection;
    UInt64 m_reportedRevision;
    CString m_reportedTool;

    UInt32 m_transitionTime;
    UInt32 m_transitionLeft;
    VECTORGFX::TBoardOffsetMap m_transitionOffsets;   /**< from the new place to the old one */

    CTextEditor* m_textField;           /**< a child, destroyed by the context */
    UInt32 m_textSession;
    bool m_isEditing;
    bool m_isMultiLine;

    VECTORGFX::CBoardPlace m_activated;
    VECTORGFX::CBoardPlace m_searchPlace;
    VECTORGFX::CBoardConnectorEnd m_searchEnd;
    bool m_searchEndIsSource;
    Int32 m_menuX;
    Int32 m_menuY;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CDIAGRAMCANVAS_H ? */
