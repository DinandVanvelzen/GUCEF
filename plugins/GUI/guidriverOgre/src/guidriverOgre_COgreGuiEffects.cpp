/*
 *  guidriverOgre: gucefGUI window backend that gives Ogre render windows on the platform windows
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

#include <Ogre.h>
#include <OgreGpuProgramManager.h>
#include <OgreHardwarePixelBuffer.h>

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

#include "guidriverOgre_COgreGuiEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_glslesHeader = "#version 300 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\nprecision highp samplerCube;\n";
const char* const g_glslHeader = "#version 330\n";

/** The start of the fragment program of every effect: the varyings of the vertex program of the GUI material, then the body of the effect follows */
const char* const g_fragmentStart =
    "in vec4 guiColour;\n"
    "in vec2 guiUv;\n"
    "out vec4 fragColour;\n";

const char* const g_fragmentMain =
    "void main()\n"
    "{\n"
    "    fragColour = Effect( guiUv ) * guiColour.a;\n"
    "}\n";

/** The vertices of the quad of DrawRectangle(): a struct, as the memory layout of Dear ImGui's vertices: position, uv and colour */
struct SQuadVertex
{
    float x, y;
    float u, v;
    UInt8 colour[ 4 ];
};

UInt32 g_effectsInstances = 0;

