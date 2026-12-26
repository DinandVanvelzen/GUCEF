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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTIMESTAMP_H
#include "gucefCORE_CTimestamp.h"
#define GUCEF_CORE_CTIMESTAMP_H
#endif /* GUCEF_CORE_CTIMESTAMP_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#include "gucefVECTORGFX_CBoardChangeOutcome.h"
#define GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#endif /* GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCOMMANDS_H
#include "gucefVECTORGFX_CBoardCommands.h"
#define GUCEF_VECTORGFX_CBOARDCOMMANDS_H
#endif /* GUCEF_VECTORGFX_CBOARDCOMMANDS_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H
#include "gucefVECTORGFX_CBoardConnectTool.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDINPUTEVENT_H
#include "gucefVECTORGFX_CBoardInputEvent.h"
#define GUCEF_VECTORGFX_CBOARDINPUTEVENT_H
#endif /* GUCEF_VECTORGFX_CBOARDINPUTEVENT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H
#include "gucefVECTORGFX_CBoardLayoutRequest.h"
#define GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H
#endif /* GUCEF_VECTORGFX_CBOARDLAYOUTREQUEST_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDSELECTTOOL_H
#include "gucefVECTORGFX_CBoardSelectTool.h"
#define GUCEF_VECTORGFX_CBOARDSELECTTOOL_H
#endif /* GUCEF_VECTORGFX_CBOARDSELECTTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDTEXTTOOL_H
#include "gucefVECTORGFX_CBoardTextTool.h"
#define GUCEF_VECTORGFX_CBOARDTEXTTOOL_H
#endif /* GUCEF_VECTORGFX_CBOARDTEXTTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CGFXGLOBAL_H
#include "gucefVECTORGFX_CGfxGlobal.h"
#define GUCEF_VECTORGFX_CGFXGLOBAL_H
#endif /* GUCEF_VECTORGFX_CGFXGLOBAL_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_GUI_CDIAGRAMCANVASLIMITS_H
#include "gucefGUI_CDiagramCanvasLimits.h"
#define GUCEF_GUI_CDIAGRAMCANVASLIMITS_H
#endif /* GUCEF_GUI_CDIAGRAMCANVASLIMITS_H ? */

#ifndef GUCEF_GUI_CDIAGRAMCANVASPAINTER_H
#include "gucefGUI_CDiagramCanvasPainter.h"
#define GUCEF_GUI_CDIAGRAMCANVASPAINTER_H
#endif /* GUCEF_GUI_CDIAGRAMCANVASPAINTER_H ? */

#ifndef GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H
#include "gucefGUI_CDiagramDrawingCache.h"
#define GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H
#endif /* GUCEF_GUI_CDIAGRAMDRAWINGCACHE_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef GUCEF_GUI_CSECRETINPUT_H
#include "gucefGUI_CSecretInput.h"
#define GUCEF_GUI_CSECRETINPUT_H
#endif /* GUCEF_GUI_CSECRETINPUT_H ? */

#ifndef GUCEF_GUI_CTEXTEDITOR_H
#include "gucefGUI_CTextEditor.h"
#define GUCEF_GUI_CTEXTEDITOR_H
#endif /* GUCEF_GUI_CTEXTEDITOR_H ? */

#ifndef GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#include "gucefGUI_CWidgetTypeRegistry.h"
#define GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#endif /* GUCEF_GUI_CWIDGETTYPEREGISTRY_H ? */

#include "gucefGUI_CDiagramCanvas.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

const CORE::CEvent CDiagramCanvas::SelectionChangedEvent = "GUCEF::GUI::CDiagramCanvas::SelectionChangedEvent";
const CORE::CEvent CDiagramCanvas::PlaceActivatedEvent = "GUCEF::GUI::CDiagramCanvas::PlaceActivatedEvent";
const CORE::CEvent CDiagramCanvas::MessageEvent = "GUCEF::GUI::CDiagramCanvas::MessageEvent";
const CORE::CEvent CDiagramCanvas::SearchRequestedEvent = "GUCEF::GUI::CDiagramCanvas::SearchRequestedEvent";
const CORE::CEvent CDiagramCanvas::MenuRequestedEvent = "GUCEF::GUI::CDiagramCanvas::MenuRequestedEvent";
const CORE::CEvent CDiagramCanvas::BoardChangedEvent = "GUCEF::GUI::CDiagramCanvas::BoardChangedEvent";
const CORE::CEvent CDiagramCanvas::UnusedKeyEvent = "GUCEF::GUI::CDiagramCanvas::UnusedKeyEvent";

/*-------------------------------------------------------------------------*/

