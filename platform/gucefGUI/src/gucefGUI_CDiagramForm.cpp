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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#include "gucefVECTORGFX_CBoardChangeOutcome.h"
#define GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#endif /* GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#ifndef GUCEF_VECTORGFX_CSCENELAYER_H
#include "gucefVECTORGFX_CSceneLayer.h"
#define GUCEF_VECTORGFX_CSCENELAYER_H
#endif /* GUCEF_VECTORGFX_CSCENELAYER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_GUI_CDIAGRAMCANVAS_H
#include "gucefGUI_CDiagramCanvas.h"
#define GUCEF_GUI_CDIAGRAMCANVAS_H
#endif /* GUCEF_GUI_CDIAGRAMCANVAS_H ? */

#ifndef GUCEF_GUI_CDIAGRAMNODESEARCHFORM_H
#include "gucefGUI_CDiagramNodeSearchForm.h"
#define GUCEF_GUI_CDIAGRAMNODESEARCHFORM_H
#endif /* GUCEF_GUI_CDIAGRAMNODESEARCHFORM_H ? */

#ifndef GUCEF_GUI_CEDITBOX_H
#include "gucefGUI_CEditbox.h"
#define GUCEF_GUI_CEDITBOX_H
#endif /* GUCEF_GUI_CEDITBOX_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CIGUICONTEXT_H
#include "gucefGUI_CIGUIContext.h"
#define GUCEF_GUI_CIGUICONTEXT_H
#endif /* GUCEF_GUI_CIGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CPOPUPMENU_H
#include "gucefGUI_CPopupMenu.h"
#define GUCEF_GUI_CPOPUPMENU_H
#endif /* GUCEF_GUI_CPOPUPMENU_H ? */

#ifndef GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#include "gucefGUI_CPropertyInspectorForm.h"
#define GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#endif /* GUCEF_GUI_CPROPERTYINSPECTORFORM_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#include "gucefGUI_CDiagramForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Int32 ToolBarHeight = 36;
const Int32 HeadingHeight = 22;
const Int32 ButtonHeight = 26;
const Int32 MessageHeight = 22;
const Int32 ProblemsHeight = 96;

/** An aggregate, for a table */
struct SToolBarButton
{
    const char* name;
    const char* text;
    const char* tooltip;
    const char* action;   /**< of the canvas, or "menu:" and a menu */
    Int32 width;
};

const SToolBarButton ToolBarButtons[] =
{
    { "ToolSelect"  , "Select"  , "Select, move and connect"                 , "tool:select"  , 56 } ,
    { "ToolConnect" , "Connect" , "Connect elements"                         , "tool:connect" , 64 } ,
    { "ToolText"    , "Text"    , "Place a text"                             , "tool:text"    , 44 } ,
    { "Undo"        , "Undo"    , "Undo the last change (Ctrl+Z)"            , "undo"         , 48 } ,
    { "Redo"        , "Redo"    , "Do the change again (Ctrl+Y)"             , "redo"         , 48 } ,
    { "Delete"      , "Delete"  , "Delete what is selected (Delete)"         , "delete"       , 56 } ,
    { "FitAll"      , "Fit"     , "Show everything"                          , "fitAll"       , 36 } ,
    { "Edit"        , "Edit"    , "Copy, group, order and change"            , "menu:edit"    , 44 } ,
    { "Arrange"     , "Arrange" , "Align, group and lay out"                 , "menu:arrange" , 64 } ,
    { "View"        , "View"    , "Zoom, grid, folding and order arrows"     , "menu:view"    , 44 }
};
const Int32 ToolBarButtonCount = (Int32) ( sizeof( ToolBarButtons ) / sizeof( ToolBarButtons[ 0 ] ) );

/** Pairs of an action and its text; "-" is a line between two groups */
const char* const ContextMenu[] =
{
    "edit", "Edit text", "connect", "Connect", "search", "Add...", "-", "-",
    "cut", "Cut", "copy", "Copy", "paste", "Paste", "duplicate", "Duplicate", "delete", "Delete", "-", "-",
    "earlier", "Earlier", "later", "Later", "-", "-",
    "fold", "Fold", "unfold", "Unfold", "fitSelection", "Show the selection", GUCEF_NULL
};
const char* const EditMenu[] =
{
    "cut", "Cut", "copy", "Copy", "paste", "Paste", "duplicate", "Duplicate", "delete", "Delete", "selectAll", "Select all", "-", "-",
    "edit", "Edit text", "connect", "Connect", "search", "Add...", "-", "-", "earlier", "Earlier", "later", "Later", GUCEF_NULL
};
const char* const ArrangeMenu[] =
{
    "treeRight", "Tree to the right", "treeDown", "Tree downwards", "layoutRight", "Layers to the right", "layoutDown", "Layers downwards", "-", "-",
    "alignLeft", "Align left", "alignCenter", "Align centres", "alignRight", "Align right", "alignTop", "Align top", "alignBottom", "Align bottom", "-", "-",
    "group", "Group", "ungroup", "Ungroup", "front", "To the front", "back", "To the back", GUCEF_NULL
};
const char* const ViewMenu[] =
{
    "fitAll", "Show everything", "fitSelection", "Show the selection", "zoomIn", "Zoom in", "zoomOut", "Zoom out", "-", "-",
    "fold", "Fold", "unfold", "Unfold", "unfoldAll", "Unfold everything", "-", "-",
    "orderArrows", "Order arrows", "follow", "Follow the active element", "grid", "Grid", GUCEF_NULL
};

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
AddText( CORE::CDataNode& parent, const char* type, const char* name, const CString& text, const CString& position, const CString& size )
{GUCEF_TRACE;

    CORE::CDataNode* node = CFormLayout::AddWidgetNode( parent, type, name, position, size );
    CFormLayout::SetWidgetNodeProperty( *node, EWidgetProperty_Text, text );
    return node;
}

/*-------------------------------------------------------------------------*/

CString
Pixels( Int32 value )
{GUCEF_TRACE;

    return CORE::Int32ToString( value );
}

/*-------------------------------------------------------------------------*/

