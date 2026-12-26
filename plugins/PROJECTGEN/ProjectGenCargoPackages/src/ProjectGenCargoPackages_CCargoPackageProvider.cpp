/*
 *  ProjectGenCargoPackages: ProjectGen plugin which provides packages from Cargo registries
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

#include <utility>
#include <cstdlib>
#include <cstring>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#include "ProjectGenCargoPackages_CCargoPackageProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace CARGOPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CString::StringVector TStringVector;

/*-------------------------------------------------------------------------*/

static CORE::CString
Trimmed( const CORE::CString& text )
{GUCEF_TRACE;

    const char* s = text.C_String();
    const CORE::UInt32 len = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    CORE::UInt32 start = 0;
    while ( start < len && ( s[ start ] == ' ' || s[ start ] == '\t' || s[ start ] == '\r' || s[ start ] == '\n' ) )
        ++start;
    if ( start == len )
        return CORE::CString();
    CORE::UInt32 end = len;
    while ( end > start && ( s[ end - 1 ] == ' ' || s[ end - 1 ] == '\t' || s[ end - 1 ] == '\r' || s[ end - 1 ] == '\n' ) )
        --end;
    CORE::CString result;
    result.Set( s + start, end - start );
    return result;
}

/*-------------------------------------------------------------------------*/

static TStringVector
Split( const CORE::CString& text, char separator )
{GUCEF_TRACE;

    TStringVector parts;
    const char* s = text.C_String();
    const CORE::UInt32 len = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    CORE::UInt32 start = 0;
    while ( start <= len )
    {
        CORE::UInt32 end = start;
        while ( end < len && s[ end ] != separator )
            ++end;
        CORE::CString raw;
        if ( end > start )
            raw.Set( s + start, end - start );
        CORE::CString part = Trimmed( raw );
        if ( !part.IsNULLOrEmpty() )
            parts.push_back( part );
        start = end + 1;
    }
    return parts;
}

/*-------------------------------------------------------------------------*/

