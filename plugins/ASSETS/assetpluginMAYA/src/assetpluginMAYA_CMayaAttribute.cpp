/*
 *  assetpluginMAYA: CMayaAttribute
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

#include "assetpluginMAYA_CMayaAttribute.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaAttribute::CMayaAttribute( void )
    : m_type()
    , m_components( 1 )
    , m_elements( 0 )
    , m_numbers()
    , m_strings()
    , m_tokens()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaAttribute::~CMayaAttribute()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString& CMayaAttribute::GetType( void ) const {GUCEF_TRACE; return m_type; }
void CMayaAttribute::SetType( const CORE::CString& type ) {GUCEF_TRACE; m_type = type; }
UInt32 CMayaAttribute::GetComponentCount( void ) const {GUCEF_TRACE; return m_components; }
UInt32 CMayaAttribute::GetElementCount( void ) const {GUCEF_TRACE; return m_elements; }
const GUCEF::vector< Float64 >& CMayaAttribute::GetNumbers( void ) const {GUCEF_TRACE; return m_numbers; }
const CORE::CString::StringVector& CMayaAttribute::GetStrings( void ) const {GUCEF_TRACE; return m_strings; }
const CORE::CString::StringVector& CMayaAttribute::GetTokens( void ) const {GUCEF_TRACE; return m_tokens; }
void CMayaAttribute::SetStrings( const CORE::CString::StringVector& strings ) {GUCEF_TRACE; m_strings = strings; }
void CMayaAttribute::SetTokens( const CORE::CString::StringVector& tokens ) {GUCEF_TRACE; m_tokens = tokens; }

/*-------------------------------------------------------------------------*/

void
CMayaAttribute::SetNumbers( UInt32 first, UInt32 count, UInt32 components, const GUCEF::vector< Float64 >& numbers )
{GUCEF_TRACE;

    if ( 0 == components )
        components = 1;
    if ( m_elements > 0 && components != m_components )
    {
        // a value of other components than the stored ones replaces them
        m_numbers.clear();
        m_elements = 0;
    }
    m_components = components;
    const UInt32 end = first + count;
    if ( end > m_elements )
    {
        m_elements = end;
        m_numbers.resize( (size_t) end * components, 0.0 );
    }
    const size_t available = numbers.size() / components;
    for ( UInt32 e=0; e<count && e<available; ++e )
        for ( UInt32 c=0; c<components; ++c )
            m_numbers[ (size_t) ( first + e ) * components + c ] = numbers[ (size_t) e * components + c ];
}

/*-------------------------------------------------------------------------*/

Float64
CMayaAttribute::GetNumber( UInt32 element, UInt32 component, Float64 fallback ) const
{GUCEF_TRACE;

    if ( element >= m_elements || component >= m_components )
        return fallback;
    return m_numbers[ (size_t) element * m_components + component ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
