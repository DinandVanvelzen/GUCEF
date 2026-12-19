/*
 *  assetpluginBLEND: Orientation of the instances of vertices and faces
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEORIENTATION_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEORIENTATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                         //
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The two orientations that Blender gives the instances of vertices and faces: vec_to_quat (the track and up axes of the instanced
 *  object turned to a vertex normal) and tri_to_quat (the Z axis on the face normal, the X axis along the first edge of the face).
 *  The formulas are those of the Blender source as far as they are known (math_rotation.c); no file at hand confirms them.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendInstanceOrientation
{
    public:

    /**
     *  The rotation of the object whose axis 'track' (0..2 for +X, +Y, +Z, 3..5 for -X, -Y, -Z) is turned along 'vec' (as the track
     *  constraint of Blender does: a camera that tracks with -Z looks at the target) and whose axis 'up' (0..2) is kept up. The identity for a vector of length 0.
     */
    static MATH::TFloat32Quaternion VecToQuat( const MATH::TFloat32Vector3D& vec, Int64 track, Int64 up );

    /** The rotation that puts Z on 'normal' (unit length) and X along the edge from 'v1' to 'v2' */
    static MATH::TFloat32Quaternion TriToQuat( const MATH::TFloat32Vector3D& v1, const MATH::TFloat32Vector3D& v2, const MATH::TFloat32Vector3D& normal );

    private:

    CBlendInstanceOrientation( void );                                       /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDINSTANCEORIENTATION_H ? */
