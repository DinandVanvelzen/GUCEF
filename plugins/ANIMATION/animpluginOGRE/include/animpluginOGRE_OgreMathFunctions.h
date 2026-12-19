/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_ETYPES_H
#include "gucefANIMATION_ETypes.h"
#define GUCEF_ANIMATION_ETYPES_H
#endif /* GUCEF_ANIMATION_ETYPES_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#include "animpluginOGRE_ogreV1.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREV1_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  Conversions between the Ogre and the gucefMATH value types. Both use the same handedness and the same meaning of
 *  the components (Ogre stores quaternions w first, gucefMATH x first), so only the order of the members changes.
 *  Ogre built with double precision Real converts to Float32 here.
 */

inline MATH::TFloat32Vector3D
ToMathVector( const Ogre::Vector3& v )
{
    return MATH::TFloat32Vector3D( (Float32) v.x, (Float32) v.y, (Float32) v.z );
}

/*-------------------------------------------------------------------------*/

inline MATH::TFloat32Quaternion
ToMathQuaternion( const Ogre::Quaternion& q )
{
    return MATH::TFloat32Quaternion::FromXYZW( (Float32) q.x, (Float32) q.y, (Float32) q.z, (Float32) q.w );
}

/*-------------------------------------------------------------------------*/

inline Ogre::Vector3
ToOgreVector( const MATH::TFloat32Vector3D& v )
{
    return Ogre::Vector3( (Ogre::Real) v.x, (Ogre::Real) v.y, (Ogre::Real) v.z );
}

/*-------------------------------------------------------------------------*/

inline Ogre::Vector3
ToOgreVector( const MATH::TFloat32Vector4D& v )
{
    return Ogre::Vector3( (Ogre::Real) v.x, (Ogre::Real) v.y, (Ogre::Real) v.z );
}

/*-------------------------------------------------------------------------*/

inline Ogre::Quaternion
ToOgreQuaternion( const MATH::TFloat32Quaternion& q )
{
    return Ogre::Quaternion( (Ogre::Real) q.w, (Ogre::Real) q.x, (Ogre::Real) q.y, (Ogre::Real) q.z );
}

/*-------------------------------------------------------------------------*/

/** The transform of a node state: position, orientation and scale relative to the parent */
inline MATH::TFloat32Transform3D
ToMathTransform( const Ogre::Vector3& position, const Ogre::Quaternion& orientation, const Ogre::Vector3& scale )
{
    MATH::TFloat32Transform3D transform;
    transform.position = MATH::TFloat32Transform3D::TPositionVector( (Float32) position.x, (Float32) position.y, (Float32) position.z );
    transform.rotation = ToMathQuaternion( orientation );
    transform.scale = ToMathVector( scale );
    return transform;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */
