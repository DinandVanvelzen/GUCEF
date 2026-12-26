/*
 *  pluginglueOGRE: draws the gas of a gas layer as a ray marched volume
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

#include "OgreCamera.h"
#include "OgreException.h"
#include "OgreHardwareBufferManager.h"
#include "OgreHardwareIndexBuffer.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreMaterialManager.h"
#include "OgreNode.h"
#include "OgrePass.h"
#include "OgrePixelFormat.h"
#include "OgreRenderQueue.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreTextureUnitState.h"
#include "OgreVertexIndexData.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CGasVolumeRenderable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The material in "GucefGas.material" that every volume clones */
const char* const GasMaterialName = "GucefGas/Volume";

/** The texture units of the pass, in the order of the samplers of GucefGasRaymarch_ps.glsl */
enum EGasUnit
{
    UNIT_DENSITY = 0,
    UNIT_TEMPERATURE,
    UNIT_RAMP,
    UNIT_LIGHT0,
    UNIT_LIGHT1,
    UNIT_COUNT
};

const char* const SamplerNames[ UNIT_COUNT ] = { "gasDensity", "gasTemperature", "gasRamp", "gasLight0", "gasLight1" };

const UInt32 RampWidth = 256;

void
RemoveTexture( Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    if ( texture )
    {
        Ogre::TextureManager::getSingleton().remove( texture );
        texture.reset();
    }
}