/** Two panes side by side or above each other; the panes are its first two nodes */
CORE::CDataNode*
AddSplitter( CORE::CDataNode& parent, const char* name, const char* orientation, const char* ratio, const CString& position, const CString& size )
{GUCEF_TRACE;

    CORE::CDataNode* splitter = CFormLayout::AddWidgetNode( parent, "Splitter", name, position, size );
    CFormLayout::SetWidgetNodeProperty( *splitter, EWidgetProperty_Orientation, orientation );
    CFormLayout::SetWidgetNodeProperty( *splitter, EWidgetProperty_SplitRatio, ratio );
    CFormLayout::SetWidgetNodeProperty( *splitter, EWidgetProperty_DefaultSplitRatio, ratio );
    CFormLayout::SetWidgetNodeProperty( *splitter, EWidgetProperty_FirstMinSize, "80" );
    CFormLayout::SetWidgetNodeProperty( *splitter, EWidgetProperty_SecondMinSize, "80" );
    return splitter;
}

/*-------------------------------------------------------------------------*/

bool
IsPair( const CString& property )
{GUCEF_TRACE;

    return property == VECTORGFX::CSceneProperties::Position || property == VECTORGFX::CSceneProperties::Size;
}

/*-------------------------------------------------------------------------*/

CPropertyRowDescriptor
MakeRow( const VECTORGFX::CScenePropertyDescriptor& property )
{GUCEF_TRACE;

    CPropertyRowDescriptor row;
    if ( property.GetEditor() == "enum" && !property.GetChoices().empty() )
        row = CPropertyRowDescriptor::Choice( property.GetChoices() );
    else
    if ( VECTORGFX::SCENEVALUETYPE_BOOLEAN == property.GetType() )
        row = CPropertyRowDescriptor::Boolean();
    else
    if ( VECTORGFX::SCENEVALUETYPE_NUMBER == property.GetType() )
        row = property.GetMaximum() > property.GetMinimum() ? CPropertyRowDescriptor::NumberInRange( property.GetMinimum(), property.GetMaximum() ) : CPropertyRowDescriptor::Number();
    else
    if ( VECTORGFX::SCENEVALUETYPE_PAIR == property.GetType() )
        row = CPropertyRowDescriptor::Vector( 2 );
    row.label = property.GetDisplayName().IsNULLOrEmpty() ? property.GetName() : property.GetDisplayName();
    row.tooltip = property.GetDescription();
    row.readOnly = property.IsReadOnly() || VECTORGFX::SCENEVALUETYPE_NODE == property.GetType();
    return row;
}

/*-------------------------------------------------------------------------*/

/** What the inspector shows of an element: the properties of its type, then the place and the size */
void
GetShownProperties( const VECTORGFX::CSceneElement& element, const VECTORGFX::CBoardElementType& type, VECTORGFX::TScenePropertyDescriptorVector& properties )
{GUCEF_TRACE;

    const VECTORGFX::TScenePropertyDescriptorVector& own = type.GetProperties().GetProperties();
    for ( size_t i=0; i<own.size(); ++i )
        if ( VECTORGFX::SCENEVALUETYPE_NODE != own[ i ].GetType() )
            properties.push_back( own[ i ] );
    for ( int i=0; i<2; ++i )
    {
        VECTORGFX::CScenePropertyDescriptor pair;
        pair.SetName( 0 == i ? VECTORGFX::CSceneProperties::Position : VECTORGFX::CSceneProperties::Size );
        pair.SetDisplayName( 0 == i ? "Position" : "Size" );
        pair.SetType( VECTORGFX::SCENEVALUETYPE_PAIR );
        if ( GUCEF_NULL != element.FindProperty( pair.GetName() ) )
            properties.push_back( pair );
    }
}

}

/*-------------------------------------------------------------------------*/

