/*
 *  guidriverRmlUIOgreNext: gucefGUI driver drawing RmlUi through OgreNext, over the 3D scene of an OgreNext window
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

#include <stddef.h>
#include <math.h>
#include <string.h>

#include <RmlUi/Core/Vertex.h>
#include <RmlUi/Core/Matrix4.h>
#include <RmlUi/Core/Variant.h>
#include <RmlUi/Core/Dictionary.h>

#include "OgreRenderSystem.h"
#include "OgreArchive.h"
#include "OgreArchiveManager.h"
#include "OgreString.h"
#include "OgreRenderPassDescriptor.h"
#include "OgreImage2.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreStagingTexture.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "OgreException.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferPacked.h"
#include "Vao/OgreIndexBufferPacked.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H
#include "guidriverRmlUI_CRmlUIEffectDraw.h"
#define GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H
#endif /* GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H ? */

#include "guidriverRmlUIOgreNext_CRmlUIOgreNextRenderInterface.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERRMLUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUIDRIVEROGRENEXT::COgreNextGuiMaterial TMaterial;

/** Bytes of one vertex: position float2, colour four bytes, texture coordinate float2 */
const UInt32 VertexSize = 20;

/** The archive of OgreNextPlugin_GucefVFS over a directory of the VFS; OgreNext keeps it for the next image of the directory */
Ogre::Archive*
GetVfsArchive( const Ogre::String& directory )
{GUCEF_TRACE;

    Ogre::ArchiveManager& archives = Ogre::ArchiveManager::getSingleton();
    if ( !archives.hasArchiveFactory( "GucefVFS" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: Images are read through the VFS archive of the OgreNext plugin OgreNextPlugin_GucefVFS, which is not loaded" );
        return GUCEF_NULL;
    }
    return archives.load( directory, "GucefVFS", true );
}

/** The elements of the vertex of Rml::Vertex */
Ogre::VertexElement2Vec
MakeVertexElements( void )
{GUCEF_TRACE;

    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
    return elements;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRmlUIOgreNextRenderInterface::CGeometry::CGeometry( void )
    : vertexBuffer( GUCEF_NULL )
    , indexBuffer( GUCEF_NULL )
    , vao( GUCEF_NULL )
    , vertexCount( 0 )
    , indexCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRmlUIOgreNextRenderInterface::CTexture::CTexture( void )
    : texture( GUCEF_NULL )
    , owned( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRmlUIOgreNextRenderInterface::CRmlUIOgreNextRenderInterface( void )
    : Rml::RenderInterface()
    , m_material( TMaterial::BLENDMODE_PREMULTIPLIED )
    , m_effects()
    , m_compiled()
    , m_renderSystem( GUCEF_NULL )
    , m_targetWidth( 0 )
    , m_targetHeight( 0 )
    , m_offsetX( 0.0f )
    , m_offsetY( 0.0f )
    , m_scaleX( 1.0f )
    , m_scaleY( 1.0f )
    , m_scissorEnabled( false )
    , m_scissorRegion()
    , m_clipMaskEnabled( false )
    , m_stencilTestValue( 1 )
    , m_transform( Ogre::Matrix4::IDENTITY )
    , m_nextTexture( GUCEF_NULL )
    , m_clearQuad()
    , m_geometryCount( 0 )
    , m_textureCount( 0 )
    , m_drawCalls( 0 )
    , m_skippedEffectDraws( 0 )
    , m_textureCounter( 0 )
    , m_lastGenerated( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRmlUIOgreNextRenderInterface::~CRmlUIOgreNextRenderInterface()
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( 0 != m_geometryCount || 0 != m_textureCount )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: Destroyed while RmlUi still has " << m_geometryCount
            << " geometries and " << m_textureCount << " textures of it" );
    }
    for ( TCompiledSet::iterator i = m_compiled.begin(); i != m_compiled.end(); ++i )
        delete *i;
    m_compiled.clear();
    m_effects.Release();
    DestroyClearQuad();
    m_material.Release();
    m_renderSystem = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::Initialize( Ogre::RenderSystem* renderSystem )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL == renderSystem || !m_material.Initialize( renderSystem ) )
        return false;
    m_renderSystem = renderSystem;
    if ( !MakeClearQuad() )
    {
        m_material.Release();
        m_renderSystem = GUCEF_NULL;
        return false;
    }

    if ( m_effects.Initialise( m_material ) )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: " << m_effects.GetNote() );
    }
    else
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: GUI effects are not drawn: " << m_effects.GetNote() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_material.IsInitialized();
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::MakeClearQuad( void )
{GUCEF_TRACE;

    // a quad over the unit square: the transform of the material stretches it over the whole target
    if ( sizeof( Rml::Vertex ) != VertexSize )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: The vertex of RmlUi has " << (UInt32) sizeof( Rml::Vertex ) << " bytes, expected " << VertexSize );
        return false;
    }
    const float xs[ 4 ] = { 0.0f, 1.0f, 1.0f, 0.0f };
    const float ys[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
    Rml::Vertex rmlVertices[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
    {
        rmlVertices[ i ].position = Rml::Vector2f( xs[ i ], ys[ i ] );
        rmlVertices[ i ].colour = Rml::ColourbPremultiplied( 255, 255, 255, 255 );
        rmlVertices[ i ].tex_coord = Rml::Vector2f( xs[ i ], ys[ i ] );
    }
    const int indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };

    Rml::CompiledGeometryHandle handle = CompileGeometry( Rml::Span< const Rml::Vertex >( rmlVertices, 4 ), Rml::Span< const int >( indices, 6 ) );
    if ( 0 == handle )
        return false;
    CGeometry* compiled = reinterpret_cast< CGeometry* >( handle );
    if ( GUCEF_NULL == compiled->vao )
    {
        ReleaseGeometry( handle );
        return false;
    }
    m_clearQuad = *compiled;
    GUCEF_DELETE compiled;
    --m_geometryCount;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::DestroyClearQuad( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem || GUCEF_NULL == m_clearQuad.vao )
        return;
    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    vaoManager->destroyVertexArrayObject( m_clearQuad.vao );
    vaoManager->destroyIndexBuffer( m_clearQuad.indexBuffer );
    vaoManager->destroyVertexBuffer( m_clearQuad.vertexBuffer );
    m_clearQuad = CGeometry();
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::AreEffectsAvailable( void ) const
{GUCEF_TRACE;

    return m_effects.IsAvailable();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRmlUIOgreNextRenderInterface::GetEffectNote( void ) const
{GUCEF_TRACE;

    return m_effects.GetNote();
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::PrepareEffect( GUI::CGUIContext& context, const CORE::CString& effectName, const GUI::CEffectParameters& parameters )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    return m_effects.IsAvailable() && m_effects.Prepare( context, effectName, parameters );
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOgreNextRenderInterface::PrepareCompiledEffects( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    UInt32 failures = 0;
    if ( !m_effects.IsAvailable() )
        return failures;
    TCompiledSet::iterator i = m_compiled.begin();
    while ( i != m_compiled.end() )
    {
        const guidriverRmlUI::CRmlUIEffectDraw* compiled = (*i);
        if ( GUCEF_NULL == compiled->GetContext() || !m_effects.Prepare( *compiled->GetContext(), compiled->GetEffect(), compiled->GetParameters() ) )
            ++failures;
        ++i;
    }
    return failures;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOgreNextRenderInterface::GetSkippedEffectDrawCount( void ) const
{GUCEF_TRACE;

    return m_skippedEffectDraws;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::CollectUnused( GUI::CGUIContext& context )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    m_effects.CollectUnused( context );
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOgreNextRenderInterface::GetEffectProgramCount( void ) const
{GUCEF_TRACE;

    return m_effects.GetProgramCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOgreNextRenderInterface::GetEffectTextureCount( void ) const
{GUCEF_TRACE;

    return m_effects.GetTextureCount();
}

/*-------------------------------------------------------------------------*/

const GUIDRIVEROGRENEXT::COgreNextGuiMaterial&
CRmlUIOgreNextRenderInterface::GetMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::BeginFrame( const GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ,
                                           float offsetX                                                 ,
                                           float offsetY                                                 ,
                                           float scaleX                                                  ,
                                           float scaleY                                                  )
{GUCEF_TRACE;

    if ( !m_material.IsInitialized() || !m_material.BeginDrawing( drawContext ) )
        return false;

    m_targetWidth = drawContext.GetTargetWidth();
    m_targetHeight = drawContext.GetTargetHeight();
    m_offsetX = offsetX;
    m_offsetY = offsetY;
    m_scaleX = scaleX;
    m_scaleY = scaleY;
    m_scissorEnabled = false;
    m_clipMaskEnabled = false;
    m_stencilTestValue = 1;
    m_transform = Ogre::Matrix4::IDENTITY;
    m_drawCalls = 0;

    const bool flip = drawContext.GetRenderSystem()->getCurrentPassDescriptor()->requiresTextureFlipping();
    m_material.SetProjection( TMaterial::MakeProjection( offsetX, offsetY, scaleX, scaleY, m_targetWidth, m_targetHeight, flip ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::EndFrame( void )
{GUCEF_TRACE;

    if ( m_material.IsDrawing() )
    {
        m_material.SetColourWriteEnabled( true );
        m_material.EndDrawing();
    }
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::IsDrawing( void ) const
{GUCEF_TRACE;

    return m_material.IsDrawing();
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::SetNextGeneratedTexture( Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    m_nextTexture = texture;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CRmlUIOgreNextRenderInterface::GetOgreTexture( Rml::TextureHandle texture )
{GUCEF_TRACE;

    if ( 0 == texture )
        return GUCEF_NULL;
    return reinterpret_cast< CTexture* >( texture )->texture;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOgreNextRenderInterface::GetGeometryCount( void ) const
{GUCEF_TRACE;

    return m_geometryCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOgreNextRenderInterface::GetTextureCount( void ) const
{GUCEF_TRACE;

    return m_textureCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRmlUIOgreNextRenderInterface::GetDrawCallCount( void ) const
{GUCEF_TRACE;

    return m_drawCalls;
}

/*-------------------------------------------------------------------------*/

const Ogre::Matrix4&
CRmlUIOgreNextRenderInterface::GetTransform( void ) const
{GUCEF_TRACE;

    return m_transform;
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::GetTargetScissor( Int32& left, Int32& top, Int32& right, Int32& bottom ) const
{GUCEF_TRACE;

    // the region in pixels of the target, out to the pixels the scaled region touches
    left = (Int32) floorf( m_offsetX + m_scissorRegion.Left() * m_scaleX );
    top = (Int32) floorf( m_offsetY + m_scissorRegion.Top() * m_scaleY );
    right = (Int32) ceilf( m_offsetX + m_scissorRegion.Right() * m_scaleX );
    bottom = (Int32) ceilf( m_offsetY + m_scissorRegion.Bottom() * m_scaleY );
    if ( m_targetWidth > 0 && m_targetHeight > 0 )
    {
        const Int32 width = (Int32) m_targetWidth;
        const Int32 height = (Int32) m_targetHeight;
        left = left < 0 ? 0 : ( left > width ? width : left );
        right = right < left ? left : ( right > width ? width : right );
        top = top < 0 ? 0 : ( top > height ? height : top );
        bottom = bottom < top ? top : ( bottom > height ? height : bottom );
    }
    return m_scissorEnabled;
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::GetGeometryCounts( Rml::CompiledGeometryHandle geometry, UInt32& vertexCount, UInt32& indexCount )
{GUCEF_TRACE;

    if ( 0 == geometry )
        return false;
    const CGeometry* compiled = reinterpret_cast< const CGeometry* >( geometry );
    vertexCount = compiled->vertexCount;
    indexCount = compiled->indexCount;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::RestartPassIfDrawing( void )
{GUCEF_TRACE;

    if ( m_material.IsDrawing() )
        m_material.RestartRenderPass();
}

/*-------------------------------------------------------------------------*/

Rml::CompiledGeometryHandle
CRmlUIOgreNextRenderInterface::CompileGeometry( Rml::Span< const Rml::Vertex > vertices, Rml::Span< const int > indices )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    CGeometry* geometry = GUCEF_NEW CGeometry();
    ++m_geometryCount;
    if ( vertices.empty() || indices.empty() || GUCEF_NULL == m_renderSystem || sizeof( Rml::Vertex ) != VertexSize )
        return reinterpret_cast< Rml::CompiledGeometryHandle >( geometry );

    Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
    try
    {
        // the buffers keep a copy of the data they are made with: 'keepAsShadow' is off
        geometry->vertexBuffer = vaoManager->createVertexBuffer( MakeVertexElements(), vertices.size(), Ogre::BT_IMMUTABLE,
                                                                 const_cast< Rml::Vertex* >( vertices.data() ), false );
        geometry->indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_32BIT, indices.size(), Ogre::BT_IMMUTABLE,
                                                               const_cast< int* >( indices.data() ), false );
        Ogre::VertexBufferPackedVec vertexBuffers;
        vertexBuffers.push_back( geometry->vertexBuffer );
        geometry->vao = vaoManager->createVertexArrayObject( vertexBuffers, geometry->indexBuffer, Ogre::OT_TRIANGLE_LIST );
        geometry->vertexCount = (UInt32) vertices.size();
        geometry->indexCount = (UInt32) indices.size();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: Geometry could not be compiled: " << e.getFullDescription().c_str() );
        if ( GUCEF_NULL != geometry->indexBuffer )
            vaoManager->destroyIndexBuffer( geometry->indexBuffer );
        if ( GUCEF_NULL != geometry->vertexBuffer )
            vaoManager->destroyVertexBuffer( geometry->vertexBuffer );
        *geometry = CGeometry();
    }
    RestartPassIfDrawing();
    return reinterpret_cast< Rml::CompiledGeometryHandle >( geometry );
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::RenderGeometry( Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation, Rml::TextureHandle texture )
{GUCEF_TRACE;

    if ( !m_material.IsDrawing() || 0 == geometry )
        return;
    const CGeometry* compiled = reinterpret_cast< const CGeometry* >( geometry );
    if ( GUCEF_NULL == compiled->vao )
        return;
    m_material.SetTranslation( translation.x, translation.y );
    m_material.SetTexture( GetOgreTexture( texture ) );
    if ( m_material.Render( compiled->vao, 0, compiled->indexCount, 0 ) )
        ++m_drawCalls;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::ReleaseGeometry( Rml::CompiledGeometryHandle geometry )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( 0 == geometry )
        return;
    CGeometry* compiled = reinterpret_cast< CGeometry* >( geometry );
    if ( GUCEF_NULL != compiled->vao && GUCEF_NULL != m_renderSystem )
    {
        Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
        vaoManager->destroyVertexArrayObject( compiled->vao );
        vaoManager->destroyIndexBuffer( compiled->indexBuffer );
        vaoManager->destroyVertexBuffer( compiled->vertexBuffer );
    }
    GUCEF_DELETE compiled;
    if ( m_geometryCount > 0 )
        --m_geometryCount;
}

/*-------------------------------------------------------------------------*/

Rml::TextureHandle
CRmlUIOgreNextRenderInterface::MakeTexture( Ogre::TextureGpu* texture, bool owned )
{GUCEF_TRACE;

    CTexture* entry = GUCEF_NEW CTexture();
    entry->texture = texture;
    entry->owned = owned;
    ++m_textureCount;
    return reinterpret_cast< Rml::TextureHandle >( entry );
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::UploadPixels( Ogre::TextureGpu* texture, UInt32 x, UInt32 y, UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textureManager = m_renderSystem->getTextureGpuManager();
    const Ogre::PixelFormatGpu format = texture->getPixelFormat();
    Ogre::StagingTexture* stagingTexture = textureManager->getStagingTexture( width, height, 1u, 1u, format );
    if ( GUCEF_NULL == stagingTexture )
        return false;
    stagingTexture->startMapRegion();
    Ogre::TextureBox box = stagingTexture->mapRegion( width, height, 1u, 1u, format );
    if ( GUCEF_NULL == box.data )
    {
        stagingTexture->stopMapRegion();
        textureManager->removeStagingTexture( stagingTexture );
        return false;
    }
    box.copyFrom( rgba, width, height, (UInt32) rowBytes );
    stagingTexture->stopMapRegion();

    Ogre::TextureBox destination = box;
    destination.x = x;
    destination.y = y;
    destination.z = 0;
    stagingTexture->upload( box, texture, 0, GUCEF_NULL, &destination, true );
    textureManager->removeStagingTexture( stagingTexture );
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CRmlUIOgreNextRenderInterface::CreateTexture( UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderSystem || 0 == width || 0 == height )
        return GUCEF_NULL;

    Ogre::TextureGpuManager* textureManager = m_renderSystem->getTextureGpuManager();
    const CORE::CString name = "RmlUiOgreNext/" + CORE::PointerToString( this ) + "/Texture/" + CORE::UInt32ToString( ++m_textureCounter );
    Ogre::TextureGpu* texture = textureManager->createTexture( Ogre::String( name.C_String() ), Ogre::GpuPageOutStrategy::Discard,
                                                               Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2D );
    try
    {
        texture->setResolution( width, height );
        texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
        texture->setNumMipmaps( 1u );
        texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
        if ( UploadPixels( texture, 0, 0, width, height, rgba, rowBytes ) )
        {
            RestartPassIfDrawing();
            return texture;
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: No staging texture for " << width << "x" << height << " pixels" );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: A texture cannot be made: " << e.getFullDescription().c_str() );
    }
    textureManager->destroyTexture( texture );
    RestartPassIfDrawing();
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Rml::TextureHandle
CRmlUIOgreNextRenderInterface::LoadTexture( Rml::Vector2i& textureDimensions, const Rml::String& source )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    try
    {
        // the file in the VFS, read through the archive of OgreNextPlugin_GucefVFS over its directory (a listing of the
        // VFS root does not show what is mounted below it), decoded by the codecs of OgreNext for its extension
        Ogre::String path = source;
        while ( !path.empty() && ( '/' == path[ 0 ] || '\\' == path[ 0 ] ) )
            path.erase( 0, 1 );
        Ogre::String directory, fileName;
        Ogre::StringUtil::splitFilename( path, fileName, directory );
        Ogre::String baseName, extension;
        Ogre::StringUtil::splitBaseFilename( fileName, baseName, extension );
        Ogre::Archive* archive = GetVfsArchive( "/" + directory );
        if ( GUCEF_NULL == archive )
            return 0;
        Ogre::DataStreamPtr stream = archive->open( fileName );
        if ( !stream )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: The image \"" << source << "\" is not in the VFS" );
            return 0;
        }
        Ogre::Image2 image;
        image.load( stream, extension );

        const UInt32 width = image.getWidth();
        const UInt32 height = image.getHeight();
        if ( 0 == width || 0 == height || 1u != image.getDepthOrSlices() || Ogre::TextureTypes::Type2D != image.getTextureType() ||
             Ogre::PixelFormatGpuUtils::isCompressed( image.getPixelFormat() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: The image \"" << source << "\" is not a plain 2D image" );
            return 0;
        }

        // 8 bits per channel RGBA, which RmlUi draws with premultiplied alpha
        GUCEF::vector< UInt8 > rgba;
        rgba.resize( (size_t) width * height * 4 );
        Ogre::TextureBox destination( width, height, 1u, 1u, 4u, width * 4u, (size_t) width * height * 4 );
        destination.data = &rgba[ 0 ];
        const Ogre::TextureBox sourceBox = image.getData( 0 );
        Ogre::PixelFormatGpuUtils::bulkPixelConversion( sourceBox, image.getPixelFormat(), destination, Ogre::PFG_RGBA8_UNORM );
        UInt8* data = &rgba[ 0 ];
        const size_t count = (size_t) width * height;
        for ( size_t i=0; i<count; ++i, data+=4 )
        {
            const UInt32 a = data[ 3 ];
            data[ 0 ] = (UInt8) ( ( data[ 0 ] * a + 127 ) / 255 );
            data[ 1 ] = (UInt8) ( ( data[ 1 ] * a + 127 ) / 255 );
            data[ 2 ] = (UInt8) ( ( data[ 2 ] * a + 127 ) / 255 );
        }

        Ogre::TextureGpu* texture = CreateTexture( width, height, &rgba[ 0 ], (size_t) width * 4 );
        if ( GUCEF_NULL == texture )
            return 0;
        textureDimensions = Rml::Vector2i( (int) width, (int) height );
        return MakeTexture( texture, true );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: The image \"" << source << "\" cannot be loaded: " << e.getFullDescription().c_str() );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

Rml::TextureHandle
CRmlUIOgreNextRenderInterface::GenerateTexture( Rml::Span< const Rml::byte > source, Rml::Vector2i sourceDimensions )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL != m_nextTexture )
    {
        // a texture of the application, shown as it is
        Ogre::TextureGpu* texture = m_nextTexture;
        m_nextTexture = GUCEF_NULL;
        m_lastGenerated = MakeTexture( texture, false );
        return m_lastGenerated;
    }

    if ( sourceDimensions.x <= 0 || sourceDimensions.y <= 0 || source.size() < (size_t) sourceDimensions.x * sourceDimensions.y * 4 )
        return 0;
    Ogre::TextureGpu* texture = CreateTexture( (UInt32) sourceDimensions.x, (UInt32) sourceDimensions.y, source.data(), (size_t) sourceDimensions.x * 4 );
    if ( GUCEF_NULL == texture )
        return 0;
    m_lastGenerated = MakeTexture( texture, true );
    return m_lastGenerated;
}

/*-------------------------------------------------------------------------*/

Rml::TextureHandle
CRmlUIOgreNextRenderInterface::GetLastGeneratedTexture( void ) const
{GUCEF_TRACE;

    return m_lastGenerated;
}

/*-------------------------------------------------------------------------*/

bool
CRmlUIOgreNextRenderInterface::UpdateTextureRegion( Rml::TextureHandle texture, Int32 x, Int32 y, Int32 width, Int32 height, const Rml::byte* pixels, size_t rowBytes )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( 0 == texture || GUCEF_NULL == pixels || GUCEF_NULL == m_renderSystem || x < 0 || y < 0 || width <= 0 || height <= 0 ||
         rowBytes < (size_t) width * 4 || 0 != rowBytes % 4 )
        return false;
    CTexture* entry = reinterpret_cast< CTexture* >( texture );
    if ( !entry->owned || GUCEF_NULL == entry->texture )
        return false;
    if ( (UInt32) ( x + width ) > entry->texture->getWidth() || (UInt32) ( y + height ) > entry->texture->getHeight() )
        return false;
    try
    {
        const bool uploaded = UploadPixels( entry->texture, (UInt32) x, (UInt32) y, (UInt32) width, (UInt32) height, pixels, rowBytes );
        RestartPassIfDrawing();
        return uploaded;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUIOgreNextRenderInterface: A texture cannot be updated: " << e.getFullDescription().c_str() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::ReleaseTexture( Rml::TextureHandle texture )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( 0 == texture )
        return;
    CTexture* entry = reinterpret_cast< CTexture* >( texture );
    if ( entry->owned && GUCEF_NULL != entry->texture && GUCEF_NULL != m_renderSystem )
    {
        // a draw that has not reached the GPU yet may still use it: the texture manager keeps it until the frame is done
        m_renderSystem->getTextureGpuManager()->destroyTexture( entry->texture );
    }
    if ( m_lastGenerated == texture )
        m_lastGenerated = 0;
    GUCEF_DELETE entry;
    if ( m_textureCount > 0 )
        --m_textureCount;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::EnableScissorRegion( bool enable )
{GUCEF_TRACE;

    m_scissorEnabled = enable;
    ApplyScissor();
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::SetScissorRegion( Rml::Rectanglei region )
{GUCEF_TRACE;

    m_scissorRegion = region;
    ApplyScissor();
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::ApplyScissor( void )
{GUCEF_TRACE;

    if ( !m_material.IsDrawing() )
        return;
    Int32 left = 0, top = 0, right = 0, bottom = 0;
    if ( GetTargetScissor( left, top, right, bottom ) )
        m_material.SetScissor( true, left, top, right - left, bottom - top );
    else
        m_material.SetScissor( false, 0, 0, 0, 0 );
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::EnableClipMask( bool enable )
{GUCEF_TRACE;

    m_clipMaskEnabled = enable;
    ApplyStencil();
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::ApplyStencil( void )
{GUCEF_TRACE;

    if ( !m_material.IsDrawing() )
        return;
    if ( m_clipMaskEnabled )
    {
        // only where the mask has the value of the clip region
        m_material.SetStencil( TMaterial::STENCILMODE_EQUAL_REF, m_stencilTestValue );
    }
    else
        m_material.SetStencil( TMaterial::STENCILMODE_OFF, 0 );
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::ClearStencil( UInt8 value )
{GUCEF_TRACE;

    // the render pass has no stencil clear: a quad over the whole target writes the value, without colour
    Ogre::Matrix4 cover = Ogre::Matrix4::IDENTITY;
    cover[ 0 ][ 0 ] = (float) m_targetWidth / m_scaleX;
    cover[ 1 ][ 1 ] = (float) m_targetHeight / m_scaleY;
    cover[ 0 ][ 3 ] = -m_offsetX / m_scaleX;
    cover[ 1 ][ 3 ] = -m_offsetY / m_scaleY;

    m_material.SetStencil( TMaterial::STENCILMODE_WRITE_REF, value );
    m_material.SetColourWriteEnabled( false );
    m_material.SetTransform( &cover );
    m_material.SetTranslation( 0.0f, 0.0f );
    m_material.SetTexture( GUCEF_NULL );
    m_material.Render( m_clearQuad.vao, 0, m_clearQuad.indexCount, 0 );
    m_material.SetTransform( &m_transform );
    m_material.SetColourWriteEnabled( true );
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::RenderToClipMask( Rml::ClipMaskOperation operation, Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation )
{GUCEF_TRACE;

    if ( !m_material.IsDrawing() || 0 == geometry )
        return;
    const CGeometry* compiled = reinterpret_cast< const CGeometry* >( geometry );
    if ( GUCEF_NULL == compiled->vao )
        return;

    // as RmlUi's OpenGL 3 renderer: Set makes the geometry the mask, SetInverse everything but the geometry,
    // Intersect keeps the part of the mask that the geometry covers
    UInt32 writeValue = 1;
    UInt32 testValue = 1;
    TMaterial::TStencilMode mode = TMaterial::STENCILMODE_WRITE_REF;
    switch ( operation )
    {
        case Rml::ClipMaskOperation::Set:
        {
            ClearStencil( 0 );
            break;
        }
        case Rml::ClipMaskOperation::SetInverse:
        {
            ClearStencil( 1 );
            writeValue = 0;
            break;
        }
        case Rml::ClipMaskOperation::Intersect:
        {
            mode = TMaterial::STENCILMODE_EQUAL_INCREMENT;
            writeValue = m_stencilTestValue;
            testValue = m_stencilTestValue + 1;
            break;
        }
    }

    m_material.SetStencil( mode, writeValue );
    m_material.SetColourWriteEnabled( false );
    m_material.SetTranslation( translation.x, translation.y );
    m_material.SetTexture( GUCEF_NULL );
    m_material.Render( compiled->vao, 0, compiled->indexCount, 0 );
    m_material.SetColourWriteEnabled( true );

    m_stencilTestValue = testValue;
    m_clipMaskEnabled = true;
    ApplyStencil();
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::SetTransform( const Rml::Matrix4f* transform )
{GUCEF_TRACE;

    if ( GUCEF_NULL == transform )
    {
        m_transform = Ogre::Matrix4::IDENTITY;
    }
    else
    {
        // the same mathematical matrix, whatever the storage order RmlUi was built with
        for ( int row=0; row<4; ++row )
            for ( int column=0; column<4; ++column )
                m_transform[ row ][ column ] = transform->GetRow( row )[ column ];
    }
    m_material.SetTransform( &m_transform );
}

/*-------------------------------------------------------------------------*/

Rml::CompiledShaderHandle
CRmlUIOgreNextRenderInterface::CompileShader( const Rml::String& name, const Rml::Dictionary& parameters )
{GUCEF_TRACE;

    if ( name != guidriverRmlUI::RmlUIEffectShaderName || !m_effects.IsAvailable() )
        return Rml::CompiledShaderHandle();
    Rml::Dictionary::const_iterator found = parameters.find( guidriverRmlUI::RmlUIEffectDrawParameter );
    if ( found == parameters.end() || Rml::Variant::VOIDPTR != found->second.GetType() )
        return Rml::CompiledShaderHandle();
    const guidriverRmlUI::CRmlUIEffectDraw* draw = (const guidriverRmlUI::CRmlUIEffectDraw*) found->second.Get< void* >();
    if ( GUCEF_NULL == draw || GUCEF_NULL == draw->GetContext() )
        return Rml::CompiledShaderHandle();

    guidriverRmlUI::CRmlUIEffectDraw* compiled = GUCEF_NEW guidriverRmlUI::CRmlUIEffectDraw( *draw );
    m_compiled.insert( compiled );
    if ( m_material.IsDrawing() )
    {
        // compiled while the render pass is open: the program and the textures are made at once so that this frame has the effect, and
        // the pass that their uploads ended is begun again
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        m_effects.Prepare( *compiled->GetContext(), compiled->GetEffect(), compiled->GetParameters() );
        RestartPassIfDrawing();
    }
    return reinterpret_cast< Rml::CompiledShaderHandle >( compiled );
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::RenderShader( Rml::CompiledShaderHandle shader, Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation, Rml::TextureHandle texture )
{GUCEF_TRACE;

    guidriverRmlUI::CRmlUIEffectDraw* compiled = reinterpret_cast< guidriverRmlUI::CRmlUIEffectDraw* >( shader );
    if ( !m_material.IsDrawing() || 0 == geometry || m_compiled.find( compiled ) == m_compiled.end() )
        return;
    const CGeometry* geometryData = reinterpret_cast< const CGeometry* >( geometry );
    if ( GUCEF_NULL == geometryData->vao )
        return;
    m_material.SetTranslation( translation.x, translation.y );
    if ( m_effects.Draw( *compiled->GetContext(), compiled->GetEffect(), compiled->GetParameters(), compiled->GetWidth(), compiled->GetHeight(),
                         compiled->GetScale(), geometryData->vao, 0, geometryData->indexCount, 0 ) )
        ++m_drawCalls;
    else
        ++m_skippedEffectDraws;
}

/*-------------------------------------------------------------------------*/

void
CRmlUIOgreNextRenderInterface::ReleaseShader( Rml::CompiledShaderHandle shader )
{GUCEF_TRACE;

    guidriverRmlUI::CRmlUIEffectDraw* compiled = reinterpret_cast< guidriverRmlUI::CRmlUIEffectDraw* >( shader );
    TCompiledSet::iterator found = m_compiled.find( compiled );
    if ( found == m_compiled.end() )
        return;
    m_compiled.erase( found );
    delete compiled;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERRMLUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
