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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefGUI_CDrawSurface.h"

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

CDrawSurface::SCommand::SCommand( void )
    : type( COMMAND_FILLRECT )
    , rect()
    , source()
    , x0( 0 )
    , y0( 0 )
    , x1( 0 )
    , y1( 0 )
    , thickness( 1 )
    , colour()
    , image()
    , font()
    , text()
    , points()
    , textFlags( TEXTFLAG_NONE )
    , textArea()
    , effect()
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CDrawSurface::CDrawSurface( void )
    : CWidget( "DrawSurface" )
    , m_building()
    , m_overlay()
    , m_committed()
    , m_overlayStart( 0 )
    , m_drawingOverlay( false )
    , m_overlayBegun( false )
    , m_revision( 0 )
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CDrawSurface::CDrawSurface( const CString& widgetTypeName )
    : CWidget( widgetTypeName )
    , m_building()
    , m_overlay()
    , m_committed()
    , m_overlayStart( 0 )
    , m_drawingOverlay( false )
    , m_overlayBegun( false )
    , m_revision( 0 )
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CDrawSurface::~CDrawSurface()
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CWidget*
CDrawSurface::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CDrawSurface();
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::Clear( void )
{GUCEF_TRACE;

    m_building.clear();
    m_overlay.clear();
    m_drawingOverlay = false;
    m_overlayBegun = false;
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::AddCommand( const TCommand& command )
{GUCEF_TRACE;

    if ( m_drawingOverlay )
        m_overlay.push_back( command );
    else
        m_building.push_back( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::FillRect( const CRect& rect, const CColour& colour )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_FILLRECT;
    command.rect = rect;
    command.colour = colour;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::StrokeRect( const CRect& rect, const CColour& colour, Int32 thickness )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_STROKERECT;
    command.rect = rect;
    command.colour = colour;
    command.thickness = thickness;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::DrawLine( Int32 x0, Int32 y0, Int32 x1, Int32 y1, const CColour& colour, Int32 thickness )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_LINE;
    command.x0 = x0;
    command.y0 = y0;
    command.x1 = x1;
    command.y1 = y1;
    command.colour = colour;
    command.thickness = thickness;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::DrawImage( const CString& image, const CRect& target, const CRect& source, const CColour& tint )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_IMAGE;
    command.image = image;
    command.rect = target;
    command.source = source;
    command.colour = tint;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::DrawVector( const CString& drawing, const CRect& target, const CString& parameters, EVectorFit fit, const CColour& tint )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_VECTOR;
    command.image = drawing;
    command.rect = target;
    command.text = parameters;
    command.x0 = (Int32) fit;
    command.y0 = 0;
    command.colour = tint;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::DrawEffect( const CString& effect, const CRect& target, const CEffectParameters& parameters, const CColour& tint )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_EFFECT;
    command.image = effect;
    command.rect = target;
    command.effect = parameters;
    command.colour = tint;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::DrawString( const CString& font, const CString& text, Int32 x, Int32 y, const CColour& colour )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_TEXT;
    command.font = font;
    command.text = text;
    command.x0 = x;
    command.y0 = y;
    command.colour = colour;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::DrawPoints( const TPointVector& points, const CColour& colour )
{GUCEF_TRACE;

    if ( points.empty() )
        return;
    TCommand command;
    command.type = COMMAND_POINTS;
    command.points = points;
    command.colour = colour;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::PushClip( const CRect& rect )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_PUSHCLIP;
    command.rect = rect;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::PopClip( void )
{GUCEF_TRACE;

    TCommand command;
    command.type = COMMAND_POPCLIP;
    AddCommand( command );
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::Commit( void )
{GUCEF_TRACE;

    m_committed.swap( m_building );
    m_building.clear();
    m_overlayStart = (UInt32) m_committed.size();
    if ( m_overlayBegun )
        m_committed.insert( m_committed.end(), m_overlay.begin(), m_overlay.end() );
    m_overlay.clear();
    m_drawingOverlay = false;
    m_overlayBegun = false;
    CommitRevision();
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::BeginOverlay( void )
{GUCEF_TRACE;

    m_overlay.clear();
    m_drawingOverlay = true;
    m_overlayBegun = true;
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::CommitOverlay( void )
{GUCEF_TRACE;

    // the commands of the old overlay are assigned over, so the vector keeps its capacity
    const size_t count = m_overlay.size();
    m_committed.resize( (size_t) m_overlayStart + count );
    for ( size_t i=0; i<count; ++i )
        m_committed[ (size_t) m_overlayStart + i ] = m_overlay[ i ];
    m_overlay.clear();
    m_drawingOverlay = false;
    m_overlayBegun = false;
    CommitRevision();
}

/*-------------------------------------------------------------------------*/

bool
CDrawSurface::IsDrawingOverlay( void ) const
{GUCEF_TRACE;

    return m_drawingOverlay;
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawSurface::GetOverlayStart( void ) const
{GUCEF_TRACE;

    return m_overlayStart;
}

/*-------------------------------------------------------------------------*/

void
CDrawSurface::CommitRevision( void )
{GUCEF_TRACE;

    ++m_revision;
    // a runtime property, so the handler sees the new drawing with the next batch of changes
    SetProperty( EWidgetProperty_Revision, CORE::UInt32ToString( m_revision ) );
}

/*-------------------------------------------------------------------------*/

const CDrawSurface::TCommandVector&
CDrawSurface::GetCommands( void ) const
{GUCEF_TRACE;

    return m_committed;
}

/*-------------------------------------------------------------------------*/

UInt32
CDrawSurface::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

const CString&
CDrawSurface::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CDrawSurface";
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
