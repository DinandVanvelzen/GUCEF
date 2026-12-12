/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include "gucefGUI_CGuiEffect.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_uniformTypeNames[] = { "float", "vec2", "vec3", "vec4", "mat3" };
const CGuiEffect::EUniformType g_uniformTypes[] = { CGuiEffect::UNIFORM_FLOAT, CGuiEffect::UNIFORM_VEC2, CGuiEffect::UNIFORM_VEC3,
                                                    CGuiEffect::UNIFORM_VEC4, CGuiEffect::UNIFORM_MAT3 };

/** A text value of a node: an attribute, else a child with a value */
CString
ReadText( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGuiEffect::CSampler::CSampler( void )
    : m_name()
    , m_type( SAMPLER_2D )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiEffect::CSampler::CSampler( const CString& name, ESamplerType type )
    : m_name( name )
    , m_type( type )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CGuiEffect::CSampler::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

CGuiEffect::ESamplerType
CGuiEffect::CSampler::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

CGuiEffect::CUniform::CUniform( void )
    : m_name()
    , m_type( UNIFORM_FLOAT )
    , m_count( 1 )
    , m_offset( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiEffect::CUniform::CUniform( const CString& name, EUniformType type, UInt32 count, UInt32 offset )
    : m_name( name )
    , m_type( type )
    , m_count( count )
    , m_offset( offset )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CGuiEffect::CUniform::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

CGuiEffect::EUniformType
CGuiEffect::CUniform::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiEffect::CUniform::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiEffect::CUniform::GetOffset( void ) const
{GUCEF_TRACE;

    return m_offset;
}

/*-------------------------------------------------------------------------*/

CGuiEffect::CGuiEffect( void )
    : m_name()
    , m_source()
    , m_samplers()
    , m_uniforms()
    , m_valueCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGuiEffect::Clear( void )
{GUCEF_TRACE;

    m_name.Clear();
    m_source.Clear();
    m_samplers.clear();
    m_uniforms.clear();
    m_valueCount = 0;
}

/*-------------------------------------------------------------------------*/

void
CGuiEffect::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiEffect::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CGuiEffect::SetSource( const CString& source )
{GUCEF_TRACE;

    m_source = source;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiEffect::GetSource( void ) const
{GUCEF_TRACE;

    return m_source;
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::IsValidName( const CString& name )
{GUCEF_TRACE;

    // a GLSL name that is not reserved for the driver or for GLSL itself
    if ( name.IsNULLOrEmpty() || name.StartsWith( "gucef_" ) || name.StartsWith( "gl_" ) )
        return false;
    const char* c = name.C_String();
    for ( UInt32 i=0; i<name.Length(); ++i )
    {
        const char ch = c[ i ];
        const bool letter = ( ch >= 'a' && ch <= 'z' ) || ( ch >= 'A' && ch <= 'Z' ) || ch == '_';
        const bool digit = ch >= '0' && ch <= '9';
        if ( !letter && !( digit && i > 0 ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::AddSampler( const CString& name, ESamplerType type )
{GUCEF_TRACE;

    if ( !IsValidName( name ) || FindSampler( name ) >= 0 || FindUniform( name ) >= 0 )
        return false;
    const CSampler sampler( name, type );
    m_samplers.push_back( sampler );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::AddUniform( const CString& name, EUniformType type, UInt32 count )
{GUCEF_TRACE;

    if ( !IsValidName( name ) || count < 1 || FindSampler( name ) >= 0 || FindUniform( name ) >= 0 || 0 == GetValuesPerElement( type ) )
        return false;
    const CUniform uniform( name, type, count, m_valueCount );
    m_uniforms.push_back( uniform );
    m_valueCount += count * GetValuesPerElement( type );
    return true;
}

/*-------------------------------------------------------------------------*/

const CGuiEffect::TSamplerVector&
CGuiEffect::GetSamplers( void ) const
{GUCEF_TRACE;

    return m_samplers;
}

/*-------------------------------------------------------------------------*/

const CGuiEffect::TUniformVector&
CGuiEffect::GetUniforms( void ) const
{GUCEF_TRACE;

    return m_uniforms;
}

/*-------------------------------------------------------------------------*/

Int32
CGuiEffect::FindSampler( const CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_samplers.size(); ++i )
        if ( m_samplers[ i ].GetName() == name )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CGuiEffect::FindUniform( const CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_uniforms.size(); ++i )
        if ( m_uniforms[ i ].GetName() == name )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiEffect::GetValueCount( void ) const
{GUCEF_TRACE;

    return m_valueCount;
}

/*-------------------------------------------------------------------------*/

void
CGuiEffect::MakeParameters( CEffectParameters& parameters ) const
{GUCEF_TRACE;

    parameters.GetTextures().assign( m_samplers.size(), CString::Empty );
    parameters.GetValues().assign( m_valueCount, 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::SetTexture( CEffectParameters& parameters, const CString& sampler, const CString& textureAlias ) const
{GUCEF_TRACE;

    const Int32 index = FindSampler( sampler );
    if ( index < 0 )
        return false;
    if ( parameters.GetTextures().size() != m_samplers.size() )
        parameters.GetTextures().resize( m_samplers.size() );
    parameters.GetTextures()[ index ] = textureAlias;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::SetUniform( CEffectParameters& parameters, const CString& uniform, const Float32* values, UInt32 count ) const
{GUCEF_TRACE;

    const Int32 index = FindUniform( uniform );
    if ( index < 0 || GUCEF_NULL == values )
        return false;
    const CUniform& u = m_uniforms[ index ];
    if ( count > u.GetCount() * GetValuesPerElement( u.GetType() ) )
        return false;
    if ( parameters.GetValues().size() != m_valueCount )
        parameters.GetValues().resize( m_valueCount, 0.0f );
    for ( UInt32 i=0; i<count; ++i )
        parameters.GetValues()[ u.GetOffset() + i ] = values[ i ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::SetUniform( CEffectParameters& parameters, const CString& uniform, Float32 value ) const
{GUCEF_TRACE;

    return SetUniform( parameters, uniform, &value, 1 );
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::IsValid( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty() && !m_source.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::IsValid( const CEffectParameters& parameters ) const
{GUCEF_TRACE;

    return IsValid() && parameters.GetTextures().size() == m_samplers.size() && parameters.GetValues().size() == m_valueCount;
}

/*-------------------------------------------------------------------------*/

CString
CGuiEffect::GetGlslBody( void ) const
{GUCEF_TRACE;

    CString body = "uniform vec2 gucef_Size;\nuniform float gucef_Scale;\n";
    for ( UInt32 i=0; i<(UInt32)m_samplers.size(); ++i )
        body += CString( SAMPLER_CUBE == m_samplers[ i ].GetType() ? "uniform samplerCube " : "uniform sampler2D " ) + m_samplers[ i ].GetName() + ";\n";
    for ( UInt32 i=0; i<(UInt32)m_uniforms.size(); ++i )
    {
        const CUniform& u = m_uniforms[ i ];
        body += CString( "uniform " ) + GetGlslTypeName( u.GetType() ) + " " + u.GetName();
        if ( u.GetCount() > 1 )
            body += "[" + CORE::ToString( u.GetCount() ) + "]";
        body += ";\n";
    }
    body += "#line 1\n";
    body += m_source;
    body += "\n";
    return body;
}

/*-------------------------------------------------------------------------*/

const char*
CGuiEffect::GetGlslTypeName( EUniformType type )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<sizeof( g_uniformTypes ) / sizeof( g_uniformTypes[ 0 ] ); ++i )
        if ( g_uniformTypes[ i ] == type )
            return g_uniformTypeNames[ i ];
    return "float";
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiEffect::GetValuesPerElement( EUniformType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case UNIFORM_FLOAT: return 1;
        case UNIFORM_VEC2: return 2;
        case UNIFORM_VEC3: return 3;
        case UNIFORM_VEC4: return 4;
        case UNIFORM_MAT3: return 9;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::SaveConfig( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", m_name );
    node.SetAttribute( "source", m_source );
    CORE::CDataNode* samplers = node.AddChild( "samplers", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* uniforms = node.AddChild( "uniforms", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == samplers || GUCEF_NULL == uniforms )
        return false;
    for ( UInt32 i=0; i<(UInt32)m_samplers.size(); ++i )
    {
        CORE::CDataNode* sampler = samplers->AddChild( "sampler", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == sampler )
            return false;
        sampler->SetAttribute( "name", m_samplers[ i ].GetName() );
        sampler->SetAttribute( "type", SAMPLER_CUBE == m_samplers[ i ].GetType() ? "cube" : "2d" );
    }
    for ( UInt32 i=0; i<(UInt32)m_uniforms.size(); ++i )
    {
        CORE::CDataNode* uniform = uniforms->AddChild( "uniform", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == uniform )
            return false;
        uniform->SetAttribute( "name", m_uniforms[ i ].GetName() );
        uniform->SetAttribute( "type", GetGlslTypeName( m_uniforms[ i ].GetType() ) );
        uniform->SetAttribute( "count", m_uniforms[ i ].GetCount() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiEffect::LoadConfig( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CGuiEffect read;
    read.m_name = ReadText( node, "name" );
    read.m_source = ReadText( node, "source" );
    const CORE::CDataNode* samplers = node.FindChild( "samplers" );
    for ( const CORE::CDataNode* s = GUCEF_NULL != samplers ? samplers->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != s; s = s->GetNext() )
    {
        const CString type = ReadText( *s, "type" ).Lowercase();
        if ( type != "2d" && type != "cube" )
            return false;
        if ( !read.AddSampler( ReadText( *s, "name" ), type == "cube" ? SAMPLER_CUBE : SAMPLER_2D ) )
            return false;
    }
    const CORE::CDataNode* uniforms = node.FindChild( "uniforms" );
    for ( const CORE::CDataNode* u = GUCEF_NULL != uniforms ? uniforms->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != u; u = u->GetNext() )
    {
        const CString typeName = ReadText( *u, "type" ).Lowercase();
        Int32 type = -1;
        for ( UInt32 i=0; i<sizeof( g_uniformTypes ) / sizeof( g_uniformTypes[ 0 ] ); ++i )
            if ( typeName == g_uniformTypeNames[ i ] )
                type = (Int32) g_uniformTypes[ i ];
        const UInt32 count = u->GetAttributeValueOrChildValueByName( "count" ).AsUInt32( 1, true );
        if ( type < 0 || !read.AddUniform( ReadText( *u, "name" ), (EUniformType) type, count ) )
            return false;
    }
    if ( !read.IsValid() )
        return false;
    *this = read;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