void
SetConstant( Ogre::GpuProgramParameters& parameters, const char* name, Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    parameters.setNamedConstant( name, Ogre::Vector4( x, y, z, w ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CGasVolumeRenderable::GetMovableTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefGasVolume";
    return movableType;
}

/*-------------------------------------------------------------------------*/

CGasVolumeRenderable::CGasVolumeRenderable( const CORE::CString& name )
    : Ogre::MovableObject( name.STL_String() )
    , Ogre::Renderable()
    , m_resourceGroup()
    , m_prefix()
    , m_material()
    , m_density()
    , m_temperature()
    , m_ramp()
    , m_white()
    , m_vertexData( GUCEF_NULL )
    , m_indexData( GUCEF_NULL )
    , m_bounds()
    , m_radius( 0 )
    , m_noLights()
    , m_opacity( 1.0f )
    , m_temperatureColourGain( 1.0f )
    , m_created( false )
{GUCEF_TRACE;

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
    setCastShadows( false );
    setQueryFlags( 0 );
}

/*-------------------------------------------------------------------------*/

CGasVolumeRenderable::~CGasVolumeRenderable()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CGasVolumeRenderable::MakeBox( const SFX::CGasDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::HardwareBufferManager* buffers = Ogre::HardwareBufferManager::getSingletonPtr();
    if ( GUCEF_NULL == buffers )
    {
        problem = "CGasVolumeRenderable: there is no hardware buffer manager (no render system)";
        return false;
    }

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
    Float32 corners[ 8 ][ 3 ];
    for ( UInt32 b=0; b<8; ++b )
    {
        corners[ b ][ 0 ] = ( b & 1 ) ? hi[ 0 ] : lo[ 0 ];
        corners[ b ][ 1 ] = ( b & 2 ) ? hi[ 1 ] : lo[ 1 ];
        corners[ b ][ 2 ] = ( b & 4 ) ? hi[ 2 ] : lo[ 2 ];
    }

    // the faces as four corners, with the outward axis and sign; the triangles are turned to be counter-clockwise seen from outside
    struct SFace { UInt32 corner[ 4 ]; UInt32 axis; Float32 sign; };
    const SFace faces[ 6 ] = { { { 0, 4, 6, 2 }, 0, -1.0f }, { { 1, 3, 7, 5 }, 0, 1.0f },
                               { { 0, 1, 5, 4 }, 1, -1.0f }, { { 2, 6, 7, 3 }, 1, 1.0f },
                               { { 0, 2, 3, 1 }, 2, -1.0f }, { { 4, 5, 7, 6 }, 2, 1.0f } };
    UInt16 indices[ 36 ];
    UInt32 count = 0;
    for ( UInt32 f=0; f<6; ++f )
    {
        const SFace& face = faces[ f ];
        const Float32* a = corners[ face.corner[ 0 ] ];
        const Float32* b = corners[ face.corner[ 1 ] ];
        const Float32* c = corners[ face.corner[ 2 ] ];
        const Float32 ab[ 3 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ], b[ 2 ] - a[ 2 ] };
        const Float32 ac[ 3 ] = { c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ], c[ 2 ] - a[ 2 ] };
        const Float32 normal[ 3 ] = { ab[ 1 ] * ac[ 2 ] - ab[ 2 ] * ac[ 1 ], ab[ 2 ] * ac[ 0 ] - ab[ 0 ] * ac[ 2 ], ab[ 0 ] * ac[ 1 ] - ab[ 1 ] * ac[ 0 ] };
        const bool flip = normal[ face.axis ] * face.sign < 0.0f;
        const UInt32 order[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        for ( UInt32 i=0; i<6; i+=3 )
        {
            if ( flip )
            {
                indices[ count++ ] = (UInt16) face.corner[ order[ i ] ];
                indices[ count++ ] = (UInt16) face.corner[ order[ i + 2 ] ];
                indices[ count++ ] = (UInt16) face.corner[ order[ i + 1 ] ];
            }
            else
            {
                indices[ count++ ] = (UInt16) face.corner[ order[ i ] ];
                indices[ count++ ] = (UInt16) face.corner[ order[ i + 1 ] ];
                indices[ count++ ] = (UInt16) face.corner[ order[ i + 2 ] ];
            }
        }
    }

    try
    {
        m_vertexData = OGRE_NEW Ogre::VertexData();
        m_vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
        Ogre::HardwareVertexBufferSharedPtr vertexBuffer = buffers->createVertexBuffer( Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT3 ), 8, Ogre::HBU_GPU_ONLY );
        vertexBuffer->writeData( 0, sizeof( corners ), corners, true );
        m_vertexData->vertexBufferBinding->setBinding( 0, vertexBuffer );
        m_vertexData->vertexStart = 0;
        m_vertexData->vertexCount = 8;

        m_indexData = OGRE_NEW Ogre::IndexData();
        m_indexData->indexBuffer = buffers->createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, 36, Ogre::HBU_GPU_ONLY );
        m_indexData->indexBuffer->writeData( 0, sizeof( indices ), indices, true );
        m_indexData->indexStart = 0;
        m_indexData->indexCount = 36;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CGasVolumeRenderable: the box cannot be made: " + CORE::CString( e.getDescription() );
        return false;
    }

    const Ogre::Vector3 minimum( lo[ 0 ], lo[ 1 ], lo[ 2 ] );
    const Ogre::Vector3 maximum( hi[ 0 ], hi[ 1 ], hi[ 2 ] );
    m_bounds.setExtents( minimum, maximum );
    const Ogre::Vector3 farthest( fabsf( lo[ 0 ] ) > fabsf( hi[ 0 ] ) ? fabsf( lo[ 0 ] ) : fabsf( hi[ 0 ] ),
                                  fabsf( lo[ 1 ] ) > fabsf( hi[ 1 ] ) ? fabsf( lo[ 1 ] ) : fabsf( hi[ 1 ] ),
                                  fabsf( lo[ 2 ] ) > fabsf( hi[ 2 ] ) ? fabsf( lo[ 2 ] ) : fabsf( hi[ 2 ] ) );
    m_radius = farthest.length();
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
CGasVolumeRenderable::MakeFieldTexture( const CORE::CString& name, UInt32 w, UInt32 h, UInt32 d, Ogre::PixelFormat format )
{GUCEF_TRACE;

    return Ogre::TextureManager::getSingleton().createManual( name.STL_String(), m_resourceGroup.STL_String(), Ogre::TEX_TYPE_3D,
                                                              w, h, d, 0, format );
}

/*-------------------------------------------------------------------------*/

