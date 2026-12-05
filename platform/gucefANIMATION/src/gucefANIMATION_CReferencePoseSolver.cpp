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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_DIRECTIONS_H
#include "gucefMATH_directions.h"
#define GUCEF_MATH_DIRECTIONS_H
#endif /* GUCEF_MATH_DIRECTIONS_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#include "gucefANIMATION_CSkeletonTopologyAnalyzer.h"
#define GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H
#endif /* GUCEF_ANIMATION_CSKELETONTOPOLOGYANALYZER_H ? */

#include "gucefANIMATION_CReferencePoseSolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/* role directions this close (cosine) count as the same */
static const Float32 SameDirectionCosine = 0.99f;

/* corrections below this angle in radians are not stored */
static const Float32 NegligibleAngle = 1.0e-5f;

/* offsets shorter than this cannot be pointed */
static const Float32 MinimumLength = 1.0e-6f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef MATH::TFloat32DirectionVector3D TDirection;
typedef GUCEF::vector< UInt32 > TUInt32Vector;

/*-------------------------------------------------------------------------*/

/** What the solver does with one bone */
struct SBoneTask
{
    bool aim;
    TVector direction;                  /**< where the bone points in the reference, model space */
    TUInt32Vector targets;              /**< the bones whose mean joint it points at */
    Int32 front;                        /**< twist: this joint lies along 'twistAxis' of 'back' */
    Int32 back;
    TVector twistAxis;

    SBoneTask( void ) : aim( false ), direction(), targets(), front( -1 ), back( -1 ), twistAxis() {}
};

/*-------------------------------------------------------------------------*/

static TVector
ToVector( const MATH::TFloat32Transform3D::TPositionVector& p )
{GUCEF_TRACE;

    return TVector( p.x, p.y, p.z );
}

/*-------------------------------------------------------------------------*/

