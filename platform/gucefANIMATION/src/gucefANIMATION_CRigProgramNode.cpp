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

#ifndef GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#include "gucefANIMATION_CAnimationJsonCodec.h"
#define GUCEF_ANIMATION_CANIMATIONJSONCODEC_H
#endif /* GUCEF_ANIMATION_CANIMATIONJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#include "gucefANIMATION_CRigProgramNode.h"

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

const char* const CRigProgramNode::KindName = "rigProgram";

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

static bool
LoadProgram( const CORE::CString& path, TRigProgramDefinitionPtr& program, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDynamicBuffer data;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, path ) || 0 == data.GetDataSize() )
    {
        problem = "program: \"" + path + "\" cannot be read through the virtual file system";
        return false;
    }
    // filled through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< CRigProgramDefinition, MT::CMutex > definition( GUCEF_NEW CRigProgramDefinition() );
    CORE::CDynamicBufferAccess access( data );
    if ( !CAnimationJsonCodec().ReadRigProgram( access, *definition.GetPointerAlways() ) )
    {
        problem = "program: \"" + path + "\" is not a valid rig program";
        return false;
    }
    program = TRigProgramDefinitionPtr( definition );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CRigProgramNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                     const CAnimationParameterBlock& parameters      ,
                                     CORE::CString::StringVector& inputs             ,
                                     CORE::CString& problem                          )
{GUCEF_TRACE;

    if ( definition.GetString( "program" ).IsNULLOrEmpty() )
    {
        problem = "program: a path is required";
        return false;
    }
    if ( !ReadInputName( definition, "input", inputs, problem ) )
        return false;
    if ( inputs.empty() )
    {
        problem = "input: a node is required";
        return false;
    }
    Float32 alpha = 1.0f;
    if ( !definition.GetFloat( "alpha", 1.0f, alpha ) )
    {
        problem = "alpha: not a number";
        return false;
    }
    CAnimationParameterBlock::SReference reference;
    return ReadNumberParameter( definition, "alphaParam", parameters, false, reference, problem );
}

/*-------------------------------------------------------------------------*/

CRigProgramNode::CRigProgramNode( void )
    : CIAnimationGraphNode()
    , m_input( GUCEF_NULL )
    , m_program()
    , m_result()
    , m_parameterIndices()
    , m_variableIndices()
    , m_parameterTypes()
    , m_alphaParameter()
    , m_constantAlpha( 1.0f )
    , m_alpha( 1.0f )
    , m_dt( 0.0f )
    , m_isReset( false )
    , m_isInstantiated( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProgramNode::~CRigProgramNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRigProgramNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                   const CAnimationParameterBlock& parameters      ,
                                   CORE::CString::StringVector& inputs             ,
                                   CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 /*nodeIndex*/, SInstantiateContext& context )
{GUCEF_TRACE;

    m_isInstantiated = false;
    const CAnimationParameterBlock& parameters = context.graph->GetParameters();
    CORE::CString::StringVector inputs;
    if ( !ValidateDefinition( definition, parameters, inputs, context.problem ) )
        return false;
    m_input = definition.inputs.empty() ? GUCEF_NULL : context.instance->GetNode( definition.inputs[ 0 ] );
    if ( GUCEF_NULL == m_input )
    {
        context.problem = "input: the node is not instantiated";
        return false;
    }

    TRigProgramDefinitionPtr program;
    if ( !LoadProgram( definition.GetString( "program" ), program, context.problem ) )
        return false;
    CORE::CString::StringVector problems;
    const bool isBound = m_program.Bind( program, context.skeleton, problems );
    for ( size_t i=0; i<m_program.GetWarnings().size(); ++i )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RigProgramNode: " << m_program.GetWarnings()[ i ] );
    if ( !isBound )
    {
        context.problem = "program: " + ( problems.empty() ? CORE::CString( "the program cannot be bound" ) : problems[ 0 ] );
        return false;
    }

    // the variables that the node sets
    m_parameterIndices.clear();
    m_variableIndices.clear();
    m_parameterTypes.clear();
    const CORE::CDataNode* variables = definition.GetChild( "variables" );
    if ( GUCEF_NULL != variables )
    {
        for ( CORE::CDataNode::TAttributeMap::const_iterator i = variables->AttributeBegin(); i != variables->AttributeEnd(); ++i )
        {
            const CORE::CString variableName = i->first;
            const CORE::CString text = i->second.AsString();
            const Int32 variable = m_program.FindVariable( variableName );
            if ( variable < 0 )
            {
                context.problem = "variables: the program has no variable \"" + variableName + "\"";
                return false;
            }
            const UInt32 parameter = parameters.GetParameterIndex( text );
            if ( CAnimationParameterBlock::InvalidIndex != parameter )
            {
                const TAnimationParameterType type = parameters.GetType( parameter );
                if ( ANIMATIONPARAMETERTYPE_FLOAT != type && ANIMATIONPARAMETERTYPE_INT != type && ANIMATIONPARAMETERTYPE_BOOL != type &&
                     ANIMATIONPARAMETERTYPE_VECTOR2 != type && ANIMATIONPARAMETERTYPE_VECTOR3 != type )
                {
                    context.problem = "variables: the parameter \"" + text + "\" of variable \"" + variableName + "\" has a type that a variable cannot take";
                    return false;
                }
                m_parameterIndices.push_back( parameter );
                m_variableIndices.push_back( static_cast< UInt32 >( variable ) );
                m_parameterTypes.push_back( type );
                continue;
            }
            CORE::CString reason;
            if ( !m_program.SetVariableFromText( variableName, text, reason ) )
            {
                context.problem = "variables: \"" + variableName + "\": " + reason;
                return false;
            }
        }
    }

    m_result.Reserve( context.skeleton->GetBoneCount() );
    definition.GetFloat( "alpha", 1.0f, m_constantAlpha );
    m_constantAlpha = ClampUnit( m_constantAlpha );
    ReadNumberParameter( definition, "alphaParam", parameters, false, m_alphaParameter, context.problem );
    m_alpha = m_alphaParameter.IsValid() ? ClampUnit( parameters.GetValue( m_alphaParameter ) ) : m_constantAlpha;
    m_isReset = definition.GetBool( "resetToInitial", false );
    m_dt = 0.0f;
    m_isInstantiated = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramNode::Reset( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_input )
        m_input->Reset();
    if ( m_isInstantiated )
        m_program.Reset();
}

