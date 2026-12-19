/*
 *  assetpluginMAYA: CMayaStatement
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

#include "assetpluginMAYA_CMayaStatement.h"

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

CMayaStatement::CMayaStatement( void )
    : m_texts()
    , m_quoted()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaStatement::~CMayaStatement()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void CMayaStatement::Clear( void ) {GUCEF_TRACE; m_texts.clear(); m_quoted.clear(); }
void CMayaStatement::Add( const CORE::CString& text, bool quoted ) {GUCEF_TRACE; m_texts.push_back( text ); m_quoted.push_back( quoted ); }
UInt32 CMayaStatement::GetCount( void ) const {GUCEF_TRACE; return (UInt32) m_texts.size(); }
const CORE::CString& CMayaStatement::GetText( UInt32 index ) const {GUCEF_TRACE; return m_texts[ index ]; }
bool CMayaStatement::IsQuoted( UInt32 index ) const {GUCEF_TRACE; return m_quoted[ index ]; }

/*-------------------------------------------------------------------------*/

bool
CMayaStatement::IsFlag( UInt32 index ) const
{GUCEF_TRACE;

    if ( m_quoted[ index ] || m_texts[ index ].ByteSize() < 3 )
        return false;
    const char* chars = m_texts[ index ].C_String();
    const char second = chars[ 1 ];
    return '-' == chars[ 0 ] && ( ( second >= 'a' && second <= 'z' ) || ( second >= 'A' && second <= 'Z' ) );
}

/*-------------------------------------------------------------------------*/

Int32
CMayaStatement::FindFlag( const char* name, const char* alternative ) const
{GUCEF_TRACE;

    for ( UInt32 t=1; t<m_texts.size(); ++t )
    {
        if ( !IsFlag( t ) )
            continue;
        const char* chars = m_texts[ t ].C_String() + 1;
        if ( 0 == strcmp( chars, name ) || ( GUCEF_NULL != alternative && 0 == strcmp( chars, alternative ) ) )
            return (Int32) t;
    }
    return -1;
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
