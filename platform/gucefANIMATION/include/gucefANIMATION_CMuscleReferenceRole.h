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

#ifndef GUCEF_ANIMATION_CMUSCLEREFERENCEROLE_H
#define GUCEF_ANIMATION_CMUSCLEREFERENCEROLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the reference pose (T-pose) of one avatar says about one role of a rig profile.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CMuscleReferenceRole
{
    public:

    CMuscleReferenceRole( void );

    /** Whether the avatar has a bone for the role */
    bool IsKnown( void ) const { return m_known; }
    void SetIsKnown( bool value ) { m_known = value; }

    /** The joint in the profile frame above the ground, in the unit of the avatar */
    const MATH::TFloat32Vector3D& GetPosition( void ) const { return m_position; }
    void SetPosition( const MATH::TFloat32Vector3D& value ) { m_position = value; }

    /** Turns the bone from the pose of the avatar into the reference pose of the profile, in the profile frame */
    const MATH::TFloat32Quaternion& GetAlignment( void ) const { return m_alignment; }
    void SetAlignment( const MATH::TFloat32Quaternion& value ) { m_alignment = value; }

    /** Whether the reference pose of the profile states a direction for the bone itself */
    bool IsAimed( void ) const { return m_aimed; }
    void SetIsAimed( bool value ) { m_aimed = value; }

    private:

    bool m_known;
    MATH::TFloat32Vector3D m_position;
    MATH::TFloat32Quaternion m_alignment;
    bool m_aimed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CMUSCLEREFERENCEROLE_H ? */
