/*
 *  gucefVECTORGFX: a rectangle of a scene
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

#include "gucefVECTORGFX_CSceneRect.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneRect::CSceneRect( void )
    : m_x( 0.0 )
    , m_y( 0.0 )
    , m_width( 0.0 )
    , m_height( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneRect
CSceneRect::Make( Float64 x, Float64 y, Float64 width, Float64 height )
{GUCEF_TRACE;

    CSceneRect rect;
    rect.m_x = x;
    rect.m_y = y;
    rect.m_width = width;
    rect.m_height = height;
    return rect;
}

/*-------------------------------------------------------------------------*/

bool
CSceneRect::Contains( Float64 pointX, Float64 pointY ) const
{GUCEF_TRACE;

    return pointX >= m_x && pointY >= m_y && pointX <= m_x + m_width && pointY <= m_y + m_height;
}

/*-------------------------------------------------------------------------*/

bool
CSceneRect::Contains( const CSceneRect& other ) const
{GUCEF_TRACE;

    return other.m_x >= m_x && other.m_y >= m_y && other.m_x + other.m_width <= m_x + m_width && other.m_y + other.m_height <= m_y + m_height;
}

/*-------------------------------------------------------------------------*/

bool
CSceneRect::Intersects( const CSceneRect& other ) const
{GUCEF_TRACE;

    return other.m_x <= m_x + m_width && other.m_y <= m_y + m_height && other.m_x + other.m_width >= m_x && other.m_y + other.m_height >= m_y;
}

/*-------------------------------------------------------------------------*/

void
CSceneRect::Include( const CSceneRect& other )
{GUCEF_TRACE;

    const Float64 right = ( m_x + m_width ) > ( other.m_x + other.m_width ) ? ( m_x + m_width ) : ( other.m_x + other.m_width );
    const Float64 bottom = ( m_y + m_height ) > ( other.m_y + other.m_height ) ? ( m_y + m_height ) : ( other.m_y + other.m_height );
    m_x = m_x < other.m_x ? m_x : other.m_x;
    m_y = m_y < other.m_y ? m_y : other.m_y;
    m_width = right - m_x;
    m_height = bottom - m_y;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
