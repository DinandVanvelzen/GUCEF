/*
 *  assetpluginBLEND: One element of a Blender metaball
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMETAELEMENT_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMETAELEMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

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
 *  One element of a metaball (Blender "MetaElem"): the shape (ball, tube, plane, ellipsoid or cube), the place and rotation in the space
 *  of the object that makes the surface, the radius, the stiffness and the extent along the axes. The density that the element adds at a
 *  point is the field of Blender: s * (1 - d^2 / r^2)^3 inside the radius, with d the distance to the core of the shape (the point for a
 *  ball, the segment for a tube, the rectangle for a plane, the box for a cube; an ellipsoid scales the axes); a negative element subtracts.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendMetaElement
{
    public:

    enum EKind
    {
        KIND_BALL = 0,
        KIND_TUBE = 1,
        KIND_PLANE = 2,
        KIND_ELLIPSOID = 3,
        KIND_CUBE = 4
    };
    typedef enum EKind TKind;

    CBlendMetaElement( void );

    /**
     *  Reads a MetaElem; 'toBasis' places the space of the object that has the element in the space of the object that makes the surface (the
     *  scale of the matrix scales the extent along the axes, the cube root of its volume the radius). The struct is checked by its name.
     *  False for a struct that is not a MetaElem or a radius that is not usable.
     */
    bool Read( const CBlendStructView& element, const MATH::TFloat32Matrix4D& toBasis );

    TKind GetKind( void ) const;
    bool IsNegative( void ) const;
    bool IsHidden( void ) const;
    Float32 GetRadius( void ) const;
    Float32 GetStiffness( void ) const;
    void GetCentre( Float32* centre ) const;

    /** The distance from the centre beyond which the element adds nothing */
    Float32 GetReach( void ) const;

    /** The density that the element adds (a negative one a negative number) at a point of the space of the surface */
    Float32 GetDensity( Float32 x, Float32 y, Float32 z ) const;

    private:

    TKind m_kind;
    bool m_isNegative;
    bool m_isHidden;
    Float32 m_centre[ 3 ];
    Float32 m_extent[ 3 ];
    Float32 m_radius;
    Float32 m_stiffness;
    MATH::TFloat32Matrix4D m_toLocal;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMETAELEMENT_H ? */
