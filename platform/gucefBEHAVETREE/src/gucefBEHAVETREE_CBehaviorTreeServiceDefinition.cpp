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

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */


#include "gucefBEHAVETREE_CBehaviorTreeServiceDefinition.h"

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

CBehaviorTreeServiceDefinition::CBehaviorTreeServiceDefinition( void )
    : m_className()
    , m_name()
    , m_interval( 0.5f )
    , m_randomDeviation( 0.1f )
    , m_parameters( CString( "parameters" ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeServiceDefinition::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeServiceDefinition::SetClassName( const CString& value )
{GUCEF_TRACE;

    m_className = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaviorTreeServiceDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeServiceDefinition::SetName( const CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaviorTreeServiceDefinition::GetInterval( void ) const
{GUCEF_TRACE;

    return m_interval;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeServiceDefinition::SetInterval( const Float32 value )
{GUCEF_TRACE;

    m_interval = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaviorTreeServiceDefinition::GetRandomDeviation( void ) const
{GUCEF_TRACE;

    return m_randomDeviation;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeServiceDefinition::SetRandomDeviation( const Float32 value )
{GUCEF_TRACE;

    m_randomDeviation = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CBehaviorTreeServiceDefinition::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeServiceDefinition::SetParameters( const CORE::CDataNode& value )
{GUCEF_TRACE;

    m_parameters = value;
}

/*-------------------------------------------------------------------------*/


bool
CBehaviorTreeServiceDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return CBehaveConfigSupport::WriteString( node, "class", m_className ) &&
           CBehaveConfigSupport::WriteString( node, "name", m_name ) &&
           CBehaveConfigSupport::WriteFloat( node, "interval", m_interval, 0.5f ) &&
           CBehaveConfigSupport::WriteFloat( node, "randomDeviation", m_randomDeviation, 0.1f ) &&
           CBehaveConfigSupport::WriteTree( node, "parameters", m_parameters );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeServiceDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_className = CBehaveConfigSupport::ReadString( node, "class" );
    m_name = CBehaveConfigSupport::ReadString( node, "name" );
    m_interval = CBehaveConfigSupport::ReadFloat( node, "interval", 0.5f );
    m_randomDeviation = CBehaveConfigSupport::ReadFloat( node, "randomDeviation", 0.1f );
    CBehaveConfigSupport::ReadTree( node, "parameters", m_parameters );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeServiceDefinition::operator==( const CBehaviorTreeServiceDefinition& other ) const
{GUCEF_TRACE;

    return m_className == other.m_className && m_name == other.m_name && m_interval == other.m_interval &&
           m_randomDeviation == other.m_randomDeviation && m_parameters == other.m_parameters;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeServiceDefinition::operator!=( const CBehaviorTreeServiceDefinition& other ) const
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
