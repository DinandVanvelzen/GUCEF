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

#include "gucefANIMATION_CRigUnitsArray.h"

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

enum EArrayOp
{
    AOP_NONE = -1, AOP_GETNUM = 0, AOP_GETATINDEX, AOP_ADD, AOP_INSERT, AOP_REMOVE, AOP_CLONE, AOP_RESET, AOP_REVERSE,
    AOP_SETNUM, AOP_SETATINDEX, AOP_FIND, AOP_MAKE, AOP_COUNT
};

static const char* const ArrayUnitNames[ AOP_COUNT ] =
{
    "ArrayGetNum", "ArrayGetAtIndex", "ArrayAdd", "ArrayInsert", "ArrayRemove", "ArrayClone", "ArrayReset", "ArrayReverse",
    "ArraySetNum", "ArraySetAtIndex", "ArrayFind", "ArrayMake"
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsArray::CRigUnitsArray( void )
    : CIRigUnit()
    , m_op( AOP_NONE )
    , m_array( GUCEF_NULL )
    , m_result( GUCEF_NULL )
    , m_scratch()
    , m_index( GUCEF_NULL )
    , m_element( GUCEF_NULL )
    , m_outIndex( GUCEF_NULL )
    , m_outSuccess( GUCEF_NULL )
    , m_values()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsArray::~CRigUnitsArray()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsArray::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( Int32 i=0; i<AOP_COUNT; ++i )
        names.push_back( ArrayUnitNames[ i ] );
}

/*-------------------------------------------------------------------------*/

