/*
 *  gucefMATERIAL: the CPU reference of the linearly transformed cosines (LTC) integral of a rect area light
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

#ifndef GUCEF_MATERIAL_CLTCAREALIGHT_H
#define GUCEF_MATERIAL_CLTCAREALIGHT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CLTCTABLE_H
#include "gucefMATERIAL_CLtcTable.h"
#define GUCEF_MATERIAL_CLTCTABLE_H
#endif /* GUCEF_MATERIAL_CLTCTABLE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The reference of the shader of rect area lights: the integral of a linearly transformed cosine distribution over a
 *  convex polygon (Heitz et al. 2016) by the vector form factor of its edges: the corners are transformed into the frame
 *  of the shading point ( x towards the view direction projected on the surface, z the normal ) by the matrix of the fit,
 *  projected on the unit sphere, and the edge integrals ( the cross product of two corners times angle / sin( angle ) ) add up to
 *  2 pi times the vector form factor of the polygon. The horizon is handled by the clipped sphere table ( the clipless
 *  approximation of the paper ): the result is | F | times the table value at ( F.z / | F |, | F | ). The identity matrix
 *  gives the integral of the clamped cosine, the diffuse term. A light radiates to one side only: the side it faces is the
 *  direction of ( corner 1 - corner 0 ) x ( corner 3 - corner 0 ) reversed ( the points are in front of the light when the vector
 *  from the point to corner 0 has a positive dot product with the cross product, the same rule as the shader ).
 */
class GUCEF_MATERIAL_PUBLIC_CPP CLtcAreaLight
{
    public:

    /** cross( v1, v2 ) angle / sin( angle ) of two unit vectors: the edge integral of the polygon */
    static void EdgeVector( const Float64 v1[ 3 ], const Float64 v2[ 3 ], Float64 result[ 3 ] );

    /**
     *  The fraction of the distribution of 'matrix' ( a, b, c, d of CLtcTable::SEntry; NULL: the cosine distribution ) that
     *  the polygon of 'count' corners ( 3 floats each, in order ) covers, seen from 'position' with the normal 'normal' and
     *  the view direction 'view' ( unit vectors from the point )
     */
    static Float64 IntegratePolygon( const CLtcTable& table, const Float32* matrix, const Float64 normal[ 3 ], const Float64 view[ 3 ],
                                     const Float64 position[ 3 ], const Float64* corners, UInt32 count );

    /** The corners of a rect light with the centre and the half width and half height vectors: centre - w - h, centre + w - h, centre + w + h, centre - w + h */
    static void MakeRectCorners( const Float64 centre[ 3 ], const Float64 halfWidth[ 3 ], const Float64 halfHeight[ 3 ], Float64 corners[ 12 ] );

    /**
     *  The radiance of a point lit by a rect light of radiance 1: 'diffuse' ( the diffuse colour times the cosine integral
     *  ) and 'specular' ( the specular reflectance 'f0' times the magnitude of the BRDF ... with the Fresnel term of Hill: f0 ( magnitude -
     *  fresnel ) + fresnel, times the integral of the fitted distribution )
     */
    static void ShadeRect( const CLtcTable& table, Float32 perceptualRoughness, const Float64 normal[ 3 ], const Float64 view[ 3 ],
                           const Float64 position[ 3 ], const Float64 centre[ 3 ], const Float64 halfWidth[ 3 ], const Float64 halfHeight[ 3 ],
                           const Float32 f0[ 3 ], const Float32 diffuseColour[ 3 ], Float64 diffuse[ 3 ], Float64 specular[ 3 ] );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CLTCAREALIGHT_H ? */
