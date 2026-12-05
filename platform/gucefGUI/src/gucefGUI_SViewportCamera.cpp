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

#ifndef GUCEF_GUI_SVIEWPORTCAMERA_H
#include "gucefGUI_SViewportCamera.h"
#define GUCEF_GUI_SVIEWPORTCAMERA_H
#endif /* GUCEF_GUI_SVIEWPORTCAMERA_H ? */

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

SViewportCamera::SViewportCamera( void )
    : eye( 0.0f, 0.0f, 10.0f )
    , forward( 0.0f, 0.0f, -1.0f )
    , right( 1.0f, 0.0f, 0.0f )
    , up( 0.0f, 1.0f, 0.0f )
    , verticalFov( 0.78539816339f )
    , aspect( 0.0f )
    , surfaceWidth( 0 )
    , surfaceHeight( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
SViewportCamera::GetAspect( void ) const
{GUCEF_TRACE;

    if ( aspect > 0.0f )
        return aspect;
    if ( 0 == surfaceWidth || 0 == surfaceHeight )
        return 1.0f;
    return (Float32) surfaceWidth / (Float32) surfaceHeight;
}

/*-------------------------------------------------------------------------*/

bool
SViewportCamera::GetPickRay( Float32 x, Float32 y, GEOMETRY::CTRay3D< Float32 >& ray ) const
{GUCEF_TRACE;

    if ( 0 == surfaceWidth || 0 == surfaceHeight )
        return false;
    const Float32 tanHalf = tanf( 0.5f * verticalFov );
    // the point on the picture plane at distance 1 from the eye, from -1 to 1 across and up
    const Float32 across = ( 2.0f * x / (Float32) surfaceWidth - 1.0f ) * tanHalf * GetAspect();
    const Float32 above = ( 1.0f - 2.0f * y / (Float32) surfaceHeight ) * tanHalf;
    const MATH::CTVector3D< Float32 > direction( forward.x + across * right.x + above * up.x,
                                                 forward.y + across * right.y + above * up.y,
                                                 forward.z + across * right.z + above * up.z );
    MATH::CTDirectionVector3D< Float32 > unit;
    if ( !MATH::CTDirectionVector3D< Float32 >::TryCreate( direction, unit ) )
        return false;
    ray = GEOMETRY::CTRay3D< Float32 >( eye, unit );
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
