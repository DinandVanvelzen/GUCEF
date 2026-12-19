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

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETBINDING_H
#include "gucefANIMATION_CRetargetBinding.h"
#define GUCEF_ANIMATION_CRETARGETBINDING_H
#endif /* GUCEF_ANIMATION_CRETARGETBINDING_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CTWOBONEIKSOLVER_H
#include "gucefANIMATION_CTwoBoneIkSolver.h"
#define GUCEF_ANIMATION_CTWOBONEIKSOLVER_H
#endif /* GUCEF_ANIMATION_CTWOBONEIKSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CHumanoidFootIk.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Vector3D TVector;

/** The roles of the legs: per leg the upper leg, the lower leg and the foot */
const char* const LegRoles[ 2 ][ 3 ] =
{
    { "LeftUpperLeg", "LeftLowerLeg", "LeftFoot" },
    { "RightUpperLeg", "RightLowerLeg", "RightFoot" }
};

const char* const RootRole = "Hips";

const char* const ComponentNames[ 3 ] = { ".x", ".y", ".z" };

/** The only bone of a role, -1 when the role has no slot or more than one */
Int32
FindBoneOfRole( const CRetargetBinding& retarget, const CORE::CString& role )
{
    if ( 1 != retarget.GetSlotCountOfRole( role ) )
        return -1;
    const Int32 slot = retarget.FindSlot( role );
    return slot < 0 ? -1 : retarget.GetBoneOfSlot( (UInt32) slot );
}

