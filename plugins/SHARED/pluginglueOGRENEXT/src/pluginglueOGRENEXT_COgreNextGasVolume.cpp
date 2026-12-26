/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreSceneManager.h"
#include "OgreException.h"
#include "OgreBitwise.h"
#include "OgreHlmsManager.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureUnitState.h"
#include "OgreTextureGpuManager.h"
#include "OgreTextureBox.h"
#include "OgreStagingTexture.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Math/Simple/OgreAabb.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "pluginglueOGRENEXT_COgreNextLowLevelProgram.h"
#include "pluginglueOGRENEXT_COgreNextGasVolume.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/* the sky of OgreNext is in the group 212 and covers what was drawn before it without writing depth; 200 to 224 take v2 objects */
const UInt8 COgreNextGasVolume::RenderQueueGroup = 216;

static const char* const VertexProgramName = "GucefGasNext/RaymarchVP";
static const char* const FragmentProgramName = "GucefGasNext/RaymarchFP";
static const char* const SamplerNames[ 5 ] = { "gasDensity", "gasTemperature", "gasRamp", "gasLight0", "gasLight1" };
static const UInt32 RampWidth = 256;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
SetConstant( Ogre::GpuProgramParameters& parameters, const char* name, Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    parameters.setNamedConstant( name, Ogre::Vector4( x, y, z, w ) );
}

/*-------------------------------------------------------------------------*/

/** A mapped region of a staging texture with the size of a texture, copied to the texture by Upload() */
class CTextureUpload
{
    public:

    explicit CTextureUpload( Ogre::TextureGpu& texture )
        : m_texture( texture )
        , m_manager( *texture.getTextureManager() )
        , m_staging( GUCEF_NULL )
        , m_box()
    {GUCEF_TRACE;

        m_staging = m_manager.getStagingTexture( texture.getWidth(), texture.getHeight(), texture.getDepth(), 1u, texture.getPixelFormat() );
        m_staging->startMapRegion();
        m_box = m_staging->mapRegion( texture.getWidth(), texture.getHeight(), texture.getDepth(), 1u, texture.getPixelFormat() );
    }

    ~CTextureUpload()
    {GUCEF_TRACE;

        m_manager.removeStagingTexture( m_staging );
    }

    /** The memory of a row of cells; NULL when the region cannot be mapped */
    UInt8* GetRow( UInt32 y, UInt32 z )
    {GUCEF_TRACE;

        return GUCEF_NULL == m_box.data ? GUCEF_NULL : static_cast< UInt8* >( m_box.at( 0, y, z ) );
    }

    bool Upload( void )
    {GUCEF_TRACE;

        m_staging->stopMapRegion();
        if ( GUCEF_NULL == m_box.data )
            return false;
        m_staging->upload( m_box, &m_texture, 0, GUCEF_NULL, GUCEF_NULL, true );
        return true;
    }

    private:

    CTextureUpload( const CTextureUpload& src );
    CTextureUpload& operator=( const CTextureUpload& src );

    private:

    Ogre::TextureGpu& m_texture;
    Ogre::TextureGpuManager& m_manager;
    Ogre::StagingTexture* m_staging;
    Ogre::TextureBox m_box;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextGasVolume::GetMovableTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefGasVolume";
    return movableType;
}

/*-------------------------------------------------------------------------*/

COgreNextGasVolume::COgreNextGasVolume( Ogre::SceneManager& sceneManager, const CORE::CString& name )
    : Ogre::MovableObject( Ogre::Id::generateNewId< Ogre::MovableObject >(), &sceneManager._getEntityMemoryManager( Ogre::SCENE_DYNAMIC ), &sceneManager, RenderQueueGroup )
    , Ogre::Renderable()
    , m_prefix()
    , m_material()
    , m_noLights()
    , m_opacity( 1.0f )
    , m_temperatureColourGain( 1.0f )
    , m_created( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<UNIT_COUNT; ++i )
        m_textures[ i ] = GUCEF_NULL;
    for ( UInt32 i=0; i<3; ++i )
    {
        m_cells[ i ] = 0;
        m_boxMin[ i ] = 0.0f;
        m_boxSize[ i ] = 1.0f;
    }
    for ( UInt32 i=0; i<4; ++i )
    {
        m_params[ i ] = 0.0f;
        m_ranges[ i ] = 0.0f;
        m_tint[ i ] = 1.0f;
    }
    for ( UInt32 i=0; i<2; ++i )
        m_lightColour[ i ][ 0 ] = m_lightColour[ i ][ 1 ] = m_lightColour[ i ][ 2 ] = 0.0f;
    setName( name.STL_String() );
    setCastShadows( false );
    setQueryFlags( 0 );
}