static bool
ReadFile( const CORE::CString& path, CORE::CString& content )
{GUCEF_TRACE;

    return CORE::LoadTextFileAsString( path, content, true, "\n" );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
FeedAttributeOr( const CPackageFeed& feed, const CORE::CString& name, const CORE::CString& defaultValue )
{GUCEF_TRACE;

    CORE::CString value = feed.GetAttribute( name );
    return value.IsNULLOrEmpty() ? defaultValue : value;
}

/*-------------------------------------------------------------------------*/

/** The base URL of the registry without the "sparse+" prefix and the trailing slash */
static CORE::CString
GetRegistryUrl( const CPackageFeed& feed )
{GUCEF_TRACE;

    CORE::CString url = feed.GetAttribute( "Url" );
    if ( url.StartsWith( "sparse+" ) )
        url = url.SubstrToIndex( 7, false );
    while ( !url.IsNULLOrEmpty() && url.EndsWith( "/" ) )
        url = url.CutChars( 1, false, 0 );
    return url;
}

/*-------------------------------------------------------------------------*/

static CORE::CString::StringVector
ListSubDirs( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString::StringVector result;
    CORE::SDI_Data* data = CORE::DI_First_Dir_Entry( dir.C_String() );
    if ( GUCEF_NULL != data )
    {
        do
        {
            if ( 0 == CORE::DI_Is_It_A_File( data ) )
            {
                CORE::CString name = CORE::DI_Name( data );
                if ( name != "." && name != ".." )
                    result.push_back( name );
            }
        }
        while ( 0 != CORE::DI_Next_Dir_Entry( data ) );
        CORE::DI_Cleanup( data );
    }
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      JSON                                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The part of JSON the registry index and config.json use: a tree of values, parsed from one text.
 */
class CJsonValue
{
    public:

    enum EType { TYPE_NULL, TYPE_BOOL, TYPE_NUMBER, TYPE_STRING, TYPE_ARRAY, TYPE_OBJECT };

    CJsonValue( void ) : type( TYPE_NULL ), boolean( false ) {}

    EType type;
    bool boolean;
    CORE::CString text;                                     /**< the text of a string, the digits of a number */
    GUCEF::vector< CJsonValue > items;                      /**< the elements of an array, the values of an object */
    TStringVector keys;                                     /**< the keys of an object, same order as items */

    const CJsonValue* Get( const char* key ) const
    {
        for ( size_t i=0; i<keys.size(); ++i )
            if ( keys[ i ] == key )
                return &items[ i ];
        return GUCEF_NULL;
    }

    CORE::CString GetString( const char* key ) const
    {
        const CJsonValue* value = Get( key );
        return ( GUCEF_NULL != value && value->type == TYPE_STRING ) ? value->text : CORE::CString();
    }

    bool GetBool( const char* key ) const
    {
        const CJsonValue* value = Get( key );
        return GUCEF_NULL != value && value->type == TYPE_BOOL && value->boolean;
    }
};

/*-------------------------------------------------------------------------*/

class CJsonParser
{
    public:

    /** Parses one document. False when the text is not valid or has more than one value */
    static bool Parse( const CORE::CString& text, CJsonValue& value )
    {GUCEF_TRACE;

        CJsonParser parser( text );
        parser.SkipSpace();
        if ( !parser.ParseValue( value, 0 ) )
            return false;
        parser.SkipSpace();
        return parser.m_pos == parser.m_len;
    }

    private:

    CJsonParser( const CORE::CString& text )
        : m_text( text.C_String() )
        , m_len( text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 )
        , m_pos( 0 )
    {}

    void SkipSpace( void )
    {
        while ( m_pos < m_len && ( m_text[ m_pos ] == ' ' || m_text[ m_pos ] == '\t' || m_text[ m_pos ] == '\r' || m_text[ m_pos ] == '\n' ) )
            ++m_pos;
    }

    bool Literal( const char* word )
    {
        size_t length = strlen( word );
        if ( m_pos + length > m_len || 0 != memcmp( m_text + m_pos, word, length ) )
            return false;
        m_pos += length;
        return true;
    }

    static void AppendUtf8( CORE::CString& out, unsigned long code )
    {
        char buf[ 4 ];
        UInt32 count = 0;
        if ( code < 0x80 )
        {
            buf[ count++ ] = (char) code;
        }
        else
        if ( code < 0x800 )
        {
            buf[ count++ ] = (char) ( 0xC0 | ( code >> 6 ) );
            buf[ count++ ] = (char) ( 0x80 | ( code & 0x3F ) );
        }
        else
        if ( code < 0x10000 )
        {
            buf[ count++ ] = (char) ( 0xE0 | ( code >> 12 ) );
            buf[ count++ ] = (char) ( 0x80 | ( ( code >> 6 ) & 0x3F ) );
            buf[ count++ ] = (char) ( 0x80 | ( code & 0x3F ) );
        }
        else
        {
            buf[ count++ ] = (char) ( 0xF0 | ( code >> 18 ) );
            buf[ count++ ] = (char) ( 0x80 | ( ( code >> 12 ) & 0x3F ) );
            buf[ count++ ] = (char) ( 0x80 | ( ( code >> 6 ) & 0x3F ) );
            buf[ count++ ] = (char) ( 0x80 | ( code & 0x3F ) );
        }
        out.Append( buf, count );
    }

    bool ParseHex4( unsigned long& code )
    {
        if ( m_pos + 4 > m_len )
            return false;
        code = 0;
        for ( int i=0; i<4; ++i )
        {
            char c = m_text[ m_pos++ ];
            code <<= 4;
            if ( c >= '0' && c <= '9' ) code |= (unsigned long) ( c - '0' );
            else if ( c >= 'a' && c <= 'f' ) code |= (unsigned long) ( c - 'a' + 10 );
            else if ( c >= 'A' && c <= 'F' ) code |= (unsigned long) ( c - 'A' + 10 );
            else return false;
        }
        return true;
    }

    bool ParseString( CORE::CString& out )
    {
        if ( m_pos >= m_len || m_text[ m_pos ] != '"' )
            return false;
        ++m_pos;
        out.Clear();
        while ( m_pos < m_len )
        {
            char c = m_text[ m_pos++ ];
            if ( c == '"' )
                return true;
            if ( c != '\\' )
            {
                out += c;
                continue;
            }
            if ( m_pos >= m_len )
                return false;
            c = m_text[ m_pos++ ];
            switch ( c )
            {
                case '"': out += '"'; break;
                case '\\': out += '\\'; break;
                case '/': out += '/'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                case 'u':
                {
                    unsigned long code = 0;
                    if ( !ParseHex4( code ) )
                        return false;
                    if ( code >= 0xD800 && code < 0xDC00 && m_pos + 1 < m_len && m_text[ m_pos ] == '\\' && m_text[ m_pos+1 ] == 'u' )
                    {
                        m_pos += 2;
                        unsigned long low = 0;
                        if ( !ParseHex4( low ) )
                            return false;
                        code = 0x10000 + ( ( code - 0xD800 ) << 10 ) + ( low - 0xDC00 );
                    }
                    AppendUtf8( out, code );
                    break;
                }
                default: return false;
            }
        }
        return false;
    }

    bool ParseValue( CJsonValue& value, int depth )
    {
        if ( depth > 64 || m_pos >= m_len )
            return false;
        char c = m_text[ m_pos ];
        if ( c == '{' )
        {
            value.type = CJsonValue::TYPE_OBJECT;
            ++m_pos;
            SkipSpace();
            if ( m_pos < m_len && m_text[ m_pos ] == '}' )
            {
                ++m_pos;
                return true;
            }
            while ( true )
            {
                CORE::CString key;
                SkipSpace();
                if ( !ParseString( key ) )
                    return false;
                SkipSpace();
                if ( m_pos >= m_len || m_text[ m_pos++ ] != ':' )
                    return false;
                SkipSpace();
                CJsonValue item;
                if ( !ParseValue( item, depth+1 ) )
                    return false;
                value.keys.push_back( key );
                value.items.push_back( item );
                SkipSpace();
                if ( m_pos >= m_len )
                    return false;
                c = m_text[ m_pos++ ];
                if ( c == '}' )
                    return true;
                if ( c != ',' )
                    return false;
            }
        }
        if ( c == '[' )
        {
            value.type = CJsonValue::TYPE_ARRAY;
            ++m_pos;
            SkipSpace();
            if ( m_pos < m_len && m_text[ m_pos ] == ']' )
            {
                ++m_pos;
                return true;
            }
            while ( true )
            {
                SkipSpace();
                CJsonValue item;
                if ( !ParseValue( item, depth+1 ) )
                    return false;
                value.items.push_back( item );
                SkipSpace();
                if ( m_pos >= m_len )
                    return false;
                c = m_text[ m_pos++ ];
                if ( c == ']' )
                    return true;
                if ( c != ',' )
                    return false;
            }
        }
        if ( c == '"' )
        {
            value.type = CJsonValue::TYPE_STRING;
            return ParseString( value.text );
        }
        if ( Literal( "true" ) )
        {
            value.type = CJsonValue::TYPE_BOOL;
            value.boolean = true;
            return true;
        }
        if ( Literal( "false" ) )
        {
            value.type = CJsonValue::TYPE_BOOL;
            return true;
        }
        if ( Literal( "null" ) )
            return true;
        size_t start = m_pos;
        while ( m_pos < m_len && strchr( "+-0123456789.eE", m_text[ m_pos ] ) != GUCEF_NULL )
            ++m_pos;
        if ( start == m_pos )
            return false;
        value.type = CJsonValue::TYPE_NUMBER;
        value.text.Set( m_text + start, static_cast< CORE::UInt32 >( m_pos - start ) );
        return true;
    }

    const char* m_text;
    size_t m_len;
    size_t m_pos;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TOML                                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The part of TOML Cargo.toml needs: tables, and keys with a string, a boolean, a number or an array of strings as
 *  value. Entries are kept by "<table>.<key>"; a scalar is an array of one. Anything else is skipped.
 */
class CTomlDocument
{
    public:

    bool Load( const CORE::CString& text )
    {GUCEF_TRACE;

        m_entries.clear();
        CORE::CString table;
        TStringVector lines = SplitLines( text );
        for ( size_t i=0; i<lines.size(); ++i )
        {
            CORE::CString line = Trimmed( StripComment( lines[ i ] ) );
            if ( line.IsNULLOrEmpty() )
                continue;
            const CORE::UInt32 lineLen = line.ByteSize() > 0 ? line.ByteSize() - 1 : 0;
            const char* linePtr = line.C_String();
            if ( linePtr[ 0 ] == '[' )
            {
                if ( lineLen < 3 || linePtr[ lineLen - 1 ] != ']' )
                    return false;
                bool isArrayOfTables = linePtr[ 1 ] == '[';
                CORE::CString inner;
                const CORE::UInt32 startOff = isArrayOfTables ? 2 : 1;
                const CORE::UInt32 subLen = lineLen - ( isArrayOfTables ? 4 : 2 );
                if ( subLen > 0 )
                    inner.Set( linePtr + startOff, subLen );
                table = Trimmed( inner );
                if ( isArrayOfTables )
                    table = "[[" + table + "]]";
                continue;
            }
            CORE::Int32 equals = line.HasChar( '=', true );
            if ( equals < 0 )
                return false;
            CORE::CString rawKey, rawVal;
            if ( equals > 0 )
                rawKey.Set( linePtr, static_cast< CORE::UInt32 >( equals ) );
            CORE::CString key = Trimmed( rawKey );
            const CORE::UInt32 keyLen = key.ByteSize() > 0 ? key.ByteSize() - 1 : 0;
            if ( keyLen > 1 && ( key.C_String()[ 0 ] == '"' || key.C_String()[ 0 ] == '\'' ) )
            {
                CORE::CString unquoted;
                if ( keyLen > 2 )
                    unquoted.Set( key.C_String() + 1, keyLen - 2 );
                key = unquoted;
            }
            if ( static_cast< CORE::UInt32 >( equals + 1 ) < lineLen )
                rawVal.Set( linePtr + equals + 1, lineLen - static_cast< CORE::UInt32 >( equals + 1 ) );
            CORE::CString value = Trimmed( rawVal );
            // an array may continue on the next lines
            while ( !value.IsNULLOrEmpty() && value.C_String()[ 0 ] == '[' && !IsBalanced( value ) && i+1 < lines.size() )
                value += " " + Trimmed( StripComment( lines[ ++i ] ) );
            TStringVector parsed;
            if ( ParseValue( value, parsed ) )
                m_entries[ table.IsNULLOrEmpty() ? key : table + "." + key ] = parsed;
        }
        return true;
    }

    bool Has( const CORE::CString& key ) const
    {
        return m_entries.find( key ) != m_entries.end();
    }

    TStringVector Get( const CORE::CString& key ) const
    {
        GUCEF::map< CORE::CString, TStringVector >::const_iterator i = m_entries.find( key );
        return i == m_entries.end() ? TStringVector() : (*i).second;
    }

    CORE::CString GetFirst( const CORE::CString& key ) const
    {
        TStringVector values = Get( key );
        return values.empty() ? CORE::CString() : values[ 0 ];
    }

    private:

    static TStringVector SplitLines( const CORE::CString& text )
    {
        TStringVector lines;
        const char* s = text.C_String();
        const CORE::UInt32 len = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
        CORE::UInt32 start = 0;
        while ( start <= len )
        {
            CORE::UInt32 end = start;
            while ( end < len && s[ end ] != '\n' )
                ++end;
            CORE::CString line;
            if ( end > start )
                line.Set( s + start, end - start );
            lines.push_back( line );
            start = end + 1;
        }
        return lines;
    }

    /** Removes a # comment, not the # inside a string */
    static CORE::CString StripComment( const CORE::CString& line )
    {
        const char* s = line.C_String();
        const CORE::UInt32 len = line.ByteSize() > 0 ? line.ByteSize() - 1 : 0;
        char quote = 0;
        for ( CORE::UInt32 i=0; i<len; ++i )
        {
            char c = s[ i ];
            if ( quote != 0 )
            {
                if ( c == '\\' && quote == '"' )
                    ++i;
                else
                if ( c == quote )
                    quote = 0;
            }
            else
            if ( c == '"' || c == '\'' )
                quote = c;
            else
            if ( c == '#' )
            {
                CORE::CString out;
                if ( i > 0 )
                    out.Set( s, i );
                return out;
            }
        }
        return line;
    }

    static bool IsBalanced( const CORE::CString& value )
    {
        const char* s = value.C_String();
        const CORE::UInt32 len = value.ByteSize() > 0 ? value.ByteSize() - 1 : 0;
        int depth = 0;
        char quote = 0;
        for ( CORE::UInt32 i=0; i<len; ++i )
        {
            char c = s[ i ];
            if ( quote != 0 )
            {
                if ( c == '\\' && quote == '"' )
                    ++i;
                else
                if ( c == quote )
                    quote = 0;
            }
            else
            if ( c == '"' || c == '\'' )
                quote = c;
            else
            if ( c == '[' )
                ++depth;
            else
            if ( c == ']' )
                --depth;
        }
        return depth <= 0;
    }

    /** Reads a quoted string at pos, moves pos behind it */
    static bool ReadString( const char* s, CORE::UInt32 len, CORE::UInt32& pos, CORE::CString& out )
    {
        char quote = s[ pos++ ];
        out.Clear();
        while ( pos < len )
        {
            char c = s[ pos++ ];
            if ( c == quote )
                return true;
            if ( c == '\\' && quote == '"' && pos < len )
            {
                c = s[ pos++ ];
                switch ( c )
                {
                    case 'n': out += '\n'; break;
                    case 't': out += '\t'; break;
                    case 'r': out += '\r'; break;
                    default: out += c; break;
                }
            }
            else
                out += c;
        }
        return false;
    }

    static bool ParseValue( const CORE::CString& value, TStringVector& parsed )
    {
        if ( value.IsNULLOrEmpty() )
            return false;
        const char* s = value.C_String();
        const CORE::UInt32 len = value.ByteSize() > 0 ? value.ByteSize() - 1 : 0;
        if ( 0 == len )
            return false;
        CORE::UInt32 pos = 0;
        if ( s[ 0 ] == '"' || s[ 0 ] == '\'' )
        {
            CORE::CString text;
            if ( !ReadString( s, len, pos, text ) )
                return false;
            parsed.push_back( text );
            return true;
        }
        if ( s[ 0 ] == '[' )
        {
            ++pos;
            while ( pos < len )
            {
                char c = s[ pos ];
                if ( c == ']' )
                    return true;
                if ( c == ' ' || c == '\t' || c == ',' )
                {
                    ++pos;
                    continue;
                }
                if ( c == '"' || c == '\'' )
                {
                    CORE::CString text;
                    if ( !ReadString( s, len, pos, text ) )
                        return false;
                    parsed.push_back( text );
                    continue;
                }
                // not a list of strings
                return false;
            }
            return false;
        }
        if ( s[ 0 ] == '{' )
            return false;
        parsed.push_back( value );
        return true;
    }

    GUCEF::map< CORE::CString, TStringVector > m_entries;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      SEMANTIC VERSIONS                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SSemVer
{
    unsigned long long major;
    unsigned long long minor;
    unsigned long long patch;
    CORE::CString pre;                                      /**< the part behind the -, without it */

    SSemVer( void ) : major( 0 ), minor( 0 ), patch( 0 ), pre() {}
    SSemVer( unsigned long long ma, unsigned long long mi, unsigned long long pa ) : major( ma ), minor( mi ), patch( pa ), pre() {}
};

/*-------------------------------------------------------------------------*/

static bool
ParseNumber( const CORE::CString& text, unsigned long long& number )
{GUCEF_TRACE;

    const CORE::UInt32 len = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( 0 == len || len > 19 )
        return false;
    const char* s = text.C_String();
    number = 0;
    for ( CORE::UInt32 i=0; i<len; ++i )
    {
        if ( s[ i ] < '0' || s[ i ] > '9' )
            return false;
        number = number * 10 + (unsigned long long) ( s[ i ] - '0' );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ParseSemVer( const CORE::CString& text, SSemVer& version )
{GUCEF_TRACE;

    CORE::CString core = text;
    CORE::Int32 plus = core.HasChar( '+', true );
    if ( plus >= 0 )
        core = core.SubstrToIndex( static_cast< CORE::UInt32 >( plus ), true );
    CORE::Int32 dash = core.HasChar( '-', true );
    version.pre.Clear();
    if ( dash >= 0 )
    {
        version.pre = core.SubstrToIndex( static_cast< CORE::UInt32 >( dash + 1 ), false );
        core = core.SubstrToIndex( static_cast< CORE::UInt32 >( dash ), true );
    }
    TStringVector parts = Split( core, '.' );
    return parts.size() == 3 && ParseNumber( parts[ 0 ], version.major ) && ParseNumber( parts[ 1 ], version.minor ) && ParseNumber( parts[ 2 ], version.patch );
}

/*-------------------------------------------------------------------------*/

/** -1, 0 or 1 following the rules of semver.org, build metadata is not part of a version here */
static int
CompareSemVer( const SSemVer& a, const SSemVer& b )
{GUCEF_TRACE;

    if ( a.major != b.major ) return a.major < b.major ? -1 : 1;
    if ( a.minor != b.minor ) return a.minor < b.minor ? -1 : 1;
    if ( a.patch != b.patch ) return a.patch < b.patch ? -1 : 1;
    if ( a.pre.IsNULLOrEmpty() && b.pre.IsNULLOrEmpty() ) return 0;
    if ( a.pre.IsNULLOrEmpty() ) return 1;
    if ( b.pre.IsNULLOrEmpty() ) return -1;

    TStringVector idsA = Split( a.pre, '.' );
    TStringVector idsB = Split( b.pre, '.' );
    for ( size_t i=0; i<idsA.size() && i<idsB.size(); ++i )
    {
        unsigned long long numA = 0, numB = 0;
        bool isNumA = ParseNumber( idsA[ i ], numA ), isNumB = ParseNumber( idsB[ i ], numB );
        if ( isNumA && isNumB )
        {
            if ( numA != numB ) return numA < numB ? -1 : 1;
        }
        else
        if ( isNumA != isNumB )
            return isNumA ? -1 : 1;
        else
        {
            int order = strcmp( idsA[ i ].C_String(), idsB[ i ].C_String() );
            if ( order != 0 ) return order < 0 ? -1 : 1;
        }
    }
    if ( idsA.size() == idsB.size() ) return 0;
    return idsA.size() < idsB.size() ? -1 : 1;
}

/*-------------------------------------------------------------------------*/

/** One comparator of a version requirement: an operator and a version of which the trailing parts may be missing */
struct SComparator
{
    CORE::CString op;                                       /**< "^", "~", "=", ">", ">=", "<", "<=" */
    SSemVer version;
    int parts;                                              /**< how many parts of the version are given, 0 to 3 */
};

/*-------------------------------------------------------------------------*/

static bool
ParseComparator( const CORE::CString& text, SComparator& comparator )
{GUCEF_TRACE;

    CORE::CString rest = Trimmed( text );
    comparator.op = "^";
    static const char* ops[] = { ">=", "<=", ">", "<", "=", "^", "~" };
    for ( size_t i=0; i<sizeof(ops)/sizeof(ops[0]); ++i )
    {
        if ( rest.StartsWith( ops[ i ] ) )
        {
            comparator.op = ops[ i ];
            rest = Trimmed( rest.SubstrToIndex( static_cast< CORE::UInt32 >( strlen( ops[ i ] ) ), false ) );
            break;
        }
    }
    comparator.version = SSemVer();
    comparator.parts = 0;
    if ( rest == "*" || rest.IsNULLOrEmpty() )
        return rest == "*";

    CORE::CString pre;
    CORE::Int32 dash = rest.HasChar( '-', true );
    if ( dash >= 0 )
    {
        pre = rest.SubstrToIndex( static_cast< CORE::UInt32 >( dash + 1 ), false );
        rest = rest.SubstrToIndex( static_cast< CORE::UInt32 >( dash ), true );
    }
    TStringVector parts = Split( rest, '.' );
    if ( parts.empty() || parts.size() > 3 )
        return false;
    unsigned long long* targets[] = { &comparator.version.major, &comparator.version.minor, &comparator.version.patch };
    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( parts[ i ] == "*" || parts[ i ] == "x" || parts[ i ] == "X" )
            break;
        if ( !ParseNumber( parts[ i ], *targets[ i ] ) )
            return false;
        comparator.parts = (int) i + 1;
    }
    if ( comparator.parts == 3 )
        comparator.version.pre = pre;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The first version behind everything that has the given parts of the version, for a version with missing parts */
static SSemVer
UpperBound( const SComparator& c )
{GUCEF_TRACE;

    if ( c.parts <= 1 )
        return SSemVer( c.version.major+1, 0, 0 );
    if ( c.parts == 2 )
        return SSemVer( c.version.major, c.version.minor+1, 0 );
    return SSemVer( c.version.major, c.version.minor, c.version.patch+1 );
}

/*-------------------------------------------------------------------------*/

static bool
Matches( const SComparator& c, const SSemVer& v )
{GUCEF_TRACE;

    if ( c.parts == 0 && c.op != "<" )
        return true;                                        // a * matches everything
    SSemVer low = c.version;
    low.pre = c.parts == 3 ? c.version.pre : CORE::CString();
    SSemVer upper = UpperBound( c );

    if ( c.op == "=" )
        return c.parts == 3 ? 0 == CompareSemVer( v, low ) : ( CompareSemVer( v, low ) >= 0 && CompareSemVer( v, upper ) < 0 );
    if ( c.op == ">" )
        return c.parts == 3 ? CompareSemVer( v, low ) > 0 : CompareSemVer( v, upper ) >= 0;
    if ( c.op == ">=" )
        return CompareSemVer( v, low ) >= 0;
    if ( c.op == "<" )
        return c.parts == 0 ? false : CompareSemVer( v, low ) < 0;
    if ( c.op == "<=" )
        return c.parts == 3 ? CompareSemVer( v, low ) <= 0 : CompareSemVer( v, upper ) < 0;

    if ( CompareSemVer( v, low ) < 0 )
        return false;
    if ( c.op == "~" )
        return CompareSemVer( v, c.parts >= 2 ? SSemVer( c.version.major, c.version.minor+1, 0 ) : SSemVer( c.version.major+1, 0, 0 ) ) < 0;
    // ^
    if ( c.version.major > 0 || c.parts <= 1 )
        return CompareSemVer( v, SSemVer( c.version.major+1, 0, 0 ) ) < 0;
    if ( c.version.minor > 0 || c.parts <= 2 )
        return CompareSemVer( v, SSemVer( 0, c.version.minor+1, 0 ) ) < 0;
    return CompareSemVer( v, SSemVer( 0, 0, c.version.patch+1 ) ) < 0;
}

/*-------------------------------------------------------------------------*/

/** Whether a version fits a requirement such as "^1.2", ">=1.0, <2" or "=0.3.1". An empty requirement is a * */
static bool
SatisfiesRequirement( const CORE::CString& requirement, const SSemVer& version, bool& valid )
{GUCEF_TRACE;

    valid = true;
    TStringVector texts = Split( requirement, ',' );
    GUCEF::vector< SComparator > comparators;
    for ( size_t i=0; i<texts.size(); ++i )
    {
        SComparator comparator;
        if ( !ParseComparator( texts[ i ], comparator ) )
        {
            valid = false;
            return false;
        }
        comparators.push_back( comparator );
    }
    bool allowsPre = false;
    for ( size_t i=0; i<comparators.size(); ++i )
    {
        if ( comparators[ i ].parts == 3 && !comparators[ i ].version.pre.IsNULLOrEmpty() &&
             comparators[ i ].version.major == version.major && comparators[ i ].version.minor == version.minor && comparators[ i ].version.patch == version.patch )
            allowsPre = true;
    }
    if ( !version.pre.IsNULLOrEmpty() && !allowsPre )
        return false;
    for ( size_t i=0; i<comparators.size(); ++i )
        if ( !Matches( comparators[ i ], version ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      REGISTRY INDEX                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SIndexDependency
{
    CORE::CString name;                                     /**< the crate that is needed, which is not always the name it is used by */
    CORE::CString requirement;
    bool isNeeded;                                          /**< normal, not optional and not for one target only */
};

/*-------------------------------------------------------------------------*/

struct SIndexEntry
{
    CORE::CString name;
    CORE::CString version;
    SSemVer semver;
    CORE::CString checksum;                                 /**< hex SHA-256 */
    bool yanked;
    GUCEF::vector< SIndexDependency > dependencies;
};

/*-------------------------------------------------------------------------*/

/** Where the index file of a crate is, relative to the root of the registry */
static CORE::CString
GetIndexPath( const CORE::CString& crateName )
{GUCEF_TRACE;

    CORE::CString name = crateName.Lowercase();
    const CORE::UInt32 len = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    if ( len == 1 )
        return "1/" + name;
    if ( len == 2 )
        return "2/" + name;
    if ( len == 3 )
        return "3/" + name.SubstrFromRange( 0, 1 ) + "/" + name;
    return name.SubstrFromRange( 0, 2 ) + "/" + name.SubstrFromRange( 2, 4 ) + "/" + name;
}

/*-------------------------------------------------------------------------*/

/** The prefix of the index path of a crate: the path without the name */
static CORE::CString
GetIndexPrefix( const CORE::CString& crateName, bool lowerCase )
{GUCEF_TRACE;

    CORE::CString name = lowerCase ? crateName.Lowercase() : crateName;
    const CORE::UInt32 len = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    if ( len == 1 )
        return "1";
    if ( len == 2 )
        return "2";
    if ( len == 3 )
        return "3/" + name.SubstrFromRange( 0, 1 );
    return name.SubstrFromRange( 0, 2 ) + "/" + name.SubstrFromRange( 2, 4 );
}

/*-------------------------------------------------------------------------*/

static bool
IsValidCrateName( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::UInt32 len = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    if ( 0 == len || len > 64 )
        return false;
    const char* s = name.C_String();
    for ( CORE::UInt32 i=0; i<len; ++i )
    {
        char c = s[ i ];
        bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || c == '_' || c == '-';
        if ( !ok || ( i == 0 && ( c == '-' || ( c >= '0' && c <= '9' ) ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The crate a module is published as by projects/CI/scripts/ci_cargo.sh: preserves casing and '_', with gucef- before names that do not start with gucef or gup */
static CORE::CString
GetCrateNameOfModule( const CORE::CString& moduleName )
{GUCEF_TRACE;

    CORE::CString lower = moduleName.Lowercase();
    if ( lower.StartsWith( "gucef" ) || lower.StartsWith( "gup" ) )
        return moduleName;
    return "gucef-" + moduleName;
}

/*-------------------------------------------------------------------------*/

static bool
IsValidChecksum( const CORE::CString& hex )
{GUCEF_TRACE;

    const CORE::UInt32 len = hex.ByteSize() > 0 ? hex.ByteSize() - 1 : 0;
    if ( len != 64 )
        return false;
    const char* s = hex.C_String();
    for ( CORE::UInt32 i=0; i<len; ++i )
        if ( strchr( "0123456789abcdefABCDEF", s[ i ] ) == GUCEF_NULL )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the index file of a crate: one JSON object per line, one per published version */
static bool
LoadIndexFile( const CPackageFeed& feed              ,
               const CORE::CString& registryUrl      ,
               const CORE::CString& crateName        ,
               const CORE::CString& workDir          ,
               GUCEF::vector< SIndexEntry >& entries )
{GUCEF_TRACE;

    if ( !IsValidCrateName( crateName ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: \"" + crateName + "\" is not a valid crate name" );
        return false;
    }
    CORE::CString indexFilePath = CORE::CombinePath( workDir, "index-" + crateName.Lowercase() + ".json" );
    if ( !CIPackageProvider::FetchUrl( feed, registryUrl + "/" + GetIndexPath( crateName ), indexFilePath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Unable to read the index of crate \"" + crateName + "\" of feed \"" + feed.name + "\"" );
        return false;
    }
    CORE::CString content;
    if ( !ReadFile( indexFilePath, content ) )
        return false;

    TStringVector lines = Split( content, '\n' );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        CJsonValue json;
        if ( !CJsonParser::Parse( lines[ i ], json ) || json.type != CJsonValue::TYPE_OBJECT )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Line " + CORE::ToString( (CORE::UInt32) i+1 ) + " of the index of crate \"" + crateName + "\" is not valid JSON" );
            return false;
        }
        SIndexEntry entry;
        entry.name = json.GetString( "name" );
        entry.version = json.GetString( "vers" );
        entry.checksum = json.GetString( "cksum" ).Lowercase();
        entry.yanked = json.GetBool( "yanked" );
        if ( entry.name.Lowercase() != crateName.Lowercase() || !ParseSemVer( entry.version, entry.semver ) || !IsValidChecksum( entry.checksum ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Line " + CORE::ToString( (CORE::UInt32) i+1 ) + " of the index of crate \"" + crateName + "\" has no usable name, version or cksum" );
            return false;
        }
        const CJsonValue* deps = json.Get( "deps" );
        if ( GUCEF_NULL != deps && deps->type == CJsonValue::TYPE_ARRAY )
        {
            for ( size_t d=0; d<deps->items.size(); ++d )
            {
                const CJsonValue& dep = deps->items[ d ];
                SIndexDependency dependency;
                dependency.name = dep.GetString( "package" );
                if ( dependency.name.IsNULLOrEmpty() )
                    dependency.name = dep.GetString( "name" );
                dependency.requirement = dep.GetString( "req" );
                CORE::CString kind = dep.GetString( "kind" );
                const CJsonValue* target = dep.Get( "target" );
                dependency.isNeeded = !dep.GetBool( "optional" ) && ( kind.IsNULLOrEmpty() || kind == "normal" ) &&
                                      ( GUCEF_NULL == target || target->type == CJsonValue::TYPE_NULL );
                entry.dependencies.push_back( dependency );
            }
        }
        entries.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  Gets config.json of the registry and from it the template of the download URL
 */
static bool
LoadDownloadTemplate( const CPackageFeed& feed         ,
                      const CORE::CString& registryUrl ,
                      const CORE::CString& workDir     ,
                      CORE::CString& downloadTemplate  )
{GUCEF_TRACE;

    CORE::CString configPath = CORE::CombinePath( workDir, ".cargo-config.json" );
    CORE::CString content;
    CJsonValue config;
    if ( !CIPackageProvider::FetchUrl( feed, registryUrl + "/config.json", configPath ) || !ReadFile( configPath, content ) ||
         !CJsonParser::Parse( content, config ) || config.type != CJsonValue::TYPE_OBJECT )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Unable to read config.json of feed \"" + feed.name + "\", is it a registry with the sparse protocol?" );
        return false;
    }
    downloadTemplate = config.GetString( "dl" );
    if ( downloadTemplate.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: config.json of feed \"" + feed.name + "\" has no dl" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The URL a crate is downloaded from: the markers of the template filled in, or the standard path behind a template without them */
static CORE::CString
GetDownloadUrl( const CORE::CString& downloadTemplate, const CORE::CString& crateName, const CORE::CString& version, const CORE::CString& checksumHex )
{GUCEF_TRACE;

    static const char* markers[] = { "{crate}", "{version}", "{prefix}", "{lowerprefix}", "{sha256-checksum}" };
    bool hasMarker = false;
    for ( size_t i=0; i<sizeof(markers)/sizeof(markers[0]); ++i )
        if ( downloadTemplate.HasSubstr( markers[ i ], true ) >= 0 )
            hasMarker = true;
    if ( !hasMarker )
        return downloadTemplate + "/" + crateName + "/" + version + "/download";

    CORE::CString url = downloadTemplate.ReplaceSubstr( "{crate}", crateName );
    url = url.ReplaceSubstr( "{version}", version );
    url = url.ReplaceSubstr( "{prefix}", GetIndexPrefix( crateName, false ) );
    url = url.ReplaceSubstr( "{lowerprefix}", GetIndexPrefix( crateName, true ) );
    return url.ReplaceSubstr( "{sha256-checksum}", checksumHex );
}

/*-------------------------------------------------------------------------*/

/** Splits the location "<crate>/<version>" a package of this provider has */
static bool
SplitLocation( const CORE::CString& location, CORE::CString& crateName, CORE::CString& version )
{GUCEF_TRACE;

    CORE::Int32 slash = location.HasChar( '/', true );
    const CORE::UInt32 len = location.ByteSize() > 0 ? location.ByteSize() - 1 : 0;
    if ( slash <= 0 || static_cast< CORE::UInt32 >( slash ) + 1 >= len )
        return false;
    crateName = location.SubstrToIndex( static_cast< CORE::UInt32 >( slash ), true );
    version = location.SubstrToIndex( static_cast< CORE::UInt32 >( slash + 1 ), false );
    return IsValidCrateName( crateName ) && version.HasChar( '/', true ) < 0 && version.HasChar( '\\', true ) < 0 && version.HasSubstr( "..", true ) < 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCargoPackageProvider::CCargoPackageProvider( void )
    : CIPackageProvider()
    , m_feedType( "cargo" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCargoPackageProvider::~CCargoPackageProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CCargoPackageProvider::GetFeedType( void ) const
{GUCEF_TRACE;

    return m_feedType;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCargoPackageProvider::GetPackageFileName( const CPackageRecord& package ) const
{GUCEF_TRACE;

    return package.name + "-" + package.version + ".crate";
}

/*-------------------------------------------------------------------------*/

bool
CCargoPackageProvider::Resolve( const CPackageFeed& feed          ,
                                const CORE::CString& snapshotId   ,
                                const CORE::CString& workDir      ,
                                CPackageSnapshot& snapshot        )
{GUCEF_TRACE;

    if ( !feed.GetAttribute( "SetUrl" ).IsNULLOrEmpty() )
    {
        CORE::CString id = snapshotId.IsNULLOrEmpty() ? CORE::CString( "latest-cargo" ) : snapshotId;
        return ReadPackageSet( feed, feed.GetAttribute( "SetUrl" ).ReplaceSubstr( "{set}", id ), workDir, snapshot );
    }
    if ( !snapshotId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Feed \"" + feed.name + "\" has no SetUrl, a Cargo registry has no package sets to pick from" );
        return false;
    }

    // the crates that are wanted
    TStringVector wanted;
    CORE::CStringMap moduleOfCrate;
    CPackageFeed::TRequirementVector::const_iterator r = feed.requirements.begin();
    while ( r != feed.requirements.end() )
    {
        if ( !(*r).packageName.IsNULLOrEmpty() )
            wanted.push_back( (*r).packageName );
        else
        if ( !(*r).moduleName.IsNULLOrEmpty() )
        {
            // a module is the crate that ci_cargo.sh makes of it
            CORE::CString crateName = GetCrateNameOfModule( (*r).moduleName );
            moduleOfCrate[ crateName.Lowercase() ] = (*r).moduleName;
            wanted.push_back( crateName );
        }
        ++r;
    }
    TStringVector extra = Split( feed.GetAttribute( "Crates" ), ';' );
    wanted.insert( wanted.end(), extra.begin(), extra.end() );
    if ( wanted.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Feed \"" + feed.name + "\" does not say which crates it wants: a sparse registry cannot be listed. Use the Crates attribute, package requirements or a SetUrl" );
        return false;
    }

    CORE::CString registryUrl = GetRegistryUrl( feed );
    if ( registryUrl.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Feed \"" + feed.name + "\" has no Url" );
        return false;
    }
    CORE::CString ignored;
    if ( !LoadDownloadTemplate( feed, registryUrl, workDir, ignored ) )
        return false;

    // each crate with the requirements that are put on it, resolved in the order they are found
    typedef GUCEF::map< CORE::CString, GUCEF::vector< SIndexEntry > > TIndexMap;
    TIndexMap indexes;
    GUCEF::map< CORE::CString, SIndexEntry > chosen;
    GUCEF::vector< std::pair< CORE::CString, CORE::CString > > todo;
    for ( size_t i=0; i<wanted.size(); ++i )
        todo.push_back( std::make_pair( wanted[ i ], CORE::CString( "*" ) ) );

    while ( !todo.empty() )
    {
        std::pair< CORE::CString, CORE::CString > item = todo.back();
        todo.pop_back();
        CORE::CString key = item.first.Lowercase();

        GUCEF::map< CORE::CString, SIndexEntry >::const_iterator known = chosen.find( key );
        if ( known != chosen.end() )
        {
            bool valid = true;
            if ( !SatisfiesRequirement( item.second, (*known).second.semver, valid ) || !valid )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Crate \"" + item.first + "\" is needed in version " + item.second +
                    " but version " + (*known).second.version + " was chosen for another requirement" );
                return false;
            }
            continue;
        }

        TIndexMap::iterator index = indexes.find( key );
        if ( index == indexes.end() )
        {
            GUCEF::vector< SIndexEntry > entries;
            if ( !LoadIndexFile( feed, registryUrl, item.first, workDir, entries ) )
                return false;
            index = indexes.insert( std::make_pair( key, entries ) ).first;
        }

        const SIndexEntry* best = GUCEF_NULL;
        for ( size_t i=0; i<(*index).second.size(); ++i )
        {
            const SIndexEntry& candidate = (*index).second[ i ];
            bool valid = true;
            if ( candidate.yanked || !SatisfiesRequirement( item.second, candidate.semver, valid ) )
                continue;
            if ( GUCEF_NULL == best || CompareSemVer( candidate.semver, best->semver ) > 0 )
                best = &candidate;
        }
        if ( GUCEF_NULL == best )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Feed \"" + feed.name + "\" has no version of crate \"" + item.first + "\" that fits " + item.second + " and is not yanked" );
            return false;
        }
        chosen[ key ] = *best;
        for ( size_t d=0; d<best->dependencies.size(); ++d )
            if ( best->dependencies[ d ].isNeeded )
                todo.push_back( std::make_pair( best->dependencies[ d ].name, best->dependencies[ d ].requirement ) );
    }

    GUCEF::map< CORE::CString, SIndexEntry >::const_iterator c = chosen.begin();
    while ( c != chosen.end() )
    {
        const SIndexEntry& entry = (*c).second;
        CPackageRecord package;
        package.name = entry.name;
        package.version = entry.version;
        package.location = entry.name + "/" + entry.version;
        package.checksum = "sha256:" + entry.checksum;
        CORE::CStringMap::const_iterator module = moduleOfCrate.find( (*c).first );
        if ( module != moduleOfCrate.end() )
            package.modules.insert( (*module).second );
        for ( size_t d=0; d<entry.dependencies.size(); ++d )
            if ( entry.dependencies[ d ].isNeeded )
                package.dependencies.insert( entry.dependencies[ d ].name );
        snapshot.packages.push_back( package );
        ++c;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCargoPackageProvider::Fetch( const CPackageFeed& feed          ,
                              const CPackageRecord& package     ,
                              const CORE::CString& destFilePath )
{GUCEF_TRACE;

    // a location that is a URL is used as it is
    if ( package.location.HasSubstr( "://" ) >= 0 )
        return FetchUrl( feed, package.location, destFilePath );

    CORE::CString crateName, version;
    if ( !SplitLocation( package.location, crateName, version ) )
    {
        crateName = package.name;
        version = package.version;
        if ( !IsValidCrateName( crateName ) || version.IsNULLOrEmpty() || version.HasChar( '/', true ) >= 0 || version.HasChar( '\\', true ) >= 0 )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Package \"" + package.name + "\" has no usable location or name and version" );
            return false;
        }
    }

    CORE::CString downloadTemplate;
    if ( !LoadDownloadTemplate( feed, GetRegistryUrl( feed ), CORE::StripFilename( destFilePath ), downloadTemplate ) )
        return false;
    CORE::CString checksum = package.checksum;
    checksum = checksum.StartsWith( "sha256:" ) ? checksum.SubstrToIndex( 7, false ) : CORE::CString();
    return FetchUrl( feed, GetDownloadUrl( downloadTemplate, crateName, version, checksum ), destFilePath );
}

/*-------------------------------------------------------------------------*/

bool
CCargoPackageProvider::Unpack( const CPackageFeed& feed      ,
                               const CPackageRecord& package ,
                               const CORE::CString& filePath ,
                               const CORE::CString& destDir  )
{GUCEF_TRACE;

    if ( !IsValidCrateName( package.name ) || package.version.IsNULLOrEmpty() || package.version.HasChar( '/', true ) >= 0 ||
         package.version.HasChar( '\\', true ) >= 0 || package.version.HasSubstr( "..", true ) >= 0 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: \"" + package.name + "\" " + package.version + " is not a usable crate name and version" );
        return false;
    }

    // every crate has a folder of its own, a crate holds the files of its own folder name-version. Whatever the name of
    // the folder in the archive is, its content is unpacked into it
    CORE::CString crateDir = CORE::CombinePath( destDir, package.name + "-" + package.version );
    CORE::DeleteDir( crateDir, true );
    if ( !CORE::CreateDirs( crateDir ) )
        return false;

    if ( !ExtractArchive( filePath, "tgz", crateDir, CORE::CString::Empty, 1, SYMLINK_POLICY_SHARED_LIB_ONLY ) )
        return false;

    if ( !CORE::FileExists( CORE::CombinePath( crateDir, "Cargo.toml" ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: The archive of crate \"" + package.name + "\" " + package.version + " has no Cargo.toml" );
        CORE::DeleteDir( crateDir, true );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinCrateDir( const CORE::CString& crateDir, const CORE::CString& relativePath )
{GUCEF_TRACE;

    CORE::CString path = relativePath;
    while ( path.StartsWith( "./" ) )
        path = path.SubstrToIndex( 2, false );
    if ( path.IsNULLOrEmpty() || path == "." )
        return crateDir;
    return CORE::CombinePath( crateDir, path.ReplaceChar( '/', GUCEF_DIRSEPCHAR ) );
}

/*-------------------------------------------------------------------------*/

/** Paths of a Cargo.toml that leave the crate are ignored */
static bool
IsPathInsideCrate( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::UInt32 len = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
    if ( 0 == len )
        return false;
    const char* s = path.C_String();
    if ( s[ 0 ] == '/' || s[ 0 ] == '\\' || ( len > 1 && s[ 1 ] == ':' ) )
        return false;
    TStringVector parts = Split( path.ReplaceChar( '\\', '/' ), '/' );
    for ( size_t i=0; i<parts.size(); ++i )
        if ( parts[ i ] == ".." )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

static TStringVector
GetPaths( const CTomlDocument& toml, const CORE::CString& key )
{GUCEF_TRACE;

    TStringVector paths = toml.Get( key );
    TStringVector result;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        if ( IsPathInsideCrate( paths[ i ] ) )
            result.push_back( paths[ i ] );
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CargoPackageProvider: The path \"" + paths[ i ] + "\" of " + key + " leaves the crate and is ignored" );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** A CMake package for a crate that offers headers and libraries but no CMake config files of its own */
static bool
WriteCMakePackage( const CORE::CString& prefixDir      ,
                   const CORE::CString& moduleName     ,
                   const CORE::CString& crateName      ,
                   const TStringVector& includeDirs    ,
                   const TStringVector& libDirs        ,
                   const TStringVector& libNames       )
{GUCEF_TRACE;

    CORE::CString configDir = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( prefixDir, "lib" ), "cmake" ), moduleName );
    if ( !CORE::CreateDirs( configDir ) )
        return false;

    CORE::CString config = "# Generated by ProjectGenCargoPackages from the Cargo.toml of crate " + crateName + "\n"
                           "if(NOT TARGET " + moduleName + ")\n"
                           "  add_library(" + moduleName + " INTERFACE IMPORTED)\n";
    if ( !includeDirs.empty() )
    {
        config += "  set_target_properties(" + moduleName + " PROPERTIES INTERFACE_INCLUDE_DIRECTORIES \"";
        for ( size_t i=0; i<includeDirs.size(); ++i )
            config += ( i > 0 ? ";" : "" ) + includeDirs[ i ];
        config += "\")\n";
    }
    if ( !libNames.empty() )
    {
        config += "  find_library(" + moduleName + "_CARGO_LIBRARY NAMES";
        for ( size_t i=0; i<libNames.size(); ++i )
            config += " " + libNames[ i ];
        config += " PATHS";
        for ( size_t i=0; i<libDirs.size(); ++i )
            config += " \"" + libDirs[ i ] + "\"";
        config += " NO_DEFAULT_PATH)\n"
                  "  if(" + moduleName + "_CARGO_LIBRARY)\n"
                  "    set_property(TARGET " + moduleName + " PROPERTY INTERFACE_LINK_LIBRARIES \"${" + moduleName + "_CARGO_LIBRARY}\")\n"
                  "  endif()\n";
    }
    config += "endif()\n"
              "set(" + moduleName + "_FOUND TRUE)\n";
    return CORE::WriteStringAsTextFile( CORE::CombinePath( configDir, moduleName + "Config.cmake" ), config, true, "\n", true );
}

/*-------------------------------------------------------------------------*/

static void
DescribeCrate( const CORE::CString& crateDir       ,
               const CORE::CString& destDir        ,
               const CTomlDocument& toml           ,
               CPackageContent& content            )
{GUCEF_TRACE;

    static const CORE::CString meta = "package.metadata.gucef.";
    CORE::CString crateName = toml.GetFirst( "package.name" );
    CORE::CString moduleName = toml.GetFirst( meta + "module" );
    if ( moduleName.IsNULLOrEmpty() )
        moduleName = crateName;

    TStringVector crateTypes = toml.Get( "lib.crate-type" );
    bool isDynamic = false, isStatic = false;
    for ( size_t i=0; i<crateTypes.size(); ++i )
    {
        if ( crateTypes[ i ] == "cdylib" || crateTypes[ i ] == "dylib" )
            isDynamic = true;
        if ( crateTypes[ i ] == "staticlib" )
            isStatic = true;
    }

    TStringVector includeDirs = GetPaths( toml, meta + "include-dirs" );
    TStringVector libDirs = GetPaths( toml, meta + "lib-dirs" );
    TStringVector runtimeDirs = GetPaths( toml, meta + "runtime-lib-dirs" );
    bool hasMetadata = !includeDirs.empty() || !libDirs.empty() || !runtimeDirs.empty() || toml.Has( meta + "cmake-prefix" ) || toml.Has( meta + "module-info" );
    if ( !hasMetadata && ( isDynamic || isStatic ) )
    {
        // a Rust library with a C interface: what cargo build --release leaves, and the headers of cbindgen
        if ( CORE::DirExists( JoinCrateDir( crateDir, "include" ) ) )
            includeDirs.push_back( "include" );
        if ( CORE::DirExists( JoinCrateDir( crateDir, "target/release" ) ) )
        {
            libDirs.push_back( "target/release" );
            if ( isDynamic )
                runtimeDirs.push_back( "target/release" );
        }
    }

    // the CMake packages: those the crate has, else one made from the dirs
    bool hasCMakePackage = false;
    CORE::CString prefix = toml.GetFirst( meta + "cmake-prefix" );
    if ( !prefix.IsNULLOrEmpty() && IsPathInsideCrate( prefix == "." ? CORE::CString( "x" ) : prefix ) )
    {
        CORE::CString prefixDir = JoinCrateDir( crateDir, prefix );
        if ( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( prefixDir, "lib" ), "cmake" ) ) )
        {
            content.cmakePrefixDirs.insert( prefixDir );
            hasCMakePackage = true;
        }
    }
    if ( !hasCMakePackage && ( !includeDirs.empty() || !libDirs.empty() ) )
    {
        CORE::CString generatedDir = CORE::CombinePath( CORE::CombinePath( destDir, ".gucef-cargo" ), CORE::ExtractFilename( crateDir ) );
        TStringVector absoluteInclude, absoluteLib, libNames = toml.Get( meta + "lib-names" );
        for ( size_t i=0; i<includeDirs.size(); ++i )
            absoluteInclude.push_back( JoinCrateDir( crateDir, includeDirs[ i ] ) );
        for ( size_t i=0; i<libDirs.size(); ++i )
            absoluteLib.push_back( JoinCrateDir( crateDir, libDirs[ i ] ) );
        if ( libNames.empty() && !libDirs.empty() )
        {
            CORE::CString libName = toml.GetFirst( "lib.name" );
            libNames.push_back( ( libName.IsNULLOrEmpty() ? crateName : libName ).ReplaceChar( '-', '_' ) );
        }
        if ( WriteCMakePackage( generatedDir, moduleName, crateName, absoluteInclude, absoluteLib, libNames ) )
            content.cmakePrefixDirs.insert( generatedDir );
    }

    for ( size_t i=0; i<runtimeDirs.size(); ++i )
    {
        CORE::CString dir = JoinCrateDir( crateDir, runtimeDirs[ i ] );
        if ( CORE::DirExists( dir ) )
            content.runtimeLibraryDirs.insert( dir );
    }
    TStringVector debugDirs = GetPaths( toml, meta + "debug-symbol-dirs" );
    for ( size_t i=0; i<debugDirs.size(); ++i )
    {
        CORE::CString dir = JoinCrateDir( crateDir, debugDirs[ i ] );
        if ( CORE::DirExists( dir ) )
            content.debugSymbolDirs.insert( dir );
    }
    TStringVector moduleInfos = GetPaths( toml, meta + "module-info" );
    for ( size_t i=0; i<moduleInfos.size(); ++i )
    {
        CORE::CString file = JoinCrateDir( crateDir, moduleInfos[ i ] );
        if ( CORE::FileExists( file ) )
            content.moduleDefinitionFiles.insert( file );
    }
    CORE::CString buildFiles = toml.GetFirst( meta + "build-files-dir" );
    if ( !buildFiles.IsNULLOrEmpty() && IsPathInsideCrate( buildFiles ) && CORE::DirExists( JoinCrateDir( crateDir, buildFiles ) ) )
        content.buildFilesDir = JoinCrateDir( crateDir, buildFiles );
}

/*-------------------------------------------------------------------------*/

bool
CCargoPackageProvider::Describe( const CPackageFeed& feed      ,
                                 const CORE::CString& destDir  ,
                                 CPackageContent& content      )
{GUCEF_TRACE;

    CORE::CString::StringVector crates = ListSubDirs( destDir );
    CORE::CString::StringVector::const_iterator i = crates.begin();
    while ( i != crates.end() )
    {
        CORE::CString crateDir = CORE::CombinePath( destDir, *i );
        CORE::CString manifest = CORE::CombinePath( crateDir, "Cargo.toml" );
        CORE::CString text;
        if ( !(*i).StartsWith( "." ) && CORE::FileExists( manifest ) && ReadFile( manifest, text ) )
        {
            CTomlDocument toml;
            if ( toml.Load( text ) )
                DescribeCrate( crateDir, destDir, toml, content );
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CargoPackageProvider: Unable to read " + manifest );
        }
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CARGOPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