/*-------------------------------------------------------------------------*/

void
CRigProgramNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_dt = context.dt;
    m_alpha = m_alphaParameter.IsValid() ? ClampUnit( context.parameters->GetValue( m_alphaParameter ) ) : m_constantAlpha;
    m_program.SetGroundProbe( context.instance->GetGroundProbe() );
    for ( size_t i=0; i<m_parameterIndices.size(); ++i )
    {
        CRigValue& variable = m_program.GetVariableValue( m_variableIndices[ i ] );
        const UInt32 parameter = m_parameterIndices[ i ];
        switch ( m_parameterTypes[ i ] )
        {
            case ANIMATIONPARAMETERTYPE_FLOAT: variable.SetNumber( context.parameters->GetFloat( parameter ) ); break;
            case ANIMATIONPARAMETERTYPE_INT: variable.SetNumber( context.parameters->GetInt( parameter ) ); break;
            case ANIMATIONPARAMETERTYPE_BOOL: variable.SetNumber( context.parameters->GetBool( parameter ) ? 1.0 : 0.0 ); break;
            default:
            {
                Float32 x = 0.0f;
                Float32 y = 0.0f;
                Float32 z = 0.0f;
                context.parameters->GetVector( parameter, x, y, z );
                variable.SetVector( MATH::TFloat32Vector3D( x, y, z ) );
                break;
            }
        }
    }
    m_input->UpdateNode( context, weight );
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_isInstantiated || !m_input->Evaluate( context, out ) )
        return false;
    m_program.SetDeltaTime( m_dt );
    if ( m_alpha >= 1.0f )
    {
        m_program.Run( CRigProgramInstance::RIGEVENT_FORWARD, out, m_isReset, out );
        return true;
    }
    if ( m_alpha > 0.0f && m_program.Run( CRigProgramInstance::RIGEVENT_FORWARD, out, m_isReset, m_result ) )
    {
        const UInt32 count = out.GetBoneCount();
        for ( UInt32 b=0; b<count; ++b )
            out.SetTransform( b, MATH::TFloat32Transform3D::Interpolate( out.GetTransform( b ), m_result.GetTransform( b ), m_alpha ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigProgramNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_input ? m_input->GetPoseStackDepth() : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CRigProgramNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_input ? m_input->GetNormalizedTime() : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CRigProgramNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_input ? m_input->GetDuration() : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CRigProgramNode::SetNormalizedTime( Float32 time ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( GUCEF_NULL != m_input )
        m_input->SetNormalizedTime( time );
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramNode::IsHistoryDependent( void ) const
{GUCEF_TRACE;

    return m_isInstantiated && m_program.IsStateful();
}

/*-------------------------------------------------------------------------*/

CRigProgramInstance*
CRigProgramNode::GetProgramInstance( void )
{GUCEF_TRACE;

    return m_isInstantiated ? &m_program : GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