/*-------------------------------------------------------------------------*/

COgreNextGasVolume::~COgreNextGasVolume()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::MakeBox( const SFX::CGasDefinition& definition )
{GUCEF_TRACE;

    Float32 lo[ 3 ];
    Float32 hi[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        lo[ i ] = definition.m_pivot[ i ] - 0.5f * definition.m_extents[ i ];
        hi[ i ] = lo[ i ] + definition.m_extents[ i ];
        m_boxMin[ i ] = lo[ i ];
        m_boxSize[ i ] = definition.m_extents[ i ];
    }

    // corner b has x = bit 0, y = bit 1, z = bit 2 of b
    Float32 corners[ 8 * 3 ];
    for ( UInt32 b=0; b<8; ++b )
    {
        corners[ b * 3 ] = ( b & 1 ) ? hi[ 0 ] : lo[ 0 ];
        corners[ b * 3 + 1 ] = ( b & 2 ) ? hi[ 1 ] : lo[ 1 ];
        corners[ b * 3 + 2 ] = ( b & 4 ) ? hi[ 2 ] : lo[ 2 ];
    }
    // counter-clockwise seen from outside: -x, +x, -y, +y, -z, +z
    static const UInt16 indices[ 36 ] = { 0, 4, 6, 0, 6, 2,  1, 3, 7, 1, 7, 5,  0, 1, 5, 0, 5, 4,
                                          2, 6, 7, 2, 7, 3,  0, 2, 3, 0, 3, 1,  4, 5, 7, 4, 7, 6 };

    Ogre::VaoManager* vaoManager = mManager->getDestinationRenderSystem()->getVaoManager();
    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
    Ogre::VertexBufferPackedVec vertexBuffers;
    vertexBuffers.push_back( vaoManager->createVertexBuffer( elements, 8, Ogre::BT_IMMUTABLE, corners, false ) );
    Ogre::IndexBufferPacked* indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, 36, Ogre::BT_IMMUTABLE, const_cast< UInt16* >( indices ), false );
    Ogre::VertexArrayObject* vao = vaoManager->createVertexArrayObject( vertexBuffers, indexBuffer, Ogre::OT_TRIANGLE_LIST );
    mVaoPerLod[ Ogre::VpNormal ].push_back( vao );
    mVaoPerLod[ Ogre::VpShadow ].push_back( vao );

    setLocalAabb( Ogre::Aabb::newFromExtents( Ogre::Vector3( lo[ 0 ], lo[ 1 ], lo[ 2 ] ), Ogre::Vector3( hi[ 0 ], hi[ 1 ], hi[ 2 ] ) ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::DestroyTexture( EGasUnit unit )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_textures[ unit ] )
        return;
    if ( m_material )
        m_material->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( (unsigned short) unit )->setBlank();
    m_textures[ unit ]->getTextureManager()->destroyTexture( m_textures[ unit ] );
    m_textures[ unit ] = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::MakeTexture( EGasUnit unit, UInt32 w, UInt32 h, UInt32 d, Ogre::PixelFormatGpu format )
{GUCEF_TRACE;

    Ogre::TextureGpu* texture = m_textures[ unit ];
    if ( GUCEF_NULL != texture && texture->getWidth() == w && texture->getHeight() == h && texture->getDepth() == d )
        return;
    DestroyTexture( unit );

    Ogre::TextureGpuManager* manager = mManager->getDestinationRenderSystem()->getTextureGpuManager();
    texture = manager->createTexture( ( m_prefix + SamplerNames[ unit ] ).STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture,
                                      UNIT_RAMP == unit ? Ogre::TextureTypes::Type2D : Ogre::TextureTypes::Type3D );
    texture->setResolution( w, h, d );
    texture->setPixelFormat( format );
    texture->setNumMipmaps( 1u );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
    m_textures[ unit ] = texture;
    m_material->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( (unsigned short) unit )->setTexture( texture );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::UploadBytes( EGasUnit unit, const UInt8* cells, UInt32 cellSize )
{GUCEF_TRACE;

    Ogre::TextureGpu& texture = *m_textures[ unit ];
    const size_t rowSize = (size_t) texture.getWidth() * cellSize;
    CTextureUpload upload( texture );
    for ( UInt32 z=0; z<texture.getDepth(); ++z )
        for ( UInt32 y=0; y<texture.getHeight(); ++y )
        {
            UInt8* row = upload.GetRow( y, z );
            if ( GUCEF_NULL != row )
                memcpy( row, cells, rowSize );
            cells += rowSize;
        }
    return upload.Upload();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::UploadFloats( EGasUnit unit, const GUCEF::vector< Float32 >& cells )
{GUCEF_TRACE;

    const Float32 Largest = 65504.0f;   /* of a 16 bit float */
    Ogre::TextureGpu& texture = *m_textures[ unit ];
    const UInt32 width = texture.getWidth();
    CTextureUpload upload( texture );
    size_t cell = 0;
    for ( UInt32 z=0; z<texture.getDepth(); ++z )
        for ( UInt32 y=0; y<texture.getHeight(); ++y, cell+=width )
        {
            UInt16* row = reinterpret_cast< UInt16* >( upload.GetRow( y, z ) );
            for ( UInt32 x=0; GUCEF_NULL != row && x<width; ++x )
                row[ x ] = Ogre::Bitwise::floatToHalf( cells[ cell + x ] < Largest ? cells[ cell + x ] : Largest );
        }
    return upload.Upload();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::ClearLight( UInt32 light )
{GUCEF_TRACE;

    const EGasUnit unit = 0 == light ? UNIT_LIGHT0 : UNIT_LIGHT1;
    const Ogre::TextureGpu* texture = m_textures[ unit ];
    if ( GUCEF_NULL != texture && 1 == texture->getWidth() && 1 == texture->getHeight() && 1 == texture->getDepth() )
        return true;
    const UInt8 white = 255;
    MakeTexture( unit, 1, 1, 1, Ogre::PFG_R8_UNORM );
    return UploadBytes( unit, &white, 1 );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::MakeMaterial( const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    // five textures: more than the standard layout has
    if ( !COgreNextLowLevelProgram::Make( VertexProgramName, Ogre::GPT_VERTEX_PROGRAM, "GucefGasRaymarch", "GucefGas", Ogre::PrefabRootLayout::High, problem ) ||
         !COgreNextLowLevelProgram::Make( FragmentProgramName, Ogre::GPT_FRAGMENT_PROGRAM, "GucefGasRaymarch", "GucefGas", Ogre::PrefabRootLayout::High, problem, CORE::CString::Empty,
                                          VertexProgramName ) )
        return false;

    m_material = Ogre::MaterialManager::getSingleton().create( ( m_prefix + "Material" ).STL_String(), resourceGroup.STL_String() ).staticCast< Ogre::Material >();
    m_material->removeAllTechniques();
    Ogre::Pass* pass = m_material->createTechnique()->createPass();

    // the fragment is where the ray leaves the box; the colour holds the opacity already
    Ogre::HlmsMacroblock macroblock;
    macroblock.mDepthWrite = false;
    macroblock.mCullMode = Ogre::CULL_ANTICLOCKWISE;
    pass->setMacroblock( macroblock );
    Ogre::HlmsBlendblock blendblock;
    blendblock.mSourceBlendFactor = Ogre::SBF_ONE;
    blendblock.mDestBlendFactor = Ogre::SBF_ONE_MINUS_SOURCE_ALPHA;
    pass->setBlendblock( blendblock );

    Ogre::HlmsSamplerblock samplerblock;
    samplerblock.setFiltering( Ogre::TFO_BILINEAR );
    samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
    for ( UInt32 i=0; i<UNIT_COUNT; ++i )
        pass->createTextureUnitState()->setSamplerblock( samplerblock );

    pass->setVertexProgram( VertexProgramName );
    pass->setFragmentProgram( FragmentProgramName );
    Ogre::GpuProgramParametersSharedPtr vertexParameters = pass->getVertexProgramParameters();
    vertexParameters->setIgnoreMissingParams( true );
    vertexParameters->setNamedAutoConstant( "worldViewProj", Ogre::GpuProgramParameters::ACT_WORLDVIEWPROJ_MATRIX );
    Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
    parameters->setIgnoreMissingParams( true );
    parameters->setNamedAutoConstant( "cameraObject", Ogre::GpuProgramParameters::ACT_CAMERA_POSITION_OBJECT_SPACE );
    // OpenGL sets the units of the samplers as constants, the other languages bind them in the source
    for ( int i=0; i<(int) UNIT_COUNT; ++i )
        parameters->setNamedConstant( SamplerNames[ i ], i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::ApplyConstants( void )
{GUCEF_TRACE;

    Ogre::GpuProgramParameters& parameters = *m_material->getTechnique( 0 )->getPass( 0 )->getFragmentProgramParameters();
    SetConstant( parameters, "boxMin", m_boxMin[ 0 ], m_boxMin[ 1 ], m_boxMin[ 2 ], 0.0f );
    SetConstant( parameters, "boxSize", m_boxSize[ 0 ], m_boxSize[ 1 ], m_boxSize[ 2 ], 0.0f );
    SetConstant( parameters, "gasParams", m_params[ 0 ], m_params[ 1 ], m_params[ 2 ], m_params[ 3 ] );
    SetConstant( parameters, "gasRanges", m_ranges[ 0 ], m_ranges[ 1 ], m_ranges[ 2 ], m_ranges[ 3 ] );
    SetConstant( parameters, "gasColour", m_tint[ 0 ], m_tint[ 1 ], m_tint[ 2 ], m_tint[ 3 ] * m_opacity );
    SetConstant( parameters, "gasLight0Colour", m_lightColour[ 0 ][ 0 ], m_lightColour[ 0 ][ 1 ], m_lightColour[ 0 ][ 2 ], m_temperatureColourGain );
    SetConstant( parameters, "gasLight1Colour", m_lightColour[ 1 ][ 0 ], m_lightColour[ 1 ][ 1 ], m_lightColour[ 1 ][ 2 ], 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::ApplyDefinition( const SFX::CGasDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "COgreNextGasVolume::ApplyDefinition: the volume is not created";
        return false;
    }

    const Float32 cell = definition.m_extents[ 0 ] / (Float32) ( m_cells[ 0 ] > 0 ? m_cells[ 0 ] : 1 );
    m_params[ 0 ] = definition.m_densityGain;
    m_params[ 1 ] = definition.m_temperatureOpacityGain;
    m_params[ 2 ] = definition.m_densityAlbedo;
    m_params[ 3 ] = definition.m_stepSizeMult * cell;
    m_ranges[ 0 ] = definition.m_densityRange[ 0 ];
    m_ranges[ 1 ] = definition.m_densityRange[ 1 ];
    m_ranges[ 2 ] = definition.m_temperatureRange[ 0 ];
    m_ranges[ 3 ] = definition.m_temperatureRange[ 1 ];
    for ( UInt32 i=0; i<4; ++i )
        m_tint[ i ] = definition.m_colourTint[ i ];
    m_temperatureColourGain = definition.m_temperatureColourGain;

    UInt8 texels[ RampWidth * 4 ];
    for ( UInt32 i=0; i<RampWidth; ++i )
    {
        Float32 rgb[ 3 ];
        definition.GetRampColour( (Float32) i / (Float32) ( RampWidth - 1 ), rgb );
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 v = rgb[ c ] < 0.0f ? 0.0f : ( rgb[ c ] > 1.0f ? 1.0f : rgb[ c ] );
            texels[ i * 4 + c ] = (UInt8) ( v * 255.0f + 0.5f );
        }
        texels[ i * 4 + 3 ] = 255;
    }
    try
    {
        MakeTexture( UNIT_RAMP, RampWidth, 1, 1, Ogre::PFG_RGBA8_UNORM );
        if ( !UploadBytes( UNIT_RAMP, texels, 4 ) )
        {
            problem = "COgreNextGasVolume: the memory for the ramp cannot be mapped";
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "COgreNextGasVolume: the ramp cannot be made: " + CORE::CString( e.getDescription() );
        return false;
    }
    ApplyConstants();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::Create( const CORE::CString& resourceGroup, const SFX::CGasDefinition& definition, UInt32 nx, UInt32 ny, UInt32 nz, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( 0 == nx || 0 == ny || 0 == nz )
    {
        problem = "COgreNextGasVolume::Create: the grid has no cells";
        return false;
    }

    try
    {
        static UInt32 counter = 0;
        m_prefix = "GucefGasNext/" + CORE::UInt32ToString( ++counter ) + "/";
        m_cells[ 0 ] = nx;
        m_cells[ 1 ] = ny;
        m_cells[ 2 ] = nz;
        if ( MakeMaterial( resourceGroup, problem ) )
        {
            MakeBox( definition );
            MakeTexture( UNIT_DENSITY, nx, ny, nz, Ogre::PFG_R16_FLOAT );
            MakeTexture( UNIT_TEMPERATURE, nx, ny, nz, Ogre::PFG_R16_FLOAT );
            m_created = true;

            // the fields start empty
            const GUCEF::vector< Float32 > zero( (size_t) nx * ny * nz, 0.0f );
            if ( !UploadFloats( UNIT_DENSITY, zero ) || !UploadFloats( UNIT_TEMPERATURE, zero ) || !ClearLight( 0 ) || !ClearLight( 1 ) )
                problem = "the memory for the textures cannot be mapped";
            else
            if ( ApplyDefinition( definition, problem ) )
            {
                m_material->load();
                setMaterial( m_material );
                mRenderables.push_back( this );
                return true;
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    problem = "COgreNextGasVolume::Create: " + problem;
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::Destroy( void )
{GUCEF_TRACE;

    m_created = false;
    mRenderables.clear();
    if ( GUCEF_NULL != mHlmsDatablock )
        _setNullDatablock();

    for ( UInt32 i=0; i<UNIT_COUNT; ++i )
        DestroyTexture( (EGasUnit) i );
    if ( m_material )
    {
        Ogre::MaterialManager::getSingleton().remove( m_material->getHandle() );
        m_material.reset();
    }

    if ( !mVaoPerLod[ Ogre::VpNormal ].empty() )
    {
        Ogre::VaoManager* vaoManager = mManager->getDestinationRenderSystem()->getVaoManager();
        Ogre::VertexArrayObject* vao = mVaoPerLod[ Ogre::VpNormal ][ 0 ];
        Ogre::VertexBufferPacked* vertexBuffer = vao->getVertexBuffers()[ 0 ];
        Ogre::IndexBufferPacked* indexBuffer = vao->getIndexBuffer();
        vaoManager->destroyVertexArrayObject( vao );
        vaoManager->destroyVertexBuffer( vertexBuffer );
        vaoManager->destroyIndexBuffer( indexBuffer );
        mVaoPerLod[ Ogre::VpNormal ].clear();
        mVaoPerLod[ Ogre::VpShadow ].clear();
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::UploadGrid( const CGasGrid& grid, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "COgreNextGasVolume::UploadGrid: the volume is not created";
        return false;
    }
    if ( grid.nx != m_cells[ 0 ] || grid.ny != m_cells[ 1 ] || grid.nz != m_cells[ 2 ] )
    {
        problem = "COgreNextGasVolume::UploadGrid: the grid is not of the size of the volume";
        return false;
    }
    try
    {
        if ( UploadFloats( UNIT_DENSITY, grid.density ) && UploadFloats( UNIT_TEMPERATURE, grid.temperature ) )
            return true;
        problem = "COgreNextGasVolume::UploadGrid: the memory for the textures cannot be mapped";
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "COgreNextGasVolume::UploadGrid: " + CORE::CString( e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGasVolume::UploadLighting( UInt32 light, const GUCEF::vector< UInt8 >& transmittance, UInt32 w, UInt32 h, UInt32 d, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created || light > 1 )
    {
        problem = "COgreNextGasVolume::UploadLighting: the volume is not created or the light is not 0 or 1";
        return false;
    }
    try
    {
        const bool empty = 0 == w || 0 == h || 0 == d || transmittance.size() < (size_t) w * h * d;
        const EGasUnit unit = 0 == light ? UNIT_LIGHT0 : UNIT_LIGHT1;
        if ( !empty )
            MakeTexture( unit, w, h, d, Ogre::PFG_R8_UNORM );
        if ( empty ? ClearLight( light ) : UploadBytes( unit, &transmittance[ 0 ], 1 ) )
            return true;
        problem = "COgreNextGasVolume::UploadLighting: the memory for the texture cannot be mapped";
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "COgreNextGasVolume::UploadLighting: " + CORE::CString( e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::SetLightColour( UInt32 light, Float32 r, Float32 g, Float32 b )
{GUCEF_TRACE;

    if ( light > 1 )
        return;
    m_lightColour[ light ][ 0 ] = r;
    m_lightColour[ light ][ 1 ] = g;
    m_lightColour[ light ][ 2 ] = b;
    if ( m_created )
        ApplyConstants();
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::SetOpacity( Float32 opacity )
{GUCEF_TRACE;

    m_opacity = opacity < 0.0f ? 0.0f : ( opacity > 1.0f ? 1.0f : opacity );
    if ( m_created )
        ApplyConstants();
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextGasVolume::GetOpacity( void ) const
{GUCEF_TRACE;

    return m_opacity;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextGasVolume::getMovableType( void ) const
{GUCEF_TRACE;

    return GetMovableTypeName();
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::getRenderOperation( Ogre::v1::RenderOperation& /*op*/, bool /*casterPass*/ )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGasVolume: The render queue group of the volume \"" << getName() << "\" is one of v1 objects" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGasVolume::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = _getParentNodeFullTransform();
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
COgreNextGasVolume::getLights( void ) const
{GUCEF_TRACE;

    return m_noLights;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
