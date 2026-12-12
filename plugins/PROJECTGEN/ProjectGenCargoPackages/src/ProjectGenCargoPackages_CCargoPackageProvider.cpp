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

#include <string>
#include <vector>
#include <map>
#include <set>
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

typedef std::vector< std::string > TStringVector;

/*-------------------------------------------------------------------------*/

static std::string
ToStd( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ByteSize() > 0 ? std::string( text.C_String(), text.ByteSize()-1 ) : std::string();
}

/*-------------------------------------------------------------------------*/

static CORE::CString
FromStd( const std::string& text )
{GUCEF_TRACE;

    return CORE::CString( text.c_str() );
}

/*-------------------------------------------------------------------------*/

static std::string
Trimmed( const std::string& text )
{GUCEF_TRACE;

    size_t start = text.find_first_not_of( " \t\r\n" );
    if ( start == std::string::npos )
        return std::string();
    size_t end = text.find_last_not_of( " \t\r\n" );
    return text.substr( start, end-start+1 );
}

/*-------------------------------------------------------------------------*/

static std::string
Lower( const std::string& text )
{GUCEF_TRACE;

    std::string result = text;
    for ( size_t i=0; i<result.size(); ++i )
        if ( result[ i ] >= 'A' && result[ i ] <= 'Z' )
            result[ i ] = (char) ( result[ i ] - 'A' + 'a' );
    return result;
}

/*-------------------------------------------------------------------------*/

static TStringVector
Split( const std::string& text, char separator )
{GUCEF_TRACE;

    TStringVector parts;
    size_t start = 0;
    while ( start <= text.size() )
    {
        size_t end = text.find( separator, start );
        if ( end == std::string::npos )
            end = text.size();
        std::string part = Trimmed( text.substr( start, end-start ) );
        if ( !part.empty() )
            parts.push_back( part );
        start = end + 1;
    }
    return parts;
}

/*-------------------------------------------------------------------------*/

static bool
StartsWithStd( const std::string& text, const char* prefix )
{GUCEF_TRACE;

    return 0 == text.compare( 0, strlen( prefix ), prefix );
}

/*-------------------------------------------------------------------------*/

static std::string
ReplaceAll( std::string text, const std::string& what, const std::string& with )
{GUCEF_TRACE;

    size_t pos = 0;
    while ( ( pos = text.find( what, pos ) ) != std::string::npos )
    {
        text.replace( pos, what.size(), with );
        pos += with.size();
    }
    return text;
}

/*-------------------------------------------------------------------------*/

