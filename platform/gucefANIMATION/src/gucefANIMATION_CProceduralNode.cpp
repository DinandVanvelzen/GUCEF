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

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#include "gucefANIMATION_CRootMotionAccumulator.h"
#define GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H ? */

#include "gucefANIMATION_CProceduralNode.h"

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

const char* const CProceduralNode::KindName = "procedural";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Makes the generator of a definition */
static CProceduralClipGeneratorRegistry::TProductPtr
MakeGenerator( const CAnimationGraphNodeDefinition& definition, CORE::CString& problem )
{
    const CORE::CString type = definition.GetString( "generator" );
    if ( type.IsNULLOrEmpty() )
    {
        problem = "generator: a generator type is required";
        return CProceduralClipGeneratorRegistry::TProductPtr();
    }
    const CORE::CDataNode* settings = definition.GetChild( "settings" );
    const CORE::CDataNode none;
    CORE::CString reason;
    CProceduralClipGeneratorRegistry::TProductPtr generator =
        CAnimationGlobal::Instance()->GetProceduralClipGeneratorRegistry().CreateConfigured( type, GUCEF_NULL != settings ? *settings : none, reason );
    if ( generator.IsNULL() )
        problem = "settings: " + reason;
    else
    if ( !generator->SupportsEvaluateAt() )
    {
        problem = "generator: \"" + type + "\" cannot be evaluated at a time";
        return CProceduralClipGeneratorRegistry::TProductPtr();
    }
    return generator;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CProceduralNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                     const CAnimationParameterBlock& parameters      ,
                                     CORE::CString::StringVector& /*inputs*/         ,
                                     CORE::CString& problem                          )
{GUCEF_TRACE;

    Float32 speed = 1.0f;
    if ( !definition.GetFloat( "speed", 1.0f, speed ) )
    {
        problem = "speed: not a number";
        return false;
    }
    CAnimationParameterBlock::SReference reference;
    if ( !ReadNumberParameter( definition, "speedParam", parameters, false, reference, problem ) )
        return false;
    return !MakeGenerator( definition, problem ).IsNULL();
}

/*-------------------------------------------------------------------------*/

CProceduralNode::CProceduralNode( void )
    : CIAnimationGraphNode()
    , m_generator()
    , m_generatorObject( GUCEF_NULL )
    , m_speedParameter()
    , m_speed( 1.0f )
    , m_rootMotion( true )
    , m_time( 0.0 )
    , m_duration( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProceduralNode::~CProceduralNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CProceduralNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CProceduralNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    m_generatorObject = GUCEF_NULL;
    m_generator = MakeGenerator( definition, context.problem );
    if ( m_generator.IsNULL() )
        return false;
    TRigProfilePtr profile;
    if ( !context.graph->GetProfileId().IsNULLOrEmpty() )
        CAnimationGlobal::Instance()->GetRigProfileRegistry().TryGetProfile( context.graph->GetProfileId(), profile );
    CORE::CString reason;
    if ( !m_generator->Bind( *context.skeleton, profile.GetPointerAlways(), context.mapping.GetPointerAlways(), reason ) )
    {
        context.problem = "settings: " + reason;
        m_generator = CProceduralClipGeneratorRegistry::TProductPtr();
        return false;
    }
    definition.GetFloat( "speed", 1.0f, m_speed );
    ReadNumberParameter( definition, "speedParam", parameters, false, m_speedParameter, context.problem );
    m_rootMotion = definition.GetBool( "rootMotion", true );
    m_generatorObject = m_generator.GetPointerAlways();
    m_duration = m_generatorObject->GetDuration();
    m_time = 0.0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProceduralNode::Reset( void )
{GUCEF_TRACE;

    m_time = 0.0;
}

/*-------------------------------------------------------------------------*/

void
CProceduralNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float32 speed = m_speed;
    if ( m_speedParameter.IsValid() )
        speed *= context.parameters->GetValue( m_speedParameter );
    const Float64 from = m_time;
    m_time += static_cast< Float64 >( context.dt ) * static_cast< Float64 >( speed );
    if ( m_rootMotion && GUCEF_NULL != context.rootMotion && ROOTMOTIONMODE_EXTRACT == context.instance->GetRootMotionMode() )
        context.rootMotion->Add( m_generatorObject->GetRootMotion( from, m_time ), weight );
}

/*-------------------------------------------------------------------------*/

bool
CProceduralNode::Evaluate( SEvaluateContext& /*context*/, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_generatorObject )
        return false;
    m_generatorObject->EvaluateAt( m_time, out );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CProceduralNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

Float32
CProceduralNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !( m_duration > 0.0 ) )
        return 0.0f;
    const Float64 cycles = m_time / m_duration;
    return static_cast< Float32 >( cycles - floor( cycles ) );
}

/*-------------------------------------------------------------------------*/

Float32
CProceduralNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< Float32 >( m_duration );
}

/*-------------------------------------------------------------------------*/

bool
CProceduralNode::IsHistoryDependent( void ) const
{GUCEF_TRACE;

    return m_speedParameter.IsValid();
}

/*-------------------------------------------------------------------------*/

Float64
CProceduralNode::GetTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_time;
}

/*-------------------------------------------------------------------------*/

CIProceduralClipGenerator*
CProceduralNode::GetGenerator( void ) const
{GUCEF_TRACE;

    return m_generatorObject;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