UInt32
GetComponentCount( GUI::CGuiEffect::EUniformType type )
{
    switch ( type )
    {
        case GUI::CGuiEffect::UNIFORM_FLOAT: return 1;
        case GUI::CGuiEffect::UNIFORM_VEC2: return 2;
        case GUI::CGuiEffect::UNIFORM_VEC3: return 3;
        case GUI::CGuiEffect::UNIFORM_VEC4: return 4;
        case GUI::CGuiEffect::UNIFORM_MAT3: return 9;
    }
    return 1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreGuiEffects::CProgram::CProgram( void )
    : m_program(  )
    , m_parameters(  )
    , m_revision( 0 )
    , m_failed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CProgram::SetProgram( const Ogre::GpuProgramPtr& program )
{GUCEF_TRACE;

    m_program = program;
}

/*-------------------------------------------------------------------------*/

const Ogre::GpuProgramPtr&
COgreGuiEffects::CProgram::GetProgram( void ) const
{GUCEF_TRACE;

    return m_program;
}

/*-------------------------------------------------------------------------*/

Ogre::GpuProgramPtr&
COgreGuiEffects::CProgram::GetProgram( void )
{GUCEF_TRACE;

    return m_program;
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CProgram::SetParameters( const Ogre::GpuProgramParametersPtr& parameters )
{GUCEF_TRACE;

    m_parameters = parameters;
}

/*-------------------------------------------------------------------------*/

const Ogre::GpuProgramParametersPtr&
COgreGuiEffects::CProgram::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

Ogre::GpuProgramParametersPtr&
COgreGuiEffects::CProgram::GetParameters( void )
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CProgram::SetRevision( UInt32 revision )
{GUCEF_TRACE;

    m_revision = revision;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreGuiEffects::CProgram::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CProgram::SetFailed( bool failed )
{GUCEF_TRACE;

    m_failed = failed;
}

/*-------------------------------------------------------------------------*/

bool
COgreGuiEffects::CProgram::HasFailed( void ) const
{GUCEF_TRACE;

    return m_failed;
}

/*-------------------------------------------------------------------------*/

COgreGuiEffects::CTexture::CTexture( void )
    : m_texture(  )
    , m_sampler(  )
    , m_revision( 0 )
    , m_cube( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CTexture::SetTexture( const Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    m_texture = texture;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
COgreGuiEffects::CTexture::GetTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr&
COgreGuiEffects::CTexture::GetTexture( void )
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CTexture::SetSampler( const Ogre::SamplerPtr& sampler )
{GUCEF_TRACE;

    m_sampler = sampler;
}

/*-------------------------------------------------------------------------*/

const Ogre::SamplerPtr&
COgreGuiEffects::CTexture::GetSampler( void ) const
{GUCEF_TRACE;

    return m_sampler;
}

/*-------------------------------------------------------------------------*/

Ogre::SamplerPtr&
COgreGuiEffects::CTexture::GetSampler( void )
{GUCEF_TRACE;

    return m_sampler;
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CTexture::SetRevision( UInt32 revision )
{GUCEF_TRACE;

    m_revision = revision;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreGuiEffects::CTexture::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CTexture::SetCube( bool cube )
{GUCEF_TRACE;

    m_cube = cube;
}

/*-------------------------------------------------------------------------*/

bool
COgreGuiEffects::CTexture::IsCube( void ) const
{GUCEF_TRACE;

    return m_cube;
}/*-------------------------------------------------------------------------*/

COgreGuiEffects::COgreGuiEffects( void )
    : m_available( false )
    , m_language()
    , m_note()
    , m_id( ++g_effectsInstances )
    , m_counter( 0 )
    , m_programs()
    , m_textures()
    , m_quadData( GUCEF_NULL )
    , m_quadBuffer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreGuiEffects::~COgreGuiEffects()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreGuiEffects::Initialise( void )
{GUCEF_TRACE;

    m_available = false;
    const CORE::CString language = COgreGuiMaterial::GetShadingLanguage();
    if ( "glsl" != language && "glsles" != language )
    {
        m_note = language.IsNULLOrEmpty() ? CORE::CString( "the render system has no GLSL" ) : CORE::CString( "the render system draws with " ) + language + ", effects are GLSL";
        return false;
    }
    m_language = language;
    m_note = "effects are drawn with " + CORE::CString( "glsl" == language ? "GLSL 3.30" : "GLSL ES 3.00" ) + " programs of Ogre";
    m_available = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreGuiEffects::IsAvailable( void ) const
{GUCEF_TRACE;

    return m_available;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreGuiEffects::GetNote( void ) const
{GUCEF_TRACE;

    return m_note;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreGuiEffects::GetProgramCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_programs.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreGuiEffects::GetTextureCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_textures.size();
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::ReleaseProgram( CProgram& program )
{GUCEF_TRACE;

    try
    {
        if ( program.GetProgram() && GUCEF_NULL != Ogre::GpuProgramManager::getSingletonPtr() )
            Ogre::GpuProgramManager::getSingleton().remove( program.GetProgram() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreGuiEffects: A program cannot be released: " << e.getFullDescription() );
    }
    program.GetParameters().reset();
    program.GetProgram().reset();
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::ReleaseTexture( CTexture& texture )
{GUCEF_TRACE;

    try
    {
        if ( texture.GetTexture() && GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() )
            Ogre::TextureManager::getSingleton().remove( texture.GetTexture() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreGuiEffects: A texture cannot be released: " << e.getFullDescription() );
    }
    texture.GetSampler().reset();
    texture.GetTexture().reset();
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::Release( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    for ( TProgramMap::iterator i = m_programs.begin(); i != m_programs.end(); ++i )
        ReleaseProgram( (*i).second );
    m_programs.clear();
    for ( TTextureMap::iterator i = m_textures.begin(); i != m_textures.end(); ++i )
        ReleaseTexture( (*i).second );
    m_textures.clear();
    if ( GUCEF_NULL != m_quadData )
    {
        OGRE_DELETE m_quadData;
        m_quadData = GUCEF_NULL;
    }
    m_quadBuffer.reset();
    m_available = false;
}

/*-------------------------------------------------------------------------*/

COgreGuiEffects::CProgram*
COgreGuiEffects::UseProgram( GUI::CGUIContext& context, const CORE::CString& effectName )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    const GUI::CGuiEffect* effect = context.GetEffect( effectName );
    if ( GUCEF_NULL == effect )
        return GUCEF_NULL;
    const UInt32 revision = context.GetEffectRevision( effectName );

    TProgramMap::iterator found = m_programs.find( effectName );
    if ( found != m_programs.end() && (*found).second.GetRevision() == revision )
        return (*found).second.HasFailed() ? GUCEF_NULL : &(*found).second;
    if ( found != m_programs.end() )
        ReleaseProgram( (*found).second );

    CProgram& made = m_programs[ effectName ];
    made.SetRevision( revision );
    made.SetFailed( true );
    try
    {
        const CORE::CString source = ( "glsl" == m_language ? g_glslHeader : g_glslesHeader ) + CORE::CString( g_fragmentStart ) + effect->GetGlslBody() + g_fragmentMain;
        const Ogre::String name = "GucefGui/Effect/" + Ogre::StringConverter::toString( m_id ) + "/" + Ogre::StringConverter::toString( ++m_counter );
        Ogre::GpuProgramManager& programs = Ogre::GpuProgramManager::getSingleton();
        Ogre::GpuProgramPtr program = programs.createProgram( name, Ogre::RGN_INTERNAL, m_language.C_String(), Ogre::GPT_FRAGMENT_PROGRAM );
        program->setSource( source.C_String() );
        program->load();
        if ( program->hasCompileError() || !program->isSupported() )
        {
            programs.remove( program );
            context.ReportEffectFailure( effectName, "its program does not compile on this render system (see the log of Ogre)" );
            return GUCEF_NULL;
        }
        made.SetProgram( program );
        made.SetParameters( program->createParameters() );
        made.GetParameters()->setIgnoreMissingParams( true );
        made.SetFailed( false );
    }
    catch ( const Ogre::Exception& e )
    {
        made.GetProgram().reset();
        made.GetParameters().reset();
        context.ReportEffectFailure( effectName, CORE::CString( "its program cannot be made: " ) + e.getFullDescription().c_str() );
        return GUCEF_NULL;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "OgreGuiEffects: Made the program of effect \"" << effectName << "\"" );
    return &made;
}

/*-------------------------------------------------------------------------*/

const COgreGuiEffects::CTexture*
COgreGuiEffects::UseTexture( GUI::CGUIContext& context, const CORE::CString& alias )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    const GUI::CGUIContext::CTextureEntry* entry = context.GetTexture( alias );
    if ( GUCEF_NULL == entry || entry->GetFaces().empty() )
        return GUCEF_NULL;
    const bool cube = GUI::CTextureDescription::TEXTURETYPE_CUBE == entry->GetDescription().GetType();

    TTextureMap::iterator found = m_textures.find( alias );
    if ( found != m_textures.end() && (*found).second.GetRevision() == entry->GetRevision() && (*found).second.IsCube() == cube )
        return &(*found).second;
    if ( found != m_textures.end() )
        ReleaseTexture( (*found).second );

    CTexture& made = m_textures[ alias ];
    made.SetRevision( entry->GetRevision() );
    made.SetCube( cube );
    try
    {
        const GUI::CTextureDescription& d = entry->GetDescription();
        const UInt32 perLevel = cube ? 6 : 1;
        const UInt32 levels = (UInt32) entry->GetFaces().size() / perLevel;
        if ( 0 == levels )
        {
            m_textures.erase( alias );
            return GUCEF_NULL;
        }
        const IMAGE::TPixelMapPtr& base = entry->GetFaces()[ 0 ];
        const Ogre::String name = "GucefGui/Texture/" + Ogre::StringConverter::toString( m_id ) + "/" + Ogre::StringConverter::toString( ++m_counter );
        // the levels the faces bring are written as they are, otherwise Ogre makes them when the texture wants them
        const bool ownLevels = levels > 1;
        const int mipmaps = ownLevels ? (int) levels - 1 : ( d.GetMipmaps() ? (int) Ogre::MIP_UNLIMITED : 0 );
        const int usage = ownLevels || !d.GetMipmaps() ? (int) Ogre::HBU_GPU_ONLY : (int) Ogre::TU_DEFAULT;
        made.SetTexture( Ogre::TextureManager::getSingleton().createManual( name, Ogre::RGN_INTERNAL, cube ? Ogre::TEX_TYPE_CUBE_MAP : Ogre::TEX_TYPE_2D,
                                                                          (Ogre::uint) base->GetWidthInPixels(), (Ogre::uint) base->GetHeightInPixels(), 1,
                                                                          mipmaps, Ogre::PF_BYTE_RGBA, usage ) );
        for ( UInt32 f=0; f<(UInt32)entry->GetFaces().size(); ++f )
        {
            const IMAGE::TPixelMapPtr& face = entry->GetFaces()[ f ];
            const Ogre::PixelBox box( (Ogre::uint32) face->GetWidthInPixels(), (Ogre::uint32) face->GetHeightInPixels(), 1, Ogre::PF_BYTE_RGBA, const_cast< void* >( face->GetDataPtr() ) );
            made.GetTexture()->getBuffer( f % perLevel, f / perLevel )->blitFromMemory( box );
        }

        made.SetSampler( Ogre::TextureManager::getSingleton().createSampler() );
        const Ogre::FilterOptions filter = d.GetLinear() ? Ogre::FO_LINEAR : Ogre::FO_POINT;
        made.GetSampler()->setFiltering( filter, filter, ( d.GetMipmaps() || ownLevels ) ? filter : Ogre::FO_NONE );
        const Ogre::TextureAddressingMode wrap = ( !cube && d.GetRepeat() ) ? Ogre::TAM_WRAP : Ogre::TAM_CLAMP;
        made.GetSampler()->setAddressingMode( wrap );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreGuiEffects: The texture \"" << alias << "\" cannot be made: " << e.getFullDescription() );
        ReleaseTexture( made );
        m_textures.erase( alias );
        return GUCEF_NULL;
    }
    return &made;
}

/*-------------------------------------------------------------------------*/

bool
COgreGuiEffects::Draw( COgreGuiMaterial& material                   ,
                       Ogre::RenderSystem& renderSystem             ,
                       GUI::CGUIContext& context                    ,
                       const CORE::CString& effectName              ,
                       const GUI::CEffectParameters& parameters     ,
                       float width                                  ,
                       float height                                 ,
                       float scale                                  ,
                       const Ogre::RenderOperation& operation       )
{GUCEF_TRACE;

    if ( !m_available || !material.IsInitialized() || !context.IsEffectAvailable( effectName ) )
        return false;
    const GUI::CGuiEffect* effect = context.GetEffect( effectName );
    if ( GUCEF_NULL == effect || !effect->IsValid( parameters ) )
        return false;

    // the textures first: one that is not there (yet) leaves the draw out this frame
    const GUI::CGuiEffect::TSamplerVector& samplers = effect->GetSamplers();
    GUCEF::vector< const CTexture* > textures( samplers.size(), (const CTexture*) GUCEF_NULL );
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        textures[ i ] = UseTexture( context, parameters.GetTextures()[ i ] );
        const bool wantCube = GUI::CGuiEffect::SAMPLER_CUBE == samplers[ i ].GetType();
        if ( GUCEF_NULL == textures[ i ] || textures[ i ]->IsCube() != wantCube )
            return false;
    }
    CProgram* program = UseProgram( context, effectName );
    if ( GUCEF_NULL == program )
        return false;

    try
    {
        Ogre::GpuProgramParameters& values = *program->GetParameters();
        values.setNamedConstant( "gucef_Size", Ogre::Vector2( width, height ) );
        values.setNamedConstant( "gucef_Scale", scale );
        for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
        {
            renderSystem._setTexture( 1 + i, true, textures[ i ]->GetTexture() );
            renderSystem._setSampler( 1 + i, *textures[ i ]->GetSampler() );
            values.setNamedConstant( samplers[ i ].GetName().C_String(), (int) ( 1 + i ) );
        }
        const GUI::CGuiEffect::TUniformVector& uniforms = effect->GetUniforms();
        const Float32* numbers = parameters.GetValues().empty() ? GUCEF_NULL : &parameters.GetValues()[ 0 ];
        for ( UInt32 i=0; i<(UInt32)uniforms.size() && GUCEF_NULL != numbers; ++i )
        {
            const GUI::CGuiEffect::CUniform& u = uniforms[ i ];
            if ( GUI::CGuiEffect::UNIFORM_MAT3 == u.GetType() )
            {
                // the matrices of Ogre are row major (its programs transpose them when they are given to GL), the ones of the effect are column major
                GUCEF::vector< Float32 > transposed( (size_t) u.GetCount() * 9 );
                for ( UInt32 m=0; m<u.GetCount(); ++m )
                    for ( UInt32 c=0; c<3; ++c )
                        for ( UInt32 r=0; r<3; ++r )
                            transposed[ m * 9 + r * 3 + c ] = numbers[ u.GetOffset() + m * 9 + c * 3 + r ];
                values.setNamedConstant( u.GetName().C_String(), &transposed[ 0 ], (size_t) u.GetCount(), (size_t) 9 );
                continue;
            }
            values.setNamedConstant( u.GetName().C_String(), numbers + u.GetOffset(), (size_t) u.GetCount(), (size_t) GetComponentCount( u.GetType() ) );
        }
        material.RenderWithProgram( renderSystem, operation, program->GetProgram(), program->GetParameters() );
        renderSystem._disableTextureUnitsFrom( 1 );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreGuiEffects: Drawing effect \"" << effectName << "\" failed: " << e.getFullDescription() );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreGuiEffects::DrawRectangle( COgreGuiMaterial& material                  ,
                                Ogre::RenderSystem& renderSystem            ,
                                GUI::CGUIContext& context                   ,
                                const CORE::CString& effectName             ,
                                const GUI::CEffectParameters& parameters    ,
                                float left                                  ,
                                float top                                   ,
                                float right                                 ,
                                float bottom                                ,
                                float width                                 ,
                                float height                                ,
                                float scale                                 ,
                                float opacity                               )
{GUCEF_TRACE;

    if ( !m_available )
        return false;
    try
    {
        if ( GUCEF_NULL == m_quadData )
        {
            m_quadData = OGRE_NEW Ogre::VertexData();
            m_quadData->vertexStart = 0;
            m_quadData->vertexCount = 4;
            Ogre::VertexDeclaration* declaration = m_quadData->vertexDeclaration;
            declaration->addElement( 0, offsetof( SQuadVertex, x ), Ogre::VET_FLOAT2, Ogre::VES_POSITION );
            declaration->addElement( 0, offsetof( SQuadVertex, u ), Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 );
            declaration->addElement( 0, offsetof( SQuadVertex, colour ), Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE );
            m_quadBuffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( sizeof( SQuadVertex ), 4, Ogre::HBU_CPU_TO_GPU );
            m_quadData->vertexBufferBinding->setBinding( 0, m_quadBuffer );
        }
        if ( opacity < 0.0f ) opacity = 0.0f;
        if ( opacity > 1.0f ) opacity = 1.0f;
        const UInt8 alpha = (UInt8) ( opacity * 255.0f + 0.5f );
        SQuadVertex* vertices = static_cast< SQuadVertex* >( m_quadBuffer->lock( Ogre::HardwareBuffer::HBL_DISCARD ) );
        const float xs[ 4 ] = { left, right, left, right };
        const float ys[ 4 ] = { top, top, bottom, bottom };
        const float us[ 4 ] = { 0.0f, 1.0f, 0.0f, 1.0f };
        const float vs[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
        for ( UInt32 i=0; i<4; ++i )
        {
            vertices[ i ].x = xs[ i ]; vertices[ i ].y = ys[ i ];
            vertices[ i ].u = us[ i ]; vertices[ i ].v = vs[ i ];
            vertices[ i ].colour[ 0 ] = 255; vertices[ i ].colour[ 1 ] = 255; vertices[ i ].colour[ 2 ] = 255; vertices[ i ].colour[ 3 ] = alpha;
        }
        m_quadBuffer->unlock();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreGuiEffects: The quad cannot be made: " << e.getFullDescription() );
        return false;
    }

    Ogre::RenderOperation operation;
    operation.vertexData = m_quadData;
    operation.indexData = GUCEF_NULL;
    operation.operationType = Ogre::RenderOperation::OT_TRIANGLE_STRIP;
    operation.useIndexes = false;
    return Draw( material, renderSystem, context, effectName, parameters, width, height, scale, operation );
}

/*-------------------------------------------------------------------------*/

void
COgreGuiEffects::CollectUnused( GUI::CGUIContext& context )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    for ( TTextureMap::iterator i = m_textures.begin(); i != m_textures.end(); )
    {
        if ( context.HasTexture( (*i).first ) )
        {
            ++i;
            continue;
        }
        ReleaseTexture( (*i).second );
        m_textures.erase( i++ );
    }
    for ( TProgramMap::iterator i = m_programs.begin(); i != m_programs.end(); )
    {
        if ( GUCEF_NULL != context.GetEffect( (*i).first ) )
        {
            ++i;
            continue;
        }
        ReleaseProgram( (*i).second );
        m_programs.erase( i++ );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
