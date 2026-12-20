/*
 *  gucefMATERIAL: the code of the custom nodes of a material graph as nodes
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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#include "gucefMATERIAL_CMaterialGraphCustomCode.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::vector< Int32 > TNodeIdVector;

/** A function of the language that is an op of the graph; an aggregate for the table */
struct SFunction
{
    const char* name;
    const char* op;
    UInt32 operands;
};

const SFunction Functions[] =
{
    { "abs", "abs", 1 }, { "acos", "acos", 1 }, { "asin", "asin", 1 }, { "atan", "atan", 1 }, { "atan2", "atan2", 2 }, { "ceil", "ceil", 1 },
    { "clamp", "clamp", 3 }, { "cos", "cos", 1 }, { "cross", "cross", 2 }, { "ddx", "ddx", 1 }, { "ddy", "ddy", 1 }, { "distance", "distance", 2 },
    { "dot", "dot", 2 }, { "exp", "exp", 1 }, { "exp2", "exp2", 1 }, { "floor", "floor", 1 }, { "fmod", "fmod", 2 }, { "frac", "frac", 1 },
    { "length", "length", 1 }, { "lerp", "lerp", 3 }, { "log", "log", 1 }, { "log2", "log2", 1 }, { "max", "max", 2 }, { "min", "min", 2 },
    { "normalize", "normalize", 1 }, { "pow", "pow", 2 }, { "round", "round", 1 }, { "rsqrt", "rsqrt", 1 }, { "saturate", "saturate", 1 },
    { "sign", "sign", 1 }, { "sin", "sin", 1 }, { "smoothstep", "smoothstep", 3 }, { "sqrt", "sqrt", 1 }, { "step", "step", 2 }, { "tan", "tan", 1 }
};

const char* const FloatTypes[] = { "float", "half", "min16float" };

const UInt32 MaxDepth = 64;         /**< of expressions in expressions */
const UInt32 MaxNodes = 4096;       /**< of the code of one node */

/*-------------------------------------------------------------------------*/

/** What an expression gives: a node, or a comparison that waits for the values to choose from */
class CValue
{
    public:

    Int32 node;
    UInt32 width;
    bool isInteger;                 /**< of integer numbers alone */
    CORE::CString comparison;       /**< the operator; empty for a node */
    Int32 right;                    /**< the node on the right side of the comparison */

    CValue( void )
        : node( -1 ), width( 0 ), isInteger( false ), comparison(), right( -1 )
    {GUCEF_TRACE;

    }
};
typedef GUCEF::vector< CValue > TValueVector;

/*-------------------------------------------------------------------------*/

/** Reads the code of one node and adds the nodes of it to the graph */
class CCodeReader
{
    public:

    CCodeReader( CMaterialGraph& graph, const CORE::CString& code );

    /** Adds an input of the node */
    void SetVariable( const CORE::CString& name, Int32 node, UInt32 width );

    bool Read( CValue& result );

    /** 'count' components of the value, with its scalar in each of them for a scalar */
    bool Widen( CValue& value, UInt32 count );

    const CORE::CString& GetProblem( void ) const;

    private:

    typedef GUCEF::map< CORE::CString, CValue > TVariableMap;

    static bool IsLetter( char c );
    static bool IsDigit( char c );

    bool Fail( const CORE::CString& problem );
    bool ReadComments( const CORE::CString& code );
    void SkipSpace( void );
    char Peek( void );
    bool Accept( const char* token );
    bool Expect( const char* token );
    CORE::CString ReadName( void );
    UInt32 GetTypeWidth( const CORE::CString& name ) const;

    bool AddNode( const char* op, const TValueVector& operands, CValue& result, const CORE::CDataNode* attributes = GUCEF_NULL );
    bool AddNode( const char* op, const CValue& a, CValue& result );
    bool AddNode( const char* op, const CValue& a, const CValue& b, CValue& result );
    bool AddSwizzle( const CValue& value, const CORE::CString& mask, CValue& result );
    bool AddNumber( Float32 number, CValue& result );
    bool IsNode( const CValue& value );

