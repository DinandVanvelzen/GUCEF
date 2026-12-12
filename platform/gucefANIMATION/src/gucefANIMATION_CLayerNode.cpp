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

#ifndef GUCEF_ANIMATION_CBONEMASK_H
#include "gucefANIMATION_CBoneMask.h"
#define GUCEF_ANIMATION_CBONEMASK_H
#endif /* GUCEF_ANIMATION_CBONEMASK_H ? */

#ifndef GUCEF_ANIMATION_CBONEMASKBUILDER_H
#include "gucefANIMATION_CBoneMaskBuilder.h"
#define GUCEF_ANIMATION_CBONEMASKBUILDER_H
#endif /* GUCEF_ANIMATION_CBONEMASKBUILDER_H ? */

#ifndef GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#include "gucefANIMATION_CBoneMaskDefinition.h"
#define GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#endif /* GUCEF_ANIMATION_CBONEMASKDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CPOSESTACK_H
#include "gucefANIMATION_CPoseStack.h"
#define GUCEF_ANIMATION_CPOSESTACK_H
#endif /* GUCEF_ANIMATION_CPOSESTACK_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_ANIMATION_CMODIFIERNODE_H
#include "gucefANIMATION_CModifierNode.h"
#define GUCEF_ANIMATION_CMODIFIERNODE_H
#endif /* GUCEF_ANIMATION_CMODIFIERNODE_H ? */

#include "gucefANIMATION_CLayerNode.h"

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

const char* const CLayerNode::KindName = "layer";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static GUCEF_ANIMATION_REALTIME_CONTEXT Float32
ClampUnit( Float32 value )
{
    if ( !( value > 0.0f ) )
        return 0.0f;
    return value < 1.0f ? value : 1.0f;
}

/*-------------------------------------------------------------------------*/

