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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CGRIDVIEW_H
#include "gucefGUI_CGridView.h"
#define GUCEF_GUI_CGRIDVIEW_H
#endif /* GUCEF_GUI_CGRIDVIEW_H ? */

#include "gucefGUI_CLightRigForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CLightRigForm::RigEditedEvent = "GUCEF::GUI::CLightRigForm::RigEditedEvent";
const CORE::CEvent CLightRigForm::RigSelectedEvent = "GUCEF::GUI::CLightRigForm::RigSelectedEvent";
const CORE::CEvent CLightRigForm::RigSaveRequestedEvent = "GUCEF::GUI::CLightRigForm::RigSaveRequestedEvent";
const CORE::CEvent CLightRigForm::RigRenameRequestedEvent = "GUCEF::GUI::CLightRigForm::RigRenameRequestedEvent";
const CORE::CEvent CLightRigForm::RigDeleteRequestedEvent = "GUCEF::GUI::CLightRigForm::RigDeleteRequestedEvent";
const CORE::CEvent CLightRigForm::RigResetRequestedEvent = "GUCEF::GUI::CLightRigForm::RigResetRequestedEvent";

const CString CLightRigForm::RigNodeName = "LightRig";
const CString CLightRigForm::LightListNodeName = "Lights";
const CString CLightRigForm::LightNodeName = "Light";
const CString CLightRigForm::NameAttribute = "name";
const CString CLightRigForm::AmbientAttribute = "ambient";
const CString CLightRigForm::ShadowsAttribute = "shadows";
const CString CLightRigForm::ShadowMapSizeAttribute = "shadowMapSize";
const CString CLightRigForm::TypeAttribute = "type";
const CString CLightRigForm::SpaceAttribute = "space";
const CString CLightRigForm::EnabledAttribute = "enabled";
const CString CLightRigForm::AzimuthAttribute = "azimuthDegrees";
const CString CLightRigForm::ElevationAttribute = "elevationDegrees";
const CString CLightRigForm::DistanceAttribute = "distance";
const CString CLightRigForm::ColourAttribute = "colour";
const CString CLightRigForm::IntensityAttribute = "intensity";
const CString CLightRigForm::SpecularFactorAttribute = "specularFactor";
const CString CLightRigForm::RangeAttribute = "range";
const CString CLightRigForm::SpotInnerAttribute = "spotInnerDegrees";
const CString CLightRigForm::SpotOuterAttribute = "spotOuterDegrees";
const CString CLightRigForm::CastShadowsAttribute = "castShadows";
const CString CLightRigForm::TypeDirectional = "directional";
const CString CLightRigForm::TypePoint = "point";
const CString CLightRigForm::TypeSpot = "spot";
const CString CLightRigForm::SpaceCamera = "camera";
const CString CLightRigForm::SpaceWorld = "world";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CPropertyRowDescriptor TDescriptor;

/** The values of a light the inspector shows */
const Int32 LightValueCount = 14;

/** The rows of the list of lights that are seen at once */
const Int32 ListRows = 5;

const Float64 DefaultAmbient = 0.2f;
const Float64 DefaultElevation = 30.0;
const Float64 DefaultDistance = 3.0;
const Float64 DefaultSpecular = 0.35f;
const Float64 DefaultSpotInner = 30.0;
const Float64 DefaultSpotOuter = 45.0;
const UInt32 DefaultShadowMapSize = 2048;

const UInt32 ShadowMapSizeCount = 3;
const UInt32 ShadowMapSizes[ ShadowMapSizeCount ] = { 1024, 2048, 4096 };

/** A value of a node, whether it is an attribute or a child node of it; empty when it is neither */
CString
ReadText( const CORE::CDataNode& node, const CString& name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CString::Empty, true );
}

/** Makes the value an attribute of the node */
void
WriteValue( CORE::CDataNode& node, const CString& name, const CORE::CVariant& value )
{
    const CORE::CVariant copy( value );     // may be the value of what goes
    while ( node.DelChild( name ) ) {}
    node.SetAttribute( name, copy );
}

void
WriteText( CORE::CDataNode& node, const CString& name, const CString& text )
{
    WriteValue( node, name, CORE::CVariant( text ) );
}

bool
ParseNumber( const CString& text, Float64& value )
{
    return CORE::TryParseFloat64Invariant( text.Trim( true ).Trim( false ), value );
}

/** A number of the schema as text: the text that reads back as the same Float32, as the data classes keep these values */
CString
NumberText( Float64 value )
{
    return CORE::Float64ToRoundTripString( (Float64)(Float32) value );
}

Float64
ReadNumber( const CORE::CDataNode& node, const CString& name, Float64 fallback )
{
    Float64 value = 0.0;
    return ParseNumber( ReadText( node, name ), value ) ? value : fallback;
}

/** Keeps a number that is in its range as it is written; gives another one its default or the nearest end of the range */
void
NormalizeNumber( CORE::CDataNode& node, const CString& name, Float64 fallback, Float64 lowest, Float64 highest )
{
    Float64 value = 0.0;
    if ( !ParseNumber( ReadText( node, name ), value ) )
        WriteText( node, name, NumberText( fallback ) );
    else
    if ( value < lowest )
        WriteText( node, name, NumberText( lowest ) );
    else
    if ( value > highest )
        WriteText( node, name, NumberText( highest ) );
    else
        WriteValue( node, name, node.GetAttributeValueOrChildValueByName( name ) );
}

void
NormalizeBool( CORE::CDataNode& node, const CString& name, bool fallback )
{
    const bool value = node.GetAttributeValueOrChildValueByName( name ).AsBool( fallback, true );
    WriteValue( node, name, CORE::CVariant( value ) );
}

UInt8
ChannelFromUnit( Float64 value )
{
    if ( !( value > 0.0 ) )
        return 0;
    if ( value >= 1.0 )
        return 255;
    return (UInt8)( value * 255.0 + 0.5 );
}