bool
IsNumber( Float32 value )
{
    return value >= -GUCEF_FLOAT32MAX && value <= GUCEF_FLOAT32MAX;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CHumanoidFootIk::LeftFootGoalName = "LeftFootGoal";
const char* const CHumanoidFootIk::RightFootGoalName = "RightFootGoal";

/*-------------------------------------------------------------------------*/

CORE::CString
CHumanoidFootIk::GetGoalTrackName( bool isLeft, UInt32 component )
{GUCEF_TRACE;

    return CORE::CString( isLeft ? LeftFootGoalName : RightFootGoalName ) + ComponentNames[ component < 3 ? component : 2 ];
}

/*-------------------------------------------------------------------------*/

CHumanoidFootIk::CHumanoidFootIk( void )
    : m_binding()
    , m_model()
    , m_scalarValues()
    , m_rootReference( 0.0f, 0.0f, 0.0f )
{GUCEF_TRACE;

    for ( UInt32 leg=0; leg<2; ++leg )
    {
        m_upper[ leg ] = -1;
        m_lower[ leg ] = -1;
        m_end[ leg ] = -1;
        for ( UInt32 c=0; c<3; ++c )
            m_goalEntries[ leg ][ c ] = -1;
    }
}

/*-------------------------------------------------------------------------*/

CHumanoidFootIk::~CHumanoidFootIk()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CHumanoidFootIk::Unbind( void )
{GUCEF_TRACE;

    m_binding = TClipBindingPtr();
    m_scalarValues.clear();
    for ( UInt32 leg=0; leg<2; ++leg )
    {
        m_upper[ leg ] = -1;
        m_lower[ leg ] = -1;
        m_end[ leg ] = -1;
        for ( UInt32 c=0; c<3; ++c )
            m_goalEntries[ leg ][ c ] = -1;
    }
}

/*-------------------------------------------------------------------------*/

bool
CHumanoidFootIk::Bind( const TClipBindingPtr& binding, CORE::CString& problem )
{GUCEF_TRACE;

    Unbind();
    if ( binding.IsNULL() || !binding->IsBound() )
    {
        problem = "the clip is not bound";
        return false;
    }
    const CRetargetBinding* retarget = binding->GetRetargetBinding().GetPointerAlways();
    const TAnimationClipPtr& clip = binding->GetClip();
    const TSkeletonDefinitionPtr& skeleton = binding->GetSkeleton();
    if ( GUCEF_NULL == retarget || !retarget->IsValid() || clip.IsNULL() || skeleton.IsNULL() )
    {
        problem = "the clip is no role space clip with a rig mapping: foot IK needs the roles of the legs";
        return false;
    }

    UInt32 legs = 0;
    for ( UInt32 leg=0; leg<2; ++leg )
    {
        const Int32 upper = FindBoneOfRole( *retarget, LegRoles[ leg ][ 0 ] );
        const Int32 lower = FindBoneOfRole( *retarget, LegRoles[ leg ][ 1 ] );
        const Int32 end = FindBoneOfRole( *retarget, LegRoles[ leg ][ 2 ] );
        if ( upper < 0 || lower < 0 || end < 0 || skeleton->GetBone( (UInt32) lower ).parent != upper || skeleton->GetBone( (UInt32) end ).parent != lower )
            continue;
        Int32 entries[ 3 ];
        bool found = true;
        for ( UInt32 c=0; c<3 && found; ++c )
        {
            entries[ c ] = clip->FindTrack( GetGoalTrackName( 0 == leg, c ), ANIMATIONTRACKCHANNEL_SCALAR );
            found = entries[ c ] >= 0;
        }
        if ( !found )
            continue;
        m_upper[ leg ] = upper;
        m_lower[ leg ] = lower;
        m_end[ leg ] = end;
        for ( UInt32 c=0; c<3; ++c )
            m_goalEntries[ leg ][ c ] = entries[ c ];
        ++legs;
    }
    if ( 0 == legs )
    {
        problem = "no leg has its roles mapped to a chain of three bones and goal tracks in the clip";
        Unbind();
        return false;
    }

    // where the root role is in the reference pose: the origin of the goals
    Int32 rootBone = FindBoneOfRole( *retarget, RootRole );
    for ( UInt32 e=0; e<clip->GetTrackCount() && rootBone < 0; ++e )
        if ( ANIMATIONTRACKCHANNEL_TRANSLATION == clip->GetTrackEntry( e ).channel )
            rootBone = FindBoneOfRole( *retarget, clip->GetTrackEntry( e ).target );
    if ( rootBone < 0 )
    {
        problem = "the root role of the clip is not mapped";
        Unbind();
        return false;
    }
    CPose rest( skeleton->GetBoneCount() );
    retarget->GetRestPose( rest );
    CModelSpacePose restModel( skeleton->GetBoneCount() );
    if ( !CTransformHierarchySolver::LocalToModel( *skeleton, rest, restModel ) )
    {
        problem = "the reference pose of the binding does not fit the skeleton";
        Unbind();
        return false;
    }
    m_rootReference = restModel.GetTranslation( (UInt32) rootBone );

    m_model.Reserve( skeleton->GetBoneCount() );
    m_scalarValues.assign( clip->GetTrackCount(), 0.0f );
    m_binding = binding;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHumanoidFootIk::IsBound( void ) const
{GUCEF_TRACE;

    return !m_binding.IsNULL();
}

/*-------------------------------------------------------------------------*/

UInt32
CHumanoidFootIk::GetLegCount( void ) const
{GUCEF_TRACE;

    return ( m_upper[ 0 ] >= 0 ? 1 : 0 ) + ( m_upper[ 1 ] >= 0 ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

Float32*
CHumanoidFootIk::GetScalarValues( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_scalarValues.empty() ? GUCEF_NULL : &m_scalarValues[ 0 ];
}

/*-------------------------------------------------------------------------*/

void
CHumanoidFootIk::Apply( CPose& local, const CAnimationPlayer& player, const SRootMotionSample& applied, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_binding.IsNULL() || !( weight > 0.0f ) )
        return;
    const CSkeletonDefinition& skeleton = *m_binding->GetSkeleton().GetPointerAlways();
    const CRetargetBinding& retarget = *m_binding->GetRetargetBinding().GetPointerAlways();
    if ( local.GetBoneCount() != skeleton.GetBoneCount() )
        return;
    if ( weight > 1.0f )
        weight = 1.0f;
    const bool moved = 0.0f != applied.x || 0.0f != applied.y || 0.0f != applied.z || 0.0f != applied.yaw;

    CTransformHierarchySolver::LocalToModel( skeleton, local, m_model );
    for ( UInt32 leg=0; leg<2; ++leg )
    {
        if ( m_upper[ leg ] < 0 )
            continue;
        const Float32 x = m_scalarValues[ m_goalEntries[ leg ][ 0 ] ];
        const Float32 y = m_scalarValues[ m_goalEntries[ leg ][ 1 ] ];
        const Float32 z = m_scalarValues[ m_goalEntries[ leg ][ 2 ] ];
        if ( !IsNumber( x ) || !IsNumber( y ) || !IsNumber( z ) )
            continue;

        const UInt32 upper = (UInt32) m_upper[ leg ];
        const UInt32 lower = (UInt32) m_lower[ leg ];
        const UInt32 end = (UInt32) m_end[ leg ];
        TVector target = m_rootReference + retarget.ScaleRoleOffset( TVector( x, y, z ) );
        if ( moved )
            target = player.ApplyRootMotion( applied, target );

        const TVector a = m_model.GetTranslation( upper );
        const TVector b = m_model.GetTranslation( lower );
        const TVector c = m_model.GetTranslation( end );
        if ( weight < 1.0f )
            target = c + ( target - c ) * weight;

        CTwoBoneIkSolver::SResult result;
        if ( !CTwoBoneIkSolver::Solve( a, b, c, target, GUCEF_NULL, 0.0f, result ) )
            continue;

        // the foot keeps its model space rotation: the pose decides how it stands, the goal where
        const MATH::TFloat32Quaternion endModel = m_model.GetRotation( end );
        const MATH::TFloat32Quaternion upperModel = ( result.upperDelta * m_model.GetRotation( upper ) ).Normalized();
        const MATH::TFloat32Quaternion lowerModel = ( result.midDelta * m_model.GetRotation( lower ) ).Normalized();
        CProceduralSetup::SetModelRotation( skeleton, upper, upperModel, local, m_model );
        CProceduralSetup::SetModelRotation( skeleton, lower, lowerModel, local, m_model );
        CProceduralSetup::SetModelRotation( skeleton, end, endModel, local, m_model );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
