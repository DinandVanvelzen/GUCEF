/*
 *  assetpluginMAYA: CMayaStatementReader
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

#include "assetpluginMAYA_CMayaStatementReader.h"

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

CMayaStatementReader::CMayaStatementReader( const char* text, UInt64 size )
    : m_text( text )
    , m_size( size )
    , m_position( 0 )
    , m_sawStatement( false )
    , m_terminated( true )
    , m_firstComment()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaStatementReader::~CMayaStatementReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString& CMayaStatementReader::GetFirstComment( void ) const {GUCEF_TRACE; return m_firstComment; }
bool CMayaStatementReader::IsTerminated( void ) const {GUCEF_TRACE; return m_terminated; }

/*-------------------------------------------------------------------------*/

bool
CMayaStatementReader::Next( CMayaStatement& statement )
{GUCEF_TRACE;

    statement.Clear();
    while ( m_position < m_size )
    {
        const char c = m_text[ m_position ];
        if ( ' ' == c || '\t' == c || '\r' == c || '\n' == c )
        {
            ++m_position;
        }
        else if ( ';' == c )
        {
            ++m_position;
            if ( statement.GetCount() > 0 )
            {
                m_sawStatement = true;
                m_terminated = true;
                return true;
            }
        }
        else if ( '/' == c && m_position + 1 < m_size && '/' == m_text[ m_position + 1 ] )
        {
            const UInt64 start = m_position + 2;
            while ( m_position < m_size && '\n' != m_text[ m_position ] )
                ++m_position;
            if ( !m_sawStatement && 0 == statement.GetCount() && m_firstComment.IsNULLOrEmpty() )
                m_firstComment = CORE::CString( m_text + start, (UInt32) ( m_position - start ) );
        }
        else if ( '/' == c && m_position + 1 < m_size && '*' == m_text[ m_position + 1 ] )
        {
            m_position += 2;
            while ( m_position + 1 < m_size && !( '*' == m_text[ m_position ] && '/' == m_text[ m_position + 1 ] ) )
                ++m_position;
            m_position = m_position + 2 < m_size ? m_position + 2 : m_size;
        }
        else if ( '"' == c )
        {
            CORE::CString text;
            ++m_position;
            while ( m_position < m_size && '"' != m_text[ m_position ] )
            {
                char value = m_text[ m_position ];
                if ( '\\' == value && m_position + 1 < m_size )
                {
                    ++m_position;
                    value = m_text[ m_position ];
                    if ( 'n' == value ) value = '\n';
                    else if ( 't' == value ) value = '\t';
                    else if ( 'r' == value ) value = '\r';
                }
                text += value;
                ++m_position;
            }
            ++m_position;
            statement.Add( text, true );
        }
        else
        {
            const UInt64 start = m_position;
            while ( m_position < m_size )
            {
                const char t = m_text[ m_position ];
                if ( ' ' == t || '\t' == t || '\r' == t || '\n' == t || ';' == t || '"' == t )
                    break;
                ++m_position;
            }
            statement.Add( CORE::CString( m_text + start, (UInt32) ( m_position - start ) ), false );
        }
    }
    if ( statement.GetCount() > 0 )
    {
        m_sawStatement = true;
        m_terminated = false;
        return true;
    }
    return false;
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
