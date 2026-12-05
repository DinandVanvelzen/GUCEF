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

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CBlendSpaceNode.h"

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

const char* const CBlendSpaceNode::KindName1D = "blendSpace1D";
const char* const CBlendSpaceNode::KindName2D = "blendSpace2D";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::ReadSamples( const CAnimationGraphNodeDefinition& definition ,
                              bool twoDimensions                              ,
                              CORE::CString::StringVector& clips              ,
                              TFloat32Vector& coordinates                     ,
                              CORE::CString& problem                          )
{GUCEF_TRACE;

    const CORE::CDataNode* samples = definition.GetChild( "samples" );
    UInt32 index = 0;
    if ( GUCEF_NULL != samples )
    {
        CORE::CDataNode::const_iterator i = samples->ConstBegin();
        while ( i != samples->ConstEnd() )
        {
            const CORE::CDataNode& sample = *(*i);
            const CORE::CString where = "samples[" + CORE::ToString( index ) + "]";
            const CORE::CString clip = ReadStringMember( sample, "clip" );
            if ( clip.IsNULLOrEmpty() )
            {
                problem = where + ": a clip path is required";
                return false;
            }
            Float32 at[ 2 ] = { 0.0f, 0.0f };
            if ( twoDimensions )
            {
                const CORE::CDataNode* atNode = sample.FindChild( "at" );
                if ( GUCEF_NULL == atNode || !ReadFloat32Array( *atNode, at, 2 ) )
                {
                    problem = where + ": \"at\" must be an array of two numbers";
                    return false;
                }
            }
            else
            {
                const CORE::CVariant& value = sample.GetAttributeValueOrChildValueByName( "at" );
                const Float64 number = value.IsNULLOrEmpty() ? 1.0e300 : value.AsFloat64( 1.0e300, true );
                if ( !( fabs( number ) <= 3.0e38 ) )
                {
                    problem = where + ": \"at\" must be a number";
                    return false;
                }
                at[ 0 ] = static_cast< Float32 >( number );
            }
            clips.push_back( clip );
            coordinates.push_back( at[ 0 ] );
            if ( twoDimensions )
                coordinates.push_back( at[ 1 ] );
            ++index;
            ++i;
        }
    }
    if ( 0 == index )
    {
        problem = "samples: at least one sample is required";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                     const CAnimationParameterBlock& parameters      ,
                                     CORE::CString::StringVector& /*inputs*/         ,
                                     CORE::CString& problem                          )
{GUCEF_TRACE;

    const bool twoDimensions = definition.kind == KindName2D;
    CORE::CString::StringVector clips;
    TFloat32Vector coordinates;
    if ( !ReadSamples( definition, twoDimensions, clips, coordinates, problem ) )
        return false;
    SPlaybackSettings settings;
    if ( !ReadPlaybackSettings( definition, parameters, settings, problem ) )
        return false;
    CAnimationParameterBlock::SReference reference;
    if ( twoDimensions )
    {
        if ( !ReadNumberParameter( definition, "parameterX", parameters, true, reference, problem ) ||
             !ReadNumberParameter( definition, "parameterY", parameters, true, reference, problem ) )
            return false;
        TBlendSpace2DMode mode = BLENDSPACE2DMODE_TRIANGULATED;
        const CORE::CString modeName = definition.GetString( "mode" );
        if ( !modeName.IsNULLOrEmpty() && !FromString( modeName, mode ) )
        {
            problem = "mode: unknown mode \"" + modeName + "\" (triangulated, directional)";
            return false;
        }
        CBlendSpace2D space;
        if ( !space.Build( &coordinates[ 0 ], static_cast< UInt32 >( clips.size() ), mode ) )
        {
            problem = "samples: the positions cannot be triangulated";
            return false;
        }
        return true;
    }
    return ReadNumberParameter( definition, "parameter", parameters, true, reference, problem );
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::CollectClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths )
{GUCEF_TRACE;

    CORE::CString::StringVector clips;
    TFloat32Vector coordinates;
    CORE::CString problem;
    ReadSamples( definition, definition.kind == KindName2D, clips, coordinates, problem );
    for ( size_t i=0; i<clips.size(); ++i )
        paths.insert( clips[ i ] );
}

/*-------------------------------------------------------------------------*/

CBlendSpaceNode::CBlendSpaceNode( void )
    : CIAnimationGraphNode()
    , m_sources()
    , m_space1D()
    , m_space2D()
    , m_twoDimensions( false )
    , m_x()
    , m_y()
    , m_settings()
    , m_weights()
    , m_activeWeights()
    , m_activePoses()
    , m_group()
    , m_syncGroup( -1 )
    , m_maximumActive( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendSpaceNode::~CBlendSpaceNode()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::Release( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        GUCEF_DELETE m_sources[ i ];
    m_sources.clear();
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::GetClipPaths( const CAnimationGraphNodeDefinition& definition, CORE::CString::StringSet& paths ) const
{GUCEF_TRACE;

    CollectClipPaths( definition, paths );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context )
{GUCEF_TRACE;

    Release();
    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, parameters, inputs, context.problem ) ||
         !ReadPlaybackSettings( definition, parameters, m_settings, context.problem ) )
        return false;

    m_twoDimensions = definition.kind == KindName2D;
    CORE::CString::StringVector clips;
    TFloat32Vector coordinates;
    if ( !ReadSamples( definition, m_twoDimensions, clips, coordinates, context.problem ) )
        return false;
    const UInt32 count = static_cast< UInt32 >( clips.size() );
    if ( m_twoDimensions )
    {
        TBlendSpace2DMode mode = BLENDSPACE2DMODE_TRIANGULATED;
        FromString( definition.GetString( "mode" ), mode );
        ReadNumberParameter( definition, "parameterX", parameters, true, m_x, context.problem );
        ReadNumberParameter( definition, "parameterY", parameters, true, m_y, context.problem );
        if ( !m_space2D.Build( &coordinates[ 0 ], count, mode ) )
            return false;
        m_maximumActive = m_space2D.GetMaximumActiveSamples();
    }
    else
    {
        ReadNumberParameter( definition, "parameter", parameters, true, m_x, context.problem );
        if ( !m_space1D.Build( &coordinates[ 0 ], count ) )
            return false;
        m_maximumActive = count < 2 ? count : 2;
    }

    for ( UInt32 s=0; s<count; ++s )
    {
        CAnimationGraphClipSource* source = GUCEF_NEW CAnimationGraphClipSource();
        m_sources.push_back( source );
        if ( !source->Bind( clips[ s ], m_settings, nodeIndex, context ) )
        {
            context.problem = "samples[" + CORE::ToString( s ) + "]: " + context.problem;
            return false;
        }
    }

    m_weights.assign( count, 0.0f );
    m_activeWeights.assign( count, 0.0f );
    m_activePoses.assign( count, GUCEF_NULL );
    m_group.Reserve( count );
    m_group.SetUseSyncMarkers( definition.GetBool( "syncMarkers", true ) );
    m_syncGroup = m_settings.syncGroup.IsNULLOrEmpty() ? -1 : context.graph->FindSyncGroup( m_settings.syncGroup );
    if ( m_syncGroup >= 0 && !context.instance->ReserveSyncMembers( static_cast< UInt32 >( m_syncGroup ), count ) )
    {
        context.problem = "sync: the group \"" + m_settings.syncGroup + "\" cannot be reserved";
        return false;
    }
    ComputeWeights( parameters );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::Reset( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sources.size(); ++i )
        m_sources[ i ]->GetPlayer().Restart();
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::ComputeWeights( const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_weights.empty() )
        return;
    const Float32 x = parameters.GetValue( m_x );
    if ( m_twoDimensions )
        m_space2D.ComputeWeights( x, parameters.GetValue( m_y ), &m_weights[ 0 ] );
    else
        m_space1D.ComputeWeights( x, &m_weights[ 0 ] );
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    ComputeWeights( *context.parameters );
    const UInt32 count = static_cast< UInt32 >( m_sources.size() );
    for ( UInt32 s=0; s<count; ++s )
        m_sources[ s ]->ApplySpeed( m_settings, *context.parameters );

    if ( m_syncGroup >= 0 )
    {
        CAnimationSyncGroup* group = context.instance->GetSyncGroup( static_cast< UInt32 >( m_syncGroup ) );
        if ( GUCEF_NULL != group )
        {
            // every sample joins, those of weight 0 too: they follow the phase without playing
            for ( UInt32 s=0; s<count; ++s )
                group->AddMember( m_sources[ s ]->GetPlayer(), weight * m_weights[ s ] );
            return;
        }
    }
    m_group.Clear();
    for ( UInt32 s=0; s<count; ++s )
        m_group.AddMember( m_sources[ s ]->GetPlayer(), m_weights[ s ] );
    m_group.Advance( context.dt, context.events, context.rootMotion, weight );
}

/*-------------------------------------------------------------------------*/

bool
CBlendSpaceNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = static_cast< UInt32 >( m_sources.size() );
    UInt32 active = 0;
    UInt32 single = 0;
    for ( UInt32 s=0; s<count; ++s )
    {
        if ( m_weights[ s ] > 0.0f )
        {
            ++active;
            single = s;
        }
    }
    if ( 0 == active )
        return false;
    if ( 1 == active )
        return m_sources[ single ]->Evaluate( out );

    UInt32 pushed = 0;
    bool ok = true;
    for ( UInt32 s=0; s<count && ok; ++s )
    {
        if ( !( m_weights[ s ] > 0.0f ) )
            continue;
        CPose* pose = context.poses->Push();
        if ( GUCEF_NULL == pose )
        {
            ok = false;
            break;
        }
        m_activePoses[ pushed ] = pose;
        m_activeWeights[ pushed ] = m_weights[ s ];
        ++pushed;
        ok = m_sources[ s ]->Evaluate( *pose );
    }
    if ( ok )
        ok = CPoseBlender::BlendN( &m_activePoses[ 0 ], &m_activeWeights[ 0 ], pushed, out );
    for ( UInt32 p=0; p<pushed; ++p )
        context.poses->Pop();
    return ok;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpaceNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return m_maximumActive > 1 ? m_maximumActive : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpaceNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = static_cast< UInt32 >( m_sources.size() );
    if ( 0 == count )
        return 0.0f;
    UInt32 leader = 0;
    for ( UInt32 s=1; s<count; ++s )
    {
        if ( m_weights[ s ] > m_weights[ leader ] )
            leader = s;
    }
    return m_sources[ leader ]->GetPlayer().GetNormalizedTime();
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t s=0; s<m_sources.size(); ++s )
        m_sources[ s ]->GetPlayer().SetRootMotionMode( mode );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendSpaceNode::GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_sources.size() );
}

/*-------------------------------------------------------------------------*/

Float32
CBlendSpaceNode::GetSampleWeight( UInt32 sample ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return sample < m_weights.size() ? m_weights[ sample ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

CAnimationPlayer&
CBlendSpaceNode::GetSamplePlayer( UInt32 sample ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( sample < m_sources.size() );
    return m_sources[ sample ]->GetPlayer();
}

/*-------------------------------------------------------------------------*/

void
CBlendSpaceNode::ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t i=0; i<m_sources.size(); ++i )
        m_sources[ i ]->GetPlayer().ReleaseOwnerThread();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
