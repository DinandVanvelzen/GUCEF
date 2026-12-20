/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#include <OgreRoot.h>
#include <OgreHlmsManager.h>
#include <OgreHighLevelGpuProgramManager.h>
#include <OgreResourceGroupManager.h>
#include <OgreException.h>
#include <OgreTextureGpuManager.h>
#include <OgreStagingTexture.h>
#include <OgreTextureBox.h>
#include <Vao/OgreVaoManager.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "guidriverOgreNext_COgreNextGuiEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The start of the fragment program of every effect: the varyings of the vertex program of the GUI material */
const char* const g_fragmentStart =
    "vulkan_layout( location = 0 ) in vec4 guiColour;\n"
    "vulkan_layout( location = 1 ) in vec2 guiUv;\n"
    "vulkan_layout( location = 0 ) out vec4 fragColour;\n";

const char* const g_fragmentMain =
    "void main()\n"
    "{\n"
    "    fragColour = Effect( guiUv ) * guiColour.a;\n"
    "}\n";

/** Memory layout of one vertex of the quads of DrawRectangle(): position, vertex colour, texture coordinate */
struct SQuadVertex
{
    float x, y;
    UInt8 colour[ 4 ];
    float u, v;
};

UInt32 g_effectsInstances = 0;

const UInt32 InitialQuadCapacity = 64;

/** The textures of the root layout Standard without the first: the most samplers an effect can have in it */
const UInt32 StandardLayoutSamplers = 3;

