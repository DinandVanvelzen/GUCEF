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

#include "dvcppstringutils.h"

#include "assetpluginUSD_CUsdTextTokenStream.h"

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

CUsdTextTokenStream::CUsdTextTokenStream( CUsdTextTokenizer& tokenizer )
    : m_tokenizer( tokenizer )
    , m_lookCount( 0 )
    , m_end()
    , m_failed( false )
    , m_error()
    , m_nesting( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::Fill( UInt32 count )
{GUCEF_TRACE;

    while ( m_lookCount < count )
    {
        if ( m_failed || !m_tokenizer.Next( m_look[ m_lookCount ] ) )
        {
            if ( !m_failed )
            {
                m_failed = true;
                m_error = m_tokenizer.GetError();
            }
            return false;
        }
        ++m_lookCount;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CUsdTextToken&
CUsdTextTokenStream::Peek( UInt32 ahead )
{GUCEF_TRACE;

    if ( ahead > 3 || !Fill( ahead + 1 ) )
        return m_end;
    return m_look[ ahead ];
}

/*-------------------------------------------------------------------------*/

void
CUsdTextTokenStream::Take( void )
{GUCEF_TRACE;

    if ( !Fill( 1 ) )
        return;
    for ( UInt32 i=1; i<m_lookCount; ++i )
        m_look[ i - 1 ] = m_look[ i ];
    --m_lookCount;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::AcceptPunctuation( char character )
{GUCEF_TRACE;

    if ( Peek().IsPunctuation( character ) )
    {
        Take();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    if ( !m_failed )
    {
        m_failed = true;
        const UInt32 line = m_lookCount > 0 ? m_look[ 0 ].GetLine() : m_tokenizer.GetLine();
        m_error = "Line " + CORE::UInt32ToString( line ) + ": " + message;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::ExpectPunctuation( char character )
{GUCEF_TRACE;

    if ( AcceptPunctuation( character ) )
        return true;
    return Fail( CORE::CString( "Expected '" ) + CORE::CString( &character, 1 ) + "' but found " + Peek().Describe() );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::ExpectIdentifier( const char* text )
{GUCEF_TRACE;

    if ( Peek().IsIdentifier( text ) )
    {
        Take();
        return true;
    }
    return Fail( CORE::CString( "Expected '" ) + text + "' but found " + Peek().Describe() );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::TakeIdentifier( CORE::CString& text )
{GUCEF_TRACE;

    const CUsdTextToken& token = Peek();
    if ( CUsdTextToken::TYPE_IDENTIFIER != token.GetType() )
        return Fail( "Expected a name but found " + token.Describe() );
    text = token.GetText();
    Take();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::TakeString( CORE::CString& text )
{GUCEF_TRACE;

    const CUsdTextToken& token = Peek();
    if ( CUsdTextToken::TYPE_STRING != token.GetType() )
        return Fail( "Expected a string but found " + token.Describe() );
    text = token.GetText();
    Take();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::TakeNumber( CORE::CString& text )
{GUCEF_TRACE;

    const CUsdTextToken& token = Peek();
    if ( CUsdTextToken::TYPE_NUMBER != token.GetType() )
        return Fail( "Expected a number but found " + token.Describe() );
    text = token.GetText();
    Take();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::HasFailed( void ) const
{GUCEF_TRACE;

    return m_failed;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdTextTokenStream::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenStream::EnterNesting( void )
{GUCEF_TRACE;

    if ( m_nesting >= MaxNesting )
        return Fail( "Values and prims are nested too deep" );
    ++m_nesting;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdTextTokenStream::LeaveNesting( void )
{GUCEF_TRACE;

    if ( m_nesting > 0 )
        --m_nesting;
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
