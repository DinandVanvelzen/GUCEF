/*
 *  gucefVECTORGFX: the part of a scene that a view shows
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

#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefVECTORGFX_CSceneViewport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float64 CSceneViewport::MinZoom = 1.0 / 64.0;
const Float64 CSceneViewport::MaxZoom = 16.0;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Int32 CSceneViewport::StepsPerDoubling;

CSceneViewport::CSceneViewport( void )
    : m_originX( 0.0 )
    , m_originY( 0.0 )
    , m_zoom( 1.0 )
    , m_width( 0 )
    , m_height( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneViewport::~CSceneViewport()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::SetViewSize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_width = width;
    m_height = height;
}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::SetOrigin( Float64 x, Float64 y )
{GUCEF_TRACE;

    m_originX = x;
    m_originY = y;
}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::SetZoom( Float64 zoom )
{GUCEF_TRACE;

    m_zoom = zoom < MinZoom ? MinZoom : ( zoom > MaxZoom ? MaxZoom : zoom );
}

/*-------------------------------------------------------------------------*/

Float64
CSceneViewport::GetZoom( void ) const
{GUCEF_TRACE;

    return m_zoom;
}

/*-------------------------------------------------------------------------*/

Float64
CSceneViewport::GetOriginX( void ) const
{GUCEF_TRACE;

    return m_originX;
}

/*-------------------------------------------------------------------------*/

Float64
CSceneViewport::GetOriginY( void ) const
{GUCEF_TRACE;

    return m_originY;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneViewport::GetViewWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneViewport::GetViewHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::ToView( Float64 sceneX, Float64 sceneY, Float64& viewX, Float64& viewY ) const
{GUCEF_TRACE;

    viewX = ( sceneX - m_originX ) * m_zoom;
    viewY = ( sceneY - m_originY ) * m_zoom;
}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::ToScene( Float64 viewX, Float64 viewY, Float64& sceneX, Float64& sceneY ) const
{GUCEF_TRACE;

    sceneX = m_originX + viewX / m_zoom;
    sceneY = m_originY + viewY / m_zoom;
}

/*-------------------------------------------------------------------------*/

CSceneRect
CSceneViewport::GetVisibleRect( void ) const
{GUCEF_TRACE;

    return CSceneRect::Make( m_originX, m_originY, m_width / m_zoom, m_height / m_zoom );
}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::PanByPixels( Float64 deltaX, Float64 deltaY )
{GUCEF_TRACE;

    m_originX -= deltaX / m_zoom;
    m_originY -= deltaY / m_zoom;
}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::ZoomAround( Float64 viewX, Float64 viewY, Int32 steps )
{GUCEF_TRACE;

    Float64 sceneX = 0.0;
    Float64 sceneY = 0.0;
    ToScene( viewX, viewY, sceneX, sceneY );
    Int32 step = FindZoomStep( m_zoom ) + steps;
    const Int32 lowest = FindZoomStep( MinZoom );
    const Int32 highest = FindZoomStep( MaxZoom );
    step = step < lowest ? lowest : ( step > highest ? highest : step );
    SetZoom( GetZoomStep( step ) );
    KeepInPlace( sceneX, sceneY, viewX, viewY );
}

/*-------------------------------------------------------------------------*/

Float64
CSceneViewport::GetZoomStep( Int32 step )
{GUCEF_TRACE;

    return pow( 2.0, (Float64) step / StepsPerDoubling );
}

/*-------------------------------------------------------------------------*/

Int32
CSceneViewport::FindZoomStep( Float64 zoom )
{GUCEF_TRACE;

    return zoom > 0.0 ? (Int32) floor( StepsPerDoubling * log( zoom ) / log( 2.0 ) + 0.5 ) : 0;
}

/*-------------------------------------------------------------------------*/

bool
CSceneViewport::Reveal( const CSceneRect& rect, Float64 marginInPixels )
{GUCEF_TRACE;

    const Float64 margin = marginInPixels / m_zoom;
    const CSceneRect visible = GetVisibleRect();
    Float64 x = m_originX;
    Float64 y = m_originY;
    if ( rect.GetX() + rect.GetWidth() + margin > visible.GetX() + visible.GetWidth() )
        x = rect.GetX() + rect.GetWidth() + margin - visible.GetWidth();
    if ( rect.GetX() - margin < x )
        x = rect.GetX() - margin;
    if ( rect.GetY() + rect.GetHeight() + margin > visible.GetY() + visible.GetHeight() )
        y = rect.GetY() + rect.GetHeight() + margin - visible.GetHeight();
    if ( rect.GetY() - margin < y )
        y = rect.GetY() - margin;
    const bool moved = x != m_originX || y != m_originY;
    SetOrigin( x, y );
    return moved;
}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::Fit( const CSceneRect& rect, Float64 marginInPixels )
{GUCEF_TRACE;

    const Float64 width = m_width - 2.0 * marginInPixels;
    const Float64 height = m_height - 2.0 * marginInPixels;
    if ( width <= 0.0 || height <= 0.0 )
        return;
    const Float64 zoomX = rect.GetWidth() > 0.0 ? width / rect.GetWidth() : MaxZoom;
    const Float64 zoomY = rect.GetHeight() > 0.0 ? height / rect.GetHeight() : MaxZoom;
    Float64 zoom = zoomX < zoomY ? zoomX : zoomY;
    // a small thing is not made larger than it is
    if ( zoom > 1.0 )
        zoom = 1.0;
    // the largest step that fits
    Int32 step = FindZoomStep( zoom );
    if ( GetZoomStep( step ) > zoom )
        --step;
    SetZoom( GetZoomStep( step ) );
    KeepInPlace( rect.GetX() + rect.GetWidth() * 0.5, rect.GetY() + rect.GetHeight() * 0.5, m_width * 0.5, m_height * 0.5 );
}

/*-------------------------------------------------------------------------*/

void
CSceneViewport::KeepInPlace( Float64 sceneX, Float64 sceneY, Float64 viewX, Float64 viewY )
{GUCEF_TRACE;

    m_originX = sceneX - viewX / m_zoom;
    m_originY = sceneY - viewY / m_zoom;
}

/*-------------------------------------------------------------------------*/

bool
CSceneViewport::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return node.SetAttribute( "x", CORE::Float64ToRoundTripString( m_originX ) ) &&
           node.SetAttribute( "y", CORE::Float64ToRoundTripString( m_originY ) ) &&
           node.SetAttribute( "zoom", CORE::Float64ToRoundTripString( m_zoom ) );
}

/*-------------------------------------------------------------------------*/

bool
CSceneViewport::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    Float64 x = 0.0;
    Float64 y = 0.0;
    Float64 zoom = 0.0;
    if ( !CORE::TryParseFloat64Invariant( node.GetAttributeValue( "x" ).AsString(), x ) ||
         !CORE::TryParseFloat64Invariant( node.GetAttributeValue( "y" ).AsString(), y ) ||
         !CORE::TryParseFloat64Invariant( node.GetAttributeValue( "zoom" ).AsString(), zoom ) || zoom <= 0.0 )
        return false;
    SetOrigin( x, y );
    SetZoom( zoom );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
