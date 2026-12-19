/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefANIMATION_CRigLiteralParser.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
Trimmed( const CORE::CString& text )
{GUCEF_TRACE;

    return text.Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

/** Whether the text is a struct text "( ... )" */
static bool
IsStructText( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString trimmed = Trimmed( text );
    const UInt32 length = trimmed.Length();
    return length >= 2 && '(' == trimmed[ 0 ] && ')' == trimmed[ length - 1 ];
}

/*-------------------------------------------------------------------------*/

/** The numbers of a struct text by key: the keys that are present are read, the others keep what 'values' holds */
static bool
ReadKeyedNumbers( const CORE::CString& text, const char* const* keys, UInt32 keyCount, const UInt32* targets, Float64* values )
{GUCEF_TRACE;

    CORE::CString::StringVector memberKeys;
    CORE::CString::StringVector memberValues;
    if ( !CRigLiteralParser::SplitStruct( text, memberKeys, memberValues ) )
        return false;
    Float64 parsed[ 16 ];
    bool seen[ 16 ];
    for ( UInt32 i=0; i<16; ++i )
        seen[ i ] = false;
    for ( size_t m=0; m<memberKeys.size(); ++m )
    {
        const CORE::CString key = memberKeys[ m ].Lowercase();
        bool matched = false;
        for ( UInt32 k=0; k<keyCount && k<16; ++k )
        {
            if ( key == keys[ k ] )
            {
                if ( !CRigLiteralParser::ParseNumber( memberValues[ m ], parsed[ targets[ k ] ] ) )
                    return false;
                seen[ targets[ k ] ] = true;
                matched = true;
                break;
            }
        }
        if ( !matched && !key.IsNULLOrEmpty() )
            return false;
    }
    for ( UInt32 i=0; i<16; ++i )
    {
        if ( seen[ i ] )
            values[ i ] = parsed[ i ];
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CRigLiteralParser::Unquote( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString trimmed = Trimmed( text );
    const UInt32 length = trimmed.Length();
    if ( length >= 2 && ( ( '"' == trimmed[ 0 ] && '"' == trimmed[ length - 1 ] ) || ( '\'' == trimmed[ 0 ] && '\'' == trimmed[ length - 1 ] ) ) )
        return trimmed.SubstrFromRange( 1, length - 1 );
    return trimmed;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::ParseBool( const CORE::CString& text, bool& value )
{GUCEF_TRACE;

    const CORE::CString lower = Trimmed( text ).Lowercase();
    if ( "true" == lower || "1" == lower )
    {
        value = true;
        return true;
    }
    if ( "false" == lower || "0" == lower )
    {
        value = false;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::ParseNumber( const CORE::CString& text, Float64& value )
{GUCEF_TRACE;

    const CORE::CString trimmed = Trimmed( text );
    const UInt32 length = trimmed.Length();
    bool digit = false;
    for ( UInt32 i=0; i<length; ++i )
    {
        const char c = trimmed[ i ];
        if ( c >= '0' && c <= '9' )
            digit = true;
        else
        if ( '+' != c && '-' != c && '.' != c && 'e' != c && 'E' != c )
            return false;
    }
    if ( !digit )
        return false;
    value = CORE::StringToDouble( trimmed, 0.0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::SplitStruct( const CORE::CString& text, CORE::CString::StringVector& keys, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    keys.clear();
    values.clear();
    if ( !IsStructText( text ) )
        return false;
    const CORE::CString trimmed = Trimmed( text );
    const UInt32 end = trimmed.Length() - 1;
    UInt32 depth = 0;
    bool quoted = false;
    UInt32 start = 1;
    for ( UInt32 i=1; i<=end; ++i )
    {
        const char c = i < end ? trimmed[ i ] : ',';
        if ( '"' == c )
            quoted = !quoted;
        if ( quoted )
            continue;
        if ( '(' == c )
            ++depth;
        else
        if ( ')' == c && i < end )
        {
            if ( 0 == depth )
                return false;
            --depth;
        }
        else
        if ( ',' == c && 0 == depth )
        {
            const CORE::CString member = trimmed.SubstrFromRange( start, i );
            start = i + 1;
            if ( Trimmed( member ).IsNULLOrEmpty() )
                continue;
            // a key is a name made of letters, digits and underscores before the first '='
            const Int32 equals = member.HasChar( '=' );
            bool isKey = equals > 0;
            for ( Int32 k=0; isKey && k<equals; ++k )
            {
                const char kc = member[ (UInt32) k ];
                if ( !( ( kc >= 'a' && kc <= 'z' ) || ( kc >= 'A' && kc <= 'Z' ) || ( kc >= '0' && kc <= '9' ) || '_' == kc || ' ' == kc || '.' == kc ) )
                    isKey = false;
            }
            if ( isKey )
            {
                keys.push_back( Trimmed( member.SubstrToIndex( (UInt32) equals ) ) );
                values.push_back( Trimmed( member.SubstrFromRange( (UInt32) equals + 1, member.Length() ) ) );
            }
            else
            {
                keys.push_back( CORE::CString() );
                values.push_back( Trimmed( member ) );
            }
        }
    }
    return 0 == depth && !quoted;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::ParseVector( const CORE::CString& text, MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    static const char* const keys[ 6 ] = { "x", "y", "z", "pitch", "yaw", "roll" };
    static const UInt32 targets[ 6 ] = { 0, 1, 2, 0, 1, 2 };
    Float64 numbers[ 16 ];
    for ( UInt32 i=0; i<3; ++i )
        numbers[ i ] = value.GetComponent( i );
    if ( !ReadKeyedNumbers( text, keys, 6, targets, numbers ) )
        return false;
    value = MATH::TFloat32Vector3D( static_cast< Float32 >( numbers[ 0 ] ), static_cast< Float32 >( numbers[ 1 ] ), static_cast< Float32 >( numbers[ 2 ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::ParseQuaternion( const CORE::CString& text, MATH::TFloat32Quaternion& value )
{GUCEF_TRACE;

    static const char* const keys[ 4 ] = { "x", "y", "z", "w" };
    static const UInt32 targets[ 4 ] = { 0, 1, 2, 3 };
    Float64 numbers[ 16 ] = { value.x, value.y, value.z, value.w };
    if ( !ReadKeyedNumbers( text, keys, 4, targets, numbers ) )
        return false;
    value = MATH::TFloat32Quaternion::FromXYZW( static_cast< Float32 >( numbers[ 0 ] ), static_cast< Float32 >( numbers[ 1 ] ),
                                                static_cast< Float32 >( numbers[ 2 ] ), static_cast< Float32 >( numbers[ 3 ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::ParseTransform( const CORE::CString& text, CRigValue::TTransform& value )
{GUCEF_TRACE;

    CORE::CString::StringVector keys;
    CORE::CString::StringVector values;
    if ( !SplitStruct( text, keys, values ) )
        return false;
    CRigValue::TTransform result = value;
    for ( size_t i=0; i<keys.size(); ++i )
    {
        const CORE::CString key = keys[ i ].Lowercase();
        if ( "rotation" == key )
        {
            if ( !ParseQuaternion( values[ i ], result.rotation ) )
                return false;
        }
        else
        if ( "translation" == key )
        {
            MATH::TFloat32Vector3D translation = result.position;
            if ( !ParseVector( values[ i ], translation ) )
                return false;
            result.position = translation;
        }
        else
        if ( "scale3d" == key || "scale" == key )
        {
            if ( !ParseVector( values[ i ], result.scale ) )
                return false;
        }
        else
            return false;
    }
    value = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::ParseItem( const CORE::CString& text, CORE::CString& name, CORE::CString& typeName )
{GUCEF_TRACE;

    const CORE::CString trimmed = Trimmed( text );
    if ( IsStructText( trimmed ) )
    {
        CORE::CString::StringVector keys;
        CORE::CString::StringVector values;
        if ( !SplitStruct( trimmed, keys, values ) )
            return false;
        CORE::CString foundName;
        CORE::CString foundType = "Bone";
        for ( size_t i=0; i<keys.size(); ++i )
        {
            const CORE::CString key = keys[ i ].Lowercase();
            if ( "name" == key )
                foundName = Unquote( values[ i ] );
            else
            if ( "type" == key )
                foundType = Unquote( values[ i ] );
        }
        name = foundName;
        typeName = foundType;
        return true;
    }
    name = Unquote( trimmed );
    typeName = "Bone";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::ParseItemList( const CORE::CString& text, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    const CORE::CString trimmed = Trimmed( text );
    if ( trimmed.IsNULLOrEmpty() )
        return true;
    CORE::CString::StringVector keys;
    CORE::CString::StringVector values;
    if ( !SplitStruct( trimmed, keys, values ) )
        return false;
    for ( size_t i=0; i<values.size(); ++i )
    {
        CORE::CString name;
        CORE::CString typeName;
        if ( !ParseItem( values[ i ], name, typeName ) )
            return false;
        names.push_back( name );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigLiteralParser::GuessType( const CORE::CString& text, TRigValueType& type )
{GUCEF_TRACE;

    bool boolValue = false;
    Float64 number = 0.0;
    if ( ParseBool( text, boolValue ) && !ParseNumber( text, number ) )
    {
        type = RIGVALUE_BOOL;
        return true;
    }
    if ( ParseNumber( text, number ) )
    {
        type = RIGVALUE_FLOAT;
        return true;
    }
    if ( !IsStructText( text ) )
        return false;
    const CORE::CString lower = Trimmed( text ).Lowercase();
    CRigValue::TTransform transform;
    MATH::TFloat32Quaternion quaternion;
    MATH::TFloat32Vector3D vector;
    if ( lower.HasSubstr( "rotation=" ) >= 0 && ParseTransform( text, transform ) )
        type = RIGVALUE_TRANSFORM;
    else
    if ( lower.HasSubstr( "w=" ) >= 0 && ParseQuaternion( text, quaternion ) )
        type = RIGVALUE_QUATERNION;
    else
    if ( ParseVector( text, vector ) )
        type = RIGVALUE_VECTOR;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
