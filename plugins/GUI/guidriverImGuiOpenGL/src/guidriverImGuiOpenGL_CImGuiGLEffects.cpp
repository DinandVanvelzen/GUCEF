/*
 *  guidriverImGuiOpenGL: gucefGUI driver ImGui: Dear ImGui drawn with OpenGL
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

/*
 *  OpenGL ES builds (Android, the web) call the linked functions; the desktop build loads its entry points by name through the
 *  function of the window and needs no GL header: the types of GL are the plain C types below
 */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
  #define GUIDRIVERIMGUIGL_OPENGLES_BUILD
  #include <GLES3/gl3.h>
#endif

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "guidriverImGuiOpenGL_CImGuiGLEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIGL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The constants of GL that the effects use (the same for OpenGL and OpenGL ES) */
enum
{
    GLC_FALSE = 0, GLC_TRUE = 1,
    GLC_TRIANGLE_STRIP = 0x0005,
    GLC_ONE = 1, GLC_ONE_MINUS_SRC_ALPHA = 0x0303,
    GLC_TEXTURE_2D = 0x0DE1,
    GLC_UNPACK_ROW_LENGTH = 0x0CF2, GLC_UNPACK_SKIP_ROWS = 0x0CF3, GLC_UNPACK_SKIP_PIXELS = 0x0CF4, GLC_UNPACK_ALIGNMENT = 0x0CF5,
    GLC_UNSIGNED_BYTE = 0x1401,
    GLC_RGBA = 0x1908, GLC_RGBA8 = 0x8058,
    GLC_NEAREST = 0x2600, GLC_LINEAR = 0x2601,
    GLC_NEAREST_MIPMAP_NEAREST = 0x2700, GLC_LINEAR_MIPMAP_LINEAR = 0x2703,
    GLC_TEXTURE_MAG_FILTER = 0x2800, GLC_TEXTURE_MIN_FILTER = 0x2801, GLC_TEXTURE_WRAP_S = 0x2802, GLC_TEXTURE_WRAP_T = 0x2803,
    GLC_REPEAT = 0x2901, GLC_CLAMP_TO_EDGE = 0x812F, GLC_TEXTURE_WRAP_R = 0x8072,
    GLC_TEXTURE_BASE_LEVEL = 0x813C, GLC_TEXTURE_MAX_LEVEL = 0x813D,
    GLC_TEXTURE0 = 0x84C0,
    GLC_TEXTURE_CUBE_MAP = 0x8513, GLC_TEXTURE_CUBE_MAP_POSITIVE_X = 0x8515, GLC_TEXTURE_CUBE_MAP_SEAMLESS = 0x884F,
    GLC_FRAGMENT_SHADER = 0x8B30, GLC_VERTEX_SHADER = 0x8B31,
    GLC_COMPILE_STATUS = 0x8B81, GLC_LINK_STATUS = 0x8B82
};

#ifdef GUIDRIVERIMGUIGL_OPENGLES_BUILD
  #define GUIDRIVERIMGUIGL_APIENTRY_FX
#else
  #define GUIDRIVERIMGUIGL_APIENTRY_FX GUIDRIVERIMGUIGL_APIENTRY
#endif

