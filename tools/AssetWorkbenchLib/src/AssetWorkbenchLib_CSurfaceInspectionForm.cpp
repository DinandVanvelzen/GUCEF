/*
 *  AssetWorkbenchLib: the controls of the surface inspection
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

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H
#include "AssetWorkbenchLib_CSurfaceInspectionForm.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#include "AssetWorkbenchLib_CPackValueTableModel.h"
#define ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CEvent CSurfaceInspectionForm::ActionRequestedEvent = "GUCEF::ASSETWORKBENCH::CSurfaceInspectionForm::ActionRequestedEvent";
const CORE::CString CSurfaceInspectionForm::ActionView = "View";
const CORE::CString CSurfaceInspectionForm::ActionShown = "Shown";
const CORE::CString CSurfaceInspectionForm::ActionCamera = "Distance";
const CORE::CString CSurfaceInspectionForm::ActionTurn = "Turn";
const CORE::CString CSurfaceInspectionForm::ActionPart = "Part";
const CORE::CString CSurfaceInspectionForm::ActionSetPart = "SetPart";
const CORE::CString CSurfaceInspectionForm::ActionRemovePart = "RemovePart";
const CORE::CString CSurfaceInspectionForm::ActionSheet = "Sheet";
const CORE::CString CSurfaceInspectionForm::ActionClose = "Close";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ElevationWidget = "Elevation";
const char* const ImportanceWidget = "Importance";
const UInt32 ScaleColours = 5;

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{GUCEF_TRACE;

    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

/*-------------------------------------------------------------------------*/

