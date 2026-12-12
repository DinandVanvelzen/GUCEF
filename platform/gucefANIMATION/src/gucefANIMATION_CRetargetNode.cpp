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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#include "gucefANIMATION_CAnimationResourceLoader.h"
#define GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#include "gucefANIMATION_CRetargetNode.h"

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

const char* const CRetargetNode::KindName = "retarget";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The bytes of a file of the virtual file system */
static bool
LoadBytes( const CORE::CString& path, CORE::CDynamicBuffer& data, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, path ) || 0 == data.GetDataSize() )
    {
        problem = "\"" + path + "\" cannot be read through the virtual file system";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
LoadIkRig( const CORE::CString& path, CIkRigDefinition& rig, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDynamicBuffer data;
    if ( !LoadBytes( path, data, problem ) )
        return false;
    CORE::CDynamicBufferAccess access( data );
    if ( !CAnimationJsonCodec().ReadIkRig( access, rig ) )
    {
        problem = "\"" + path + "\" is not a valid IK rig";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CRetargetNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& /*parameters*/  ,
                                   CORE::CString::StringVector& /*inputs*/         ,
                                   CORE::CString& problem                          )
{GUCEF_TRACE;

    static const char* const required[] = { "retargeter", "sourceSkeleton", "sourceGraph" };
    for ( int i=0; i<3; ++i )
    {
        if ( definition.GetString( required[ i ] ).IsNULLOrEmpty() )
        {
            problem = CORE::CString( required[ i ] ) + ": a path is required";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CRetargetNode::CRetargetNode( void )
    : CIAnimationGraphNode()
    , m_source( GUCEF_NULL )
    , m_processor()
    , m_sourcePose()
    , m_copies()
    , m_curveParameters()
    , m_curves()
    , m_dt( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargetNode::~CRetargetNode()
{GUCEF_TRACE;

    ReleaseSource();
}

/*-------------------------------------------------------------------------*/

void
CRetargetNode::ReleaseSource( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_source;
    m_source = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRetargetNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                 const CAnimationParameterBlock& parameters      ,
                                 CORE::CString::StringVector& inputs             ,
                                 CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CRetargetNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    ReleaseSource();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, context.graph->GetParameters(), inputs, context.problem ) )
        return false;

    const CORE::CString retargeterPath = definition.GetString( "retargeter" );
    CORE::CDynamicBuffer data;
    if ( !LoadBytes( retargeterPath, data, context.problem ) )
        return false;
    CRetargeterDefinition retargeter;
    {
        CORE::CDynamicBufferAccess access( data );
        if ( !CAnimationJsonCodec().ReadRetargeter( access, retargeter ) )
        {
            context.problem = "retargeter: \"" + retargeterPath + "\" is not a valid retargeter";
            return false;
        }
    }
    CIkRigDefinition sourceRig;
    CIkRigDefinition targetRig;
    if ( !LoadIkRig( retargeter.sourceIkRig, sourceRig, context.problem ) || !LoadIkRig( retargeter.targetIkRig, targetRig, context.problem ) )
        return false;

    CAnimationResourceLoader loader;
    CORE::CString reason;
    TSkeletonDefinitionPtr sourceSkeleton;
    if ( !loader.LoadSkeleton( definition.GetString( "sourceSkeleton" ), sourceSkeleton, &reason ) )
    {
        context.problem = "sourceSkeleton: " + reason;
        return false;
    }
    TAnimationGraphDefinitionPtr sourceGraph;
    if ( !loader.LoadGraph( definition.GetString( "sourceGraph" ), sourceGraph, &reason ) )
    {
        context.problem = "sourceGraph: " + reason;
        return false;
    }

    CORE::CString::StringVector problems;
    if ( !m_processor.Bind( sourceSkeleton, sourceRig, context.skeleton, targetRig, retargeter, problems ) )
    {
        context.problem = "retargeter: " + ( problems.empty() ? CORE::CString( "the processor cannot be bound" ) : problems[ 0 ] );
        return false;
    }
    for ( size_t i=0; i<problems.size(); ++i )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RetargetNode: " << problems[ i ] );

    m_source = GUCEF_NEW CAnimationGraphInstance();
    if ( !m_source->Instantiate( sourceGraph, sourceSkeleton, TRigMappingPtr(), context.bindings, &reason ) )
    {
        ReleaseSource();
        context.problem = "sourceGraph: " + reason;
        return false;
    }
    m_sourcePose.Reserve( sourceSkeleton->GetBoneCount() );

    // the parameters that both graphs have
    m_copies.clear();
    const CAnimationParameterBlock& parentParameters = context.graph->GetParameters();
    const CAnimationParameterBlock& childParameters = m_source->GetParameters();
    for ( UInt32 c=0; c<childParameters.GetParameterCount(); ++c )
    {
        const CAnimationParameterBlock::SParameterInfo& info = childParameters.GetParameterInfo( c );
        const UInt32 parent = parentParameters.GetParameterIndex( info.name );
        if ( CAnimationParameterBlock::InvalidIndex != parent && parentParameters.GetType( parent ) == info.type )
        {
            SParameterCopy copy;
            copy.parent = parent;
            copy.child = c;
            copy.type = info.type;
            m_copies.push_back( copy );
        }
    }

    // the speed curves are float parameters of the source graph
    m_curveParameters.clear();
    for ( UInt32 k=0; k<m_processor.GetSpeedCurveCount(); ++k )
    {
        const UInt32 index = childParameters.GetParameterIndex( m_processor.GetSpeedCurveName( k ) );
        const bool isFloat = CAnimationParameterBlock::InvalidIndex != index && ANIMATIONPARAMETERTYPE_FLOAT == childParameters.GetType( index );
        const UInt32 invalidIndex = CAnimationParameterBlock::InvalidIndex;
        m_curveParameters.push_back( isFloat ? index : invalidIndex );
    }
    m_curves.assign( m_curveParameters.size(), 1.0e30f );
    m_dt = 0.0f;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRetargetNode::Reset( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_source )
        m_source->Reset();
    m_processor.Reset();
}

/*-------------------------------------------------------------------------*/

void
CRetargetNode::Update( SUpdateContext& context, Float32 /*weight*/ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_dt = context.dt;
    CAnimationParameterBlock& child = m_source->GetParameters();
    const CAnimationParameterBlock& parent = *context.parameters;
    for ( size_t c=0; c<m_copies.size(); ++c )
    {
        const SParameterCopy& copy = m_copies[ c ];
        switch ( copy.type )
        {
            case ANIMATIONPARAMETERTYPE_FLOAT:      child.SetFloat( copy.child, parent.GetFloat( copy.parent ) ); break;
            case ANIMATIONPARAMETERTYPE_INT:        child.SetInt( copy.child, parent.GetInt( copy.parent ) ); break;
            case ANIMATIONPARAMETERTYPE_BOOL:       child.SetBool( copy.child, parent.GetBool( copy.parent ) ); break;
            case ANIMATIONPARAMETERTYPE_TRIGGER:
            {
                if ( parent.IsTriggerFresh( copy.parent ) )
                    child.SetTrigger( copy.child );
                break;
            }
            case ANIMATIONPARAMETERTYPE_VECTOR2:
            case ANIMATIONPARAMETERTYPE_VECTOR3:
            {
                Float32 x = 0.0f;
                Float32 y = 0.0f;
                Float32 z = 0.0f;
                parent.GetVector( copy.parent, x, y, z );
                child.SetVector3( copy.child, x, y, z );
                break;
            }
            default:
                break;
        }
    }
    m_source->Update( context.dt );
    for ( size_t k=0; k<m_curveParameters.size(); ++k )
    {
        if ( CAnimationParameterBlock::InvalidIndex != m_curveParameters[ k ] )
            m_curves[ k ] = child.GetFloat( m_curveParameters[ k ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRetargetNode::Evaluate( SEvaluateContext& /*context*/, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL == m_source || !m_source->Evaluate( m_sourcePose ) )
        return false;
    m_processor.Retarget( m_sourcePose, m_curves.empty() ? GUCEF_NULL : &m_curves[ 0 ], m_dt, out );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CRetargetNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

Float32
CRetargetNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CRetargetNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CRetargetNode::SetNormalizedTime( Float32 /*time*/ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
}

/*-------------------------------------------------------------------------*/

bool
CRetargetNode::IsHistoryDependent( void ) const
{GUCEF_TRACE;

    return m_processor.IsStateful() || ( GUCEF_NULL != m_source && m_source->IsHistoryDependent() );
}

/*-------------------------------------------------------------------------*/

void
CRetargetNode::ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL != m_source )
        m_source->ReleaseOwnerThread();
}

/*-------------------------------------------------------------------------*/

CAnimationGraphInstance*
CRetargetNode::GetSourceInstance( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

const CChainRetargetProcessor&
CRetargetNode::GetProcessor( void ) const
{GUCEF_TRACE;

    return m_processor;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
