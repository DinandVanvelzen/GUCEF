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

#include <math.h>

#include "OgreCamera.h"
#include "OgreGpuProgramParams.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgrePass.h"
#include "OgreTechnique.h"
#include "OgreTextureUnitState.h"
#include "OgreTextureGpu.h"
#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"
#include "Compositor/OgreCompositorNode.h"
#include "Compositor/OgreCompositorNodeDef.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#include "pluginglueOGRENEXT_COgreNextScreenSpace.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ShaderSource = "GucefPostProcess";
const char* const TextureNames[] = { "sceneTex", "depthTex" };
const char* const OcclusionRawTextureName = "LookOcclusionRaw";

// in the order of EPart
const char* const PartProperties[] = { "gucef_screen_depth", "gucef_screen_ao", "gucef_screen_history", "gucef_screen_colour", "gucef_screen_surface" };
const char* const PartTextures[] = { "gucefScreenDepth", "gucefScreenOcclusion", "gucefScreenHistory", "gucefScreenColour", "gucefScreenSurface" };

const char* const OutputProperty = "gucef_screen_output";

const UInt32 PassVectorCount = 6;

Ogre::Vector4
Row( const Ogre::Matrix4& matrix, UInt32 row )
{GUCEF_TRACE;

    return Ogre::Vector4( matrix[ row ][ 0 ], matrix[ row ][ 1 ], matrix[ row ][ 2 ], matrix[ row ][ 3 ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextScreenSpace::DepthTextureName = "LookDepth";
const char* const COgreNextScreenSpace::ViewDepthTextureName = "LookViewDepth";
const char* const COgreNextScreenSpace::OcclusionTextureName = "LookOcclusion";
const char* const COgreNextScreenSpace::HistoryTextureName = "LookHistory";
const char* const COgreNextScreenSpace::ColourTextureName = "LookOpaqueColour";
const char* const COgreNextScreenSpace::SurfaceTextureName = "LookOpaqueSurface";
const char* const COgreNextScreenSpace::TemporaryTextureName = "LookTemporary";

/*-------------------------------------------------------------------------*/

COgreNextScreenSpace::COgreNextScreenSpace( void )
    : COgreNextHlmsPassFeature( Order )
    , m_name()
    , m_settings()
    , m_size( 1.0f, 1.0f, 1.0f, 1.0f )
    , m_projection( 1.0f, 1.0f, 0.0f, 0.0f )
    , m_viewProjection( Ogre::Matrix4::IDENTITY )
    , m_previousViewProjection( Ogre::Matrix4::IDENTITY )
    , m_toPrevious( Ogre::Matrix4::IDENTITY )
    , m_hasPrevious( false )
    , m_hasHistory( false )
    , m_parts( 0 )
    , m_isDrawingSurfaces( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TextureCount; ++i )
        m_textures[ i ] = GUCEF_NULL;
    m_samplerblocks[ 0 ] = m_samplerblocks[ 1 ] = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreNextScreenSpace::~COgreNextScreenSpace()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextScreenSpace::GetMaterialName( UInt32 material ) const
{GUCEF_TRACE;

    return m_name + "/Pass" + CORE::ToString( material );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextScreenSpace::Create( const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    Release();
    m_name = name;
    // the passes of GucefPostProcess.any in the order of EMaterial
    for ( UInt32 i=0; i<MATERIAL_COUNT; ++i )
    {
        m_materials[ i ] = COgreNextQuadPass::MakeMaterial( GetMaterialName( i ), ShaderSource, TextureNames, 2, "GUCEF_POST_PASS=" + CORE::ToString( i + 1 ), "GucefBloom", problem );
        if ( !m_materials[ i ] )
        {
            Release();
            return false;
        }
    }
    Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::HlmsSamplerblock samplerblock;
        samplerblock.setFiltering( 0 == i ? Ogre::TFO_NONE : Ogre::TFO_BILINEAR );
        samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
        m_samplerblocks[ i ] = hlmsManager->getSamplerblock( samplerblock );
    }
    // the depth is that of a texel: a mean over the border of two surfaces is on neither
    m_materials[ MATERIAL_VIEWDEPTH ]->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( 0 )->setSamplerblock( *m_samplerblocks[ 0 ] );
    for ( UInt32 i=MATERIAL_OCCLUSION; i<MATERIAL_COUNT; ++i )
        m_materials[ i ]->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( 1 )->setSamplerblock( *m_samplerblocks[ 0 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::Release( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MATERIAL_COUNT; ++i )
    {
        m_materials[ i ].reset();
        if ( !m_name.IsNULLOrEmpty() )
            COgreNextQuadPass::RemoveMaterial( GetMaterialName( i ) );
    }
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( GUCEF_NULL != m_samplerblocks[ i ] )
            Ogre::Root::getSingleton().getHlmsManager()->destroySamplerblock( m_samplerblocks[ i ] );
        m_samplerblocks[ i ] = GUCEF_NULL;
    }
    SetTextures( GUCEF_NULL );
    ForgetHistory();
    m_parts = 0;
    m_isDrawingSurfaces = false;
    m_name.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextScreenSpace::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::AddTextures( Ogre::CompositorNodeDef& node, const MATERIAL::CScreenSpaceSettings& settings, bool withColour, bool withSurface ) const
{GUCEF_TRACE;

    COgreNextQuadPass::AddTexture( node, DepthTextureName, Ogre::PFG_D32_FLOAT );
    COgreNextQuadPass::AddTexture( node, ViewDepthTextureName, Ogre::PFG_R32_FLOAT );
    COgreNextQuadPass::AddTexture( node, TemporaryTextureName, Ogre::PFG_RGBA16_FLOAT );
    if ( settings.IsAmbientOcclusionOn() )
    {
        COgreNextQuadPass::AddTexture( node, OcclusionRawTextureName, Ogre::PFG_RG32_FLOAT );
        COgreNextQuadPass::AddTexture( node, OcclusionTextureName, Ogre::PFG_RG32_FLOAT );
    }
    if ( settings.IsReflectionOn() )
        COgreNextQuadPass::AddTexture( node, HistoryTextureName, Ogre::PFG_RGBA16_FLOAT, 0, 0, true );
    if ( withColour )
        COgreNextQuadPass::AddTexture( node, ColourTextureName, Ogre::PFG_RGBA16_FLOAT );
    if ( withSurface )
    {
        COgreNextQuadPass::AddTexture( node, SurfaceTextureName, Ogre::PFG_RGBA32_FLOAT );
        node.getRenderTargetViewDefNonConstNoThrow( SurfaceTextureName )->depthAttachment.textureName = DepthTextureName;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::AddDepthPasses( Ogre::CompositorNodeDef& node, const MATERIAL::CScreenSpaceSettings& settings ) const
{GUCEF_TRACE;

    COgreNextQuadPass::Add( node, ViewDepthTextureName, GetMaterialName( MATERIAL_VIEWDEPTH ), DepthTextureName, DepthTextureName );
    if ( settings.IsAmbientOcclusionOn() )
    {
        COgreNextQuadPass::Add( node, OcclusionRawTextureName, GetMaterialName( MATERIAL_OCCLUSION ), ViewDepthTextureName, ViewDepthTextureName );
        COgreNextQuadPass::Add( node, OcclusionTextureName, GetMaterialName( MATERIAL_OCCLUSIONBLUR ), OcclusionRawTextureName, ViewDepthTextureName );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::AddCopy( Ogre::CompositorNodeDef& node, const char* target, const char* source ) const
{GUCEF_TRACE;

    COgreNextQuadPass::Add( node, target, GetMaterialName( MATERIAL_COPY ), source, source );
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::AddLensPasses( Ogre::CompositorNodeDef& node, const MATERIAL::CScreenSpaceSettings& settings, const char* scene ) const
{GUCEF_TRACE;

    const char* source = scene;
    const char* target = TemporaryTextureName;
    const bool isOn[ 2 ] = { settings.IsDepthOfFieldOn(), settings.IsMotionBlurOn() };
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( !isOn[ i ] )
            continue;
        COgreNextQuadPass::Add( node, target, GetMaterialName( MATERIAL_DEPTHOFFIELD + i ), source, ViewDepthTextureName );
        const char* const written = target;
        target = source;
        source = written;
    }
    if ( source != scene )
        AddCopy( node, scene, source );
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::SetTextures( Ogre::CompositorNode* node )
{GUCEF_TRACE;

    const char* const names[ TextureCount ] = { ViewDepthTextureName, OcclusionTextureName, HistoryTextureName, ColourTextureName, SurfaceTextureName };
    for ( UInt32 i=0; i<TextureCount; ++i )
        m_textures[ i ] = COgreNextQuadPass::FindTexture( node, names[ i ] );
}

/*-------------------------------------------------------------------------*/

Ogre::Vector4
COgreNextScreenSpace::GetDepthParams( const Ogre::Camera& camera )
{GUCEF_TRACE;

    const Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    const Ogre::Matrix4 projection = camera.getProjectionMatrixWithRSDepth();
    Ogre::Vector4 params( projection[ 2 ][ 2 ], projection[ 2 ][ 3 ], renderSystem->isReverseDepth() ? 0.0f : 1.0f, 0.0f );
    if ( renderSystem->getRSDepthRange() > 1.5f )
    {
        // a clip space from -1 to 1: the depth buffer has it from 0 to 1
        params.x = 0.5f * params.x - 0.5f;
        params.y *= 0.5f;
    }
    return params;
}

/*-------------------------------------------------------------------------*/

Ogre::Vector4
COgreNextScreenSpace::GetProjectionParams( const Ogre::Camera& camera )
{GUCEF_TRACE;

    const Ogre::Matrix4& projection = camera.getProjectionMatrix();
    return Ogre::Vector4( projection[ 0 ][ 0 ], projection[ 1 ][ 1 ], projection[ 0 ][ 2 ], projection[ 1 ][ 2 ] );
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::SetConstant( UInt32 material, const char* name, const Ogre::Vector4& value ) const
{GUCEF_TRACE;

    COgreNextQuadPass::GetParameters( m_materials[ material ] )->setNamedConstant( name, value );
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::Update( const Ogre::Camera& camera, const MATERIAL::CScreenSpaceSettings& settings, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( !IsCreated() || 0 == width || 0 == height )
        return;
    m_settings = settings;
    const Ogre::Vector4 size( (Ogre::Real) width, (Ogre::Real) height, 1.0f / (Ogre::Real) width, 1.0f / (Ogre::Real) height );
    if ( size.x != m_size.x || size.y != m_size.y )
    {
        // the textures are other ones
        ForgetHistory();
        m_size = size;
    }
    m_projection = GetProjectionParams( camera );
    m_viewProjection = camera.getProjectionMatrix() * camera.getViewMatrix( true );
    if ( !m_hasPrevious )
        m_previousViewProjection = m_viewProjection;
    m_toPrevious = m_previousViewProjection * camera.getViewMatrix( true ).inverseAffine();

    for ( UInt32 i=0; i<MATERIAL_COUNT; ++i )
    {
        SetConstant( i, "texSize", m_size );
        SetConstant( i, "projXY", m_projection );
    }
    SetConstant( MATERIAL_VIEWDEPTH, "depthParams", GetDepthParams( camera ) );
    if ( settings.IsAmbientOcclusionOn() )
    {
        SetConstant( MATERIAL_OCCLUSION, "effect0", Ogre::Vector4( settings.m_aoRadius, settings.m_aoFalloffRange, (Ogre::Real) settings.m_aoSliceCount, (Ogre::Real) settings.m_aoStepCount ) );
        SetConstant( MATERIAL_OCCLUSION, "effect1", Ogre::Vector4( settings.m_aoFinalPower, 0.0f, 0.0f, 0.0f ) );
        SetConstant( MATERIAL_OCCLUSIONBLUR, "effect0", Ogre::Vector4( 0.5f * settings.m_aoRadius, 0.0f, 0.0f, 0.0f ) );
    }
    if ( settings.IsDepthOfFieldOn() )
    {
        Float32 sensorWidth = settings.m_dofSensorWidth;
        if ( sensorWidth <= 0.0f )
            sensorWidth = (Float32) MATERIAL::CScreenSpaceSettings::SensorWidthForFov( settings.m_dofFocalLength, 2.0 * atan( 1.0 / (Float64) m_projection.x ) );
        SetConstant( MATERIAL_DEPTHOFFIELD, "effect0", Ogre::Vector4( settings.m_dofFocalLength, settings.m_dofFStop, settings.m_dofFocusDistance * 1000.0f, m_size.x / sensorWidth ) );
        SetConstant( MATERIAL_DEPTHOFFIELD, "effect1", Ogre::Vector4( settings.m_dofMaxBlurRadius, (Ogre::Real) settings.m_dofTapCount, 0.0f, 0.0f ) );
    }
    if ( settings.IsMotionBlurOn() )
    {
        SetConstant( MATERIAL_MOTIONBLUR, "effect0", Ogre::Vector4( settings.m_motionBlurShutter, (Ogre::Real) settings.m_motionBlurSampleCount, settings.m_motionBlurMaxPixels, 0.0f ) );
        Ogre::Vector4 rows[ 4 ];
        for ( UInt32 i=0; i<4; ++i )
            rows[ i ] = Row( m_toPrevious, i );
        COgreNextQuadPass::GetParameters( m_materials[ MATERIAL_MOTIONBLUR ] )->setNamedConstant( "reproject", rows[ 0 ].ptr(), 4, 4 );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::NoteDrawn( bool hasHistory )
{GUCEF_TRACE;

    m_previousViewProjection = m_viewProjection;
    m_hasPrevious = true;
    m_hasHistory = hasHistory;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::ForgetHistory( void )
{GUCEF_TRACE;

    m_hasPrevious = false;
    m_hasHistory = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::SetPart( UInt32 parts )
{GUCEF_TRACE;

    m_parts = 0;
    for ( UInt32 i=0; i<TextureCount; ++i )
        if ( GUCEF_NULL != m_textures[ i ] )
            m_parts |= parts & ( 1u << i );
    if ( 0 == ( m_parts & PART_DEPTH ) )
        m_parts &= ~(UInt32) PART_REFLECTION;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::SetIsDrawingSurfaces( bool isDrawing )
{GUCEF_TRACE;

    m_isDrawingSurfaces = isDrawing;
}

/*-------------------------------------------------------------------------*/

Ogre::ColourValue
COgreNextScreenSpace::GetEmptySurface( void )
{GUCEF_TRACE;

    return Ogre::ColourValue( 0.0f, 65280.0f, 0.0f, 0.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( !casterPass && m_isDrawingSurfaces )
    {
        hlms._setProperty( PassFeaturesProperty, 1 );
        hlms._setProperty( OutputProperty, 1 );
    }
    if ( casterPass || 0 == m_parts )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( "gucef_screen", 1 );
    for ( UInt32 i=0; i<TextureCount; ++i )
        if ( 0 != ( m_parts & ( 1u << i ) ) )
            hlms._setProperty( PartProperties[ i ], 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextScreenSpace::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<TextureCount; ++i )
        count += 0 != Ogre::Hlms::getProperty( properties, PartProperties[ i ] ) ? 1 : 0;
    return count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool, Int32 firstSlot )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TextureCount; ++i )
        if ( 0 != Ogre::Hlms::getProperty( properties, PartProperties[ i ] ) )
            hlms._setTextureReg( Ogre::PixelShader, PartTextures[ i ], firstSlot++ );
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TextureCount; ++i )
        if ( 0 != ( m_parts & ( 1u << i ) ) )
            *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot++, m_textures[ i ], m_samplerblocks[ 0 == i || 4 == i ? 0 : 1 ] );      // a texel of the depth or of the materials is no mean
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextScreenSpace::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass || 0 == m_parts ? 0 : PassVectorCount * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenSpace::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data )
{GUCEF_TRACE;

    const Ogre::Vector4 values[ PassVectorCount ] =
    {
        Ogre::Vector4( m_size.z, m_size.w, m_settings.m_aoIntensity, m_hasHistory ? m_settings.m_ssrIntensity : 0.0f ),
        m_projection,
        Ogre::Vector4( m_settings.m_ssrMaxDistance, m_settings.m_ssrThickness, (Ogre::Real) m_settings.m_ssrStepCount, 0.0f ),
        Row( m_toPrevious, 0 ),
        Row( m_toPrevious, 1 ),
        Row( m_toPrevious, 3 )
    };
    for ( UInt32 i=0; i<PassVectorCount; ++i )
        for ( UInt32 c=0; c<4; ++c )
            data[ i * 4 + c ] = values[ i ][ c ];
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