/** A row of a label at the left and a widget at the right */
CORE::CDataNode*
AddRow( CORE::CDataNode& root, const char* type, const CORE::CString& name, const char* label, const char* tooltip, Int32 top )
{GUCEF_TRACE;

    const CORE::CString y = CORE::Int32ToString( top );
    CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( root, "Label", name + "Label", "0,8 0," + y, "0,104 0,28" );
    Set( text, GUI::EWidgetProperty_Text, label );
    Set( text, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( text, GUI::EWidgetProperty_Tooltip, tooltip );
    CORE::CDataNode* widget = GUI::CFormLayout::AddWidgetNode( root, type, name, "0,114 0," + y, "1,-122 0,28" );
    Set( widget, GUI::EWidgetProperty_Tooltip, tooltip );
    return widget;
}

/*-------------------------------------------------------------------------*/

void
AddChoice( CORE::CDataNode& root, const CORE::CString& name, const char* label, const char* tooltip, Int32 top, const CORE::CString& choices, const char* index )
{GUCEF_TRACE;

    CORE::CDataNode* widget = AddRow( root, "Combobox", name, label, tooltip, top );
    Set( widget, GUI::EWidgetProperty_Items, choices );
    Set( widget, GUI::EWidgetProperty_SelectedIndex, index );
}

/*-------------------------------------------------------------------------*/

void
AddButton( CORE::CDataNode& root, const CORE::CString& name, const char* text, const char* tooltip, bool isLeft, Int32 top )
{GUCEF_TRACE;

    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( root, "Button", name, CORE::CString( isLeft ? "0,8 0," : "0.5,4 0," ) + CORE::Int32ToString( top ), "0.5,-12 0,30" );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeChoices( const GUCEF::vector< Float32 >& values, const char* unit )
{GUCEF_TRACE;

    CORE::CString choices;
    for ( size_t v=0; v<values.size(); ++v )
        choices += ( choices.IsNULLOrEmpty() ? "" : "\n" ) + CPackValueTableModel::GetValueText( CORE::CVariant( values[ v ] ) ) + unit;
    return choices;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetScaleName( UInt32 colour, bool isText )
{GUCEF_TRACE;

    return ( isText ? "ScaleText" : "ScaleColour" ) + CORE::UInt32ToString( colour );
}

} // namespace

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::RegisterEvents( void )
{GUCEF_TRACE;

    ActionRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionForm::CSurfaceInspectionForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_distances()
    , m_elevations()
    , m_parts()
    , m_isUpdating( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionForm::~CSurfaceInspectionForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSurfaceInspectionForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CSurfaceInspectionForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionForm::Build( GUI::CWidget* placeholder, const GUCEF::vector< Float32 >& distances, const GUCEF::vector< Float32 >& elevations )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );
    m_distances = "By hand\n" + MakeChoices( distances, " m" );
    m_elevations = MakeChoices( elevations, " degrees" );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "SurfaceInspectionRoot", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* title = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Title", "0,8 0,6", "1,-16 0,26" );
    Set( title, GUI::EWidgetProperty_Text, "Surface" );
    Set( title, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( title, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    AddChoice( *root, ActionView, "View", "Materials, the texels per metre, the islands of the texture layout, the texels whose ray missed the source, or the importance of the parts", 36,
               "Materials\nTexel density\nTexture islands\nMissed rays\nImportance of parts", "0" );
    AddChoice( *root, ActionShown, "Model", "The result of the conversion, its source, or both beside each other with the source at the left", 68, "Result\nSource\nSide by side", "2" );
    AddChoice( *root, ActionCamera, "Distance", "Looks at the models from the distances that the bake is compared at; By hand frames them", 100, m_distances, "0" );
    AddChoice( *root, ElevationWidget, "From above", "How steep the camera of a distance looks down", 132, m_elevations, "0" );
    AddButton( *root, ActionTurn, "Turn", "To the next of the directions that the bake is compared from", true, 166 );
    AddButton( *root, ActionSheet, "Contact sheet", "Shows the pictures that the conversion compared: source, result and difference", false, 166 );
    CORE::CDataNode* part = AddRow( *root, "Combobox", ActionPart, "Part", "A node, submesh, material or joint of the source; in the view of the importance the others are dark", 204 );
    Set( part, GUI::EWidgetProperty_Items, "None" );
    Set( part, GUI::EWidgetProperty_SelectedIndex, "0" );
    AddRow( *root, "Editbox", ImportanceWidget, "Importance", "From 0 (only the shape counts) over 1 (the default) to 4: the part keeps more triangles and gets more texels", 236 );
    AddButton( *root, ActionSetPart, "Set importance", "Gives the part this importance in the pack item; the next build applies it", true, 270 );
    AddButton( *root, ActionRemovePart, "Default", "The part has the importance of what it is in again", false, 270 );
    for ( UInt32 c=0; c<ScaleColours; ++c )
    {
        const CORE::CString x = CPackValueTableModel::GetValueText( CORE::CVariant( 0.2f * (Float32) c ) );
        CORE::CDataNode* colour = GUI::CFormLayout::AddWidgetNode( *root, "Panel", GetScaleName( c, false ), x + "," + ( 0 == c ? "8" : "2" ) + " 0,310", "0.2,-6 0,12" );
        Set( colour, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
        CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( *root, "Label", GetScaleName( c, true ), x + "," + ( 0 == c ? "8" : "2" ) + " 0,324", "0.2,-6 0,20" );
        Set( text, GUI::EWidgetProperty_VTextAlign, "Center" );
    }
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,8 0,350", "1,-16 1,-392" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* close = GUI::CFormLayout::AddWidgetNode( *root, "Button", ActionClose, "0.5,4 1,-36", "0.5,-12 0,30" );
    Set( close, GUI::EWidgetProperty_Text, "Close" );
    Set( close, GUI::EWidgetProperty_Tooltip, "Shows the model of the workbench again" );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback callback( this, &CSurfaceInspectionForm::OnControlUsed );
    const CORE::CString* const buttons[ 5 ] = { &ActionTurn, &ActionSetPart, &ActionRemovePart, &ActionSheet, &ActionClose };
    for ( UInt32 b=0; b<5; ++b )
    {
        GUI::CWidget* widget = GetWidget( *buttons[ b ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, callback );
    }
    const CORE::CString choices[ 5 ] = { ActionView, ActionShown, ActionCamera, ElevationWidget, ActionPart };
    for ( UInt32 c=0; c<5; ++c )
    {
        GUI::CWidget* widget = GetWidget( choices[ c ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ValueChangedEvent, callback );
    }
    SetState( false, false, false );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::OnControlUsed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_isUpdating || GUCEF_NULL == notifier )
        return;
    const CORE::CString* const actions[ 9 ] = { &ActionView, &ActionShown, &ActionCamera, &ActionPart, &ActionTurn, &ActionSetPart, &ActionRemovePart, &ActionSheet, &ActionClose };
    CORE::TCloneableString data;
    if ( notifier == GetWidget( ElevationWidget ) )
        data.GetData() = ActionCamera;
    for ( UInt32 a=0; a<9; ++a )
        if ( notifier == GetWidget( *actions[ a ] ) )
            data.GetData() = *actions[ a ];
    if ( !data.GetData().IsNULLOrEmpty() )
        NotifyObservers( ActionRequestedEvent, &data );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceInspectionForm::Press( const CORE::CString& action )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( action );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnControlUsed( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CSurfaceInspectionForm::GetChoice( const char* widget ) const
{GUCEF_TRACE;

    GUI::CWidget* combo = const_cast< CSurfaceInspectionForm* >( this )->GetWidget( widget );
    return GUCEF_NULL != combo ? combo->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : -1;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetChoice( const char* widget, Int32 index )
{GUCEF_TRACE;

    GUI::CWidget* combo = GetWidget( widget );
    if ( GUCEF_NULL == combo || combo->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) == index )
        return;
    m_isUpdating = true;
    combo->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, index );
    m_isUpdating = false;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetWidgetText( const CORE::CString& widget, const CORE::CString& text )
{GUCEF_TRACE;

    GUI::CWidget* found = GetWidget( widget );
    if ( GUCEF_NULL == found || found->GetProperty( GUI::EWidgetProperty_Text ) == text )
        return;
    m_isUpdating = true;
    found->SetProperty( GUI::EWidgetProperty_Text, text );
    m_isUpdating = false;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetWidgetEnabled( const CORE::CString& widget, bool enabled )
{GUCEF_TRACE;

    GUI::CWidget* found = GetWidget( widget );
    if ( GUCEF_NULL != found && found->IsEnabled() != enabled )
        found->SetEnabled( enabled );
}

/*-------------------------------------------------------------------------*/

CSurfacePainter::EView
CSurfaceInspectionForm::GetView( void ) const
{GUCEF_TRACE;

    const Int32 choice = GetChoice( ActionView.C_String() );
    return choice > 0 && choice < (Int32) CSurfacePainter::VIEW_COUNT ? (CSurfacePainter::EView) choice : CSurfacePainter::VIEW_SHADED;
}

/*-------------------------------------------------------------------------*/

CSurfaceInspectionView::EShown
CSurfaceInspectionForm::GetShown( void ) const
{GUCEF_TRACE;

    const Int32 choice = GetChoice( ActionShown.C_String() );
    return choice >= 0 && choice < (Int32) CSurfaceInspectionView::SHOWN_COUNT ? (CSurfaceInspectionView::EShown) choice : CSurfaceInspectionView::SHOWN_BOTH;
}

/*-------------------------------------------------------------------------*/

Int32
CSurfaceInspectionForm::GetDistance( void ) const
{GUCEF_TRACE;

    return GetChoice( ActionCamera.C_String() ) - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CSurfaceInspectionForm::GetElevation( void ) const
{GUCEF_TRACE;

    const Int32 choice = GetChoice( ElevationWidget );
    return choice > 0 ? (UInt32) choice : 0;
}

/*-------------------------------------------------------------------------*/

Int32
CSurfaceInspectionForm::GetPart( void ) const
{GUCEF_TRACE;

    return GetChoice( ActionPart.C_String() ) - 1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceInspectionForm::GetImportance( void ) const
{GUCEF_TRACE;

    GUI::CWidget* widget = const_cast< CSurfaceInspectionForm* >( this )->GetWidget( ImportanceWidget );
    return GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetImportance( const CORE::CString& text )
{GUCEF_TRACE;

    SetWidgetText( ImportanceWidget, text );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetTitle( const CORE::CString& title )
{GUCEF_TRACE;

    SetWidgetText( "Title", title );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetView( CSurfacePainter::EView view )
{GUCEF_TRACE;

    SetChoice( ActionView.C_String(), (Int32) view );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetShown( CSurfaceInspectionView::EShown shown )
{GUCEF_TRACE;

    SetChoice( ActionShown.C_String(), (Int32) shown );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetCamera( Int32 distance, UInt32 elevation )
{GUCEF_TRACE;

    SetChoice( ActionCamera.C_String(), distance + 1 );
    SetChoice( ElevationWidget, (Int32) elevation );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetParts( const CModelPartImportance::TPartVector& parts, Int32 picked )
{GUCEF_TRACE;

    CORE::CString choices = "None";
    for ( size_t p=0; p<parts.size(); ++p )
        choices += CORE::CString( "\n" ) + CModelPartImportance::CPart::KindToString( parts[ p ].m_kind ) + " " + parts[ p ].m_name + ": " + CPackValueTableModel::GetValueText( CORE::CVariant( parts[ p ].m_importance ) );
    GUI::CWidget* combo = GetWidget( ActionPart );
    if ( GUCEF_NULL != combo && choices != m_parts )
    {
        m_parts = choices;
        m_isUpdating = true;
        combo->SetProperty( GUI::EWidgetProperty_Items, choices );
        m_isUpdating = false;
    }
    SetChoice( ActionPart.C_String(), picked + 1 );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetState( bool canSetParts, bool isPartNamed, bool hasSheet )
{GUCEF_TRACE;

    SetWidgetEnabled( ImportanceWidget, canSetParts );
    SetWidgetEnabled( ActionSetPart, canSetParts );
    SetWidgetEnabled( ActionRemovePart, canSetParts && isPartNamed );
    SetWidgetEnabled( ActionSheet, hasSheet );
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetScale( CSurfacePainter::EView view, const CORE::CString::StringVector& texts )
{GUCEF_TRACE;

    // a quarter, half, once, twice and four times the wanted density; or the importance 0 to 4
    static const Float32 densities[ ScaleColours ] = { 0.25f, 0.5f, 1.0f, 2.0f, 4.0f };
    for ( UInt32 c=0; c<ScaleColours; ++c )
    {
        const bool isShown = c < texts.size();
        Float32 colour[ 3 ] = { 0.0f, 0.0f, 0.0f };
        if ( CSurfacePainter::VIEW_IMPORTANCE == view )
            CSurfacePainter::GetImportanceColour( (Float32) c, colour );
        else
            CSurfacePainter::GetDensityColour( densities[ c ], 1.0f, colour );
        CORE::CString value;
        for ( UInt32 k=0; k<3; ++k )
            value += CORE::UInt32ToString( (UInt32) ( 255.0f * colour[ k ] + 0.5f ) ) + ",";
        GUI::CWidget* panel = GetWidget( GetScaleName( c, false ) );
        value = isShown ? value + "255" : CORE::CString( "0,0,0,0" );
        if ( GUCEF_NULL != panel && panel->GetProperty( GUI::EWidgetProperty_BackgroundColour ) != value )
            panel->SetProperty( GUI::EWidgetProperty_BackgroundColour, value );
        SetWidgetText( GetScaleName( c, true ), isShown ? texts[ c ] : CORE::CString::Empty );
    }
}

/*-------------------------------------------------------------------------*/

void
CSurfaceInspectionForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label || label->GetProperty( GUI::EWidgetProperty_Text ) == status )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceInspectionForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* label = const_cast< CSurfaceInspectionForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != label ? label->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
