/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include "assetpluginUSD_CUsdSpec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdSpec::CUsdSpec( void )
    : m_specType( SPECTYPE_UNKNOWN )
    , m_fieldNames()
    , m_fieldValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdSpec::ESpecType
CUsdSpec::GetSpecType( void ) const
{GUCEF_TRACE;

    return m_specType;
}

/*-------------------------------------------------------------------------*/

void
CUsdSpec::SetSpecType( ESpecType specType )
{GUCEF_TRACE;

    m_specType = specType;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdSpec::GetFieldCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_fieldNames.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdSpec::GetFieldName( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_fieldNames.size() ? m_fieldNames[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CUsdValue&
CUsdSpec::GetFieldValue( UInt32 index ) const
{GUCEF_TRACE;

    static const CUsdValue empty;
    return index < m_fieldValues.size() ? m_fieldValues[ index ] : empty;
}

/*-------------------------------------------------------------------------*/

bool
CUsdSpec::HasField( const CORE::CString& name ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindField( name );
}

/*-------------------------------------------------------------------------*/

const CUsdValue*
CUsdSpec::FindField( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_fieldNames.size(); ++i )
        if ( m_fieldNames[ i ] == name )
            return &m_fieldValues[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CUsdSpec::SetField( const CORE::CString& name, const CUsdValue& value )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_fieldNames.size(); ++i )
    {
        if ( m_fieldNames[ i ] == name )
        {
            m_fieldValues[ i ] = value;
            return;
        }
    }
    m_fieldNames.push_back( name );
    m_fieldValues.push_back( value );
}

/*-------------------------------------------------------------------------*/

bool
CUsdSpec::operator==( const CUsdSpec& other ) const
{GUCEF_TRACE;

    if ( m_specType != other.m_specType || m_fieldNames.size() != other.m_fieldNames.size() )
        return false;
    // the same fields with the same values, whatever their order
    for ( size_t i=0; i<m_fieldNames.size(); ++i )
    {
        const CUsdValue* found = other.FindField( m_fieldNames[ i ] );
        if ( GUCEF_NULL == found || !( *found == m_fieldValues[ i ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
