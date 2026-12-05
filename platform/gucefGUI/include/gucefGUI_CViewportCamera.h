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

#ifndef GUCEF_GUI_CVIEWPORTCAMERA_H
#define GUCEF_GUI_CVIEWPORTCAMERA_H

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
 *  Forward, right and up are the unit vectors of the view and are at right angles to each other. The default camera looks
 *  from (0, 0, 10) down the negative z axis with y up and a vertical field of view of 45 degrees; it has no surface size.
 */
class GUCEF_GUI_PUBLIC_CPP CViewportCamera
{
    public:

    CViewportCamera( void );

    /** Where the camera is */
    const MATH::CTPoint3D< Float32 >& GetEye( void ) const { return m_eye; }
    void SetEye( const MATH::CTPoint3D< Float32 >& eye ) { m_eye = eye; }

    /** The unit vector of the view direction */
    const MATH::CTVector3D< Float32 >& GetForward( void ) const { return m_forward; }
    void SetForward( const MATH::CTVector3D< Float32 >& forward ) { m_forward = forward; }

    /** The unit vector to the right in the picture */
    const MATH::CTVector3D< Float32 >& GetRight( void ) const { return m_right; }
    void SetRight( const MATH::CTVector3D< Float32 >& right ) { m_right = right; }

    /** The unit vector up in the picture */
    const MATH::CTVector3D< Float32 >& GetUp( void ) const { return m_up; }
    void SetUp( const MATH::CTVector3D< Float32 >& up ) { m_up = up; }

    /** The vertical field of view in radians */
    Float32 GetVerticalFov( void ) const { return m_verticalFov; }
    void SetVerticalFov( Float32 verticalFov ) { m_verticalFov = verticalFov; }

    /** Width over height of the picture; 0: that of the surface */
    Float32 GetAspectOverride( void ) const { return m_aspect; }
    void SetAspectOverride( Float32 aspect ) { m_aspect = aspect; }

    /** In pixels */
    UInt32 GetSurfaceWidth( void ) const { return m_surfaceWidth; }
    void SetSurfaceWidth( UInt32 surfaceWidth ) { m_surfaceWidth = surfaceWidth; }

    /** In pixels */
    UInt32 GetSurfaceHeight( void ) const { return m_surfaceHeight; }
    void SetSurfaceHeight( UInt32 surfaceHeight ) { m_surfaceHeight = surfaceHeight; }

    /** The aspect that was set, or surface width over surface height when none was; 1 without either */
    Float32 GetAspect( void ) const;

    /**
     *  The ray of the camera through the point (x, y) of the surface, in pixels from its top left corner (a point outside
     *  the surface gives the ray that passes there): from the eye, along the direction that is seen at the point. False
     *  (the ray stays) for a camera without a surface size or with a direction that is no direction
     */
    bool GetPickRay( Float32 x, Float32 y, GEOMETRY::CTRay3D< Float32 >& ray ) const;

    private:

    MATH::CTPoint3D< Float32 > m_eye;
    MATH::CTVector3D< Float32 > m_forward;
    MATH::CTVector3D< Float32 > m_right;
    MATH::CTVector3D< Float32 > m_up;
    Float32 m_verticalFov;
    Float32 m_aspect;
    UInt32 m_surfaceWidth;
    UInt32 m_surfaceHeight;
};


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CVIEWPORTCAMERA_H ? */