/** A colour of the schema, "r,g,b" with channels of 0 to 1 or "#rrggbb", as a colour of the GUI */
bool
SchemaToColour( const CString& text, CColour& colour )
{
    const CString trimmed = text.Trim( true ).Trim( false );
    if ( trimmed.IsNULLOrEmpty() )
        return false;
    if ( '#' == trimmed[ 0 ] )
    {
        if ( !CColour::FromString( trimmed, colour ) )
            return false;
        colour.a = 255;
        return true;
    }
    const CString::StringVector parts = trimmed.ParseElements( ',', false );
    if ( parts.size() < 3 )
        return false;
    Float64 channels[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
        if ( !ParseNumber( parts[ i ], channels[ i ] ) )
            return false;
    colour = CColour( ChannelFromUnit( channels[ 0 ] ), ChannelFromUnit( channels[ 1 ] ), ChannelFromUnit( channels[ 2 ] ), 255 );
    return true;
}

CString
ColourToSchema( const CColour& colour )
{
    return NumberText( (Float32) colour.r / 255.0f ) + "," + NumberText( (Float32) colour.g / 255.0f ) + "," + NumberText( (Float32) colour.b / 255.0f );
}

void
NormalizeColour( CORE::CDataNode& node, const CString& name, Float64 fallback )
{
    CColour colour;
    if ( !SchemaToColour( ReadText( node, name ), colour ) )
    {
        const CString channel = NumberText( fallback );
        WriteText( node, name, channel + "," + channel + "," + channel );
    }
    else
        WriteValue( node, name, node.GetAttributeValueOrChildValueByName( name ) );
}

/** The colour of a node as the inspector writes it, "r,g,b" with channels of 0 to 255 */
CString
InspectorColourText( const CORE::CDataNode& node, const CString& name )
{
    CColour colour( 255, 255, 255, 255 );
    SchemaToColour( ReadText( node, name ), colour );
    return CORE::UInt32ToString( colour.r ) + "," + CORE::UInt32ToString( colour.g ) + "," + CORE::UInt32ToString( colour.b );
}

CString
RowSize( Int32 height )
{
    return "1,0 0," + CORE::Int32ToString( height );
}

void
SetHeight( CWidget* widget, Int32 height )
{
    if ( GUCEF_NULL != widget )
        widget->SetProperty( EWidgetProperty_Size, RowSize( height ) );
}

void
SetEnabledWithTooltip( CWidget* widget, bool enabled, const CString& tooltip )
{
    if ( GUCEF_NULL == widget )
        return;
    widget->SetBoolProperty( EWidgetProperty_Enabled, enabled );
    widget->SetProperty( EWidgetProperty_Tooltip, tooltip );
}

CORE::CDataNode*
AddButton( CORE::CDataNode& parent, const CString& name, const CString& text, const CString& position, const CString& size )
{
    CORE::CDataNode* button = CFormLayout::AddWidgetNode( parent, "Button", name, position, size );
    CFormLayout::SetWidgetNodeProperty( *button, EWidgetProperty_Text, text );
    return button;
}

CORE::CDataNode*
AddLabel( CORE::CDataNode& parent, const CString& name, const CString& text, const CString& position, const CString& size )
{
    CORE::CDataNode* label = CFormLayout::AddWidgetNode( parent, "Label", name, position, size );
    CFormLayout::SetWidgetNodeProperty( *label, EWidgetProperty_Text, text );
    return label;
}

/** A label at the left of a row; it draws its text at its top, so it is one line high in the middle of the row */
CORE::CDataNode*
AddRowLabel( CORE::CDataNode& row, const CString& name, const CString& text )
{
    CORE::CDataNode* label = AddLabel( row, name, text, "0,0 0.5,0", "0.4,-4 0,22" );
    CFormLayout::SetWidgetNodeProperty( *label, EWidgetProperty_VAlign, "Center" );
    return label;
}

CORE::CDataNode*
AddRow( CORE::CDataNode& parent, const CString& name )
{
    return CFormLayout::AddWidgetNode( parent, "Panel", name, "0,0 0,0", RowSize( 32 ) );
}

void
AddInspectorValue( CORE::CDataNode& data, const CString& name, const CORE::CVariant& value )
{
    CORE::CDataNode* node = data.AddChild( name, GUCEF_DATATYPE_STRING );
    if ( GUCEF_NULL != node )
        node->SetValue( value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CLightRigForm::RegisterEvents( void )
{GUCEF_TRACE;

    RigEditedEvent.Initialize();
    RigSelectedEvent.Initialize();
    RigSaveRequestedEvent.Initialize();
    RigRenameRequestedEvent.Initialize();
    RigDeleteRequestedEvent.Initialize();
    RigResetRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CLightRigForm::CLightRigForm( void )
    : CFormEx()
    , m_rig()
    , m_lights()
    , m_rigNames()
    , m_ambientField( GUCEF_NULL )
    , m_inspector( GUCEF_NULL )
    , m_maxLights( 0 )
    , m_selectedLight( -1 )
    , m_fontLineHeight( 0 )
    , m_hasBuiltInOrigin( false )
    , m_inspectorStale( false )
{GUCEF_TRACE;

    RegisterEvents();
    CORE::CDataNode empty;
    empty.SetName( RigNodeName );
    SetRig( empty );
}

/*-------------------------------------------------------------------------*/

CLightRigForm::CLightRigForm( CIGUIContext* context )
    : CFormEx( context )
    , m_rig()
    , m_lights()
    , m_rigNames()
    , m_ambientField( GUCEF_NULL )
    , m_inspector( GUCEF_NULL )
    , m_maxLights( 0 )
    , m_selectedLight( -1 )
    , m_fontLineHeight( 0 )
    , m_hasBuiltInOrigin( false )
    , m_inspectorStale( false )
{GUCEF_TRACE;

    RegisterEvents();
    CORE::CDataNode empty;
    empty.SetName( RigNodeName );
    SetRig( empty );
}

/*-------------------------------------------------------------------------*/

CLightRigForm::~CLightRigForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_ambientField;
    m_ambientField = GUCEF_NULL;
    GUCEF_DELETE m_inspector;
    m_inspector = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::Build( CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    CORE::CDataNode* scroll = CFormLayout::AddWidgetNode( layout, "ScrollPanel", "LightRigForm", "0,0 0,0", "1,0 1,0" );
    CORE::CDataNode* content = CFormLayout::AddWidgetNode( *scroll, "VBox", "Content", "0,0 0,0", "1,0 0,0" );
    CFormLayout::SetWidgetNodeProperty( *content, EWidgetProperty_Padding, "8" );
    CFormLayout::SetWidgetNodeProperty( *content, EWidgetProperty_Spacing, "8" );
    CFormLayout::SetWidgetNodeProperty( *content, EWidgetProperty_AutoHeight, "true" );

    // the rigs
    CORE::CDataNode* rigRow = AddRow( *content, "RigRow" );
    CORE::CDataNode* picker = CFormLayout::AddWidgetNode( *rigRow, "Combobox", "Rig", "0,0 0,0", "1,0 1,0" );
    CFormLayout::SetWidgetNodeProperty( *picker, EWidgetProperty_Tooltip, "Light rig" );
    CORE::CDataNode* saveRow = AddRow( *content, "SaveRow" );
    AddButton( *saveRow, "SaveAs", "Save as...", "0,0 0,0", "0.5,-4 1,0" );
    AddButton( *saveRow, "Rename", "Rename", "0.5,4 0,0", "0.5,-5 1,0" );
    CORE::CDataNode* deleteRow = AddRow( *content, "DeleteRow" );
    AddButton( *deleteRow, "Delete", "Delete", "0,0 0,0", "0.5,-4 1,0" );
    AddButton( *deleteRow, "Reset", "Reset to built-in", "0.5,4 0,0", "0.5,-5 1,0" );

    // what the rig has besides its lights
    CORE::CDataNode* ambientRow = AddRow( *content, "AmbientRow" );
    AddRowLabel( *ambientRow, "AmbientLabel", "Ambient" );
    CFormLayout::AddWidgetNode( *ambientRow, "Panel", "AmbientHolder", "0.4,4 0,0", "0.6,-4 1,0" );
    CORE::CDataNode* shadows = CFormLayout::AddWidgetNode( *content, "Checkbox", "Shadows", "0,0 0,0", RowSize( 32 ) );
    CFormLayout::SetWidgetNodeProperty( *shadows, EWidgetProperty_Text, "Shadows" );
    CFormLayout::SetWidgetNodeProperty( *shadows, EWidgetProperty_Tooltip, "Shadows: the lights of the rig cast shadows" );
    CORE::CDataNode* mapRow = AddRow( *content, "ShadowMapRow" );
    AddRowLabel( *mapRow, "ShadowMapLabel", "Shadow map" );
    CORE::CDataNode* mapSize = CFormLayout::AddWidgetNode( *mapRow, "Combobox", "ShadowMapSize", "0.4,4 0,0", "0.6,-4 1,0" );
    CFormLayout::SetWidgetNodeProperty( *mapSize, EWidgetProperty_Items, "1024 px\n2048 px\n4096 px" );
    CFormLayout::SetWidgetNodeProperty( *mapSize, EWidgetProperty_Tooltip, "The size of a shadow map" );

    // the lights
    AddLabel( *content, "LightsLabel", "Lights", "0,0 0,0", RowSize( 24 ) );
    CORE::CDataNode* list = CFormLayout::AddWidgetNode( *content, "Listbox", "Lights", "0,0 0,0", RowSize( 154 ) );
    CFormLayout::SetWidgetNodeProperty( *list, EWidgetProperty_TextOverflow, "Ellipsis" );
    CFormLayout::SetWidgetNodeProperty( *list, EWidgetProperty_Tooltip, "Click the box in front of a light, or press Space, to switch it on or off" );
    CORE::CDataNode* lightRow = AddRow( *content, "LightButtonRow" );
    AddButton( *lightRow, "AddLight", "Add", "0,0 0,0", "0.3,-4 1,0" );
    AddButton( *lightRow, "DuplicateLight", "Duplicate", "0.3,4 0,0", "0.4,-8 1,0" );
    AddButton( *lightRow, "RemoveLight", "Remove", "0.7,4 0,0", "0.3,-5 1,0" );
    CFormLayout::AddWidgetNode( *content, "Panel", "LightValues", "0,0 0,0", RowSize( 394 ) );

    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnPreLayoutLoad( void )
{GUCEF_TRACE;

    // the forms in the layout that goes now: they take their widgets away while they are there
    GUCEF_DELETE m_ambientField;
    m_ambientField = GUCEF_NULL;
    GUCEF_DELETE m_inspector;
    m_inspector = GUCEF_NULL;
    m_fontLineHeight = 0;
    CFormEx::OnPreLayoutLoad();
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CFormEx::OnPostLayoutLoad();

    CWidget* widget = GetWidget( "Rig" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CLightRigForm::OnRigPicked );
        SubscribeTo( widget, CWidget::ValueChangedEvent, callback );
    }
    const char* const rigButtons[ 4 ] = { "SaveAs", "Rename", "Delete", "Reset" };
    TEventCallback rigButtonCallback( this, &CLightRigForm::OnRigButtonActivated );
    for ( UInt32 i=0; i<4; ++i )
    {
        widget = GetWidget( rigButtons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, CWidget::ActivatedEvent, rigButtonCallback );
    }
    const char* const lightButtons[ 3 ] = { "AddLight", "DuplicateLight", "RemoveLight" };
    TEventCallback lightButtonCallback( this, &CLightRigForm::OnLightButtonActivated );
    for ( UInt32 i=0; i<3; ++i )
    {
        widget = GetWidget( lightButtons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, CWidget::ActivatedEvent, lightButtonCallback );
    }
    widget = GetWidget( "Shadows" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CLightRigForm::OnShadowsChanged );
        SubscribeTo( widget, CWidget::ValueChangedEvent, callback );
    }
    widget = GetWidget( "ShadowMapSize" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CLightRigForm::OnShadowMapSizeChanged );
        SubscribeTo( widget, CWidget::ValueChangedEvent, callback );
    }
    widget = GetWidget( "Lights" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback pickedCallback( this, &CLightRigForm::OnLightPicked );
        SubscribeTo( widget, CWidget::ValueChangedEvent, pickedCallback );
        TEventCallback clickedCallback( this, &CLightRigForm::OnLightClicked );
        SubscribeTo( widget, CWidget::MouseClickEvent, clickedCallback );
        TEventCallback keyCallback( this, &CLightRigForm::OnLightKeyDown );
        SubscribeTo( widget, CWidget::KeyDownEvent, keyCallback );
    }

    CWidget* holder = GetWidget( "AmbientHolder" );
    if ( GUCEF_NULL != holder )
    {
        m_ambientField = GUCEF_NEW CColourFieldForm( GetContext() );
        if ( m_ambientField->Build( holder ) )
        {
            TEventCallback callback( this, &CLightRigForm::OnAmbientChanged );
            SubscribeTo( m_ambientField, CColourFieldForm::ColourChangedEvent, callback );
        }
    }
    holder = GetWidget( "LightValues" );
    if ( GUCEF_NULL != holder )
    {
        m_inspector = GUCEF_NEW CPropertyInspectorForm( GetContext() );
        if ( m_inspector->Build( holder ) )
        {
            // the values are edited in place and every change is one: there is nothing to apply or revert
            CWidget* button = m_inspector->GetWidget( "Apply" );
            if ( GUCEF_NULL != button )
                button->SetVisibility( false );
            button = m_inspector->GetWidget( "Revert" );
            if ( GUCEF_NULL != button )
                button->SetVisibility( false );
            CGridView* grid = m_inspector->GetGrid();
            if ( GUCEF_NULL != grid )
                grid->SetProperty( EWidgetProperty_Size, "1,0 1,0" );
            TEventCallback callback( this, &CLightRigForm::OnLightPropertyChanged );
            SubscribeTo( m_inspector, CPropertyInspectorForm::PropertyChangedEvent, callback );
        }
    }
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context )
    {
        TEventCallback callback( this, &CLightRigForm::OnFrameStarted );
        SubscribeTo( context, CGUIContext::FrameStartedEvent, callback );
    }
    UpdateMetrics();
    ShowRig();
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::UpdateMetrics( void )
{GUCEF_TRACE;

    CGUIContext* context = GetGUIContext();
    CWidget* label = GetWidget( "LightsLabel" );
    if ( GUCEF_NULL == context || GUCEF_NULL == label )
        return;
    const Int32 line = context->GetLineHeight( label->GetPropertyRef( EWidgetProperty_Font ) );
    if ( line == m_fontLineHeight )
        return;
    m_fontLineHeight = line;

    // every row is as high as the font needs it
    const Int32 rowHeight = CColourFieldForm::ComputeRowHeight( line );
    const char* const rows[ 8 ] = { "RigRow", "SaveRow", "DeleteRow", "AmbientRow", "Shadows", "ShadowMapRow", "LightsLabel", "LightButtonRow" };
    for ( UInt32 i=0; i<8; ++i )
        SetHeight( GetWidget( rows[ i ] ), rowHeight );
    const char* const rowLabels[ 2 ] = { "AmbientLabel", "ShadowMapLabel" };
    for ( UInt32 i=0; i<2; ++i )
    {
        CWidget* rowLabel = GetWidget( rowLabels[ i ] );
        if ( GUCEF_NULL != rowLabel )
            rowLabel->SetProperty( EWidgetProperty_Size, "0.4,-4 0," + CORE::Int32ToString( line ) );
    }
    const Int32 listRowHeight = line + 6 > 24 ? line + 6 : 24;
    CWidget* list = GetWidget( "Lights" );
    if ( GUCEF_NULL != list )
    {
        list->SetProperty( EWidgetProperty_RowHeight, CORE::Int32ToString( listRowHeight ) );
        SetHeight( list, ListRows * listRowHeight + 4 );
    }

    // all values of a light are seen without scrolling the list of them: the form scrolls as a whole
    const Int32 valueRowHeight = line + 8 > 26 ? line + 8 : 26;
    CGridView* grid = GUCEF_NULL != m_inspector ? m_inspector->GetGrid() : GUCEF_NULL;
    if ( GUCEF_NULL != grid )
        grid->SetProperty( EWidgetProperty_RowHeight, CORE::Int32ToString( valueRowHeight ) );
    SetHeight( GetWidget( "LightValues" ), ( LightValueCount + 1 ) * valueRowHeight + 4 );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::UpdateValueColumns( void )
{GUCEF_TRACE;

    CGUIContext* context = GetGUIContext();
    CGridView* grid = GUCEF_NULL != m_inspector ? m_inspector->GetGrid() : GUCEF_NULL;
    if ( GUCEF_NULL == context || GUCEF_NULL == grid )
        return;
    const Int32 width = grid->GetRect().width;
    if ( width <= 0 )
        return;

    // the values have three fifths, and more when the longest number text (a colour) needs it with this font: a number is
    // never shortened, the name of a value can be
    Int32 needed = 0, height = 0;
    context->MeasureText( grid->GetPropertyRef( EWidgetProperty_Font ), "255,255,255,255", 0, needed, height );
    needed += 24;
    Int32 values = width * 3 / 5;
    if ( values < needed )
        values = needed;
    if ( values > width * 4 / 5 )
        values = width * 4 / 5;
    const CString widths = CORE::Int32ToString( width - values ) + "," + CORE::Int32ToString( values );
    if ( grid->GetProperty( EWidgetProperty_ColumnWidths ) != widths )
        grid->SetProperty( EWidgetProperty_ColumnWidths, widths );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::NormalizeLight( CORE::CDataNode& light )
{GUCEF_TRACE;

    light.SetName( LightNodeName );
    if ( ReadText( light, NameAttribute ).IsNULLOrEmpty() )
        WriteText( light, NameAttribute, "Light" );
    else
        WriteValue( light, NameAttribute, light.GetAttributeValueOrChildValueByName( NameAttribute ) );
    const CString type = ReadText( light, TypeAttribute );
    WriteText( light, TypeAttribute, TypePoint == type || TypeSpot == type ? type : TypeDirectional );
    const CString space = ReadText( light, SpaceAttribute );
    WriteText( light, SpaceAttribute, SpaceWorld == space ? space : SpaceCamera );
    NormalizeBool( light, EnabledAttribute, true );
    NormalizeNumber( light, AzimuthAttribute, 0.0, -180.0, 180.0 );
    NormalizeNumber( light, ElevationAttribute, DefaultElevation, -90.0, 90.0 );
    NormalizeNumber( light, DistanceAttribute, DefaultDistance, 0.1f, 100.0 );
    NormalizeColour( light, ColourAttribute, 1.0 );
    NormalizeNumber( light, IntensityAttribute, 1.0, 0.0, 10.0 );
    NormalizeNumber( light, SpecularFactorAttribute, DefaultSpecular, 0.0, 2.0 );
    NormalizeNumber( light, RangeAttribute, 0.0, 0.0, 1000.0 );
    NormalizeNumber( light, SpotOuterAttribute, DefaultSpotOuter, 1.0, 179.0 );
    NormalizeNumber( light, SpotInnerAttribute, DefaultSpotInner, 1.0, 179.0 );
    const Float64 outer = ReadNumber( light, SpotOuterAttribute, DefaultSpotOuter );
    if ( ReadNumber( light, SpotInnerAttribute, DefaultSpotInner ) > outer )
        WriteText( light, SpotInnerAttribute, NumberText( outer ) );
    NormalizeBool( light, CastShadowsAttribute, true );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::MakeDefaultLight( CORE::CDataNode& light )
{GUCEF_TRACE;

    // a node that says nothing gets every default
    light.Clear();
    NormalizeLight( light );
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::SetRig( const CORE::CDataNode& rig )
{GUCEF_TRACE;

    const CORE::CDataNode* source = rig.GetName() == RigNodeName ? &rig : rig.FindChild( RigNodeName );
    if ( GUCEF_NULL == source )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "LightRigForm: There is no " << RigNodeName << " node in \"" << rig.GetName() << "\"" );
        return false;
    }
    const CString oldName = GetRigName();
    CORE::CDataNode node( *source );
    node.SetName( RigNodeName );

    // the lights: the list of them, or the Light nodes of the rig itself
    TNodeVector lights;
    const CORE::CDataNode* list = source->FindChild( LightListNodeName );
    const CORE::CDataNode* parent = GUCEF_NULL != list ? list : source;
    for ( CORE::CDataNode::const_iterator i = parent->ConstBegin(); i != parent->ConstEnd(); ++i )
    {
        if ( GUCEF_NULL == list && !( (*i)->GetName() == LightNodeName ) )
            continue;
        CORE::CDataNode light( *(*i) );
        NormalizeLight( light );
        lights.push_back( light );
    }
    while ( node.DelChild( LightListNodeName ) ) {}
    while ( node.DelChild( LightNodeName ) ) {}

    WriteText( node, NameAttribute, ReadText( node, NameAttribute ) );
    NormalizeColour( node, AmbientAttribute, DefaultAmbient );
    NormalizeBool( node, ShadowsAttribute, false );
    const UInt32 mapSize = node.GetAttributeValueOrChildValueByName( ShadowMapSizeAttribute ).AsUInt32( DefaultShadowMapSize, true );
    bool known = false;
    for ( UInt32 i=0; i<ShadowMapSizeCount; ++i )
        known = known || ShadowMapSizes[ i ] == mapSize;
    WriteValue( node, ShadowMapSizeAttribute, CORE::CVariant( known ? mapSize : DefaultShadowMapSize ) );

    m_rig.Clear();
    m_rig = node;
    m_lights = lights;

    // the same rig shown again keeps its selection
    if ( oldName != GetRigName() || m_selectedLight < 0 )
        m_selectedLight = 0;
    if ( m_selectedLight >= (Int32) m_lights.size() )
        m_selectedLight = (Int32) m_lights.size() - 1;
    ShowRig();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::GetRig( CORE::CDataNode& rig ) const
{GUCEF_TRACE;

    rig.Clear();
    rig = m_rig;
    rig.SetName( RigNodeName );
    CORE::CDataNode* list = rig.AddChild( LightListNodeName, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( UInt32 i=0; i<(UInt32)m_lights.size(); ++i )
        if ( GUCEF_NULL == list->AddChild( m_lights[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CLightRigForm::GetRigName( void ) const
{GUCEF_TRACE;

    return ReadText( m_rig, NameAttribute );
}

/*-------------------------------------------------------------------------*/

CString
CLightRigForm::GetRigValue( const CString& attribute ) const
{GUCEF_TRACE;

    return ReadText( m_rig, attribute );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::SetRigNames( const CString::StringVector& names )
{GUCEF_TRACE;

    m_rigNames = names;
    ShowRigPicker();
}

/*-------------------------------------------------------------------------*/

CString::StringVector
CLightRigForm::GetRigNames( void ) const
{GUCEF_TRACE;

    return m_rigNames;
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::SetRigHasBuiltInOrigin( bool hasBuiltInOrigin )
{GUCEF_TRACE;

    m_hasBuiltInOrigin = hasBuiltInOrigin;
    ShowRigButtons();
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::HasRigBuiltInOrigin( void ) const
{GUCEF_TRACE;

    return m_hasBuiltInOrigin;
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::SetMaxLights( UInt32 maxLights )
{GUCEF_TRACE;

    m_maxLights = maxLights;
    ShowLightButtons();
}

/*-------------------------------------------------------------------------*/

UInt32
CLightRigForm::GetMaxLights( void ) const
{GUCEF_TRACE;

    return m_maxLights;
}

/*-------------------------------------------------------------------------*/

UInt32
CLightRigForm::GetLightCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_lights.size();
}

/*-------------------------------------------------------------------------*/

Int32
CLightRigForm::GetSelectedLight( void ) const
{GUCEF_TRACE;

    return m_selectedLight;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::SelectLight( Int32 index )
{GUCEF_TRACE;

    if ( index < -1 || index >= (Int32) m_lights.size() )
        return false;
    m_selectedLight = index;
    CListbox* list = GetWidgetAs< CListbox >( "Lights" );
    if ( GUCEF_NULL != list && list->GetSelectedIndex() != index )
        list->SetSelectedIndex( index );
    ShowLightButtons();
    ShowLight();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::CanAddLight( void ) const
{GUCEF_TRACE;

    return 0 == m_maxLights || (UInt32) m_lights.size() < m_maxLights;
}

/*-------------------------------------------------------------------------*/

CString
CLightRigForm::MakeLightName( const CString& base ) const
{GUCEF_TRACE;

    CString name = base;
    for ( UInt32 number=2; ; ++number )
    {
        bool taken = false;
        for ( UInt32 i=0; i<(UInt32)m_lights.size() && !taken; ++i )
            taken = ReadText( m_lights[ i ], NameAttribute ) == name;
        if ( !taken )
            return name;
        name = base + " " + CORE::UInt32ToString( number );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::AddLight( void )
{GUCEF_TRACE;

    if ( !CanAddLight() )
        return false;
    CORE::CDataNode light;
    MakeDefaultLight( light );
    WriteText( light, NameAttribute, MakeLightName( "Light" ) );
    m_lights.push_back( light );
    m_selectedLight = (Int32) m_lights.size() - 1;
    ShowLightList();
    ShowLightButtons();
    ShowLight();
    NotifyRigEdited();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::DuplicateLight( void )
{GUCEF_TRACE;

    if ( m_selectedLight < 0 || m_selectedLight >= (Int32) m_lights.size() || !CanAddLight() )
        return false;
    CORE::CDataNode light( m_lights[ m_selectedLight ] );
    WriteText( light, NameAttribute, MakeLightName( ReadText( light, NameAttribute ) + " copy" ) );
    TNodeVector lights;
    for ( Int32 i=0; i<(Int32)m_lights.size(); ++i )
    {
        lights.push_back( m_lights[ i ] );
        if ( i == m_selectedLight )
            lights.push_back( light );
    }
    m_lights = lights;
    ++m_selectedLight;
    ShowLightList();
    ShowLightButtons();
    ShowLight();
    NotifyRigEdited();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::RemoveLight( void )
{GUCEF_TRACE;

    if ( m_selectedLight < 0 || m_selectedLight >= (Int32) m_lights.size() )
        return false;
    TNodeVector lights;
    for ( Int32 i=0; i<(Int32)m_lights.size(); ++i )
        if ( i != m_selectedLight )
            lights.push_back( m_lights[ i ] );
    m_lights = lights;
    if ( m_selectedLight >= (Int32) m_lights.size() )
        m_selectedLight = (Int32) m_lights.size() - 1;
    ShowLightList();
    ShowLightButtons();
    ShowLight();
    NotifyRigEdited();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::SetLightEnabled( UInt32 index, bool enabled )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_lights.size() )
        return false;
    if ( IsLightEnabled( index ) == enabled )
        return true;
    WriteValue( m_lights[ index ], EnabledAttribute, CORE::CVariant( enabled ) );
    ShowLightList();
    if ( (Int32) index == m_selectedLight )
        ShowLight();
    NotifyRigEdited();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::IsLightEnabled( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_lights.size() && m_lights[ index ].GetAttributeValueOrChildValueByName( EnabledAttribute ).AsBool( true, true );
}

/*-------------------------------------------------------------------------*/

CString
CLightRigForm::GetLightValue( UInt32 index, const CString& attribute ) const
{GUCEF_TRACE;

    return index < (UInt32) m_lights.size() ? ReadText( m_lights[ index ], attribute ) : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CLightRigForm::SetLightValue( const CString& attribute, const CString& text, CString* problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_inspector || m_selectedLight < 0 )
    {
        if ( GUCEF_NULL != problem )
            *problem = "No light is selected";
        return false;
    }
    if ( NameAttribute == attribute && text.Trim( true ).Trim( false ).IsNULLOrEmpty() )
    {
        if ( GUCEF_NULL != problem )
            *problem = "A light has a name";
        return false;
    }
    if ( m_inspectorStale )
        ShowLight();
    const bool changed = m_inspector->SetValue( attribute, text, problem );
    if ( m_inspectorStale )
        ShowLight();
    return changed;
}

/*-------------------------------------------------------------------------*/

CColourFieldForm*
CLightRigForm::GetAmbientField( void )
{GUCEF_TRACE;

    return m_ambientField;
}

/*-------------------------------------------------------------------------*/

CPropertyInspectorForm*
CLightRigForm::GetInspector( void )
{GUCEF_TRACE;

    return m_inspector;
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::ShowRig( void )
{GUCEF_TRACE;

    ShowRigPicker();
    ShowRigButtons();

    if ( GUCEF_NULL != m_ambientField )
    {
        CColour ambient;
        if ( SchemaToColour( ReadText( m_rig, AmbientAttribute ), ambient ) )
            m_ambientField->SetColour( ambient );
    }
    const bool shadows = m_rig.GetAttributeValueOrChildValueByName( ShadowsAttribute ).AsBool( false, true );
    CWidget* widget = GetWidget( "Shadows" );
    if ( GUCEF_NULL != widget )
        widget->SetBoolProperty( EWidgetProperty_Checked, shadows );
    widget = GetWidget( "ShadowMapSize" );
    if ( GUCEF_NULL != widget )
    {
        const UInt32 mapSize = m_rig.GetAttributeValueOrChildValueByName( ShadowMapSizeAttribute ).AsUInt32( DefaultShadowMapSize, true );
        for ( UInt32 i=0; i<ShadowMapSizeCount; ++i )
            if ( ShadowMapSizes[ i ] == mapSize )
                widget->SetProperty( EWidgetProperty_SelectedIndex, CORE::UInt32ToString( i ) );
        widget->SetBoolProperty( EWidgetProperty_Enabled, shadows );
    }

    ShowLightList();
    ShowLightButtons();
    ShowLight();
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::ShowRigPicker( void )
{GUCEF_TRACE;

    CWidget* picker = GetWidget( "Rig" );
    if ( GUCEF_NULL == picker )
        return;
    CString items;
    Int32 selected = -1;
    const CString name = GetRigName();
    for ( UInt32 i=0; i<(UInt32)m_rigNames.size(); ++i )
    {
        if ( i > 0 )
            items += "\n";
        items += m_rigNames[ i ];
        if ( m_rigNames[ i ] == name )
            selected = (Int32) i;
    }
    picker->SetProperty( EWidgetProperty_Items, items );
    picker->SetProperty( EWidgetProperty_SelectedIndex, CORE::Int32ToString( selected ) );
    // a rig that is not (yet) one of the list is shown by its name all the same
    picker->SetProperty( EWidgetProperty_Text, name );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::ShowRigButtons( void )
{GUCEF_TRACE;

    const bool named = !GetRigName().IsNULLOrEmpty();
    SetEnabledWithTooltip( GetWidget( "SaveAs" ), true, "Save the lights as a rig under another name" );
    SetEnabledWithTooltip( GetWidget( "Rename" ), named, "Give the rig another name" );
    SetEnabledWithTooltip( GetWidget( "Delete" ), named, "Delete the rig" );
    SetEnabledWithTooltip( GetWidget( "Reset" ), named && m_hasBuiltInOrigin,
                           m_hasBuiltInOrigin ? "Restore the built-in rig of this name" : "This rig has no built-in original" );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::ShowLightList( void )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Lights" );
    if ( GUCEF_NULL == list )
        return;
    CListbox::TStringVector rows;
    for ( UInt32 i=0; i<(UInt32)m_lights.size(); ++i )
    {
        CString row = IsLightEnabled( i ) ? "[x] " : "[  ] ";
        row += ReadText( m_lights[ i ], NameAttribute ) + "  (" + ReadText( m_lights[ i ], TypeAttribute ) + ", " + ReadText( m_lights[ i ], SpaceAttribute ) + ")";
        rows.push_back( row );
    }
    if ( !( list->GetItems() == rows ) )
        list->SetItems( rows );
    list->SetSelectedIndex( m_selectedLight );
    if ( m_selectedLight >= 0 )
        list->ScrollToRow( m_selectedLight );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::ShowLightButtons( void )
{GUCEF_TRACE;

    const bool selected = m_selectedLight >= 0 && m_selectedLight < (Int32) m_lights.size();
    const bool room = CanAddLight();
    const CString full = "A rig holds at most " + CORE::UInt32ToString( m_maxLights ) + " lights";
    SetEnabledWithTooltip( GetWidget( "AddLight" ), room, room ? CString( "Add a light" ) : full );
    SetEnabledWithTooltip( GetWidget( "DuplicateLight" ), room && selected, room ? CString( "Add a copy of the selected light" ) : full );
    SetEnabledWithTooltip( GetWidget( "RemoveLight" ), selected, "Remove the selected light" );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::ShowLight( void )
{GUCEF_TRACE;

    m_inspectorStale = false;
    if ( GUCEF_NULL == m_inspector )
        return;
    const bool selected = m_selectedLight >= 0 && m_selectedLight < (Int32) m_lights.size();
    CWidget* holder = GetWidget( "LightValues" );
    if ( GUCEF_NULL != holder )
        holder->SetBoolProperty( EWidgetProperty_Visible, selected );

    CORE::CDataNode data;
    data.SetName( LightNodeName );
    CPropertyInspectorForm::TDescriptorMap descriptors;
    if ( selected )
    {
        const CORE::CDataNode& light = m_lights[ m_selectedLight ];
        const bool isPoint = ReadText( light, TypeAttribute ) == TypePoint;
        const Float64 inner = ReadNumber( light, SpotInnerAttribute, DefaultSpotInner );
        const Float64 outer = ReadNumber( light, SpotOuterAttribute, DefaultSpotOuter );

        CString::StringVector types;
        types.push_back( TypeDirectional );
        types.push_back( TypePoint );
        types.push_back( TypeSpot );
        CString::StringVector spaces;
        spaces.push_back( SpaceCamera );
        spaces.push_back( SpaceWorld );

        descriptors[ NameAttribute ] = TDescriptor::Text().WithLabel( "Name" );
        descriptors[ TypeAttribute ] = TDescriptor::Choice( types ).WithLabel( "Type" );
        descriptors[ SpaceAttribute ] = TDescriptor::Choice( spaces ).WithLabel( "Space" ).WithTooltip( "camera: the light turns with the view; world: it stays around the content" );
        descriptors[ EnabledAttribute ] = TDescriptor::Boolean().WithLabel( "Enabled" );
        descriptors[ ColourAttribute ] = TDescriptor::Colour().WithLabel( "Colour" ).WithTooltip( "r,g,b with channels of 0 to 255, or #rrggbb; a light has no alpha" );
        descriptors[ IntensityAttribute ] = TDescriptor::NumberInRange( 0.0, 10.0, 2 ).WithLabel( "Intensity" ).WithTooltip( "Multiplies the colour, 0 to 10" );
        descriptors[ SpecularFactorAttribute ] = TDescriptor::NumberInRange( 0.0, 2.0, 2 ).WithLabel( "Specular" ).WithTooltip( "The specular part of the colour, 0 to 2" );
        descriptors[ AzimuthAttribute ] = TDescriptor::NumberInRange( -180.0, 180.0, 2 ).WithLabel( "Azimuth" ).WithUnit( "deg" ).WithTooltip( "Where the light comes from, -180 to 180: positive is to the right" );
        descriptors[ ElevationAttribute ] = TDescriptor::NumberInRange( -90.0, 90.0, 2 ).WithLabel( "Elevation" ).WithUnit( "deg" ).WithTooltip( "-90 to 90: positive is from above" );
        descriptors[ DistanceAttribute ] = TDescriptor::NumberInRange( 0.1f, 100.0, 2 ).WithLabel( "Distance" ).WithTooltip( "Point and spot lights: 0.1 to 100 bounds radii of the content" );
        descriptors[ RangeAttribute ] = TDescriptor::NumberInRange( 0.0, 1000.0, 2 ).WithLabel( "Range" ).WithTooltip( "Point and spot lights: attenuation range in bounds radii, 0 to 1000; 0 is no attenuation" );
        descriptors[ SpotInnerAttribute ] = TDescriptor::NumberInRange( 1.0, outer, 1 ).WithLabel( "Inner angle" ).WithUnit( "deg" ).WithTooltip( "Spot lights: 1 degree up to the outer angle" );
        descriptors[ SpotOuterAttribute ] = TDescriptor::NumberInRange( inner, 179.0, 1 ).WithLabel( "Outer angle" ).WithUnit( "deg" ).WithTooltip( "Spot lights: the inner angle up to 179 degrees" );
        TDescriptor castShadows = TDescriptor::Boolean().WithLabel( "Cast shadows" );
        if ( isPoint )
            castShadows = castShadows.AsReadOnly().WithTooltip( "Point lights cast no shadows" );
        descriptors[ CastShadowsAttribute ] = castShadows;

        // value nodes: the inspector shows them in this order
        AddInspectorValue( data, NameAttribute, CORE::CVariant( ReadText( light, NameAttribute ) ) );
        AddInspectorValue( data, TypeAttribute, CORE::CVariant( ReadText( light, TypeAttribute ) ) );
        AddInspectorValue( data, SpaceAttribute, CORE::CVariant( ReadText( light, SpaceAttribute ) ) );
        AddInspectorValue( data, EnabledAttribute, CORE::CVariant( IsLightEnabled( (UInt32) m_selectedLight ) ) );
        AddInspectorValue( data, ColourAttribute, CORE::CVariant( InspectorColourText( light, ColourAttribute ) ) );
        const CString* numbers[ 8 ] = { &IntensityAttribute, &SpecularFactorAttribute, &AzimuthAttribute, &ElevationAttribute,
                                        &DistanceAttribute, &RangeAttribute, &SpotInnerAttribute, &SpotOuterAttribute };
        for ( UInt32 i=0; i<8; ++i )
            AddInspectorValue( data, *numbers[ i ], CORE::CVariant( ReadText( light, *numbers[ i ] ) ) );
        AddInspectorValue( data, CastShadowsAttribute, CORE::CVariant( light.GetAttributeValueOrChildValueByName( CastShadowsAttribute ).AsBool( true, true ) ) );
    }

    const CString cursor = m_inspector->GetSelectedPath();
    m_inspector->ClearDescriptors();
    m_inspector->SetDataCopy( data );
    m_inspector->SetDescriptors( descriptors );
    if ( !cursor.IsNULLOrEmpty() )
        m_inspector->SelectPath( cursor );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::NotifyRig( const CORE::CEvent& eventId, const CString& rigName )
{GUCEF_TRACE;

    CORE::TCloneableString eventData( rigName );
    NotifyObservers( eventId, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::NotifyRigEdited( void )
{GUCEF_TRACE;

    NotifyRig( RigEditedEvent, GetRigName() );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnRigPicked( CORE::CNotifier* notifier    ,
                            const CORE::CEvent& eventId  ,
                            CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CWidget* picker = GetWidget( "Rig" );
    if ( GUCEF_NULL == picker )
        return;
    const Int32 index = picker->GetIntProperty( EWidgetProperty_SelectedIndex );
    if ( index >= 0 && index < (Int32) m_rigNames.size() )
        NotifyRig( RigSelectedEvent, CString( m_rigNames[ index ] ) );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnRigButtonActivated( CORE::CNotifier* notifier    ,
                                     const CORE::CEvent& eventId  ,
                                     CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == GetWidget( "SaveAs" ) )
        NotifyRig( RigSaveRequestedEvent, GetRigName() );
    else
    if ( notifier == GetWidget( "Rename" ) )
        NotifyRig( RigRenameRequestedEvent, GetRigName() );
    else
    if ( notifier == GetWidget( "Delete" ) )
        NotifyRig( RigDeleteRequestedEvent, GetRigName() );
    else
    if ( notifier == GetWidget( "Reset" ) )
        NotifyRig( RigResetRequestedEvent, GetRigName() );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnLightButtonActivated( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == GetWidget( "AddLight" ) )
        AddLight();
    else
    if ( notifier == GetWidget( "DuplicateLight" ) )
        DuplicateLight();
    else
    if ( notifier == GetWidget( "RemoveLight" ) )
        RemoveLight();
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnShadowsChanged( CORE::CNotifier* notifier    ,
                                 const CORE::CEvent& eventId  ,
                                 CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CWidget* widget = GetWidget( "Shadows" );
    if ( GUCEF_NULL == widget )
        return;
    const bool shadows = widget->GetBoolProperty( EWidgetProperty_Checked );
    if ( m_rig.GetAttributeValueOrChildValueByName( ShadowsAttribute ).AsBool( false, true ) == shadows )
        return;
    WriteValue( m_rig, ShadowsAttribute, CORE::CVariant( shadows ) );
    CWidget* mapSize = GetWidget( "ShadowMapSize" );
    if ( GUCEF_NULL != mapSize )
        mapSize->SetBoolProperty( EWidgetProperty_Enabled, shadows );
    NotifyRigEdited();
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnShadowMapSizeChanged( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CWidget* widget = GetWidget( "ShadowMapSize" );
    if ( GUCEF_NULL == widget )
        return;
    const Int32 index = widget->GetIntProperty( EWidgetProperty_SelectedIndex );
    if ( index < 0 || index >= (Int32) ShadowMapSizeCount ||
         m_rig.GetAttributeValueOrChildValueByName( ShadowMapSizeAttribute ).AsUInt32( DefaultShadowMapSize, true ) == ShadowMapSizes[ index ] )
        return;
    WriteValue( m_rig, ShadowMapSizeAttribute, CORE::CVariant( ShadowMapSizes[ index ] ) );
    NotifyRigEdited();
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnAmbientChanged( CORE::CNotifier* notifier    ,
                                 const CORE::CEvent& eventId  ,
                                 CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_ambientField )
        return;
    WriteText( m_rig, AmbientAttribute, ColourToSchema( m_ambientField->GetColour() ) );
    NotifyRigEdited();
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnLightPicked( CORE::CNotifier* notifier    ,
                              const CORE::CEvent& eventId  ,
                              CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Lights" );
    if ( GUCEF_NULL == list )
        return;
    const Int32 index = list->GetSelectedIndex();
    if ( index >= 0 && index != m_selectedLight )
        SelectLight( index );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnLightClicked( CORE::CNotifier* notifier    ,
                               const CORE::CEvent& eventId  ,
                               CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CPointerEventData* pointer = static_cast< CPointerEventData* >( eventData );
    CListbox* list = GetWidgetAs< CListbox >( "Lights" );
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == pointer || GUCEF_NULL == list || GUCEF_NULL == context || MOUSEBUTTON_LEFT != pointer->button )
        return;
    const Int32 row = list->GetRowAt( pointer->localY );
    if ( row < 0 || row >= (Int32) m_lights.size() )
        return;

    // the box is the start of the row
    Int32 width = 0, height = 0;
    context->MeasureText( list->GetPropertyRef( EWidgetProperty_Font ), "[x] ", 0, width, height );
    width += CListbox::ITEM_PADDING_LEFT;
    if ( width < 24 )
        width = 24;
    if ( pointer->localX >= width )
        return;
    SelectLight( row );
    SetLightEnabled( (UInt32) row, !IsLightEnabled( (UInt32) row ) );
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnLightKeyDown( CORE::CNotifier* notifier    ,
                               const CORE::CEvent& eventId  ,
                               CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CKeyEventData* key = static_cast< CKeyEventData* >( eventData );
    if ( GUCEF_NULL == key || key->handled || EVENTPHASE_TARGET != key->phase || INPUT::KEYCODE_SPACE != key->keyCode || m_selectedLight < 0 )
        return;
    SetLightEnabled( (UInt32) m_selectedLight, !IsLightEnabled( (UInt32) m_selectedLight ) );
    key->handled = true;
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnLightPropertyChanged( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == eventData || m_selectedLight < 0 || m_selectedLight >= (Int32) m_lights.size() )
        return;
    const CPropertyInspectorForm::TPropertyChange& change = static_cast< CPropertyInspectorForm::TPropertyChangedEventData* >( eventData )->GetData();
    CORE::CDataNode& light = m_lights[ m_selectedLight ];

    if ( NameAttribute == change.path && change.newValue.Trim( true ).Trim( false ).IsNULLOrEmpty() )
    {
        // a light keeps a name: the old one is shown again
        m_inspectorStale = true;
        return;
    }
    if ( EnabledAttribute == change.path || CastShadowsAttribute == change.path )
        WriteValue( light, change.path, CORE::CVariant( "true" == change.newValue ) );
    else
    if ( ColourAttribute == change.path )
    {
        CColour colour;
        if ( !CColour::FromString( change.newValue, colour ) )
            return;
        WriteText( light, change.path, ColourToSchema( colour ) );
    }
    else
        WriteText( light, change.path, change.newValue );

    // the type and the angles decide what other values may be; the inspector is given those after its edit is done
    if ( TypeAttribute == change.path || SpotInnerAttribute == change.path || SpotOuterAttribute == change.path )
        m_inspectorStale = true;
    ShowLightList();
    NotifyRigEdited();
}

/*-------------------------------------------------------------------------*/

void
CLightRigForm::OnFrameStarted( CORE::CNotifier* notifier    ,
                               const CORE::CEvent& eventId  ,
                               CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateMetrics();
    UpdateValueColumns();
    if ( m_inspectorStale )
        ShowLight();
}

/*-------------------------------------------------------------------------*/

const CString&
CLightRigForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CLightRigForm";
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
