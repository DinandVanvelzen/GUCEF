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

#ifndef GUCEF_ANIMATION_CCHAINRESAMPLER_H
#define GUCEF_ANIMATION_CCHAINRESAMPLER_H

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
 *  Maps the local rotations of a chain of K joints onto a chain of M joints: tails, spines
 *  and necks of different joint counts, ropes, and chain edits (a bone inserted into or removed from an animated
 *  chain).
 *
 *  Each chain is described by the arc fractions of its joints: the share of the chain length, measured along the joints
 *  in the reference pose, at which a joint lies (0 at the first joint, 1 at the last). Joint i owns the interval from
 *  the midpoint with its predecessor to the midpoint with its successor; the first interval starts at 0 and the last
 *  ends at 1, so both chains partition [0, 1]. A source rotation is treated as a rotation density spread evenly over its
 *  interval; a target joint receives the share of every source rotation vector that falls in its own interval:
 *
 *      q'_j = exp( sum_i log( q_i ) * |I_i ^ J_j| / |I_i| )
 *
 *  Properties: K = M with the same fractions is the identity; rotations about one axis keep their total angle and so
 *  the direction of the last joint exactly; for mixed axes the error is of second order in the angle per joint. A
 *  source interval of zero length gives its rotation whole to the target interval that contains it.
 *
 *  Build() allocates; every other member is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CChainResampler
{
    public:

    CChainResampler( void );
    CChainResampler( const CChainResampler& src );
    ~CChainResampler();
    CChainResampler& operator=( const CChainResampler& src );

    /**
     *  Computes the weights. Allocates; not for the hot path.
     *
     *  @param sourceFractions  the arc fractions of the K source joints, ascending in [0, 1]
     *  @param targetFractions  the arc fractions of the M target joints, ascending in [0, 1]
     *  @return false, with this resampler cleared, for an empty chain, a NULL array or fractions that are not finite,
     *          outside [0, 1] or descending
     */
    bool Build( const Float32* sourceFractions, UInt32 sourceCount, const Float32* targetFractions, UInt32 targetCount );

    /** As Build() with joints at equal spacing on both chains */
    bool BuildUniform( UInt32 sourceCount, UInt32 targetCount );

    void Clear( void );

    bool IsValid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetSourceCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetTargetCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether every target joint takes exactly the source joint of the same index */
    bool IsIdentity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The share of the rotation of source joint 'source' that target joint 'target' receives; 0 out of range */
    Float32 GetWeight( UInt32 target, UInt32 source ) const;

    /**
     *  The target rotations from the source rotations.
     *
     *  @param source   GetSourceCount() local rotations
     *  @param target   receives GetTargetCount() local rotations; must not overlap 'source'
     */
    void Resample( const MATH::TFloat32Quaternion* source, MATH::TFloat32Quaternion* target ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Flags of the targets from those of the sources: a target gets 'flag' when a source that contributes to it has it,
     *  and loses it otherwise. Other bits of the target flags are kept.
     */
    void ResampleFlags( const UInt8* sourceFlags, UInt8* targetFlags, UInt8 flag ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The arc fractions of joints at the given positions: the length along the joints up to each joint over the
     *  whole length. A chain without length gets equal spacing; a single joint gets 0.
     */
    static void ComputeArcFractions( const MATH::TFloat32Vector3D* positions, UInt32 count, Float32* fractions ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The rotation vector (axis times angle, the angle in [0, pi]) of a unit quaternion */
    static MATH::TFloat32Vector3D Log( const MATH::TFloat32Quaternion& rotation ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The unit quaternion of a rotation vector */
    static MATH::TFloat32Quaternion Exp( const MATH::TFloat32Vector3D& rotationVector ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    struct SWeight
    {
        UInt32 source;
        Float32 weight;
    };

    typedef GUCEF::vector< SWeight > TWeightVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    TWeightVector m_weights;        /**< per target joint its sources, in target order */
    TUInt32Vector m_first;          /**< per target joint the first of its weights, plus the end */
    UInt32 m_sourceCount;
    UInt32 m_targetCount;
    bool m_identity;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCHAINRESAMPLER_H ? */
