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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CLAYOUTSLOT_H
#include "gucefGUI_CLayoutSlot.h"
#define GUCEF_GUI_CLAYOUTSLOT_H
#endif /* GUCEF_GUI_CLAYOUTSLOT_H ? */

#include "gucefGUI_CPanel.h"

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

CPanel::CPanel( void )
    : CWidget( "Panel" )
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CPanel::CPanel( const CString& widgetTypeName )
    : CWidget( widgetTypeName )
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CPanel::~CPanel()
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CWidget*
CPanel::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CPanel();
}

/*-------------------------------------------------------------------------*/

bool
CPanel::GetNaturalSize( Int32& width, Int32& height ) const
{GUCEF_TRACE;

    width = height = 0;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return false;

    const CString& type = GetType();
    if ( type == "HBox" || type == "VBox" )
        return GetStackNaturalSize( type == "HBox", width, height );

    CString image = GetProperty( EWidgetProperty_BackgroundImage );
    return !image.IsNULLOrEmpty() && context->GetImageLogicalSize( image, width, height );
}

/*-------------------------------------------------------------------------*/

bool
CPanel::GetStackNaturalSize( bool horizontal, Int32& width, Int32& height ) const
{GUCEF_TRACE;

    width = height = 0;
    if ( GUCEF_NULL == GetContext() )
        return false;

    Float32 scaleX = 1.0f, scaleY = 1.0f;
    GetContext()->GetLayoutScale( *this, scaleX, scaleY );
    Int32 padding = CLayoutSlot::ScaleLength( GetIntProperty( EWidgetProperty_Padding ), scaleX );
    Int32 spacing = CLayoutSlot::ScaleLength( GetIntProperty( EWidgetProperty_Spacing ), horizontal ? scaleX : scaleY );
    Int32 count = 0;
    const TWidgetVector& children = GetChildren();
    for ( UInt32 i=0; i<(UInt32)children.size(); ++i )
    {
        if ( !children[ i ]->IsVisible() )
            continue;
        CUVector size;
        children[ i ]->GetSize( size );
        Int32 w = CLayoutSlot::ScaleLength( size.GetX().GetPixelValue(), scaleX );
        Int32 h = CLayoutSlot::ScaleLength( size.GetY().GetPixelValue(), scaleY );

        // a child that is as high as its own children need (a group box, a container with AutoHeight) counts with that height
        Int32 childWidth = 0, childHeight = 0;
        if ( children[ i ]->GetBoolProperty( EWidgetProperty_AutoHeight ) && children[ i ]->GetNaturalSize( childWidth, childHeight ) )
            h = childHeight;
        if ( horizontal )
        {
            width += w;
            if ( h > height ) height = h;
        }
        else
        {
            height += h;
            if ( w > width ) width = w;
        }
        ++count;
    }
    if ( count > 1 )
    {
        if ( horizontal ) width += ( count - 1 ) * spacing;
        else height += ( count - 1 ) * spacing;
    }
    width += 2 * padding;
    height += 2 * padding;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPanel::GetExtentNaturalSize( Int32& width, Int32& height ) const
{GUCEF_TRACE;

    width = height = 0;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return false;

    Float32 scaleX = 1.0f, scaleY = 1.0f;
    context->GetLayoutScale( *this, scaleX, scaleY );
    const TWidgetVector& children = GetChildren();
    for ( UInt32 i=0; i<(UInt32)children.size(); ++i )
    {
        const CWidget& child = *children[ i ];
        if ( !child.IsVisible() )
            continue;
        Int32 w = 0, h = 0;
        if ( child.GetPropertyRef( EWidgetProperty_Size ).IsNULLOrEmpty() )
        {
            child.GetNaturalSize( w, h );
        }
        else
        {
            CUVector size;
            child.GetSize( size );
            w = CLayoutSlot::ScaleLength( size.GetX().GetPixelValue(), scaleX );
            h = CLayoutSlot::ScaleLength( size.GetY().GetPixelValue(), scaleY );
        }
        CLayoutSlot slot( child, scaleX, scaleY );
        w += slot.GetPaddingLeft() + slot.GetPaddingRight();
        h += slot.GetPaddingTop() + slot.GetPaddingBottom();
        if ( w > width ) width = w;
        if ( h > height ) height = h;
    }
    const Int32 padding = CLayoutSlot::ScaleLength( GetIntProperty( EWidgetProperty_Padding ), scaleX );
    width += 2 * padding;
    height += 2 * padding;
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CPanel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CPanel";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
