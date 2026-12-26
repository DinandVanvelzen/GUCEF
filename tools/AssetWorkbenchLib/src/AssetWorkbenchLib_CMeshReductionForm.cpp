/*
 *  AssetWorkbenchLib: the form that reduces the triangles of a model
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "AssetWorkbenchLib_CMeshReductionForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CMeshReductionForm::ActionRequestedEvent = "GUCEF::ASSETWORKBENCH::CMeshReductionForm::ActionRequestedEvent";

const CORE::CString CMeshReductionForm::ActionReduce = "Reduce";
const CORE::CString CMeshReductionForm::ActionToggle = "Toggle";
const CORE::CString CMeshReductionForm::ActionSave = "Save";
const CORE::CString CMeshReductionForm::ActionKeep = "Keep";
const CORE::CString CMeshReductionForm::ActionInspect = "Inspect";
const CORE::CString CMeshReductionForm::ActionClose = "Close";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const FoliageNames[ 3 ] = { "auto", "on", "off" };
const UInt32 MethodCount = 5;
const char* const MethodNames[ MethodCount ] = { "auto", "keep", "rebake", "newLayout", "leave" };
const UInt32 TextureSizeCount = 6;
const char* const TextureSizes[ TextureSizeCount ] = { "", "256", "512", "1024", "2048", "4096" };

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{GUCEF_TRACE;

    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}
/*-------------------------------------------------------------------------*/
/** A row of a label at the left and a widget at the right */
CORE::CDataNode*
AddRow( CORE::CDataNode& root, const char* type, const char* name, const char* label, const char* tooltip, Int32 top )
{GUCEF_TRACE;

    const CORE::CString y = CORE::Int32ToString( top );
    CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( root, "Label", CORE::CString( name ) + "Label", "0,8 0," + y, "0.5,-12 0,30" );
    Set( text, GUI::EWidgetProperty_Text, label );
    Set( text, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( text, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( text, GUI::EWidgetProperty_Tooltip, tooltip );
    CORE::CDataNode* widget = GUI::CFormLayout::AddWidgetNode( root, type, name, "0.5,0 0," + y, "0.5,-8 0,30" );
    Set( widget, GUI::EWidgetProperty_Tooltip, tooltip );
    return widget;
}
/*-------------------------------------------------------------------------*/
void
AddButton( CORE::CDataNode& root, const CORE::CString& name, const char* text, const char* tooltip, const char* x, const char* width, Int32 top )
{GUCEF_TRACE;

    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( root, "Button", name, CORE::CString( x ) + " 0," + CORE::Int32ToString( top ), CORE::CString( width ) + " 0,32" );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
}

} // namespace

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CMeshReductionForm::RegisterEvents( void )
{GUCEF_TRACE;

    ActionRequestedEvent.Initialize();
}
/*-------------------------------------------------------------------------*/
CMeshReductionForm::CMeshReductionForm( void )
    : GUI::CFormEx()
{GUCEF_TRACE;

    RegisterEvents();
}
/*-------------------------------------------------------------------------*/
CMeshReductionForm::CMeshReductionForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
{GUCEF_TRACE;

    RegisterEvents();
}
/*-------------------------------------------------------------------------*/
CMeshReductionForm::~CMeshReductionForm()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/
const CORE::CString&
CMeshReductionForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CMeshReductionForm";
    return classTypeName;
}
/*-------------------------------------------------------------------------*/
bool
CMeshReductionForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "MeshReductionRoot", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* title = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Title", "0,8 0,6", "1,-16 0,26" );
    Set( title, GUI::EWidgetProperty_Text, "Reduce triangles" );
    Set( title, GUI::EWidgetProperty_VTextAlign, "Center" );

    CORE::CDataNode* target = AddRow( *root, "Editbox", "Target", "Triangles to keep", "A percentage (25%), a part (0.25) or a number of triangles for the whole model (4000); empty when only the deviation counts", 38 );
    Set( target, GUI::EWidgetProperty_Text, "50%" );
    AddRow( *root, "Editbox", "Deviation", "Largest deviation", "How far the surface may move at most, as a part of the largest side of a mesh (0.01); empty for no limit", 74 );
    CORE::CDataNode* foliage = AddRow( *root, "Combobox", "Foliage", "Leaf cards", "Auto merges the loose cards of leaves into larger ones so that a crown stays dense; Off reduces them like any other surface (fences, signs)", 110 );
    Set( foliage, GUI::EWidgetProperty_Items, "Auto\nOn\nOff" );
    Set( foliage, GUI::EWidgetProperty_SelectedIndex, "0" );

    CORE::CDataNode* method = AddRow( *root, "Combobox", "TextureMethod", "Textures", "Auto takes the best for the model. Keep resamples them, bake makes them again from the original in the same layout, a new layout is for a strong reduction, unchanged leaves them", 146 );
    Set( method, GUI::EWidgetProperty_Items, "Auto\nKeep the layout\nBake again\nNew layout\nUnchanged" );
    Set( method, GUI::EWidgetProperty_SelectedIndex, "0" );
    CORE::CDataNode* size = AddRow( *root, "Combobox", "TextureSize", "Texture size", "The side of the textures that are made, in texels; Auto takes it from the surface and the nearest view", 182 );
    Set( size, GUI::EWidgetProperty_Items, "Auto\n256\n512\n1024\n2048\n4096" );
    Set( size, GUI::EWidgetProperty_SelectedIndex, "0" );
    AddRow( *root, "Editbox", "PixelSize", "Nearest pixel (m)", "The side of a pixel on the model at the nearest view, in metres: an automatic texture size follows it (0.02); empty takes the size from the textures of the original", 218 );
    AddButton( *root, ActionReduce, "Reduce", "Makes a reduced copy of the model in the cache and shows it; the model itself stays as it is", "0,8", "0.5,-12", 258 );
    AddButton( *root, ActionToggle, "Show original", "Switches the view between the original and the reduced model", "0.5,4", "0.5,-12", 258 );
    AddButton( *root, ActionSave, "Save copy...", "Saves the reduced model as glTF with its textures in a new folder", "0,8", "0.5,-12", 296 );
    AddButton( *root, ActionKeep, "Keep for asset", "Puts the reduction into the import settings of this asset of the store: published as a revision, it counts for every later conversion", "0.5,4", "0.5,-12", 296 );
    AddButton( *root, ActionInspect, "Inspect surface", "Shows the original beside the reduced model, with the texel density, the islands of the textures and what the bake missed", "0,8", "0.5,-12", 334 );
    AddButton( *root, ActionClose, "Close", "Shows the original and closes the form", "0.5,4", "0.5,-12", 334 );
    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Status", "0,8 0,374", "1,-16 1,-382" );
    Set( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    Set( status, GUI::EWidgetProperty_WordWrap, "true" );
    Set( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return LoadLayout( layout );
}
/*-------------------------------------------------------------------------*/
void
CMeshReductionForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback callback( this, &CMeshReductionForm::OnButtonActivated );
    const CORE::CString* const buttons[ 6 ] = { &ActionReduce, &ActionToggle, &ActionSave, &ActionKeep, &ActionInspect, &ActionClose };
    for ( UInt32 i=0; i<6; ++i )
    {
        GUI::CWidget* widget = GetWidget( *buttons[ i ] );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, callback );
    }
    SetState( true, false, false, false );
}
/*-------------------------------------------------------------------------*/
CORE::CString
CMeshReductionForm::GetText( const char* widget ) const
{GUCEF_TRACE;

    GUI::CWidget* found = const_cast< CMeshReductionForm* >( this )->GetWidget( widget );
    return GUCEF_NULL != found ? found->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
}
/*-------------------------------------------------------------------------*/
CORE::CString
CMeshReductionForm::GetTarget( void ) const
{GUCEF_TRACE;

    return GetText( "Target" );
}
/*-------------------------------------------------------------------------*/
CORE::CString
CMeshReductionForm::GetDeviation( void ) const
{GUCEF_TRACE;

    return GetText( "Deviation" );
}
/*-------------------------------------------------------------------------*/
CORE::CString
CMeshReductionForm::GetFoliage( void ) const
{GUCEF_TRACE;

    GUI::CWidget* combo = const_cast< CMeshReductionForm* >( this )->GetWidget( "Foliage" );
    const Int32 index = GUCEF_NULL != combo ? combo->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : 0;
    return FoliageNames[ index > 0 && index < 3 ? index : 0 ];
}
/*-------------------------------------------------------------------------*/
void
CMeshReductionForm::SetFields( const CORE::CString& target, const CORE::CString& deviation, const CORE::CString& foliage )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "Target" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, target );
    widget = GetWidget( "Deviation" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, deviation );
    widget = GetWidget( "Foliage" );
    for ( Int32 i=0; i<3 && GUCEF_NULL != widget; ++i )
        if ( foliage == FoliageNames[ i ] )
            widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, i );
}
/*-------------------------------------------------------------------------*/

