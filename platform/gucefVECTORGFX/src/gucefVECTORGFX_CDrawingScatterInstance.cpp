/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CDrawingScatterInstance.h"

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

CDrawingScatterInstance::CDrawingScatterInstance( void )
    : m_x( 0.0 )
    , m_y( 0.0 )
    , m_scale( 1.0 )
    , m_alpha( 1.0 )
    , m_rotation( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingScatterInstance::CDrawingScatterInstance( Float64 x, Float64 y, Float64 scale, Float64 alpha, Float64 rotation )
    : m_x( x )
    , m_y( y )
    , m_scale( scale )
    , m_alpha( alpha )
    , m_rotation( rotation )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float64
CDrawingScatterInstance::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

Float64
CDrawingScatterInstance::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

Float64
CDrawingScatterInstance::GetScale( void ) const
{GUCEF_TRACE;

    return m_scale;
}

/*-------------------------------------------------------------------------*/

Float64
CDrawingScatterInstance::GetAlpha( void ) const
{GUCEF_TRACE;

    return m_alpha;
}

/*-------------------------------------------------------------------------*/

Float64
CDrawingScatterInstance::GetRotation( void ) const
{GUCEF_TRACE;

    return m_rotation;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