TRigValueType
CRigUnitsArray::FindElementType( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, const char* arrayPin )
{GUCEF_TRACE;

    const CRigValue* source = program.FindInputSource( node, arrayPin );
    if ( GUCEF_NULL != source && CRigValue::IsArrayType( source->GetType() ) && RIGVALUE_NONE != source->GetElementType() )
        return source->GetElementType();
    TRigValueType type = RIGVALUE_NONE;
    TRigValueType elementType = RIGVALUE_NONE;
    if ( CRigUnitPins::FindSignatureType( node.unit, arrayPin, type, elementType ) && RIGVALUE_NONE != elementType )
        return elementType;
    if ( CRigUnitPins::FindSignatureType( node.unit, "Values", type, elementType ) && RIGVALUE_NONE != elementType )
        return elementType;
    return RIGVALUE_ITEM;
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsArray::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    m_op = AOP_NONE;
    for ( Int32 i=0; i<AOP_COUNT; ++i )
    {
        if ( name.Equals( ArrayUnitNames[ i ], false ) )
            m_op = i;
    }
    if ( AOP_NONE == m_op )
    {
        problem = "\"" + node.unit + "\" is not an array unit";
        return false;
    }
    const char* const arrayPin = AOP_MAKE == m_op ? "Values" : "Array";
    const TRigValueType elementType = FindElementType( node, program, arrayPin );
    m_scratch.SetType( elementType );
    m_values.clear();

    if ( AOP_MAKE == m_op )
    {
        m_result = program.ResolveOutput( node, "Array", RIGVALUE_ITEM == elementType ? RIGVALUE_ITEMARRAY : RIGVALUE_ARRAY );
        m_result->SetArrayType( elementType );
        m_result->ReserveElements( program.GetItemCount() );
        for ( UInt32 n=0; CRigProgramInstance::HasInput( node, "Values." + CORE::UInt32ToString( n ) ); ++n )
        {
            const CRigValue* value = GUCEF_NULL;
            if ( !program.ResolveInput( node, ( "Values." + CORE::UInt32ToString( n ) ).C_String(), elementType, CRigProgramInstance::LITERALKIND_PLAIN, "", value, problem ) )
                return false;
            m_values.push_back( value );
        }
        if ( m_values.empty() )
        {
            m_array = program.ResolveArrayInput( node, "Values", elementType, problem );
            return GUCEF_NULL != m_array;
        }
        return true;
    }

    m_array = program.ResolveArrayInput( node, arrayPin, elementType, problem );
    if ( GUCEF_NULL == m_array )
        return false;
    const bool needsIndex = AOP_GETATINDEX == m_op || AOP_INSERT == m_op || AOP_REMOVE == m_op || AOP_SETATINDEX == m_op;
    if ( needsIndex && !program.ResolveInput( node, "Index", RIGVALUE_INT, CRigProgramInstance::LITERALKIND_PLAIN, "0", m_index, problem ) )
        return false;
    if ( AOP_SETNUM == m_op && !program.ResolveInput( node, "Num", RIGVALUE_INT, CRigProgramInstance::LITERALKIND_PLAIN, "0", m_index, problem ) )
        return false;
    const bool needsElement = AOP_ADD == m_op || AOP_INSERT == m_op || AOP_SETATINDEX == m_op || AOP_FIND == m_op;
    if ( needsElement && !program.ResolveInput( node, "Element", elementType, CRigProgramInstance::LITERALKIND_PLAIN, "", m_element, problem ) )
        return false;

    switch ( m_op )
    {
        case AOP_GETNUM:
            m_outIndex = program.ResolveOutput( node, "Num", RIGVALUE_INT );
            break;
        case AOP_GETATINDEX:
            m_result = program.ResolveOutput( node, "Element", elementType );
            break;
        case AOP_ADD:
            program.AliasOutput( node, "Array", m_array );
            m_outIndex = program.ResolveOutput( node, "Index", RIGVALUE_INT );
            break;
        case AOP_FIND:
            m_outIndex = program.ResolveOutput( node, "Index", RIGVALUE_INT );
            m_outSuccess = program.ResolveOutput( node, "Success", RIGVALUE_BOOL );
            break;
        case AOP_CLONE:
            m_result = program.ResolveOutput( node, "Clone", RIGVALUE_ITEM == elementType ? RIGVALUE_ITEMARRAY : RIGVALUE_ARRAY );
            m_result->SetArrayType( elementType );
            m_result->ReserveElements( program.GetItemCount() );
            break;
        default:
            program.AliasOutput( node, "Array", m_array );
            break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsArray::Execute( CRigProgramInstance& /* program */ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    switch ( m_op )
    {
        case AOP_GETNUM:
            m_outIndex->SetInt( static_cast< Int32 >( m_array->GetElementCount() ) );
            return;
        case AOP_GETATINDEX:
        {
            const Int32 index = m_index->GetInt();
            if ( index >= 0 && m_array->GetElement( static_cast< UInt32 >( index ), m_scratch ) )
                m_result->CopyContentFrom( m_scratch );
            else
                m_result->SetType( m_scratch.GetType() );
            return;
        }
        case AOP_ADD:
            m_array->AddElement( *m_element );
            m_outIndex->SetInt( static_cast< Int32 >( m_array->GetElementCount() ) - 1 );
            return;
        case AOP_INSERT:
            m_array->InsertElement( static_cast< UInt32 >( m_index->GetInt() < 0 ? 0 : m_index->GetInt() ), *m_element );
            return;
        case AOP_REMOVE:
            m_array->RemoveElementAt( static_cast< UInt32 >( m_index->GetInt() < 0 ? 0xFFFFFFFF : m_index->GetInt() ) );
            return;
        case AOP_CLONE:
            m_result->CopyContentFrom( *m_array );
            return;
        case AOP_RESET:
            m_array->ClearElements();
            return;
        case AOP_REVERSE:
            m_array->ReverseElements();
            return;
        case AOP_SETNUM:
            m_array->ResizeElements( static_cast< UInt32 >( m_index->GetInt() < 0 ? 0 : m_index->GetInt() ) );
            return;
        case AOP_SETATINDEX:
        {
            const Int32 index = m_index->GetInt();
            if ( index >= 0 )
            {
                if ( static_cast< UInt32 >( index ) >= m_array->GetElementCount() )
                    m_array->ResizeElements( static_cast< UInt32 >( index ) + 1 );
                m_array->SetElement( static_cast< UInt32 >( index ), *m_element );
            }
            return;
        }
        case AOP_FIND:
        {
            const Int32 index = m_array->FindElement( *m_element );
            m_outIndex->SetInt( index );
            m_outSuccess->SetBool( index >= 0 );
            return;
        }
        case AOP_MAKE:
        {
            if ( m_values.empty() )
            {
                m_result->CopyContentFrom( *m_array );
                return;
            }
            m_result->ClearElements();
            for ( size_t i=0; i<m_values.size(); ++i )
                m_result->AddElement( *m_values[ i ] );
            return;
        }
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
