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

#ifndef GUCEF_ANIMATION_CMUSCLEBODYPART_H
#define GUCEF_ANIMATION_CMUSCLEBODYPART_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  A part of the body a muscle space describes: a role of the profile with its mass and the place of its joint in the
 *  reference pose. Muscle space states the motion of the centre of mass of all parts, see CMuscleBodyModel.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CMuscleBodyPart
{
    public:

    CMuscleBodyPart( void );

    const CORE::CString& GetRole( void ) const { return m_role; }
    void SetRole( const CORE::CString& value ) { m_role = value; }

    /** The role at whose joint the bone of the part points, empty for none */
    const CORE::CString& GetAimRole( void ) const { return m_aimRole; }
    void SetAimRole( const CORE::CString& value ) { m_aimRole = value; }

    /** The mass lies half way between the joints of the part and of this role, empty: at the joint */
    const CORE::CString& GetMassRole( void ) const { return m_massRole; }
    void SetMassRole( const CORE::CString& value ) { m_massRole = value; }

    /** Share of the mass of the body, in any unit; not negative */
    Float32 GetMass( void ) const { return m_mass; }
    void SetMass( Float32 value ) { m_mass = value; }

    /** The joint in the reference pose, in the profile frame above the ground, in any unit */
    const MATH::TFloat32Vector3D& GetPosition( void ) const { return m_position; }
    void SetPosition( const MATH::TFloat32Vector3D& value ) { m_position = value; }

    private:

    CORE::CString m_role;
    CORE::CString m_aimRole;
    CORE::CString m_massRole;
    Float32 m_mass;
    MATH::TFloat32Vector3D m_position;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CMUSCLEBODYPART_H ? */