CORE::CString
CMeshReductionForm::GetTextureMethod( void ) const
{GUCEF_TRACE;

    GUI::CWidget* combo = const_cast< CMeshReductionForm* >( this )->GetWidget( "TextureMethod" );
    const Int32 index = GUCEF_NULL != combo ? combo->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : 0;
    return MethodNames[ index > 0 && index < (Int32) MethodCount ? index : 0 ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshReductionForm::GetTextureSize( void ) const
{GUCEF_TRACE;

    GUI::CWidget* combo = const_cast< CMeshReductionForm* >( this )->GetWidget( "TextureSize" );
    const Int32 index = GUCEF_NULL != combo ? combo->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : 0;
    return TextureSizes[ index > 0 && index < (Int32) TextureSizeCount ? index : 0 ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshReductionForm::GetPixelSize( void ) const
{GUCEF_TRACE;

    return GetText( "PixelSize" );
}

/*-------------------------------------------------------------------------*/

void
CMeshReductionForm::SetTextureFields( const CORE::CString& method, const CORE::CString& textureSize, const CORE::CString& pixelSize )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "TextureMethod" );
    for ( UInt32 i=0; i<MethodCount && GUCEF_NULL != widget; ++i )
        if ( method == MethodNames[ i ] )
            widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, (Int32) i );
    widget = GetWidget( "TextureSize" );
    for ( UInt32 i=0; i<TextureSizeCount && GUCEF_NULL != widget; ++i )
        if ( textureSize == TextureSizes[ i ] )
            widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, (Int32) i );
    widget = GetWidget( "PixelSize" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, pixelSize );
}