    bool ReadStatement( CValue& result, bool& isReturn );
    bool ReadDeclaration( UInt32 width );
    bool ReadAssignment( const CORE::CString& name );
    bool AssignComponents( CValue& variable, const CORE::CString& mask, CValue value );
    bool ReadExpression( CValue& result );
    bool ReadChoice( CValue& result );
    bool ReadComparison( CValue& result );
    bool ReadSum( CValue& result );
    bool ReadProduct( CValue& result );
    bool ReadSign( CValue& result );
    bool ReadPrimary( CValue& result );
    bool ReadNumber( CValue& result );
    bool ReadCall( const CORE::CString& name, CValue& result );
    bool Combine( char op, const CValue& left, const CValue& right, CValue& result );

    CCodeReader( const CCodeReader& src );              /**< not implemented */
    CCodeReader& operator=( const CCodeReader& src );   /**< not implemented */

    private:

    CMaterialGraph& m_graph;
    size_t m_firstNode;
    GUCEF::vector< char > m_code;       /**< without comments, ends with a 0 */
    size_t m_place;
    UInt32 m_depth;
    TVariableMap m_variables;
    CORE::CString m_problem;
};

/*-------------------------------------------------------------------------*/

CCodeReader::CCodeReader( CMaterialGraph& graph, const CORE::CString& code )
    : m_graph( graph )
    , m_firstNode( graph.nodes.size() )
    , m_code()
    , m_place( 0 )
    , m_depth( 0 )
    , m_variables()
    , m_problem()
{GUCEF_TRACE;

    ReadComments( code );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CCodeReader::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

void
CCodeReader::SetVariable( const CORE::CString& name, Int32 node, UInt32 width )
{GUCEF_TRACE;

    CValue value;
    value.node = node;
    value.width = width;
    m_variables[ name ] = value;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::IsLetter( char c )
{GUCEF_TRACE;

    return ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || '_' == c;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::IsDigit( char c )
{GUCEF_TRACE;

    return c >= '0' && c <= '9';
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::Fail( const CORE::CString& problem )
{GUCEF_TRACE;

    // the first one is the cause of the others
    if ( m_problem.IsNULLOrEmpty() )
        m_problem = problem;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadComments( const CORE::CString& code )
{GUCEF_TRACE;

    const char* text = code.C_String();
    while ( 0 != *text )
    {
        if ( '/' == text[ 0 ] && '/' == text[ 1 ] )
        {
            while ( 0 != *text && '\n' != *text )
                ++text;
            continue;
        }
        if ( '/' == text[ 0 ] && '*' == text[ 1 ] )
        {
            const char* end = strstr( text + 2, "*/" );
            if ( GUCEF_NULL == end )
            {
                m_code.push_back( 0 );
                return Fail( "a comment has no end" );
            }
            m_code.push_back( ' ' );
            text = end + 2;
            continue;
        }
        m_code.push_back( *text );
        ++text;
    }
    m_code.push_back( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCodeReader::SkipSpace( void )
{GUCEF_TRACE;

    while ( ' ' == m_code[ m_place ] || '\t' == m_code[ m_place ] || '\r' == m_code[ m_place ] || '\n' == m_code[ m_place ] )
        ++m_place;
}

/*-------------------------------------------------------------------------*/

char
CCodeReader::Peek( void )
{GUCEF_TRACE;

    SkipSpace();
    return m_code[ m_place ];
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::Accept( const char* token )
{GUCEF_TRACE;

    SkipSpace();
    const size_t length = strlen( token );
    if ( 0 != strncmp( &m_code[ m_place ], token, length ) )
        return false;
    m_place += length;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::Expect( const char* token )
{GUCEF_TRACE;

    if ( Accept( token ) )
        return true;
    const CORE::CString found = 0 == m_code[ m_place ] ? CORE::CString( "the end of the code" ) : "'" + CORE::CString( &m_code[ m_place ], 1 ) + "'";
    return Fail( "there is " + found + " where '" + token + "' is expected" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCodeReader::ReadName( void )
{GUCEF_TRACE;

    SkipSpace();
    const size_t start = m_place;
    if ( IsLetter( m_code[ m_place ] ) )
        while ( IsLetter( m_code[ m_place ] ) || IsDigit( m_code[ m_place ] ) )
            ++m_place;
    return m_place > start ? CORE::CString( &m_code[ start ], (UInt32) ( m_place - start ) ) : CORE::CString();
}

/*-------------------------------------------------------------------------*/

UInt32
CCodeReader::GetTypeWidth( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<sizeof( FloatTypes ) / sizeof( FloatTypes[ 0 ] ); ++t )
    {
        if ( name == FloatTypes[ t ] )
            return 1;
        for ( UInt32 width=1; width<=4; ++width )
            if ( name == FloatTypes[ t ] + CORE::ToString( width ) )
                return width;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::IsNode( const CValue& value )
{GUCEF_TRACE;

    return value.comparison.IsNULLOrEmpty() && value.node >= 0 ? true : Fail( "a comparison is only the condition of ? :" );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::AddNode( const char* op, const TValueVector& operands, CValue& result, const CORE::CDataNode* attributes )
{GUCEF_TRACE;

    TNodeIdVector in;
    GUCEF::vector< UInt32 > widths;
    bool isInteger = !operands.empty();
    for ( size_t i=0; i<operands.size(); ++i )
    {
        if ( !IsNode( operands[ i ] ) )
            return false;
        in.push_back( operands[ i ].node );
        widths.push_back( operands[ i ].width );
        isInteger = isInteger && operands[ i ].isInteger;
    }
    const CORE::CDataNode none;
    const UInt32 width = CMaterialGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : none );
    if ( 0 == width )
        return Fail( CORE::CString( "the numbers of components do not fit '" ) + op + "'" );
    if ( m_graph.nodes.size() - m_firstNode >= MaxNodes )
        return Fail( "the code is too long" );
    CValue value;
    value.node = m_graph.AddNode( op, in, width, attributes );
    value.width = width;
    value.isInteger = isInteger;
    result = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::AddNode( const char* op, const CValue& a, CValue& result )
{GUCEF_TRACE;

    return AddNode( op, TValueVector( 1, a ), result );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::AddNode( const char* op, const CValue& a, const CValue& b, CValue& result )
{GUCEF_TRACE;

    TValueVector operands( 1, a );
    operands.push_back( b );
    return AddNode( op, operands, result );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::AddSwizzle( const CValue& value, const CORE::CString& mask, CValue& result )
{GUCEF_TRACE;

    if ( !IsNode( value ) )
        return false;
    // the graph has the constants 0 and 1 as components, the language has not
    Int32 components[ 4 ];
    const Int32 count = CMaterialGraph::ParseSwizzle( mask, components );
    bool isSwizzle = count > 0;
    for ( Int32 c=0; c<count; ++c )
        isSwizzle = isSwizzle && components[ c ] >= 0 && (UInt32) components[ c ] < value.width;
    if ( !isSwizzle )
        return Fail( "'." + mask + "' is not a swizzle of " + CORE::ToString( value.width ) + " components" );
    CORE::CDataNode attributes;
    attributes.SetAttribute( "mask", mask );
    return AddNode( "swizzle", TValueVector( 1, value ), result, &attributes );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::AddNumber( Float32 number, CValue& result )
{GUCEF_TRACE;

    if ( m_graph.nodes.size() - m_firstNode >= MaxNodes )
        return Fail( "the code is too long" );
    CValue value;
    value.node = m_graph.AddConstant( &number, 1 );
    value.width = 1;
    result = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::Widen( CValue& value, UInt32 count )
{GUCEF_TRACE;

    if ( !IsNode( value ) )
        return false;
    value.isInteger = false;
    if ( value.width == count )
        return true;
    if ( 1 != value.width )
        return Fail( "a value of " + CORE::ToString( value.width ) + " components is used as one of " + CORE::ToString( count ) );
    return AddSwizzle( value, CORE::CString( "xxxx", count ), value );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::Read( CValue& result )
{GUCEF_TRACE;

    if ( !m_problem.IsNULLOrEmpty() )
        return false;
    bool isReturn = false;
    if ( CORE::CString( &m_code[ 0 ] ).HasSubstr( "return" ) < 0 )
    {
        // one expression
        if ( !ReadExpression( result ) || !IsNode( result ) )
            return false;
    }
    else
        while ( !isReturn )
        {
            if ( 0 == Peek() )
                return Fail( "the code does not end with a return" );
            if ( !Accept( ";" ) && !ReadStatement( result, isReturn ) )
                return false;
        }
    while ( Accept( ";" ) )
    {
    }
    return 0 == Peek() ? true : Fail( "there is code behind the result" );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadStatement( CValue& result, bool& isReturn )
{GUCEF_TRACE;

    CORE::CString name = ReadName();
    if ( name.IsNULLOrEmpty() )
        return Fail( "'" + CORE::CString( &m_code[ m_place ], 1 ) + "' does not start a statement" );
    if ( "return" == name )
    {
        isReturn = true;
        return ReadExpression( result ) && IsNode( result ) && Expect( ";" );
    }
    if ( "const" == name )
    {
        name = ReadName();
        if ( 0 == GetTypeWidth( name ) )
            return Fail( "there is no type '" + name + "'" );
    }
    const UInt32 width = GetTypeWidth( name );
    return width > 0 ? ReadDeclaration( width ) : ReadAssignment( name );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadDeclaration( UInt32 width )
{GUCEF_TRACE;

    do
    {
        const CORE::CString name = ReadName();
        if ( name.IsNULLOrEmpty() || GetTypeWidth( name ) > 0 )
            return Fail( "a declaration has no name" );
        CValue value;
        value.width = width;
        // a variable without a value has to get one before it is read
        if ( Accept( "=" ) && ( !ReadExpression( value ) || !Widen( value, width ) ) )
            return false;
        m_variables[ name ] = value;
    }
    while ( Accept( "," ) );
    return Expect( ";" );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadAssignment( const CORE::CString& name )
{GUCEF_TRACE;

    TVariableMap::iterator variable = m_variables.find( name );
    if ( variable == m_variables.end() )
        return Fail( "'" + name + "' is not known" );
    const CORE::CString mask = Accept( "." ) ? ReadName() : CORE::CString();
    char op = 0;
    if ( !Accept( "=" ) )
    {
        op = Peek();
        if ( '+' != op && '-' != op && '*' != op && '/' != op )
            return Expect( "=" );
        ++m_place;
        if ( !Expect( "=" ) )
            return false;
    }
    CValue value;
    if ( !ReadExpression( value ) )
        return false;
    CValue& target = (*variable).second;
    if ( 0 != op )
    {
        CValue old = target;
        if ( old.node < 0 )
            return Fail( "'" + name + "' has no value" );
        if ( ( !mask.IsNULLOrEmpty() && !AddSwizzle( target, mask, old ) ) || !Combine( op, old, value, value ) )
            return false;
    }
    if ( mask.IsNULLOrEmpty() )
    {
        if ( !Widen( value, target.width ) )
            return false;
        target = value;
    }
    else
    if ( !AssignComponents( target, mask, value ) )
        return false;
    return Expect( ";" );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::AssignComponents( CValue& variable, const CORE::CString& mask, CValue value )
{GUCEF_TRACE;

    Int32 components[ 4 ];
    const Int32 count = CMaterialGraph::ParseSwizzle( mask, components );
    if ( count < 1 || !Widen( value, (UInt32) count ) )
        return Fail( "'." + mask + "' cannot be assigned to" );
    Int32 sources[ 4 ] = { -1, -1, -1, -1 };
    for ( Int32 c=0; c<count; ++c )
    {
        if ( components[ c ] < 0 || (UInt32) components[ c ] >= variable.width || sources[ components[ c ] ] >= 0 )
            return Fail( "'." + mask + "' cannot be assigned to" );
        sources[ components[ c ] ] = c;
    }
    static const char* const names[ 4 ] = { "x", "y", "z", "w" };
    TValueVector parts;
    for ( UInt32 c=0; c<variable.width; ++c )
    {
        if ( sources[ c ] < 0 && variable.node < 0 )
            return Fail( "a component of a variable has no value" );
        CValue part;
        if ( !AddSwizzle( sources[ c ] < 0 ? variable : value, names[ sources[ c ] < 0 ? (Int32) c : sources[ c ] ], part ) )
            return false;
        parts.push_back( part );
    }
    return 1 == parts.size() ? ( variable = parts[ 0 ], true ) : AddNode( "append", parts, variable );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadExpression( CValue& result )
{GUCEF_TRACE;

    if ( m_depth >= MaxDepth )
        return Fail( "the expressions are too deep" );
    ++m_depth;
    const bool isRead = ReadChoice( result );
    --m_depth;
    return isRead;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadChoice( CValue& result )
{GUCEF_TRACE;

    if ( !ReadComparison( result ) )
        return false;
    if ( !Accept( "?" ) )
        return true;
    const CValue condition = result;
    if ( condition.comparison.IsNULLOrEmpty() )
        return Fail( "the condition of ? : is not a comparison" );
    CValue yes, no;
    if ( !ReadExpression( yes ) || !Expect( ":" ) || !ReadExpression( no ) )
        return false;

    // the op has the values for a > b, a == b and a < b
    const CORE::CString& op = condition.comparison;
    CValue sides[ 2 ];
    sides[ 0 ].node = condition.node;
    sides[ 1 ].node = condition.right;
    sides[ 0 ].width = sides[ 1 ].width = 1;
    TValueVector operands( sides, sides + 2 );
    operands.push_back( ">" == op || ">=" == op || "!=" == op ? yes : no );
    operands.push_back( ">=" == op || "<=" == op || "==" == op ? yes : no );
    operands.push_back( "<" == op || "<=" == op || "!=" == op ? yes : no );
    CORE::CDataNode attributes;
    attributes.SetAttribute( "threshold", 0.0f );
    if ( !AddNode( "if", operands, result, &attributes ) )
        return false;
    result.isInteger = yes.isInteger && no.isInteger;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadComparison( CValue& result )
{GUCEF_TRACE;

    if ( !ReadSum( result ) )
        return false;
    static const char* const operators[] = { "<=", ">=", "==", "!=", "<", ">" };
    for ( size_t o=0; o<sizeof( operators ) / sizeof( operators[ 0 ] ); ++o )
    {
        if ( !Accept( operators[ o ] ) )
            continue;
        CValue right;
        if ( !ReadSum( right ) || !IsNode( result ) || !IsNode( right ) )
            return false;
        if ( 1 != result.width || 1 != right.width )
            return Fail( "a comparison of vectors" );
        result.comparison = operators[ o ];
        result.right = right.node;
        return true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::Combine( char op, const CValue& left, const CValue& right, CValue& result )
{GUCEF_TRACE;

    if ( '/' == op && left.isInteger && right.isInteger )
        return Fail( "a division of integers" );
    return AddNode( '+' == op ? "add" : ( '-' == op ? "sub" : ( '*' == op ? "mul" : "div" ) ), left, right, result );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadSum( CValue& result )
{GUCEF_TRACE;

    if ( !ReadProduct( result ) )
        return false;
    for ( char op = Peek(); '+' == op || '-' == op; op = Peek() )
    {
        ++m_place;
        CValue right;
        if ( !ReadProduct( right ) || !Combine( op, result, right, result ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadProduct( CValue& result )
{GUCEF_TRACE;

    if ( !ReadSign( result ) )
        return false;
    for ( char op = Peek(); '*' == op || '/' == op; op = Peek() )
    {
        ++m_place;
        CValue right;
        if ( !ReadSign( right ) || !Combine( op, result, right, result ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadSign( CValue& result )
{GUCEF_TRACE;

    bool isNegative = false;
    for ( char sign = Peek(); '+' == sign || '-' == sign; sign = Peek() )
    {
        ++m_place;
        if ( sign == m_code[ m_place ] )
            return Fail( "the operators ++ and --" );
        isNegative = isNegative != ( '-' == sign );
    }
    if ( !ReadPrimary( result ) )
        return false;
    return !isNegative || AddNode( "negate", result, result );
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadPrimary( CValue& result )
{GUCEF_TRACE;

    const char first = Peek();
    if ( IsDigit( first ) || ( '.' == first && IsDigit( m_code[ m_place + 1 ] ) ) )
    {
        if ( !ReadNumber( result ) )
            return false;
    }
    else
    if ( Accept( "(" ) )
    {
        if ( !ReadExpression( result ) || !Expect( ")" ) )
            return false;
    }
    else
    {
        const CORE::CString name = ReadName();
        if ( name.IsNULLOrEmpty() )
            return Fail( 0 == first ? CORE::CString( "the code ends in an expression" ) : "'" + CORE::CString( &first, 1 ) + "' in an expression" );
        if ( Accept( "(" ) )
        {
            if ( !ReadCall( name, result ) )
                return false;
        }
        else
        {
            TVariableMap::const_iterator variable = m_variables.find( name );
            if ( variable == m_variables.end() )
                return Fail( "'" + name + "' is not known" );
            if ( (*variable).second.node < 0 )
                return Fail( "'" + name + "' has no value" );
            result = (*variable).second;
        }
    }
    while ( Accept( "." ) )
    {
        const CORE::CString mask = ReadName();
        if ( !AddSwizzle( result, mask, result ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadNumber( CValue& result )
{GUCEF_TRACE;

    const size_t start = m_place;
    bool isInteger = true;
    while ( IsDigit( m_code[ m_place ] ) )
        ++m_place;
    if ( '.' == m_code[ m_place ] )
    {
        isInteger = false;
        ++m_place;
        while ( IsDigit( m_code[ m_place ] ) )
            ++m_place;
    }
    if ( 'e' == m_code[ m_place ] || 'E' == m_code[ m_place ] )
    {
        isInteger = false;
        ++m_place;
        if ( '+' == m_code[ m_place ] || '-' == m_code[ m_place ] )
            ++m_place;
        if ( !IsDigit( m_code[ m_place ] ) )
            return Fail( "a number has no exponent" );
        while ( IsDigit( m_code[ m_place ] ) )
            ++m_place;
    }
    const CORE::CString digits( &m_code[ start ], (UInt32) ( m_place - start ) );
    // a number that starts with 0 and has more digits is octal
    if ( isInteger && digits.Length() > 1 && '0' == m_code[ start ] )
        return Fail( "the number " + digits + " is not decimal" );
    const char suffix = m_code[ m_place ];
    if ( 'f' == suffix || 'F' == suffix || 'h' == suffix || 'H' == suffix )
    {
        isInteger = false;
        ++m_place;
    }
    if ( IsLetter( m_code[ m_place ] ) || IsDigit( m_code[ m_place ] ) )
        return Fail( "the number " + digits + CORE::CString( &m_code[ m_place ], 1 ) + " is not a float" );
    if ( !AddNumber( CORE::StringToFloat( digits ), result ) )
        return false;
    result.isInteger = isInteger;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCodeReader::ReadCall( const CORE::CString& name, CValue& result )
{GUCEF_TRACE;

    TValueVector operands;
    if ( !Accept( ")" ) )
    {
        do
        {
            CValue operand;
            if ( !ReadExpression( operand ) || !IsNode( operand ) )
                return false;
            operands.push_back( operand );
        }
        while ( Accept( "," ) );
        if ( !Expect( ")" ) )
            return false;
    }

    const UInt32 width = GetTypeWidth( name );
    if ( width > 0 )
    {
        UInt32 components = 0;
        for ( size_t i=0; i<operands.size(); ++i )
            components += operands[ i ].width;
        if ( components != width )
            return Fail( "'" + name + "' has " + CORE::ToString( components ) + " components" );
        if ( 1 == operands.size() )
            result = operands[ 0 ];
        else
        if ( !AddNode( "append", operands, result ) )
            return false;
        result.isInteger = false;
        return true;
    }

    const UInt32 count = (UInt32) operands.size();
    if ( "mad" == name && 3 == count )
        return AddNode( "mul", operands[ 0 ], operands[ 1 ], result ) && AddNode( "add", result, operands[ 2 ], result );
    if ( "rcp" == name && 1 == count )
    {
        CValue one;
        return AddNumber( 1.0f, one ) && AddNode( "div", one, operands[ 0 ], result );
    }
    if ( "reflect" == name && 2 == count )
    {
        // i - 2 * dot( n, i ) * n
        CValue along;
        return AddNode( "dot", operands[ 1 ], operands[ 0 ], along ) && AddNode( "add", along, along, along ) && AddNode( "mul", operands[ 1 ], along, along ) &&
               AddNode( "sub", operands[ 0 ], along, result );
    }
    for ( size_t f=0; f<sizeof( Functions ) / sizeof( Functions[ 0 ] ); ++f )
        if ( name == Functions[ f ].name )
            return Functions[ f ].operands == count ? AddNode( Functions[ f ].op, operands, result ) : Fail( "'" + name + "' has " + CORE::ToString( count ) + " operands" );
    return Fail( "the function '" + name + "' is not known" );
}

}; /* namespace {anonymous} */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphCustomCode::CMaterialGraphCustomCode( const CMaterialGraph& graph )
    : m_graph( graph )
    , m_lowered()
    , m_hasCode( false )
    , m_problem()
{GUCEF_TRACE;

    for ( size_t i=0; i<graph.nodes.size() && !m_hasCode; ++i )
        m_hasCode = "custom" == graph.nodes[ i ].op;
    if ( !m_hasCode )
        return;
    m_lowered = graph;
    Lower( m_lowered, m_problem );
}

/*-------------------------------------------------------------------------*/

CMaterialGraphCustomCode::~CMaterialGraphCustomCode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CMaterialGraph&
CMaterialGraphCustomCode::GetGraph( void ) const
{GUCEF_TRACE;

    return m_hasCode ? m_lowered : m_graph;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMaterialGraphCustomCode::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCustomCode::Lower( CMaterialGraph& graph, CORE::CString& problem )
{GUCEF_TRACE;

    bool isLowered = true;
    const size_t count = graph.nodes.size();
    for ( size_t i=0; i<count; ++i )
    {
        if ( "custom" != graph.nodes[ i ].op )
            continue;
        const CMaterialGraph::SNode node = graph.nodes[ i ];
        const size_t size = graph.nodes.size();
        const CORE::CString language = node.attributes.GetAttributeValueOrChildValueByName( "language" ).AsString( "hlsl" );
        CORE::CString reason;
        if ( "hlsl" != language )
            reason = "the language is " + language;
        else
        {
            CCodeReader reader( graph, node.attributes.GetAttributeValueOrChildValueByName( "code" ).AsString() );
            CORE::CString::StringVector names;
            node.attributes.GetValuesOfChildByName( "inputNames", names );
            // a texture is no value: the code does not know its name
            for ( size_t n=0; n<names.size() && n<node.in.size(); ++n )
                if ( "textureObject" != graph.nodes[ node.in[ n ] ].op )
                    reader.SetVariable( names[ n ], node.in[ n ], graph.nodes[ node.in[ n ] ].width );
            CValue result;
            if ( reader.Read( result ) && reader.Widen( result, node.width ) )
            {
                // the node keeps its id
                CMaterialGraph::SNode& copy = graph.nodes[ i ];
                copy.op = "swizzle";
                copy.in.assign( 1, result.node );
                copy.attributes = CORE::CDataNode();
                copy.attributes.SetAttribute( "mask", CORE::CString( "xyzw", node.width ) );
                continue;
            }
            reason = reader.GetProblem();
            graph.nodes.resize( size );
        }
        if ( isLowered )
            problem = "the code of the node " + CORE::ToString( (UInt32) i ) + ": " + reason;
        isLowered = false;
    }
    return isLowered;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
