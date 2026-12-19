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


#include "gucefBEHAVETREE_CEnvQueryFloatValue.h"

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

CEnvQueryFloatValue::CEnvQueryFloatValue( void )
    : m_value( 0.0f )
    , m_parameterName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvQueryFloatValue::CEnvQueryFloatValue( const Float32 value )
    : m_value( value )
    , m_parameterName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvQueryFloatValue::CEnvQueryFloatValue( const Float32 value, const CString& parameterName )
    : m_value( value )
    , m_parameterName( parameterName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryFloatValue::GetValue( void ) const
{GUCEF_TRACE;

    return m_value;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryFloatValue::SetValue( const Float32 value )
{GUCEF_TRACE;

    m_value = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CEnvQueryFloatValue::GetParameterName( void ) const
{GUCEF_TRACE;

    return m_parameterName;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryFloatValue::SetParameterName( const CString& parameterName )
{GUCEF_TRACE;

    m_parameterName = parameterName;
}

/*-------------------------------------------------------------------------*/

Float32
CEnvQueryFloatValue::Resolve( const TParameterMap& parameters ) const
{GUCEF_TRACE;

    if ( !m_parameterName.IsNULLOrEmpty() )
    {
        TParameterMap::const_iterator i = parameters.find( m_parameterName );
        if ( i != parameters.end() )
            return (*i).second;
    }
    return m_value;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryFloatValue::Write( CORE::CDataNode& node, const char* name, const Float32 defaultValue ) const
{GUCEF_TRACE;

    return CBehaveConfigSupport::WriteFloat( node, name, m_value, defaultValue ) &&
           CBehaveConfigSupport::WriteString( node, ( CString( name ) + "Param" ).C_String(), m_parameterName );
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryFloatValue::Read( const CORE::CDataNode& node, const char* name, const Float32 defaultValue )
{GUCEF_TRACE;

    m_value = CBehaveConfigSupport::ReadFloat( node, name, defaultValue );
    m_parameterName = CBehaveConfigSupport::ReadString( node, ( CString( name ) + "Param" ).C_String() );
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryFloatValue::operator==( const CEnvQueryFloatValue& other ) const
{GUCEF_TRACE;

    return m_value == other.m_value && m_parameterName == other.m_parameterName;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryFloatValue::operator!=( const CEnvQueryFloatValue& other ) const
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
