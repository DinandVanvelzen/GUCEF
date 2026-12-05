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

#ifndef GUCEF_ANIMATION_CRIGROLE_H
#define GUCEF_ANIMATION_CRIGROLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#include "gucefCORE_CDataNodeSerializableSettings.h"
#define GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#endif /* GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_CJOINTLIMIT_H
#include "gucefANIMATION_CJointLimit.h"
#define GUCEF_ANIMATION_CJOINTLIMIT_H
#endif /* GUCEF_ANIMATION_CJOINTLIMIT_H ? */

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
 *  One role of a rig profile: a semantic bone such as "LeftUpperArm", or a chain such as a tail. A value type.
 *  Directions are in the space of the profile (right-handed, Y up, +Z forward, +X left) in the reference pose.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigRole
{
    public:

    typedef GUCEF::vector< MATH::TFloat32Vector3D > TDirectionVector;

    /** The highest joint count of a chain that states none */
    static const UInt32 DefaultChainMaximum = 128;

    CORE::CString id;                           /**< unique in the profile */
    CORE::CString parent;                       /**< the parent role, for a chain role the role it starts at; empty for a root */
    bool required;                              /**< a mapping is complete only with all required roles */
    TRoleKind kind;
    TRoleSide side;
    CORE::CString mirror;                       /**< the counterpart on the other side, may be empty */
    MATH::TFloat32Vector3D direction;           /**< towards the child in the reference pose, unit length; zero when the role states none */
    TRoleTranslationPolicy translation;
    CJointLimit limit;                          /**< in role space about the direction; not enabled when the role has none */
    UInt32 chainMinimum;                        /**< chain roles: the fewest bones of a mapping */
    UInt32 chainMaximum;                        /**< chain roles: the most bones of a mapping */
    TDirectionVector chainCurve;                /**< chain roles: directions evenly spaced over the arc, empty for a straight chain along 'direction' */
    CORE::CString deriveFrom;                   /**< derived roles: the role whose twist is shared */
    Float32 twistFraction;                      /**< derived roles: the share of that twist, in [-1, 1] */

    CRigRole( void );

    bool HasDirection( void ) const;

    /** The direction of the reference pose at an arc fraction in [0, 1] of a chain; 'direction' for a straight one */
    MATH::TFloat32Vector3D GetChainDirection( Float32 arcFraction ) const;

    /** Checks the values that need no other role. 'problem' receives the reason of a failure */
    bool Validate( CORE::CString& problem ) const;

    /** Writes the members of the role into 'node', members at their default left out */
    bool Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings ) const;

    /** Reads a role. Only "id" is mandatory. False, leaving this role unchanged, for malformed members */
    bool Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGROLE_H ? */
