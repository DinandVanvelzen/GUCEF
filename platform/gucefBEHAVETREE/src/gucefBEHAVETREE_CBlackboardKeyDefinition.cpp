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


#include "gucefBEHAVETREE_CBlackboardKeyDefinition.h"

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

CBlackboardKeyDefinition::CBlackboardKeyDefinition( void )
    : m_name()
    , m_keyType( BLACKBOARDKEYTYPE_OBJECT )
    , m_baseClass()
    , m_enumName()
    , m_isInstanceSynced( false )
    , m_initialValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlackboardKeyDefinition::CBlackboardKeyDefinition( const CString& name, const TBlackboardKeyType keyType )
    : m_name( name )
    , m_keyType( keyType )
    , m_baseClass()
    , m_enumName()
    , m_isInstanceSynced( false )
    , m_initialValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardKeyDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardKeyDefinition::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

TBlackboardKeyType
CBlackboardKeyDefinition::GetKeyType( void ) const
{GUCEF_TRACE;

    return m_keyType;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardKeyDefinition::SetKeyType( const TBlackboardKeyType keyType )
{GUCEF_TRACE;

    m_keyType = keyType;
}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardKeyDefinition::GetBaseClass( void ) const
{GUCEF_TRACE;

    return m_baseClass;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardKeyDefinition::SetBaseClass( const CString& baseClass )
{GUCEF_TRACE;

    m_baseClass = baseClass;
}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardKeyDefinition::GetEnumName( void ) const
{GUCEF_TRACE;

    return m_enumName;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardKeyDefinition::SetEnumName( const CString& enumName )
{GUCEF_TRACE;

    m_enumName = enumName;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardKeyDefinition::IsInstanceSynced( void ) const
{GUCEF_TRACE;

    return m_isInstanceSynced;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardKeyDefinition::SetInstanceSynced( const bool isInstanceSynced )
{GUCEF_TRACE;

    m_isInstanceSynced = isInstanceSynced;
}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardKeyDefinition::GetInitialValue( void ) const
{GUCEF_TRACE;

    return m_initialValue;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardKeyDefinition::SetInitialValue( const CString& initialValue )
{GUCEF_TRACE;

    m_initialValue = initialValue;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardKeyDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return node.SetAttribute( "name", m_name ) &&
           node.SetAttribute( "type", CBehaveEnumNames::ToString( m_keyType ) ) &&
           CBehaveConfigSupport::WriteString( node, "baseClass", m_baseClass ) &&
           CBehaveConfigSupport::WriteString( node, "enumName", m_enumName ) &&
           CBehaveConfigSupport::WriteBool( node, "instanceSynced", m_isInstanceSynced, false ) &&
           CBehaveConfigSupport::WriteString( node, "initialValue", m_initialValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardKeyDefinition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CString name = CBehaveConfigSupport::ReadString( node, "name" );
    if ( name.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BlackboardKeyDefinition: a key has no name" );
        return false;
    }
    const CString typeName = CBehaveConfigSupport::ReadString( node, "type" );
    TBlackboardKeyType keyType = BLACKBOARDKEYTYPE_OBJECT;
    if ( !CBehaveEnumNames::FromString( typeName, keyType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BlackboardKeyDefinition: the key \"" << name << "\" has the unknown type \"" << typeName << "\"" );
        return false;
    }

    m_name = name;
    m_keyType = keyType;
    m_baseClass = CBehaveConfigSupport::ReadString( node, "baseClass" );
    m_enumName = CBehaveConfigSupport::ReadString( node, "enumName" );
    m_isInstanceSynced = CBehaveConfigSupport::ReadBool( node, "instanceSynced", false );
    m_initialValue = CBehaveConfigSupport::ReadString( node, "initialValue" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardKeyDefinition::operator==( const CBlackboardKeyDefinition& other ) const
{GUCEF_TRACE;

    return m_name == other.m_name && m_keyType == other.m_keyType && m_baseClass == other.m_baseClass &&
           m_enumName == other.m_enumName && m_isInstanceSynced == other.m_isInstanceSynced &&
           m_initialValue == other.m_initialValue;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardKeyDefinition::operator!=( const CBlackboardKeyDefinition& other ) const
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
