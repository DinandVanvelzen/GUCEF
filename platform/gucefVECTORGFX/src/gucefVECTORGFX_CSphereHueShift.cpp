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

#include "gucefVECTORGFX_CSphereHueShift.h"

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

CSphereHueShift::CSphereHueShift( void )
    : m_matrix()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSphereHueShift::CSphereHueShift( Float64 degrees, Float64 saturation )
    : m_matrix()
{GUCEF_TRACE;

    // red, green and blue to YIQ; the hue turns about the Y axis, the saturation scales I and Q
    const Float64 rgbToYiq[ 9 ] = { 0.299, 0.587, 0.114, 0.596, -0.274, -0.322, 0.211, -0.523, 0.312 };
    const CMatrix3D toYiq = CMatrix3D::FromRowMajor( rgbToYiq );
    const CMatrix3D turn = CMatrix3D::RotationX( MATH::CTRadian< Float64 >( degrees * SPHERE_PI / 180.0 ) );
    const CMatrix3D scale = CMatrix3D::Scale( CVector3D( 1.0, saturation, saturation ) );
    m_matrix = toYiq.Inverse() * ( scale * ( turn * toYiq ) );
}

/*-------------------------------------------------------------------------*/

const CMatrix3D&
CSphereHueShift::GetMatrix( void ) const
{GUCEF_TRACE;

    return m_matrix;
}

/*-------------------------------------------------------------------------*/

void
CSphereHueShift::SetMatrix( const CMatrix3D& matrix )
{GUCEF_TRACE;

    m_matrix = matrix;
}

/*-------------------------------------------------------------------------*/

TSphereColour
CSphereHueShift::Apply( const TSphereColour& c ) const
{GUCEF_TRACE;

    const CVector3D shifted = m_matrix * CVector3D( c.r, c.g, c.b );
    return MakeSphereColour( Clamp( shifted.x, 0.0, 1.0 ), Clamp( shifted.y, 0.0, 1.0 ), Clamp( shifted.z, 0.0, 1.0 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