/** The entry points the effects need: name, result and parameters; the order is the order they are loaded in */
#define GUIDRIVERIMGUIGL_EFFECT_FUNCTIONS( X )                                                                          \
    X( CreateShader,        unsigned int, ( unsigned int ) )                                                            \
    X( ShaderSource,        void,         ( unsigned int, int, const char* const*, const int* ) )                       \
    X( CompileShader,       void,         ( unsigned int ) )                                                            \
    X( GetShaderiv,         void,         ( unsigned int, unsigned int, int* ) )                                        \
    X( GetShaderInfoLog,    void,         ( unsigned int, int, int*, char* ) )                                          \
    X( DeleteShader,        void,         ( unsigned int ) )                                                            \
    X( CreateProgram,       unsigned int, ( void ) )                                                                    \
    X( AttachShader,        void,         ( unsigned int, unsigned int ) )                                              \
    X( DetachShader,        void,         ( unsigned int, unsigned int ) )                                              \
    X( LinkProgram,         void,         ( unsigned int ) )                                                            \
    X( GetProgramiv,        void,         ( unsigned int, unsigned int, int* ) )                                        \
    X( GetProgramInfoLog,   void,         ( unsigned int, int, int*, char* ) )                                          \
    X( DeleteProgram,       void,         ( unsigned int ) )                                                            \
    X( UseProgram,          void,         ( unsigned int ) )                                                            \
    X( GetUniformLocation,  int,          ( unsigned int, const char* ) )                                               \
    X( Uniform1i,           void,         ( int, int ) )                                                                \
    X( Uniform1f,           void,         ( int, float ) )                                                              \
    X( Uniform2f,           void,         ( int, float, float ) )                                                       \
    X( Uniform4f,           void,         ( int, float, float, float, float ) )                                         \
    X( Uniform1fv,          void,         ( int, int, const float* ) )                                                  \
    X( Uniform2fv,          void,         ( int, int, const float* ) )                                                  \
    X( Uniform3fv,          void,         ( int, int, const float* ) )                                                  \
    X( Uniform4fv,          void,         ( int, int, const float* ) )                                                  \
    X( UniformMatrix3fv,    void,         ( int, int, unsigned char, const float* ) )                                   \
    X( ActiveTexture,       void,         ( unsigned int ) )                                                            \
    X( BindTexture,         void,         ( unsigned int, unsigned int ) )                                              \
    X( GenTextures,         void,         ( int, unsigned int* ) )                                                      \
    X( DeleteTextures,      void,         ( int, const unsigned int* ) )                                                \
    X( TexImage2D,          void,         ( unsigned int, int, int, int, int, int, unsigned int, unsigned int, const void* ) ) \
    X( TexParameteri,       void,         ( unsigned int, unsigned int, int ) )                                         \
    X( PixelStorei,         void,         ( unsigned int, int ) )                                                       \
    X( GenerateMipmap,      void,         ( unsigned int ) )                                                            \
    X( GenVertexArrays,     void,         ( int, unsigned int* ) )                                                      \
    X( DeleteVertexArrays,  void,         ( int, const unsigned int* ) )                                                \
    X( BindVertexArray,     void,         ( unsigned int ) )                                                            \
    X( DrawArrays,          void,         ( unsigned int, int, int ) )                                                  \
    X( Scissor,             void,         ( int, int, int, int ) )                                                      \
    X( BlendFuncSeparate,   void,         ( unsigned int, unsigned int, unsigned int, unsigned int ) )                  \
    X( Enable,              void,         ( unsigned int ) )

/** The vertex program of every effect: the strip of 4 vertices that covers the rectangle, uv from the top left (0,0) to the bottom right (1,1) */
const char* const g_effectVertexProgram =
    "uniform vec4 gucef_Rect;\n"
    "out vec2 gucef_Uv;\n"
    "void main()\n"
    "{\n"
    "    vec2 c = vec2( float( gl_VertexID & 1 ), float( ( gl_VertexID >> 1 ) & 1 ) );\n"
    "    gucef_Uv = c;\n"
    "    gl_Position = vec4( mix( gucef_Rect.xy, gucef_Rect.zw, c ), 0.0, 1.0 );\n"
    "}\n";

const char* const g_effectFragmentStart =
    "in vec2 gucef_Uv;\n"
    "uniform float gucef_Opacity;\n"
    "out vec4 gucef_FinalColour;\n";

const char* const g_effectFragmentMain =
    "void main()\n"
    "{\n"
    "    gucef_FinalColour = Effect( gucef_Uv ) * gucef_Opacity;\n"
    "}\n";

}

