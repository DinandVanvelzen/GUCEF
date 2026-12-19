/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CRIGLOGICROTATION_H
#define GUCEF_ANIMATION_CRIGLOGICROTATION_H

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

namespace GUCEF {
namespace ANIMATION {

/**
 *  The quaternion arithmetic of the DNA behaviour layer (the rotation math of the public OpenRigLogic source, src/riglogic/joints
 *  and include/tdm). A quaternion is 4 floats x, y, z, w; the product 'a * b' is the Hamilton product as in tdm::quat.
 *
 *  Euler angles are in radians, indexed by axis (0 x, 1 y, 2 z); 'sequence' is the DNA rotation sequence (0 xyz, 1 xzy, 2 yxz,
 *  3 yzx, 4 zxy, 5 zyx) and 'signs' the per axis direction (+1 or -1) of the DNA descriptor extension.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigLogicRotation
{
    public:

    static const UInt32 SequenceCount = 6;

    /** The rotation of three Euler angles (radians) in the sequence with the per axis signs, as tdm::quat of Euler angles */
    static void FromEuler( const Float32* euler, UInt32 sequence, const Float32* signs, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The sequence (0 xyz, 1 xzy, 2 yxz, 3 yzx, 4 zxy, 5 zyx) that three axis letters, upper or lower case, name; false when they are not one of the six */
    static bool SequenceFromName( const char* letters, UInt32& sequence );

    /**
     *  The Euler angles (radians, indexed by axis, with the per axis signs divided out) of a rotation, for which FromEuler() with the same
     *  sequence and signs gives that rotation again. A rotation in gimbal lock gets 0 for the angle of the axis that is applied last.
     */
    static void ToEuler( const Float32* q, UInt32 sequence, const Float32* signs, Float32* euler );

    /**
     *  The rotation q as seen in other axes: the vector part becomes determinant * P * vector part, w stays. 'space' is the column-major 3x3
     *  matrix P of an orthogonal change of axes and 'determinant' its determinant (+1 or -1); 'out' may alias q.
     */
    static void ConvertSpace( const Float32* q, const Float32* space, Float32 determinant, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** out = a * b; 'out' may alias a or b */
    static void Multiply( const Float32* a, const Float32* b, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** out = conjugate( q ) / length2( q ); 'out' may alias q */
    static void Inverse( const Float32* q, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** out = q / length( q ); the identity when the length is 0 */
    static void Normalize( const Float32* q, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** tdm::slerp: the shortest arc from a to b at t, a linear blend when the quaternions are nearly equal; 'out' may alias a or b */
    static void Slerp( const Float32* a, const Float32* b, Float32 t, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The blend of the identity and q at 'weight' that the joint groups of quaternion joints use, followed by normalisation: lerp with the identity on the side of q.w, then normalize */
    static void BlendWithIdentity( const Float32* q, Float32 weight, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The twist part of a rotation about the axis (0 x, 1 y, 2 z): the quaternion with only that axis component and w, normalised; the identity when it is zero */
    static void SeparateTwist( const Float32* q, UInt32 axis, Float32* out ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CRigLogicRotation( void );
};

}; /* namespace ANIMATION */
}; /* namespace GUCEF */

#endif /* GUCEF_ANIMATION_CRIGLOGICROTATION_H ? */
