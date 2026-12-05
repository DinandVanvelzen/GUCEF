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

#ifndef GUCEF_GUI_SVIEWPORTCAMERA_H
#define GUCEF_GUI_SVIEWPORTCAMERA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTPOINT3D_H
#include "gucefMATH_CTPoint3D.h"
#define GUCEF_MATH_CTPOINT3D_H
#endif /* GUCEF_MATH_CTPOINT3D_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The perspective camera a viewport shows its content with, as far as a viewport controller needs it to turn a point of
 *  the surface into a ray: no render engine is involved, the application says where its camera is, in the space of what the
 *  controller works on (an application that shows its content with a rotation or an offset gives the camera as seen from
 *  the content).
 *
 *  forward, right and up are the unit vectors of the view and are at right angles to each other. The default camera looks
 *  from (0, 0, 10) down the negative z axis with y up and a vertical field of view of 45 degrees; it has no surface size.
 */
struct GUCEF_GUI_PUBLIC_CPP SViewportCamera
{
    MATH::CTPoint3D< Float32 > eye;
    MATH::CTVector3D< Float32 > forward;
    MATH::CTVector3D< Float32 > right;
    MATH::CTVector3D< Float32 > up;
    Float32 verticalFov;        /**< in radians */
    Float32 aspect;             /**< width over height of the picture; 0: that of the surface */
    UInt32 surfaceWidth;        /**< in pixels */
    UInt32 surfaceHeight;       /**< in pixels */

    SViewportCamera( void );

    /** 'aspect', or surfaceWidth / surfaceHeight when it is 0; 1 without either */
    Float32 GetAspect( void ) const;

    /**
     *  The ray of the camera through the point (x, y) of the surface, in pixels from its top left corner (a point outside
     *  the surface gives the ray that passes there): from the eye, along the direction that is seen at the point. False
     *  (the ray stays) for a camera without a surface size or with a direction that is no direction
     */
    bool GetPickRay( Float32 x, Float32 y, GEOMETRY::CTRay3D< Float32 >& ray ) const;
};

typedef struct SViewportCamera TViewportCamera;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_SVIEWPORTCAMERA_H ? */