static bool
ReadFile( const CORE::CString& path, std::string& content )
{GUCEF_TRACE;

    CORE::CString text;
    if ( !CORE::LoadTextFileAsString( path, text, true, "\n" ) )
        return false;
    content = ToStd( text );
    return true;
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
static std::string
GetRegistryUrl( const CPackageFeed& feed )
{GUCEF_TRACE;

    std::string url = ToStd( feed.GetAttribute( "Url" ) );
    if ( StartsWithStd( url, "sparse+" ) )
        url = url.substr( 7 );
    while ( !url.empty() && ( url[ url.size()-1 ] == '/' ) )
        url.erase( url.size()-1 );
    return url;
}

/*-------------------------------------------------------------------------*/

static std::vector< CORE::CString >
ListSubDirs( const CORE::CString& dir )
{GUCEF_TRACE;

    std::vector< CORE::CString > result;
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
    std::string text;                                       /**< the text of a string, the digits of a number */
    std::vector< CJsonValue > items;                        /**< the elements of an array, the values of an object */
    std::vector< std::string > keys;                        /**< the keys of an object, same order as items */

    const CJsonValue* Get( const char* key ) const
    {
        for ( size_t i=0; i<keys.size(); ++i )
            if ( keys[ i ] == key )
                return &items[ i ];
        return GUCEF_NULL;
    }

    std::string GetString( const char* key ) const
    {
        const CJsonValue* value = Get( key );
        return ( GUCEF_NULL != value && value->type == TYPE_STRING ) ? value->text : std::string();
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
    static bool Parse( const std::string& text, CJsonValue& value )
    {GUCEF_TRACE;

        CJsonParser parser( text );
        parser.SkipSpace();
        if ( !parser.ParseValue( value, 0 ) )
            return false;
        parser.SkipSpace();
        return parser.m_pos == text.size();
    }

    private:

    CJsonParser( const std::string& text ) : m_text( text ), m_pos( 0 ) {}

    void SkipSpace( void )
    {
        while ( m_pos < m_text.size() && ( m_text[ m_pos ] == ' ' || m_text[ m_pos ] == '\t' || m_text[ m_pos ] == '\r' || m_text[ m_pos ] == '\n' ) )
            ++m_pos;
    }

    bool Literal( const char* word )
    {
        size_t length = strlen( word );
        if ( 0 != m_text.compare( m_pos, length, word ) )
            return false;
        m_pos += length;
        return true;
    }

    static void AppendUtf8( std::string& out, unsigned long code )
    {
        if ( code < 0x80 )
            out += (char) code;
        else
        if ( code < 0x800 )
        {
            out += (char) ( 0xC0 | ( code >> 6 ) );
            out += (char) ( 0x80 | ( code & 0x3F ) );
        }
        else
        if ( code < 0x10000 )
        {
            out += (char) ( 0xE0 | ( code >> 12 ) );
            out += (char) ( 0x80 | ( ( code >> 6 ) & 0x3F ) );
            out += (char) ( 0x80 | ( code & 0x3F ) );
        }
        else
        {
            out += (char) ( 0xF0 | ( code >> 18 ) );
            out += (char) ( 0x80 | ( ( code >> 12 ) & 0x3F ) );
            out += (char) ( 0x80 | ( ( code >> 6 ) & 0x3F ) );
            out += (char) ( 0x80 | ( code & 0x3F ) );
        }
    }

    bool ParseHex4( unsigned long& code )
    {
        if ( m_pos + 4 > m_text.size() )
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

    bool ParseString( std::string& out )
    {
        if ( m_pos >= m_text.size() || m_text[ m_pos ] != '"' )
            return false;
        ++m_pos;
        out.clear();
        while ( m_pos < m_text.size() )
        {
            char c = m_text[ m_pos++ ];
            if ( c == '"' )
                return true;
            if ( c != '\\' )
            {
                out += c;
                continue;
            }
            if ( m_pos >= m_text.size() )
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
                    if ( code >= 0xD800 && code < 0xDC00 && m_pos + 1 < m_text.size() && m_text[ m_pos ] == '\\' && m_text[ m_pos+1 ] == 'u' )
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
        if ( depth > 64 || m_pos >= m_text.size() )
            return false;
        char c = m_text[ m_pos ];
        if ( c == '{' )
        {
            value.type = CJsonValue::TYPE_OBJECT;
            ++m_pos;
            SkipSpace();
            if ( m_pos < m_text.size() && m_text[ m_pos ] == '}' )
            {
                ++m_pos;
                return true;
            }
            while ( true )
            {
                std::string key;
                SkipSpace();
                if ( !ParseString( key ) )
                    return false;
                SkipSpace();
                if ( m_pos >= m_text.size() || m_text[ m_pos++ ] != ':' )
                    return false;
                SkipSpace();
                CJsonValue item;
                if ( !ParseValue( item, depth+1 ) )
                    return false;
                value.keys.push_back( key );
                value.items.push_back( item );
                SkipSpace();
                if ( m_pos >= m_text.size() )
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
            if ( m_pos < m_text.size() && m_text[ m_pos ] == ']' )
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
                if ( m_pos >= m_text.size() )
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
        while ( m_pos < m_text.size() && strchr( "+-0123456789.eE", m_text[ m_pos ] ) != GUCEF_NULL )
            ++m_pos;
        if ( start == m_pos )
            return false;
        value.type = CJsonValue::TYPE_NUMBER;
        value.text = m_text.substr( start, m_pos-start );
        return true;
    }

    const std::string& m_text;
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

    bool Load( const std::string& text )
    {GUCEF_TRACE;

        m_entries.clear();
        std::string table;
        TStringVector lines = SplitLines( text );
        for ( size_t i=0; i<lines.size(); ++i )
        {
            std::string line = Trimmed( StripComment( lines[ i ] ) );
            if ( line.empty() )
                continue;
            if ( line[ 0 ] == '[' )
            {
                if ( line.size() < 3 || line[ line.size()-1 ] != ']' )
                    return false;
                bool isArrayOfTables = line[ 1 ] == '[';
                table = Trimmed( line.substr( isArrayOfTables ? 2 : 1, line.size() - ( isArrayOfTables ? 4 : 2 ) ) );
                if ( isArrayOfTables )
                    table = "[[" + table + "]]";
                continue;
            }
            size_t equals = line.find( '=' );
            if ( equals == std::string::npos )
                return false;
            std::string key = Trimmed( line.substr( 0, equals ) );
            if ( key.size() > 1 && ( key[ 0 ] == '"' || key[ 0 ] == '\'' ) )
                key = key.substr( 1, key.size()-2 );
            std::string value = Trimmed( line.substr( equals+1 ) );
            // an array may continue on the next lines
            while ( !value.empty() && value[ 0 ] == '[' && !IsBalanced( value ) && i+1 < lines.size() )
                value += " " + Trimmed( StripComment( lines[ ++i ] ) );
            TStringVector parsed;
            if ( ParseValue( value, parsed ) )
                m_entries[ table.empty() ? key : table + "." + key ] = parsed;
        }
        return true;
    }

    bool Has( const std::string& key ) const
    {
        return m_entries.find( key ) != m_entries.end();
    }

    TStringVector Get( const std::string& key ) const
    {
        std::map< std::string, TStringVector >::const_iterator i = m_entries.find( key );
        return i == m_entries.end() ? TStringVector() : (*i).second;
    }

    std::string GetFirst( const std::string& key ) const
    {
        TStringVector values = Get( key );
        return values.empty() ? std::string() : values[ 0 ];
    }

    private:

    static TStringVector SplitLines( const std::string& text )
    {
        TStringVector lines;
        size_t start = 0;
        while ( start <= text.size() )
        {
            size_t end = text.find( '\n', start );
            if ( end == std::string::npos )
                end = text.size();
            lines.push_back( text.substr( start, end-start ) );
            start = end + 1;
        }
        return lines;
    }

    /** Removes a # comment, not the # inside a string */
    static std::string StripComment( const std::string& line )
    {
        char quote = 0;
        for ( size_t i=0; i<line.size(); ++i )
        {
            char c = line[ i ];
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
                return line.substr( 0, i );
        }
        return line;
    }

    static bool IsBalanced( const std::string& value )
    {
        int depth = 0;
        char quote = 0;
        for ( size_t i=0; i<value.size(); ++i )
        {
            char c = value[ i ];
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
    static bool ReadString( const std::string& text, size_t& pos, std::string& out )
    {
        char quote = text[ pos++ ];
        out.clear();
        while ( pos < text.size() )
        {
            char c = text[ pos++ ];
            if ( c == quote )
                return true;
            if ( c == '\\' && quote == '"' && pos < text.size() )
            {
                c = text[ pos++ ];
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

    static bool ParseValue( const std::string& value, TStringVector& parsed )
    {
        if ( value.empty() )
            return false;
        size_t pos = 0;
        if ( value[ 0 ] == '"' || value[ 0 ] == '\'' )
        {
            std::string text;
            if ( !ReadString( value, pos, text ) )
                return false;
            parsed.push_back( text );
            return true;
        }
        if ( value[ 0 ] == '[' )
        {
            ++pos;
            while ( pos < value.size() )
            {
                char c = value[ pos ];
                if ( c == ']' )
                    return true;
                if ( c == ' ' || c == '\t' || c == ',' )
                {
                    ++pos;
                    continue;
                }
                if ( c == '"' || c == '\'' )
                {
                    std::string text;
                    if ( !ReadString( value, pos, text ) )
                        return false;
                    parsed.push_back( text );
                    continue;
                }
                // not a list of strings
                return false;
            }
            return false;
        }
        if ( value[ 0 ] == '{' )
            return false;
        parsed.push_back( value );
        return true;
    }

    std::map< std::string, TStringVector > m_entries;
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
    std::string pre;                                        /**< the part behind the -, without it */

    SSemVer( void ) : major( 0 ), minor( 0 ), patch( 0 ), pre() {}
    SSemVer( unsigned long long ma, unsigned long long mi, unsigned long long pa ) : major( ma ), minor( mi ), patch( pa ), pre() {}
};

/*-------------------------------------------------------------------------*/

static bool
ParseNumber( const std::string& text, unsigned long long& number )
{GUCEF_TRACE;

    if ( text.empty() || text.size() > 19 )
        return false;
    number = 0;
    for ( size_t i=0; i<text.size(); ++i )
    {
        if ( text[ i ] < '0' || text[ i ] > '9' )
            return false;
        number = number * 10 + (unsigned long long) ( text[ i ] - '0' );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ParseSemVer( const std::string& text, SSemVer& version )
{GUCEF_TRACE;

    std::string core = text;
    size_t plus = core.find( '+' );
    if ( plus != std::string::npos )
        core.erase( plus );
    size_t dash = core.find( '-' );
    version.pre.clear();
    if ( dash != std::string::npos )
    {
        version.pre = core.substr( dash+1 );
        core.erase( dash );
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
    if ( a.pre.empty() && b.pre.empty() ) return 0;
    if ( a.pre.empty() ) return 1;
    if ( b.pre.empty() ) return -1;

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
            int order = idsA[ i ].compare( idsB[ i ] );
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
    std::string op;                                         /**< "^", "~", "=", ">", ">=", "<", "<=" */
    SSemVer version;
    int parts;                                              /**< how many parts of the version are given, 0 to 3 */
};

/*-------------------------------------------------------------------------*/

static bool
ParseComparator( const std::string& text, SComparator& comparator )
{GUCEF_TRACE;

    std::string rest = Trimmed( text );
    comparator.op = "^";
    static const char* ops[] = { ">=", "<=", ">", "<", "=", "^", "~" };
    for ( size_t i=0; i<sizeof(ops)/sizeof(ops[0]); ++i )
    {
        if ( StartsWithStd( rest, ops[ i ] ) )
        {
            comparator.op = ops[ i ];
            rest = Trimmed( rest.substr( strlen( ops[ i ] ) ) );
            break;
        }
    }
    comparator.version = SSemVer();
    comparator.parts = 0;
    if ( rest == "*" || rest.empty() )
        return rest == "*";

    std::string pre;
    size_t dash = rest.find( '-' );
    if ( dash != std::string::npos )
    {
        pre = rest.substr( dash+1 );
        rest.erase( dash );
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
    low.pre = c.parts == 3 ? c.version.pre : std::string();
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
SatisfiesRequirement( const std::string& requirement, const SSemVer& version, bool& valid )
{GUCEF_TRACE;

    valid = true;
    TStringVector texts = Split( requirement, ',' );
    std::vector< SComparator > comparators;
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
        if ( comparators[ i ].parts == 3 && !comparators[ i ].version.pre.empty() &&
             comparators[ i ].version.major == version.major && comparators[ i ].version.minor == version.minor && comparators[ i ].version.patch == version.patch )
            allowsPre = true;
    }
    if ( !version.pre.empty() && !allowsPre )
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
    std::string name;                                       /**< the crate that is needed, which is not always the name it is used by */
    std::string requirement;
    bool isNeeded;                                          /**< normal, not optional and not for one target only */
};

/*-------------------------------------------------------------------------*/

struct SIndexEntry
{
    std::string name;
    std::string version;
    SSemVer semver;
    std::string checksum;                                   /**< hex SHA-256 */
    bool yanked;
    std::vector< SIndexDependency > dependencies;
};

/*-------------------------------------------------------------------------*/

/** Where the index file of a crate is, relative to the root of the registry */
static std::string
GetIndexPath( const std::string& crateName )
{GUCEF_TRACE;

    std::string name = Lower( crateName );
    if ( name.size() == 1 )
        return "1/" + name;
    if ( name.size() == 2 )
        return "2/" + name;
    if ( name.size() == 3 )
        return "3/" + name.substr( 0, 1 ) + "/" + name;
    return name.substr( 0, 2 ) + "/" + name.substr( 2, 2 ) + "/" + name;
}

/*-------------------------------------------------------------------------*/

/** The prefix of the index path of a crate: the path without the name */
static std::string
GetIndexPrefix( const std::string& crateName, bool lowerCase )
{GUCEF_TRACE;

    std::string name = lowerCase ? Lower( crateName ) : crateName;
    if ( name.size() == 1 )
        return "1";
    if ( name.size() == 2 )
        return "2";
    if ( name.size() == 3 )
        return "3/" + name.substr( 0, 1 );
    return name.substr( 0, 2 ) + "/" + name.substr( 2, 2 );
}

/*-------------------------------------------------------------------------*/

static bool
IsValidCrateName( const std::string& name )
{GUCEF_TRACE;

    if ( name.empty() || name.size() > 64 )
        return false;
    for ( size_t i=0; i<name.size(); ++i )
    {
        char c = name[ i ];
        bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || c == '_' || c == '-';
        if ( !ok || ( i == 0 && ( c == '-' || ( c >= '0' && c <= '9' ) ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The crate a module is published as by projects/CI/scripts/ci_cargo.sh: lower case, with gucef- before names that do not start with gucef or gup */
static std::string
GetCrateNameOfModule( const std::string& moduleName )
{GUCEF_TRACE;

    std::string name = ReplaceAll( Lower( moduleName ), "_", "-" );
    if ( StartsWithStd( name, "gucef" ) || StartsWithStd( name, "gup" ) )
        return name;
    return "gucef-" + name;
}

/*-------------------------------------------------------------------------*/

static bool
IsValidChecksum( const std::string& hex )
{GUCEF_TRACE;

    if ( hex.size() != 64 )
        return false;
    for ( size_t i=0; i<hex.size(); ++i )
        if ( strchr( "0123456789abcdefABCDEF", hex[ i ] ) == GUCEF_NULL )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the index file of a crate: one JSON object per line, one per published version */
static bool
LoadIndexFile( const CPackageFeed& feed            ,
               const std::string& registryUrl      ,
               const std::string& crateName        ,
               const CORE::CString& workDir        ,
               std::vector< SIndexEntry >& entries )
{GUCEF_TRACE;

    if ( !IsValidCrateName( crateName ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: \"" + FromStd( crateName ) + "\" is not a valid crate name" );
        return false;
    }
    CORE::CString indexFilePath = CORE::CombinePath( workDir, FromStd( "index-" + Lower( crateName ) + ".json" ) );
    if ( !CIPackageProvider::FetchUrl( feed, FromStd( registryUrl + "/" + GetIndexPath( crateName ) ), indexFilePath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Unable to read the index of crate \"" + FromStd( crateName ) + "\" of feed \"" + feed.name + "\"" );
        return false;
    }
    std::string content;
    if ( !ReadFile( indexFilePath, content ) )
        return false;

    TStringVector lines = Split( content, '\n' );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        CJsonValue json;
        if ( !CJsonParser::Parse( lines[ i ], json ) || json.type != CJsonValue::TYPE_OBJECT )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Line " + CORE::ToString( (CORE::UInt32) i+1 ) + " of the index of crate \"" + FromStd( crateName ) + "\" is not valid JSON" );
            return false;
        }
        SIndexEntry entry;
        entry.name = json.GetString( "name" );
        entry.version = json.GetString( "vers" );
        entry.checksum = Lower( json.GetString( "cksum" ) );
        entry.yanked = json.GetBool( "yanked" );
        if ( Lower( entry.name ) != Lower( crateName ) || !ParseSemVer( entry.version, entry.semver ) || !IsValidChecksum( entry.checksum ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Line " + CORE::ToString( (CORE::UInt32) i+1 ) + " of the index of crate \"" + FromStd( crateName ) + "\" has no usable name, version or cksum" );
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
                if ( dependency.name.empty() )
                    dependency.name = dep.GetString( "name" );
                dependency.requirement = dep.GetString( "req" );
                std::string kind = dep.GetString( "kind" );
                const CJsonValue* target = dep.Get( "target" );
                dependency.isNeeded = !dep.GetBool( "optional" ) && ( kind.empty() || kind == "normal" ) &&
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
                      const std::string& registryUrl   ,
                      const CORE::CString& workDir     ,
                      std::string& downloadTemplate    )
{GUCEF_TRACE;

    CORE::CString configPath = CORE::CombinePath( workDir, ".cargo-config.json" );
    std::string content;
    CJsonValue config;
    if ( !CIPackageProvider::FetchUrl( feed, FromStd( registryUrl + "/config.json" ), configPath ) || !ReadFile( configPath, content ) ||
         !CJsonParser::Parse( content, config ) || config.type != CJsonValue::TYPE_OBJECT )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Unable to read config.json of feed \"" + feed.name + "\", is it a registry with the sparse protocol?" );
        return false;
    }
    downloadTemplate = config.GetString( "dl" );
    if ( downloadTemplate.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: config.json of feed \"" + feed.name + "\" has no dl" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The URL a crate is downloaded from: the markers of the template filled in, or the standard path behind a template without them */
static std::string
GetDownloadUrl( const std::string& downloadTemplate, const std::string& crateName, const std::string& version, const std::string& checksumHex )
{GUCEF_TRACE;

    static const char* markers[] = { "{crate}", "{version}", "{prefix}", "{lowerprefix}", "{sha256-checksum}" };
    bool hasMarker = false;
    for ( size_t i=0; i<sizeof(markers)/sizeof(markers[0]); ++i )
        if ( downloadTemplate.find( markers[ i ] ) != std::string::npos )
            hasMarker = true;
    if ( !hasMarker )
        return downloadTemplate + "/" + crateName + "/" + version + "/download";

    std::string url = ReplaceAll( downloadTemplate, "{crate}", crateName );
    url = ReplaceAll( url, "{version}", version );
    url = ReplaceAll( url, "{prefix}", GetIndexPrefix( crateName, false ) );
    url = ReplaceAll( url, "{lowerprefix}", GetIndexPrefix( crateName, true ) );
    return ReplaceAll( url, "{sha256-checksum}", checksumHex );
}

/*-------------------------------------------------------------------------*/

/** Splits the location "<crate>/<version>" a package of this provider has */
static bool
SplitLocation( const std::string& location, std::string& crateName, std::string& version )
{GUCEF_TRACE;

    size_t slash = location.find( '/' );
    if ( slash == std::string::npos || slash == 0 || slash+1 >= location.size() )
        return false;
    crateName = location.substr( 0, slash );
    version = location.substr( slash+1 );
    return IsValidCrateName( crateName ) && version.find_first_of( "/\\" ) == std::string::npos && version.find( ".." ) == std::string::npos;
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
    std::map< std::string, std::string > moduleOfCrate;
    CPackageFeed::TRequirementVector::const_iterator r = feed.requirements.begin();
    while ( r != feed.requirements.end() )
    {
        if ( !(*r).packageName.IsNULLOrEmpty() )
            wanted.push_back( ToStd( (*r).packageName ) );
        else
        if ( !(*r).moduleName.IsNULLOrEmpty() )
        {
            // a module is the crate that ci_cargo.sh makes of it
            std::string crateName = GetCrateNameOfModule( ToStd( (*r).moduleName ) );
            moduleOfCrate[ crateName ] = ToStd( (*r).moduleName );
            wanted.push_back( crateName );
        }
        ++r;
    }
    TStringVector extra = Split( ToStd( feed.GetAttribute( "Crates" ) ), ';' );
    wanted.insert( wanted.end(), extra.begin(), extra.end() );
    if ( wanted.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Feed \"" + feed.name + "\" does not say which crates it wants: a sparse registry cannot be listed. Use the Crates attribute, package requirements or a SetUrl" );
        return false;
    }

    std::string registryUrl = GetRegistryUrl( feed );
    if ( registryUrl.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Feed \"" + feed.name + "\" has no Url" );
        return false;
    }
    std::string ignored;
    if ( !LoadDownloadTemplate( feed, registryUrl, workDir, ignored ) )
        return false;

    // each crate with the requirements that are put on it, resolved in the order they are found
    typedef std::map< std::string, std::vector< SIndexEntry > > TIndexMap;
    TIndexMap indexes;
    std::map< std::string, SIndexEntry > chosen;
    std::vector< std::pair< std::string, std::string > > todo;
    for ( size_t i=0; i<wanted.size(); ++i )
        todo.push_back( std::make_pair( wanted[ i ], std::string( "*" ) ) );

    while ( !todo.empty() )
    {
        std::pair< std::string, std::string > item = todo.back();
        todo.pop_back();
        std::string key = Lower( item.first );

        std::map< std::string, SIndexEntry >::const_iterator known = chosen.find( key );
        if ( known != chosen.end() )
        {
            bool valid = true;
            if ( !SatisfiesRequirement( item.second, (*known).second.semver, valid ) || !valid )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Crate \"" + FromStd( item.first ) + "\" is needed in version " + FromStd( item.second ) +
                    " but version " + FromStd( (*known).second.version ) + " was chosen for another requirement" );
                return false;
            }
            continue;
        }

        TIndexMap::iterator index = indexes.find( key );
        if ( index == indexes.end() )
        {
            std::vector< SIndexEntry > entries;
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
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Feed \"" + feed.name + "\" has no version of crate \"" + FromStd( item.first ) + "\" that fits " + FromStd( item.second ) + " and is not yanked" );
            return false;
        }
        chosen[ key ] = *best;
        for ( size_t d=0; d<best->dependencies.size(); ++d )
            if ( best->dependencies[ d ].isNeeded )
                todo.push_back( std::make_pair( best->dependencies[ d ].name, best->dependencies[ d ].requirement ) );
    }

    std::map< std::string, SIndexEntry >::const_iterator c = chosen.begin();
    while ( c != chosen.end() )
    {
        const SIndexEntry& entry = (*c).second;
        CPackageRecord package;
        package.name = FromStd( entry.name );
        package.version = FromStd( entry.version );
        package.location = FromStd( entry.name + "/" + entry.version );
        package.checksum = FromStd( "sha256:" + entry.checksum );
        std::map< std::string, std::string >::const_iterator module = moduleOfCrate.find( (*c).first );
        if ( module != moduleOfCrate.end() )
            package.modules.insert( FromStd( (*module).second ) );
        for ( size_t d=0; d<entry.dependencies.size(); ++d )
            if ( entry.dependencies[ d ].isNeeded )
                package.dependencies.insert( FromStd( entry.dependencies[ d ].name ) );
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

    std::string crateName, version;
    if ( !SplitLocation( ToStd( package.location ), crateName, version ) )
    {
        crateName = ToStd( package.name );
        version = ToStd( package.version );
        if ( !IsValidCrateName( crateName ) || version.empty() || version.find_first_of( "/\\" ) != std::string::npos )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CargoPackageProvider: Package \"" + package.name + "\" has no usable location or name and version" );
            return false;
        }
    }

    std::string downloadTemplate;
    if ( !LoadDownloadTemplate( feed, GetRegistryUrl( feed ), CORE::StripFilename( destFilePath ), downloadTemplate ) )
        return false;
    std::string checksum = ToStd( package.checksum );
    checksum = StartsWithStd( checksum, "sha256:" ) ? checksum.substr( 7 ) : std::string();
    return FetchUrl( feed, FromStd( GetDownloadUrl( downloadTemplate, crateName, version, checksum ) ), destFilePath );
}

/*-------------------------------------------------------------------------*/

bool
CCargoPackageProvider::Unpack( const CPackageFeed& feed      ,
                               const CPackageRecord& package ,
                               const CORE::CString& filePath ,
                               const CORE::CString& destDir  )
{GUCEF_TRACE;

    std::string crateName = ToStd( package.name );
    if ( !IsValidCrateName( crateName ) || package.version.IsNULLOrEmpty() || ToStd( package.version ).find_first_of( "/\\" ) != std::string::npos ||
         ToStd( package.version ).find( ".." ) != std::string::npos )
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

    std::vector< CORE::CString > args;
    args.push_back( "-xzf" );
    args.push_back( filePath );
    args.push_back( "-C" );
    args.push_back( crateDir );
    args.push_back( "--strip-components=1" );
    args.push_back( "--no-same-owner" );
    if ( !RunProgram( "tar", args ) )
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
JoinCrateDir( const CORE::CString& crateDir, const std::string& relativePath )
{GUCEF_TRACE;

    std::string path = relativePath;
    while ( StartsWithStd( path, "./" ) )
        path = path.substr( 2 );
    if ( path.empty() || path == "." )
        return crateDir;
    return CORE::CombinePath( crateDir, FromStd( path ) );
}

/*-------------------------------------------------------------------------*/

/** Paths of a Cargo.toml that leave the crate are ignored */
static bool
IsPathInsideCrate( const std::string& path )
{GUCEF_TRACE;

    if ( path.empty() || path[ 0 ] == '/' || path[ 0 ] == '\\' || ( path.size() > 1 && path[ 1 ] == ':' ) )
        return false;
    TStringVector parts = Split( ReplaceAll( path, "\\", "/" ), '/' );
    for ( size_t i=0; i<parts.size(); ++i )
        if ( parts[ i ] == ".." )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

static TStringVector
GetPaths( const CTomlDocument& toml, const std::string& key )
{GUCEF_TRACE;

    TStringVector paths = toml.Get( key );
    TStringVector result;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        if ( IsPathInsideCrate( paths[ i ] ) )
            result.push_back( paths[ i ] );
        else
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CargoPackageProvider: The path \"" + FromStd( paths[ i ] ) + "\" of " + FromStd( key ) + " leaves the crate and is ignored" );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** A CMake package for a crate that offers headers and libraries but no CMake config files of its own */
static bool
WriteCMakePackage( const CORE::CString& prefixDir      ,
                   const std::string& moduleName       ,
                   const std::string& crateName        ,
                   const TStringVector& includeDirs    ,
                   const TStringVector& libDirs        ,
                   const TStringVector& libNames       )
{GUCEF_TRACE;

    CORE::CString configDir = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( prefixDir, "lib" ), "cmake" ), FromStd( moduleName ) );
    if ( !CORE::CreateDirs( configDir ) )
        return false;

    std::string config = "# Generated by ProjectGenCargoPackages from the Cargo.toml of crate " + crateName + "\n"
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
    return CORE::WriteStringAsTextFile( CORE::CombinePath( configDir, FromStd( moduleName + "Config.cmake" ) ), FromStd( config ), true, "\n", true );
}

/*-------------------------------------------------------------------------*/

static void
DescribeCrate( const CORE::CString& crateDir       ,
               const CORE::CString& destDir        ,
               const CTomlDocument& toml           ,
               CPackageContent& content            )
{GUCEF_TRACE;

    static const std::string meta = "package.metadata.gucef.";
    std::string crateName = toml.GetFirst( "package.name" );
    std::string moduleName = toml.GetFirst( meta + "module" );
    if ( moduleName.empty() )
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
    std::string prefix = toml.GetFirst( meta + "cmake-prefix" );
    if ( !prefix.empty() && IsPathInsideCrate( prefix == "." ? std::string( "x" ) : prefix ) )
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
            absoluteInclude.push_back( ToStd( JoinCrateDir( crateDir, includeDirs[ i ] ) ) );
        for ( size_t i=0; i<libDirs.size(); ++i )
            absoluteLib.push_back( ToStd( JoinCrateDir( crateDir, libDirs[ i ] ) ) );
        if ( libNames.empty() && !libDirs.empty() )
        {
            std::string libName = toml.GetFirst( "lib.name" );
            libNames.push_back( ReplaceAll( libName.empty() ? crateName : libName, "-", "_" ) );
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
    std::string buildFiles = toml.GetFirst( meta + "build-files-dir" );
    if ( !buildFiles.empty() && IsPathInsideCrate( buildFiles ) && CORE::DirExists( JoinCrateDir( crateDir, buildFiles ) ) )
        content.buildFilesDir = JoinCrateDir( crateDir, buildFiles );
}

/*-------------------------------------------------------------------------*/

bool
CCargoPackageProvider::Describe( const CPackageFeed& feed      ,
                                 const CORE::CString& destDir  ,
                                 CPackageContent& content      )
{GUCEF_TRACE;

    std::vector< CORE::CString > crates = ListSubDirs( destDir );
    std::vector< CORE::CString >::const_iterator i = crates.begin();
    while ( i != crates.end() )
    {
        CORE::CString crateDir = CORE::CombinePath( destDir, *i );
        CORE::CString manifest = CORE::CombinePath( crateDir, "Cargo.toml" );
        std::string text;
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
