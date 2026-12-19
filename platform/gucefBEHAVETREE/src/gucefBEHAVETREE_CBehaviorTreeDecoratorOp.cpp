/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */


#include "gucefBEHAVETREE_CBehaviorTreeDecoratorOp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorOp::CBehaviorTreeDecoratorOp( void )
    : m_operation( BTDECORATORLOGIC_TEST )
    , m_number( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaviorTreeDecoratorOp::CBehaviorTreeDecoratorOp( const TBehaviorTreeDecoratorLogic operation, const UInt32 number )
    : m_operation( operation )
    , m_number( number )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TBehaviorTreeDecoratorLogic
CBehaviorTreeDecoratorOp::GetOperation( void ) const
{GUCEF_TRACE;

    return m_operation;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorOp::SetOperation( const TBehaviorTreeDecoratorLogic value )
{GUCEF_TRACE;

    m_operation = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaviorTreeDecoratorOp::GetNumber( void ) const
{GUCEF_TRACE;

    return m_number;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeDecoratorOp::SetNumber( const UInt32 value )
{GUCEF_TRACE;

    m_number = value;
}

/*-------------------------------------------------------------------------*/


bool
CBehaviorTreeDecoratorOp::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return node.SetAttribute( "operation", CBehaveEnumNames::ToString( m_operation ) ) &&
           CBehaveConfigSupport::WriteUInt32( node, "number", m_number, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorOp::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CString operationName = CBehaveConfigSupport::ReadString( node, "operation" );
    TBehaviorTreeDecoratorLogic operation = BTDECORATORLOGIC_TEST;
    if ( !CBehaveEnumNames::FromString( operationName, operation ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeDecoratorOp: the operation \"" << operationName << "\" is not known" );
        return false;
    }
    m_operation = operation;
    m_number = CBehaveConfigSupport::ReadUInt32( node, "number", 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorOp::operator==( const CBehaviorTreeDecoratorOp& other ) const
{GUCEF_TRACE;

    return m_operation == other.m_operation && m_number == other.m_number;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeDecoratorOp::operator!=( const CBehaviorTreeDecoratorOp& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
