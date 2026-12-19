/*
 *  AssetConverterLib: the transforms of the nodes of the intermediate as matrices and as position, rotation and scale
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

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#define ASSETCONVERTERLIB_CSCENEMATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The transforms of the intermediate for the cookers: the transform of a node relative to the scene, the split of an
 *  affine matrix into position, rotation and scale, and the offset of a pose from a rest transform. Matrices multiply
 *  column vectors, as those of gucefMATH; the last row of every matrix here is 0 0 0 1.
 *
 *  The results go into cooked files, whose bytes identify them. The members therefore state their own Float32 arithmetic
 *  in a fixed order of operations; the operators of gucefMATH round differently in the last bit, per instruction set
 *  that their vector code uses.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSceneMath
{
    public:

    /** Translation * rotation * scale. The rotation need not be of unit length */
    static MATH::TFloat32Matrix4D ToMatrix( const MATH::TFloat32Transform3D& transform );

    /** The upper three rows of the matrix with the last row of an affine matrix */
    static MATH::TFloat32Matrix4D ToAffine( const MATH::TFloat32Matrix4D& matrix );

    /** The product of affine matrices: 'b' applies first */
    static MATH::TFloat32Matrix4D Multiply( const MATH::TFloat32Matrix4D& a, const MATH::TFloat32Matrix4D& b );

    /** The inverse of an affine matrix; the components are not finite when it has none */
    static MATH::TFloat32Matrix4D Inverse( const MATH::TFloat32Matrix4D& matrix );

    /**
     *  Position, rotation and scale of an affine matrix; shear is lost. A matrix that mirrors gets three negative
     *  scales. An axis that is scaled to nothing gets the scale 0 and a direction that completes the rotation.
     */
    static MATH::TFloat32Transform3D Decompose( const MATH::TFloat32Matrix4D& matrix );

    /** The transform of the node relative to the scene: those of its parents and its own */
    static MATH::TFloat32Matrix4D GetWorld( const CAssetScene& scene, Int32 node );

    /** Whether two transforms are the same within a small tolerance (a rotation and its negative are the same) */
    static bool IsNear( const MATH::TFloat32Transform3D& a, const MATH::TFloat32Transform3D& b );

    static bool IsIdentity( const MATH::TFloat32Transform3D& transform );

    /**
     *  What a key that applies on top of a rest transform holds for a pose: the translation to add, the rotation and
     *  the scale to multiply by. The scale of an axis that the rest transform scales to nothing is 1
     */
    static MATH::TFloat32Transform3D GetOffset( const MATH::TFloat32Transform3D& rest, const MATH::TFloat32Transform3D& pose );

    /** The product of rotations: 'b' applies first */
    static MATH::TFloat32Quaternion MultiplyRotations( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b );

    /** The inverse of a rotation of any length; zero for the zero quaternion */
    static MATH::TFloat32Quaternion InverseRotation( const MATH::TFloat32Quaternion& rotation );

    /** The rotation at unit length; the identity for the zero quaternion */
    static MATH::TFloat32Quaternion NormalizeRotation( const MATH::TFloat32Quaternion& rotation );

    /** Spherical interpolation along the shorter arc, at unit length; rotations that nearly agree are blended linearly */
    static MATH::TFloat32Quaternion Slerp( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b, Float32 t );

    /** The angle in degrees between two rotations; accurate for small angles too */
    static Float32 GetDegreesApart( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b );

    private:

    CSceneMath( void );
    ~CSceneMath();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */
