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

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#include "gucefANIMATION_CRigUnitsName.h"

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

enum ENameOp
{
    NOP_NONE = -1, NOP_CONCAT = 0, NOP_REPLACE, NOP_TRUNCATE, NOP_ENDSWITH, NOP_STARTSWITH, NOP_CONTAINS, NOP_EQUALS, NOP_NOTEQUALS, NOP_MAKESTRUCT, NOP_COUNT
};

static const char* const NameUnitNames[] =
{
    "NameConcat", "NameReplace", "NameTruncate", "EndsWith", "StartsWith", "Contains", "CoreEquals", "CoreNotEquals", "MakeStruct"
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsName::CRigUnitsName( void )
    : CIRigUnit()
    , m_op( NOP_NONE )
    , m_pins()
    , m_a( GUCEF_NULL )
    , m_b( GUCEF_NULL )
    , m_c( GUCEF_NULL )
    , m_out( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsName::~CRigUnitsName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsName::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( Int32 i=0; i<NOP_COUNT; ++i )
        names.push_back( NameUnitNames[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsName::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    m_op = NOP_NONE;
    for ( Int32 i=0; i<NOP_COUNT; ++i )
    {
        if ( name.Equals( NameUnitNames[ i ], false ) )
            m_op = i;
    }
    switch ( m_op )
    {
        case NOP_CONCAT:
            return m_pins.BindInputs( program, node, "A:name=;B:name=", problem ) && m_pins.BindOutputs( program, node, "Result:name", problem );
        case NOP_REPLACE:
            return m_pins.BindInputs( program, node, "Name:name=;Old:name=;New:name=", problem ) && m_pins.BindOutputs( program, node, "Result:name", problem );
        case NOP_TRUNCATE:
            return m_pins.BindInputs( program, node, "Name:name=;Count:int=0;FromEnd:bool=true", problem ) && m_pins.BindOutputs( program, node, "Remainder:name;Chopped:name", problem );
        case NOP_ENDSWITH:
            return m_pins.BindInputs( program, node, "Name:name=;Ending:name=", problem ) && m_pins.BindOutputs( program, node, "Result:bool", problem );
        case NOP_STARTSWITH:
            return m_pins.BindInputs( program, node, "Name:name=;Start:name=", problem ) && m_pins.BindOutputs( program, node, "Result:bool", problem );
        case NOP_CONTAINS:
            return m_pins.BindInputs( program, node, "Name:name=;Search:name=", problem ) && m_pins.BindOutputs( program, node, "Result:bool", problem );
        case NOP_EQUALS:
        case NOP_NOTEQUALS:
        {
            TRigValueType type = RIGVALUE_NONE;
            TRigValueType elementType = RIGVALUE_NONE;
            if ( !CRigUnitPins::FindSignatureType( node.unit, "A", type, elementType ) && !program.FindInputType( node, "A", type ) && !program.FindInputType( node, "B", type ) )
                type = RIGVALUE_FLOAT;
            if ( !program.ResolveInput( node, "A", type, CRigProgramInstance::LITERALKIND_PLAIN, "", m_a, problem ) ||
                 !program.ResolveInput( node, "B", type, CRigProgramInstance::LITERALKIND_PLAIN, "", m_b, problem ) )
                return false;
            m_out = program.ResolveOutput( node, "Result", RIGVALUE_BOOL );
            return true;
        }
        case NOP_MAKESTRUCT:
        {
            TRigValueType type = RIGVALUE_NONE;
            TRigValueType elementType = RIGVALUE_NONE;
            if ( !CRigUnitPins::FindSignatureType( node.unit, "Struct", type, elementType ) || ( RIGVALUE_TRANSFORM != type && RIGVALUE_VECTOR != type && RIGVALUE_QUATERNION != type ) )
            {
                problem = "the structure type of \"" + node.unit + "\" is not one that has parts to make it of";
                return false;
            }
            if ( !program.ResolveInput( node, "Elements", type, CRigProgramInstance::LITERALKIND_PLAIN, "", m_a, problem ) )
                return false;
            m_out = program.ResolveOutput( node, "Struct", type );
            return true;
        }
        default:
            problem = "\"" + node.unit + "\" is not a name unit";
            return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsName::Execute( CRigProgramInstance& /* program */ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( m_op )
    {
        case NOP_CONCAT:
            m_pins.Out( 0 ).SetName( m_pins.In( 0 ).GetName() + m_pins.In( 1 ).GetName() );
            return;
        case NOP_REPLACE:
            m_pins.Out( 0 ).SetName( m_pins.In( 0 ).GetName().ReplaceSubstr( m_pins.In( 1 ).GetName(), m_pins.In( 2 ).GetName() ) );
            return;
        case NOP_TRUNCATE:
        {
            const CORE::CString& text = m_pins.In( 0 ).GetName();
            const Int32 requested = m_pins.In( 1 ).GetInt();
            const UInt32 count = requested < 0 ? 0 : ( static_cast< UInt32 >( requested ) > text.Length() ? text.Length() : static_cast< UInt32 >( requested ) );
            if ( m_pins.In( 2 ).GetBool() )
            {
                m_pins.Out( 0 ).SetName( text.SubstrToIndex( text.Length() - count ) );
                m_pins.Out( 1 ).SetName( text.SubstrFromRange( text.Length() - count, text.Length() ) );
            }
            else
            {
                m_pins.Out( 0 ).SetName( text.SubstrFromRange( count, text.Length() ) );
                m_pins.Out( 1 ).SetName( text.SubstrToIndex( count ) );
            }
            return;
        }
        case NOP_ENDSWITH:
            m_pins.Out( 0 ).SetBool( m_pins.In( 0 ).GetName().EndsWith( m_pins.In( 1 ).GetName() ) );
            return;
        case NOP_STARTSWITH:
            m_pins.Out( 0 ).SetBool( m_pins.In( 0 ).GetName().StartsWith( m_pins.In( 1 ).GetName() ) );
            return;
        case NOP_CONTAINS:
            m_pins.Out( 0 ).SetBool( m_pins.In( 0 ).GetName().HasSubstr( m_pins.In( 1 ).GetName() ) >= 0 );
            return;
        case NOP_EQUALS:
            m_out->SetBool( m_a->IsEqualContent( *m_b ) );
            return;
        case NOP_NOTEQUALS:
            m_out->SetBool( !m_a->IsEqualContent( *m_b ) );
            return;
        case NOP_MAKESTRUCT:
            m_out->CopyContentFrom( *m_a );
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
