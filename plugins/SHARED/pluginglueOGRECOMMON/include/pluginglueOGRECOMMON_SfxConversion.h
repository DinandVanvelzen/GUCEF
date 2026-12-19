/*
 *  pluginglueOGRECOMMON: Header only adapters between GUCEF and the Ogre 1.x and Ogre-Next APIs, compiled into the plugins that use them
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

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#include "pluginglueOGRECOMMON_macros.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
#include "OgreVector3.h"
#else
#include "OgreVector.h"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */
#include "OgreQuaternion.h"

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Conversions between the vector and quaternion types of gucefMATH, which the interfaces of gucefSFX use, and those
 *  of Ogre. They copy element by element, so the compiler makes plain register moves: no allocation, no memory casts,
 *  and every value, including NaN payloads and signed zeros, keeps its bits.
 *
 *  Both vectors are three floats in the order x, y, z. The quaternion of gucefMATH is stored x, y, z, w and the Ogre
 *  constructor takes w, x, y, z: the conversions name the components.
 */

inline Ogre::Vector3
ToOgre( const MATH::TFloat32Vector3D& v )
{
    return Ogre::Vector3( v.x, v.y, v.z );
}

inline Ogre::Quaternion
ToOgre( const MATH::TFloat32Quaternion& q )
{
    return Ogre::Quaternion( q.w, q.x, q.y, q.z );
}

inline MATH::TFloat32Vector3D
ToMath( const Ogre::Vector3& v )
{
    return MATH::TFloat32Vector3D( v.x, v.y, v.z );
}

inline MATH::TFloat32Quaternion
ToMath( const Ogre::Quaternion& q )
{
    return MATH::TFloat32Quaternion::FromXYZW( q.x, q.y, q.z, q.w );
}

/** Writes an Ogre value into an output of a gucefSFX interface, without a temporary */
inline void
AssignToMath( const Ogre::Vector3& v, MATH::TFloat32Vector3D& out )
{
    out.x = v.x; out.y = v.y; out.z = v.z;
}

inline void
AssignToMath( const Ogre::Quaternion& q, MATH::TFloat32Quaternion& out )
{
    out.x = q.x; out.y = q.y; out.z = q.z; out.w = q.w;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */
