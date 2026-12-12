/*
 *  guidriverRmlUIOpenGL: GUI backend using RmlUi drawing with OpenGL 3.3, OpenGL ES 3 or WebGL 2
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

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    #include <GLES3/gl3.h>
    #define GUIDRIVERRMLUIGL_GLES_ONLY
#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    #include <GLES3/gl32.h>
    #define GUIDRIVERRMLUIGL_GLES_ONLY
#else
    #include "RmlUi_Include_GL3.h"
#endif

#include <string.h>

#include <RmlUi/Core/Variant.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H
#include "guidriverRmlUI_CRmlUIEffectDraw.h"
#define GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H
#endif /* GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H ? */

#include "guidriverRmlUIOpenGL_CRmlUIOpenGLRenderInterface.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERRMLUIGL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_glslesHeader = "#version 300 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\nprecision highp samplerCube;\n";
const char* const g_glslHeader = "#version 330\n";

/** The vertex program of every effect: the one of RmlUi's renderer, with its attribute names and uniforms */
const char* const g_effectVertexProgram =
    "uniform vec2 _translate;\n"
    "uniform mat4 _transform;\n"
    "in vec2 inPosition;\n"
    "in vec4 inColor0;\n"
    "in vec2 inTexCoord0;\n"
    "out vec2 fragTexCoord;\n"
    "out vec4 fragColor;\n"
    "void main()\n"
    "{\n"
    "    fragTexCoord = inTexCoord0;\n"
    "    fragColor = inColor0;\n"
    "    gl_Position = _transform * vec4( inPosition + _translate, 0.0, 1.0 );\n"
    "}\n";

/** The start of the fragment program of every effect; the body of the effect and g_effectFragmentMain follow */
const char* const g_effectFragmentStart =
    "in vec2 fragTexCoord;\n"
    "in vec4 fragColor;\n"
    "out vec4 gucef_FinalColour;\n";

const char* const g_effectFragmentMain =
    "void main()\n"
    "{\n"
    "    gucef_FinalColour = Effect( fragTexCoord ) * fragColor.a;\n"
    "}\n";

GLuint
CompileStage( GLenum type, const CORE::CString& source, CORE::CString& error )
{
    GLuint shader = glCreateShader( type );
    const char* text = source.C_String();
    glShaderSource( shader, 1, &text, GUCEF_NULL );
    glCompileShader( shader );
    GLint status = GL_FALSE;
    glGetShaderiv( shader, GL_COMPILE_STATUS, &status );
    if ( GL_TRUE != status )
    {
        char log[ 4096 ];
        GLsizei length = 0;
        glGetShaderInfoLog( shader, (GLsizei) sizeof( log ) - 1, &length, log );
        log[ length ] = '\0';
        error = log;
        glDeleteShader( shader );
        return 0;
    }
    return shader;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRmlUIOpenGLRenderInterface::CProgram::CProgram( void )
    : m_program( 0 )
    , m_revision( 0 )
    , m_transformLocation( -1 )
    , m_translateLocation( -1 )
    , m_sizeLocation( -1 )
    , m_scaleLocation( -1 )
    , m_samplerLocations(  )
    , m_uniformLocations(  )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CProgram::SetProgram( UInt32 program )
{GUCEF_TRACE;

    m_program = program;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOpenGLRenderInterface::CProgram::GetProgram( void ) const
{GUCEF_TRACE;

    return m_program;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CProgram::SetRevision( UInt32 revision )
{GUCEF_TRACE;

    m_revision = revision;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOpenGLRenderInterface::CProgram::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CProgram::SetTransformLocation( Int32 transformLocation )
{GUCEF_TRACE;

    m_transformLocation = transformLocation;
}

/*-------------------------------------------------------------------------*/

Int32
CRmlUIOpenGLRenderInterface::CProgram::GetTransformLocation( void ) const
{GUCEF_TRACE;

    return m_transformLocation;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CProgram::SetTranslateLocation( Int32 translateLocation )
{GUCEF_TRACE;

    m_translateLocation = translateLocation;
}

/*-------------------------------------------------------------------------*/

Int32
CRmlUIOpenGLRenderInterface::CProgram::GetTranslateLocation( void ) const
{GUCEF_TRACE;

    return m_translateLocation;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CProgram::SetSizeLocation( Int32 sizeLocation )
{GUCEF_TRACE;

    m_sizeLocation = sizeLocation;
}

/*-------------------------------------------------------------------------*/

Int32
CRmlUIOpenGLRenderInterface::CProgram::GetSizeLocation( void ) const
{GUCEF_TRACE;

    return m_sizeLocation;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CProgram::SetScaleLocation( Int32 scaleLocation )
{GUCEF_TRACE;

    m_scaleLocation = scaleLocation;
}

/*-------------------------------------------------------------------------*/

Int32
CRmlUIOpenGLRenderInterface::CProgram::GetScaleLocation( void ) const
{GUCEF_TRACE;

    return m_scaleLocation;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CProgram::SetSamplerLocations( const TInt32Vector& samplerLocations )
{GUCEF_TRACE;

    m_samplerLocations = samplerLocations;
}

/*-------------------------------------------------------------------------*/

const CRmlUIOpenGLRenderInterface::CProgram::TInt32Vector&
CRmlUIOpenGLRenderInterface::CProgram::GetSamplerLocations( void ) const
{GUCEF_TRACE;

    return m_samplerLocations;
}

/*-------------------------------------------------------------------------*/

CRmlUIOpenGLRenderInterface::CProgram::TInt32Vector&
CRmlUIOpenGLRenderInterface::CProgram::GetSamplerLocations( void )
{GUCEF_TRACE;

    return m_samplerLocations;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CProgram::SetUniformLocations( const TInt32Vector& uniformLocations )
{GUCEF_TRACE;

    m_uniformLocations = uniformLocations;
}

/*-------------------------------------------------------------------------*/

const CRmlUIOpenGLRenderInterface::CProgram::TInt32Vector&
CRmlUIOpenGLRenderInterface::CProgram::GetUniformLocations( void ) const
{GUCEF_TRACE;

    return m_uniformLocations;
}

/*-------------------------------------------------------------------------*/

CRmlUIOpenGLRenderInterface::CProgram::TInt32Vector&
CRmlUIOpenGLRenderInterface::CProgram::GetUniformLocations( void )
{GUCEF_TRACE;

    return m_uniformLocations;
}

/*-------------------------------------------------------------------------*/

CRmlUIOpenGLRenderInterface::CTexture::CTexture( void )
    : m_texture( 0 )
    , m_target( 0 )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CTexture::SetTexture( UInt32 texture )
{GUCEF_TRACE;

    m_texture = texture;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOpenGLRenderInterface::CTexture::GetTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CTexture::SetTarget( UInt32 target )
{GUCEF_TRACE;

    m_target = target;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOpenGLRenderInterface::CTexture::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CTexture::SetRevision( UInt32 revision )
{GUCEF_TRACE;

    m_revision = revision;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOpenGLRenderInterface::CTexture::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}/*-------------------------------------------------------------------------*/

CRmlUIOpenGLRenderInterface::CRmlUIOpenGLRenderInterface( void )
    : RenderInterface_GL3()
    , m_context( GUCEF_NULL )
    , m_programs()
    , m_textures()
    , m_compiled()
    , m_versionHeader()
    , m_seamlessCubes( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRmlUIOpenGLRenderInterface::~CRmlUIOpenGLRenderInterface()
{GUCEF_TRACE;

    for ( TProgramMap::iterator i = m_programs.begin(); i != m_programs.end(); ++i )
        DeleteProgram( (*i).second );
    m_programs.clear();
    for ( TTextureMap::iterator i = m_textures.begin(); i != m_textures.end(); ++i )
    {
        GLuint texture = (GLuint) (*i).second.GetTexture();
        glDeleteTextures( 1, &texture );
    }
    m_textures.clear();
    for ( TCompiledSet::iterator i = m_compiled.begin(); i != m_compiled.end(); ++i )
        delete *i;
    m_compiled.clear();
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::SetGuiContext( GUI::CGUIContext* context )
{GUCEF_TRACE;

    m_context = context;
}

/*-------------------------------------------------------------------------*/

const char*
CRmlUIOpenGLRenderInterface::GetVersionHeader( void )
{GUCEF_TRACE;

    if ( m_versionHeader.IsNULLOrEmpty() )
    {
        #ifdef GUIDRIVERRMLUIGL_GLES_ONLY
        m_versionHeader = g_glslesHeader;
        #else
        // a desktop build may still run on an OpenGL ES context (EGL, Wayland)
        const char* version = (const char*) glGetString( GL_VERSION );
        const bool es = GUCEF_NULL != version && 0 == strncmp( version, "OpenGL ES", 9 );
        m_versionHeader = es ? g_glslesHeader : g_glslHeader;
        if ( !es )
        {
            // cube maps are filtered across their faces, as on OpenGL ES 3 where that is always so
            glEnable( GL_TEXTURE_CUBE_MAP_SEAMLESS );
            m_seamlessCubes = true;
        }
        #endif
    }
    return m_versionHeader.C_String();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRmlUIOpenGLRenderInterface::GetEffectNote( void ) const
{GUCEF_TRACE;

    #ifdef GUIDRIVERRMLUIGL_GLES_ONLY
    return "effects are drawn with GLSL ES 3.00";
    #else
    return "effects are drawn with GLSL 3.30, or GLSL ES 3.00 on an OpenGL ES context";
    #endif
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::DeleteProgram( CProgram& program )
{GUCEF_TRACE;

    if ( 0 != program.GetProgram() )
        glDeleteProgram( (GLuint) program.GetProgram() );
    program.SetProgram( 0 );
}

/*-------------------------------------------------------------------------*/

const CRmlUIOpenGLRenderInterface::CProgram*
CRmlUIOpenGLRenderInterface::UseEffectProgram( const CORE::CString& name )
{GUCEF_TRACE;

    const GUI::CGuiEffect* effect = m_context->GetEffect( name );
    if ( GUCEF_NULL == effect )
        return GUCEF_NULL;
    const UInt32 revision = m_context->GetEffectRevision( name );

    TProgramMap::iterator found = m_programs.find( name );
    if ( found != m_programs.end() && (*found).second.GetRevision() == revision )
        return 0 != (*found).second.GetProgram() ? &(*found).second : GUCEF_NULL;
    if ( found != m_programs.end() )
        DeleteProgram( (*found).second );

    CProgram& program = m_programs[ name ];
    program.SetProgram( 0 );
    program.SetRevision( revision );
    program.GetSamplerLocations().clear();
    program.GetUniformLocations().clear();

    const CORE::CString header = GetVersionHeader();
    CORE::CString error;
    GLuint vertex = CompileStage( GL_VERTEX_SHADER, header + g_effectVertexProgram, error );
    GLuint fragment = 0 != vertex ? CompileStage( GL_FRAGMENT_SHADER, header + g_effectFragmentStart + effect->GetGlslBody() + g_effectFragmentMain, error ) : 0;
    if ( 0 == vertex || 0 == fragment )
    {
        if ( 0 != vertex ) glDeleteShader( vertex );
        m_context->ReportEffectFailure( name, "its program does not compile: " + error );
        return GUCEF_NULL;
    }

    GLuint id = glCreateProgram();
    glAttachShader( id, vertex );
    glAttachShader( id, fragment );
    // the attribute locations of RmlUi's renderer, whose vertex arrays are drawn
    glBindAttribLocation( id, 0, "inPosition" );
    glBindAttribLocation( id, 1, "inColor0" );
    glBindAttribLocation( id, 2, "inTexCoord0" );
    glLinkProgram( id );
    glDetachShader( id, vertex );
    glDetachShader( id, fragment );
    glDeleteShader( vertex );
    glDeleteShader( fragment );
    GLint status = GL_FALSE;
    glGetProgramiv( id, GL_LINK_STATUS, &status );
    if ( GL_TRUE != status )
    {
        char log[ 4096 ];
        GLsizei length = 0;
        glGetProgramInfoLog( id, (GLsizei) sizeof( log ) - 1, &length, log );
        log[ length ] = '\0';
        glDeleteProgram( id );
        m_context->ReportEffectFailure( name, CORE::CString( "its program does not link: " ) + log );
        return GUCEF_NULL;
    }

    program.SetProgram( id );
    program.SetTransformLocation( glGetUniformLocation( id, "_transform" ) );
    program.SetTranslateLocation( glGetUniformLocation( id, "_translate" ) );
    program.SetSizeLocation( glGetUniformLocation( id, "gucef_Size" ) );
    program.SetScaleLocation( glGetUniformLocation( id, "gucef_Scale" ) );
    const GUI::CGuiEffect::TSamplerVector& samplers = effect->GetSamplers();
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
        program.GetSamplerLocations().push_back( glGetUniformLocation( id, samplers[ i ].GetName().C_String() ) );
    const GUI::CGuiEffect::TUniformVector& uniforms = effect->GetUniforms();
    for ( UInt32 i=0; i<(UInt32)uniforms.size(); ++i )
        program.GetUniformLocations().push_back( glGetUniformLocation( id, uniforms[ i ].GetName().C_String() ) );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOpenGLRenderInterface: Compiled the program of effect \"" << name << "\"" );
    return &program;
}

/*-------------------------------------------------------------------------*/

const CRmlUIOpenGLRenderInterface::CTexture*
CRmlUIOpenGLRenderInterface::UseTexture( const CORE::CString& alias )
{GUCEF_TRACE;

    const GUI::CGUIContext::CTextureEntry* entry = m_context->GetTexture( alias );
    if ( GUCEF_NULL == entry || entry->GetFaces().empty() )
        return GUCEF_NULL;

    TTextureMap::iterator found = m_textures.find( alias );
    const bool cube = GUI::CTextureDescription::TEXTURETYPE_CUBE == entry->GetDescription().GetType();
    const GLenum target = cube ? GL_TEXTURE_CUBE_MAP : GL_TEXTURE_2D;
    if ( found != m_textures.end() && (*found).second.GetRevision() == entry->GetRevision() && (*found).second.GetTarget() == (UInt32) target )
        return &(*found).second;

    CTexture& texture = m_textures[ alias ];
    if ( found != m_textures.end() && texture.GetTarget() != (UInt32) target )
    {
        GLuint old = (GLuint) texture.GetTexture();
        glDeleteTextures( 1, &old );
        texture.SetTexture( 0 );
    }
    if ( found == m_textures.end() || 0 == texture.GetTexture() )
    {
        GLuint id = 0;
        glGenTextures( 1, &id );
        texture.SetTexture( id );
    }
    texture.SetTarget( target );
    texture.SetRevision( entry->GetRevision() );

    // the pixels as they are: RGBA rows of 8 bits per channel, tightly packed
    glBindTexture( target, (GLuint) texture.GetTexture() );
    glPixelStorei( GL_UNPACK_ALIGNMENT, 4 );
    glPixelStorei( GL_UNPACK_ROW_LENGTH, 0 );
    glPixelStorei( GL_UNPACK_SKIP_PIXELS, 0 );
    glPixelStorei( GL_UNPACK_SKIP_ROWS, 0 );
    // the levels of detail one after the other, each with all its faces
    const UInt32 perLevel = cube ? 6 : 1;
    const UInt32 levels = (UInt32) entry->GetFaces().size() / perLevel;
    for ( UInt32 f=0; f<(UInt32)entry->GetFaces().size(); ++f )
    {
        const IMAGE::TPixelMapPtr& face = entry->GetFaces()[ f ];
        const GLenum faceTarget = cube ? (GLenum) ( GL_TEXTURE_CUBE_MAP_POSITIVE_X + f % perLevel ) : GL_TEXTURE_2D;
        glTexImage2D( faceTarget, (GLint) ( f / perLevel ), GL_RGBA8, (GLsizei) face->GetWidthInPixels(), (GLsizei) face->GetHeightInPixels(), 0,
                      GL_RGBA, GL_UNSIGNED_BYTE, face->GetDataPtr() );
    }
    glTexParameteri( target, GL_TEXTURE_BASE_LEVEL, 0 );
    glTexParameteri( target, GL_TEXTURE_MAX_LEVEL, levels > 1 ? (GLint) ( levels - 1 ) : 1000 );
    const GUI::CTextureDescription& d = entry->GetDescription();
    const GLint magnify = d.GetLinear() ? GL_LINEAR : GL_NEAREST;
    const GLint minify = d.GetMipmaps() ? ( d.GetLinear() ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST ) : magnify;
    const GLint wrap = ( !cube && d.GetRepeat() ) ? GL_REPEAT : GL_CLAMP_TO_EDGE;
    glTexParameteri( target, GL_TEXTURE_MAG_FILTER, magnify );
    glTexParameteri( target, GL_TEXTURE_MIN_FILTER, minify );
    glTexParameteri( target, GL_TEXTURE_WRAP_S, wrap );
    glTexParameteri( target, GL_TEXTURE_WRAP_T, wrap );
    if ( cube )
        glTexParameteri( target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE );
    if ( d.GetMipmaps() && levels <= 1 )
        glGenerateMipmap( target );
    glBindTexture( target, 0 );
    return &texture;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::CollectUnused( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return;
    for ( TTextureMap::iterator i = m_textures.begin(); i != m_textures.end(); )
    {
        if ( m_context->HasTexture( (*i).first ) )
        {
            ++i;
            continue;
        }
        GLuint texture = (GLuint) (*i).second.GetTexture();
        glDeleteTextures( 1, &texture );
        m_textures.erase( i++ );
    }
    for ( TProgramMap::iterator i = m_programs.begin(); i != m_programs.end(); )
    {
        if ( GUCEF_NULL != m_context->GetEffect( (*i).first ) )
        {
            ++i;
            continue;
        }
        DeleteProgram( (*i).second );
        m_programs.erase( i++ );
    }
}

/*-------------------------------------------------------------------------*/

Rml::CompiledShaderHandle
CRmlUIOpenGLRenderInterface::CompileShader( const Rml::String& name, const Rml::Dictionary& parameters )
{GUCEF_TRACE;

    if ( name != guidriverRmlUI::RmlUIEffectShaderName )
        return RenderInterface_GL3::CompileShader( name, parameters );

    Rml::Dictionary::const_iterator found = parameters.find( guidriverRmlUI::RmlUIEffectDrawParameter );
    if ( found == parameters.end() || Rml::Variant::VOIDPTR != found->second.GetType() || GUCEF_NULL == m_context )
        return Rml::CompiledShaderHandle();
    const guidriverRmlUI::CRmlUIEffectDraw* draw = (const guidriverRmlUI::CRmlUIEffectDraw*) found->second.Get< void* >();
    if ( GUCEF_NULL == draw || draw->GetContext() != m_context )
        return Rml::CompiledShaderHandle();

    guidriverRmlUI::CRmlUIEffectDraw* compiled = GUCEF_NEW guidriverRmlUI::CRmlUIEffectDraw( *draw );
    m_compiled.insert( compiled );
    return reinterpret_cast< Rml::CompiledShaderHandle >( compiled );
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::RenderShader( Rml::CompiledShaderHandle shader, Rml::CompiledGeometryHandle geometry,
                                           Rml::Vector2f translation, Rml::TextureHandle texture )
{GUCEF_TRACE;

    guidriverRmlUI::CRmlUIEffectDraw* compiled = reinterpret_cast< guidriverRmlUI::CRmlUIEffectDraw* >( shader );
    if ( m_compiled.find( compiled ) == m_compiled.end() )
    {
        RenderInterface_GL3::RenderShader( shader, geometry, translation, texture );
        return;
    }
    if ( GUCEF_NULL == m_context || !m_context->IsEffectAvailable( compiled->GetEffect() ) )
        return;
    const GUI::CGuiEffect* effect = m_context->GetEffect( compiled->GetEffect() );
    if ( GUCEF_NULL == effect || !effect->IsValid( compiled->GetParameters() ) )
        return;

    // the textures first: one that is not there (yet) leaves the draw out this frame
    const GUI::CGuiEffect::TSamplerVector& samplers = effect->GetSamplers();
    GUCEF::vector< const CTexture* > textures( samplers.size(), (const CTexture*) GUCEF_NULL );
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        textures[ i ] = UseTexture( compiled->GetParameters().GetTextures()[ i ] );
        const GLenum wanted = GUI::CGuiEffect::SAMPLER_CUBE == samplers[ i ].GetType() ? GL_TEXTURE_CUBE_MAP : GL_TEXTURE_2D;
        if ( GUCEF_NULL == textures[ i ] || textures[ i ]->GetTarget() != (UInt32) wanted )
            return;
    }
    const CProgram* program = UseEffectProgram( compiled->GetEffect() );
    if ( GUCEF_NULL == program )
        return;

    // the base renderer binds its own program again after this (its record of the program in use is reset)
    ResetProgram();
    glUseProgram( (GLuint) program->GetProgram() );
    glUniformMatrix4fv( program->GetTransformLocation(), 1, GL_FALSE, GetTransform().data() );
    glUniform2f( program->GetTranslateLocation(), translation.x, translation.y );
    glUniform2f( program->GetSizeLocation(), compiled->GetWidth(), compiled->GetHeight() );
    glUniform1f( program->GetScaleLocation(), compiled->GetScale() );
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        glActiveTexture( GL_TEXTURE1 + i );
        glBindTexture( (GLenum) textures[ i ]->GetTarget(), (GLuint) textures[ i ]->GetTexture() );
        glUniform1i( program->GetSamplerLocations()[ i ], (GLint) ( 1 + i ) );
    }
    const GUI::CGuiEffect::TUniformVector& uniforms = effect->GetUniforms();
    const Float32* values = compiled->GetParameters().GetValues().empty() ? GUCEF_NULL : &compiled->GetParameters().GetValues()[ 0 ];
    for ( UInt32 i=0; i<(UInt32)uniforms.size(); ++i )
    {
        const GUI::CGuiEffect::CUniform& u = uniforms[ i ];
        const GLint location = program->GetUniformLocations()[ i ];
        if ( location < 0 || GUCEF_NULL == values )
            continue;
        const Float32* v = values + u.GetOffset();
        switch ( u.GetType() )
        {
            case GUI::CGuiEffect::UNIFORM_FLOAT: glUniform1fv( location, (GLsizei) u.GetCount(), v ); break;
            case GUI::CGuiEffect::UNIFORM_VEC2: glUniform2fv( location, (GLsizei) u.GetCount(), v ); break;
            case GUI::CGuiEffect::UNIFORM_VEC3: glUniform3fv( location, (GLsizei) u.GetCount(), v ); break;
            case GUI::CGuiEffect::UNIFORM_VEC4: glUniform4fv( location, (GLsizei) u.GetCount(), v ); break;
            case GUI::CGuiEffect::UNIFORM_MAT3: glUniformMatrix3fv( location, (GLsizei) u.GetCount(), GL_FALSE, v ); break;
        }
    }

    // the base renderer draws the vertex array of the geometry with the program that is bound, and unbinds texture unit 0
    glActiveTexture( GL_TEXTURE0 );
    RenderGeometry( geometry, translation, TexturePostprocess );
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        glActiveTexture( GL_TEXTURE1 + i );
        glBindTexture( (GLenum) textures[ i ]->GetTarget(), 0 );
    }
    glActiveTexture( GL_TEXTURE0 );
    glUseProgram( 0 );
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOpenGLRenderInterface::ReleaseShader( Rml::CompiledShaderHandle shader )
{GUCEF_TRACE;

    guidriverRmlUI::CRmlUIEffectDraw* compiled = reinterpret_cast< guidriverRmlUI::CRmlUIEffectDraw* >( shader );
    TCompiledSet::iterator found = m_compiled.find( compiled );
    if ( found == m_compiled.end() )
    {
        RenderInterface_GL3::ReleaseShader( shader );
        return;
    }
    m_compiled.erase( found );
    delete compiled;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERRMLUIGL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