/*-------------------------------------------------------------------------*/
void
CMeshReductionForm::SetButtonEnabled( const CORE::CString& name, bool enabled )
{GUCEF_TRACE;

    GUI::CWidget* button = GetWidget( name );
    if ( GUCEF_NULL != button && button->IsEnabled() != enabled )
        button->SetEnabled( enabled );
}
/*-------------------------------------------------------------------------*/
void
CMeshReductionForm::SetState( bool canReduce, bool hasResult, bool showsReduced, bool canKeep )
{GUCEF_TRACE;

    SetButtonEnabled( ActionReduce, canReduce );
    SetButtonEnabled( ActionToggle, canReduce && hasResult );
    SetButtonEnabled( ActionSave, canReduce && hasResult );
    SetButtonEnabled( ActionInspect, canReduce );
    SetButtonEnabled( ActionKeep, canReduce && hasResult && canKeep );
    GUI::CWidget* toggle = GetWidget( ActionToggle );
    const CORE::CString text = showsReduced || !hasResult ? "Show original" : "Show reduced";
    if ( GUCEF_NULL != toggle && toggle->GetProperty( GUI::EWidgetProperty_Text ) != text )
        toggle->SetProperty( GUI::EWidgetProperty_Text, text );
}
/*-------------------------------------------------------------------------*/
void
CMeshReductionForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* label = GetWidget( "Status" );
    if ( GUCEF_NULL == label || label->GetProperty( GUI::EWidgetProperty_Text ) == status )
        return;
    label->SetProperty( GUI::EWidgetProperty_Text, status );
    label->SetProperty( GUI::EWidgetProperty_Tooltip, status );
}
/*-------------------------------------------------------------------------*/
CORE::CString
CMeshReductionForm::GetStatus( void ) const
{GUCEF_TRACE;

    return GetText( "Status" );
}
/*-------------------------------------------------------------------------*/
bool
CMeshReductionForm::Press( const CORE::CString& action )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( action );
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}
/*-------------------------------------------------------------------------*/
void
CMeshReductionForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::CString* const buttons[ 6 ] = { &ActionReduce, &ActionToggle, &ActionSave, &ActionKeep, &ActionInspect, &ActionClose };
    for ( UInt32 i=0; i<6; ++i )
    {
        if ( GUCEF_NULL == notifier || notifier != GetWidget( *buttons[ i ] ) )
            continue;
        CORE::TCloneableString data( *buttons[ i ] );
        NotifyObservers( ActionRequestedEvent, &data );
        return;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