bool
CGasVolumeRenderable::MakeRamp( const SFX::CGasDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        if ( !m_ramp )
            m_ramp = Ogre::TextureManager::getSingleton().createManual( ( m_prefix + "Ramp" ).STL_String(), m_resourceGroup.STL_String(),
                                                                        Ogre::TEX_TYPE_2D, RampWidth, 1, 0, Ogre::PF_BYTE_RGBA );
        UInt8 texels[ RampWidth * 4 ];
        for ( UInt32 i=0; i<RampWidth; ++i )
        {
            Float32 rgb[ 3 ];
            definition.GetRampColour( (Float32) i / (Float32) ( RampWidth - 1 ), rgb );
            for ( UInt32 c=0; c<3; ++c )
            {
                Float32 v = rgb[ c ] < 0.0f ? 0.0f : ( rgb[ c ] > 1.0f ? 1.0f : rgb[ c ] );
                texels[ i * 4 + c ] = (UInt8) ( v * 255.0f + 0.5f );
            }
            texels[ i * 4 + 3 ] = 255;
        }
        Ogre::PixelBox box( RampWidth, 1, 1, Ogre::PF_BYTE_RGBA, texels );
        m_ramp->getBuffer( 0, 0 )->blitFromMemory( box );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CGasVolumeRenderable: the ramp cannot be made: " + CORE::CString( e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGasVolumeRenderable::SetUnitTexture( UInt32 unitIndex, const Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    if ( !m_material || 0 == m_material->getNumTechniques() || 0 == m_material->getTechnique( 0 )->getNumPasses() )
        return;
    Ogre::TextureUnitState* unit = m_material->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( (unsigned short) unitIndex );
    if ( GUCEF_NULL != unit )
        unit->setTexture( texture );
}

/*-------------------------------------------------------------------------*/

