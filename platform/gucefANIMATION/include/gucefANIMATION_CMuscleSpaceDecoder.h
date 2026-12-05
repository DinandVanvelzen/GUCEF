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

#ifndef GUCEF_ANIMATION_CMUSCLESPACEDECODER_H
#define GUCEF_ANIMATION_CMUSCLESPACEDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_ANIMATION_CMUSCLETABLE_H
#include "gucefANIMATION_CMuscleTable.h"
#define GUCEF_ANIMATION_CMUSCLETABLE_H
#endif /* GUCEF_ANIMATION_CMUSCLETABLE_H ? */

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

class CRigProfile;
class CAnimationClip;

/*-------------------------------------------------------------------------*/

/**
 *  Converts muscle values into role space rotations of a rig profile.
 *
 *  Per muscle the table gives an angle (CMuscleTable::SMuscle::GetAngle() times the sign) about an axis of the role
 *  frame. Per role the up to three angles are composed as twist first, then one swing whose two components are the
 *  front-back and the side angles:
 *
 *      twist = normalize( tan( t / 2 ) * d, 1 )
 *      swing = normalize( tan( f / 2 ) * F + tan( s / 2 ) * S, 1 )
 *      q     = swing * twist
 *
 *  with d the role direction, F and S the front-back and side axes. A swing built from the tangents of the half angles
 *  is exact for each axis alone; for both together it is the swing whose components are those tangents, as muscle
 *  space representations compose them. All muscles at 0 (and no centre) give the identity for every role, which is the
 *  reference pose in role space.
 *
 *  The body position and rotation curves (the root) become the translation and rotation of the root role of the
 *  profile (the hips): the position minus the reference body position, in units of the height of the source as role
 *  space stores translations (CRetargetBinding scales them by the height of the target), and the rotation, both brought
 *  from a mirrored source space when the table says so. Other curves (IK goals, game curves) are kept as scalar curves.
 *
 *  Bind() allocates; Decode() and DecodeRoot() are realtime-safe. Not thread-bound: a bound decoder may be used by
 *  several threads at once for decoding.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CMuscleSpaceDecoder
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt8 > TUInt8Vector;

    /** A Hermite curve with slopes per second, as muscle-space clips store their curves */
    struct GUCEF_ANIMATION_PUBLIC_CPP SCurve
    {
        CORE::CString name;
        TFloat32Vector times;           /**< seconds, ascending */
        TFloat32Vector values;
        TFloat32Vector inSlopes;
        TFloat32Vector outSlopes;
        TUInt8Vector stepped;           /**< per key non zero when the value holds until the next key; may be empty */

        SCurve( void );

        UInt32 GetKeyCount( void ) const;

        bool IsStepped( UInt32 key ) const;

        /** The value at a time; before the first and after the last key the value of that key */
        Float32 Evaluate( Float32 time ) const;
    };
    typedef GUCEF::vector< SCurve > TCurveVector;

    CMuscleSpaceDecoder( void );

    /**
     *  Takes a copy of the table and resolves its muscles against the profile. False, leaving the decoder unbound, when
     *  a role of a muscle is not in the profile, has no direction, or two muscles share a role and an axis.
     */
    bool Bind( const CMuscleTable& table, const CRigProfile& profile );

    bool IsBound( void ) const;

    const CMuscleTable& GetTable( void ) const;

    /** Changes the limits of a bound muscle (an avatar with its own limits); false for an index out of range */
    bool SetLimits( UInt32 muscle, Float32 minDegrees, Float32 maxDegrees, Float32 centerDegrees );

    /** The number of roles of the bound profile */
    UInt32 GetRoleCount( void ) const;

    /** The profile role a muscle turns, -1 for an index out of range */
    Int32 GetRoleOfMuscle( UInt32 muscle ) const;

    /** The unit axis of a muscle in the profile frame, before its sign */
    MATH::TFloat32Vector3D GetAxisOfMuscle( UInt32 muscle ) const;

    /** The root role of the profile, -1 when it has none */
    Int32 GetRootRole( void ) const;

    /**
     *  The role space rotations of the muscle values.
     *
     *  @param values           one per muscle of the table, in its order
     *  @param roleRotations    one per role of the profile; roles without muscles get the identity
     *  @return false for counts that do not fit or an unbound decoder
     */
    bool Decode( const Float32* values, UInt32 valueCount, MATH::TFloat32Quaternion* roleRotations, UInt32 roleCount ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The rotation of one role from its three angles in degrees (twist, front-back, side), signs applied */
    MATH::TFloat32Quaternion ComposeRole( UInt32 role, Float32 twistDegrees, Float32 frontBackDegrees, Float32 sideDegrees ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The root role translation offset (units of the height of the source) and rotation, in the profile frame, of a
     *  body position and rotation in the source space
     */
    void DecodeRoot( const MATH::TFloat32Vector3D& bodyPosition   ,
                     const MATH::TFloat32Quaternion& bodyRotation ,
                     MATH::TFloat32Vector3D& rootOffset           ,
                     MATH::TFloat32Quaternion& rootRotation       ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  A role space clip of the profile from the curves of a muscle-space clip, sampled uniformly over the time of the
     *  curves at 'sampleRate' (30 when not positive): a rotation track per role that a curve drives, a translation and
     *  a rotation track of the root role for the body curves, and a scalar track per other curve.
     *
     *  @param scalarCurves     receives the names of the curves that became scalar tracks, may be NULL
     *  @return false for an unbound decoder or curves without keys
     */
    bool DecodeClip( const TCurveVector& curves                         ,
                     const CORE::CString& name                          ,
                     Float32 sampleRate                                 ,
                     CAnimationClip& roleClip                           ,
                     CORE::CString::StringVector* scalarCurves = GUCEF_NULL ) const;

    private:

    struct SRoleSlot
    {
        Int32 muscles[ CMuscleTable::AXIS_COUNT ];  /**< per axis the muscle, -1 for none */
        MATH::TFloat32Vector3D axes[ CMuscleTable::AXIS_COUNT ];

        SRoleSlot( void );
    };
    typedef GUCEF::vector< SRoleSlot > TRoleSlotVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    CMuscleTable m_table;
    CORE::CString m_profileId;
    CORE::CString::StringVector m_roleIds;
    TRoleSlotVector m_slots;
    TInt32Vector m_roleOfMuscle;
    Int32 m_rootRole;
    bool m_bound;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CMUSCLESPACEDECODER_H ? */
