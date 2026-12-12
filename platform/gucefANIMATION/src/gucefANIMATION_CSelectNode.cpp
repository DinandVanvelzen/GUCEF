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

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CPOSEBLENDER_H
#include "gucefANIMATION_CPoseBlender.h"
#define GUCEF_ANIMATION_CPOSEBLENDER_H
#endif /* GUCEF_ANIMATION_CPOSEBLENDER_H ? */

#ifndef GUCEF_ANIMATION_CPOSESTACK_H
#include "gucefANIMATION_CPoseStack.h"
#define GUCEF_ANIMATION_CPOSESTACK_H
#endif /* GUCEF_ANIMATION_CPOSESTACK_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_MATH_EASINGFUNCTIONS_H
#include "gucefMATH_EasingFunctions.h"
#define GUCEF_MATH_EASINGFUNCTIONS_H
#endif /* GUCEF_MATH_EASINGFUNCTIONS_H ? */

#include "gucefANIMATION_CSelectNode.h"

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

const char* const CSelectNode::KindName = "select";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CSelectNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                 const CAnimationParameterBlock& parameters      ,
                                 CORE::CString::StringVector& inputs             ,
                                 CORE::CString& problem                          )
{GUCEF_TRACE;

    if ( !ReadInputNames( definition, "inputs", 1, 0, inputs, problem ) )
        return false;
    CAnimationParameterBlock::SReference reference;
    if ( !ReadNumberParameter( definition, "parameter", parameters, true, reference, problem ) )
        return false;
    const TAnimationParameterType type = parameters.GetType( reference.index );
    if ( ANIMATIONPARAMETERTYPE_INT != type && ANIMATIONPARAMETERTYPE_BOOL != type )
    {
        problem = "parameter: \"" + definition.GetString( "parameter" ) + "\" is not an int or bool parameter";
        return false;
    }
    Float32 duration = 0.0f;
    if ( !definition.GetFloat( "duration", 0.0f, duration ) || duration < 0.0f )
    {
        problem = "duration: not a number of seconds";
        return false;
    }
    const CORE::CString curve = definition.GetString( "curve" );
    MATH::TEasingFunction easing = MATH::EASING_LINEAR;
    if ( !curve.IsNULLOrEmpty() && !EasingFromString( curve, easing ) )
    {
        problem = "curve: unknown easing \"" + curve + "\"";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CSelectNode::CSelectNode( void )
    : CIAnimationGraphNode()
    , m_inputs()
    , m_parameter()
    , m_duration( 0.0f )
    , m_curve( MATH::EASING_LINEAR )
    , m_restart( true )
    , m_current( 0 )
    , m_previous( -1 )
    , m_elapsed( 0.0f )
    , m_blend( 1.0f )
    , m_started( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSelectNode::~CSelectNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSelectNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                               const CAnimationParameterBlock& parameters      ,
                               CORE::CString::StringVector& inputs             ,
                               CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CSelectNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, parameters, inputs, context.problem ) || definition.inputs.size() != inputs.size() )
        return false;
    m_inputs.clear();
    for ( size_t i=0; i<definition.inputs.size(); ++i )
    {
        CIAnimationGraphNode* input = context.instance->GetNode( definition.inputs[ i ] );
        if ( GUCEF_NULL == input )
        {
            context.problem = "inputs: an input node is not instantiated";
            return false;
        }
        m_inputs.push_back( input );
    }
    ReadNumberParameter( definition, "parameter", parameters, true, m_parameter, context.problem );
    definition.GetFloat( "duration", 0.0f, m_duration );
    m_curve = MATH::EASING_LINEAR;
    EasingFromString( definition.GetString( "curve" ), m_curve );
    m_restart = definition.GetBool( "restart", true );
    m_current = Choose( parameters );
    m_previous = -1;
    m_elapsed = 0.0f;
    m_blend = 1.0f;
    m_started = true;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSelectNode::Choose( const CAnimationParameterBlock& parameters ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 value = parameters.GetValue( m_parameter );
    const UInt32 last = static_cast< UInt32 >( m_inputs.size() ) - 1;
    if ( !( value > 0.0f ) )
        return 0;
    const Float32 rounded = floorf( value + 0.5f );
    return rounded >= static_cast< Float32 >( last ) ? last : static_cast< UInt32 >( rounded );
}

/*-------------------------------------------------------------------------*/

void
CSelectNode::Reset( void )
{GUCEF_TRACE;

    m_previous = -1;
    m_elapsed = 0.0f;
    m_blend = 1.0f;
    for ( size_t i=0; i<m_inputs.size(); ++i )
        m_inputs[ i ]->Reset();
}

/*-------------------------------------------------------------------------*/

void
CSelectNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 chosen = Choose( *context.parameters );
    if ( chosen != m_current )
    {
        if ( m_duration > 0.0f )
        {
            m_previous = static_cast< Int32 >( m_current );
            m_elapsed = 0.0f;
        }
        else
            m_previous = -1;
        m_current = chosen;
        if ( m_restart )
            m_inputs[ m_current ]->Reset();
    }

    m_blend = 1.0f;
    if ( m_previous >= 0 )
    {
        m_elapsed += context.dt > 0.0f ? context.dt : 0.0f;
        const Float32 t = m_elapsed / m_duration;
        if ( t >= 1.0f )
            m_previous = -1;
        else
            m_blend = MATH::Ease( m_curve, t );
    }

    if ( m_previous >= 0 && m_blend < 1.0f )
        m_inputs[ static_cast< UInt32 >( m_previous ) ]->UpdateNode( context, weight * ( 1.0f - m_blend ) );
    if ( m_blend > 0.0f )
        m_inputs[ m_current ]->UpdateNode( context, weight * m_blend );
}

