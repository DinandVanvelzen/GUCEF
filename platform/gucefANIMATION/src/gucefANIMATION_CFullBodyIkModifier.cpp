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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CFullBodyIkModifier.h"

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

const char* const CFullBodyIkModifier::TypeName = "fullBodyIK";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFullBodyIkModifier::SGoalInput::SGoalInput( void )
    : positionName()
    , rotationName()
    , strengthName()
    , enabledName()
    , position()
    , hasPosition( false )
    , positionParameter( CAnimationParameterBlock::InvalidIndex )
    , rotationParameter( CAnimationParameterBlock::InvalidIndex )
    , strengthParameter( CAnimationParameterBlock::InvalidIndex )
    , enabledParameter( CAnimationParameterBlock::InvalidIndex )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFullBodyIkModifier::CFullBodyIkModifier( void )
    : CIPoseModifier()
    , m_settings( CORE::CString( "settings" ), GUCEF_DATATYPE_OBJECT )
    , m_solver()
    , m_skeleton( GUCEF_NULL )
    , m_inputs()
    , m_goals()
    , m_savedRotations()
    , m_savedTranslations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFullBodyIkModifier::~CFullBodyIkModifier()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkModifier::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    if ( CProceduralSetup::ReadText( config, "rootBone" ).IsNULLOrEmpty() )
        return false;
    const CORE::CDataNode* goals = config.FindChild( "goals" );
    if ( GUCEF_NULL == goals || goals->ConstBegin() == goals->ConstEnd() )
        return false;

    TGoalInputVector inputs;
    CORE::CDataNode::const_iterator i = goals->ConstBegin();
    while ( i != goals->ConstEnd() )
    {
        SGoalInput input;
        input.positionName = CProceduralSetup::ReadText( *(*i), "positionParameter" );
        input.rotationName = CProceduralSetup::ReadText( *(*i), "rotationParameter" );
        input.strengthName = CProceduralSetup::ReadText( *(*i), "strengthParameter" );
        input.enabledName = CProceduralSetup::ReadText( *(*i), "enabledParameter" );
        input.hasPosition = CProceduralSetup::HasSetting( *(*i), "position" );
        if ( !CProceduralSetup::ReadVector3( *(*i), "position", TVector(), input.position ) )
            return false;
        inputs.push_back( input );
        ++i;
    }
    m_inputs.swap( inputs );
    m_settings = config;
    KeepConfig( config );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkModifier::BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_inputs.size(); ++i )
    {
        SGoalInput& input = m_inputs[ i ];
        if ( !CProceduralSetup::ResolveParameter( parameters, input.positionName, ANIMATIONPARAMETERTYPE_VECTOR3, input.positionParameter, problem ) ||
             !CProceduralSetup::ResolveParameter( parameters, input.rotationName, ANIMATIONPARAMETERTYPE_VECTOR3, input.rotationParameter, problem ) ||
             !CProceduralSetup::ResolveParameter( parameters, input.strengthName, ANIMATIONPARAMETERTYPE_FLOAT, input.strengthParameter, problem )   ||
             !CProceduralSetup::ResolveParameter( parameters, input.enabledName, ANIMATIONPARAMETERTYPE_BOOL, input.enabledParameter, problem )     )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkModifier::Bind( const CSkeletonDefinition& skeleton, const CRigMapping* /*mapping*/, CORE::CString& problem )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    if ( !m_solver.Bind( skeleton, m_settings, problem ) )
        return false;
    if ( m_inputs.size() != m_solver.GetGoalSlotCount() )
    {
        problem = "the goals of the settings are not the goal slots of the solver";
        return false;
    }
    m_goals.assign( m_inputs.size(), CFullBodyIkSolver::SGoal() );
    for ( UInt32 slot=0; slot<m_solver.GetGoalSlotCount(); ++slot )
    {
        m_solver.GetGoalDefaults( slot, m_goals[ slot ] );
        m_goals[ slot ].enabled = false;
    }
    UInt32 bodyCount = 0;
    m_solver.GetBodyBones( bodyCount );
    m_savedRotations.assign( bodyCount, TQuaternion() );
    m_savedTranslations.assign( bodyCount, TVector() );
    m_skeleton = &skeleton;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkModifier::Reset( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkModifier::Update( Float32 /*dt*/, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t i=0; i<m_goals.size() && i<m_inputs.size(); ++i )
    {
        const SGoalInput& input = m_inputs[ i ];
        CFullBodyIkSolver::SGoal& goal = m_goals[ i ];
        Float32 x = 0.0f, y = 0.0f, z = 0.0f;
        bool hasPosition = input.hasPosition;
        if ( input.hasPosition )
            goal.position = input.position;
        if ( CAnimationParameterBlock::InvalidIndex != input.positionParameter && parameters.GetVector( input.positionParameter, x, y, z ) )
        {
            goal.position = TVector( x, y, z );
            hasPosition = true;
        }
        if ( CAnimationParameterBlock::InvalidIndex != input.rotationParameter && parameters.GetVector( input.rotationParameter, x, y, z ) )
            goal.rotation = CFullBodyIkSolver::FromEulerDegrees( x, y, z );
        if ( CAnimationParameterBlock::InvalidIndex != input.strengthParameter )
            goal.strengthAlpha = parameters.GetFloat( input.strengthParameter );
        goal.enabled = hasPosition && goal.bone >= 0 &&
                       ( CAnimationParameterBlock::InvalidIndex == input.enabledParameter || parameters.GetBool( input.enabledParameter ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkModifier::Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_skeleton || !( weight > 0.0f ) || local.GetBoneCount() != m_skeleton->GetBoneCount() )
        return;
    if ( weight > 1.0f )
        weight = 1.0f;

    UInt32 bodyCount = 0;
    const UInt32* bodies = m_solver.GetBodyBones( bodyCount );
    if ( weight < 1.0f )
    {
        for ( UInt32 b=0; b<bodyCount; ++b )
        {
            m_savedRotations[ b ] = local.GetRotation( bodies[ b ] );
            m_savedTranslations[ b ] = local.GetTranslation( bodies[ b ] );
        }
    }

    m_solver.Solve( model, local, m_goals.empty() ? GUCEF_NULL : &m_goals[ 0 ], static_cast< UInt32 >( m_goals.size() ) );

    if ( weight < 1.0f )
    {
        for ( UInt32 b=0; b<bodyCount; ++b )
        {
            local.SetRotation( bodies[ b ], CProceduralSetup::Nlerp( m_savedRotations[ b ], local.GetRotation( bodies[ b ] ), weight ) );
            local.SetTranslation( bodies[ b ], m_savedTranslations[ b ] + ( local.GetTranslation( bodies[ b ] ) - m_savedTranslations[ b ] ) * weight );
        }
        UInt32 updatedCount = 0;
        const UInt32* updated = m_solver.GetUpdatedBones( updatedCount );
        CProceduralSetup::UpdateModel( *m_skeleton, updated, updatedCount, local, model );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkModifier::IsStateful( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const CFullBodyIkSolver&
CFullBodyIkModifier::GetSolver( void ) const
{
    return m_solver;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFullBodyIkModifier::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CFullBodyIkModifier";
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
