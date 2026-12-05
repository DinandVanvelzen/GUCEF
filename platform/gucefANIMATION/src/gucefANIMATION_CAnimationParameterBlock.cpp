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

#include <math.h>

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#include "gucefANIMATION_CAnimationParameterBlock.h"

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

static bool
IsFiniteValue( Float32 value )
{
    return fabsf( value ) <= 3.0e38f;
}

/*-------------------------------------------------------------------------*/

static UInt32
ComponentCount( TAnimationParameterType type )
{
    if ( ANIMATIONPARAMETERTYPE_VECTOR3 == type )
        return 3;
    if ( ANIMATIONPARAMETERTYPE_VECTOR2 == type )
        return 2;
    return 1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationParameterBlock::SParameterInfo::SParameterInfo( void )
    : name()
    , type( ANIMATIONPARAMETERTYPE_FLOAT )
    , minimum( 0.0f )
    , maximum( 0.0f )
    , hasRange( false )
    , worldSpace( false )
{
    defaultValue[ 0 ] = defaultValue[ 1 ] = defaultValue[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CAnimationParameterBlock::SReference::SReference( void )
    : index( InvalidIndex )
    , component( 0 )
{

}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SReference::IsValid( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return InvalidIndex != index;
}

/*-------------------------------------------------------------------------*/

CAnimationParameterBlock::CAnimationParameterBlock( void )
    : m_infos()
    , m_indices()
    , m_values()
    , m_integers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationParameterBlock::Clear( void )
{GUCEF_TRACE;

    m_infos.clear();
    m_indices.clear();
    m_values.clear();
    m_integers.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationParameterBlock::AddParameter( const SParameterInfo& info )
{GUCEF_TRACE;

    if ( info.name.IsNULLOrEmpty() || info.name.HasChar( '.' ) >= 0 || m_indices.end() != m_indices.find( info.name ) )
        return InvalidIndex;
    if ( info.type < 0 || info.type >= ANIMATIONPARAMETERTYPE_COUNT )
        return InvalidIndex;
    if ( !IsFiniteValue( info.defaultValue[ 0 ] ) || !IsFiniteValue( info.defaultValue[ 1 ] ) || !IsFiniteValue( info.defaultValue[ 2 ] ) )
        return InvalidIndex;
    if ( info.hasRange && ( !IsFiniteValue( info.minimum ) || !IsFiniteValue( info.maximum ) || info.minimum > info.maximum ) )
        return InvalidIndex;

    const UInt32 index = static_cast< UInt32 >( m_infos.size() );
    m_infos.push_back( info );
    m_indices[ info.name ] = index;
    m_values.resize( 3 * ( index + 1 ), 0.0f );
    m_integers.resize( index + 1, 0 );
    // the default within the range
    SParameterInfo& stored = m_infos.back();
    if ( stored.hasRange && ( ANIMATIONPARAMETERTYPE_FLOAT == stored.type || ANIMATIONPARAMETERTYPE_INT == stored.type ) )
        stored.defaultValue[ 0 ] = ClampToRange( index, stored.defaultValue[ 0 ] );
    if ( ANIMATIONPARAMETERTYPE_INT == stored.type )
        stored.defaultValue[ 0 ] = floorf( stored.defaultValue[ 0 ] + 0.5f );
    if ( ANIMATIONPARAMETERTYPE_BOOL == stored.type )
        stored.defaultValue[ 0 ] = 0.0f != stored.defaultValue[ 0 ] ? 1.0f : 0.0f;
    if ( ANIMATIONPARAMETERTYPE_TRIGGER == stored.type )
        stored.defaultValue[ 0 ] = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
        m_values[ 3 * index + c ] = stored.defaultValue[ c ];
    m_integers[ index ] = static_cast< Int32 >( stored.defaultValue[ 0 ] );
    return index;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationParameterBlock::GetParameterCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_infos.size() );
}

/*-------------------------------------------------------------------------*/

const CAnimationParameterBlock::SParameterInfo&
CAnimationParameterBlock::GetParameterInfo( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    GUCEF_ANIMATION_ASSERT( index < m_infos.size() );
    return m_infos[ index ];
}

/*-------------------------------------------------------------------------*/

TAnimationParameterType
CAnimationParameterBlock::GetType( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return index < m_infos.size() ? m_infos[ index ].type : ANIMATIONPARAMETERTYPE_COUNT;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationParameterBlock::GetParameterIndex( const CORE::CString& name ) const
{GUCEF_TRACE;

    TIndexMap::const_iterator i = m_indices.find( name );
    return m_indices.end() != i ? (*i).second : InvalidIndex;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::ResolveReference( const CORE::CString& text, SReference& reference ) const
{GUCEF_TRACE;

    const Int32 dot = text.HasChar( '.' );
    const CORE::CString name = dot >= 0 ? text.SubstrFromRange( 0, static_cast< UInt32 >( dot ) ) : text;
    const UInt32 index = GetParameterIndex( name );
    if ( InvalidIndex == index )
        return false;
    UInt32 component = 0;
    if ( dot >= 0 )
    {
        const CORE::CString suffix = text.SubstrFromRange( static_cast< UInt32 >( dot ) + 1, text.Length() );
        if ( suffix == "x" )
            component = 0;
        else
        if ( suffix == "y" )
            component = 1;
        else
        if ( suffix == "z" )
            component = 2;
        else
            return false;
        if ( component >= ComponentCount( m_infos[ index ].type ) || ComponentCount( m_infos[ index ].type ) < 2 )
            return false;
    }
    reference.index = index;
    reference.component = component;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationParameterBlock::GetReferenceText( const SReference& reference ) const
{GUCEF_TRACE;

    if ( reference.index >= m_infos.size() )
        return CORE::CString::Empty;
    CORE::CString text = m_infos[ reference.index ].name;
    if ( ComponentCount( m_infos[ reference.index ].type ) > 1 )
    {
        static const char* const components[] = { ".x", ".y", ".z" };
        text += components[ reference.component < 3 ? reference.component : 0 ];
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::IsOfType( UInt32 index, TAnimationParameterType type ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return index < m_infos.size() && m_infos[ index ].type == type;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationParameterBlock::ClampToRange( UInt32 index, Float32 value ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const SParameterInfo& info = m_infos[ index ];
    if ( !info.hasRange )
        return value;
    if ( !( value > info.minimum ) )
        return info.minimum;
    return value < info.maximum ? value : info.maximum;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetFloat( UInt32 index, Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsOfType( index, ANIMATIONPARAMETERTYPE_FLOAT ) || !IsFiniteValue( value ) )
        return false;
    m_values[ 3 * index ] = ClampToRange( index, value );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationParameterBlock::GetFloat( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return IsOfType( index, ANIMATIONPARAMETERTYPE_FLOAT ) ? m_values[ 3 * index ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetInt( UInt32 index, Int32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsOfType( index, ANIMATIONPARAMETERTYPE_INT ) )
        return false;
    const SParameterInfo& info = m_infos[ index ];
    if ( info.hasRange )
    {
        const Int32 low = static_cast< Int32 >( ceilf( info.minimum ) );
        const Int32 high = static_cast< Int32 >( floorf( info.maximum ) );
        value = value < low ? low : ( value > high ? high : value );
    }
    m_integers[ index ] = value;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationParameterBlock::GetInt( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return IsOfType( index, ANIMATIONPARAMETERTYPE_INT ) ? m_integers[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetBool( UInt32 index, bool value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsOfType( index, ANIMATIONPARAMETERTYPE_BOOL ) )
        return false;
    m_integers[ index ] = value ? 1 : 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::GetBool( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return IsOfType( index, ANIMATIONPARAMETERTYPE_BOOL ) && 0 != m_integers[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetTrigger( UInt32 index ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsOfType( index, ANIMATIONPARAMETERTYPE_TRIGGER ) )
        return false;
    m_integers[ index ] = 1;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::ResetTrigger( UInt32 index ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsOfType( index, ANIMATIONPARAMETERTYPE_TRIGGER ) )
        return false;
    m_integers[ index ] = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::IsTriggerSet( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return IsOfType( index, ANIMATIONPARAMETERTYPE_TRIGGER ) && 0 != m_integers[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::IsTriggerFresh( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return IsOfType( index, ANIMATIONPARAMETERTYPE_TRIGGER ) && 1 == m_integers[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetVector2( UInt32 index, Float32 x, Float32 y ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsOfType( index, ANIMATIONPARAMETERTYPE_VECTOR2 ) || !IsFiniteValue( x ) || !IsFiniteValue( y ) )
        return false;
    m_values[ 3 * index ] = x;
    m_values[ 3 * index + 1 ] = y;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetVector3( UInt32 index, Float32 x, Float32 y, Float32 z ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsOfType( index, ANIMATIONPARAMETERTYPE_VECTOR3 ) || !IsFiniteValue( x ) || !IsFiniteValue( y ) || !IsFiniteValue( z ) )
        return false;
    m_values[ 3 * index ] = x;
    m_values[ 3 * index + 1 ] = y;
    m_values[ 3 * index + 2 ] = z;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::GetVector( UInt32 index, Float32& x, Float32& y, Float32& z ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsOfType( index, ANIMATIONPARAMETERTYPE_VECTOR2 ) && !IsOfType( index, ANIMATIONPARAMETERTYPE_VECTOR3 ) )
        return false;
    x = m_values[ 3 * index ];
    y = m_values[ 3 * index + 1 ];
    z = m_values[ 3 * index + 2 ];
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationParameterBlock::GetValue( const SReference& reference ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( reference.index >= m_infos.size() )
        return 0.0f;
    switch ( m_infos[ reference.index ].type )
    {
        case ANIMATIONPARAMETERTYPE_FLOAT:      return m_values[ 3 * reference.index ];
        case ANIMATIONPARAMETERTYPE_VECTOR2:
        case ANIMATIONPARAMETERTYPE_VECTOR3:    return m_values[ 3 * reference.index + ( reference.component < 3 ? reference.component : 0 ) ];
        case ANIMATIONPARAMETERTYPE_INT:
        case ANIMATIONPARAMETERTYPE_BOOL:       return static_cast< Float32 >( m_integers[ reference.index ] );
        case ANIMATIONPARAMETERTYPE_TRIGGER:    return 0 != m_integers[ reference.index ] ? 1.0f : 0.0f;
        default:                                return 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetFloat( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;

    return SetFloat( GetParameterIndex( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetInt( const CORE::CString& name, Int32 value )
{GUCEF_TRACE;

    return SetInt( GetParameterIndex( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetBool( const CORE::CString& name, bool value )
{GUCEF_TRACE;

    return SetBool( GetParameterIndex( name ), value );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetTrigger( const CORE::CString& name )
{GUCEF_TRACE;

    return SetTrigger( GetParameterIndex( name ) );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetVector2( const CORE::CString& name, Float32 x, Float32 y )
{GUCEF_TRACE;

    return SetVector2( GetParameterIndex( name ), x, y );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::SetVector3( const CORE::CString& name, Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    return SetVector3( GetParameterIndex( name ), x, y, z );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::CopyValuesFrom( const CAnimationParameterBlock& other ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( other.m_infos.size() != m_infos.size() || other.m_values.size() != m_values.size() || other.m_integers.size() != m_integers.size() )
        return false;
    for ( size_t v=0; v<m_values.size(); ++v )
        m_values[ v ] = other.m_values[ v ];
    for ( size_t i=0; i<m_integers.size(); ++i )
        m_integers[ i ] = other.m_integers[ i ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationParameterBlock::ResetToDefaults( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = static_cast< UInt32 >( m_infos.size() );
    for ( UInt32 i=0; i<count; ++i )
    {
        for ( UInt32 c=0; c<3; ++c )
            m_values[ 3 * i + c ] = m_infos[ i ].defaultValue[ c ];
        m_integers[ i ] = static_cast< Int32 >( m_infos[ i ].defaultValue[ 0 ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationParameterBlock::ClearTriggers( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = static_cast< UInt32 >( m_infos.size() );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( ANIMATIONPARAMETERTYPE_TRIGGER == m_infos[ i ].type )
            m_integers[ i ] = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationParameterBlock::AgeTriggers( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    // 1: set since the last end of an update, 2: kept from the update before
    const UInt32 count = static_cast< UInt32 >( m_infos.size() );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( ANIMATIONPARAMETERTYPE_TRIGGER == m_infos[ i ].type )
            m_integers[ i ] = 1 == m_integers[ i ] ? 2 : 0;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::Serialize( CORE::CDataNode& arrayNode ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_infos.size(); ++i )
    {
        const SParameterInfo& info = m_infos[ i ];
        CORE::CDataNode* node = arrayNode.AddChild( CORE::CString( "parameter" ), GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node ||
             !node->SetAttribute( "name", info.name ) ||
             !node->SetAttribute( "type", CORE::CString( ToString( info.type ) ) ) )
            return false;
        switch ( info.type )
        {
            case ANIMATIONPARAMETERTYPE_FLOAT:
                if ( !node->SetAttribute( "default", info.defaultValue[ 0 ] ) )
                    return false;
                break;
            case ANIMATIONPARAMETERTYPE_INT:
                if ( !node->SetAttribute( "default", static_cast< Int32 >( info.defaultValue[ 0 ] ) ) )
                    return false;
                break;
            case ANIMATIONPARAMETERTYPE_BOOL:
                if ( !node->SetAttribute( "default", 0.0f != info.defaultValue[ 0 ] ) )
                    return false;
                break;
            case ANIMATIONPARAMETERTYPE_VECTOR2:
            case ANIMATIONPARAMETERTYPE_VECTOR3:
                if ( !WriteFloat32ArrayMember( *node, "default", info.defaultValue, ComponentCount( info.type ) ) )
                    return false;
                break;
            default:
                break;
        }
        if ( info.hasRange && ( !node->SetAttribute( "min", info.minimum ) || !node->SetAttribute( "max", info.maximum ) ) )
            return false;
        if ( info.worldSpace && !node->SetAttribute( "space", CORE::CString( "world" ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationParameterBlock::Deserialize( const CORE::CDataNode& arrayNode, CORE::CString& problem )
{GUCEF_TRACE;

    CAnimationParameterBlock parsed;
    UInt32 position = 0;
    CORE::CDataNode::const_iterator i = arrayNode.ConstBegin();
    while ( i != arrayNode.ConstEnd() )
    {
        const CORE::CDataNode& node = *(*i);
        const CORE::CString where = "parameters[" + CORE::ToString( position ) + "]";
        SParameterInfo info;
        info.name = ReadStringMember( node, "name" );
        const CORE::CString typeName = ReadStringMember( node, "type" );
        if ( !FromString( typeName, info.type ) )
        {
            problem = where + " '" + info.name + "': unknown type \"" + typeName + "\"";
            return false;
        }

        const UInt32 components = ComponentCount( info.type );
        const CORE::CDataNode* defaultArray = node.FindChild( "default" );
        if ( GUCEF_NULL != defaultArray && GUCEF_DATATYPE_ARRAY == defaultArray->GetNodeType() )
        {
            if ( components < 2 || !ReadFloat32Array( *defaultArray, info.defaultValue, components ) )
            {
                problem = where + " '" + info.name + "': the default does not fit the type";
                return false;
            }
        }
        else
        {
            const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( "default" );
            if ( !value.IsNULLOrEmpty() )
            {
                if ( components > 1 || ANIMATIONPARAMETERTYPE_TRIGGER == info.type )
                {
                    problem = where + " '" + info.name + "': the default does not fit the type";
                    return false;
                }
                if ( ANIMATIONPARAMETERTYPE_BOOL == info.type )
                    info.defaultValue[ 0 ] = value.AsBool( false, true ) ? 1.0f : 0.0f;
                else
                    info.defaultValue[ 0 ] = value.AsFloat32( 0.0f, true );
            }
        }

        const CORE::CVariant& minimum = node.GetAttributeValueOrChildValueByName( "min" );
        const CORE::CVariant& maximum = node.GetAttributeValueOrChildValueByName( "max" );
        if ( !minimum.IsNULLOrEmpty() || !maximum.IsNULLOrEmpty() )
        {
            if ( ANIMATIONPARAMETERTYPE_FLOAT != info.type && ANIMATIONPARAMETERTYPE_INT != info.type )
            {
                problem = where + " '" + info.name + "': only float and int parameters have a range";
                return false;
            }
            info.hasRange = true;
            info.minimum = minimum.IsNULLOrEmpty() ? -3.0e38f : minimum.AsFloat32( 0.0f, true );
            info.maximum = maximum.IsNULLOrEmpty() ? 3.0e38f : maximum.AsFloat32( 0.0f, true );
        }
        const CORE::CString space = ReadStringMember( node, "space" );
        if ( !space.IsNULLOrEmpty() )
        {
            if ( !space.Equals( "world", false ) && !space.Equals( "local", false ) )
            {
                problem = where + " '" + info.name + "': unknown space \"" + space + "\"";
                return false;
            }
            info.worldSpace = space.Equals( "world", false );
        }

        if ( InvalidIndex == parsed.AddParameter( info ) )
        {
            problem = where + " '" + info.name + "': empty or repeated name, a '.' in the name, an empty range or a value that is not finite";
            return false;
        }
        ++position;
        ++i;
    }
    *this = parsed;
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
