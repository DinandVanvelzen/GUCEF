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

#ifndef GUCEF_ANIMATION_CRIGUNITSARRAY_H
#include "gucefANIMATION_CRigUnitsArray.h"
#define GUCEF_ANIMATION_CRIGUNITSARRAY_H
#endif /* GUCEF_ANIMATION_CRIGUNITSARRAY_H ? */

#include "gucefANIMATION_CRigUnitsLoop.h"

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

enum ELoopOp
{
    LOOPOP_ARRAYITERATOR = 0, LOOPOP_FORLOOPCOUNT, LOOPOP_COLLECTIONLOOP
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsLoop::CRigUnitsLoop( void )
    : CIRigUnit()
    , m_pins()
    , m_op( -1 )
    , m_count( 0 )
    , m_array( GUCEF_NULL )
    , m_element( GUCEF_NULL )
    , m_scratch()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsLoop::~CRigUnitsLoop()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsLoop::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.push_back( "ArrayIterator" );
    names.push_back( "ForLoopCount" );
    names.push_back( "CollectionLoop" );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsLoop::IsIteratorName( const CORE::CString& unitName )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( unitName );
    return name.Equals( "ArrayIterator", false ) || name.Equals( "ForLoopCount", false ) || name.Equals( "CollectionLoop", false );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsLoop::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    m_count = 0;
    const bool isCollection = name.Equals( "CollectionLoop", false );
    if ( name.Equals( "ArrayIterator", false ) || isCollection )
    {
        m_op = isCollection ? LOOPOP_COLLECTIONLOOP : LOOPOP_ARRAYITERATOR;
        const TRigValueType elementType = isCollection ? RIGVALUE_ITEM : CRigUnitsArray::FindElementType( node, program, "Array" );
        m_array = program.ResolveArrayInput( node, isCollection ? "Collection" : "Array", elementType, problem );
        if ( GUCEF_NULL == m_array )
            return false;
        m_scratch.SetType( elementType );
        m_element = program.ResolveOutput( node, isCollection ? "Item" : "Element", elementType );
        return m_pins.BindOutputs( program, node, "Index:int;Count:int;Ratio:float", problem );
    }
    if ( name.Equals( "ForLoopCount", false ) )
    {
        m_op = LOOPOP_FORLOOPCOUNT;
        return m_pins.BindInputs( program, node, "Count:int=1", problem ) &&
               m_pins.BindOutputs( program, node, "Index:int;Count:int;Ratio:float", problem );
    }
    problem = "\"" + node.unit + "\" is not a loop unit";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsLoop::Execute( CRigProgramInstance& /* program */ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( LOOPOP_FORLOOPCOUNT != m_op )
    {
        m_count = m_array->GetElementCount();
        m_pins.Out( 1 ).SetInt( static_cast< Int32 >( m_count ) );
    }
    else
    {
        const Int32 requested = m_pins.In( 0 ).GetInt();
        m_count = requested > 0 ? static_cast< UInt32 >( requested ) : 0;
        m_pins.Out( 1 ).SetInt( static_cast< Int32 >( m_count ) );
    }
    SetLoopIteration( 0, m_count );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsLoop::IsLoopIterator( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigUnitsLoop::GetLoopCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_count;
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsLoop::SetLoopIteration( UInt32 index, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float64 ratio = count > 1 ? static_cast< Float64 >( index ) / static_cast< Float64 >( count - 1 ) : 0.0;
    if ( LOOPOP_FORLOOPCOUNT != m_op )
    {
        if ( m_array->GetElement( index, m_scratch ) )
            m_element->CopyContentFrom( m_scratch );
        else
            m_element->SetType( m_scratch.GetType() );
    }
    m_pins.Out( 0 ).SetInt( static_cast< Int32 >( index ) );
    m_pins.Out( 2 ).SetNumber( ratio );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
