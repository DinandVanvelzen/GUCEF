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

#include <string.h>

#include "assetpluginUSD_CUsdTextTypeName.h"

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

CUsdTextTypeName::CUsdTextTypeName( void )
    : m_family( FAMILY_UNKNOWN )
    , m_scalarType( CUsdValue::SCALAR_DOUBLE )
    , m_shape( CUsdValue::SHAPE_SCALAR )
    , m_dimension( 1 )
    , m_isArray( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** The precision suffix of a vector type name: d double, f float, h half, i int */
static bool
PrecisionFromSuffix( char suffix, CUsdValue::EScalarType& scalar )
{GUCEF_TRACE;

    switch ( suffix )
    {
        case 'd': scalar = CUsdValue::SCALAR_DOUBLE; return true;
        case 'f': scalar = CUsdValue::SCALAR_FLOAT; return true;
        case 'h': scalar = CUsdValue::SCALAR_HALF; return true;
        case 'i': scalar = CUsdValue::SCALAR_INT; return true;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTypeName::Parse( const CORE::CString& typeName, CUsdTextTypeName& out )
{GUCEF_TRACE;

    out = CUsdTextTypeName();
    CORE::CString name = typeName;
    const UInt32 size = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    if ( size > 2 && '[' == name.C_String()[ size - 2 ] && ']' == name.C_String()[ size - 1 ] )
    {
        out.m_isArray = true;
        name = CORE::CString( name.C_String(), size - 2 );
    }

    // the scalar names and the scalar types in the same order
    static const char* const scalarNames[] = { "bool", "uchar", "int", "uint", "int64", "uint64", "half", "float", "double", "timecode" };
    static const CUsdValue::EScalarType scalarTypes[] =
    {
        CUsdValue::SCALAR_BOOL, CUsdValue::SCALAR_UCHAR, CUsdValue::SCALAR_INT, CUsdValue::SCALAR_UINT, CUsdValue::SCALAR_INT64,
        CUsdValue::SCALAR_UINT64, CUsdValue::SCALAR_HALF, CUsdValue::SCALAR_FLOAT, CUsdValue::SCALAR_DOUBLE, CUsdValue::SCALAR_TIMECODE
    };
    for ( UInt32 i=0; i<sizeof( scalarNames ) / sizeof( scalarNames[ 0 ] ); ++i )
    {
        if ( name == scalarNames[ i ] )
        {
            out.m_family = FAMILY_NUMERIC;
            out.m_scalarType = scalarTypes[ i ];
            return true;
        }
    }
    if ( "string" == name ) { out.m_family = FAMILY_STRING; return true; }
    if ( "token" == name ) { out.m_family = FAMILY_TOKEN; return true; }
    if ( "asset" == name ) { out.m_family = FAMILY_ASSET; return true; }
    if ( "pathExpression" == name ) { out.m_family = FAMILY_PATH_EXPRESSION; return true; }
    // a dictionary and an opaque value have no array form
    if ( "dictionary" == name ) { out.m_family = FAMILY_DICTIONARY; return !out.m_isArray; }
    if ( "opaque" == name || "group" == name ) { out.m_family = FAMILY_OPAQUE; return !out.m_isArray; }
    if ( "matrix2d" == name || "matrix3d" == name || "matrix4d" == name )
    {
        out.m_family = FAMILY_NUMERIC;
        out.m_shape = CUsdValue::SHAPE_MATRIX;
        out.m_scalarType = CUsdValue::SCALAR_DOUBLE;
        out.m_dimension = (UInt32) ( name.C_String()[ 6 ] - '0' );
        return true;
    }
    if ( "frame4d" == name )
    {
        out.m_family = FAMILY_NUMERIC;
        out.m_shape = CUsdValue::SHAPE_MATRIX;
        out.m_scalarType = CUsdValue::SCALAR_DOUBLE;
        out.m_dimension = 4;
        return true;
    }
    const UInt32 nameSize = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    const char* bytes = name.C_String();
    if ( 5 == nameSize && 0 == memcmp( bytes, "quat", 4 ) && PrecisionFromSuffix( bytes[ 4 ], out.m_scalarType ) && CUsdValue::SCALAR_INT != out.m_scalarType )
    {
        out.m_family = FAMILY_NUMERIC;
        out.m_shape = CUsdValue::SHAPE_QUATERNION;
        out.m_dimension = 4;
        return true;
    }
    // the plain vectors (float3), the roles with a precision suffix (point3f, color4h, texCoord2d)
    static const char* const roles[] = { "point", "vector", "normal", "color", "texCoord" };
    UInt32 roleLength = 0;
    for ( UInt32 r=0; r<sizeof( roles ) / sizeof( roles[ 0 ] ); ++r )
    {
        const UInt32 length = (UInt32) strlen( roles[ r ] );
        if ( nameSize == length + 2 && 0 == memcmp( bytes, roles[ r ], length ) )
            roleLength = length;
    }
    if ( roleLength > 0 )
    {
        const char digit = bytes[ roleLength ];
        if ( digit >= '2' && digit <= '4' && PrecisionFromSuffix( bytes[ roleLength + 1 ], out.m_scalarType ) && CUsdValue::SCALAR_INT != out.m_scalarType )
        {
            out.m_family = FAMILY_NUMERIC;
            out.m_shape = CUsdValue::SHAPE_VECTOR;
            out.m_dimension = (UInt32) ( digit - '0' );
            return true;
        }
        return false;
    }
    static const char* const vectorPrefixes[] = { "double", "float", "half", "int" };
    static const CUsdValue::EScalarType vectorTypes[] = { CUsdValue::SCALAR_DOUBLE, CUsdValue::SCALAR_FLOAT, CUsdValue::SCALAR_HALF, CUsdValue::SCALAR_INT };
    for ( UInt32 v=0; v<sizeof( vectorPrefixes ) / sizeof( vectorPrefixes[ 0 ] ); ++v )
    {
        const UInt32 length = (UInt32) strlen( vectorPrefixes[ v ] );
        if ( nameSize == length + 1 && 0 == memcmp( bytes, vectorPrefixes[ v ], length ) && bytes[ length ] >= '2' && bytes[ length ] <= '4' )
        {
            out.m_family = FAMILY_NUMERIC;
            out.m_shape = CUsdValue::SHAPE_VECTOR;
            out.m_scalarType = vectorTypes[ v ];
            out.m_dimension = (UInt32) ( bytes[ length ] - '0' );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CUsdTextTypeName::EFamily
CUsdTextTypeName::GetFamily( void ) const
{GUCEF_TRACE;

    return m_family;
}

/*-------------------------------------------------------------------------*/

CUsdValue::EScalarType
CUsdTextTypeName::GetScalarType( void ) const
{GUCEF_TRACE;

    return m_scalarType;
}

/*-------------------------------------------------------------------------*/

CUsdValue::EShape
CUsdTextTypeName::GetShape( void ) const
{GUCEF_TRACE;

    return m_shape;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdTextTypeName::GetDimension( void ) const
{GUCEF_TRACE;

    return m_dimension;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTypeName::IsArray( void ) const
{GUCEF_TRACE;

    return m_isArray;
}

/*-------------------------------------------------------------------------*/

CUsdTextTypeName
CUsdTextTypeName::GetElementType( void ) const
{GUCEF_TRACE;

    CUsdTextTypeName element( *this );
    element.m_isArray = false;
    return element;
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
