/*
 *  ProjectGenNuGetPackages: ProjectGen plugin which provides packages from NuGet v3 package feeds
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "ProjectGenNuGetPackages_CJsonValue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace NUGETPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CJsonValue g_nullValue;
static const std::string g_emptyString;
static const CJsonValue::TArray g_emptyArray;
static const CJsonValue::TObject g_emptyObject;

/*-------------------------------------------------------------------------*/

/** Recursive descent parser, a friend of CJsonValue */
class CJsonParser
{
    public:

    CJsonParser( const std::string& text )
        : m_text( text )
        , m_pos( 0 )
    {GUCEF_TRACE;
    }

    bool ParseDocument( CJsonValue& result )
    {GUCEF_TRACE;

        // a UTF-8 byte order mark is not part of the JSON text
        if ( m_text.size() >= 3 && (unsigned char) m_text[ 0 ] == 0xEF && (unsigned char) m_text[ 1 ] == 0xBB && (unsigned char) m_text[ 2 ] == 0xBF )
            m_pos = 3;
        if ( !ParseValue( result, 0 ) )
            return false;
        SkipWhitespace();
        return m_pos == m_text.size();
    }

    private:

    void SkipWhitespace( void )
    {GUCEF_TRACE;

        while ( m_pos < m_text.size() )
        {
            const char c = m_text[ m_pos ];
            if ( c != ' ' && c != '\t' && c != '\n' && c != '\r' )
                break;
            ++m_pos;
        }
    }

    bool ParseLiteral( const char* literal )
    {GUCEF_TRACE;

        size_t i = 0;
        while ( literal[ i ] != '\0' )
        {
            if ( m_pos + i >= m_text.size() || m_text[ m_pos + i ] != literal[ i ] )
                return false;
            ++i;
        }
        m_pos += i;
        return true;
    }