void
CGasVolumeRenderable::ApplyConstants( void )
{GUCEF_TRACE;

    if ( !m_material || 0 == m_material->getNumTechniques() || 0 == m_material->getTechnique( 0 )->getNumPasses() )
        return;
    Ogre::Pass* pass = m_material->getTechnique( 0 )->getPass( 0 );
    if ( !pass->hasFragmentProgram() )
        return;
    Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
    parameters->setIgnoreMissingParams( true );
    SetConstant( *parameters, "boxMin", m_boxMin[ 0 ], m_boxMin[ 1 ], m_boxMin[ 2 ], 0.0f );
    SetConstant( *parameters, "boxSize", m_boxSize[ 0 ], m_boxSize[ 1 ], m_boxSize[ 2 ], 0.0f );
    SetConstant( *parameters, "gasParams", m_params[ 0 ], m_params[ 1 ], m_params[ 2 ], m_params[ 3 ] );
    SetConstant( *parameters, "gasRanges", m_ranges[ 0 ], m_ranges[ 1 ], m_ranges[ 2 ], m_ranges[ 3 ] );
    SetConstant( *parameters, "gasColour", m_tint[ 0 ], m_tint[ 1 ], m_tint[ 2 ], m_tint[ 3 ] * m_opacity );
    SetConstant( *parameters, "gasLight0Colour", m_lightColour[ 0 ][ 0 ], m_lightColour[ 0 ][ 1 ], m_lightColour[ 0 ][ 2 ], m_temperatureColourGain );
    SetConstant( *parameters, "gasLight1Colour", m_lightColour[ 1 ][ 0 ], m_lightColour[ 1 ][ 1 ], m_lightColour[ 1 ][ 2 ], 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CGasVolumeRenderable::ApplyDefinition( const SFX::CGasDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "CGasVolumeRenderable::ApplyDefinition: the volume is not created";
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
    if ( !MakeRamp( definition, problem ) )
        return false;
    ApplyConstants();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGasVolumeRenderable::Create( const CORE::CString& resourceGroup, const SFX::CGasDefinition& definition, UInt32 nx, UInt32 ny, UInt32 nz, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( 0 == nx || 0 == ny || 0 == nz )
    {
        problem = "CGasVolumeRenderable::Create: the grid has no cells";
        return false;
    }
    Ogre::MaterialPtr source = Ogre::MaterialManager::getSingleton().getByName( GasMaterialName, Ogre::RGN_INTERNAL );
    if ( !source )
        source = Ogre::MaterialManager::getSingleton().getByName( GasMaterialName );
    if ( !source )
    {
        problem = CORE::CString( "CGasVolumeRenderable::Create: the material " ) + GasMaterialName + " is not loaded (the data of pluginglueOGRE is not mounted)";
        return false;
    }
    try
    {
        m_resourceGroup = resourceGroup;
        static UInt32 counter = 0;
        m_prefix = "GucefGas/" + CORE::ToString( ++counter ) + "/";
        m_cells[ 0 ] = nx;
        m_cells[ 1 ] = ny;
        m_cells[ 2 ] = nz;
        if ( !MakeBox( definition, problem ) )
        {
            Destroy();
            return false;
        }

        m_density = MakeFieldTexture( m_prefix + "Density", nx, ny, nz, Ogre::PF_FLOAT32_R );
        m_temperature = MakeFieldTexture( m_prefix + "Temperature", nx, ny, nz, Ogre::PF_FLOAT32_R );
        m_white = MakeFieldTexture( m_prefix + "White", 1, 1, 1, Ogre::PF_L8 );
        UInt8 white = 255;
        Ogre::PixelBox whiteBox( 1, 1, 1, Ogre::PF_L8, &white );
        m_white->getBuffer( 0, 0 )->blitFromMemory( whiteBox );
        m_light[ 0 ] = m_white;
        m_light[ 1 ] = m_white;
        // the fields start empty
        GUCEF::vector< Float32 > zero( (size_t) nx * ny * nz, 0.0f );
        Ogre::PixelBox zeroBox( nx, ny, nz, Ogre::PF_FLOAT32_R, &zero[ 0 ] );
        m_density->getBuffer( 0, 0 )->blitFromMemory( zeroBox );
        m_temperature->getBuffer( 0, 0 )->blitFromMemory( zeroBox );

        m_material = source->clone( ( m_prefix + "Material" ).STL_String(), m_resourceGroup.STL_String() );
        m_created = true;
        if ( !ApplyDefinition( definition, problem ) )
        {
            Destroy();
            return false;
        }
        SetUnitTexture( UNIT_DENSITY, m_density );
        SetUnitTexture( UNIT_TEMPERATURE, m_temperature );
        SetUnitTexture( UNIT_RAMP, m_ramp );
        SetUnitTexture( UNIT_LIGHT0, m_white );
        SetUnitTexture( UNIT_LIGHT1, m_white );
        m_material->load();
        if ( 0 == m_material->getNumSupportedTechniques() )
        {
            problem = CORE::CString( "CGasVolumeRenderable::Create: the material " ) + GasMaterialName + " is not supported: " +
                      CORE::CString( m_material->getUnsupportedTechniquesExplanation() );
            Destroy();
            return false;
        }
        Ogre::Pass* pass = m_material->getTechnique( 0 )->getPass( 0 );
        if ( pass->hasFragmentProgram() )
        {
            Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
            parameters->setIgnoreMissingParams( true );
            // GLSL before 4.2 has no binding of a sampler in the source: the units are set as constants
            for ( UInt32 i=0; i<UNIT_COUNT; ++i )
                parameters->setNamedConstant( SamplerNames[ i ], (int) i );
        }
        ApplyConstants();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CGasVolumeRenderable::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGasVolumeRenderable::Destroy( void )
{GUCEF_TRACE;

    m_created = false;
    m_light[ 0 ].reset();
    m_light[ 1 ].reset();
    if ( GUCEF_NULL == Ogre::MaterialManager::getSingletonPtr() || GUCEF_NULL == Ogre::TextureManager::getSingletonPtr() )
    {
        // the resource managers are gone with their root: nothing of Ogre is left to give back
        m_material.reset();
        m_density.reset();
        m_temperature.reset();
        m_ramp.reset();
        m_white.reset();
        m_vertexData = GUCEF_NULL;
        m_indexData = GUCEF_NULL;
        return;
    }
    if ( m_material )
    {
        Ogre::MaterialManager::getSingleton().remove( m_material );
        m_material.reset();
    }
    RemoveTexture( m_density );
    RemoveTexture( m_temperature );
    RemoveTexture( m_ramp );
    RemoveTexture( m_white );
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( !m_prefix.IsNULLOrEmpty() )
        {
            Ogre::TexturePtr lightTexture = Ogre::TextureManager::getSingleton().getByName( ( m_prefix + "Light" + CORE::ToString( i ) ).STL_String(), m_resourceGroup.STL_String() );
            RemoveTexture( lightTexture );
        }
    }
    OGRE_DELETE m_vertexData;
    m_vertexData = GUCEF_NULL;
    OGRE_DELETE m_indexData;
    m_indexData = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGasVolumeRenderable::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------*/

bool
CGasVolumeRenderable::UploadGrid( const CGasGrid& grid, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "CGasVolumeRenderable::UploadGrid: the volume is not created";
        return false;
    }
    if ( grid.nx != m_cells[ 0 ] || grid.ny != m_cells[ 1 ] || grid.nz != m_cells[ 2 ] )
    {
        problem = "CGasVolumeRenderable::UploadGrid: the grid is not of the size of the volume";
        return false;
    }
    try
    {
        Ogre::PixelBox densityBox( grid.nx, grid.ny, grid.nz, Ogre::PF_FLOAT32_R, const_cast< Float32* >( &grid.density[ 0 ] ) );
        m_density->getBuffer( 0, 0 )->blitFromMemory( densityBox );
        Ogre::PixelBox temperatureBox( grid.nx, grid.ny, grid.nz, Ogre::PF_FLOAT32_R, const_cast< Float32* >( &grid.temperature[ 0 ] ) );
        m_temperature->getBuffer( 0, 0 )->blitFromMemory( temperatureBox );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CGasVolumeRenderable::UploadGrid: " + CORE::CString( e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGasVolumeRenderable::UploadLighting( UInt32 light, const GUCEF::vector< UInt8 >& transmittance, UInt32 w, UInt32 h, UInt32 d, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created || light > 1 )
    {
        problem = "CGasVolumeRenderable::UploadLighting: the volume is not created or the light is not 0 or 1";
        return false;
    }
    try
    {
        if ( 0 == w || 0 == h || 0 == d || transmittance.size() < (size_t) w * h * d )
        {
            m_light[ light ] = m_white;
            SetUnitTexture( UNIT_LIGHT0 + light, m_white );
            return true;
        }
        const CORE::CString name = m_prefix + "Light" + CORE::ToString( light );
        if ( m_light[ light ] == m_white || m_light[ light ]->getWidth() != w || m_light[ light ]->getHeight() != h || m_light[ light ]->getDepth() != d )
        {
            // the texture of the light is the one of the name, or the white one that takes its place
            Ogre::TexturePtr old = Ogre::TextureManager::getSingleton().getByName( name.STL_String(), m_resourceGroup.STL_String() );
            m_light[ light ] = m_white;
            SetUnitTexture( UNIT_LIGHT0 + light, m_white );
            RemoveTexture( old );
            m_light[ light ] = MakeFieldTexture( name, w, h, d, Ogre::PF_L8 );
            SetUnitTexture( UNIT_LIGHT0 + light, m_light[ light ] );
        }
        Ogre::PixelBox box( w, h, d, Ogre::PF_L8, const_cast< UInt8* >( &transmittance[ 0 ] ) );
        m_light[ light ]->getBuffer( 0, 0 )->blitFromMemory( box );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CGasVolumeRenderable::UploadLighting: " + CORE::CString( e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGasVolumeRenderable::SetLightColour( UInt32 light, Float32 r, Float32 g, Float32 b )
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
CGasVolumeRenderable::SetOpacity( Float32 opacity )
{GUCEF_TRACE;

    m_opacity = opacity < 0.0f ? 0.0f : ( opacity > 1.0f ? 1.0f : opacity );
    if ( m_created )
        ApplyConstants();
}

/*-------------------------------------------------------------------------*/

Float32
CGasVolumeRenderable::GetOpacity( void ) const
{GUCEF_TRACE;

    return m_opacity;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGasVolumeRenderable::getMovableType( void ) const
{GUCEF_TRACE;

    return GetMovableTypeName();
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
CGasVolumeRenderable::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CGasVolumeRenderable::getBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

void
CGasVolumeRenderable::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

    if ( !m_created || m_opacity <= 0.0f )
        return;
    queue->addRenderable( this, mRenderQueueID, mRenderQueuePriority );
}

/*-------------------------------------------------------------------------*/

void
CGasVolumeRenderable::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{GUCEF_TRACE;

    if ( m_created )
        visitor->visit( this, 0, false );
}

/*-------------------------------------------------------------------------*/

const Ogre::MaterialPtr&
CGasVolumeRenderable::getMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
CGasVolumeRenderable::getRenderOperation( Ogre::RenderOperation& op )
{GUCEF_TRACE;

    op.vertexData = m_vertexData;
    op.indexData = m_indexData;
    op.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
    op.useIndexes = true;
    op.srcRenderable = this;
}

/*-------------------------------------------------------------------------*/

void
CGasVolumeRenderable::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = Ogre::Matrix4( _getParentNodeFullTransform() );
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CGasVolumeRenderable::getSquaredViewDepth( const Ogre::Camera* cam ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == mParentNode || GUCEF_NULL == cam )
        return 0;
    return ( mParentNode->_getDerivedPosition() - cam->getDerivedPosition() ).squaredLength();
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
CGasVolumeRenderable::getLights( void ) const
{GUCEF_TRACE;

    return m_noLights;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