/** The layer entries of the settings, as node definitions so the member readers apply */
static void
GetLayerEntries( const CAnimationGraphNodeDefinition& definition, GUCEF::vector< CAnimationGraphNodeDefinition >& entries )
{GUCEF_TRACE;

    const CORE::CDataNode* layers = definition.GetChild( "layers" );
    if ( GUCEF_NULL == layers )
        return;
    CORE::CDataNode::const_iterator i = layers->ConstBegin();
    while ( i != layers->ConstEnd() )
    {
        CAnimationGraphNodeDefinition entry;
        entry.settings = *(*i);
        entries.push_back( entry );
        ++i;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CLayerNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                const CAnimationParameterBlock& parameters      ,
                                CORE::CString::StringVector& inputs             ,
                                CORE::CString& problem                          )
{GUCEF_TRACE;

    if ( !ReadInputName( definition, "base", inputs, problem ) )
        return false;
    GUCEF::vector< CAnimationGraphNodeDefinition > entries;
    GetLayerEntries( definition, entries );
    for ( size_t l=0; l<entries.size(); ++l )
    {
        const CAnimationGraphNodeDefinition& entry = entries[ l ];
        const CORE::CString where = "layers[" + CORE::ToString( static_cast< UInt32 >( l ) ) + "]: ";
        if ( !ReadInputName( entry, "input", inputs, problem ) )
        {
            problem = where + problem;
            return false;
        }
        TAnimationLayerMode mode = ANIMATIONLAYERMODE_OVERRIDE;
        const CORE::CString modeName = entry.GetString( "mode" );
        if ( !modeName.IsNULLOrEmpty() && !FromString( modeName, mode ) )
        {
            problem = where + "mode: unknown mode \"" + modeName + "\" (override, additive)";
            return false;
        }
        Float32 weight = 0.0f;
        if ( !entry.GetFloat( "weight", 1.0f, weight ) )
        {
            problem = where + "weight: not a number";
            return false;
        }
        CAnimationParameterBlock::SReference reference;
        if ( !ReadNumberParameter( entry, "weightParam", parameters, false, reference, problem ) )
        {
            problem = where + problem;
            return false;
        }
        const CORE::CDataNode* maskObject = entry.GetChild( "mask" );
        if ( GUCEF_NULL != maskObject && GUCEF_DATATYPE_OBJECT == maskObject->GetNodeType() )
        {
            CBoneMaskDefinition mask;
            if ( !mask.DeserializeEntries( *maskObject ) )
            {
                problem = where + "mask: not a valid mask";
                return false;
            }
        }
    }
    if ( definition.HasMember( "post" ) && !ReadInputNames( definition, "post", 0, 0, inputs, problem ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CLayerNode::CLayerNode( void )
    : CIAnimationGraphNode()
    , m_base( GUCEF_NULL )
    , m_layers()
    , m_post()
    , m_stack()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLayerNode::~CLayerNode()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CLayerNode::Release( void )
{GUCEF_TRACE;

    for ( size_t l=0; l<m_layers.size(); ++l )
        GUCEF_DELETE m_layers[ l ].mask;
    m_layers.clear();
    m_post.clear();
    m_stack.SetLayerCount( 0 );
}

/*-------------------------------------------------------------------------*/

bool
CLayerNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                              const CAnimationParameterBlock& parameters      ,
                              CORE::CString::StringVector& inputs             ,
                              CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CLayerNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    Release();
    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, parameters, inputs, context.problem ) || definition.inputs.size() != inputs.size() )
        return false;
    m_base = context.instance->GetNode( definition.inputs[ 0 ] );
    if ( GUCEF_NULL == m_base )
    {
        context.problem = "base: the node is not instantiated";
        return false;
    }

    GUCEF::vector< CAnimationGraphNodeDefinition > entries;
    GetLayerEntries( definition, entries );
    m_stack.SetLayerCount( static_cast< UInt32 >( entries.size() ) );
    const CRigProfileRegistry& profiles = CAnimationGlobal::Instance()->GetRigProfileRegistry();
    for ( size_t l=0; l<entries.size(); ++l )
    {
        const CAnimationGraphNodeDefinition& entry = entries[ l ];
        const CORE::CString where = "layers[" + CORE::ToString( static_cast< UInt32 >( l ) ) + "]: ";
        SLayer layer;
        layer.input = context.instance->GetNode( definition.inputs[ l + 1 ] );
        layer.mask = GUCEF_NULL;
        layer.constantWeight = 1.0f;
        entry.GetFloat( "weight", 1.0f, layer.constantWeight );
        layer.constantWeight = ClampUnit( layer.constantWeight );
        ReadNumberParameter( entry, "weightParam", parameters, false, layer.weightParameter, context.problem );
        m_layers.push_back( layer );
        if ( GUCEF_NULL == layer.input )
        {
            context.problem = where + "input: the node is not instantiated";
            return false;
        }

        // the mask, by profile mask name or inline
        const CORE::CDataNode* maskObject = entry.GetChild( "mask" );
        const CORE::CString maskName = entry.GetString( "mask" );
        if ( GUCEF_NULL != maskObject && GUCEF_DATATYPE_OBJECT == maskObject->GetNodeType() )
        {
            CBoneMaskDefinition maskDefinition;
            maskDefinition.DeserializeEntries( *maskObject );
            m_layers.back().mask = GUCEF_NEW CBoneMask();
            if ( !CBoneMaskBuilder().Build( maskDefinition, *context.skeleton, *m_layers.back().mask, context.mapping.GetPointerAlways(), &profiles ) )
            {
                context.problem = where + "mask: none of its entries names a bone of the skeleton";
                return false;
            }
        }
        else
        if ( !maskName.IsNULLOrEmpty() )
        {
            if ( context.mapping.IsNULL() )
            {
                context.problem = where + "mask: the profile mask \"" + maskName + "\" needs the rig mapping of the skeleton";
                return false;
            }
            m_layers.back().mask = GUCEF_NEW CBoneMask();
            if ( !CBoneMaskBuilder().BuildProfileMask( maskName, *context.skeleton, *context.mapping, profiles, *m_layers.back().mask ) )
            {
                context.problem = where + "mask: the profile mask \"" + maskName + "\" does not resolve on the skeleton";
                return false;
            }
        }

        TAnimationLayerMode mode = ANIMATIONLAYERMODE_OVERRIDE;
        FromString( entry.GetString( "mode" ), mode );
        m_stack.SetLayer( static_cast< UInt32 >( l ), mode, layer.constantWeight, m_layers.back().mask );
    }

    // the post modifiers: modifier nodes without an input
    for ( size_t p=1+entries.size(); p<definition.inputs.size(); ++p )
    {
        const UInt32 index = definition.inputs[ p ];
        const CAnimationGraphNodeDefinition& post = context.graph->GetNode( index );
        CIAnimationGraphNode* node = context.instance->GetNode( index );
        if ( post.kind != CModifierNode::KindName || GUCEF_NULL == node || !post.inputs.empty() )
        {
            context.problem = "post: \"" + post.id + "\" is not a modifier node without an input";
            return false;
        }
        m_post.push_back( static_cast< CModifierNode* >( node ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLayerNode::Reset( void )
{GUCEF_TRACE;

    m_base->Reset();
    for ( size_t l=0; l<m_layers.size(); ++l )
        m_layers[ l ].input->Reset();
    for ( size_t p=0; p<m_post.size(); ++p )
        m_post[ p ]->Reset();
}

/*-------------------------------------------------------------------------*/

void
CLayerNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_base->UpdateNode( context, weight );
    const UInt32 count = static_cast< UInt32 >( m_layers.size() );
    for ( UInt32 l=0; l<count; ++l )
    {
        const SLayer& layer = m_layers[ l ];
        const Float32 layerWeight = layer.weightParameter.IsValid() ? ClampUnit( context.parameters->GetValue( layer.weightParameter ) ) : layer.constantWeight;
        m_stack.SetLayerWeight( l, layerWeight );
        if ( layerWeight > 0.0f )
            layer.input->UpdateNode( context, weight * layerWeight );
    }
    const UInt32 postCount = static_cast< UInt32 >( m_post.size() );
    for ( UInt32 p=0; p<postCount; ++p )
        m_post[ p ]->UpdateNode( context, weight );
}

/*-------------------------------------------------------------------------*/

bool
CLayerNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_base->Evaluate( context, out ) )
        return false;
    m_stack.SetRotationBlendMode( context.rotationMode );
    const UInt32 count = static_cast< UInt32 >( m_layers.size() );
    for ( UInt32 l=0; l<count; ++l )
    {
        if ( !( m_stack.GetLayer( l ).weight > 0.0f ) )
            continue;
        CPose* layerPose = context.poses->Push();
        if ( GUCEF_NULL == layerPose )
            return false;
        const bool ok = m_layers[ l ].input->Evaluate( context, *layerPose ) && m_stack.ApplyLayer( l, *layerPose, out );
        context.poses->Pop();
        if ( !ok )
            return false;
    }
    const UInt32 postCount = static_cast< UInt32 >( m_post.size() );
    for ( UInt32 p=0; p<postCount; ++p )
    {
        if ( !m_post[ p ]->ApplyTo( out ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CLayerNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    UInt32 depth = m_base->GetPoseStackDepth();
    for ( size_t l=0; l<m_layers.size(); ++l )
    {
        const UInt32 layer = m_layers[ l ].input->GetPoseStackDepth() + 1;
        depth = layer > depth ? layer : depth;
    }
    return depth;
}

/*-------------------------------------------------------------------------*/

Float32
CLayerNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_base->GetNormalizedTime();
}

/*-------------------------------------------------------------------------*/

Float32
CLayerNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_base->GetDuration();
}

/*-------------------------------------------------------------------------*/

void
CLayerNode::SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_base->SetNormalizedTime( time );
}

/*-------------------------------------------------------------------------*/

const CAnimationLayerStack&
CLayerNode::GetLayerStack( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_stack;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