    static void AppendUtf8( std::string& out, unsigned long codePoint )
    {GUCEF_TRACE;

        if ( codePoint < 0x80 )
            out += (char) codePoint;
        else
        if ( codePoint < 0x800 )
        {
            out += (char) ( 0xC0 | ( codePoint >> 6 ) );
            out += (char) ( 0x80 | ( codePoint & 0x3F ) );
        }
        else
        if ( codePoint < 0x10000 )
        {
            out += (char) ( 0xE0 | ( codePoint >> 12 ) );
            out += (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) );
            out += (char) ( 0x80 | ( codePoint & 0x3F ) );
        }
        else
        {
            out += (char) ( 0xF0 | ( codePoint >> 18 ) );
            out += (char) ( 0x80 | ( ( codePoint >> 12 ) & 0x3F ) );
            out += (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) );
            out += (char) ( 0x80 | ( codePoint & 0x3F ) );
        }
    }

    bool ParseHex4( unsigned long& value )
    {GUCEF_TRACE;

        if ( m_pos + 4 > m_text.size() )
            return false;
        value = 0;
        for ( size_t i=0; i<4; ++i )
        {
            const char c = m_text[ m_pos + i ];
            value <<= 4;
            if ( c >= '0' && c <= '9' )
                value |= (unsigned long) ( c - '0' );
            else
            if ( c >= 'a' && c <= 'f' )
                value |= (unsigned long) ( c - 'a' + 10 );
            else
            if ( c >= 'A' && c <= 'F' )
                value |= (unsigned long) ( c - 'A' + 10 );
            else
                return false;
        }
        m_pos += 4;
        return true;
    }

    bool ParseString( std::string& result )
    {GUCEF_TRACE;

        if ( m_pos >= m_text.size() || m_text[ m_pos ] != '"' )
            return false;
        ++m_pos;
        result.clear();
        while ( m_pos < m_text.size() )
        {
            const char c = m_text[ m_pos++ ];
            if ( c == '"' )
                return true;
            if ( (unsigned char) c < 0x20 )
                return false;
            if ( c != '\\' )
            {
                result += c;
                continue;
            }
            if ( m_pos >= m_text.size() )
                return false;
            const char escaped = m_text[ m_pos++ ];
            switch ( escaped )
            {
                case '"': result += '"'; break;
                case '\\': result += '\\'; break;
                case '/': result += '/'; break;
                case 'b': result += '\b'; break;
                case 'f': result += '\f'; break;
                case 'n': result += '\n'; break;
                case 'r': result += '\r'; break;
                case 't': result += '\t'; break;
                case 'u':
                {
                    unsigned long codePoint = 0;
                    if ( !ParseHex4( codePoint ) )
                        return false;
                    if ( codePoint >= 0xD800 && codePoint < 0xDC00 )
                    {
                        unsigned long low = 0;
                        if ( !ParseLiteral( "\\u" ) || !ParseHex4( low ) || low < 0xDC00 || low > 0xDFFF )
                            return false;
                        codePoint = 0x10000 + ( ( codePoint - 0xD800 ) << 10 ) + ( low - 0xDC00 );
                    }
                    else
                    if ( codePoint >= 0xDC00 && codePoint <= 0xDFFF )
                        return false;
                    AppendUtf8( result, codePoint );
                    break;
                }
                default: return false;
            }
        }
        return false;
    }

    bool ParseNumber( std::string& result )
    {GUCEF_TRACE;

        const size_t start = m_pos;
        if ( m_pos < m_text.size() && m_text[ m_pos ] == '-' )
            ++m_pos;
        size_t digits = 0;
        while ( m_pos < m_text.size() && m_text[ m_pos ] >= '0' && m_text[ m_pos ] <= '9' ) { ++m_pos; ++digits; }
        if ( 0 == digits )
            return false;
        if ( m_pos < m_text.size() && m_text[ m_pos ] == '.' )
        {
            ++m_pos;
            digits = 0;
            while ( m_pos < m_text.size() && m_text[ m_pos ] >= '0' && m_text[ m_pos ] <= '9' ) { ++m_pos; ++digits; }
            if ( 0 == digits )
                return false;
        }
        if ( m_pos < m_text.size() && ( m_text[ m_pos ] == 'e' || m_text[ m_pos ] == 'E' ) )
        {
            ++m_pos;
            if ( m_pos < m_text.size() && ( m_text[ m_pos ] == '+' || m_text[ m_pos ] == '-' ) )
                ++m_pos;
            digits = 0;
            while ( m_pos < m_text.size() && m_text[ m_pos ] >= '0' && m_text[ m_pos ] <= '9' ) { ++m_pos; ++digits; }
            if ( 0 == digits )
                return false;
        }
        result = m_text.substr( start, m_pos - start );
        return true;
    }

    bool ParseValue( CJsonValue& result, unsigned int depth )
    {GUCEF_TRACE;

        if ( depth > 64 )
            return false;
        SkipWhitespace();
        if ( m_pos >= m_text.size() )
            return false;

        const char c = m_text[ m_pos ];
        if ( c == '{' )
        {
            ++m_pos;
            result.m_type = CJsonValue::TYPE_OBJECT;
            SkipWhitespace();
            if ( m_pos < m_text.size() && m_text[ m_pos ] == '}' )
            {
                ++m_pos;
                return true;
            }
            while ( true )
            {
                SkipWhitespace();
                std::string name;
                if ( !ParseString( name ) )
                    return false;
                SkipWhitespace();
                if ( m_pos >= m_text.size() || m_text[ m_pos++ ] != ':' )
                    return false;
                CJsonValue member;
                if ( !ParseValue( member, depth+1 ) )
                    return false;
                result.m_members[ name ] = member;
                SkipWhitespace();
                if ( m_pos >= m_text.size() )
                    return false;
                const char separator = m_text[ m_pos++ ];
                if ( separator == '}' )
                    return true;
                if ( separator != ',' )
                    return false;
            }
        }
        if ( c == '[' )
        {
            ++m_pos;
            result.m_type = CJsonValue::TYPE_ARRAY;
            SkipWhitespace();
            if ( m_pos < m_text.size() && m_text[ m_pos ] == ']' )
            {
                ++m_pos;
                return true;
            }
            while ( true )
            {
                CJsonValue item;
                if ( !ParseValue( item, depth+1 ) )
                    return false;
                result.m_items.push_back( item );
                SkipWhitespace();
                if ( m_pos >= m_text.size() )
                    return false;
                const char separator = m_text[ m_pos++ ];
                if ( separator == ']' )
                    return true;
                if ( separator != ',' )
                    return false;
            }
        }
        if ( c == '"' )
        {
            result.m_type = CJsonValue::TYPE_STRING;
            return ParseString( result.m_text );
        }
        if ( c == 't' )
        {
            result.m_type = CJsonValue::TYPE_BOOL;
            result.m_bool = true;
            result.m_text = "true";
            return ParseLiteral( "true" );
        }
        if ( c == 'f' )
        {
            result.m_type = CJsonValue::TYPE_BOOL;
            result.m_bool = false;
            result.m_text = "false";
            return ParseLiteral( "false" );
        }
        if ( c == 'n' )
        {
            result.m_type = CJsonValue::TYPE_NULL;
            return ParseLiteral( "null" );
        }
        result.m_type = CJsonValue::TYPE_NUMBER;
        return ParseNumber( result.m_text );
    }

    const std::string& m_text;
    size_t m_pos;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CJsonValue::CJsonValue( void )
    : m_type( TYPE_NULL )
    , m_bool( false )
    , m_text()
    , m_items()
    , m_members()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CJsonValue::Parse( const std::string& text, CJsonValue& result )
{GUCEF_TRACE;

    CJsonValue parsed;
    CJsonParser parser( text );
    if ( !parser.ParseDocument( parsed ) )
        return false;
    result = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CJsonValue::EType
CJsonValue::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

bool
CJsonValue::IsNull( void ) const
{GUCEF_TRACE;

    return TYPE_NULL == m_type;
}

/*-------------------------------------------------------------------------*/

const std::string&
CJsonValue::AsString( void ) const
{GUCEF_TRACE;

    if ( TYPE_STRING == m_type || TYPE_NUMBER == m_type || TYPE_BOOL == m_type )
        return m_text;
    return g_emptyString;
}

/*-------------------------------------------------------------------------*/

bool
CJsonValue::AsBool( void ) const
{GUCEF_TRACE;

    return TYPE_BOOL == m_type && m_bool;
}

/*-------------------------------------------------------------------------*/

const CJsonValue::TArray&
CJsonValue::Items( void ) const
{GUCEF_TRACE;

    return TYPE_ARRAY == m_type ? m_items : g_emptyArray;
}

/*-------------------------------------------------------------------------*/

const CJsonValue::TObject&
CJsonValue::Members( void ) const
{GUCEF_TRACE;

    return TYPE_OBJECT == m_type ? m_members : g_emptyObject;
}

/*-------------------------------------------------------------------------*/

const CJsonValue&
CJsonValue::Get( const std::string& name ) const
{GUCEF_TRACE;

    if ( TYPE_OBJECT == m_type )
    {
        TObject::const_iterator i = m_members.find( name );
        if ( i != m_members.end() )
            return (*i).second;
    }
    return g_nullValue;
}

/*-------------------------------------------------------------------------*/

const CJsonValue&
CJsonValue::GetIgnoreCase( const std::string& name ) const
{GUCEF_TRACE;

    if ( TYPE_OBJECT == m_type )
    {
        TObject::const_iterator i = m_members.begin();
        while ( i != m_members.end() )
        {
            const std::string& candidate = (*i).first;
            if ( candidate.size() == name.size() )
            {
                bool equal = true;
                for ( size_t c=0; c<candidate.size() && equal; ++c )
                {
                    char a = candidate[ c ], b = name[ c ];
                    if ( a >= 'A' && a <= 'Z' ) a = (char) ( a - 'A' + 'a' );
                    if ( b >= 'A' && b <= 'Z' ) b = (char) ( b - 'A' + 'a' );
                    equal = a == b;
                }
                if ( equal )
                    return (*i).second;
            }
            ++i;
        }
    }
    return g_nullValue;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace NUGETPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
