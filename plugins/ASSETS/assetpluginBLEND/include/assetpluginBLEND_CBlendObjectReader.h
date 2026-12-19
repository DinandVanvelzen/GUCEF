/*
 *  assetpluginBLEND: The objects of a Blender file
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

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

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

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
 *  Reads the placement of an Object struct. The matrix of an object is translation (location and delta location) times
 *  rotation (delta rotation applied after the rotation, in the rotation mode of the object: quaternion, axis angle or
 *  one of the six Euler orders) times scale (scale and delta scale). The transform relative to the parent is the
 *  parent inverse matrix times that matrix; a parent that Blender composes with a vertex or a bone is not followed.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendObjectReader
{
    public:

    /** The values of Object.type that the importer tells apart */
    enum EObjectType
    {
        OBJECTTYPE_EMPTY    = 0,
        OBJECTTYPE_MESH     = 1,
        OBJECTTYPE_CURVE    = 2,
        OBJECTTYPE_SURFACE  = 3,
        OBJECTTYPE_FONT     = 4,
        OBJECTTYPE_METABALL = 5,
        OBJECTTYPE_LIGHT    = 10,
        OBJECTTYPE_CAMERA   = 11,
        OBJECTTYPE_SPEAKER  = 12,
        OBJECTTYPE_LIGHTPROBE = 13,
        OBJECTTYPE_ARMATURE = 25,
        OBJECTTYPE_LATTICE  = 22
    };

    /**
     *  The transform of the object relative to its parent (or the scene). 'isApproximate' is set when the matrix has a
     *  shear that a translation, rotation and scale cannot hold; the shear is left out then.
     */
    static void ReadTransform( const CBlendStructView& object, MATH::TFloat32Transform3D& transform, bool& isApproximate );

    /** The matrix of the object relative to its parent (or the scene) */
    static MATH::TFloat32Matrix4D ReadMatrix( const CBlendStructView& object );

    /** The rotation of three Euler angles (radians) in the rotation mode of Blender (1 XYZ, 2 XZY, 3 YXZ, 4 YZX, 5 ZXY, 6 ZYX) */
    static MATH::TFloat32Quaternion EulerToQuaternion( const Float32* angles, Int64 mode );

    /** The rotation of an angle (radians) around an axis that does not have to be a unit vector; the identity for a zero axis */
    static MATH::TFloat32Quaternion AxisAngleToQuaternion( const Float32* axis, Float32 angle );

    /** The name of the type of the object: "mesh", "camera", "armature" ... */
    static const char* GetTypeName( Int64 type );

    /** Whether the object is hidden in renders (the render restriction of the object) */
    static bool IsHiddenForRender( const CBlendStructView& object );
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDOBJECTREADER_H ? */
