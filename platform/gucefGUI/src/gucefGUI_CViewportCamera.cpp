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

#include <math.h>

#ifndef GUCEF_GUI_CVIEWPORTCAMERA_H
#include "gucefGUI_CViewportCamera.h"
#define GUCEF_GUI_CVIEWPORTCAMERA_H
#endif /* GUCEF_GUI_CVIEWPORTCAMERA_H ? */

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

CViewportCamera::CViewportCamera( void )
    : m_eye( 0.0f, 0.0f, 10.0f )
    , m_forward( 0.0f, 0.0f, -1.0f )
    , m_right( 1.0f, 0.0f, 0.0f )
    , m_up( 0.0f, 1.0f, 0.0f )
    , m_verticalFov( 0.78539816339f )
    , m_aspect( 0.0f )
    , m_surfaceWidth( 0 )
    , m_surfaceHeight( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CViewportCamera::GetAspect( void ) const
{GUCEF_TRACE;

    if ( m_aspect > 0.0f )
        return m_aspect;
    if ( 0 == m_surfaceWidth || 0 == m_surfaceHeight )
        return 1.0f;
    return (Float32) m_surfaceWidth / (Float32) m_surfaceHeight;
}

/*-------------------------------------------------------------------------*/

bool
CViewportCamera::GetPickRay( Float32 x, Float32 y, GEOMETRY::CTRay3D< Float32 >& ray ) const
{GUCEF_TRACE;

    if ( 0 == m_surfaceWidth || 0 == m_surfaceHeight )
        return false;
    const Float32 tanHalf = tanf( 0.5f * m_verticalFov );
    // the point on the picture plane at distance 1 from the m_eye, from -1 to 1 across and m_up
    const Float32 across = ( 2.0f * x / (Float32) m_surfaceWidth - 1.0f ) * tanHalf * GetAspect();
    const Float32 above = ( 1.0f - 2.0f * y / (Float32) m_surfaceHeight ) * tanHalf;
    const MATH::CTVector3D< Float32 > direction( m_forward.x + across * m_right.x + above * m_up.x,
                                                 m_forward.y + across * m_right.y + above * m_up.y,
                                                 m_forward.z + across * m_right.z + above * m_up.z );
    MATH::CTDirectionVector3D< Float32 > unit;
    if ( !MATH::CTDirectionVector3D< Float32 >::TryCreate( direction, unit ) )
        return false;
    ray = GEOMETRY::CTRay3D< Float32 >( m_eye, unit );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
