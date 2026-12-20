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

#include "gucefBEHAVETREE_CBehaveSourceField.h"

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

CBehaveSourceField::CBehaveSourceField( void )
    : m_name()
    , m_sourceType()
    , m_value()
    , m_keyName()
    , m_hasData( false )
    , m_data()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveSourceField::CBehaveSourceField( const CString& name, const CString& sourceType, const CORE::CVariant& value )
    : m_name( name )
    , m_sourceType( sourceType )
    , m_value( value )
    , m_keyName()
    , m_hasData( false )
    , m_data()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveSourceField::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveSourceField::GetSourceType( void ) const
{GUCEF_TRACE;

    return m_sourceType;
}

/*-------------------------------------------------------------------------*/

const CORE::CVariant&
CBehaveSourceField::GetValue( void ) const
{GUCEF_TRACE;

    return m_value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveSourceField::GetKeyName( void ) const
{GUCEF_TRACE;

    return m_keyName;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveSourceField::HasData( void ) const
{GUCEF_TRACE;

    return m_hasData;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CBehaveSourceField::GetData( void ) const
{GUCEF_TRACE;

    return m_data;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceField::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceField::SetSourceType( const CString& sourceType )
{GUCEF_TRACE;

    m_sourceType = sourceType;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveSourceField::HasValue( void ) const
{GUCEF_TRACE;

    return m_value.IsInitialized() && !m_value.IsNIL() && !m_value.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceField::SetValue( const CORE::CVariant& value )
{GUCEF_TRACE;

    m_value = value;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceField::SetKeyName( const CString& keyName )
{GUCEF_TRACE;

    m_keyName = keyName;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceField::SetData( const CORE::CDataNode& data )
{GUCEF_TRACE;

    m_data = data;
    m_data.SetName( m_name );
    m_hasData = true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