/** The rotation of the shortest arc from 'from' to 'to'; false for vectors without length */
static bool
ShortestArc( const TVector& from, const TVector& to, TQuaternion& out )
{GUCEF_TRACE;

    TVector f;
    TVector t;
    if ( !from.TryNormalize( f, MinimumLength ) || !to.TryNormalize( t, MinimumLength ) )
        return false;
    out = TQuaternion::FromTo( TDirection::FromNormalized( f ), TDirection::FromNormalized( t ) );
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
IsBelow( const CSkeletonDefinition& skeleton, UInt32 bone, UInt32 ancestor )
{GUCEF_TRACE;

    Int32 b = skeleton.GetBone( bone ).parent;
    while ( b >= 0 )
    {
        if ( static_cast< UInt32 >( b ) == ancestor )
            return true;
        b = skeleton.GetBone( static_cast< UInt32 >( b ) ).parent;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static void
ComputeModel( const CSkeletonDefinition& skeleton, const GUCEF::vector< TQuaternion >* corrections, CReferencePoseSolver::TTransformVector& model )
{GUCEF_TRACE;

    const UInt32 boneCount = skeleton.GetBoneCount();
    model.resize( boneCount );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        MATH::TFloat32Transform3D local = skeleton.GetBone( b ).bindLocal;
        if ( GUCEF_NULL != corrections )
            local.rotation = ( local.rotation * (*corrections)[ b ] ).Normalized();
        const Int32 parent = skeleton.GetBone( b ).parent;
        model[ b ] = parent < 0 ? local : MATH::TFloat32Transform3D::Combine( model[ parent ], local );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReferencePoseSolver::SAxes::SAxes( void )
    : up( 0.0f, 1.0f, 0.0f )
    , forward( 0.0f, 0.0f, 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReferencePoseSolver::CReferencePoseSolver( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReferencePoseSolver::Solve( const CSkeletonDefinition& skeleton ,
                             const CRigProfileRegistry& profiles ,
                             CRigMapping& mapping                ) const
{GUCEF_TRACE;

    CSkeletonTopologyAnalyzer::SAnalysis analysis;
    SAxes axes;
    if ( CSkeletonTopologyAnalyzer().Analyze( skeleton, analysis ) && analysis.hasGeometry )
    {
        axes.up = analysis.up;
        axes.forward = analysis.forward;
    }
    return Solve( skeleton, profiles, axes, mapping );
}

/*-------------------------------------------------------------------------*/

bool
CReferencePoseSolver::Solve( const CSkeletonDefinition& skeleton ,
                             const CRigProfileRegistry& profiles ,
                             const SAxes& axes                   ,
                             CRigMapping& mapping                ) const
{GUCEF_TRACE;

    const UInt32 boneCount = skeleton.GetBoneCount();
    TVector up;
    if ( !axes.up.TryNormalize( up, MinimumLength ) )
        up = TVector( 0.0f, 1.0f, 0.0f );
    TVector forward;
    if ( !( axes.forward - up * axes.forward.Dot( up ) ).TryNormalize( forward, MinimumLength ) )
        forward = up.GetAnyPerpendicular().Normalized();
    const TVector left = up.Cross( forward );

    // what to do per bone, from every binding
    GUCEF::vector< SBoneTask > tasks( boneCount );
    for ( size_t n=0; n<mapping.bindings.size(); ++n )
    {
        const CRigMapping::SBinding& binding = mapping.bindings[ n ];
        TRigProfilePtr profile;
        if ( !profiles.TryGetProfile( binding.profileId, profile ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ReferencePoseSolver: Profile \"" << binding.profileId << "\" is not registered" );
            return false;
        }

        // the first bone of every mapped role
        const UInt32 roleCount = profile->GetRoleCount();
        GUCEF::vector< Int32 > boneOfRole( roleCount, -1 );
        GUCEF::vector< TUInt32Vector > chainOfRole( roleCount );
        for ( UInt32 r=0; r<roleCount; ++r )
        {
            const CRigRole& role = profile->GetRole( r );
            TUInt32Vector bones;
            CRigMapping::TRoleToBoneMap::const_iterator single = binding.roles.find( role.id );
            CRigMapping::TChainMap::const_iterator chain = binding.chains.find( role.id );
            CRigMapping::TStringVector names;
            if ( single != binding.roles.end() )
                names.push_back( (*single).second );
            else
            if ( chain != binding.chains.end() )
                names = (*chain).second;
            for ( size_t i=0; i<names.size(); ++i )
            {
                const Int32 bone = skeleton.FindBone( names[ i ] );
                if ( bone < 0 )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ReferencePoseSolver: Bone \"" << names[ i ] << "\" of role \"" << role.id << "\" is not in \"" << skeleton.GetId() << "\"" );
                    return false;
                }
                bones.push_back( static_cast< UInt32 >( bone ) );
            }
            if ( !bones.empty() )
                boneOfRole[ r ] = static_cast< Int32 >( bones[ 0 ] );
            chainOfRole[ r ] = bones;
        }

        for ( UInt32 r=0; r<roleCount; ++r )
        {
            const CRigRole& role = profile->GetRole( r );
            if ( boneOfRole[ r ] < 0 || ROLEKIND_DERIVED == role.kind )
                continue;

            if ( ROLEKIND_CHAIN == role.kind )
            {
                const TUInt32Vector& bones = chainOfRole[ r ];
                for ( size_t i=0; i+1<bones.size(); ++i )
                {
                    const MATH::TFloat32Vector3D d = role.GetChainDirection( ( static_cast< Float32 >( i ) + 0.5f ) / static_cast< Float32 >( bones.size() - 1 ) );
                    SBoneTask& task = tasks[ bones[ i ] ];
                    task.aim = true;
                    task.direction = left * d.x + up * d.y + forward * d.z;
                    task.targets.assign( 1, bones[ i + 1 ] );
                }
                continue;
            }
            if ( !role.HasDirection() )
                continue;

            // the nearest mapped descendant roles of the same direction, else the required ones (a foot below a lower leg)
            const UInt32 bone = static_cast< UInt32 >( boneOfRole[ r ] );
            SBoneTask& task = tasks[ bone ];
            task.targets.clear();
            TUInt32Vector required;
            CRigProfile::TUInt32Vector open;
            profile->GetChildRoles( r, open );
            while ( !open.empty() )
            {
                const UInt32 c = open.back();
                open.pop_back();
                const CRigRole& child = profile->GetRole( c );
                if ( boneOfRole[ c ] < 0 || ROLEKIND_DERIVED == child.kind )
                {
                    CRigProfile::TUInt32Vector more;
                    profile->GetChildRoles( c, more );
                    open.insert( open.end(), more.begin(), more.end() );
                    continue;
                }
                const MATH::TFloat32Vector3D childDirection = ROLEKIND_CHAIN == child.kind ? child.GetChainDirection( 0.0f ) : child.direction;
                const UInt32 target = static_cast< UInt32 >( boneOfRole[ c ] );
                if ( !IsBelow( skeleton, target, bone ) )
                    continue;
                if ( childDirection.Dot( role.direction ) >= SameDirectionCosine )
                    task.targets.push_back( target );
                else
                if ( child.required )
                    required.push_back( target );
            }
            if ( task.targets.empty() )
                task.targets = required;
            if ( task.targets.empty() )
                continue;
            task.aim = true;
            task.direction = left * role.direction.x + up * role.direction.y + forward * role.direction.z;

            // palm down: the index lies forward of the outer fingers
            const bool leftHand = role.id == "LeftHand";
            if ( leftHand || role.id == "RightHand" )
            {
                const CORE::CString side( leftHand ? "Left" : "Right" );
                const Int32 index = profile->FindRole( side + "IndexProximal" );
                const char* const outer[ 3 ] = { "LittleProximal", "RingProximal", "MiddleProximal" };
                Int32 back = -1;
                for ( UInt32 i=0; i<3 && back < 0; ++i )
                {
                    const Int32 o = profile->FindRole( side + outer[ i ] );
                    if ( o >= 0 && boneOfRole[ o ] >= 0 )
                        back = boneOfRole[ o ];
                }
                if ( index >= 0 && boneOfRole[ index ] >= 0 && back >= 0 && back != boneOfRole[ index ] )
                {
                    task.front = boneOfRole[ index ];
                    task.back = back;
                    task.twistAxis = forward;
                }
            }
        }
    }

    // parent-first, with the corrections of the ancestors applied
    TTransformVector bind;
    ComputeModel( skeleton, GUCEF_NULL, bind );
    GUCEF::vector< TQuaternion > corrections( boneCount );
    GUCEF::vector< UInt8 > corrected( boneCount, 0 );
    TTransformVector model( boneCount );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const Int32 parent = skeleton.GetBone( b ).parent;
        const MATH::TFloat32Transform3D& local = skeleton.GetBone( b ).bindLocal;
        model[ b ] = parent < 0 ? local : MATH::TFloat32Transform3D::Combine( model[ parent ], local );
        const SBoneTask& task = tasks[ b ];
        if ( !task.aim )
            continue;

        // the offsets of joints below in the frame of the bone do not change; only its rotation does
        const TQuaternion toBind = bind[ b ].rotation.Inverse();
        const TQuaternion current = model[ b ].rotation;
        TVector target;
        for ( size_t i=0; i<task.targets.size(); ++i )
            target += ToVector( bind[ task.targets[ i ] ].position - bind[ b ].position );
        target = target / static_cast< Float32 >( task.targets.size() );
        const TVector pointing = current.Rotate( toBind.Rotate( target ) );
        TQuaternion swing;
        if ( !ShortestArc( pointing, task.direction, swing ) )
            continue;
        TQuaternion rotation = ( swing * current ).Normalized();

        if ( task.front >= 0 )
        {
            TVector axis = task.direction.Normalized();
            const TVector across = rotation.Rotate( toBind.Rotate( ToVector( bind[ task.front ].position - bind[ task.back ].position ) ) );
            const TVector have = across - axis * across.Dot( axis );
            const TVector want = task.twistAxis - axis * task.twistAxis.Dot( axis );
            TQuaternion twist;
            if ( ShortestArc( have, want, twist ) )
                rotation = ( twist * rotation ).Normalized();
        }

        corrections[ b ] = ( current.Inverse() * rotation ).Normalized();
        corrected[ b ] = 1;
        model[ b ].rotation = rotation;
    }

    CRigMapping::TCorrectionMap result;
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        if ( 0 == corrected[ b ] )
            continue;
        TQuaternion c = corrections[ b ];
        if ( c.w < 0.0f )
            c = -c;
        const Float32 w = c.w > 1.0f ? 1.0f : c.w;
        if ( 2.0f * acosf( w ) > NegligibleAngle )
            result[ skeleton.GetBone( b ).name ] = c;
    }
    mapping.referenceCorrections = result;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CReferencePoseSolver::GetReferenceModelPose( const CSkeletonDefinition& skeleton           ,
                                             const CRigMapping::TCorrectionMap& corrections ,
                                             TTransformVector& model                       )
{GUCEF_TRACE;

    const UInt32 boneCount = skeleton.GetBoneCount();
    GUCEF::vector< TQuaternion > perBone( boneCount );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        CRigMapping::TCorrectionMap::const_iterator i = corrections.find( skeleton.GetBone( b ).name );
        if ( i != corrections.end() )
            perBone[ b ] = (*i).second;
    }
    ComputeModel( skeleton, &perBone, model );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