CDiagramForm::CDiagramForm( CIGUIContext* context )
    : CFormEx( context )
    , m_options()
    , m_board( GUCEF_NULL )
    , m_canvas( GUCEF_NULL )
    , m_search( GUCEF_NULL )
    , m_inspector( GUCEF_NULL )
    , m_menu( GUCEF_NULL )
    , m_menuActions()
    , m_title()
    , m_paletteWords()
    , m_paletteTypes()
    , m_paletteRow( -1 )
    , m_layerIds()
    , m_layerId( 0 )
    , m_problemIds()
    , m_inspectedId( 0 )
    , m_inspectedValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDiagramForm::~CDiagramForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    DeleteParts();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::DeleteParts( void )
{GUCEF_TRACE;

    CWidget* root = GetRootWidget();
    if ( GUCEF_NULL != m_menu && GUCEF_NULL != root && GUCEF_NULL != root->GetContext() )
        root->GetContext()->DestroyWidget( m_menu );
    m_menu = GUCEF_NULL;
    GUCEF_DELETE m_search;
    m_search = GUCEF_NULL;
    GUCEF_DELETE m_inspector;
    m_inspector = GUCEF_NULL;
    if ( GUCEF_NULL != m_canvas )
        m_canvas->SetBoard( GUCEF_NULL );
    m_canvas = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::SetOptions( const CDiagramFormOptions& options )
{GUCEF_TRACE;

    m_options = options;
}

/*-------------------------------------------------------------------------*/

const CDiagramFormOptions&
CDiagramForm::GetOptions( void ) const
{GUCEF_TRACE;

    return m_options;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramForm::Build( CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );
    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    BuildLayout( layout );
    return LoadLayout( layout ) && GUCEF_NULL != m_canvas;
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::BuildLayout( CORE::CDataNode& layout ) const
{GUCEF_TRACE;

    CORE::CDataNode* root = CFormLayout::AddWidgetNode( layout, "Panel", "DiagramForm", "0,0 0,0", "1,0 1,0" );
    Int32 top = 0;
    if ( m_options.HasToolBar() )
    {
        top = ToolBarHeight;
        CORE::CDataNode* bar = CFormLayout::AddWidgetNode( *root, "Panel", "ToolBar", "0,0 0,0", "1,0 0," + Pixels( ToolBarHeight ) );
        Int32 x = 4;
        for ( Int32 i=0; i<ToolBarButtonCount; ++i )
        {
            const SToolBarButton& button = ToolBarButtons[ i ];
            CORE::CDataNode* node = AddText( *bar, "Button", button.name, button.text, "0," + Pixels( x ) + " 0,4", "0," + Pixels( button.width ) + " 0," + Pixels( ToolBarHeight - 8 ) );
            CFormLayout::SetWidgetNodeProperty( *node, EWidgetProperty_Tooltip, button.tooltip );
            CFormLayout::SetWidgetNodeProperty( *node, EWidgetProperty_Focusable, "true" );
            x += button.width + 4;
        }
        CORE::CDataNode* title = AddText( *bar, "Label", "DocumentTitle", m_title, "0," + Pixels( x + 8 ) + " 0,8", "1," + Pixels( -x - 16 ) + " 0,20" );
        CFormLayout::SetWidgetNodeProperty( *title, EWidgetProperty_TextOverflow, "EllipsisEnd" );
    }

    const Int32 bottom = MessageHeight + ( m_options.HasProblemList() ? ProblemsHeight : 0 );
    const CString position = "0,0 0," + Pixels( top );
    const CString size = "1,0 1," + Pixels( -top - bottom );
    CORE::CDataNode* middle = root;
    CString innerPosition = position;
    CString innerSize = size;
    if ( m_options.HasPalette() )
    {
        CORE::CDataNode* splitter = AddSplitter( *middle, "PaletteSplitter", "Horizontal", "0.18", innerPosition, innerSize );
        CORE::CDataNode* pane = CFormLayout::AddWidgetNode( *splitter, "Panel", "PalettePane", "0,0 0,0", "1,0 1,0" );
        AddText( *pane, "Label", "PaletteTitle", "Elements", "0,6 0,2", "1,-12 0," + Pixels( HeadingHeight - 2 ) );
        CORE::CDataNode* words = CFormLayout::AddWidgetNode( *pane, "Editbox", "PaletteWords", "0,4 0," + Pixels( HeadingHeight ), "1,-8 0," + Pixels( ButtonHeight ) );
        CFormLayout::SetWidgetNodeProperty( *words, EWidgetProperty_Tooltip, "Shows the types with these words" );
        CORE::CDataNode* list = CFormLayout::AddWidgetNode( *pane, "Listbox", "Palette", "0,4 0," + Pixels( HeadingHeight + ButtonHeight + 4 ), "1,-8 1," + Pixels( -HeadingHeight - ButtonHeight - 8 ) );
        CFormLayout::SetWidgetNodeProperty( *list, EWidgetProperty_TextOverflow, "Ellipsis" );
        middle = splitter;
        innerPosition = "0,0 0,0";
        innerSize = "1,0 1,0";
    }
    if ( m_options.HasLayerList() || m_options.HasInspector() )
    {
        CORE::CDataNode* splitter = AddSplitter( *middle, "SideSplitter", "Horizontal", "0.7", innerPosition, innerSize );
        CFormLayout::AddWidgetNode( *splitter, CDiagramCanvas::GetRegisteredTypeName(), "Canvas", "0,0 0,0", "1,0 1,0" );
        CORE::CDataNode* side = splitter;
        if ( m_options.HasLayerList() && m_options.HasInspector() )
            side = AddSplitter( *splitter, "SidePanes", "Vertical", "0.4", "0,0 0,0", "1,0 1,0" );
        if ( m_options.HasInspector() )
        {
            CORE::CDataNode* pane = CFormLayout::AddWidgetNode( *side, "Panel", "InspectorPane", "0,0 0,0", "1,0 1,0" );
            AddText( *pane, "Label", "InspectorTitle", "Properties", "0,6 0,2", "1,-12 0," + Pixels( HeadingHeight - 2 ) );
            CFormLayout::AddWidgetNode( *pane, "Panel", "InspectorHolder", "0,4 0," + Pixels( HeadingHeight ), "1,-8 1," + Pixels( -HeadingHeight ) );
        }
        if ( m_options.HasLayerList() )
        {
            CORE::CDataNode* pane = CFormLayout::AddWidgetNode( *side, "Panel", "LayerPane", "0,0 0,0", "1,0 1,0" );
            AddText( *pane, "Label", "LayerTitle", "Layers", "0,6 0,2", "1,-12 0," + Pixels( HeadingHeight - 2 ) );
            const Int32 buttonsHeight = 2 * ButtonHeight + 8;
            CFormLayout::AddWidgetNode( *pane, "Listbox", "Layers", "0,4 0," + Pixels( HeadingHeight ), "1,-8 1," + Pixels( -HeadingHeight - buttonsHeight - 4 ) );
            const char* names[] = { "LayerAdd", "LayerShow", "LayerLock", "LayerAssign", "LayerRemove" };
            const char* texts[] = { "New", "Show/hide", "Lock", "Move here", "Remove" };
            const char* tooltips[] = { "Makes a layer", "Shows or hides the layer", "Locks or unlocks the layer", "Puts what is selected on the canvas on the layer, or takes it off when it is there", "Removes the layer; what is on it stays" };
            const char* lefts[] = { "0,4", "0.3,2", "0.7,2", "0,4", "0.5,2" };
            const char* widths[] = { "0.3,-4", "0.4,-2", "0.3,-6", "0.5,-4", "0.5,-6" };
            for ( int i=0; i<5; ++i )
            {
                CORE::CDataNode* button = AddText( *pane, "Button", names[ i ], texts[ i ], CString( lefts[ i ] ) + " 1," + Pixels( i < 3 ? -buttonsHeight : -ButtonHeight - 4 ), CString( widths[ i ] ) + " 0," + Pixels( ButtonHeight ) );
                CFormLayout::SetWidgetNodeProperty( *button, EWidgetProperty_Tooltip, tooltips[ i ] );
            }
        }
    }
    else
        CFormLayout::AddWidgetNode( *middle, CDiagramCanvas::GetRegisteredTypeName(), "Canvas", innerPosition, innerSize );

    CORE::CDataNode* message = AddText( *root, "Label", "Message", CString(), "0,6 1," + Pixels( 2 - bottom ), "1,-12 0," + Pixels( MessageHeight - 2 ) );
    CFormLayout::SetWidgetNodeProperty( *message, EWidgetProperty_TextOverflow, "EllipsisEnd" );
    if ( m_options.HasProblemList() )
    {
        CORE::CDataNode* problems = CFormLayout::AddWidgetNode( *root, "Listbox", "Problems", "0,4 1," + Pixels( MessageHeight - bottom ), "1,-8 0," + Pixels( ProblemsHeight - 4 ) );
        CFormLayout::SetWidgetNodeProperty( *problems, EWidgetProperty_TextOverflow, "Ellipsis" );
    }
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnPreLayoutLoad( void )
{GUCEF_TRACE;

    DeleteParts();
    CFormEx::OnPreLayoutLoad();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::Observe( const char* widgetName, const CORE::CEvent& eventId, TEventMethod method )
{GUCEF_TRACE;

    CWidget* widget = GetWidget( widgetName );
    if ( GUCEF_NULL == widget )
        return;
    TEventCallback callback( this, method );
    SubscribeTo( widget, eventId, callback );
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CFormEx::OnPostLayoutLoad();
    m_canvas = GetWidgetAs< CDiagramCanvas >( "Canvas" );
    if ( GUCEF_NULL == m_canvas )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CDiagramForm: The canvas could not be made" );
        return;
    }
    Observe( "Canvas", CWidget::MouseDownEvent, &CDiagramForm::OnCanvasInput );
    Observe( "Canvas", CWidget::KeyDownEvent, &CDiagramForm::OnCanvasInput );
    Observe( "Canvas", CDiagramCanvas::SelectionChangedEvent, &CDiagramForm::OnCanvasSelection );
    Observe( "Canvas", CDiagramCanvas::BoardChangedEvent, &CDiagramForm::OnCanvasChanged );
    Observe( "Canvas", CDiagramCanvas::MessageEvent, &CDiagramForm::OnCanvasMessage );
    Observe( "Canvas", CDiagramCanvas::SearchRequestedEvent, &CDiagramForm::OnCanvasSearch );
    Observe( "Canvas", CDiagramCanvas::MenuRequestedEvent, &CDiagramForm::OnCanvasMenu );

    for ( Int32 i=0; i<ToolBarButtonCount; ++i )
        Observe( ToolBarButtons[ i ].name, CWidget::ActivatedEvent, &CDiagramForm::OnToolBarButton );
    Observe( "PaletteWords", CEditbox::TextChangedEvent, &CDiagramForm::OnPaletteWords );
    Observe( "Palette", CWidget::MouseDownEvent, &CDiagramForm::OnPalettePointer );
    Observe( "Palette", CWidget::MouseUpEvent, &CDiagramForm::OnPalettePointer );
    Observe( "Palette", CWidget::ItemActivatedEvent, &CDiagramForm::OnPaletteActivated );
    Observe( "Layers", CListbox::SelectionChangedEvent, &CDiagramForm::OnLayerSelected );
    Observe( "LayerAdd", CWidget::ActivatedEvent, &CDiagramForm::OnLayerButton );
    Observe( "LayerShow", CWidget::ActivatedEvent, &CDiagramForm::OnLayerButton );
    Observe( "LayerLock", CWidget::ActivatedEvent, &CDiagramForm::OnLayerButton );
    Observe( "LayerAssign", CWidget::ActivatedEvent, &CDiagramForm::OnLayerButton );
    Observe( "LayerRemove", CWidget::ActivatedEvent, &CDiagramForm::OnLayerButton );
    Observe( "Problems", CWidget::ItemActivatedEvent, &CDiagramForm::OnProblemActivated );

    CWidget* holder = GetWidget( "InspectorHolder" );
    if ( GUCEF_NULL != holder )
    {
        m_inspector = GUCEF_NEW CPropertyInspectorForm( GetContext() );
        if ( m_inspector->Build( holder ) )
        {
            // every change goes to the document at once
            const char* unused[] = { "Apply", "Revert" };
            for ( int i=0; i<2; ++i )
                if ( GUCEF_NULL != m_inspector->GetWidget( unused[ i ] ) )
                    m_inspector->GetWidget( unused[ i ] )->SetVisibility( false );
            CWidget* rows = m_inspector->GetWidget( "Properties" );
            if ( GUCEF_NULL != rows )
                rows->SetSize( CUVector( CUDim( 1.0f, 0 ), CUDim( 1.0f, -4 ) ) );
            TEventCallback callback( this, &CDiagramForm::OnPropertyChanged );
            SubscribeTo( m_inspector, CPropertyInspectorForm::PropertyChangedEvent, callback );
        }
    }
    m_search = GUCEF_NEW CDiagramNodeSearchForm( GetContext() );
    if ( m_search->Build( GetRootWidget() ) )
    {
        TEventCallback callback( this, &CDiagramForm::OnTypeChosen );
        SubscribeTo( m_search, CDiagramNodeSearchForm::TypeChosenEvent, callback );
    }
    m_canvas->SetBoard( m_board );
    RefreshPalette();
    UpdateAll();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::SetBoard( VECTORGFX::CBoardController* board )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_search )
        m_search->Close();
    m_board = board;
    m_layerId = 0;
    if ( GUCEF_NULL == m_canvas )
        return;
    m_canvas->SetBoard( board );
    RefreshPalette();
    UpdateAll();
}

/*-------------------------------------------------------------------------*/

CDiagramCanvas*
CDiagramForm::GetCanvas( void ) const
{GUCEF_TRACE;

    return m_canvas;
}

/*-------------------------------------------------------------------------*/

CPropertyInspectorForm*
CDiagramForm::GetInspector( void ) const
{GUCEF_TRACE;

    return m_inspector;
}

/*-------------------------------------------------------------------------*/

CDiagramNodeSearchForm*
CDiagramForm::GetNodeSearch( void ) const
{GUCEF_TRACE;

    return m_search;
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::SetDocumentTitle( const CString& title )
{GUCEF_TRACE;

    m_title = title;
    CWidget* label = GetWidget( "DocumentTitle" );
    if ( GUCEF_NULL != label )
        label->SetProperty( EWidgetProperty_Text, title );
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::SetMessage( const CString& message )
{GUCEF_TRACE;

    CWidget* label = GetWidget( "Message" );
    if ( GUCEF_NULL != label )
        label->SetProperty( EWidgetProperty_Text, message );
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::SetPaletteWords( const CString& words )
{GUCEF_TRACE;

    CEditbox* field = GetWidgetAs< CEditbox >( "PaletteWords" );
    if ( GUCEF_NULL != field )
        field->SetText( words );
    RefreshPalette();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::RefreshPalette( void )
{GUCEF_TRACE;

    CEditbox* field = GetWidgetAs< CEditbox >( "PaletteWords" );
    CListbox* list = GetWidgetAs< CListbox >( "Palette" );
    if ( GUCEF_NULL == field || GUCEF_NULL == list )
        return;
    m_paletteTypes.clear();
    m_paletteRow = -1;
    CListbox::TStringVector names;
    GUCEF::vector< Int32 > headings;
    if ( GUCEF_NULL != m_board )
    {
        // the types of a category below its name, in the order in which the categories come
        const VECTORGFX::CBoardElementTypeRegistry& registry = m_board->GetContext().GetElementTypes();
        CString::StringVector typeIds;
        registry.Search( field->GetText(), typeIds );
        CString::StringVector categories;
        for ( size_t i=0; i<typeIds.size(); ++i )
        {
            const VECTORGFX::CBoardElementType* type = registry.Find( typeIds[ i ] );
            bool isKnown = GUCEF_NULL == type;
            for ( size_t k=0; k<categories.size() && !isKnown; ++k )
                isKnown = categories[ k ] == type->GetCategory();
            if ( !isKnown )
                categories.push_back( type->GetCategory() );
        }
        for ( size_t k=0; k<categories.size(); ++k )
        {
            if ( categories.size() > 1 || !categories[ k ].IsNULLOrEmpty() )
            {
                headings.push_back( (Int32) names.size() );
                names.push_back( categories[ k ].IsNULLOrEmpty() ? CString( "Other" ) : categories[ k ] );
                m_paletteTypes.push_back( CString() );
            }
            for ( size_t i=0; i<typeIds.size(); ++i )
            {
                const VECTORGFX::CBoardElementType* type = registry.Find( typeIds[ i ] );
                if ( GUCEF_NULL == type || type->GetCategory() != categories[ k ] )
                    continue;
                names.push_back( "  " + ( type->GetName().IsNULLOrEmpty() ? type->GetId() : type->GetName() ) );
                m_paletteTypes.push_back( type->GetId() );
            }
        }
    }
    list->SetItems( names );
    list->SetIntListProperty( EWidgetProperty_DisabledItems, headings );
    list->SetSelectedIndex( -1 );
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::UpdateAll( void )
{GUCEF_TRACE;

    UpdateToolBar();
    UpdateLayers();
    UpdateInspector();
    UpdateProblems();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::UpdateToolBar( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_canvas )
        return;
    for ( Int32 i=0; i<ToolBarButtonCount; ++i )
    {
        const SToolBarButton& button = ToolBarButtons[ i ];
        CWidget* widget = GetWidget( button.name );
        if ( GUCEF_NULL == widget )
            continue;
        const CString action( button.action );
        const bool isMenu = action.HasSubstr( "menu:" ) == 0;
        widget->SetBoolProperty( EWidgetProperty_Enabled, GUCEF_NULL != m_board && ( isMenu || m_canvas->IsActionAvailable( action ) ) );
        if ( action.HasSubstr( "tool:" ) == 0 )
            widget->SetProperty( EWidgetProperty_StyleClass, m_canvas->IsActionOn( action ) ? "Primary" : "" );
        if ( GUCEF_NULL != m_board && ( action == "undo" || action == "redo" ) )
        {
            const CString text = action == "undo" ? m_board->GetUndoText() : m_board->GetRedoText();
            widget->SetProperty( EWidgetProperty_Tooltip, text.IsNULLOrEmpty() ? CString( button.tooltip ) : CString( button.tooltip ) + ": " + text );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::UpdateLayers( void )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Layers" );
    if ( GUCEF_NULL == list )
        return;
    VECTORGFX::TSceneLayerVector layers;
    if ( GUCEF_NULL != m_board && GUCEF_NULL != m_board->GetContext().GetDocument() )
        VECTORGFX::CSceneLayer::GetLayers( *m_board->GetContext().GetDocument(), layers );
    m_layerIds.clear();
    CListbox::TStringVector names;
    Int32 selected = -1;
    for ( size_t i=0; i<layers.size(); ++i )
    {
        UInt64 id = 0;
        VECTORGFX::CSceneId::FromText( layers[ i ].GetId(), id );
        m_layerIds.push_back( id );
        CString name = layers[ i ].GetName().IsNULLOrEmpty() ? CString( "Layer" ) : layers[ i ].GetName();
        if ( !layers[ i ].IsVisible() )
            name += " (hidden)";
        if ( layers[ i ].IsLocked() )
            name += " (locked)";
        names.push_back( name );
        if ( id == m_layerId )
            selected = (Int32) i;
    }
    m_layerId = selected >= 0 ? m_layerId : 0;
    if ( list->GetItems() != names )
        list->SetItems( names );
    if ( list->GetSelectedIndex() != selected )
        list->SetSelectedIndex( selected );
    const VECTORGFX::CBoardRights rights = GUCEF_NULL != m_board ? m_board->GetContext().GetRights() : VECTORGFX::CBoardRights::MakeReadOnly();
    const char* buttons[] = { "LayerAdd", "LayerShow", "LayerLock", "LayerAssign", "LayerRemove" };
    const bool isEnabled[] = { rights.CanCreate(), 0 != m_layerId && rights.CanEdit(), 0 != m_layerId && rights.CanEdit(),
                               0 != m_layerId && rights.CanEdit() && !m_board->GetView().GetSelection().GetIds().empty(), 0 != m_layerId && rights.CanDelete() };
    for ( int i=0; i<5; ++i )
        if ( GUCEF_NULL != GetWidget( buttons[ i ] ) )
            GetWidget( buttons[ i ] )->SetBoolProperty( EWidgetProperty_Enabled, isEnabled[ i ] );
}

/*-------------------------------------------------------------------------*/

UInt64
CDiagramForm::GetInspectedId( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board )
        return 0;
    const UInt64 primary = m_board->GetView().GetSelection().GetPrimary();
    return 0 != primary ? primary : m_layerId;
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::UpdateInspector( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_inspector )
        return;
    const UInt64 id = GetInspectedId();
    const VECTORGFX::CSceneElement* element = 0 != id && GUCEF_NULL != m_board->GetContext().GetDocument() ? m_board->GetContext().GetDocument()->FindElement( id ) : GUCEF_NULL;
    CString::StringVector values;
    VECTORGFX::TScenePropertyDescriptorVector properties;
    CORE::CDataNode data( "Element" );
    CString title = "Properties";
    if ( GUCEF_NULL != element )
    {
        const VECTORGFX::CBoardElementType type = m_board->GetContext().GetType( *element );
        title = type.GetName().IsNULLOrEmpty() ? element->GetTypeId() : type.GetName();
        GetShownProperties( *element, type, properties );
        for ( size_t i=0; i<properties.size(); ++i )
        {
            const VECTORGFX::CSceneValue value = type.GetValue( *element, properties[ i ].GetName() );
            CString text = value.ToText();
            if ( VECTORGFX::SCENEVALUETYPE_NONE == value.GetType() )
                text = VECTORGFX::SCENEVALUETYPE_BOOLEAN == properties[ i ].GetType() ? ( properties[ i ].GetName() == VECTORGFX::CSceneProperties::Visible ? "true" : "false" ) : "";
            if ( VECTORGFX::SCENEVALUETYPE_PAIR == properties[ i ].GetType() )
                text = text.ReplaceChar( ' ', ',' );
            data.SetAttribute( properties[ i ].GetName(), text );
            values.push_back( properties[ i ].GetName() );
            values.push_back( text );
        }
    }
    CWidget* label = GetWidget( "InspectorTitle" );
    if ( GUCEF_NULL != label )
        label->SetProperty( EWidgetProperty_Text, title );
    if ( id == m_inspectedId && values == m_inspectedValues )
        return;
    m_inspectedId = id;
    m_inspectedValues = values;
    const VECTORGFX::CBoardRights rights = GUCEF_NULL != element ? m_board->GetContext().GetRights( *element ) : VECTORGFX::CBoardRights::MakeReadOnly();
    m_inspector->ClearDescriptors();
    for ( size_t i=0; i<properties.size(); ++i )
    {
        CPropertyRowDescriptor row = MakeRow( properties[ i ] );
        // a layer that is locked can be unlocked
        const bool isLock = properties[ i ].GetName() == VECTORGFX::CSceneProperties::Locked;
        row.readOnly = row.readOnly || !( properties[ i ].GetName() == VECTORGFX::CSceneProperties::Position ? rights.CanMove() : ( isLock ? m_board->GetContext().GetRights().CanEdit() : rights.CanEdit() ) );
        m_inspector->SetDescriptor( "@" + properties[ i ].GetName(), row );
    }
    m_inspector->SetDataCopy( data );
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::UpdateProblems( void )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Problems" );
    if ( GUCEF_NULL == list )
        return;
    m_problemIds.clear();
    CListbox::TStringVector texts;
    CListbox::TStringVector colours;
    if ( GUCEF_NULL != m_board && GUCEF_NULL != m_board->GetContext().GetDocument() )
    {
        const VECTORGFX::TBoardProblemVector& problems = m_board->GetProblems();
        for ( Int32 severity = VECTORGFX::BOARDPROBLEMSEVERITY_COUNT - 1; severity >= 0; --severity )
        {
            for ( size_t i=0; i<problems.size(); ++i )
            {
                if ( severity != (Int32) problems[ i ].GetSeverity() )
                    continue;
                const VECTORGFX::CSceneElement* element = m_board->GetContext().GetDocument()->FindElement( problems[ i ].GetElementId() );
                CString name;
                if ( GUCEF_NULL != element )
                {
                    const VECTORGFX::CBoardElementType type = m_board->GetContext().GetType( *element );
                    name = type.GetTitleProperty().IsNULLOrEmpty() ? CString() : type.GetValue( *element, type.GetTitleProperty() ).GetText();
                    if ( name.IsNULLOrEmpty() )
                        name = type.GetName();
                }
                CString text = VECTORGFX::BoardProblemSeverityToString( problems[ i ].GetSeverity() );
                text += ": ";
                if ( !name.IsNULLOrEmpty() )
                    text += name + ": ";
                text += problems[ i ].GetText();
                texts.push_back( text.ReplaceChar( '\n', ' ' ) );
                colours.push_back( VECTORGFX::BOARDPROBLEMSEVERITY_ERROR == severity ? "232,92,92,255" : ( VECTORGFX::BOARDPROBLEMSEVERITY_WARNING == severity ? "230,180,80,255" : "150,170,200,255" ) );
                m_problemIds.push_back( problems[ i ].GetElementId() );
            }
        }
    }
    if ( list->GetItems() == texts )
        return;
    list->SetStringListProperty( EWidgetProperty_ItemColours, colours );
    list->SetItems( texts );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramForm::Propose( const VECTORGFX::CSceneOperation& batch )
{GUCEF_TRACE;

    VECTORGFX::CBoardChangeOutcome outcome;
    const bool done = m_board->Propose( batch, outcome );
    if ( !m_board->GetMessage().IsNULLOrEmpty() )
    {
        SetMessage( m_board->GetMessage() );
        m_board->SetMessage( CString() );
    }
    return done;
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnToolBarButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_canvas || GUCEF_NULL == m_board )
        return;
    for ( Int32 i=0; i<ToolBarButtonCount; ++i )
    {
        CWidget* widget = GetWidget( ToolBarButtons[ i ].name );
        if ( GUCEF_NULL == widget || widget != notifier )
            continue;
        SetMessage( CString() );
        const CString action( ToolBarButtons[ i ].action );
        const Int32 x = widget->GetRect().left;
        const Int32 y = widget->GetRect().top + widget->GetRect().height;
        if ( action == "menu:edit" )
            ShowMenu( EditMenu, x, y );
        else
        if ( action == "menu:arrange" )
            ShowMenu( ArrangeMenu, x, y );
        else
        if ( action == "menu:view" )
            ShowMenu( ViewMenu, x, y );
        else
        {
            m_canvas->RunAction( action );
            m_canvas->SetFocus();
        }
        UpdateToolBar();
        return;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDiagramForm::ShowMenu( const char* const* items, Int32 x, Int32 y )
{GUCEF_TRACE;

    CWidget* root = GetRootWidget();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->GetContext() || GUCEF_NULL == m_canvas )
        return false;
    if ( GUCEF_NULL == m_menu )
    {
        m_menu = CWidget::As< CPopupMenu >( root->GetContext()->CreateWidget( CPopupMenu::GetRegisteredTypeName(), root->GetNamePath() + "#Menu", GUCEF_NULL ) );
        if ( GUCEF_NULL == m_menu )
            return false;
        TEventCallback callback( this, &CDiagramForm::OnMenuItem );
        SubscribeTo( m_menu, CWidget::ItemActivatedEvent, callback );
    }
    m_menuActions.clear();
    CPopupMenu::TStringVector texts;
    GUCEF::vector< Int32 > disabled;
    for ( const char* const* item = items; GUCEF_NULL != *item; item += 2 )
    {
        const CString action( item[ 0 ] );
        if ( action != "-" && !m_canvas->IsActionAvailable( action ) )
            disabled.push_back( (Int32) texts.size() );
        m_menuActions.push_back( action );
        texts.push_back( m_canvas->IsActionOn( action ) ? CString( item[ 1 ] ) + " (on)" : CString( item[ 1 ] ) );
    }
    m_menu->SetItems( texts );
    m_menu->SetIntListProperty( EWidgetProperty_DisabledItems, disabled );
    return m_menu->ShowAt( x, y );
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnMenuItem( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CItemEventData* item = static_cast< const CItemEventData* >( CRoutedEventData::FromCloneable( eventData ) );
    if ( GUCEF_NULL == item || GUCEF_NULL == m_canvas || item->index < 0 || item->index >= (Int32) m_menuActions.size() )
        return;
    m_canvas->SetFocus();
    m_canvas->RunAction( m_menuActions[ item->index ] );
    UpdateToolBar();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnLayerSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CListbox* list = GetWidgetAs< CListbox >( "Layers" );
    const Int32 index = GUCEF_NULL != list ? list->GetSelectedIndex() : -1;
    m_layerId = index >= 0 && index < (Int32) m_layerIds.size() ? m_layerIds[ index ] : 0;
    UpdateLayers();
    UpdateInspector();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnLayerButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_board || GUCEF_NULL == m_board->GetContext().GetDocument() )
        return;
    SetMessage( CString() );
    VECTORGFX::CSceneDocument& document = *m_board->GetContext().GetDocument();
    UInt64 selectLayer = m_layerId;
    VECTORGFX::CSceneOperation batch;
    if ( GetWidget( "LayerAdd" ) == notifier )
    {
        batch = VECTORGFX::CSceneOperation::MakeBatch( "Add a layer" );
        VECTORGFX::CSceneElement layer( document.MakeElementId(), VECTORGFX::CBoardElementType::LayerElement );
        layer.SetProperty( VECTORGFX::CSceneProperties::Order, VECTORGFX::CSceneValue::FromText( document.MakeOrderAtEnd( 0 ) ) );
        layer.SetProperty( VECTORGFX::CSceneProperties::Name, VECTORGFX::CSceneValue::FromText( CString( "Layer " ) + CORE::UInt32ToString( (UInt32) m_layerIds.size() + 1 ) ) );
        batch.GetOperations().push_back( VECTORGFX::CSceneOperation::MakeCreate( layer ) );
        selectLayer = layer.GetId();
    }
    else
    {
        const VECTORGFX::CSceneElement* element = document.FindElement( m_layerId );
        VECTORGFX::CSceneLayer layer;
        if ( GUCEF_NULL == element || !VECTORGFX::CSceneLayer::FromElement( *element, layer ) )
            return;
        if ( GetWidget( "LayerShow" ) == notifier )
        {
            batch = VECTORGFX::CSceneOperation::MakeBatch( layer.IsVisible() ? "Hide the layer" : "Show the layer" );
            batch.GetOperations().push_back( VECTORGFX::CSceneOperation::MakeSet( m_layerId, VECTORGFX::CSceneProperties::Visible, VECTORGFX::CSceneValue::FromBoolean( !layer.IsVisible() ) ) );
        }
        else
        if ( GetWidget( "LayerLock" ) == notifier )
        {
            batch = VECTORGFX::CSceneOperation::MakeBatch( layer.IsLocked() ? "Unlock the layer" : "Lock the layer" );
            batch.GetOperations().push_back( VECTORGFX::CSceneOperation::MakeSet( m_layerId, VECTORGFX::CSceneProperties::Locked, VECTORGFX::CSceneValue::FromBoolean( !layer.IsLocked() ) ) );
        }
        else
        if ( GetWidget( "LayerAssign" ) == notifier )
        {
            const GUCEF::set< UInt64 >& ids = m_board->GetView().GetSelection().GetIds();
            GUCEF::vector< UInt64 > changed;
            bool isThere = true;
            for ( GUCEF::set< UInt64 >::const_iterator i = ids.begin(); i != ids.end(); ++i )
            {
                const VECTORGFX::CSceneElement* selected = document.FindElement( *i );
                if ( GUCEF_NULL == selected || VECTORGFX::CBoardContext::IsLayer( *selected ) || m_board->GetContext().IsAttachment( *selected ) )
                    continue;
                const VECTORGFX::CSceneValue* current = selected->FindProperty( VECTORGFX::CSceneProperties::Layer );
                isThere = isThere && GUCEF_NULL != current && current->GetText() == layer.GetId();
                changed.push_back( *i );
            }
            batch = VECTORGFX::CSceneOperation::MakeBatch( isThere ? "Take off the layer" : "Move to the layer" );
            for ( size_t i=0; i<changed.size(); ++i )
                batch.GetOperations().push_back( VECTORGFX::CSceneOperation::MakeSet( changed[ i ], VECTORGFX::CSceneProperties::Layer, isThere ? VECTORGFX::CSceneValue() : VECTORGFX::CSceneValue::FromText( layer.GetId() ) ) );
        }
        else
        if ( GetWidget( "LayerRemove" ) == notifier )
        {
            batch = VECTORGFX::CSceneOperation::MakeBatch( "Remove the layer" );
            GUCEF::vector< UInt64 > ids;
            document.GetElementIds( ids );
            for ( size_t i=0; i<ids.size(); ++i )
            {
                const VECTORGFX::CSceneValue* current = document.FindElement( ids[ i ] )->FindProperty( VECTORGFX::CSceneProperties::Layer );
                if ( GUCEF_NULL != current && current->GetText() == layer.GetId() )
                    batch.GetOperations().push_back( VECTORGFX::CSceneOperation::MakeSet( ids[ i ], VECTORGFX::CSceneProperties::Layer, VECTORGFX::CSceneValue() ) );
            }
            batch.GetOperations().push_back( VECTORGFX::CSceneOperation::MakeDelete( m_layerId ) );
        }
    }
    if ( batch.GetOperations().empty() || !Propose( batch ) )
        return;
    m_layerId = selectLayer;
    UpdateAll();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnPaletteWords( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    RefreshPalette();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnPalettePointer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CPointerEventData* pointer = static_cast< const CPointerEventData* >( CRoutedEventData::FromCloneable( eventData ) );
    const CListbox* list = GetWidgetAs< CListbox >( "Palette" );
    if ( GUCEF_NULL == pointer || GUCEF_NULL == list || GUCEF_NULL == m_canvas || GUCEF_NULL == m_board || MOUSEBUTTON_LEFT != pointer->button )
        return;
    const bool isInList = list->GetRect().Contains( pointer->x, pointer->y );
    const Int32 row = isInList ? list->GetRowAt( pointer->y - list->GetRect().top ) : -1;
    if ( CWidget::MouseDownEvent == eventId )
    {
        m_paletteRow = row;
        SetMessage( CString() );
        return;
    }
    const Int32 start = m_paletteRow;
    m_paletteRow = -1;
    if ( start < 0 || start >= (Int32) m_paletteTypes.size() || m_paletteTypes[ start ].IsNULLOrEmpty() )
        return;
    const CString typeId = m_paletteTypes[ start ];
    if ( isInList )
    {
        if ( row == start )
            m_board->StartCreate( typeId );
    }
    else
    if ( m_canvas->GetRect().Contains( pointer->x, pointer->y ) )
    {
        m_canvas->CreateAt( typeId, pointer->x, pointer->y );
        m_canvas->SetFocus();
    }
    UpdateToolBar();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnPaletteActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CItemEventData* item = static_cast< const CItemEventData* >( CRoutedEventData::FromCloneable( eventData ) );
    if ( GUCEF_NULL == item || GUCEF_NULL == m_canvas || GUCEF_NULL == m_board || item->index < 0 || item->index >= (Int32) m_paletteTypes.size() || m_paletteTypes[ item->index ].IsNULLOrEmpty() )
        return;
    const VECTORGFX::CBoardElementType* type = m_board->GetContext().GetElementTypes().Find( m_paletteTypes[ item->index ] );
    const CRect& area = m_canvas->GetRect();
    Int32 x = area.left + area.width / 2;
    Int32 y = area.top + area.height / 2;
    VECTORGFX::CSceneRect bounds;
    if ( GUCEF_NULL != type && type->IsAttachment() && m_board->GetContentBounds( true, bounds ) )
    {
        // a row goes to the selected node
        Float64 viewX = 0.0;
        Float64 viewY = 0.0;
        m_board->GetView().GetViewport().ToView( bounds.GetX() + bounds.GetWidth() * 0.5, bounds.GetY() + bounds.GetHeight() * 0.5, viewX, viewY );
        x = area.left + (Int32) viewX;
        y = area.top + (Int32) viewY;
    }
    m_board->SetActiveTool( "select" );
    m_canvas->CreateAt( m_paletteTypes[ item->index ], x, y );
    UpdateToolBar();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnProblemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CItemEventData* item = static_cast< const CItemEventData* >( CRoutedEventData::FromCloneable( eventData ) );
    if ( GUCEF_NULL != item && GUCEF_NULL != m_canvas && item->index >= 0 && item->index < (Int32) m_problemIds.size() && m_canvas->GoTo( m_problemIds[ item->index ] ) )
        m_canvas->SetFocus();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnPropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CPropertyInspectorForm::TPropertyChangedEventData* data = static_cast< const CPropertyInspectorForm::TPropertyChangedEventData* >( eventData );
    const VECTORGFX::CSceneElement* element = GUCEF_NULL != m_board && GUCEF_NULL != m_board->GetContext().GetDocument() ? m_board->GetContext().GetDocument()->FindElement( m_inspectedId ) : GUCEF_NULL;
    if ( GUCEF_NULL == data || GUCEF_NULL == element )
        return;
    SetMessage( CString() );
    const CString name = data->GetData().path.CutChars( 1, true );
    VECTORGFX::TScenePropertyDescriptorVector properties;
    const VECTORGFX::CBoardElementType type = m_board->GetContext().GetType( *element );
    GetShownProperties( *element, type, properties );
    for ( size_t i=0; i<properties.size(); ++i )
    {
        if ( properties[ i ].GetName() != name )
            continue;
        CString text = data->GetData().newValue;
        if ( VECTORGFX::SCENEVALUETYPE_PAIR == properties[ i ].GetType() )
            text = text.ReplaceSubstr( ",", " " ).ReplaceSubstr( "  ", " " );
        VECTORGFX::CSceneValue value;
        CString reason;
        if ( !VECTORGFX::CSceneValue::Parse( properties[ i ].GetType(), text, value ) || !type.GetProperties().IsValidValue( name, value, reason ) )
        {
            SetMessage( reason.IsNULLOrEmpty() ? CString( "This is no value of the property" ) : reason );
            break;
        }
        VECTORGFX::CSceneOperation batch = VECTORGFX::CSceneOperation::MakeBatch( "Change " + ( properties[ i ].GetDisplayName().IsNULLOrEmpty() ? name : properties[ i ].GetDisplayName() ) );
        batch.GetOperations().push_back( VECTORGFX::CSceneOperation::MakeSet( m_inspectedId, name, value ) );
        const GUCEF::set< UInt64 >& ids = m_board->GetView().GetSelection().GetIds();
        for ( GUCEF::set< UInt64 >::const_iterator k = ids.begin(); k != ids.end() && !IsPair( name ); ++k )
        {
            const VECTORGFX::CSceneElement* other = m_board->GetContext().GetDocument()->FindElement( *k );
            if ( *k != m_inspectedId && ids.end() != ids.find( m_inspectedId ) && GUCEF_NULL != other && other->GetTypeId() == element->GetTypeId() )
                batch.GetOperations().push_back( VECTORGFX::CSceneOperation::MakeSet( *k, name, value ) );
        }
        Propose( batch );
        break;
    }

    // a value that was refused or changed by a rule is shown as it is in the document
    m_inspectedValues.clear();
    UpdateAll();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnTypeChosen( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* typeId = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == typeId || GUCEF_NULL == m_canvas )
        return;
    m_canvas->CreateForSearch( typeId->GetData() );
    m_canvas->SetFocus();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnCanvasInput( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    SetMessage( CString() );
    if ( GUCEF_NULL != m_search )
        m_search->Close();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnCanvasSelection( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateToolBar();
    UpdateLayers();
    UpdateInspector();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnCanvasChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateAll();
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnCanvasMessage( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* message = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != message )
        SetMessage( message->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnCanvasSearch( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_search || GUCEF_NULL == m_board )
        return;
    VECTORGFX::CBoardPlace place;
    VECTORGFX::CBoardConnectorEnd end;
    bool endIsSource = true;
    m_canvas->GetSearchRequest( place, end, endIsSource );
    Float64 x = 0.0;
    Float64 y = 0.0;
    m_board->GetView().GetViewport().ToView( place.GetX(), place.GetY(), x, y );
    m_search->Open( *m_board, &end, endIsSource, m_canvas->GetRect().left + (Int32) x, m_canvas->GetRect().top + (Int32) y );
}

/*-------------------------------------------------------------------------*/

void
CDiagramForm::OnCanvasMenu( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Int32 x = 0;
    Int32 y = 0;
    m_canvas->GetMenuPosition( x, y );
    ShowMenu( ContextMenu, x, y );
}

/*-------------------------------------------------------------------------*/

const CString&
CDiagramForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CDiagramForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
