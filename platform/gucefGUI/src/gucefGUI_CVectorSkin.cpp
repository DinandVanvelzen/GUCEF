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

#include "gucefGUI_CVectorSkin.h"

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

CVectorSkin::CVectorSkin( void )
    : CISkin()                                  ,
      m_drawing()                               ,
      m_fit( CDrawSurface::VECTORFIT_UNITS )    ,
      m_parameters()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVectorSkin::CVectorSkin( const CString& drawing, CDrawSurface::EVectorFit fit, const CString& parameters )
    : CISkin()          ,
      m_drawing( drawing ) ,
      m_fit( fit )      ,
      m_parameters( parameters )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVectorSkin::~CVectorSkin()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CVectorSkin::SetDrawing( const CString& drawing )
{GUCEF_TRACE;

    m_drawing = drawing;
}

/*-------------------------------------------------------------------------*/

const CString&
CVectorSkin::GetDrawing( void ) const
{GUCEF_TRACE;

    return m_drawing;
}

/*-------------------------------------------------------------------------*/

void
CVectorSkin::SetFit( CDrawSurface::EVectorFit fit )
{GUCEF_TRACE;

    m_fit = fit;
}

/*-------------------------------------------------------------------------*/

CDrawSurface::EVectorFit
CVectorSkin::GetFit( void ) const
{GUCEF_TRACE;

    return m_fit;
}

/*-------------------------------------------------------------------------*/

void
CVectorSkin::SetParameters( const CString& parameters )
{GUCEF_TRACE;

    m_parameters = parameters;
}

/*-------------------------------------------------------------------------*/

const CString&
CVectorSkin::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

const CString&
CVectorSkin::GetKind( void ) const
{GUCEF_TRACE;

    static const CString kind = "vector";
    return kind;
}

/*-------------------------------------------------------------------------*/

bool
CVectorSkin::PaintInState( const CWidget& widget, CGUIContext& context, const CRect& area, CDrawSurface::TCommandVector& commands, UInt32 state ) const
{GUCEF_TRACE;

    if ( area.IsEmpty() || !context.HasVectorDrawing( m_drawing ) )
        return false;

    CString parameters = "state=";
    parameters += GetStateName( state );
    parameters += 0 != ( state & CWidget::STATE_FOCUSED ) ? ";focus=1" : ";focus=0";
    parameters += 0 != ( state & CWidget::STATE_CHECKED ) ? ";checked=1" : ";checked=0";
    parameters += ";width=";
    parameters += CORE::Int32ToString( area.width );
    parameters += ";height=";
    parameters += CORE::Int32ToString( area.height );
    if ( !m_parameters.IsNULLOrEmpty() )
    {
        parameters += ';';
        parameters += m_parameters;
    }

    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_VECTOR;
    command.image = m_drawing;
    command.rect = area;
    command.text = parameters;
    command.x0 = (Int32) m_fit;
    command.y0 = (Int32) context.GetVectorRevision();    // a drawing that is replaced makes the command another one for the drivers that keep what they built
    command.colour = CColour( 255, 255, 255, 255 );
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
