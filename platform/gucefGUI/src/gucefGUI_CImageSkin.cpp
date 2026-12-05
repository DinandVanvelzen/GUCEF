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
//      INCLUDES                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#include "gucefGUI_CWidgetPainter.h"
#define GUCEF_GUI_CWIDGETPAINTER_H
#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */

#include "gucefGUI_CImageSkin.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CImageSkin::CImageSkin( void )
    : CISkin()      ,
      m_normal()    ,
      m_hover()     ,
      m_pressed()   ,
      m_disabled()  ,
      m_focus()     ,
      m_checked()   ,
      m_insets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImageSkin::~CImageSkin()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CImageSkin::SetNormalImage( const CString& image )
{GUCEF_TRACE;

    m_normal = image;
}

/*-------------------------------------------------------------------------*/

void
CImageSkin::SetHoverImage( const CString& image )
{GUCEF_TRACE;

    m_hover = image;
}

/*-------------------------------------------------------------------------*/

void
CImageSkin::SetPressedImage( const CString& image )
{GUCEF_TRACE;

    m_pressed = image;
}

/*-------------------------------------------------------------------------*/

void
CImageSkin::SetDisabledImage( const CString& image )
{GUCEF_TRACE;

    m_disabled = image;
}

/*-------------------------------------------------------------------------*/

void
CImageSkin::SetFocusImage( const CString& image )
{GUCEF_TRACE;

    m_focus = image;
}

/*-------------------------------------------------------------------------*/

void
CImageSkin::SetCheckedImage( const CString& image )
{GUCEF_TRACE;

    m_checked = image;
}

/*-------------------------------------------------------------------------*/

void
CImageSkin::SetInsets( const CRect& insets )
{GUCEF_TRACE;

    m_insets = insets;
}

/*-------------------------------------------------------------------------*/

const CRect&
CImageSkin::GetInsets( void ) const
{GUCEF_TRACE;

    return m_insets;
}

/*-------------------------------------------------------------------------*/

const CString&
CImageSkin::GetImageFor( UInt32 state ) const
{GUCEF_TRACE;

    if ( 0 != ( state & CWidget::STATE_DISABLED ) && !m_disabled.IsNULLOrEmpty() )
        return m_disabled;
    if ( 0 != ( state & CWidget::STATE_FOCUSED ) && !m_focus.IsNULLOrEmpty() )
        return m_focus;
    if ( 0 != ( state & CWidget::STATE_PRESSED ) && 0 != ( state & CWidget::STATE_HOVERED ) && !m_pressed.IsNULLOrEmpty() )
        return m_pressed;
    if ( 0 != ( state & CWidget::STATE_HOVERED ) && !m_hover.IsNULLOrEmpty() )
        return m_hover;
    if ( 0 != ( state & CWidget::STATE_CHECKED ) && !m_checked.IsNULLOrEmpty() )
        return m_checked;
    return m_normal;
}

/*-------------------------------------------------------------------------*/

const CString&
CImageSkin::GetKind( void ) const
{GUCEF_TRACE;

    static const CString kind = "image";
    return kind;
}

/*-------------------------------------------------------------------------*/

bool
CImageSkin::PaintInState( const CWidget& widget, CGUIContext& context, const CRect& area, CDrawSurface::TCommandVector& commands, UInt32 state ) const
{GUCEF_TRACE;

    const CString& image = GetImageFor( state );
    if ( image.IsNULLOrEmpty() || area.IsEmpty() )
        return false;
    Int32 width = 0, height = 0;
    if ( !context.GetImageLogicalSize( image, width, height ) )
        return false;
    const CColour white( 255, 255, 255, 255 );
    const bool inParts = m_insets.left > 0 || m_insets.top > 0 || m_insets.width > 0 || m_insets.height > 0;
    if ( inParts && CWidgetPainter::PaintNineParts( commands, context, image, area, m_insets, white ) )
        return true;

    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_IMAGE;
    command.image = image;
    command.rect = area;
    command.colour = white;
    commands.push_back( command );
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
