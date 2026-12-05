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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CTWOBONEIKSOLVER_H
#include "gucefANIMATION_CTwoBoneIkSolver.h"
#define GUCEF_ANIMATION_CTWOBONEIKSOLVER_H
#endif /* GUCEF_ANIMATION_CTWOBONEIKSOLVER_H ? */

#include "gucefANIMATION_CQuadrupedGaitGenerator.h"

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

const char* const CQuadrupedGaitGenerator::TypeName = "quadrupedGait";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;
static const Float32 Pi = 3.14159265358979f;

/** The gait table: phase offsets of left front, right front, left hind, right hind, and the duty factor */
struct SGaitRow
{
    const char* name;
    Float32 phases[ 4 ];
    Float32 duty;
};

static const SGaitRow GaitTable[] =
{
    { "walk",   { 0.25f, 0.75f, 0.0f, 0.5f }, 0.65f },     /* lateral sequence: LH, LF, RH, RF */
    { "trot",   { 0.0f, 0.5f, 0.5f, 0.0f }, 0.5f },        /* diagonal pairs */
    { "pace",   { 0.0f, 0.5f, 0.0f, 0.5f }, 0.5f },        /* lateral pairs */
    { "canter", { 0.6f, 0.3f, 0.3f, 0.0f }, 0.45f },       /* three beats: RH, then LH with RF, then LF */
    { "gallop", { 0.5f, 0.6f, 0.0f, 0.1f }, 0.35f }        /* transverse: LH, RH, LF, RF */
};