UInt32
GetComponentCount( GUI::CGuiEffect::EUniformType type )
{GUCEF_TRACE;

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

/**
 *  Writes the numbers of a uniform of the effect into its parameters. The constants of the render systems are laid out as
 *  their definition says: GL3Plus packs the elements, Vulkan puts them in a std140 block where the elements of an array and
 *  the columns of a matrix take 4 floats. The numbers of a matrix are column after column, as GLSL reads them.
 */
void
WriteUniform( Ogre::GpuProgramParameters& parameters, const GUI::CGuiEffect::CUniform& uniform, const Float32* numbers, bool transposeMatrices )
{GUCEF_TRACE;

    const Ogre::GpuConstantDefinition* definition = parameters._findNamedConstantDefinition( uniform.GetName().C_String(), false );
    if ( GUCEF_NULL == definition )
        return;

    const UInt32 perElement = GetComponentCount( uniform.GetType() );
    if ( GUI::CGuiEffect::UNIFORM_MAT3 == uniform.GetType() && transposeMatrices && 9 == definition->elementSize )
    {
        // GL3Plus hands the memory of a matrix to GL as rows
        for ( UInt32 e=0; e<uniform.GetCount(); ++e )
            for ( UInt32 c=0; c<3; ++c )
                for ( UInt32 r=0; r<3; ++r )
                    parameters._writeRawConstants( definition->physicalIndex + (size_t) e * 9 + (size_t) r * 3 + c, numbers + e * 9 + c * 3 + r, 1 );
        return;
    }
    if ( GUI::CGuiEffect::UNIFORM_MAT3 == uniform.GetType() && 9 != definition->elementSize )
    {
        for ( UInt32 e=0; e<uniform.GetCount(); ++e )
            for ( UInt32 c=0; c<3; ++c )
                parameters._writeRawConstants( definition->physicalIndex + (size_t) e * 12 + (size_t) c * 4, numbers + e * 9 + c * 3, 3 );
        return;
    }
    const size_t stride = uniform.GetCount() > 1 ? definition->elementSize : perElement;
    for ( UInt32 e=0; e<uniform.GetCount(); ++e )
        parameters._writeRawConstants( definition->physicalIndex + (size_t) e * stride, numbers + e * perElement, perElement );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGuiEffects::CProgram::CProgram( void )
    : program()
    , parameters()
    , revision( 0 )
    , failed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGuiEffects::CTexture::CTexture( void )
    : texture( GUCEF_NULL )
    , samplerblock( GUCEF_NULL )
    , revision( 0 )
    , cube( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGuiEffects::COgreNextGuiEffects( void )
    : m_material( GUCEF_NULL )
    , m_available( false )
    , m_language()
    , m_note()
    , m_id( ++g_effectsInstances )
    , m_counter( 0 )
    , m_programs()
    , m_textures()
    , m_quadVertexBuffer( GUCEF_NULL )
    , m_quadIndexBuffer( GUCEF_NULL )
    , m_quadVao( GUCEF_NULL )
    , m_quadVertices( GUCEF_NULL )
    , m_quadCapacity( 0 )
    , m_quadsInFrame( 0 )
    , m_quadFrame( 0 )
    , m_quadFrameValid( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGuiEffects::~COgreNextGuiEffects()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiEffects::IsShadingLanguageSupported( const CORE::CString& language )
{GUCEF_TRACE;

    return "glsl" == language || "glslvk" == language;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextGuiEffects::GetUnsupportedNote( const CORE::CString& language )
{GUCEF_TRACE;

    if ( IsShadingLanguageSupported( language ) )
        return CORE::CString::Empty;
    if ( language.IsNULLOrEmpty() )
        return "the render system has no shading language";
    return "the render system draws with " + language + ", effects are GLSL";
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiEffects::Initialise( COgreNextGuiMaterial& material )
{GUCEF_TRACE;

    Release();
    Ogre::RenderSystem* renderSystem = material.GetRenderSystem();
    if ( GUCEF_NULL == renderSystem )
    {
        m_note = "the GUI material is not initialised";
        return false;
    }
    const CORE::CString language = COgreNextGuiMaterial::GetShadingLanguage();
    if ( !IsShadingLanguageSupported( language ) )
    {
        m_note = GetUnsupportedNote( language );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: No effects: " << m_note );
        return false;
    }
    if ( !renderSystem->getVaoManager()->supportsPersistentMapping() )
    {
        m_note = "the render system has no persistent mapping of buffers, which the quads of effects need";
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: No effects: " << m_note );
        return false;
    }
    m_material = &material;
    m_language = language;
    bool geometryMade = false;
    try
    {
        geometryMade = MakeQuadGeometry( InitialQuadCapacity );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: The quad geometry cannot be made: " << e.getFullDescription().c_str() );
    }
    if ( !geometryMade )
    {
        m_note = "the quad geometry cannot be made";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: No effects: " << m_note );
        DestroyQuadGeometry( false );
        m_material = GUCEF_NULL;
        return false;
    }
    m_note = "effects are drawn with GLSL programs of OgreNext on " + language;
    m_available = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiEffects::IsAvailable( void ) const
{GUCEF_TRACE;

    return m_available;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextGuiEffects::GetNote( void ) const
{GUCEF_TRACE;

    return m_note;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiEffects::GetProgramCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_programs.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiEffects::GetTextureCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_textures.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiEffects::GetQuadCapacity( void ) const
{GUCEF_TRACE;

    return m_quadCapacity;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextGuiEffects::MakeFragmentSource( const GUI::CGuiEffect& effect, const CORE::CString& language )
{GUCEF_TRACE;

    const bool vulkan = "glslvk" == language;
    CORE::CString source = "#version ogre_glsl_ver_330\n\n";

    // the standard inputs and the uniforms: one parameter block on Vulkan
    source += "vulkan( layout( ogre_P0 ) uniform Params { )\n";
    source += "uniform vec2 gucef_Size;\nuniform float gucef_Scale;\n";
    const GUI::CGuiEffect::TUniformVector& uniforms = effect.GetUniforms();
    for ( UInt32 i=0; i<(UInt32)uniforms.size(); ++i )
    {
        const GUI::CGuiEffect::CUniform& u = uniforms[ i ];
        source += CORE::CString( "uniform " ) + GUI::CGuiEffect::GetGlslTypeName( u.GetType() ) + " " + u.GetName();
        if ( u.GetCount() > 1 )
            source += "[" + CORE::ToString( u.GetCount() ) + "]";
        source += ";\n";
    }
    source += "vulkan( }; )\n";

    // the samplers sit in the texture units 1 and up: a texture and a sampler object on Vulkan that the effect sees as one sampler
    const GUI::CGuiEffect::TSamplerVector& samplers = effect.GetSamplers();
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        const bool cube = GUI::CGuiEffect::SAMPLER_CUBE == samplers[ i ].GetType();
        const CORE::CString& name = samplers[ i ].GetName();
        const CORE::CString slot = CORE::ToString( 1 + i );
        if ( vulkan )
        {
            source += "layout( ogre_t" + slot + " ) uniform " + ( cube ? "textureCube " : "texture2D " ) + name + "_t;\n";
            source += "layout( ogre_s" + slot + " ) uniform sampler " + name + "_s;\n";
            source += "#define " + name + " " + ( cube ? "vkSamplerCube( " : "vkSampler2D( " ) + name + "_t, " + name + "_s )\n";
        }
        else
            source += CORE::CString( "uniform " ) + ( cube ? "samplerCube " : "sampler2D " ) + name + ";\n";
    }

    source += g_fragmentStart;
    source += "#line 1\n";
    source += effect.GetSource();
    source += "\n";
    source += g_fragmentMain;
    return source;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiEffects::ReleaseProgram( CProgram& program )
{GUCEF_TRACE;

    try
    {
        if ( GUCEF_NULL != program.program.get() && GUCEF_NULL != m_material )
        {
            m_material->ReleasePipelineStateObjects( program.program );
            Ogre::HighLevelGpuProgramManager::getSingleton().remove( program.program );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: A program cannot be released: " << e.getFullDescription().c_str() );
    }
    program.parameters.reset();
    program.program.reset();
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiEffects::ReleaseTexture( CTexture& texture )
{GUCEF_TRACE;

    try
    {
        Ogre::RenderSystem* renderSystem = GUCEF_NULL != m_material ? m_material->GetRenderSystem() : GUCEF_NULL;
        if ( GUCEF_NULL != renderSystem )
        {
            if ( GUCEF_NULL != texture.texture )
                renderSystem->getTextureGpuManager()->destroyTexture( texture.texture );
            if ( GUCEF_NULL != texture.samplerblock )
                Ogre::Root::getSingleton().getHlmsManager()->destroySamplerblock( texture.samplerblock );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: A texture cannot be released: " << e.getFullDescription().c_str() );
    }
    texture.texture = GUCEF_NULL;
    texture.samplerblock = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiEffects::DestroyQuadGeometry( bool keepIndexBuffer )
{GUCEF_TRACE;

    Ogre::RenderSystem* renderSystem = GUCEF_NULL != m_material ? m_material->GetRenderSystem() : GUCEF_NULL;
    if ( GUCEF_NULL != renderSystem )
    {
        Ogre::VaoManager* vaoManager = renderSystem->getVaoManager();
        if ( GUCEF_NULL != m_quadVao )
            vaoManager->destroyVertexArrayObject( m_quadVao );
        if ( GUCEF_NULL != m_quadVertexBuffer )
        {
            // the persistent mapping of a dynamic buffer is kept until it is released here
            if ( Ogre::MS_UNMAPPED != m_quadVertexBuffer->getMappingState() )
                m_quadVertexBuffer->unmap( Ogre::UO_UNMAP_ALL );
            vaoManager->destroyVertexBuffer( m_quadVertexBuffer );
        }
        if ( GUCEF_NULL != m_quadIndexBuffer && !keepIndexBuffer )
            vaoManager->destroyIndexBuffer( m_quadIndexBuffer );
    }
    m_quadVao = GUCEF_NULL;
    m_quadVertexBuffer = GUCEF_NULL;
    if ( !keepIndexBuffer )
        m_quadIndexBuffer = GUCEF_NULL;
    m_quadVertices = GUCEF_NULL;
    m_quadCapacity = 0;
    m_quadsInFrame = 0;
    m_quadFrameValid = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiEffects::MakeQuadGeometry( UInt32 quadCapacity )
{GUCEF_TRACE;

    DestroyQuadGeometry( true );
    Ogre::VaoManager* vaoManager = m_material->GetRenderSystem()->getVaoManager();

    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
    if ( sizeof( SQuadVertex ) != 20 )
        return false;

    // the index buffer is made once and with data: uploading data ends the render pass that is open on Vulkan, so it is made in Initialise()
    static const GUCEF::UInt16 quadIndices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    if ( GUCEF_NULL == m_quadIndexBuffer )
        m_quadIndexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, 6, Ogre::BT_IMMUTABLE, const_cast< GUCEF::UInt16* >( quadIndices ), false );
    m_quadVertexBuffer = vaoManager->createVertexBuffer( elements, (size_t) quadCapacity * 4, Ogre::BT_DYNAMIC_PERSISTENT_COHERENT, GUCEF_NULL, false );
    Ogre::VertexBufferPackedVec vertexBuffers;
    vertexBuffers.push_back( m_quadVertexBuffer );
    m_quadVao = vaoManager->createVertexArrayObject( vertexBuffers, m_quadIndexBuffer, Ogre::OT_TRIANGLE_LIST );
    m_quadCapacity = quadCapacity;
    return true;
}

/*-------------------------------------------------------------------------*/

unsigned char*
COgreNextGuiEffects::NextQuadVertices( UInt32& firstVertex )
{GUCEF_TRACE;

    Ogre::VaoManager* vaoManager = m_material->GetRenderSystem()->getVaoManager();

    if ( GUCEF_NULL == m_quadVao )
        return GUCEF_NULL;

    // a new frame of the VAO manager: the buffer is mapped once, with the slice of this frame
    const UInt32 frame = vaoManager->getFrameCount();
    if ( !m_quadFrameValid || m_quadFrame != frame )
    {
        m_quadFrame = frame;
        m_quadFrameValid = true;
        m_quadsInFrame = 0;
        m_quadVertices = static_cast< unsigned char* >( m_quadVertexBuffer->map( 0, m_quadVertexBuffer->getNumElements() ) );
        m_quadVertexBuffer->unmap( Ogre::UO_KEEP_PERSISTENT );
    }

    // more quads than the buffer has room for in this frame: a buffer with twice the room takes the rest of the frame, the
    // quads that are drawn stay valid as the manager lets a destroyed buffer live until the frames in flight are done
    if ( m_quadsInFrame >= m_quadCapacity )
    {
        const UInt32 capacity = m_quadCapacity * 2;
        if ( !MakeQuadGeometry( capacity ) )
            return GUCEF_NULL;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: The quad buffer has room for " << capacity << " quads per frame now" );
        return NextQuadVertices( firstVertex );
    }

    firstVertex = m_quadsInFrame * 4;
    ++m_quadsInFrame;
    return m_quadVertices + (size_t) firstVertex * sizeof( SQuadVertex );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiEffects::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_material )
    {
        try
        {
            for ( TProgramMap::iterator i = m_programs.begin(); i != m_programs.end(); ++i )
                ReleaseProgram( (*i).second );
            for ( TTextureMap::iterator i = m_textures.begin(); i != m_textures.end(); ++i )
                ReleaseTexture( (*i).second );
            DestroyQuadGeometry( false );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: Release failed: " << e.getFullDescription().c_str() );
        }
    }
    m_programs.clear();
    m_textures.clear();
    m_material = GUCEF_NULL;
    m_available = false;
}

/*-------------------------------------------------------------------------*/

COgreNextGuiEffects::CProgram*
COgreNextGuiEffects::UseProgram( GUI::CGUIContext& context, const CORE::CString& effectName )
{GUCEF_TRACE;

    const GUI::CGuiEffect* effect = context.GetEffect( effectName );
    if ( GUCEF_NULL == effect )
        return GUCEF_NULL;
    const UInt32 revision = context.GetEffectRevision( effectName );

    TProgramMap::iterator found = m_programs.find( effectName );
    if ( found != m_programs.end() && (*found).second.revision == revision )
        return (*found).second.failed ? GUCEF_NULL : &(*found).second;
    if ( found != m_programs.end() )
        ReleaseProgram( (*found).second );

    CProgram& made = m_programs[ effectName ];
    made.revision = revision;
    made.failed = true;
    Ogre::HighLevelGpuProgramPtr program;
    try
    {
        if ( effect->GetSamplers().size() > COgreNextGuiMaterial::GetMaxExtraTextures() )
        {
            context.ReportEffectFailure( effectName, "it has more samplers than the render system can bind" );
            return GUCEF_NULL;
        }
        const CORE::CString source = MakeFragmentSource( *effect, m_language );
        const CORE::CString name = "GucefGui/Effect/" + CORE::ToString( m_id ) + "/" + CORE::ToString( ++m_counter );
        program = Ogre::HighLevelGpuProgramManager::getSingleton().createProgram( name.C_String(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, m_language.C_String(), Ogre::GPT_FRAGMENT_PROGRAM );
        program->setPrefabRootLayout( effect->GetSamplers().size() > StandardLayoutSamplers ? Ogre::PrefabRootLayout::High : Ogre::PrefabRootLayout::Standard );
        program->setReplaceVersionMacro( true );
        program->setSource( source.C_String() );
        program->load();
        if ( !program->isLoaded() || program->hasCompileError() )
        {
            Ogre::HighLevelGpuProgramManager::getSingleton().remove( program );
            context.ReportEffectFailure( effectName, "its program does not compile on this render system (see the log of OgreNext)" );
            return GUCEF_NULL;
        }
        made.program = program;
        made.parameters = program->getDefaultParameters();
        made.parameters->setIgnoreMissingParams( true );
        made.failed = false;
    }
    catch ( const Ogre::Exception& e )
    {
        if ( GUCEF_NULL != program.get() )
            Ogre::HighLevelGpuProgramManager::getSingleton().remove( program );
        made.program.reset();
        made.parameters.reset();
        context.ReportEffectFailure( effectName, CORE::CString( "its program cannot be made: " ) + e.getFullDescription().c_str() );
        return GUCEF_NULL;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: Made the program of effect \"" << effectName << "\"" );
    return &made;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiEffects::UploadLevel( Ogre::TextureGpu* texture, UInt8 mipLevel, UInt32 slice, const UInt8* rgba, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textureManager = m_material->GetRenderSystem()->getTextureGpuManager();
    Ogre::StagingTexture* stagingTexture = textureManager->getStagingTexture( width, height, 1u, 1u, texture->getPixelFormat() );
    stagingTexture->startMapRegion();
    Ogre::TextureBox box = stagingTexture->mapRegion( width, height, 1u, 1u, texture->getPixelFormat() );
    if ( GUCEF_NULL == box.data )
    {
        stagingTexture->stopMapRegion();
        textureManager->removeStagingTexture( stagingTexture );
        return false;
    }
    box.copyFrom( rgba, width, height, width * 4 );
    stagingTexture->stopMapRegion();

    Ogre::TextureBox destination = texture->getEmptyBox( mipLevel );
    destination.sliceStart = slice;
    destination.numSlices = 1u;
    stagingTexture->upload( box, texture, mipLevel, GUCEF_NULL, &destination, true );
    textureManager->removeStagingTexture( stagingTexture );
    return true;
}

/*-------------------------------------------------------------------------*/

const COgreNextGuiEffects::CTexture*
COgreNextGuiEffects::UseTexture( GUI::CGUIContext& context, const CORE::CString& alias, bool mayEndPass )
{GUCEF_TRACE;

    const GUI::CGUIContext::CTextureEntry* entry = context.GetTexture( alias );
    if ( GUCEF_NULL == entry || entry->GetFaces().empty() )
        return GUCEF_NULL;
    const bool cube = GUI::CTextureDescription::TEXTURETYPE_CUBE == entry->GetDescription().GetType();

    TTextureMap::iterator found = m_textures.find( alias );
    if ( found != m_textures.end() && (*found).second.revision == entry->GetRevision() && (*found).second.cube == cube )
        return &(*found).second;
    if ( !mayEndPass && m_material->IsDrawing() && "glslvk" == m_language )
    {
        // uploading ends the render pass that is open: the texture has to be made with Prepare() before the pass
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: The texture \"" << alias << "\" was not prepared before the render pass, the effect is left out" );
        return GUCEF_NULL;
    }
    if ( found != m_textures.end() )
    {
        ReleaseTexture( (*found).second );
        m_textures.erase( found );
    }

    const GUI::CTextureDescription& d = entry->GetDescription();
    const UInt32 perLevel = cube ? 6 : 1;
    const UInt32 givenLevels = (UInt32) entry->GetFaces().size() / perLevel;
    if ( 0 == givenLevels )
        return GUCEF_NULL;
    const IMAGE::TPixelMapPtr& base = entry->GetFaces()[ 0 ];
    const UInt32 baseWidth = (UInt32) base->GetWidthInPixels();
    const UInt32 baseHeight = (UInt32) base->GetHeightInPixels();

    // the levels the faces bring are written as they are, otherwise the levels are made by averaging 2x2 pixels when the texture wants them
    UInt32 levels = givenLevels;
    if ( 1 == givenLevels && d.GetMipmaps() )
    {
        levels = 1;
        for ( UInt32 size = baseWidth > baseHeight ? baseWidth : baseHeight; size > 1; size >>= 1 )
            ++levels;
    }

    CTexture& made = m_textures[ alias ];
    made.revision = entry->GetRevision();
    made.cube = cube;
    try
    {
        Ogre::TextureGpuManager* textureManager = m_material->GetRenderSystem()->getTextureGpuManager();
        const CORE::CString name = "GucefGui/Texture/" + CORE::ToString( m_id ) + "/" + CORE::ToString( ++m_counter );
        made.texture = textureManager->createTexture( name.C_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, cube ? Ogre::TextureTypes::TypeCube : Ogre::TextureTypes::Type2D );
        made.texture->setResolution( baseWidth, baseHeight, cube ? 6u : 1u );
        made.texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
        made.texture->setNumMipmaps( (Ogre::uint8) levels );
        made.texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        made.texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );

        // the level above, per face, for the levels that are made here
        GUCEF::vector< GUCEF::vector< UInt8 > > previous( perLevel );
        UInt32 previousWidth = baseWidth;
        UInt32 previousHeight = baseHeight;
        for ( UInt32 level=0; level<levels; ++level )
        {
            for ( UInt32 face=0; face<perLevel; ++face )
            {
                if ( level < givenLevels )
                {
                    const IMAGE::TPixelMapPtr& pixels = entry->GetFaces()[ level * perLevel + face ];
                    const UInt32 w = (UInt32) pixels->GetWidthInPixels();
                    const UInt32 h = (UInt32) pixels->GetHeightInPixels();
                    if ( !UploadLevel( made.texture, (Ogre::uint8) level, face, static_cast< const UInt8* >( pixels->GetDataPtr() ), w, h ) )
                        OGRE_EXCEPT( Ogre::Exception::ERR_RENDERINGAPI_ERROR, "the staging texture cannot be mapped", "UseTexture" );
                    if ( givenLevels < levels )
                    {
                        previous[ face ].assign( static_cast< const UInt8* >( pixels->GetDataPtr() ), static_cast< const UInt8* >( pixels->GetDataPtr() ) + (size_t) w * h * 4 );
                        previousWidth = w;
                        previousHeight = h;
                    }
                    continue;
                }

                // the average of 2x2 pixels of the level above, premultiplied colours as they are
                const UInt32 w = baseWidth >> level > 0 ? baseWidth >> level : 1;
                const UInt32 h = baseHeight >> level > 0 ? baseHeight >> level : 1;
                GUCEF::vector< UInt8 > smaller( (size_t) w * h * 4 );
                for ( UInt32 y=0; y<h; ++y )
                {
                    const UInt32 y0 = y * 2 < previousHeight ? y * 2 : previousHeight - 1;
                    const UInt32 y1 = y * 2 + 1 < previousHeight ? y * 2 + 1 : previousHeight - 1;
                    for ( UInt32 x=0; x<w; ++x )
                    {
                        const UInt32 x0 = x * 2 < previousWidth ? x * 2 : previousWidth - 1;
                        const UInt32 x1 = x * 2 + 1 < previousWidth ? x * 2 + 1 : previousWidth - 1;
                        for ( UInt32 c=0; c<4; ++c )
                        {
                            const UInt32 sum = (UInt32) previous[ face ][ ( (size_t) y0 * previousWidth + x0 ) * 4 + c ] + previous[ face ][ ( (size_t) y0 * previousWidth + x1 ) * 4 + c ] +
                                               previous[ face ][ ( (size_t) y1 * previousWidth + x0 ) * 4 + c ] + previous[ face ][ ( (size_t) y1 * previousWidth + x1 ) * 4 + c ];
                            smaller[ ( (size_t) y * w + x ) * 4 + c ] = (UInt8) ( ( sum + 2 ) / 4 );
                        }
                    }
                }
                if ( !UploadLevel( made.texture, (Ogre::uint8) level, face, &smaller[ 0 ], w, h ) )
                    OGRE_EXCEPT( Ogre::Exception::ERR_RENDERINGAPI_ERROR, "the staging texture cannot be mapped", "UseTexture" );
                previous[ face ].swap( smaller );
            }
            if ( level >= givenLevels )
            {
                previousWidth = baseWidth >> level > 0 ? baseWidth >> level : 1;
                previousHeight = baseHeight >> level > 0 ? baseHeight >> level : 1;
            }
        }

        Ogre::HlmsSamplerblock samplerblock;
        const Ogre::FilterOptions filter = d.GetLinear() ? Ogre::FO_LINEAR : Ogre::FO_POINT;
        samplerblock.mMinFilter = filter;
        samplerblock.mMagFilter = filter;
        samplerblock.mMipFilter = levels > 1 ? filter : Ogre::FO_NONE;
        const Ogre::TextureAddressingMode wrap = ( !cube && d.GetRepeat() ) ? Ogre::TAM_WRAP : Ogre::TAM_CLAMP;
        samplerblock.mU = wrap;
        samplerblock.mV = wrap;
        samplerblock.mW = wrap;
        made.samplerblock = Ogre::Root::getSingleton().getHlmsManager()->getSamplerblock( samplerblock );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: The texture \"" << alias << "\" cannot be made: " << e.getFullDescription().c_str() );
        ReleaseTexture( made );
        m_textures.erase( alias );
        return GUCEF_NULL;
    }
    return &made;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiEffects::Prepare( GUI::CGUIContext& context, const CORE::CString& effectName, const GUI::CEffectParameters& parameters )
{GUCEF_TRACE;

    if ( !m_available )
        return false;
    const GUI::CGuiEffect* effect = context.GetEffect( effectName );
    if ( GUCEF_NULL == effect || !effect->IsValid( parameters ) )
        return false;
    for ( UInt32 i=0; i<(UInt32)effect->GetSamplers().size(); ++i )
        if ( GUCEF_NULL == UseTexture( context, parameters.GetTextures()[ i ], true ) )
            return false;
    return GUCEF_NULL != UseProgram( context, effectName );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiEffects::Draw( GUI::CGUIContext& context                    ,
                           const CORE::CString& effectName              ,
                           const GUI::CEffectParameters& parameters     ,
                           float width                                  ,
                           float height                                 ,
                           float scale                                  ,
                           Ogre::VertexArrayObject* vao                 ,
                           UInt32 indexStart                            ,
                           UInt32 indexCount                            ,
                           UInt32 vertexStart                           )
{GUCEF_TRACE;

    if ( !m_available || !m_material->IsDrawing() || !context.IsEffectAvailable( effectName ) )
        return false;
    const GUI::CGuiEffect* effect = context.GetEffect( effectName );
    if ( GUCEF_NULL == effect || !effect->IsValid( parameters ) )
        return false;

    // the textures first: one that is not there (yet) leaves the draw out this frame
    const GUI::CGuiEffect::TSamplerVector& samplers = effect->GetSamplers();
    GUCEF::vector< const CTexture* > textures( samplers.size(), (const CTexture*) GUCEF_NULL );
    for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
    {
        textures[ i ] = UseTexture( context, parameters.GetTextures()[ i ], false );
        const bool wantCube = GUI::CGuiEffect::SAMPLER_CUBE == samplers[ i ].GetType();
        if ( GUCEF_NULL == textures[ i ] || textures[ i ]->cube != wantCube )
            return false;
    }
    CProgram* program = UseProgram( context, effectName );
    if ( GUCEF_NULL == program )
        return false;

    try
    {
        Ogre::GpuProgramParameters& values = *program->parameters;
        values.setNamedConstant( "gucef_Size", Ogre::Vector2( width, height ) );
        values.setNamedConstant( "gucef_Scale", scale );
        for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
        {
            // GL3Plus reads the texture unit of a sampler from its uniform, Vulkan from its binding
            if ( "glsl" == m_language )
                values.setNamedConstant( samplers[ i ].GetName().C_String(), (int) ( 1 + i ) );
        }
        const GUI::CGuiEffect::TUniformVector& uniforms = effect->GetUniforms();
        const Float32* numbers = parameters.GetValues().empty() ? GUCEF_NULL : &parameters.GetValues()[ 0 ];
        for ( UInt32 i=0; i<(UInt32)uniforms.size() && GUCEF_NULL != numbers; ++i )
            WriteUniform( values, uniforms[ i ], numbers + uniforms[ i ].GetOffset(), "glsl" == m_language );

        m_material->SetFragmentProgram( program->program, program->parameters );
        for ( UInt32 i=0; i<(UInt32)samplers.size(); ++i )
            m_material->SetExtraTexture( i, textures[ i ]->texture, textures[ i ]->samplerblock );
        const bool drawn = m_material->Render( vao, indexStart, indexCount, vertexStart );
        m_material->ClearFragmentProgram();
        return drawn;
    }
    catch ( const Ogre::Exception& e )
    {
        m_material->ClearFragmentProgram();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: Drawing effect \"" << effectName << "\" failed: " << e.getFullDescription().c_str() );
        context.ReportEffectFailure( effectName, CORE::CString( "drawing it failed: " ) + e.getFullDescription().c_str() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiEffects::DrawRectangle( GUI::CGUIContext& context                   ,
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

    UInt32 firstVertex = 0;
    try
    {
        unsigned char* memory = NextQuadVertices( firstVertex );
        if ( GUCEF_NULL == memory )
            return false;
        if ( opacity < 0.0f ) opacity = 0.0f;
        if ( opacity > 1.0f ) opacity = 1.0f;
        const UInt8 alpha = (UInt8) ( opacity * 255.0f + 0.5f );
        SQuadVertex* vertices = reinterpret_cast< SQuadVertex* >( memory );
        const float xs[ 4 ] = { left, right, right, left };
        const float ys[ 4 ] = { top, top, bottom, bottom };
        const float us[ 4 ] = { 0.0f, 1.0f, 1.0f, 0.0f };
        const float vs[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
        for ( UInt32 i=0; i<4; ++i )
        {
            vertices[ i ].x = xs[ i ]; vertices[ i ].y = ys[ i ];
            vertices[ i ].u = us[ i ]; vertices[ i ].v = vs[ i ];
            vertices[ i ].colour[ 0 ] = 255; vertices[ i ].colour[ 1 ] = 255; vertices[ i ].colour[ 2 ] = 255; vertices[ i ].colour[ 3 ] = alpha;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiEffects: The quad cannot be made: " << e.getFullDescription().c_str() );
        return false;
    }
    return Draw( context, effectName, parameters, width, height, scale, m_quadVao, 0, 6, firstVertex );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiEffects::CollectUnused( GUI::CGUIContext& context )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_material )
        return;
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

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
