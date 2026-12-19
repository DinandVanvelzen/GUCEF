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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ANIMATION_CRIGLITERALPARSER_H
#include "gucefANIMATION_CRigLiteralParser.h"
#define GUCEF_ANIMATION_CRIGLITERALPARSER_H
#endif /* GUCEF_ANIMATION_CRIGLITERALPARSER_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#include "gucefANIMATION_CRigUnitsControl.h"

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

enum EControlOp
{
    COP_NOP = 0, COP_BRANCH, COP_IF, COP_SELECT, COP_GETVARIABLE, COP_SETVARIABLE
};

static const char* const MarkerUnitNames[] =
{
    "BeginExecution", "PrepareForExecution", "InverseExecution", "Sequence", "VisualDebugVector", "VisualDebugQuat", "VisualDebugTransform",
    "VisualDebugVectorInPlace", "VisualDebugQuatInPlace", "VisualDebugTransformInPlace", "DrawHierarchy", "DrawContainer"
};
static const UInt32 MarkerUnitCount = sizeof( MarkerUnitNames ) / sizeof( MarkerUnitNames[ 0 ] );

/*-------------------------------------------------------------------------*/

static bool
TypeFromText( const CORE::CString& text, TRigValueType& type )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    if ( lower.HasSubstr( "transform" ) >= 0 ) { type = RIGVALUE_TRANSFORM; return true; }
    if ( lower.HasSubstr( "quat" ) >= 0 ) { type = RIGVALUE_QUATERNION; return true; }
    if ( lower.HasSubstr( "vector" ) >= 0 ) { type = RIGVALUE_VECTOR; return true; }
    if ( lower.HasSubstr( "bool" ) >= 0 ) { type = RIGVALUE_BOOL; return true; }
    if ( lower.HasSubstr( "int" ) >= 0 ) { type = RIGVALUE_INT; return true; }
    if ( lower.HasSubstr( "float" ) >= 0 || lower.HasSubstr( "double" ) >= 0 ) { type = RIGVALUE_FLOAT; return true; }
    if ( lower.HasSubstr( "name" ) >= 0 ) { type = RIGVALUE_NAME; return true; }
    if ( lower.HasSubstr( "key" ) >= 0 || lower.HasSubstr( "item" ) >= 0 ) { type = RIGVALUE_ITEM; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

/** The type of the values of an If or Select: the literal "Type", the signature in the name of the unit, the inputs, float */
static TRigValueType
FindValueType( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, const char* typeMarker, const char* firstPin )
{GUCEF_TRACE;

    TRigValueType type = RIGVALUE_FLOAT;
    const CORE::CString declared = CRigProgramInstance::GetLiteral( node, "Type", "" );
    if ( !declared.IsNULLOrEmpty() && TypeFromText( declared, type ) )
        return type;
    const Int32 marker = node.unit.HasSubstr( typeMarker );
    if ( marker >= 0 )
    {
        CORE::CString tail = node.unit.SubstrFromRange( (UInt32) marker + (UInt32) CORE::CString( typeMarker ).Length(), node.unit.Length() );
        const Int32 comma = tail.HasChar( ',' );
        if ( comma >= 0 )
            tail = tail.SubstrToIndex( (UInt32) comma );
        if ( TypeFromText( tail, type ) )
            return type;
    }
    if ( program.FindInputType( node, firstPin, type ) )
        return type;
    return RIGVALUE_FLOAT;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsControl::CRigUnitsControl( void )
    : CIRigUnit()
    , m_pins()
    , m_op( COP_NOP )
    , m_target( GUCEF_NULL )
    , m_source( GUCEF_NULL )
    , m_values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsControl::~CRigUnitsControl()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsControl::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MarkerUnitCount; ++i )
        names.push_back( MarkerUnitNames[ i ] );
    names.push_back( "SequenceExecution" );
    names.push_back( "ControlFlowBranch" );
    names.push_back( "Branch" );
    names.push_back( "RigVMBranchNode" );
    names.push_back( "If" );
    names.push_back( "RigVMIfNode" );
    names.push_back( "Select" );
    names.push_back( "RigVMSelectNode" );
    names.push_back( "GetVariable" );
    names.push_back( "SetVariable" );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsControl::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit ).Lowercase();
    m_op = COP_NOP;
    m_target = GUCEF_NULL;
    m_source = GUCEF_NULL;
    m_values.clear();

    if ( "controlflowbranch" == name )
    {
        m_op = COP_BRANCH;
        return m_pins.BindInputs( program, node, "Condition:bool=false", problem ) && m_pins.BindOutputs( program, node, "True:bool;False:bool", problem );
    }
    if ( "if" == name )
    {
        m_op = COP_IF;
        const TRigValueType type = FindValueType( node, program, "True:", "True" );
        const CRigValue* condition = GUCEF_NULL;
        const CRigValue* whenTrue = GUCEF_NULL;
        const CRigValue* whenFalse = GUCEF_NULL;
        if ( !program.ResolveInput( node, "Condition", RIGVALUE_BOOL, CRigProgramInstance::LITERALKIND_PLAIN, "false", condition, problem ) ||
             !program.ResolveInput( node, "True", type, CRigProgramInstance::LITERALKIND_PLAIN, "", whenTrue, problem )                     ||
             !program.ResolveInput( node, "False", type, CRigProgramInstance::LITERALKIND_PLAIN, "", whenFalse, problem )                   )
            return false;
        m_values.push_back( condition );
        m_values.push_back( whenTrue );
        m_values.push_back( whenFalse );
        m_target = program.ResolveOutput( node, "Result", type );
        if ( RIGVALUE_ITEMARRAY == type )
            m_target->ReserveItems( program.GetItemCount() );
        return true;
    }
    if ( "select" == name )
    {
        m_op = COP_SELECT;
        const TRigValueType type = FindValueType( node, program, "Values:", "Values.0" );
        const CRigValue* index = GUCEF_NULL;
        if ( !program.ResolveInput( node, "Index", RIGVALUE_INT, CRigProgramInstance::LITERALKIND_PLAIN, "0", index, problem ) )
            return false;
        m_values.push_back( index );
        for ( UInt32 n=0; n<256; ++n )
        {
            const CORE::CString pin = "Values." + CORE::UInt32ToString( n );
            if ( !CRigProgramInstance::HasInput( node, pin ) )
                break;
            const CRigValue* value = GUCEF_NULL;
            if ( !program.ResolveInput( node, pin.C_String(), type, CRigProgramInstance::LITERALKIND_PLAIN, "", value, problem ) )
                return false;
            m_values.push_back( value );
        }
        if ( m_values.size() < 2 )
        {
            problem = "a select needs at least one value (Values.0)";
            return false;
        }
        m_target = program.ResolveOutput( node, "Result", type );
        if ( RIGVALUE_ITEMARRAY == type )
            m_target->ReserveItems( program.GetItemCount() );
        return true;
    }
    if ( "getvariable" == name || "setvariable" == name )
    {
        const bool isSet = "setvariable" == name;
        m_op = isSet ? COP_SETVARIABLE : COP_GETVARIABLE;
        CORE::CString variableName = CRigProgramInstance::GetLiteral( node, "Variable", "" );
        if ( variableName.IsNULLOrEmpty() )
            variableName = CRigProgramInstance::GetLiteral( node, "VariableName", "" );
        variableName = CRigLiteralParser::Unquote( variableName );
        const Int32 index = program.FindVariable( variableName );
        if ( index < 0 )
        {
            problem = "the program has no variable \"" + variableName + "\"";
            return false;
        }
        CRigValue* variable = &program.GetVariableValue( static_cast< UInt32 >( index ) );
        const TRigValueType type = variable->GetType();
        if ( isSet )
        {
            // a setter whose value pin is not linked and has no literal takes the default of the type
            m_target = variable;
            if ( CRigValue::IsArrayType( type ) )
            {
                m_source = program.ResolveArrayInput( node, "Value", variable->GetElementType(), problem );
                return GUCEF_NULL != m_source;
            }
            return program.ResolveInput( node, "Value", type, CRigProgramInstance::LITERALKIND_PLAIN, "", m_source, problem );
        }
        if ( CRigValue::IsArrayType( type ) )
        {
            // arrays are given as they are, not as a copy: the units that change an array change the variable
            program.AliasOutput( node, "Value", variable );
            m_op = COP_NOP;
            return true;
        }
        m_source = variable;
        m_target = program.ResolveOutput( node, "Value", type );
        return true;
    }
    for ( UInt32 i=0; i<MarkerUnitCount; ++i )
    {
        if ( name.Equals( MarkerUnitNames[ i ], false ) )
            return true;
    }
    problem = "\"" + node.unit + "\" is not a control unit";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsControl::Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( m_op )
    {
        case COP_BRANCH:
        {
            const bool condition = m_pins.In( 0 ).GetBool();
            m_pins.Out( 0 ).SetBool( condition );
            m_pins.Out( 1 ).SetBool( !condition );
            return;
        }
        case COP_IF:
            m_target->CopyContentFrom( *m_values[ m_values[ 0 ]->GetBool() ? 1 : 2 ] );
            return;
        case COP_SELECT:
        {
            const Int32 last = static_cast< Int32 >( m_values.size() ) - 2;
            Int32 index = m_values[ 0 ]->GetInt();
            index = index < 0 ? 0 : ( index > last ? last : index );
            m_target->CopyContentFrom( *m_values[ static_cast< size_t >( index ) + 1 ] );
            return;
        }
        case COP_GETVARIABLE:
        case COP_SETVARIABLE:
            m_target->CopyContentFrom( *m_source );
            return;
        default:
            return;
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
