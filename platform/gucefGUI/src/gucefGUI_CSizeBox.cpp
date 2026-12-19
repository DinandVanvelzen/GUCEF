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

#include "gucefGUI_CSizeBox.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The limit of one axis: the part of the parent and the pixels (scaled), 0 when the text is empty or not a vector */
void
ReadLimit( const CString& text, const CRect& area, Float32 scaleX, Float32 scaleY, Int32& width, Int32& height )
{
    width = 0;
    height = 0;
    CUVector limit;
    if ( text.IsNULLOrEmpty() || !CUVector::FromString( text, limit ) )
        return;
    CUDim x( limit.GetX().GetRelativeValue(), CLayoutSlot::ScaleLength( limit.GetX().GetPixelValue(), scaleX ) );
    CUDim y( limit.GetY().GetRelativeValue(), CLayoutSlot::ScaleLength( limit.GetY().GetPixelValue(), scaleY ) );
    width = x.Resolve( area.width );
    height = y.Resolve( area.height );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSizeBox::CSizeBox( void )
    : CPanel( "SizeBox" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSizeBox::CSizeBox( const CString& widgetTypeName )
    : CPanel( widgetTypeName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSizeBox::~CSizeBox()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidget*
CSizeBox::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CSizeBox();
}

/*-------------------------------------------------------------------------*/

bool
CSizeBox::GetNaturalSize( Int32& width, Int32& height ) const
{GUCEF_TRACE;

    return GetExtentNaturalSize( width, height );
}

/*-------------------------------------------------------------------------*/

void
CSizeBox::AdjustSize( Int32& width, Int32& height, const CRect& area ) const
{GUCEF_TRACE;

    Float32 scaleX = 1.0f, scaleY = 1.0f;
    const CGUIContext* context = GetContext();
    if ( GUCEF_NULL != context )
        context->GetLayoutScale( *this, scaleX, scaleY );

    const Int32 widthOverride = GetIntProperty( EWidgetProperty_WidthOverride );
    const Int32 heightOverride = GetIntProperty( EWidgetProperty_HeightOverride );
    if ( widthOverride > 0 )
        width = CLayoutSlot::ScaleLength( widthOverride, scaleX );
    if ( heightOverride > 0 )
        height = CLayoutSlot::ScaleLength( heightOverride, scaleY );

    Int32 limitWidth = 0, limitHeight = 0;
    ReadLimit( GetPropertyRef( EWidgetProperty_MinSize ), area, scaleX, scaleY, limitWidth, limitHeight );
    if ( limitWidth > 0 && width < limitWidth )
        width = limitWidth;
    if ( limitHeight > 0 && height < limitHeight )
        height = limitHeight;
    ReadLimit( GetPropertyRef( EWidgetProperty_MaxSize ), area, scaleX, scaleY, limitWidth, limitHeight );
    if ( limitWidth > 0 && width > limitWidth )
        width = limitWidth;
    if ( limitHeight > 0 && height > limitHeight )
        height = limitHeight;
}

/*-------------------------------------------------------------------------*/

const CString&
CSizeBox::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CSizeBox";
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
