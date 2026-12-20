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

#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreImage2.h"
#include "OgreItem.h"
#include "OgreEntity.h"
#include "OgreLight.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRenderOperation.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubEntity.h"
#include "OgreSubItem.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"
#include "OgreVertexIndexData.h"
#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"
#include "Vao/OgreVertexArrayObject.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextInstanceBuilder.h"
#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#include "pluginglueOGRENEXT_COgreNextLightProfiles.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H ? */

#include "pluginglueOGRENEXT_COgreNextBakedLighting.h"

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

typedef MATERIAL::CBakedLightingDefinition TDefinition;

const UInt32 PassVectorCount = 6;
const UInt32 MaxDirectionalLights = 8;

const char* const LightProperty = "gucef_baked_light";
const char* const TextureNames[ 5 ] = { "gucefBakedLight", "gucefBakedDirection", "gucefBakedShadow", "gucefBakedSkyOcclusion", "gucefBakedAmbientOcclusion" };
const char* const ArrayProperties[ 5 ] = { "gucef_baked_light_map", "gucef_baked_direction_map", "gucef_baked_shadow_map", "gucef_baked_sky_occlusion_map", "gucef_baked_ambient_occlusion_map" };

/*-------------------------------------------------------------------------*/

/** Whether the vertices of a renderable have the texture coordinate set 'set' */
bool
HasUvSet( Ogre::Renderable& renderable, UInt32 set )
{GUCEF_TRACE;

    const Ogre::VertexArrayObjectArray& vaos = renderable.getVaos( Ogre::VpNormal );
    if ( !vaos.empty() )
    {
        size_t index = 0, offset = 0;
        return GUCEF_NULL != vaos[ 0 ]->findBySemantic( Ogre::VES_TEXTURE_COORDINATES, index, offset, set );
    }
    Ogre::v1::RenderOperation operation;
    renderable.getRenderOperation( operation, false );
    return GUCEF_NULL != operation.vertexData && GUCEF_NULL != operation.vertexData->vertexDeclaration->findElementBySemantic( Ogre::VES_TEXTURE_COORDINATES, (unsigned short) set );
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
FindNode( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    const Ogre::SceneManager::SceneNodeList nodes = sceneManager.findSceneNodes( name.STL_String() );
    return nodes.empty() ? GUCEF_NULL : nodes.front();
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
FindLight( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::SceneNode* node = FindNode( sceneManager, name );
    for ( size_t i=0; GUCEF_NULL != node && i<node->numAttachedObjects(); ++i )
    {
        Ogre::Light* light = dynamic_cast< Ogre::Light* >( node->getAttachedObject( i ) );
        if ( GUCEF_NULL != light )
            return light;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** Whether the graphics card has the format of a file as a texture as it is */
bool
IsTextureFormat( Ogre::PixelFormatGpu format )
{GUCEF_TRACE;

    return Ogre::PixelFormatGpuUtils::isCompressed( format ) || 3 != Ogre::PixelFormatGpuUtils::getNumberOfComponents( format );
}

/*-------------------------------------------------------------------------*/

Int32
AddSlice( CORE::CString::StringVector& names, const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( names[ i ] == name )
            return (Int32) i;
    }
    names.push_back( name );
    return (Int32) names.size() - 1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextBakedLighting::CTarget::CTarget( void )
    : renderables()
    , record( 0 )
    , isOwnRecord( false )
    , previous()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextBakedLighting::COgreNextBakedLighting( COgreNextHlmsPbs& hlms )
    : COgreNextHlmsPassFeature( Order )
    , m_hlms( &hlms )
    , m_probes( hlms )
    , m_sceneManager( GUCEF_NULL )
    , m_samplerblock( GUCEF_NULL )
    , m_lightSlices()
    , m_directionSlices()
    , m_shadowSlices()
    , m_skyOcclusionSlices()
    , m_ambientOcclusionSlices()
    , m_directionScales()
    , m_targets()
    , m_hiddenLights()
    , m_maskedLights()
    , m_mixedLights()
    , m_mixedChannels()
    , m_intensity( Ogre::Vector3::UNIT_SCALE )
    , m_directionalSpecular( 1.0f )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ARRAY_COUNT; ++i )
        m_textures[ i ] = GUCEF_NULL;
    for ( UInt32 i=0; i<9; ++i )
        m_basis[ i ] = 0 == i % 4 ? 1.0f : 0.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextBakedLighting::~COgreNextBakedLighting()
{GUCEF_TRACE;

    Remove();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedLighting::LoadArray( EArray array, const CORE::CString::StringVector& names, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    if ( names.empty() )
        return true;
    GUCEF::vector< Ogre::Image2 > images( names.size() );
    bool isSameFormat = true;
    bool hasCompressed = false;
    UInt32 mipCount = 255;
    for ( size_t i=0; i<names.size(); ++i )
    {
        images[ i ].load( names[ i ].STL_String(), resourceGroup.STL_String() );
        if ( images[ i ].getWidth() != images[ 0 ].getWidth() || images[ i ].getHeight() != images[ 0 ].getHeight() )
        {
            problem = "the pages " + names[ 0 ] + " and " + names[ i ] + " of the baked lighting have different sizes";
            return false;
        }
        isSameFormat = isSameFormat && images[ i ].getPixelFormat() == images[ 0 ].getPixelFormat() && IsTextureFormat( images[ i ].getPixelFormat() );
        hasCompressed = hasCompressed || Ogre::PixelFormatGpuUtils::isCompressed( images[ i ].getPixelFormat() );
        mipCount = images[ i ].getNumMipmaps() < mipCount ? images[ i ].getNumMipmaps() : mipCount;
    }
    if ( !isSameFormat && hasCompressed )
    {
        problem = "the pages of the baked lighting have different compressed formats, " + names[ 0 ] + " is the first of them";
        return false;
    }

    static UInt32 counter = 0;
    const CORE::CString name = CORE::CString( TextureNames[ array ] ) + CORE::ToString( ++counter );
    const Ogre::PixelFormatGpu format = isSameFormat ? images[ 0 ].getPixelFormat() : Ogre::PFG_RGBA16_FLOAT;
    Ogre::TextureGpu* texture = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
    m_textures[ array ] = texture;
    texture->setResolution( images[ 0 ].getWidth(), images[ 0 ].getHeight(), (Ogre::uint32) names.size() );
    texture->setPixelFormat( format );
    texture->setNumMipmaps( (Ogre::uint8) mipCount );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( isSameFormat )
        {
            images[ i ].uploadTo( texture, 0, (Ogre::uint8) ( mipCount - 1 ), (Ogre::uint32) i, 1 );
            continue;
        }
        Ogre::Image2 converted;
        converted.createEmptyImage( images[ 0 ].getWidth(), images[ 0 ].getHeight(), 1, Ogre::TextureTypes::Type2D, format, (Ogre::uint8) mipCount );
        for ( UInt32 mip=0; mip<mipCount; ++mip )
        {
            Ogre::TextureBox target = converted.getData( (Ogre::uint8) mip );
            Ogre::PixelFormatGpuUtils::bulkPixelConversion( images[ i ].getData( (Ogre::uint8) mip ), images[ i ].getPixelFormat(), target, format );
        }
        converted.uploadTo( texture, 0, (Ogre::uint8) ( mipCount - 1 ), (Ogre::uint32) i, 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedLighting::LoadPages( const MATERIAL::CBakedLightingDefinition& definition, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString::StringVector names[ ARRAY_COUNT ];
    UInt32 refused = 0;
    m_lightSlices.assign( definition.pages.size(), -1 );
    m_directionSlices.assign( definition.pages.size(), -1 );
    m_shadowSlices.assign( definition.pages.size(), -1 );
    m_skyOcclusionSlices.assign( definition.pages.size(), -1 );
    m_ambientOcclusionSlices.assign( definition.pages.size(), -1 );
    m_directionScales.assign( definition.pages.size(), 1.0f );
    for ( size_t i=0; i<definition.pages.size(); ++i )
    {
        const TDefinition::CPage& page = definition.pages[ i ];
        const bool hasDirection = TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL == page.encoding && !page.direction.IsNULLOrEmpty();
        if ( page.texture.IsNULLOrEmpty() )
            continue;
        if ( TDefinition::LIGHTMAPENCODING_LINEAR == page.encoding || TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL == page.encoding )
        {
            m_lightSlices[ i ] = AddSlice( names[ ARRAY_LIGHT ], page.texture );
            if ( hasDirection )
                m_directionSlices[ i ] = AddSlice( names[ ARRAY_DIRECTION ], page.direction );
            if ( !page.skyOcclusion.IsNULLOrEmpty() )
                m_skyOcclusionSlices[ i ] = AddSlice( names[ ARRAY_SKY_OCCLUSION ], page.skyOcclusion );
            if ( !page.aoMask.IsNULLOrEmpty() )
                m_ambientOcclusionSlices[ i ] = AddSlice( names[ ARRAY_AMBIENT_OCCLUSION ], page.aoMask );
            m_directionScales[ i ] = page.directionScale;
        }
        else
        if ( TDefinition::LIGHTMAPENCODING_SHADOWMASK == page.encoding )
            m_shadowSlices[ i ] = AddSlice( names[ ARRAY_SHADOW ], page.texture );
        else
            ++refused;
    }
    if ( refused > 0 )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedLighting: " << refused << " pages have an encoding that is not linear light or a mask, their objects do not get them" );
    for ( UInt32 i=0; i<ARRAY_COUNT; ++i )
    {
        if ( !LoadArray( (EArray) i, names[ i ], resourceGroup, problem ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::HideAndMaskLights( const MATERIAL::CBakedLightingDefinition& definition )
{GUCEF_TRACE;

    for ( size_t i=0; i<definition.lights.size(); ++i )
    {
        const TDefinition::CLight& entry = definition.lights[ i ];
        if ( TDefinition::BAKEMODE_REALTIME == entry.bakeMode )
            continue;
        Ogre::Light* light = FindLight( *m_sceneManager, entry.node );
        if ( GUCEF_NULL == light )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedLighting: the light " << entry.node << " is not in the scene" );
            continue;
        }
        if ( TDefinition::BAKEMODE_BAKED == entry.bakeMode )
        {
            if ( light->getVisible() )
            {
                light->setVisible( false );
                m_hiddenLights.push_back( light );
            }
            continue;
        }
        if ( entry.shadowChannel < 0 )
            continue;
        if ( Ogre::Light::LT_DIRECTIONAL != light->getType() )
        {
            if ( m_hlms->GetLightProfiles().SetMaskChannel( *light, entry.shadowChannel ) )
                m_maskedLights.push_back( light );
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedLighting: the mask of the light " << entry.node << " is not used, it is no directional, point or spot light or there are too many" );
            continue;
        }
        m_mixedLights.push_back( light );
        m_mixedChannels.push_back( entry.shadowChannel );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::ApplyTo( Ogre::MovableObject& object, const MATERIAL::CBakedLightingDefinition::CBinding& binding, const Float32* bias )
{GUCEF_TRACE;

    const Int32 lightSlice = binding.page >= 0 ? m_lightSlices[ (size_t) binding.page ] : -1;
    const Int32 shadowSlice = binding.shadowPage >= 0 ? m_shadowSlices[ (size_t) binding.shadowPage ] : -1;
    if ( lightSlice < 0 && shadowSlice < 0 )
        return;
    CTarget target;
    Ogre::Item* item = dynamic_cast< Ogre::Item* >( &object );
    Ogre::v1::Entity* entity = dynamic_cast< Ogre::v1::Entity* >( &object );
    for ( size_t i=0; GUCEF_NULL != item && i<item->getNumSubItems(); ++i )
        target.renderables.push_back( item->getSubItem( i ) );
    for ( size_t i=0; GUCEF_NULL != entity && i<entity->getNumSubEntities(); ++i )
        target.renderables.push_back( entity->getSubEntity( i ) );
    if ( target.renderables.empty() )
        return;
    if ( !HasUvSet( *target.renderables[ 0 ], binding.uvSet ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedLighting: an object of the node " << binding.node << binding.batch << " has no texture coordinate set " << binding.uvSet << ", it shows a single texel of its page" );

    COgreNextObjectDataBuffer& records = m_hlms->GetObjectData();
    target.record = COgreNextObjectDataBuffer::GetIndex( *target.renderables[ 0 ] );
    target.isOwnRecord = 0 == target.record;
    if ( !target.isOwnRecord )
        records.Get( target.record, target.previous );
    COgreNextObjectData data( target.previous );
    if ( lightSlice >= 0 )
    {
        data.SetLightmap( binding.scaleBias[ 0 ], binding.scaleBias[ 1 ], binding.scaleBias[ 2 ] + ( GUCEF_NULL != bias ? bias[ 0 ] : 0.0f ), binding.scaleBias[ 3 ] + ( GUCEF_NULL != bias ? bias[ 1 ] : 0.0f ), (UInt32) lightSlice );
        data.SetLightmapDirection( m_directionSlices[ (size_t) binding.page ] );
        data.SetLightmapDirectionScale( m_directionScales[ (size_t) binding.page ] );
        data.SetLightmapOcclusion( m_skyOcclusionSlices[ (size_t) binding.page ], m_ambientOcclusionSlices[ (size_t) binding.page ] );
    }
    if ( shadowSlice >= 0 )
    {
        UInt32 channels = 0;
        for ( UInt32 c=0; c<4; ++c )
            channels |= binding.channelLights[ c ].IsNULLOrEmpty() ? 0 : 1u << c;
        data.SetShadowMask( binding.shadowScaleBias[ 0 ], binding.shadowScaleBias[ 1 ], binding.shadowScaleBias[ 2 ] + ( GUCEF_NULL != bias ? bias[ 2 ] : 0.0f ), binding.shadowScaleBias[ 3 ] + ( GUCEF_NULL != bias ? bias[ 3 ] : 0.0f ),
                            (UInt32) shadowSlice, channels );
    }
    data.SetBakedUvSet( binding.uvSet );
    if ( target.isOwnRecord )
    {
        target.record = records.Create( data );
        if ( 0 == target.record )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedLighting: there is no room for the record of an object of the node " << binding.node << binding.batch );
            return;
        }
        for ( size_t i=0; i<target.renderables.size(); ++i )
            COgreNextObjectDataBuffer::Assign( *target.renderables[ i ], target.record );
    }
    else
        records.Update( target.record, data );
    m_targets.push_back( target );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedLighting::Apply( Ogre::SceneManager& sceneManager, const MATERIAL::CBakedLightingDefinition& definition, const CORE::CString& resourceGroup, CORE::CString& problem,
                               const COgreNextInstanceBuilder* batches, const MATERIAL::CBakedLightingData* data )
{GUCEF_TRACE;

    Remove();
    if ( !definition.Validate( problem ) )
        return false;
    try
    {
        if ( !LoadPages( definition, resourceGroup, problem ) )
        {
            DestroyTextures();
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
        DestroyTextures();
        return false;
    }
    m_sceneManager = &sceneManager;
    Ogre::HlmsSamplerblock samplerblock;
    samplerblock.setFiltering( Ogre::TFO_TRILINEAR );
    samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
    m_samplerblock = m_hlms->getHlmsManager()->getSamplerblock( samplerblock );
    for ( UInt32 i=0; i<9; ++i )
        m_basis[ i ] = definition.sourceBasis[ i ];
    m_directionalSpecular = definition.directionalSpecular;
    HideAndMaskLights( definition );

    UInt32 leftOut = 0;
    for ( size_t b=0; b<definition.bindings.size(); ++b )
    {
        const TDefinition::CBinding& binding = definition.bindings[ b ];
        if ( binding.lod > 0 )
        {
            ++leftOut;
            continue;
        }
        if ( !binding.node.IsNULLOrEmpty() )
        {
            Ogre::SceneNode* node = FindNode( sceneManager, binding.node );
            if ( GUCEF_NULL == node )
                ++leftOut;
            for ( size_t i=0; GUCEF_NULL != node && i<node->numAttachedObjects(); ++i )
                ApplyTo( *node->getAttachedObject( i ), binding, GUCEF_NULL );
            continue;
        }
        const Int32 batch = GUCEF_NULL != batches ? batches->FindBatch( binding.batch ) : -1;
        const UInt32 instanceCount = batch >= 0 ? batches->GetInstanceCount( (UInt32) batch ) : 0;
        const Float32* biases = GUCEF_NULL;
        bool isUsable = batch >= 0;
        if ( isUsable && 0 != binding.instanceBiasesLength )
        {
            const Int32 block = GUCEF_NULL != data ? data->FindInstanceBiasesAt( binding.instanceBiasesOffset ) : -1;
            isUsable = block >= 0 && instanceCount > 0 && data->instanceBiases[ (size_t) block ].size() == (size_t) instanceCount * 4;
            biases = isUsable ? &data->instanceBiases[ (size_t) block ][ 0 ] : GUCEF_NULL;
        }
        if ( !isUsable )
        {
            ++leftOut;
            continue;
        }
        for ( UInt32 i=0; i<instanceCount; ++i )
        {
            for ( UInt32 p=0; p<batches->GetItemsPerInstance( (UInt32) batch ); ++p )
                ApplyTo( *batches->GetItem( (UInt32) batch, i, p ), binding, GUCEF_NULL != biases ? biases + (size_t) i * 4 : GUCEF_NULL );
        }
    }
    if ( leftOut > 0 )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextBakedLighting: " << leftOut << " of " << (UInt32) definition.bindings.size() << " bindings are left out: their node or batch is not there, or they are of a lower level of detail" );
    m_hlms->GetListener().AddFeature( *this );
    if ( !m_probes.Apply( sceneManager, definition, resourceGroup, data, problem ) )
    {
        Remove();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::Remove( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;
    m_probes.Remove();
    m_hlms->GetListener().RemoveFeature( *this );
    COgreNextObjectDataBuffer& records = m_hlms->GetObjectData();
    for ( size_t t=0; t<m_targets.size(); ++t )
    {
        const CTarget& target = m_targets[ t ];
        if ( !target.isOwnRecord )
        {
            records.Update( target.record, target.previous );
            continue;
        }
        for ( size_t i=0; i<target.renderables.size(); ++i )
            COgreNextObjectDataBuffer::Assign( *target.renderables[ i ], 0 );
        records.Release( target.record );
    }
    m_targets.clear();
    for ( size_t i=0; i<m_hiddenLights.size(); ++i )
        m_hiddenLights[ i ]->setVisible( true );
    m_hiddenLights.clear();
    for ( size_t i=0; i<m_maskedLights.size(); ++i )
        m_hlms->GetLightProfiles().SetMaskChannel( *m_maskedLights[ i ], -1 );
    m_maskedLights.clear();
    m_mixedLights.clear();
    m_mixedChannels.clear();
    DestroyTextures();
    m_hlms->getHlmsManager()->destroySamplerblock( m_samplerblock );
    m_samplerblock = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::DestroyTextures( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ARRAY_COUNT; ++i )
    {
        if ( GUCEF_NULL != m_textures[ i ] )
            m_textures[ i ]->getTextureManager()->destroyTexture( m_textures[ i ] );
        m_textures[ i ] = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedLighting::IsApplied( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sceneManager;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextBakedLighting::GetObjectCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_targets.size();
}

/*-------------------------------------------------------------------------*/

const COgreNextBakedProbes&
COgreNextBakedLighting::GetProbes( void ) const
{GUCEF_TRACE;

    return m_probes;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::SetIntensity( const Ogre::Vector3& intensity )
{GUCEF_TRACE;

    m_intensity = intensity;
    m_probes.SetIntensity( intensity, 1.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::SetDirectionalSpecular( Float32 factor )
{GUCEF_TRACE;

    m_directionalSpecular = factor;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBakedLighting::IsPassOf( const Ogre::SceneManager& sceneManager, bool casterPass ) const
{GUCEF_TRACE;

    return !casterPass && &sceneManager == m_sceneManager && !m_targets.empty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    if ( !IsPassOf( sceneManager, casterPass ) )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( "gucef_object_data", 1 );
    hlms._setProperty( LightProperty, 1 );
    for ( UInt32 i=0; i<ARRAY_COUNT; ++i )
    {
        if ( GUCEF_NULL != m_textures[ i ] )
            hlms._setProperty( ArrayProperties[ i ], 1 );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextBakedLighting::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<ARRAY_COUNT; ++i )
        count += 0 != Ogre::Hlms::getProperty( properties, ArrayProperties[ i ] ) ? 1 : 0;
    return count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool, Int32 firstSlot )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ARRAY_COUNT; ++i )
    {
        if ( 0 != Ogre::Hlms::getProperty( properties, ArrayProperties[ i ] ) )
            hlms._setTextureReg( Ogre::PixelShader, TextureNames[ i ], firstSlot++ );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ARRAY_COUNT; ++i )
    {
        if ( GUCEF_NULL != m_textures[ i ] )
            *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot++, m_textures[ i ], m_samplerblock );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextBakedLighting::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& sceneManager ) const
{GUCEF_TRACE;

    return IsPassOf( sceneManager, casterPass ) ? PassVectorCount * 4 * sizeof( Float32 ) : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBakedLighting::WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool, bool, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

    // from the world to the frame of the bake: the transposed matrix
    for ( UInt32 row=0; row<3; ++row )
    {
        for ( UInt32 column=0; column<3; ++column )
            data[ row * 4 + column ] = m_basis[ column * 3 + row ];
        data[ row * 4 + 3 ] = 0.0f;
    }
    data[ 12 ] = (Float32) m_intensity.x;
    data[ 13 ] = (Float32) m_intensity.y;
    data[ 14 ] = (Float32) m_intensity.z;
    data[ 15 ] = m_directionalSpecular;

    // the mask channels of the directional lights in the order of the shaders: first those with a shadow map
    for ( UInt32 i=0; i<MaxDirectionalLights; ++i )
        data[ 16 + i ] = -1.0f;
    if ( m_mixedLights.empty() )
        return;
    const Ogre::Light* lights[ MaxDirectionalLights ];
    const UInt32 count = GetDirectionalLights( shadowNode, sceneManager, lights, MaxDirectionalLights );
    for ( UInt32 i=0; i<count; ++i )
    {
        for ( size_t m=0; m<m_mixedLights.size(); ++m )
        {
            if ( m_mixedLights[ m ] == lights[ i ] )
                data[ 16 + i ] = (Float32) m_mixedChannels[ m ];
        }
    }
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