static const char* const LegRoles[ 4 ] = { "LeftFront", "RightFront", "LeftHind", "RightHind" };
static const char* const LegParts[ 3 ] = { "UpperLeg", "LowerLeg", "Foot" };

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CQuadrupedGaitGenerator::GetGait( const CORE::CString& name, Float32* phases, Float32& duty )
{GUCEF_TRACE;

    for ( size_t g=0; g<sizeof( GaitTable ) / sizeof( GaitTable[ 0 ] ); ++g )
    {
        if ( name == GaitTable[ g ].name )
        {
            for ( UInt32 l=0; l<4; ++l )
                phases[ l ] = GaitTable[ g ].phases[ l ];
            duty = GaitTable[ g ].duty;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CQuadrupedGaitGenerator::CQuadrupedGaitGenerator( void )
    : CIProceduralClipGenerator()
    , m_skeleton( GUCEF_NULL )
    , m_gait( "walk" )
    , m_duty( 0.65f )
    , m_frequency( 1.2f )
    , m_speed( 1.0f )
    , m_speedGiven( false )
    , m_liftHeightGiven( false )
    , m_bobGiven( false )
    , m_liftHeight( 0.06f )
    , m_bob( 0.015f )
    , m_pitch( 2.0f * DegreesToRadians )
    , m_headCounter( 0.5f )
    , m_rootMotion( true )
    , m_legNames()
    , m_bodyName( "Hips" )
    , m_headName( "Head" )
    , m_body( -1 )
    , m_head( -1 )
    , m_bodyAxis()
    , m_bodyUp()
    , m_headAxis()
    , m_bindModel()
    , m_model()
{GUCEF_TRACE;

    GetGait( m_gait, m_phases, m_duty );
    for ( UInt32 l=0; l<4; ++l )
    {
        m_legs[ l ].upper = m_legs[ l ].lower = m_legs[ l ].end = 0;
        m_legs[ l ].foot = TVector();
    }
}

/*-------------------------------------------------------------------------*/

CQuadrupedGaitGenerator::~CQuadrupedGaitGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CQuadrupedGaitGenerator::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CString gait = CProceduralSetup::ReadText( config, "gait" );
    m_gait = gait.IsNULLOrEmpty() ? CORE::CString( "walk" ) : gait;
    if ( !GetGait( m_gait, m_phases, m_duty ) )
        return false;
    GUCEF::vector< Float32 > phases;
    Float32 pitch = 2.0f;
    if ( !CProceduralSetup::ReadNumberList( config, "phases", phases ) ||
         !CProceduralSetup::ReadNumber( config, "duty", m_duty, m_duty ) ||
         !CProceduralSetup::ReadNumber( config, "frequency", 1.2f, m_frequency ) ||
         !CProceduralSetup::ReadNumber( config, "speed", 1.0f, m_speed ) ||
         !CProceduralSetup::ReadNumber( config, "liftHeight", 0.06f, m_liftHeight ) ||
         !CProceduralSetup::ReadNumber( config, "bob", 0.015f, m_bob ) ||
         !CProceduralSetup::ReadNumber( config, "pitch", 2.0f, pitch ) ||
         !CProceduralSetup::ReadNumber( config, "headCounter", 0.5f, m_headCounter ) )
        return false;
    if ( !phases.empty() )
    {
        if ( 4 != phases.size() )
            return false;
        for ( UInt32 l=0; l<4; ++l )
            m_phases[ l ] = phases[ l ];
    }
    if ( !( m_frequency > 0.0f ) || !( m_duty > 0.0f ) || !( m_duty < 1.0f ) || m_speed < 0.0f || m_liftHeight < 0.0f )
        return false;
    m_pitch = pitch * DegreesToRadians;
    m_speedGiven = CProceduralSetup::HasSetting( config, "speed" );
    m_liftHeightGiven = CProceduralSetup::HasSetting( config, "liftHeight" );
    m_bobGiven = CProceduralSetup::HasSetting( config, "bob" );
    m_rootMotion = CProceduralSetup::ReadBool( config, "rootMotion", true );
    CProceduralSetup::ReadTextList( config, "legBones", m_legNames );
    if ( !m_legNames.empty() && 12 != m_legNames.size() )
        return false;
    const CORE::CString body = CProceduralSetup::ReadText( config, "body" );
    const CORE::CString head = CProceduralSetup::ReadText( config, "head" );
    m_bodyName = body.IsNULLOrEmpty() ? CORE::CString( "Hips" ) : body;
    m_headName = head.IsNULLOrEmpty() ? CORE::CString( "Head" ) : head;
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CQuadrupedGaitGenerator::Bind( const CSkeletonDefinition& skeleton ,
                               const CRigProfile* /*profile*/      ,
                               const CRigMapping* mapping          ,
                               CORE::CString& problem              )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    ForgetBoundSettings();
    if ( !CProceduralSetup::GetBindModelPose( skeleton, m_bindModel ) )
        return false;
    m_model.Reserve( skeleton.GetBoneCount() );

    for ( UInt32 l=0; l<4; ++l )
    {
        Int32 bones[ 3 ];
        for ( UInt32 p=0; p<3; ++p )
        {
            const CORE::CString name = m_legNames.empty() ? CORE::CString( "quadruped." ) + LegRoles[ l ] + LegParts[ p ] : m_legNames[ l * 3 + p ];
            bones[ p ] = CProceduralSetup::ResolveBone( name, skeleton, mapping );
            if ( bones[ p ] < 0 )
            {
                problem = "the leg bone \"" + name + "\" does not resolve";
                return false;
            }
        }
        if ( skeleton.GetBone( (UInt32) bones[ 1 ] ).parent != bones[ 0 ] || skeleton.GetBone( (UInt32) bones[ 2 ] ).parent != bones[ 1 ] )
        {
            problem = CORE::CString( "the bones of the leg " ) + LegRoles[ l ] + " are not a parent chain";
            return false;
        }
        m_legs[ l ].upper = (UInt32) bones[ 0 ];
        m_legs[ l ].lower = (UInt32) bones[ 1 ];
        m_legs[ l ].end = (UInt32) bones[ 2 ];
        m_legs[ l ].foot = m_bindModel.GetTranslation( (UInt32) bones[ 2 ] );
    }

    // sizes left out follow the leg length, so the gait fits the model whatever its units
    Float32 legLength = 0.0f;
    for ( UInt32 l=0; l<4; ++l )
    {
        legLength += ( m_bindModel.GetTranslation( m_legs[ l ].lower ) - m_bindModel.GetTranslation( m_legs[ l ].upper ) ).GetLength() +
                     ( m_bindModel.GetTranslation( m_legs[ l ].end ) - m_bindModel.GetTranslation( m_legs[ l ].lower ) ).GetLength();
    }
    legLength *= 0.25f;
    if ( legLength > 0.0f )
    {
        if ( !m_speedGiven )
        {
            m_speed = m_frequency * legLength;
            KeepBoundSetting( "speed", m_speed );
        }
        if ( !m_liftHeightGiven )
        {
            m_liftHeight = 0.08f * legLength;
            KeepBoundSetting( "liftHeight", m_liftHeight );
        }
        if ( !m_bobGiven )
        {
            m_bob = 0.02f * legLength;
            KeepBoundSetting( "bob", m_bob );
        }
    }

    m_body = CProceduralSetup::ResolveBone( m_bodyName, skeleton, mapping );
    if ( m_body < 0 )
    {
        problem = "the body \"" + m_bodyName + "\" does not resolve";
        return false;
    }
    const TVector left( 1.0f, 0.0f, 0.0f );
    const TVector up( 0.0f, 1.0f, 0.0f );
    m_bodyAxis = m_bindModel.GetRotation( (UInt32) m_body ).Conjugate().Rotate( left ).Normalized();
    const Int32 bodyParent = skeleton.GetBone( (UInt32) m_body ).parent;
    m_bodyUp = bodyParent >= 0 ? m_bindModel.GetRotation( (UInt32) bodyParent ).Conjugate().Rotate( up ) : up;
    m_head = CProceduralSetup::ResolveBone( m_headName, skeleton, mapping );
    if ( m_head >= 0 )
        m_headAxis = m_bindModel.GetRotation( (UInt32) m_head ).Conjugate().Rotate( left ).Normalized();
    m_skeleton = &skeleton;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CQuadrupedGaitGenerator::SupportsEvaluateAt( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CQuadrupedGaitGenerator::EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || out.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    m_skeleton->GetBindPose( out );

    // where each foot is in its cycle
    const Float32 stride = m_speed / m_frequency;
    const Float64 cycles = static_cast< Float64 >( m_frequency ) * t;
    Float32 lift[ 4 ];
    TVector offsets[ 4 ];
    for ( UInt32 l=0; l<4; ++l )
    {
        Float64 phase = cycles + static_cast< Float64 >( m_phases[ l ] );
        phase -= floor( phase );
        const Float32 p = static_cast< Float32 >( phase );
        if ( p < m_duty )
        {
            const Float32 u = p / m_duty;
            lift[ l ] = 0.0f;
            offsets[ l ] = TVector( 0.0f, 0.0f, stride * ( 0.5f - u ) );
        }
        else
        {
            const Float32 u = ( p - m_duty ) / ( 1.0f - m_duty );
            const Float32 smooth = u * u * ( 3.0f - 2.0f * u );
            lift[ l ] = sinf( Pi * u );
            offsets[ l ] = TVector( 0.0f, m_liftHeight * lift[ l ], stride * ( smooth - 0.5f ) );
        }
    }

    // the body bobs and pitches with the lifted legs, the head turns back
    const Float32 bob = -m_bob * 0.5f * ( lift[ 0 ] + lift[ 1 ] + lift[ 2 ] + lift[ 3 ] );
    const Float32 pitch = -m_pitch * 0.5f * ( ( lift[ 0 ] + lift[ 1 ] ) - ( lift[ 2 ] + lift[ 3 ] ) );
    const UInt32 body = (UInt32) m_body;
    out.SetTranslation( body, out.GetTranslation( body ) + m_bodyUp * bob );
    out.SetRotation( body, ( out.GetRotation( body ) * CProceduralSetup::AxisAngle( m_bodyAxis, pitch ) ).Normalized() );
    out.SetFlags( body, CPose::POSEFLAG_WRITTEN );
    if ( m_head >= 0 )
    {
        const UInt32 head = (UInt32) m_head;
        out.SetRotation( head, ( out.GetRotation( head ) * CProceduralSetup::AxisAngle( m_headAxis, -m_headCounter * pitch ) ).Normalized() );
        out.SetFlags( head, CPose::POSEFLAG_WRITTEN );
    }

    // the legs onto their feet
    if ( !CTransformHierarchySolver::LocalToModel( *m_skeleton, out, m_model ) )
        return;
    for ( UInt32 l=0; l<4; ++l )
    {
        const SLeg& leg = m_legs[ l ];
        const TVector target = leg.foot + offsets[ l ];
        CTwoBoneIkSolver::SResult result;
        if ( !CTwoBoneIkSolver::Solve( m_model.GetTranslation( leg.upper ), m_model.GetTranslation( leg.lower ), m_model.GetTranslation( leg.end ),
                                       target, GUCEF_NULL, 0.0f, result ) )
            continue;
        const TQuaternion footRotation = m_bindModel.GetRotation( leg.end );
        CProceduralSetup::SetModelRotation( *m_skeleton, leg.upper, ( result.upperDelta * m_model.GetRotation( leg.upper ) ).Normalized(), out, m_model );
        CProceduralSetup::SetModelRotation( *m_skeleton, leg.lower, ( result.midDelta * m_model.GetRotation( leg.lower ) ).Normalized(), out, m_model );
        CProceduralSetup::SetModelRotation( *m_skeleton, leg.end, footRotation, out, m_model );
        out.SetFlags( leg.upper, CPose::POSEFLAG_WRITTEN );
        out.SetFlags( leg.lower, CPose::POSEFLAG_WRITTEN );
        out.SetFlags( leg.end, CPose::POSEFLAG_WRITTEN );
    }
}

/*-------------------------------------------------------------------------*/

Float64
CQuadrupedGaitGenerator::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 1.0 / static_cast< Float64 >( m_frequency );
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CQuadrupedGaitGenerator::GetRootMotion( Float64 from, Float64 to ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    SRootMotionSample motion;
    if ( m_rootMotion )
        motion.z = static_cast< Float32 >( static_cast< Float64 >( m_speed ) * ( to - from ) );
    return motion;
}

/*-------------------------------------------------------------------------*/

Float32
CQuadrupedGaitGenerator::GetPhaseOffset( UInt32 leg ) const
{GUCEF_TRACE;

    return leg < 4 ? m_phases[ leg ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CQuadrupedGaitGenerator::GetDutyFactor( void ) const
{GUCEF_TRACE;

    return m_duty;
}

/*-------------------------------------------------------------------------*/

Float32
CQuadrupedGaitGenerator::GetSpeed( void ) const
{GUCEF_TRACE;

    return m_speed;
}

/*-------------------------------------------------------------------------*/

Float32
CQuadrupedGaitGenerator::GetLiftHeight( void ) const
{GUCEF_TRACE;

    return m_liftHeight;
}

/*-------------------------------------------------------------------------*/

Float32
CQuadrupedGaitGenerator::GetBob( void ) const
{GUCEF_TRACE;

    return m_bob;
}

/*-------------------------------------------------------------------------*/

Int32
CQuadrupedGaitGenerator::GetFootBone( UInt32 leg ) const
{GUCEF_TRACE;

    return ( leg < 4 && GUCEF_NULL != m_skeleton ) ? (Int32) m_legs[ leg ].end : -1;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CQuadrupedGaitGenerator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CQuadrupedGaitGenerator";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