/*-------------------------------------------------------------------------*/

bool
CSelectNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_previous < 0 || !( m_blend < 1.0f ) )
        return m_inputs[ m_current ]->Evaluate( context, out );
    if ( !m_inputs[ static_cast< UInt32 >( m_previous ) ]->Evaluate( context, out ) )
        return false;
    if ( !( m_blend > 0.0f ) )
        return true;
    CPose* incoming = context.poses->Push();
    if ( GUCEF_NULL == incoming )
        return false;
    const bool ok = m_inputs[ m_current ]->Evaluate( context, *incoming ) &&
                    CPoseBlender::Blend( out, *incoming, m_blend, out, context.rotationMode );
    context.poses->Pop();
    return ok;
}

/*-------------------------------------------------------------------------*/

UInt32
CSelectNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    UInt32 depth = 0;
    for ( size_t i=0; i<m_inputs.size(); ++i )
    {
        const UInt32 input = m_inputs[ i ]->GetPoseStackDepth() + 1;
        depth = input > depth ? input : depth;
    }
    return depth;
}

/*-------------------------------------------------------------------------*/

Float32
CSelectNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_inputs.empty() ? 0.0f : m_inputs[ m_current ]->GetNormalizedTime();
}

/*-------------------------------------------------------------------------*/

Float32
CSelectNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_inputs.empty() ? 0.0f : m_inputs[ m_current ]->GetDuration();
}

/*-------------------------------------------------------------------------*/

void
CSelectNode::SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t i=0; i<m_inputs.size(); ++i )
        m_inputs[ i ]->SetNormalizedTime( time );
}

/*-------------------------------------------------------------------------*/

UInt32
CSelectNode::GetCurrentInput( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_current;
}

/*-------------------------------------------------------------------------*/

Int32
CSelectNode::GetPreviousInput( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_previous;
}

/*-------------------------------------------------------------------------*/

Float32
CSelectNode::GetBlend( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_blend;
}

/*-------------------------------------------------------------------------*/

bool
CSelectNode::IsHistoryDependent( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