namespace {

const Float64 FitMargin = 32.0;
const Int32 TextFieldMinHeight = 24;
const char* const DefaultFontName = "gucefGUI.diagram";

/*-------------------------------------------------------------------------*/

/** The names of the keys of VECTORGFX::CBoardInputEvent, NULL for one that the board has no use for */
const char*
GetKeyName( INPUT::KeyCode keyCode )
{
    switch ( keyCode )
    {
        case INPUT::KEYCODE_ESCAPE:       return "Escape";
        case INPUT::KEYCODE_DELETE:
        case INPUT::KEYCODE_BACK:         return "Delete";
        case INPUT::KEYCODE_LEFT:         return "Left";
        case INPUT::KEYCODE_RIGHT:        return "Right";
        case INPUT::KEYCODE_UP:           return "Up";
        case INPUT::KEYCODE_DOWN:         return "Down";
        case INPUT::KEYCODE_EQUALS:
        case INPUT::KEYCODE_ADD:          return "Plus";
        case INPUT::KEYCODE_MINUS:
        case INPUT::KEYCODE_SUBTRACT:     return "Minus";
        case INPUT::KEYCODE_TAB:          return "Tab";
        case INPUT::KEYCODE_RETURN:
        case INPUT::KEYCODE_NUMPADENTER:  return "Enter";
        case INPUT::KEYCODE_SPACE:        return "Space";
        case INPUT::KEYCODE_INSERT:       return "Insert";
        case INPUT::KEYCODE_PGUP:         return "PageUp";
        case INPUT::KEYCODE_PGDOWN:       return "PageDown";
        case INPUT::KEYCODE_F2:           return "F2";
        case INPUT::KEYCODE_A:            return "A";
        case INPUT::KEYCODE_D:            return "D";
        case INPUT::KEYCODE_G:            return "G";
        case INPUT::KEYCODE_L:            return "L";
        case INPUT::KEYCODE_T:            return "T";
        case INPUT::KEYCODE_Y:            return "Y";
        case INPUT::KEYCODE_Z:            return "Z";
        case INPUT::KEYCODE_0:
        case INPUT::KEYCODE_NUMPAD0:      return "0";
        case INPUT::KEYCODE_1:
        case INPUT::KEYCODE_NUMPAD1:      return "1";
        case INPUT::KEYCODE_2:
        case INPUT::KEYCODE_NUMPAD2:      return "2";
        case INPUT::KEYCODE_3:
        case INPUT::KEYCODE_NUMPAD3:      return "3";
        case INPUT::KEYCODE_4:
        case INPUT::KEYCODE_NUMPAD4:      return "4";
        case INPUT::KEYCODE_5:
        case INPUT::KEYCODE_NUMPAD5:      return "5";
        case INPUT::KEYCODE_6:
        case INPUT::KEYCODE_NUMPAD6:      return "6";
        case INPUT::KEYCODE_7:
        case INPUT::KEYCODE_NUMPAD7:      return "7";
        case INPUT::KEYCODE_8:
        case INPUT::KEYCODE_NUMPAD8:      return "8";
        case INPUT::KEYCODE_9:
        case INPUT::KEYCODE_NUMPAD9:      return "9";
        default:                          return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

VECTORGFX::TBoardPointerButton
GetPointerButton( TMouseButton button )
{
    switch ( button )
    {
        case MOUSEBUTTON_LEFT:    return VECTORGFX::BOARDPOINTERBUTTON_LEFT;
        case MOUSEBUTTON_MIDDLE:  return VECTORGFX::BOARDPOINTERBUTTON_MIDDLE;
        case MOUSEBUTTON_RIGHT:   return VECTORGFX::BOARDPOINTERBUTTON_RIGHT;
        default:                  return VECTORGFX::BOARDPOINTERBUTTON_NONE;
    }
}

/*-------------------------------------------------------------------------*/

void
SetModifiers( VECTORGFX::CBoardInputEvent& event, UInt32 modifiers )
{
    event.SetIsShiftDown( 0 != ( modifiers & INPUT::KEYMOD_SHIFT ) );
    // the command key of a Mac does what Ctrl does elsewhere
    event.SetIsControlDown( 0 != ( modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_META ) ) );
    event.SetIsAltDown( 0 != ( modifiers & INPUT::KEYMOD_ALT ) );
}

/*-------------------------------------------------------------------------*/

UInt64
GetTimeNow( void )
{
    return CORE::CTimestamp::NowUTCTime().ToMillisecondsSinceEpoch();
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

CDiagramCanvas::CDiagramCanvas( void )
    : CDrawSurface( GetRegisteredTypeName() )
    , m_board( GUCEF_NULL )
    , m_drawings( GUCEF_NULL )
    , m_options()
    , m_dirty( true )
    , m_fitWhenPlaced( false )
    , m_showGrid( true )
    , m_paintedRevision( 0 )
    , m_paintedSelection( 0 )
    , m_paintedFolding( 0 )
    , m_paintedOverlay( 0 )
    , m_paintedX( 0.0 )
    , m_paintedY( 0.0 )
    , m_paintedZoom( 0.0 )
    , m_paintedArea()
    , m_paintedFading( false )
    , m_hasPending( false )
    , m_paintCount( 0 )
    , m_overlayPaintCount( 0 )
    , m_reportedSelection( 0 )
    , m_reportedRevision( 0 )
    , m_reportedTool()
    , m_transitionTime( 0 )
    , m_transitionLeft( 0 )
    , m_transitionOffsets()
    , m_textField( GUCEF_NULL )
    , m_textSession( 0 )
    , m_isEditing( false )
    , m_isMultiLine( false )
    , m_activated()
    , m_searchPlace()
    , m_searchEnd()
    , m_searchEndIsSource( false )
    , m_menuX( 0 )
    , m_menuY( 0 )
{GUCEF_TRACE;

    // the release of a key has no default action
    TEventCallback callback( this, &CDiagramCanvas::OnKeyUp );
    SubscribeTo( this, CWidget::KeyUpEvent, callback );
}

/*-------------------------------------------------------------------------*/

CDiagramCanvas::~CDiagramCanvas()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_drawings;
    m_drawings = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::RegisterEvents( void )
{GUCEF_TRACE;

    SelectionChangedEvent.Initialize();
    PlaceActivatedEvent.Initialize();
    MessageEvent.Initialize();
    SearchRequestedEvent.Initialize();
    MenuRequestedEvent.Initialize();
    BoardChangedEvent.Initialize();
    UnusedKeyEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::RegisterWidgetType( CWidgetTypeRegistry& registry )
{GUCEF_TRACE;

    CWidgetTypeInfo info;
    info.typeName = GetRegisteredTypeName();
    info.baseTypeName = "DrawSurface";
    info.category = "Common";
    info.creator = &CDiagramCanvas::Create;
    info.description = "A plane with shapes, nodes and connections that can be moved, zoomed and edited";
    info.AddProperty( CPropertyDescriptor( EWidgetProperty_Focusable, CPropertyDescriptor::VALUETYPE_BOOL, "true", CPropertyDescriptor::FLAG_DEFAULT, "Input", "Whether the widget can get the keyboard focus" ) );
    return registry.RegisterType( info );
}

/*-------------------------------------------------------------------------*/

const char*
CDiagramCanvas::GetRegisteredTypeName( void )
{GUCEF_TRACE;

    return "DiagramCanvas";
}

/*-------------------------------------------------------------------------*/

CWidget*
CDiagramCanvas::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CDiagramCanvas();
}

/*-------------------------------------------------------------------------*/

const CString&
CDiagramCanvas::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CDiagramCanvas";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

VECTORGFX::TGlyphOutlineFontPtr
CDiagramCanvas::GetDefaultFont( void )
{GUCEF_TRACE;

    VECTORGFX::CGlyphOutlineRegistry& registry = VECTORGFX::CGfxGlobal::Instance()->GetGlyphOutlineRegistry();
    VECTORGFX::TGlyphOutlineFontPtr font = registry.FindFont( DefaultFontName );
    if ( !font.IsNULL() )
        return font;
    CORE::CDynamicBuffer data;
    if ( registry.HasExtractors() && VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, CGuiGlobal::DefaultUiFontPath, "rb" ) )
    {
        font = registry.OpenFont( data );
        if ( !font.IsNULL() )
            registry.RegisterFont( DefaultFontName, font );
    }
    if ( font.IsNULL() )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DiagramCanvas: There is no outline font, so diagrams have no texts: load a plugin that reads font outlines and mount the data of gucefGUI" );
    return font;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::SetBoard( VECTORGFX::CBoardController* board )
{GUCEF_TRACE;

    if ( m_board == board )
        return;
    CloseTextField( false );
    EndTransition();
    m_board = board;
    if ( GUCEF_NULL != m_drawings )
        m_drawings->Clear();
    if ( GUCEF_NULL != m_board )
    {
        if ( m_board->GetContext().GetFont().IsNULL() )
            m_board->GetContext().SetFont( GetDefaultFont() );
        if ( GUCEF_NULL == m_board->GetActiveTool() )
            m_board->RegisterBuiltInTools();
        VECTORGFX::CBoardTextTool* tool = GetTextTool();
        m_textSession = GUCEF_NULL != tool ? tool->GetSession() : 0;
        m_reportedSelection = m_board->GetView().GetSelection().GetRevision();
        m_reportedRevision = 0;
    }
    m_dirty = true;
    UpdateViewSize();
}

/*-------------------------------------------------------------------------*/

VECTORGFX::CBoardController*
CDiagramCanvas::GetBoard( void ) const
{GUCEF_TRACE;

    return m_board;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::FitAll( void )
{GUCEF_TRACE;

    UpdateViewSize();
    m_fitWhenPlaced = GetRect().IsEmpty();
    if ( GUCEF_NULL != m_board && !m_fitWhenPlaced )
        m_board->FitAll();
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::FitSelection( void )
{GUCEF_TRACE;

    UpdateViewSize();
    if ( GUCEF_NULL != m_board )
        m_board->FitSelection();
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::GoTo( UInt64 elementId )
{GUCEF_TRACE;

    UpdateViewSize();
    return GUCEF_NULL != m_board && m_board->GoTo( elementId );
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::SetFollowActive( bool follow )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_board )
        m_board->SetFollowing( follow );
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::Refresh( void )
{GUCEF_TRACE;

    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::SetTheme( const CORE::CDataNode& theme )
{GUCEF_TRACE;

    m_options.SetTheme( theme );
    if ( GUCEF_NULL != m_drawings )
        m_drawings->Clear();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

const VECTORGFX::CBoardDrawingOptions&
CDiagramCanvas::GetDrawingOptions( void ) const
{GUCEF_TRACE;

    return m_options;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::SetGridVisible( bool visible )
{GUCEF_TRACE;

    m_dirty = m_dirty || m_showGrid != visible;
    m_showGrid = visible;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::IsGridVisible( void ) const
{GUCEF_TRACE;

    return m_showGrid;
}

/*-------------------------------------------------------------------------*/

const VECTORGFX::CBoardPlace&
CDiagramCanvas::GetActivatedPlace( void ) const
{GUCEF_TRACE;

    return m_activated;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::GetSearchRequest( VECTORGFX::CBoardPlace& place, VECTORGFX::CBoardConnectorEnd& end, bool& endIsSource ) const
{GUCEF_TRACE;

    place = m_searchPlace;
    end = m_searchEnd;
    endIsSource = m_searchEndIsSource;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::GetMenuPosition( Int32& x, Int32& y ) const
{GUCEF_TRACE;

    x = m_menuX;
    y = m_menuY;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::IsEditingText( void ) const
{GUCEF_TRACE;

    return m_isEditing;
}

/*-------------------------------------------------------------------------*/

CTextEditor*
CDiagramCanvas::GetTextField( void ) const
{GUCEF_TRACE;

    return m_textField;
}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramCanvas::GetPaintCount( void ) const
{GUCEF_TRACE;

    return m_paintCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramCanvas::GetOverlayPaintCount( void ) const
{GUCEF_TRACE;

    return m_overlayPaintCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramCanvas::GetMadeDrawingCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_drawings ? m_drawings->GetMadeCount() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::HasPendingDrawings( void ) const
{GUCEF_TRACE;

    return m_hasPending;
}

/*-------------------------------------------------------------------------*/

VECTORGFX::CBoardTextTool*
CDiagramCanvas::GetTextTool( void ) const
{GUCEF_TRACE;

    // a tool that takes the id of the built in one derives from it
    return GUCEF_NULL != m_board ? static_cast< VECTORGFX::CBoardTextTool* >( m_board->FindTool( VECTORGFX::CBoardTextTool::ToolId ) ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::UpdateViewSize( void )
{GUCEF_TRACE;

    const CRect& area = GetRect();
    if ( GUCEF_NULL == m_board || area.IsEmpty() )
        return;
    VECTORGFX::CSceneViewport& viewport = m_board->GetView().GetViewport();
    if ( viewport.GetViewWidth() != (UInt32) area.width || viewport.GetViewHeight() != (UInt32) area.height )
        viewport.SetViewSize( (UInt32) area.width, (UInt32) area.height );
    if ( m_fitWhenPlaced )
    {
        m_fitWhenPlaced = false;
        m_board->FitAll();
    }
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::HasBoardChanged( void ) const
{GUCEF_TRACE;

    const VECTORGFX::CBoardViewState& view = m_board->GetView();
    return m_dirty || m_hasPending || m_paintedArea.width != GetRect().width || m_paintedArea.height != GetRect().height ||
           m_paintedX != view.GetViewport().GetOriginX() || m_paintedY != view.GetViewport().GetOriginY() || m_paintedZoom != view.GetViewport().GetZoom() ||
           m_paintedSelection != view.GetSelection().GetRevision() || m_paintedFolding != view.GetFolding().GetRevision() || m_paintedRevision != m_board->GetRevision();
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::HasOverlayChanged( UInt64 timeInMs ) const
{GUCEF_TRACE;

    // one more after the last frame of a fading state, for the picture without it
    const VECTORGFX::CBoardOverlayState& overlay = m_board->GetOverlay();
    return m_paintedOverlay != overlay.GetRevision() || m_paintedFading || overlay.IsFading( timeInMs );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::NeedsUpdate( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board )
        return m_dirty;
    if ( m_transitionLeft > 0 || GUCEF_NULL != m_board->GetContext().GetStateSource() || m_board->GetOverlay().HasPending() || m_reportedSelection != m_board->GetView().GetSelection().GetRevision() )
        return true;
    const VECTORGFX::CBoardTextTool* tool = GetTextTool();
    return ( GUCEF_NULL != tool && tool->GetSession() != m_textSession ) || HasBoardChanged() || HasOverlayChanged( GetTimeNow() );
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::OnUpdate( UInt32 deltaInMs )
{GUCEF_TRACE;

    CDrawSurface::OnUpdate( deltaInMs );
    const CRect area( 0, 0, GetRect().width, GetRect().height );   // the commands of a surface count from its corner
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context || area.IsEmpty() )
        return;
    if ( GUCEF_NULL == m_board )
    {
        Clear();
        FillRect( area, CColour( 23, 26, 32, 255 ) );
        Commit();
        m_dirty = false;
        return;
    }
    if ( GUCEF_NULL == m_drawings )
    {
        m_drawings = GUCEF_NEW CDiagramDrawingCache( *context );
        if ( context->GetVectorMeshBudget() < CDiagramCanvasLimits::GetMeshCacheSize() )
            context->SetVectorMeshBudget( CDiagramCanvasLimits::GetMeshCacheSize() );
    }
    UpdateViewSize();
    UpdateTransition( deltaInMs );
    m_board->PollStates();
    ReportChanges();
    if ( GUCEF_NULL == m_board )
        return;
    UpdateTextField();

    const UInt64 now = GetTimeNow();
    const bool boardChanged = HasBoardChanged();
    if ( !boardChanged && !HasOverlayChanged( now ) )
        return;
    const VECTORGFX::CBoardViewState& view = m_board->GetView();
    m_drawings->BeginFrame( CDiagramCanvasLimits::GetMaxNewMeshesPerFrame() );
    if ( boardChanged )
    {
        Clear();
        ++m_paintCount;
        m_hasPending = CDiagramCanvasPainter::Paint( *m_board, *m_drawings, area, m_options, m_showGrid, *this ) > 0;
        m_dirty = false;
        m_paintedArea = area;
        m_paintedX = view.GetViewport().GetOriginX();
        m_paintedY = view.GetViewport().GetOriginY();
        m_paintedZoom = view.GetViewport().GetZoom();
        m_paintedSelection = view.GetSelection().GetRevision();
        m_paintedFolding = view.GetFolding().GetRevision();
        m_paintedRevision = m_board->GetRevision();
    }
    BeginOverlay();
    ++m_overlayPaintCount;
    CDiagramCanvasPainter::PaintOverlay( *m_board, *m_drawings, area, m_options, now, *this );
    m_paintedOverlay = m_board->GetOverlay().GetRevision();
    m_paintedFading = m_board->GetOverlay().IsFading( now );
    if ( boardChanged )
    {
        Commit();
        m_drawings->EndFrame();
    }
    else
    {
        CommitOverlay();
    }
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::ReportChanges( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board )
        return;
    if ( !m_board->GetMessage().IsNULLOrEmpty() )
    {
        CORE::TCloneableString message( m_board->GetMessage() );
        m_board->SetMessage( CString() );
        NotifyObservers( MessageEvent, &message );
    }
    if ( GUCEF_NULL != m_board && m_reportedSelection != m_board->GetView().GetSelection().GetRevision() )
    {
        m_reportedSelection = m_board->GetView().GetSelection().GetRevision();
        NotifyObservers( SelectionChangedEvent );
    }
    while ( GUCEF_NULL != m_board && m_board->TakeActivation( m_activated ) )
    {
        CORE::TCloneableUInt64 elementId( m_activated.GetElementId() );
        NotifyObservers( PlaceActivatedEvent, &elementId );
    }
    if ( GUCEF_NULL != m_board && m_board->TakeSearchRequest( m_searchPlace, m_searchEnd, m_searchEndIsSource ) )
        NotifyObservers( SearchRequestedEvent );
    if ( GUCEF_NULL == m_board )
        return;
    const UInt64 revision = m_board->GetRevision() + m_board->GetView().GetFolding().GetRevision();
    const CString tool = GUCEF_NULL != m_board->GetActiveTool() ? m_board->GetActiveTool()->GetId() : CString();
    if ( revision != m_reportedRevision || tool != m_reportedTool )
    {
        m_reportedRevision = revision;
        m_reportedTool = tool;
        NotifyObservers( BoardChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::HandlePointer( const CORE::CEvent& eventId, const CPointerEventData& pointer )
{GUCEF_TRACE;

    VECTORGFX::CBoardInputEvent event;
    event.SetX( pointer.x - GetRect().left );
    event.SetY( pointer.y - GetRect().top );
    event.SetButton( GetPointerButton( pointer.button ) );
    SetModifiers( event, pointer.modifiers );
    if ( MouseMoveEvent == eventId )
        event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_POINTER_MOVE );
    else
    if ( MouseDownEvent == eventId )
        event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_POINTER_DOWN );
    else
    if ( MouseUpEvent == eventId )
        event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_POINTER_UP );
    else
        event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_DOUBLE_CLICK );

    if ( MOUSEBUTTON_RIGHT == pointer.button )
    {
        if ( MouseDownEvent != eventId )
            return true;
        // a gesture that runs ends; what the menu is about is selected, unless it is part of the selection
        VECTORGFX::CBoardInputEvent cancel;
        cancel.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_CANCEL );
        m_board->HandleEvent( cancel );
        VECTORGFX::CBoardPlace place;
        VECTORGFX::CBoardSelection& selection = m_board->GetView().GetSelection();
        if ( m_board->HitTest( event.GetX(), event.GetY(), place ) && VECTORGFX::BOARDPLACEKIND_EMPTY != place.GetKind() && 0 != place.GetElementId() )
        {
            if ( !selection.Contains( place.GetElementId() ) )
                selection.Set( place.GetElementId() );
        }
        else
            selection.Clear();
        event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_POINTER_MOVE );
        event.SetButton( VECTORGFX::BOARDPOINTERBUTTON_NONE );
        m_board->HandleEvent( event );
        ReportChanges();
        m_menuX = pointer.x;
        m_menuY = pointer.y;
        NotifyObservers( MenuRequestedEvent );
        return true;
    }
    m_board->HandleEvent( event );
    ReportChanges();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::HandleKey( const CKeyEventData& key, bool isDown )
{GUCEF_TRACE;

    VECTORGFX::CBoardInputEvent event;
    event.SetType( isDown ? VECTORGFX::BOARDINPUTEVENTTYPE_KEY_DOWN : VECTORGFX::BOARDINPUTEVENTTYPE_KEY_UP );
    SetModifiers( event, key.modifiers );
    if ( isDown && event.IsControlDown() && !event.IsAltDown() )
    {
        if ( INPUT::KEYCODE_C == key.keyCode )
            return RunAction( "copy" );
        if ( INPUT::KEYCODE_X == key.keyCode )
            return RunAction( "cut" );
        if ( INPUT::KEYCODE_V == key.keyCode )
            return RunAction( "paste" );
    }
    if ( INPUT::KEYCODE_APPS == key.keyCode && isDown )
    {
        VECTORGFX::CSceneRect bounds;
        Float64 x = GetRect().width * 0.5;
        Float64 y = GetRect().height * 0.5;
        if ( m_board->GetContentBounds( true, bounds ) )
            m_board->GetView().GetViewport().ToView( bounds.GetX() + bounds.GetWidth() * 0.5, bounds.GetY() + bounds.GetHeight() * 0.5, x, y );
        m_menuX = GetRect().left + (Int32) x;
        m_menuY = GetRect().top + (Int32) y;
        NotifyObservers( MenuRequestedEvent );
        return true;
    }
    const char* name = GetKeyName( key.keyCode );
    if ( GUCEF_NULL == name )
        return false;
    event.SetKey( name );
    const bool used = m_board->HandleEvent( event );
    ReportChanges();
    return used && isDown;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::PressKey( const char* key, bool control, bool shift )
{GUCEF_TRACE;

    VECTORGFX::CBoardInputEvent event;
    event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_KEY_DOWN );
    event.SetKey( key );
    event.SetIsControlDown( control );
    event.SetIsShiftDown( shift );
    return m_board->HandleEvent( event );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board )
        return CDrawSurface::OnDefaultAction( eventId, eventData );
    UpdateViewSize();
    if ( MouseMoveEvent != eventId )
        EndTransition();
    if ( MouseMoveEvent == eventId || MouseDownEvent == eventId || MouseUpEvent == eventId || MouseDoubleClickEvent == eventId )
        return HandlePointer( eventId, static_cast< const CPointerEventData& >( eventData ) );
    if ( MouseWheelEvent == eventId )
    {
        const CWheelEventData& wheel = static_cast< const CWheelEventData& >( eventData );
        VECTORGFX::CBoardInputEvent event;
        event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_WHEEL );
        event.SetX( wheel.x - GetRect().left );
        event.SetY( wheel.y - GetRect().top );
        SetModifiers( event, wheel.modifiers );
        event.SetWheel( wheel.delta );
        if ( !event.IsShiftDown() )
            event.SetWheel( event.GetWheel() * ( VECTORGFX::CSceneViewport::StepsPerDoubling / (Int32) CDiagramCanvasLimits::GetZoomStepsPerDoubling() ) );
        return m_board->HandleEvent( event );
    }
    if ( KeyDownEvent == eventId )
    {
        if ( HandleKey( static_cast< const CKeyEventData& >( eventData ), true ) )
            return true;
        NotifyObservers( UnusedKeyEvent, &eventData );
        return eventData.handled;
    }
    if ( MouseCaptureLostEvent == eventId || KeyboardFocusLostEvent == eventId )
    {
        VECTORGFX::CBoardInputEvent event;
        if ( MouseCaptureLostEvent == eventId )
        {
            event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_CANCEL );
            m_board->HandleEvent( event );
        }
        // the release of the key goes to another widget
        event.SetType( VECTORGFX::BOARDINPUTEVENTTYPE_KEY_UP );
        event.SetKey( "Space" );
        m_board->HandleEvent( event );
        return true;
    }
    return CDrawSurface::OnDefaultAction( eventId, eventData );
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::OnKeyUp( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CKeyEventData* key = static_cast< const CKeyEventData* >( CRoutedEventData::FromCloneable( eventData ) );
    if ( GUCEF_NULL != m_board && GUCEF_NULL != key && key->source == this )
        HandleKey( *key, false );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::Propose( const VECTORGFX::CSceneOperation& batch, bool selectNew )
{GUCEF_TRACE;

    VECTORGFX::CBoardChangeOutcome outcome;
    const bool done = selectNew ? m_board->ProposeAndSelect( batch, outcome ) : m_board->Propose( batch, outcome );
    ReportChanges();
    return done;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::CopySelection( bool cut )
{GUCEF_TRACE;

    CString text;
    if ( !VECTORGFX::CBoardCommands::Copy( *m_board, text ) )
        return false;
    if ( !CSecretInput::WriteClipboardText( text ) )
    {
        m_board->SetMessage( "The clipboard is not available" );
        ReportChanges();
        return false;
    }
    VECTORGFX::CSceneOperation batch;
    return !cut || ( VECTORGFX::CBoardCommands::MakeDelete( *m_board, batch ) && Propose( batch, false ) );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::Paste( void )
{GUCEF_TRACE;

    CString text;
    if ( !CSecretInput::ReadClipboardText( text ) )
        return false;
    Float64 x = 0.0;
    Float64 y = 0.0;
    m_board->GetPointer( x, y );
    if ( x < 0.0 || y < 0.0 || x >= GetRect().width || y >= GetRect().height )
    {
        x = GetRect().width * 0.5;
        y = GetRect().height * 0.5;
    }
    VECTORGFX::CBoardPlace place;
    if ( !m_board->HitTest( x, y, place ) )
        place.SetKind( VECTORGFX::BOARDPLACEKIND_EMPTY );
    Float64 sceneX = 0.0;
    Float64 sceneY = 0.0;
    m_board->GetView().GetViewport().ToScene( x, y, sceneX, sceneY );
    place.SetX( sceneX );
    place.SetY( sceneY );
    if ( VECTORGFX::BOARDPLACEKIND_EMPTY == place.GetKind() && 0 != m_board->GetView().GetSelection().GetPrimary() )
    {
        // rows go to the selected node
        place.SetKind( VECTORGFX::BOARDPLACEKIND_ELEMENT );
        place.SetElementId( m_board->GetView().GetSelection().GetPrimary() );
    }
    VECTORGFX::CSceneOperation batch;
    CString reason;
    if ( VECTORGFX::CBoardCommands::MakePaste( *m_board, text, place, batch, reason ) )
        return Propose( batch, true );
    m_board->SetMessage( reason.IsNULLOrEmpty() ? CString( "This cannot be pasted here" ) : reason );
    ReportChanges();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::RunLayout( const CString& actionId )
{GUCEF_TRACE;

    VECTORGFX::CBoardLayoutRequest request;
    request.SetKind( actionId == "treeRight" || actionId == "treeDown" ? VECTORGFX::BOARDLAYOUTKIND_TREE : VECTORGFX::BOARDLAYOUTKIND_LAYERED );
    request.SetDirection( actionId == "layoutDown" || actionId == "treeDown" ? VECTORGFX::BOARDLAYOUTDIRECTION_DOWN : VECTORGFX::BOARDLAYOUTDIRECTION_RIGHT );
    GUCEF::vector< UInt64 > selected;
    VECTORGFX::CBoardCommands::GetTopSelection( *m_board, selected );
    if ( selected.size() > 1 )
        request.GetElementIds().insert( selected.begin(), selected.end() );
    request.SetAnchorElementId( m_board->GetView().GetSelection().GetPrimary() );
    VECTORGFX::TBoardOffsetMap before;
    const VECTORGFX::CSceneViewport& viewport = m_board->GetView().GetViewport();
    const VECTORGFX::CSceneDocument& document = *m_board->GetContext().GetDocument();
    if ( m_transitionTime > 0 )
    {
        GUCEF::vector< UInt64 > ids;
        document.GetElementIds( ids );
        for ( size_t i=0; i<ids.size(); ++i )
        {
            const VECTORGFX::CSceneElement& element = *document.FindElement( ids[ i ] );
            Float64 x = 0.0;
            Float64 y = 0.0;
            if ( m_board->GetContext().IsGraphNode( element ) && document.GetAbsolutePosition( ids[ i ], x, y ) )
                before[ ids[ i ] ] = VECTORGFX::CVector2D( x - viewport.GetOriginX(), y - viewport.GetOriginY() );
        }
    }
    VECTORGFX::CBoardChangeOutcome outcome;
    const bool done = m_board->Layout( request, outcome );
    if ( outcome.IsApplied() )
    {
        m_transitionOffsets.clear();
        for ( VECTORGFX::TBoardOffsetMap::const_iterator i = before.begin(); i != before.end(); ++i )
        {
            Float64 x = 0.0;
            Float64 y = 0.0;
            if ( !document.GetAbsolutePosition( (*i).first, x, y ) )
                continue;
            const VECTORGFX::CVector2D offset( (*i).second.x - x + viewport.GetOriginX(), (*i).second.y - y + viewport.GetOriginY() );
            if ( fabs( offset.x ) > 0.5 || fabs( offset.y ) > 0.5 )
                m_transitionOffsets[ (*i).first ] = offset;
        }
        m_transitionLeft = m_transitionOffsets.empty() ? 0 : m_transitionTime;
        UpdateTransition( 0 );
    }
    ReportChanges();
    return done;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::UpdateTransition( UInt32 deltaInMs )
{GUCEF_TRACE;

    if ( 0 == m_transitionLeft || GUCEF_NULL == m_board )
        return;
    if ( deltaInMs >= m_transitionLeft )
    {
        EndTransition();
        return;
    }
    m_transitionLeft -= deltaInMs;

    // fast at first, slow at the end
    const Float64 part = (Float64) m_transitionLeft / m_transitionTime;
    VECTORGFX::TBoardOffsetMap offsets( m_transitionOffsets );
    for ( VECTORGFX::TBoardOffsetMap::iterator i = offsets.begin(); i != offsets.end(); ++i )
        (*i).second = VECTORGFX::CVector2D( (*i).second.x * part * part, (*i).second.y * part * part );
    m_board->SetPreviewOffsets( offsets );
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::EndTransition( void )
{GUCEF_TRACE;

    if ( 0 == m_transitionLeft )
        return;
    m_transitionLeft = 0;
    m_transitionOffsets.clear();
    if ( GUCEF_NULL != m_board )
        m_board->SetPreviewOffsets( m_transitionOffsets );
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::SetLayoutTransition( UInt32 timeInMs )
{GUCEF_TRACE;

    EndTransition();
    m_transitionTime = timeInMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramCanvas::GetLayoutTransition( void ) const
{GUCEF_TRACE;

    return m_transitionTime;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::IsActionOn( const CString& actionId ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board )
        return false;
    if ( actionId == "orderArrows" )
        return m_board->GetShowOrderArrows();
    if ( actionId == "follow" )
        return m_board->IsFollowing();
    if ( actionId == "grid" )
        return m_showGrid;
    return GUCEF_NULL != m_board->GetActiveTool() && actionId == "tool:" + m_board->GetActiveTool()->GetId();
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::IsActionAvailable( const CString& actionId ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board || GUCEF_NULL == m_board->GetContext().GetDocument() )
        return false;
    const VECTORGFX::CBoardRights& rights = m_board->GetContext().GetRights();
    const VECTORGFX::CBoardSelection& selection = m_board->GetView().GetSelection();
    const bool hasSelection = !selection.GetIds().empty();
    const bool isEmpty = 0 == m_board->GetContext().GetDocument()->GetElementCount();
    if ( actionId == "undo" )
        return m_board->CanUndo();
    if ( actionId == "redo" )
        return m_board->CanRedo();
    if ( actionId == "cut" || actionId == "delete" )
        return hasSelection && rights.CanDelete();
    if ( actionId == "copy" || actionId == "fitSelection" )
        return hasSelection;
    if ( actionId == "paste" )
        return rights.CanCreate();
    if ( actionId == "duplicate" )
        return hasSelection && rights.CanCreate();
    if ( actionId == "front" || actionId == "back" )
        return hasSelection && rights.CanEdit();
    if ( actionId == "group" || actionId.HasSubstr( "align" ) == 0 )
        return selection.GetIds().size() > 1 && rights.CanMove();
    if ( actionId == "ungroup" )
    {
        const VECTORGFX::CSceneElement* element = m_board->GetContext().GetDocument()->FindElement( selection.GetPrimary() );
        return GUCEF_NULL != element && element->GetTypeId() == VECTORGFX::CBoardElementType::Group && rights.CanMove();
    }
    if ( actionId.HasSubstr( "layout" ) == 0 || actionId.HasSubstr( "tree" ) == 0 )
        return !isEmpty && rights.CanMove();
    if ( actionId == "fold" )
        return m_board->CanFold( selection.GetPrimary() ) && !m_board->GetView().GetFolding().IsFolded( selection.GetPrimary() );
    if ( actionId == "unfold" )
        return m_board->GetView().GetFolding().IsFolded( selection.GetPrimary() );
    if ( actionId == "unfoldAll" )
        return !m_board->GetView().GetFolding().GetFolded().empty();
    if ( actionId == "earlier" || actionId == "later" )
        return rights.CanReorder() && 0 != VECTORGFX::CBoardCommands::FindNumberedConnection( *m_board, selection.GetPrimary() );
    if ( actionId == "connect" )
        return hasSelection && rights.CanConnect();
    if ( actionId == "edit" )
        return 1 == selection.GetIds().size() && rights.CanEdit();
    if ( actionId == "search" )
        return rights.CanCreate();
    if ( actionId == "selectAll" || actionId == "fitAll" )
        return !isEmpty;
    if ( actionId.HasSubstr( "tool:" ) == 0 )
    {
        const CString toolId = actionId.CutChars( 5, true );
        if ( ( toolId == "shape" || toolId == "text" ) && !rights.CanCreate() )
            return false;
        return GUCEF_NULL != m_board->FindTool( toolId ) && ( toolId != "connect" || rights.CanConnect() );
    }
    return actionId == "zoomIn" || actionId == "zoomOut" || actionId == "orderArrows" || actionId == "follow" || actionId == "grid";
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::RunAction( const CString& actionId )
{GUCEF_TRACE;

    if ( !IsActionAvailable( actionId ) )
        return false;
    UpdateViewSize();
    EndTransition();
    CloseTextField( true );
    VECTORGFX::CSceneOperation batch;
    bool done = true;
    if ( actionId == "undo" )
        done = m_board->Undo();
    else if ( actionId == "redo" )
        done = m_board->Redo();
    else if ( actionId == "cut" || actionId == "copy" )
        done = CopySelection( actionId == "cut" );
    else if ( actionId == "paste" )
        done = Paste();
    else if ( actionId == "duplicate" )
        done = PressKey( "D", true );
    else if ( actionId == "delete" )
        done = VECTORGFX::CBoardCommands::MakeDelete( *m_board, batch ) && Propose( batch, false );
    else if ( actionId == "selectAll" )
        done = PressKey( "A", true );
    else if ( actionId == "group" )
        done = VECTORGFX::CBoardCommands::MakeGroup( *m_board, batch ) && Propose( batch, true );
    else if ( actionId == "ungroup" )
        done = VECTORGFX::CBoardCommands::MakeUngroup( *m_board, batch ) && Propose( batch, false );
    else if ( actionId == "front" )
        done = VECTORGFX::CBoardCommands::MakeToFront( *m_board, batch ) && Propose( batch, false );
    else if ( actionId == "back" )
        done = VECTORGFX::CBoardCommands::MakeToBack( *m_board, batch ) && Propose( batch, false );
    else if ( actionId.HasSubstr( "align" ) == 0 )
    {
        const VECTORGFX::TBoardSide side = actionId == "alignLeft" ? VECTORGFX::BOARDSIDE_LEFT : ( actionId == "alignRight" ? VECTORGFX::BOARDSIDE_RIGHT :
                                           ( actionId == "alignTop" ? VECTORGFX::BOARDSIDE_TOP : ( actionId == "alignBottom" ? VECTORGFX::BOARDSIDE_BOTTOM : VECTORGFX::BOARDSIDE_CENTER ) ) );
        done = VECTORGFX::CBoardCommands::MakeAlign( *m_board, side, batch ) && Propose( batch, false );
    }
    else if ( actionId.HasSubstr( "layout" ) == 0 || actionId.HasSubstr( "tree" ) == 0 )
        done = RunLayout( actionId );
    else if ( actionId == "fitAll" )
        FitAll();
    else if ( actionId == "fitSelection" )
        FitSelection();
    else if ( actionId == "zoomIn" || actionId == "zoomOut" )
        done = PressKey( actionId == "zoomIn" ? "Plus" : "Minus", true );
    else if ( actionId == "fold" || actionId == "unfold" )
        m_board->SetFolded( m_board->GetView().GetSelection().GetPrimary(), actionId == "fold" );
    else if ( actionId == "unfoldAll" )
    {
        const GUCEF::set< UInt64 > folded = m_board->GetView().GetFolding().GetFolded();
        for ( GUCEF::set< UInt64 >::const_iterator i = folded.begin(); i != folded.end(); ++i )
            m_board->SetFolded( *i, false );
    }
    else if ( actionId == "earlier" || actionId == "later" )
        done = VECTORGFX::CBoardCommands::MakeReorder( *m_board, m_board->GetView().GetSelection().GetPrimary(), actionId == "earlier" ? -1 : 1, batch ) && Propose( batch, false );
    else if ( actionId == "connect" )
        done = PressKey( "L" );
    else if ( actionId == "edit" )
        done = PressKey( "F2" );
    else if ( actionId == "search" )
    {
        VECTORGFX::CBoardPlace place;
        place.SetKind( VECTORGFX::BOARDPLACEKIND_EMPTY );
        Float64 sceneX = 0.0;
        Float64 sceneY = 0.0;
        m_board->GetView().GetViewport().ToScene( GetRect().width * 0.5, GetRect().height * 0.5, sceneX, sceneY );
        place.SetX( sceneX );
        place.SetY( sceneY );
        m_board->RequestSearch( place, VECTORGFX::CBoardConnectorEnd(), true );
    }
    else if ( actionId == "orderArrows" )
        m_board->SetShowOrderArrows( !m_board->GetShowOrderArrows() );
    else if ( actionId == "follow" )
        m_board->SetFollowing( !m_board->IsFollowing() );
    else if ( actionId == "grid" )
        SetGridVisible( !m_showGrid );
    else
        done = m_board->SetActiveTool( actionId.CutChars( 5, true ) );
    ReportChanges();
    return done;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::CanDropAt( const CString& kind, const CORE::CDataNode& payload, Int32 x, Int32 y ) const
{GUCEF_TRACE;

    VECTORGFX::CBoardPlace place;
    CString reason;
    return GUCEF_NULL != m_board && GetRect().Contains( x, y ) && m_board->HitTestDrop( CString(), x - GetRect().left, y - GetRect().top, place ) && m_board->CanDrop( kind, payload, place, reason );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::DropAt( const CString& kind, const CORE::CDataNode& payload, Int32 x, Int32 y )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board || !GetRect().Contains( x, y ) )
        return false;
    UpdateViewSize();
    VECTORGFX::CBoardPlace place;
    VECTORGFX::CBoardChangeOutcome outcome;
    const bool done = m_board->HitTestDrop( CString(), x - GetRect().left, y - GetRect().top, place ) && m_board->Drop( kind, payload, place, outcome );
    ReportChanges();
    return done;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::CreateAt( const CString& typeId, Int32 x, Int32 y )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board || GUCEF_NULL == m_board->GetContext().GetDocument() || !GetRect().Contains( x, y ) )
        return false;
    UpdateViewSize();
    VECTORGFX::CBoardPlace place;
    if ( !m_board->HitTestDrop( typeId, x - GetRect().left, y - GetRect().top, place ) )
        return false;
    VECTORGFX::CSceneOperation batch;
    UInt64 elementId = 0;
    if ( !VECTORGFX::CBoardCommands::MakeCreate( *m_board, typeId, place, elementId, batch ) )
    {
        m_board->SetMessage( "This cannot be made here" );
        ReportChanges();
        return false;
    }
    if ( VECTORGFX::BOARDPLACEKIND_CONNECTOR == place.GetKind() )
    {
        // the node goes into the connection when it has the ports for it
        const VECTORGFX::CSceneOperation* made = VECTORGFX::SCENEOPERATIONTYPE_BATCH == batch.GetType() && !batch.GetOperations().empty() ? &batch.GetOperations().front() : &batch;
        VECTORGFX::CSceneOperation insertion;
        if ( !made->GetElements().empty() && VECTORGFX::CBoardCommands::MakeInsertIntoConnection( *m_board, place.GetElementId(), made->GetElements().front(), insertion ) )
            return Propose( insertion, true );
    }
    return Propose( batch, true );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramCanvas::CreateForSearch( const CString& typeId )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board )
        return false;
    VECTORGFX::CSceneOperation batch;
    UInt64 elementId = 0;
    const bool made = 0 != m_searchEnd.GetElementId() ? VECTORGFX::CBoardCommands::MakeCreateConnected( *m_board, typeId, m_searchPlace, m_searchEnd, m_searchEndIsSource, elementId, batch )
                                                 : VECTORGFX::CBoardCommands::MakeCreate( *m_board, typeId, m_searchPlace, elementId, batch );
    if ( made && Propose( batch, true ) )
    {
        // the connection that comes with the node is not what goes on
        if ( GUCEF_NULL != m_board->GetContext().GetDocument()->FindElement( elementId ) )
            m_board->GetView().GetSelection().Set( elementId );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::UpdateTextField( void )
{GUCEF_TRACE;

    VECTORGFX::CBoardTextTool* tool = GetTextTool();
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == tool || GUCEF_NULL == context )
        return;
    const bool isNew = tool->GetSession() != m_textSession;
    m_textSession = tool->GetSession();
    if ( !tool->IsEditing() )
    {
        if ( m_isEditing )
            CloseTextField( false );
        return;
    }
    VECTORGFX::CSceneRect rect;
    if ( !tool->GetEditRect( *m_board, rect ) )
    {
        CloseTextField( false );
        return;
    }
    if ( GUCEF_NULL == m_textField )
    {
        m_textField = CWidget::As< CTextEditor >( context->CreateWidget( CTextEditor::GetRegisteredTypeName(), "DiagramText", this ) );
        if ( GUCEF_NULL == m_textField )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DiagramCanvas: The driver has no text editor" );
            tool->Cancel();
            return;
        }
        m_textField->SetVisibility( false );
        TEventCallback keyCallback( this, &CDiagramCanvas::OnTextFieldKeyDown );
        SubscribeTo( m_textField, CWidget::KeyDownEvent, keyCallback );
        TEventCallback focusCallback( this, &CDiagramCanvas::OnTextFieldFocusLost );
        SubscribeTo( m_textField, CWidget::KeyboardFocusLostEvent, focusCallback );
    }

    const VECTORGFX::CSceneViewport& viewport = m_board->GetView().GetViewport();
    Float64 x = 0.0;
    Float64 y = 0.0;
    viewport.ToView( rect.GetX(), rect.GetY(), x, y );
    Int32 width = (Int32) ( rect.GetWidth() * viewport.GetZoom() );
    Int32 height = (Int32) ( rect.GetHeight() * viewport.GetZoom() );
    if ( isNew || !m_isEditing )
    {
        const VECTORGFX::CSceneElement* element = m_board->GetContext().GetDocument()->FindElement( tool->GetElementId() );
        const VECTORGFX::CBoardElementType* type = GUCEF_NULL != element ? m_board->GetContext().FindType( *element ) : GUCEF_NULL;
        const VECTORGFX::CScenePropertyDescriptor* property = GUCEF_NULL != type ? type->GetProperties().Find( tool->GetProperty() ) : GUCEF_NULL;
        m_isMultiLine = tool->GetProperty() == VECTORGFX::CSceneProperties::Text || ( GUCEF_NULL != property && property->GetEditor() == "multiline" );
    }
    const Int32 minWidth = tool->GetProperty() == VECTORGFX::CSceneProperties::ConnectionOrder ? 48 : 160;
    const Int32 minHeight = m_isMultiLine ? TextFieldMinHeight * 3 : TextFieldMinHeight;
    width = width > minWidth ? width : minWidth;
    height = height > minHeight ? ( m_isMultiLine || height < TextFieldMinHeight * 2 ? height : TextFieldMinHeight ) : minHeight;
    m_textField->SetPosition( CUVector( CUDim( 0.0f, (Int32) x ), CUDim( 0.0f, (Int32) y ) ) );
    m_textField->SetSize( CUVector( CUDim( 0.0f, width ), CUDim( 0.0f, height ) ) );
    if ( isNew || !m_isEditing )
    {
        m_textField->SetText( tool->GetText() );
        m_textField->SetVisibility( true );
        m_isEditing = true;
        m_textField->SetFocus();
        m_textField->SelectAll();
    }
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::CloseTextField( bool commit )
{GUCEF_TRACE;

    if ( !m_isEditing || GUCEF_NULL == m_textField )
        return;
    // hiding it takes the focus away, which comes back here
    m_isEditing = false;
    VECTORGFX::CBoardTextTool* tool = GetTextTool();
    if ( GUCEF_NULL != tool )
    {
        if ( tool->IsEditing() && ( !commit || !tool->Commit( *m_board, m_textField->GetText() ) ) )
            tool->Cancel();
        m_textSession = tool->GetSession();
    }
    const bool hadFocus = m_textField->HasFocus();
    m_textField->SetVisibility( false );
    if ( hadFocus )
        SetFocus();
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::OnTextFieldKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CKeyEventData* key = static_cast< CKeyEventData* >( CRoutedEventData::FromCloneable( eventData ) );
    if ( GUCEF_NULL == key || !m_isEditing || EVENTPHASE_TARGET != key->phase )
        return;
    if ( INPUT::KEYCODE_ESCAPE == key->keyCode )
    {
        key->handled = true;
        CloseTextField( false );
        return;
    }
    const bool isEnter = INPUT::KEYCODE_RETURN == key->keyCode || INPUT::KEYCODE_NUMPADENTER == key->keyCode;
    if ( INPUT::KEYCODE_TAB != key->keyCode && ( !isEnter || ( m_isMultiLine && 0 == ( key->modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_META ) ) ) ) )
        return;
    key->handled = true;
    VECTORGFX::CBoardTextTool* tool = GetTextTool();
    if ( GUCEF_NULL != tool && !tool->Commit( *m_board, m_textField->GetText() ) && tool->IsEditing() )
    {
        // the text is no value of the property: it stays to be changed
        ReportChanges();
        return;
    }
    CloseTextField( false );
    ReportChanges();
}

/*-------------------------------------------------------------------------*/

void
CDiagramCanvas::OnTextFieldFocusLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_isEditing )
        return;
    CloseTextField( true );
    ReportChanges();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
