/*
 *  AssetWorkbenchLib: the colour legend of the skin weight views, as a form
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

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CIStageSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H ? */

#include "AssetWorkbenchLib_CWeightLegendForm.h"

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/


CWeightLegendForm::CWeightLegendForm( void )
    : GUI::CFormEx()
    , m_title()
    , m_ramp( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWeightLegendForm::CWeightLegendForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_title()
    , m_ramp( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWeightLegendForm::~CWeightLegendForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWeightLegendForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "WeightLegendRoot", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "20,22,28,225" );
    CORE::CDataNode* title = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Title", "0,8 0,2", "1,-16 0,20" );
    Set( title, GUI::EWidgetProperty_TextColour, "236,238,244,255" );
    Set( title, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( title, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* ramp = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "Ramp", "0,8 0,24", "1,-16 0,34" );
    Set( ramp, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    for ( UInt32 i=0; i<Steps; ++i )
    {
        Float32 r = 0.0f, g = 0.0f, b = 0.0f;
        CIStageSkinWeightDisplay::GetHeatColour( ( (Float32) i + 0.5f ) / (Float32) Steps, r, g, b );
        const CORE::CString position = CORE::FloatToString( (Float32) i / (Float32) Steps ) + ",0 0,0";
        // a gap at every tenth: the contour lines
        const CORE::CString size = CORE::FloatToString( 1.0f / (Float32) Steps ) + ( 1 == i % 2 ? ",-1 0,14" : ",0 0,14" );
        CORE::CDataNode* step = GUI::CFormLayout::AddWidgetNode( *ramp, "Panel", "Step" + CORE::UInt32ToString( i ), position, size );
        Set( step, GUI::EWidgetProperty_BackgroundColour, CORE::Int32ToString( (Int32) ( r * 255.0f ) ) + "," + CORE::Int32ToString( (Int32) ( g * 255.0f ) ) + "," +
                                                          CORE::Int32ToString( (Int32) ( b * 255.0f ) ) + ",255" );
    }
    const char* const texts[ 3 ] = { "0 none", "0.5", "1 full" };
    // shares of the width, a pixel apart: they stay apart in a narrow legend
    const char* const positions[ 3 ] = { "0,0 0,15", "0.4,1 0,15", "0.6,2 0,15" };
    const char* const sizes[ 3 ] = { "0.4,0 0,18", "0.2,-1 0,18", "0.4,-2 0,18" };
    const char* const aligns[ 3 ] = { "Left", "Center", "Right" };
    for ( UInt32 i=0; i<3; ++i )
    {
        CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( *ramp, "Label", "Mark" + CORE::UInt32ToString( i ), positions[ i ], sizes[ i ] );
        Set( label, GUI::EWidgetProperty_Text, texts[ i ] );
        Set( label, GUI::EWidgetProperty_HTextAlign, aligns[ i ] );
        Set( label, GUI::EWidgetProperty_TextColour, "190,196,210,255" );
        Set( label, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    }
    if ( !LoadLayout( layout ) )
        return false;
    Show( m_title, m_ramp );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWeightLegendForm::Show( const CORE::CString& title, bool ramp )
{GUCEF_TRACE;

    m_title = title;
    m_ramp = ramp;
    GUI::CWidget* label = GetWidget( "Title" );
    if ( GUCEF_NULL != label && label->GetProperty( GUI::EWidgetProperty_Text ) != title )
    {
        label->SetProperty( GUI::EWidgetProperty_Text, title );
        label->SetProperty( GUI::EWidgetProperty_Tooltip, title );
    }
    GUI::CWidget* panel = GetWidget( "Ramp" );
    if ( GUCEF_NULL != panel && panel->IsVisible() != ramp )
        panel->SetVisibility( ramp );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWeightLegendForm::GetTitle( void ) const
{GUCEF_TRACE;

    return m_title;
}

/*-------------------------------------------------------------------------*/

bool
CWeightLegendForm::IsRampShown( void ) const
{GUCEF_TRACE;

    return m_ramp;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWeightLegendForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWeightLegendForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
