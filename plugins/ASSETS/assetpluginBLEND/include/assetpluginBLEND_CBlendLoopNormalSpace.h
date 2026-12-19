/*
 *  assetpluginBLEND: The space of custom split normals of a mesh corner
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The space in which Blender stores a custom split normal of a mesh corner as two signed 16-bit numbers
 *  ("lnor space"): the smooth normal of the corner's fan of faces, the two outer edge directions of the fan, and the
 *  angles that the numbers scale. alpha is the angle of the custom normal to the smooth normal, beta its angle around
 *  it from the first edge direction; both are stored as a fraction of their reference angle (the average angle of
 *  the fan's edges to the normal and the angle between the two outer edges) with a sign for the long way round.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendLoopNormalSpace
{
    public:

    typedef MATH::TFloat32Vector3D TVector;

    CBlendLoopNormalSpace( void );

    /**
     *  Sets the space of a fan: 'normal' is the smooth normal, 'ref' and 'other' the unit directions along the first and
     *  last edge of the fan away from the corner; 'edgeVectors' the unit directions of the edges of the fan (NULL or
     *  fewer than two: the average angle of 'ref' and 'other' is used). A space of a fan whose edges lie along the normal
     *  is not valid and decodes to the smooth normal.
     */
    void Define( const TVector& normal, const TVector& ref, const TVector& other, const GUCEF::vector< TVector >* edgeVectors );

    bool IsValid( void ) const;

    /** The custom normal (unit) of two stored numbers; (0, 0) gives the smooth normal */
    TVector Decode( const Int16* data ) const;

    /** The two numbers that store the custom normal (unit) */
    void Encode( const TVector& customNormal, Int16* data ) const;

    private:

    TVector m_normal;
    TVector m_ref;
    TVector m_ortho;
    Float32 m_refAlpha;
    Float32 m_refBeta;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDLOOPNORMALSPACE_H ? */
