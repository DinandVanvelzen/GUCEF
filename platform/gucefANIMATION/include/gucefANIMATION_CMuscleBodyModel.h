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

#ifndef GUCEF_ANIMATION_CMUSCLEBODYMODEL_H
#define GUCEF_ANIMATION_CMUSCLEBODYMODEL_H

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

#ifndef GUCEF_ANIMATION_CMUSCLEREFERENCEROLE_H
#include "gucefANIMATION_CMuscleReferenceRole.h"
#define GUCEF_ANIMATION_CMUSCLEREFERENCEROLE_H
#endif /* GUCEF_ANIMATION_CMUSCLEREFERENCEROLE_H ? */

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

class CMuscleTable;
class CRigProfile;

/*-------------------------------------------------------------------------*/

/**
 *  The body a muscle space clip moves. Muscle space does not state where the hips are: its body position is the centre
 *  of mass of the body, in units of the height of that centre in the reference pose, and its body rotation is the
 *  orientation of the torso, spanned by the hip and the shoulder joints, relative to the reference pose. This class
 *  finds the hips from them and from the pose of the other roles.
 *
 *  It works on the body parts of a muscle table (CMuscleBodyPart): their masses and their joints in the reference pose,
 *  which SetReferencePose() replaces with those of an avatar. A table without parts gives a model without parts, for
 *  which the body is the hips.
 *
 *  The results are in role space: rotations against the reference pose of the profile, positions as offsets from the
 *  reference position of the root role in units of its height.
 *
 *  Bind() and SetReferencePose() allocate; the other functions are realtime-safe and may be used by several threads.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CMuscleBodyModel
{
    public:

    typedef GUCEF::vector< CMuscleReferenceRole > TReferenceVector;

    static const UInt32 MaxParts = 32;

    CMuscleBodyModel( void );

    /**
     *  Takes the parts of the table. False, leaving the model without parts, when a part names a role that is not in
     *  the profile, the parent role of a part is no part, the root role is no part, there are more than MaxParts, or
     *  the parts have no mass or no height.
     */
    bool Bind( const CMuscleTable& table, const CRigProfile& profile );

    /** Whether there are parts, so that the body is not the hips */
    bool HasParts( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Replaces the reference pose with that of an avatar. A part the avatar has no bone for lies at the joint of its
     *  parent.
     *
     *  @param reference    one per role of the profile
     *  @return false, changing nothing, for another count, no parts, or an avatar without a height
     */
    bool SetReferencePose( const TReferenceVector& reference );

    /** The reference pose per role of the profile; empty before Bind() */
    const TReferenceVector& GetReferencePose( void ) const;

    /**
     *  The hips of a pose.
     *
     *  @param bodyPosition     the centre of mass in the profile frame, in units of its height in the reference pose
     *  @param bodyRotation     the orientation of the body in the profile frame
     *  @param roleRotations    the role space rotations, one per role of the profile; that of the root role is not used
     *  @return false for a model without parts or another count
     */
    bool FindHips( const MATH::TFloat32Vector3D& bodyPosition    ,
                   const MATH::TFloat32Quaternion& bodyRotation  ,
                   const MATH::TFloat32Quaternion* roleRotations ,
                   UInt32 roleCount                              ,
                   MATH::TFloat32Vector3D& hipsOffset            ,
                   MATH::TFloat32Quaternion& hipsRotation        ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The place of a foot joint for an IK goal of muscle space: the sole below the joint, relative to the body and in
     *  the units of the body position.
     *
     *  @param footRole     the index of the role of the foot
     *  @param goal         the goal in the profile frame
     *  @param footOffset   receives the offset from the reference position of the root role
     *  @return false for a model without parts, another count or a role that is no part
     */
    bool FindFootOffset( UInt32 footRole                                ,
                         const MATH::TFloat32Vector3D& goal             ,
                         const MATH::TFloat32Vector3D& bodyPosition     ,
                         const MATH::TFloat32Quaternion& bodyRotation   ,
                         const MATH::TFloat32Quaternion* roleRotations  ,
                         UInt32 roleCount                               ,
                         MATH::TFloat32Vector3D& footOffset             ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    class CPart
    {
        public:

        CPart( void );

        UInt32 GetRole( void ) const { return m_role; }
        void SetRole( UInt32 value ) { m_role = value; }

        /** Index of a part before this one, -1 for the root */
        Int32 GetParent( void ) const { return m_parent; }
        void SetParent( Int32 value ) { m_parent = value; }

        /** Index of a part, -1 for the joint itself */
        Int32 GetMassPart( void ) const { return m_massPart; }
        void SetMassPart( Int32 value ) { m_massPart = value; }

        Float32 GetMass( void ) const { return m_mass; }
        void SetMass( Float32 value ) { m_mass = value; }

        const MATH::TFloat32Vector3D& GetPosition( void ) const { return m_position; }
        void SetPosition( const MATH::TFloat32Vector3D& value ) { m_position = value; }

        private:

        UInt32 m_role;
        Int32 m_parent;
        Int32 m_massPart;
        Float32 m_mass;
        MATH::TFloat32Vector3D m_position;
    };
    typedef GUCEF::vector< CPart > TPartVector;

    /** The parts of a pose with the hips in their reference place */
    class CPartPose
    {
        public:

        const MATH::TFloat32Vector3D& GetPosition( UInt32 index ) const { return m_positions[ index ]; }
        void SetPosition( UInt32 index, const MATH::TFloat32Vector3D& value ) { m_positions[ index ] = value; }

        /** Against the pose of the avatar */
        const MATH::TFloat32Quaternion& GetRotation( UInt32 index ) const { return m_rotations[ index ]; }
        void SetRotation( UInt32 index, const MATH::TFloat32Quaternion& value ) { m_rotations[ index ] = value; }

        private:

        MATH::TFloat32Vector3D m_positions[ MaxParts ];
        MATH::TFloat32Quaternion m_rotations[ MaxParts ];
    };

    void Solve( const MATH::TFloat32Quaternion* roleRotations, CPartPose& pose ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    MATH::TFloat32Vector3D FindCenter( const CPartPose& pose ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The orientation the hip and shoulder joints span; the identity when a part for them is missing */
    MATH::TFloat32Quaternion FindOrientation( const CPartPose& pose ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Derives the centre and orientation of the reference pose; false when it has no height */
    bool Measure( void );

    private:

    TPartVector m_parts;
    TReferenceVector m_reference;
    Int32 m_corners[ 4 ];                   /**< the parts of the left and right hip and the left and right shoulder joint, -1 for none */
    Float32 m_centerHeight;
    MATH::TFloat32Quaternion m_orientation;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CMUSCLEBODYMODEL_H ? */
