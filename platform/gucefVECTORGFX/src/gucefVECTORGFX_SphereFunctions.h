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

#ifndef GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#define GUCEF_VECTORGFX_SPHEREFUNCTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#include "gucefVECTORGFX_FieldFunctions.h"
#define GUCEF_VECTORGFX_FIELDFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_FIELDFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTLINEARCOLOUR_H
#include "gucefMATH_CTLinearColour.h"
#define GUCEF_MATH_CTLINEARCOLOUR_H
#endif /* GUCEF_MATH_CTLINEARCOLOUR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  The functions the parts of the sphere shading share: 3x3 matrices (rows), the channels and the colours
 */

/** The channels of the field that the shading of a sphere reads */
enum ESphereChannel { CH_ELEVATION = 0, CH_HUMIDITY, CH_EMISSIVE, CH_TINT, CH_SHADE, CH_OVERLAY, CH_CLOUD, CH_GRAIN, CH_SPOTS, CH_COUNT };

/** The name of a channel in the field graph */
inline const char*
GetSphereChannelName( UInt32 channel )
{
    static const char* const names[ CH_COUNT ] = { "elevation", "humidity", "emissive", "tint", "shade", "overlay", "cloud", "grain", "spots" };
    return channel < CH_COUNT ? names[ channel ] : "";
}

/** The colours of the shading: red, green and blue from 0 to 1, alpha unused */
typedef MATH::CTLinearColour< Float64 > TSphereColour;

inline TSphereColour
MakeSphereColour( Float64 red, Float64 green, Float64 blue )
{
    return TSphereColour( red, green, blue, 1.0 );
}

/*-------------------------------------------------------------------------*/

static const Float64 SPHERE_PI = 3.14159265358979323846;

/*-------------------------------------------------------------------------*/

/** The unit tangent along the circle of latitude through a point of the unit sphere ( up x p ); at the poles the x axis */
inline CVector3D
TangentAround( const CVector3D& p )
{
    const CVector3D t( p.z, 0.0, -p.x );
    const Float64 length = t.GetLength();
    return length > 1e-6 ? t / length : CVector3D( 1.0, 0.0, 0.0 );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_SPHEREFUNCTIONS_H ? */