/** The GL entry points the effects use: a struct, as a table of C function pointers that is zeroed and then loaded from the platform */
struct CImGuiGLEffects::SGL
{
    #define GUIDRIVERIMGUIGL_EFFECT_MEMBER( name, result, params ) \
        typedef result ( GUIDRIVERIMGUIGL_APIENTRY_FX *T##name ) params; T##name name;
    GUIDRIVERIMGUIGL_EFFECT_FUNCTIONS( GUIDRIVERIMGUIGL_EFFECT_MEMBER )
    #undef GUIDRIVERIMGUIGL_EFFECT_MEMBER

    SGL( void )
    {
        memset( this, 0, sizeof( *this ) );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImGuiGLEffects::CProgram::CProgram( void )
    : m_program( 0 )
    , m_revision( 0 )
    , m_rectLocation( -1 )
    , m_opacityLocation( -1 )
    , m_sizeLocation( -1 )
    , m_scaleLocation( -1 )
    , m_samplerLocations(  )
    , m_uniformLocations(  )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CProgram::SetProgram( unsigned int program )
{GUCEF_TRACE;

    m_program = program;
}

/*-------------------------------------------------------------------------*/

unsigned int
CImGuiGLEffects::CProgram::GetProgram( void ) const
{GUCEF_TRACE;

    return m_program;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CProgram::SetRevision( UInt32 revision )
{GUCEF_TRACE;

    m_revision = revision;
}

/*-------------------------------------------------------------------------*/

UInt32
CImGuiGLEffects::CProgram::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CProgram::SetRectLocation( int rectLocation )
{GUCEF_TRACE;

    m_rectLocation = rectLocation;
}

/*-------------------------------------------------------------------------*/

int
CImGuiGLEffects::CProgram::GetRectLocation( void ) const
{GUCEF_TRACE;

    return m_rectLocation;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CProgram::SetOpacityLocation( int opacityLocation )
{GUCEF_TRACE;

    m_opacityLocation = opacityLocation;
}

/*-------------------------------------------------------------------------*/

int
CImGuiGLEffects::CProgram::GetOpacityLocation( void ) const
{GUCEF_TRACE;

    return m_opacityLocation;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CProgram::SetSizeLocation( int sizeLocation )
{GUCEF_TRACE;

    m_sizeLocation = sizeLocation;
}

/*-------------------------------------------------------------------------*/

int
CImGuiGLEffects::CProgram::GetSizeLocation( void ) const
{GUCEF_TRACE;

    return m_sizeLocation;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CProgram::SetScaleLocation( int scaleLocation )
{GUCEF_TRACE;

    m_scaleLocation = scaleLocation;
}

/*-------------------------------------------------------------------------*/

int
CImGuiGLEffects::CProgram::GetScaleLocation( void ) const
{GUCEF_TRACE;

    return m_scaleLocation;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CProgram::SetSamplerLocations( const TIntVector& samplerLocations )
{GUCEF_TRACE;

    m_samplerLocations = samplerLocations;
}

/*-------------------------------------------------------------------------*/

const CImGuiGLEffects::CProgram::TIntVector&
CImGuiGLEffects::CProgram::GetSamplerLocations( void ) const
{GUCEF_TRACE;

    return m_samplerLocations;
}

/*-------------------------------------------------------------------------*/

CImGuiGLEffects::CProgram::TIntVector&
CImGuiGLEffects::CProgram::GetSamplerLocations( void )
{GUCEF_TRACE;

    return m_samplerLocations;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CProgram::SetUniformLocations( const TIntVector& uniformLocations )
{GUCEF_TRACE;

    m_uniformLocations = uniformLocations;
}

/*-------------------------------------------------------------------------*/

const CImGuiGLEffects::CProgram::TIntVector&
CImGuiGLEffects::CProgram::GetUniformLocations( void ) const
{GUCEF_TRACE;

    return m_uniformLocations;
}

/*-------------------------------------------------------------------------*/

CImGuiGLEffects::CProgram::TIntVector&
CImGuiGLEffects::CProgram::GetUniformLocations( void )
{GUCEF_TRACE;

    return m_uniformLocations;
}

/*-------------------------------------------------------------------------*/

CImGuiGLEffects::CTexture::CTexture( void )
    : m_texture( 0 )
    , m_target( 0 )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CTexture::SetTexture( unsigned int texture )
{GUCEF_TRACE;

    m_texture = texture;
}

/*-------------------------------------------------------------------------*/

unsigned int
CImGuiGLEffects::CTexture::GetTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CTexture::SetTarget( unsigned int target )
{GUCEF_TRACE;

    m_target = target;
}

/*-------------------------------------------------------------------------*/

unsigned int
CImGuiGLEffects::CTexture::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CTexture::SetRevision( UInt32 revision )
{GUCEF_TRACE;

    m_revision = revision;
}

/*-------------------------------------------------------------------------*/

UInt32
CImGuiGLEffects::CTexture::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}/*-------------------------------------------------------------------------*/

CImGuiGLEffects::CImGuiGLEffects( void )
    : m_gl( GUCEF_NEW SGL() )
    , m_available( false )
    , m_openGlEs( false )
    , m_glslVersion()
    , m_vertexArray( 0 )
    , m_programs()
    , m_textures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImGuiGLEffects::~CImGuiGLEffects()
{GUCEF_TRACE;

    GUCEF_DELETE m_gl;
    m_gl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiGLEffects::Initialise( CImGuiGLFunctions::TGetProcAddress getProcAddress, const CORE::CString& glslVersion )
{GUCEF_TRACE;

    m_available = false;
    m_glslVersion = glslVersion;
    m_openGlEs = glslVersion.HasSubstr( " es" ) >= 0;

    #ifdef GUIDRIVERIMGUIGL_OPENGLES_BUILD

    #define GUIDRIVERIMGUIGL_EFFECT_LOAD( name, result, params ) \
        m_gl->name = reinterpret_cast< SGL::T##name >( &::gl##name );
    GUIDRIVERIMGUIGL_EFFECT_FUNCTIONS( GUIDRIVERIMGUIGL_EFFECT_LOAD )
    #undef GUIDRIVERIMGUIGL_EFFECT_LOAD
    (void) getProcAddress;

    #else

    if ( GUCEF_NULL == getProcAddress )
        return false;
    #define GUIDRIVERIMGUIGL_EFFECT_LOAD( name, result, params )                                                    \
        m_gl->name = reinterpret_cast< SGL::T##name >( getProcAddress( "gl" #name ) );                              \
        if ( GUCEF_NULL == m_gl->name )                                                                             \
        {                                                                                                           \
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOpenGL: The OpenGL entry point gl" #name " is missing: no GPU effects" ); \
            return false;                                                                                           \
        }
    GUIDRIVERIMGUIGL_EFFECT_FUNCTIONS( GUIDRIVERIMGUIGL_EFFECT_LOAD )
    #undef GUIDRIVERIMGUIGL_EFFECT_LOAD

    #endif

    if ( !m_openGlEs )
    {
        // cube maps are filtered across their faces, as on OpenGL ES 3 where that is always so
        m_gl->Enable( GLC_TEXTURE_CUBE_MAP_SEAMLESS );
    }
    m_available = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiGLEffects::IsAvailable( void ) const
{GUCEF_TRACE;

    return m_available;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImGuiGLEffects::GetNote( void ) const
{GUCEF_TRACE;

    return m_openGlEs ? "effects are drawn with GLSL ES 3.00" : "effects are drawn with GLSL 3.30";
}

/*-------------------------------------------------------------------------*/

unsigned int
CImGuiGLEffects::CompileStage( unsigned int type, const CORE::CString& source, CORE::CString& error )
{GUCEF_TRACE;

    unsigned int shader = m_gl->CreateShader( type );
    const char* text = source.C_String();
    m_gl->ShaderSource( shader, 1, &text, GUCEF_NULL );
    m_gl->CompileShader( shader );
    int status = GLC_FALSE;
    m_gl->GetShaderiv( shader, GLC_COMPILE_STATUS, &status );
    if ( GLC_TRUE != status )
    {
        char log[ 4096 ];
        int length = 0;
        m_gl->GetShaderInfoLog( shader, (int) sizeof( log ) - 1, &length, log );
        log[ length ] = '\0';
        error = log;
        m_gl->DeleteShader( shader );
        return 0;
    }
    return shader;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::DeleteProgram( CProgram& program )
{GUCEF_TRACE;

    if ( 0 != program.GetProgram() )
        m_gl->DeleteProgram( program.GetProgram() );
    program.SetProgram( 0 );
}

/*-------------------------------------------------------------------------*/

const CImGuiGLEffects::CProgram*
CImGuiGLEffects::UseProgram( GUI::CGUIContext& context, const CORE::CString& name )
{GUCEF_TRACE;

    const GUI::CGuiEffect* effect = context.GetEffect( name );
    if ( GUCEF_NULL == effect )
        return GUCEF_NULL;
    const UInt32 revision = context.GetEffectRevision( name );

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

    CORE::CString header = m_glslVersion + "\n";
    if ( m_openGlEs )
        header += "precision highp float;\nprecision highp int;\nprecision highp sampler2D;\nprecision highp samplerCube;\n";
    CORE::CString error;
    unsigned int vertex = CompileStage( GLC_VERTEX_SHADER, header + g_effectVertexProgram, error );
    unsigned int fragment = 0 != vertex ? CompileStage( GLC_FRAGMENT_SHADER, header + g_effectFragmentStart + effect->GetGlslBody() + g_effectFragmentMain, error ) : 0;
    if ( 0 == vertex || 0 == fragment )
    {
        if ( 0 != vertex )
            m_gl->DeleteShader( vertex );
        context.ReportEffectFailure( name, "its program does not compile: " + error );
        return GUCEF_NULL;
    }

    unsigned int id = m_gl->CreateProgram();
    m_gl->AttachShader( id, vertex );
    m_gl->AttachShader( id, fragment );
    m_gl->LinkProgram( id );
    m_gl->DetachShader( id, vertex );
    m_gl->DetachShader( id, fragment );
    m_gl->DeleteShader( vertex );
    m_gl->DeleteShader( fragment );
    int status = GLC_FALSE;
    m_gl->GetProgramiv( id, GLC_LINK_STATUS, &status );
    if ( GLC_TRUE != status )
    {
        char log[ 4096 ];
        int length = 0;
        m_gl->GetProgramInfoLog( id, (int) sizeof( log ) - 1, &length, log );
        log[ length ] = '\0';
        m_gl->DeleteProgram( id );
        context.ReportEffectFailure( name, CORE::CString( "its program does not link: " ) + log );
        return GUCEF_NULL;
    }

    program.SetProgram( id );
    program.SetRectLocation( m_gl->GetUniformLocation( id, "gucef_Rect" ) );
    program.SetOpacityLocation( m_gl->GetUniformLocation( id, "gucef_Opacity" ) );
    program.SetSizeLocation( m_gl->GetUniformLocation( id, "gucef_Size" ) );
    program.SetScaleLocation( m_gl->GetUniformLocation( id, "gucef_Scale" ) );
    const GUI::CGuiEffect::TSamplerVector& samplers = effect->GetSamplers();
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
        program.GetSamplerLocations().push_back( m_gl->GetUniformLocation( id, samplers[ i ].GetName().C_String() ) );
    const GUI::CGuiEffect::TUniformVector& uniforms = effect->GetUniforms();
    for ( UInt32 i=0; i<(UInt32)uniforms.size(); ++i )
        program.GetUniformLocations().push_back( m_gl->GetUniformLocation( id, uniforms[ i ].GetName().C_String() ) );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiGLEffects: Compiled the program of effect \"" << name << "\"" );
    return &program;
}

/*-------------------------------------------------------------------------*/

const CImGuiGLEffects::CTexture*
CImGuiGLEffects::UseTexture( GUI::CGUIContext& context, const CORE::CString& alias )
{GUCEF_TRACE;

    const GUI::CGUIContext::CTextureEntry* entry = context.GetTexture( alias );
    if ( GUCEF_NULL == entry || entry->GetFaces().empty() )
        return GUCEF_NULL;

    TTextureMap::iterator found = m_textures.find( alias );
    const bool cube = GUI::CTextureDescription::TEXTURETYPE_CUBE == entry->GetDescription().GetType();
    const unsigned int target = cube ? GLC_TEXTURE_CUBE_MAP : GLC_TEXTURE_2D;
    if ( found != m_textures.end() && (*found).second.GetRevision() == entry->GetRevision() && (*found).second.GetTarget() == target )
        return &(*found).second;

    const bool known = found != m_textures.end();
    CTexture& texture = m_textures[ alias ];
    if ( known && texture.GetTarget() != target && 0 != texture.GetTexture() )
    {
        unsigned int name = texture.GetTexture();
        m_gl->DeleteTextures( 1, &name );
        texture.SetTexture( 0 );
    }
    if ( 0 == texture.GetTexture() )
    {
        unsigned int name = 0;
        m_gl->GenTextures( 1, &name );
        texture.SetTexture( name );
    }
    texture.SetTarget( target );
    texture.SetRevision( entry->GetRevision() );

    // the pixels as they are: RGBA rows of 8 bits per channel, tightly packed. Texture unit 0 is bound for the backend of Dear ImGui:
    // it is restored (the backend binds its texture again for every command)
    m_gl->BindTexture( target, texture.GetTexture() );
    m_gl->PixelStorei( GLC_UNPACK_ALIGNMENT, 4 );
    m_gl->PixelStorei( GLC_UNPACK_ROW_LENGTH, 0 );
    m_gl->PixelStorei( GLC_UNPACK_SKIP_PIXELS, 0 );
    m_gl->PixelStorei( GLC_UNPACK_SKIP_ROWS, 0 );
    // the levels of detail one after the other, each with all its faces
    const UInt32 perLevel = cube ? 6 : 1;
    const UInt32 levels = (UInt32) entry->GetFaces().size() / perLevel;
    for ( UInt32 f=0; f<(UInt32)entry->GetFaces().size(); ++f )
    {
        const IMAGE::TPixelMapPtr& face = entry->GetFaces()[ f ];
        const unsigned int faceTarget = cube ? GLC_TEXTURE_CUBE_MAP_POSITIVE_X + f % perLevel : GLC_TEXTURE_2D;
        m_gl->TexImage2D( faceTarget, (int) ( f / perLevel ), GLC_RGBA8, (int) face->GetWidthInPixels(), (int) face->GetHeightInPixels(), 0,
                          GLC_RGBA, GLC_UNSIGNED_BYTE, face->GetDataPtr() );
    }
    m_gl->TexParameteri( target, GLC_TEXTURE_BASE_LEVEL, 0 );
    m_gl->TexParameteri( target, GLC_TEXTURE_MAX_LEVEL, levels > 1 ? (int) ( levels - 1 ) : 1000 );
    const GUI::CTextureDescription& d = entry->GetDescription();
    const int magnify = d.GetLinear() ? GLC_LINEAR : GLC_NEAREST;
    const int minify = d.GetMipmaps() ? ( d.GetLinear() ? GLC_LINEAR_MIPMAP_LINEAR : GLC_NEAREST_MIPMAP_NEAREST ) : magnify;
    const int wrap = ( !cube && d.GetRepeat() ) ? GLC_REPEAT : GLC_CLAMP_TO_EDGE;
    m_gl->TexParameteri( target, GLC_TEXTURE_MAG_FILTER, magnify );
    m_gl->TexParameteri( target, GLC_TEXTURE_MIN_FILTER, minify );
    m_gl->TexParameteri( target, GLC_TEXTURE_WRAP_S, wrap );
    m_gl->TexParameteri( target, GLC_TEXTURE_WRAP_T, wrap );
    if ( cube )
        m_gl->TexParameteri( target, GLC_TEXTURE_WRAP_R, GLC_CLAMP_TO_EDGE );
    if ( d.GetMipmaps() && levels <= 1 )
        m_gl->GenerateMipmap( target );
    m_gl->BindTexture( target, 0 );
    return &texture;
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::Draw( GUI::CGUIContext& context, const GUIDRIVERIMGUI::CImGuiContext::CEffectDraw& draw, const ::ImDrawData& drawData, const ::ImDrawCmd& command )
{GUCEF_TRACE;

    if ( !m_available || !context.IsEffectAvailable( draw.GetEffect() ) )
        return;
    const GUI::CGuiEffect* effect = context.GetEffect( draw.GetEffect() );
    if ( GUCEF_NULL == effect || !effect->IsValid( draw.GetParameters() ) )
        return;

    // the framebuffer the backend of Dear ImGui draws in, and the clip rectangle of the command in its pixels (as the backend takes it)
    const float fbWidth = drawData.DisplaySize.x * drawData.FramebufferScale.x;
    const float fbHeight = drawData.DisplaySize.y * drawData.FramebufferScale.y;
    const float clipMinX = ( command.ClipRect.x - drawData.DisplayPos.x ) * drawData.FramebufferScale.x;
    const float clipMinY = ( command.ClipRect.y - drawData.DisplayPos.y ) * drawData.FramebufferScale.y;
    const float clipMaxX = ( command.ClipRect.z - drawData.DisplayPos.x ) * drawData.FramebufferScale.x;
    const float clipMaxY = ( command.ClipRect.w - drawData.DisplayPos.y ) * drawData.FramebufferScale.y;
    if ( fbWidth <= 0.0f || fbHeight <= 0.0f || clipMaxX <= clipMinX || clipMaxY <= clipMinY || drawData.DisplaySize.x <= 0.0f || drawData.DisplaySize.y <= 0.0f )
        return;

    // the textures first: one that is not there (yet) leaves the draw out this frame
    const GUI::CGuiEffect::TSamplerVector& samplers = effect->GetSamplers();
    GUCEF::vector< const CTexture* > textures( samplers.size(), (const CTexture*) GUCEF_NULL );
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        textures[ i ] = UseTexture( context, draw.GetParameters().GetTextures()[ i ] );
        const unsigned int wanted = GUI::CGuiEffect::SAMPLER_CUBE == samplers[ i ].GetType() ? GLC_TEXTURE_CUBE_MAP : GLC_TEXTURE_2D;
        if ( GUCEF_NULL == textures[ i ] || textures[ i ]->GetTarget() != wanted )
        {
            m_gl->ActiveTexture( GLC_TEXTURE0 );
            return;
        }
    }
    const CProgram* program = UseProgram( context, draw.GetEffect() );
    if ( GUCEF_NULL == program )
        return;
    if ( 0 == m_vertexArray )
        m_gl->GenVertexArrays( 1, &m_vertexArray );

    // the rectangle in the coordinates of the clip space of the backend: x from the left, y up from the bottom of the display
    const float width = drawData.DisplaySize.x;
    const float height = drawData.DisplaySize.y;
    const float x0 = 2.0f * ( draw.GetLeft() - drawData.DisplayPos.x ) / width - 1.0f;
    const float x1 = 2.0f * ( draw.GetRight() - drawData.DisplayPos.x ) / width - 1.0f;
    const float y0 = 1.0f - 2.0f * ( draw.GetTop() - drawData.DisplayPos.y ) / height;
    const float y1 = 1.0f - 2.0f * ( draw.GetBottom() - drawData.DisplayPos.y ) / height;

    m_gl->Scissor( (int) clipMinX, (int) ( fbHeight - clipMaxY ), (int) ( clipMaxX - clipMinX ), (int) ( clipMaxY - clipMinY ) );
    // premultiplied colours over the picture
    m_gl->BlendFuncSeparate( GLC_ONE, GLC_ONE_MINUS_SRC_ALPHA, GLC_ONE, GLC_ONE_MINUS_SRC_ALPHA );
    m_gl->BindVertexArray( m_vertexArray );
    m_gl->UseProgram( program->GetProgram() );
    m_gl->Uniform4f( program->GetRectLocation(), x0, y0, x1, y1 );
    m_gl->Uniform1f( program->GetOpacityLocation(), draw.GetOpacity() );
    m_gl->Uniform2f( program->GetSizeLocation(), draw.GetWidth(), draw.GetHeight() );
    m_gl->Uniform1f( program->GetScaleLocation(), draw.GetScale() );
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        m_gl->ActiveTexture( GLC_TEXTURE0 + 1 + i );
        m_gl->BindTexture( textures[ i ]->GetTarget(), textures[ i ]->GetTexture() );
        m_gl->Uniform1i( program->GetSamplerLocations()[ i ], (int) ( 1 + i ) );
    }
    const GUI::CGuiEffect::TUniformVector& uniforms = effect->GetUniforms();
    const Float32* values = draw.GetParameters().GetValues().empty() ? GUCEF_NULL : &draw.GetParameters().GetValues()[ 0 ];
    for ( UInt32 i=0; i<(UInt32)uniforms.size(); ++i )
    {
        const GUI::CGuiEffect::CUniform& u = uniforms[ i ];
        const int location = program->GetUniformLocations()[ i ];
        if ( location < 0 || GUCEF_NULL == values )
            continue;
        const Float32* v = values + u.GetOffset();
        switch ( u.GetType() )
        {
            case GUI::CGuiEffect::UNIFORM_FLOAT: m_gl->Uniform1fv( location, (int) u.GetCount(), v ); break;
            case GUI::CGuiEffect::UNIFORM_VEC2: m_gl->Uniform2fv( location, (int) u.GetCount(), v ); break;
            case GUI::CGuiEffect::UNIFORM_VEC3: m_gl->Uniform3fv( location, (int) u.GetCount(), v ); break;
            case GUI::CGuiEffect::UNIFORM_VEC4: m_gl->Uniform4fv( location, (int) u.GetCount(), v ); break;
            case GUI::CGuiEffect::UNIFORM_MAT3: m_gl->UniformMatrix3fv( location, (int) u.GetCount(), GLC_FALSE, v ); break;
        }
    }

    m_gl->DrawArrays( GLC_TRIANGLE_STRIP, 0, 4 );

    // texture unit 0 is the one the backend of Dear ImGui uses: back to it, and the units of the effect empty
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        m_gl->ActiveTexture( GLC_TEXTURE0 + 1 + i );
        m_gl->BindTexture( textures[ i ]->GetTarget(), 0 );
    }
    m_gl->ActiveTexture( GLC_TEXTURE0 );
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::CollectUnused( GUI::CGUIContext& context )
{GUCEF_TRACE;

    if ( !m_available )
        return;
    for ( TTextureMap::iterator i = m_textures.begin(); i != m_textures.end(); )
    {
        if ( context.HasTexture( (*i).first ) )
        {
            ++i;
            continue;
        }
        unsigned int name = (*i).second.GetTexture();
        m_gl->DeleteTextures( 1, &name );
        m_textures.erase( i++ );
    }
    for ( TProgramMap::iterator i = m_programs.begin(); i != m_programs.end(); )
    {
        if ( GUCEF_NULL != context.GetEffect( (*i).first ) )
        {
            ++i;
            continue;
        }
        DeleteProgram( (*i).second );
        m_programs.erase( i++ );
    }
}

/*-------------------------------------------------------------------------*/

void
CImGuiGLEffects::Release( void )
{GUCEF_TRACE;

    if ( !m_available )
        return;
    for ( TProgramMap::iterator i = m_programs.begin(); i != m_programs.end(); ++i )
        DeleteProgram( (*i).second );
    m_programs.clear();
    for ( TTextureMap::iterator i = m_textures.begin(); i != m_textures.end(); ++i )
    {
        unsigned int name = (*i).second.GetTexture();
        m_gl->DeleteTextures( 1, &name );
    }
    m_textures.clear();
    if ( 0 != m_vertexArray )
        m_gl->DeleteVertexArrays( 1, &m_vertexArray );
    m_vertexArray = 0;
    m_available = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIGL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
