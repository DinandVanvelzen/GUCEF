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

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#include "gucefANIMATION_CIAnimationGraphNode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIAnimationGraphNode::SInstantiateContext::SInstantiateContext( void )
    : instance( GUCEF_NULL )
    , graph( GUCEF_NULL )
    , skeleton()
    , mapping()
    , bindings( GUCEF_NULL )
    , rootMotionMode( ROOTMOTIONMODE_EXTRACT )
    , eventTriggerWeight( CAnimationPlayer::DefaultEventTriggerWeight )
    , problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIAnimationGraphNode::SUpdateContext::SUpdateContext( void )
    : dt( 0.0f )
    , parameters( GUCEF_NULL )
    , events( GUCEF_NULL )
    , rootMotion( GUCEF_NULL )
    , instance( GUCEF_NULL )
{

}

/*-------------------------------------------------------------------------*/

CIAnimationGraphNode::SEvaluateContext::SEvaluateContext( void )
    : poses( GUCEF_NULL )
    , rotationMode( ROTATIONBLENDMODE_NLERP )
{

}

/*-------------------------------------------------------------------------*/

CIAnimationGraphNode::SPlaybackSettings::SPlaybackSettings( void )
    : loopMode( ANIMATIONLOOPMODE_LOOP )
    , hasLoopMode( false )
    , speed( 1.0f )
    , speedParameter()
    , eventWeight( -1.0f )
    , syncGroup()
    , footIk( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIAnimationGraphNode::CIAnimationGraphNode( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIAnimationGraphNode::~CIAnimationGraphNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIAnimationGraphNode::GetClipPaths( const CAnimationGraphNodeDefinition& /*definition*/, CORE::CString::StringSet& /*paths*/ ) const
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CIAnimationGraphNode::UpdateNode( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_updateWeight = weight;
    m_updateSerial = context.updateSerial;
    Update( context, weight );
}

/*-------------------------------------------------------------------------*/

Float32
CIAnimationGraphNode::GetUpdateWeight( UInt32 updateSerial ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return updateSerial == m_updateSerial ? m_updateWeight : 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CIAnimationGraphNode::GetPendingEventCapacity( void ) const
{GUCEF_TRACE;
    return 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString*
CIAnimationGraphNode::GetStateName( UInt32 /*state*/ ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CIAnimationGraphNode::FillDebugState( UInt32 /*nodeIndex*/, UInt32 /*updateSerial*/, CAnimationGraphDebugState& /*state*/ ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
}

/*-------------------------------------------------------------------------*/

Float32
CIAnimationGraphNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CIAnimationGraphNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CIAnimationGraphNode::SetNormalizedTime( Float32 /*time*/ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationGraphNode::IsHistoryDependent( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CIAnimationGraphNode::ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationGraphNode::HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return false;
}

/*-------------------------------------------------------------------------*/

void
CIAnimationGraphNode::SetRootMotionMode( TRootMotionMode /*mode*/ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{

}

/*-------------------------------------------------------------------------*/

bool
CIAnimationGraphNode::ReadNumberParameter( const CAnimationGraphNodeDefinition& definition ,
                                           const char* member                              ,
                                           const CAnimationParameterBlock& parameters      ,
                                           bool required                                   ,
                                           CAnimationParameterBlock::SReference& reference ,
                                           CORE::CString& problem                          )
{GUCEF_TRACE;

    reference = CAnimationParameterBlock::SReference();
    const CORE::CString name = definition.GetString( member );
    if ( name.IsNULLOrEmpty() )
    {
        if ( required )
            problem = CORE::CString( member ) + ": a parameter is required";
        return !required;
    }
    if ( !parameters.ResolveReference( name, reference ) )
    {
        problem = CORE::CString( member ) + ": unknown parameter \"" + name + "\"";
        return false;
    }
    if ( ANIMATIONPARAMETERTYPE_TRIGGER == parameters.GetType( reference.index ) )
    {
        problem = CORE::CString( member ) + ": the trigger \"" + name + "\" is not a number";
        reference = CAnimationParameterBlock::SReference();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationGraphNode::ReadPlaybackSettings( const CAnimationGraphNodeDefinition& definition ,
                                            const CAnimationParameterBlock& parameters      ,
                                            SPlaybackSettings& settings                     ,
                                            CORE::CString& problem                          )
{GUCEF_TRACE;

    settings = SPlaybackSettings();
    const CORE::CString loop = definition.GetString( "loop" );
    if ( !loop.IsNULLOrEmpty() )
    {
        if ( !FromString( loop, settings.loopMode ) )
        {
            problem = "loop: unknown mode \"" + loop + "\" (once, loop, ping-pong, clamp-forever)";
            return false;
        }
        settings.hasLoopMode = true;
    }
    if ( !definition.GetFloat( "speed", 1.0f, settings.speed ) )
    {
        problem = "speed: not a number";
        return false;
    }
    if ( !ReadNumberParameter( definition, "speedParam", parameters, false, settings.speedParameter, problem ) )
        return false;
    if ( !definition.GetFloat( "eventWeight", -1.0f, settings.eventWeight ) ||
         ( definition.HasMember( "eventWeight" ) && ( settings.eventWeight < 0.0f || settings.eventWeight > 1.0f ) ) )
    {
        problem = "eventWeight: not a number in [ 0, 1 ]";
        return false;
    }
    settings.syncGroup = definition.GetString( "sync" );
    settings.footIk = definition.GetBool( "footIK", false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationGraphNode::ReadInputName( const CAnimationGraphNodeDefinition& definition ,
                                     const char* member                              ,
                                     CORE::CString::StringVector& inputs             ,
                                     CORE::CString& problem                          )
{GUCEF_TRACE;

    const CORE::CString name = definition.GetString( member );
    if ( name.IsNULLOrEmpty() )
    {
        problem = CORE::CString( member ) + ": an input node is required";
        return false;
    }
    inputs.push_back( name );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationGraphNode::ReadInputNames( const CAnimationGraphNodeDefinition& definition ,
                                      const char* member                              ,
                                      UInt32 minimum                                  ,
                                      UInt32 maximum                                  ,
                                      CORE::CString::StringVector& inputs             ,
                                      CORE::CString& problem                          )
{GUCEF_TRACE;

    const CORE::CDataNode* list = definition.GetChild( member );
    UInt32 count = 0;
    if ( GUCEF_NULL != list )
    {
        CORE::CDataNode::const_iterator i = list->ConstBegin();
        while ( i != list->ConstEnd() )
        {
            const CORE::CString name = (*i)->GetValue().AsString( CORE::CString::Empty, true );
            if ( name.IsNULLOrEmpty() )
            {
                problem = CORE::CString( member ) + "[" + CORE::ToString( count ) + "]: not a node name";
                return false;
            }
            inputs.push_back( name );
            ++count;
            ++i;
        }
    }
    if ( count < minimum || ( 0 != maximum && count > maximum ) )
    {
        problem = CORE::CString( member ) + ": " + CORE::ToString( count ) + " input nodes, expected " + CORE::ToString( minimum ) +
                  ( 0 == maximum ? CORE::CString( " or more" ) : ( maximum == minimum ? CORE::CString::Empty : " to " + CORE::ToString( maximum ) ) );
        return false;
    }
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
