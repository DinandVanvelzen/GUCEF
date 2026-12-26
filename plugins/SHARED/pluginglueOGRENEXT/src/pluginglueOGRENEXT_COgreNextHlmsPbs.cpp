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

#include <OgreRootLayout.h>
#include <OgreRenderQueue.h>
#include <OgreRenderSystem.h>
#include <OgreRenderable.h>
#include <OgreHlmsManager.h>
#include <CommandBuffer/OgreCommandBuffer.h>
#include <CommandBuffer/OgreCbShaderBuffer.h>
#include <CommandBuffer/OgreCbTexture.h>
#include <Vao/OgreVaoManager.h>
#include <OgreEntity.h>
#include <OgreItem.h>
#include <OgreMesh.h>
#include <OgreMesh2.h>
#include <OgreSubEntity.h>
#include <OgreSubItem.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H
#include "pluginglueOGRENEXT_COgreNextDistanceFade.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H
#include "pluginglueOGRENEXT_COgreNextLevelFade.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H
#include "pluginglueOGRENEXT_COgreNextDecals.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H
#include "pluginglueOGRENEXT_COgreNextInstanceCell.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#include "pluginglueOGRENEXT_COgreNextLightProfiles.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H ? */

#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextSkyLight.h"

#if !OGRE_NO_FINE_LIGHT_MASK_GRANULARITY
#error "The PBS of GUCEF has the index of the object data where OgreNext has the light mask of an object: OgreNext has to be built with OGRE_NO_FINE_LIGHT_MASK_GRANULARITY"
#endif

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextHlmsPbs::LibraryFolder = "Hlms/Gucef/Any";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const OcclusionMapProperty = "gucef_occlusion_map";
const char* const PremultipliedProperty = "gucef_premultiplied";
const char* const VertexColourProperty = "gucef_vertex_colour";
const char* const ObjectDataBufferName = "gucefObjectDataBuf";
const char* const ParameterBufferName = "gucefParameterBuf";

// slot 0 of the read only buffers is that of the world matrices
const Ogre::uint8 ObjectDataSlot = 1;
const Ogre::uint8 ParameterSlot = 2;
const Ogre::uint8 ReservedBufferSlots = 3;

const char* const VertexUvProperties[ 8 ] = { "gucef_graph_vs_uv0", "gucef_graph_vs_uv1", "gucef_graph_vs_uv2", "gucef_graph_vs_uv3",
                                              "gucef_graph_vs_uv4", "gucef_graph_vs_uv5", "gucef_graph_vs_uv6", "gucef_graph_vs_uv7" };
const char* const VertexUvCountProperties[ 8 ] = { "gucef_graph_vs_caster_uv_count0", "gucef_graph_vs_caster_uv_count1", "gucef_graph_vs_caster_uv_count2", "gucef_graph_vs_caster_uv_count3",
                                                   "gucef_graph_vs_caster_uv_count4", "gucef_graph_vs_caster_uv_count5", "gucef_graph_vs_caster_uv_count6", "gucef_graph_vs_caster_uv_count7" };

const UInt32 ParameterDefaultSize = 1;
const UInt32 ParameterInitialCapacity = 256;

/** A number that every shading language reads as a float */
CORE::CString
ToShaderNumber( Float32 value )
{GUCEF_TRACE;

    const CORE::CString text = CORE::Float32ToRoundTripString( value );
    return text.HasChar( '.' ) < 0 && text.HasChar( 'e' ) < 0 ? text + ".0" : text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextHlmsPbs::COgreNextHlmsPbs( Ogre::Archive* dataFolder, Ogre::ArchiveVec* libraryFolders )
    : Ogre::HlmsPbs( dataFolder, libraryFolders )
    , m_occlusionEnabled( true )
    , m_listener()
    , m_graphPassData()
    , m_objectData()
    , m_parameterBuffer( ParameterDefaultSize, ParameterInitialCapacity )
    , m_extensions()
    , m_extensionChangeCount( 0 )
    , m_subsurfaceKernels()
    , m_lightProfiles( GUCEF_NULL )
    , m_decals( GUCEF_NULL )
    , m_graphMaterials( GUCEF_NULL )
    , m_bindsPerStage( false )
{GUCEF_TRACE;

    m_graphMaterials = GUCEF_NEW COgreNextGraphMaterials( *this );
    mReservedTexBufferSlots = ReservedBufferSlots;
    m_listener.AddFeature( m_graphPassData );
    m_lightProfiles = GUCEF_NEW COgreNextLightProfiles( *this );
    m_decals = GUCEF_NEW COgreNextDecals( *this );
    setListener( &m_listener );
}

/*-------------------------------------------------------------------------*/

COgreNextHlmsPbs::~COgreNextHlmsPbs()
{GUCEF_TRACE;

    GUCEF_DELETE m_graphMaterials;
    m_graphMaterials = GUCEF_NULL;
    GUCEF_DELETE m_decals;
    m_decals = GUCEF_NULL;
    GUCEF_DELETE m_lightProfiles;
    m_lightProfiles = GUCEF_NULL;
    setListener( GUCEF_NULL );
    m_listener.RemoveFeature( m_graphPassData );
}

/*-------------------------------------------------------------------------*/

COgreNextHlmsPbs*
COgreNextHlmsPbs::Get( Ogre::HlmsManager* hlmsManager )
{GUCEF_TRACE;

    return GUCEF_NULL != hlmsManager ? dynamic_cast< COgreNextHlmsPbs* >( hlmsManager->getHlms( Ogre::HLMS_PBS ) ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::SetMaterialExtension( const Ogre::HlmsDatablock& datablock, const COgreNextMaterialExtension& extension )
{GUCEF_TRACE;

    if ( extension.IsEmpty() )
        m_extensions.erase( &datablock );
    else
        m_extensions[ &datablock ] = extension;
    ++m_extensionChangeCount;

    const Ogre::vector< Ogre::Renderable* >::type& renderables = datablock.getLinkedRenderables();
    for ( size_t i=0; i<renderables.size(); ++i )
    {
        Ogre::uint32 hash = 0;
        Ogre::uint32 casterHash = 0;
        calculateHashFor( renderables[ i ], hash, casterHash );
        renderables[ i ]->_setHlmsHashes( hash, casterHash );
    }
}

/*-------------------------------------------------------------------------*/

const COgreNextMaterialExtension*
COgreNextHlmsPbs::GetMaterialExtension( const Ogre::HlmsDatablock& datablock ) const
{GUCEF_TRACE;

    const TExtensionMap::const_iterator i = m_extensions.find( &datablock );
    return i != m_extensions.end() ? &(*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::GetDatablocksWithProperty( const CORE::CString& property, Int32 value, TDatablockNameVector& names ) const
{GUCEF_TRACE;

    // the list of the extensions can have datablocks that are destroyed: that of the HLMS has not
    names.clear();
    const HlmsDatablockMap& datablocks = getDatablockMap();
    for ( HlmsDatablockMap::const_iterator i=datablocks.begin(); i!=datablocks.end(); ++i )
    {
        const COgreNextMaterialExtension* extension = GetMaterialExtension( *(*i).second.datablock );
        if ( GUCEF_NULL != extension && value == extension->GetProperty( property ) )
            names.push_back( (*i).first );
    }
}

/*-------------------------------------------------------------------------*/

const Ogre::HlmsDatablock*
COgreNextHlmsPbs::GetDatablockWithExtension( Ogre::IdString name ) const
{GUCEF_TRACE;

    const HlmsDatablockMap& datablocks = getDatablockMap();
    const HlmsDatablockMap::const_iterator i = datablocks.find( name );
    return i != datablocks.end() && GUCEF_NULL != GetMaterialExtension( *(*i).second.datablock ) ? (*i).second.datablock : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextHlmsPbs::GetExtensionChangeCount( void ) const
{GUCEF_TRACE;

    return m_extensionChangeCount;
}

/*-------------------------------------------------------------------------*/

COgreNextSubsurfaceKernels&
COgreNextHlmsPbs::GetSubsurfaceKernels( void )
{GUCEF_TRACE;

    return m_subsurfaceKernels;
}

/*-------------------------------------------------------------------------*/

const COgreNextSubsurfaceKernels&
COgreNextHlmsPbs::GetSubsurfaceKernels( void ) const
{GUCEF_TRACE;

    return m_subsurfaceKernels;
}

/*-------------------------------------------------------------------------*/

COgreNextLightProfiles&
COgreNextHlmsPbs::GetLightProfiles( void )
{GUCEF_TRACE;

    return *m_lightProfiles;
}

/*-------------------------------------------------------------------------*/

COgreNextDecals&
COgreNextHlmsPbs::GetDecals( void )
{GUCEF_TRACE;

    return *m_decals;
}

/*-------------------------------------------------------------------------*/

COgreNextObjectDataBuffer&
COgreNextHlmsPbs::GetObjectData( void )
{GUCEF_TRACE;

    return m_objectData;
}

/*-------------------------------------------------------------------------*/

COgreNextVectorBuffer&
COgreNextHlmsPbs::GetParameterBuffer( void )
{GUCEF_TRACE;

    return m_parameterBuffer;
}

/*-------------------------------------------------------------------------*/

COgreNextGraphPassData&
COgreNextHlmsPbs::GetGraphPassData( void )
{GUCEF_TRACE;

    return m_graphPassData;
}

/*-------------------------------------------------------------------------*/

COgreNextGraphMaterials&
COgreNextHlmsPbs::GetGraphMaterials( void )
{GUCEF_TRACE;

    return *m_graphMaterials;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::_loadJson( const rapidjson::Value& jsonValue, const Ogre::HlmsJson::NamedBlocks& blocks, Ogre::HlmsDatablock* datablock, const Ogre::String& resourceGroup, Ogre::HlmsJsonListener* listener,
                             const Ogre::String& additionalTextureExtension ) const
{GUCEF_TRACE;

    Ogre::HlmsPbs::_loadJson( jsonValue, blocks, datablock, resourceGroup, listener, additionalTextureExtension );
    m_graphMaterials->LoadJson( jsonValue, *static_cast< Ogre::HlmsPbsDatablock* >( datablock ), resourceGroup.c_str() );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::_saveJson( const Ogre::HlmsDatablock* datablock, Ogre::String& outString, Ogre::HlmsJsonListener* listener, const Ogre::String& additionalTextureExtension ) const
{GUCEF_TRACE;

    Ogre::HlmsPbs::_saveJson( datablock, outString, listener, additionalTextureExtension );
    m_graphMaterials->SaveJson( *datablock, outString );
}

/*-------------------------------------------------------------------------*/

COgreNextHlmsListener&
COgreNextHlmsPbs::GetListener( void )
{GUCEF_TRACE;

    return m_listener;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::_changeRenderSystem( Ogre::RenderSystem* newRs )
{GUCEF_TRACE;

    // the buffers and the texture go while the managers that made them are there
    if ( GUCEF_NULL == newRs )
    {
        m_lightProfiles->Clear();
        m_decals->Clear();
    }
    Ogre::VaoManager* vaoManager = GUCEF_NULL != newRs ? newRs->getVaoManager() : GUCEF_NULL;
    m_objectData.GetVectorBuffer().SetVaoManager( vaoManager );
    m_parameterBuffer.SetVaoManager( vaoManager );
    Ogre::HlmsPbs::_changeRenderSystem( newRs );
    m_bindsPerStage = GUCEF_NULL != newRs && ( "hlsl" == mShaderProfile || "metal" == mShaderProfile );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::UploadChanges( void )
{GUCEF_TRACE;

    m_objectData.GetVectorBuffer().Upload();
    m_parameterBuffer.Upload();
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::analyzeBarriers( Ogre::BarrierSolver& barrierSolver, Ogre::ResourceTransitionArray& resourceTransitions, Ogre::Camera* renderingCamera, const bool bCasterPass )
{GUCEF_TRACE;

    // the last call before the render pass starts: no copy may run inside of it
    UploadChanges();
    Ogre::HlmsPbs::analyzeBarriers( barrierSolver, resourceTransitions, renderingCamera, bCasterPass );
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsCache
COgreNextHlmsPbs::preparePassHash( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager )
{GUCEF_TRACE;

    // a pass that does not ask for the barriers has not made the buffers yet
    if ( GUCEF_NULL == m_objectData.GetVectorBuffer().GetBuffer() || GUCEF_NULL == m_parameterBuffer.GetBuffer() )
        UploadChanges();
    const Ogre::HlmsCache cache = Ogre::HlmsPbs::preparePassHash( shadowNode, casterPass, dualParaboloid, sceneManager );
    m_listener.BeginPass( cache.setProperties, casterPass );
    return cache;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::BindBuffers( Ogre::uint32 lastCacheHash, Ogre::CommandBuffer* commandBuffer )
{GUCEF_TRACE;

    if ( OGRE_EXTRACT_HLMS_TYPE_FROM_CACHE_HASH( lastCacheHash ) == mType )
        return;
    Ogre::ReadOnlyBufferPacked* objectData = m_objectData.GetVectorBuffer().GetBuffer();
    Ogre::ReadOnlyBufferPacked* parameters = m_parameterBuffer.GetBuffer();
    *commandBuffer->addCommand< Ogre::CbShaderBuffer >() = Ogre::CbShaderBuffer( Ogre::VertexShader, ObjectDataSlot, objectData, 0, 0 );
    *commandBuffer->addCommand< Ogre::CbShaderBuffer >() = Ogre::CbShaderBuffer( Ogre::PixelShader, ObjectDataSlot, objectData, 0, 0 );
    *commandBuffer->addCommand< Ogre::CbShaderBuffer >() = Ogre::CbShaderBuffer( Ogre::VertexShader, ParameterSlot, parameters, 0, 0 );
    *commandBuffer->addCommand< Ogre::CbShaderBuffer >() = Ogre::CbShaderBuffer( Ogre::PixelShader, ParameterSlot, parameters, 0, 0 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::WriteObjectIndex( const Ogre::QueuedRenderable& queuedRenderable, bool casterPass )
{GUCEF_TRACE;

    // the base class leaves the pointer behind the uint4 of the draw. The memory can be write combined: it is written always and never read
    mCurrentMappedConstBuffer[ -2 ] = COgreNextObjectDataBuffer::GetIndex( *queuedRenderable.renderable );
    if ( casterPass )
    {
        // the fourth value is that of planar reflections, which shadow maps do not have
        const Ogre::HlmsPbsDatablock* datablock = static_cast< const Ogre::HlmsPbsDatablock* >( queuedRenderable.renderable->getDatablock() );
        const Ogre::Real offset = datablock->getUserValue( 0 ).x;
        mCurrentMappedConstBuffer[ -1 ] = offset > 0.0f && offset < 16777216.0f ? (Ogre::uint32) offset : 0;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::SetHasVertexTextures( Ogre::HlmsPbsDatablock& datablock, bool hasVertexTextures )
{GUCEF_TRACE;

    Ogre::Vector4 value = datablock.getUserValue( VertexTextureUserValue );
    value.w = hasVertexTextures ? 1.0f : 0.0f;
    datablock.setUserValue( VertexTextureUserValue, value );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsPbs::HasVertexTextures( const Ogre::HlmsPbsDatablock& datablock )
{GUCEF_TRACE;

    return 1.0f == datablock.getUserValue( VertexTextureUserValue ).w;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsPbs::bindsTexturesInCaster( const Ogre::HlmsPbsDatablock* datablock ) const
{GUCEF_TRACE;

    return Ogre::HlmsPbs::bindsTexturesInCaster( datablock ) || HasVertexTextures( *datablock );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::BindVertexTextures( const Ogre::QueuedRenderable& queuedRenderable, Ogre::CommandBuffer* commandBuffer )
{GUCEF_TRACE;

    // OpenGL and Vulkan bind the textures of a datablock for all stages, the others for the pixel shader
    if ( !m_bindsPerStage )
        return;
    Ogre::HlmsPbsDatablock& datablock = *static_cast< Ogre::HlmsPbsDatablock* >( queuedRenderable.renderable->getDatablock() );
    if ( !HasVertexTextures( datablock ) )
        return;
    // the command for a sampler sets the texture of its slot too: the right textures come second
    for ( Ogre::uint8 i=0; i<Ogre::NUM_PBSM_TEXTURE_TYPES; ++i )
        if ( GUCEF_NULL != datablock.getTexture( i ) && GUCEF_NULL != datablock.getSamplerblock( i ) )
            *commandBuffer->addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) ( mTexUnitSlotStart + datablock.getIndexToDescriptorSampler( i ) ), datablock.getTexture( i ), datablock.getSamplerblock( i ) );
    for ( Ogre::uint8 i=0; i<Ogre::NUM_PBSM_TEXTURE_TYPES; ++i )
        if ( GUCEF_NULL != datablock.getTexture( i ) )
            *commandBuffer->addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) ( mTexUnitSlotStart + datablock.getIndexToDescriptorTexture( i ) ), datablock.getTexture( i ) );
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextHlmsPbs::fillBuffersForV1( const Ogre::HlmsCache* cache, const Ogre::QueuedRenderable& queuedRenderable, bool casterPass, Ogre::uint32 lastCacheHash, Ogre::CommandBuffer* commandBuffer )
{GUCEF_TRACE;

    BindBuffers( lastCacheHash, commandBuffer );
    const Ogre::uint32 baseInstance = Ogre::HlmsPbs::fillBuffersForV1( cache, queuedRenderable, casterPass, lastCacheHash, commandBuffer );
    WriteObjectIndex( queuedRenderable, casterPass );
    BindVertexTextures( queuedRenderable, commandBuffer );
    return baseInstance;
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextHlmsPbs::fillBuffersForV2( const Ogre::HlmsCache* cache, const Ogre::QueuedRenderable& queuedRenderable, bool casterPass, Ogre::uint32 lastCacheHash, Ogre::CommandBuffer* commandBuffer )
{GUCEF_TRACE;

    BindBuffers( lastCacheHash, commandBuffer );
    Ogre::uint32 baseInstance = 0;
    if ( 0 != ( queuedRenderable.renderable->mCustomParameter & COgreNextInstanceCell::RenderableFlag ) )
    {
        const COgreNextInstanceCell::CPlacement placement( *queuedRenderable.movableObject, *queuedRenderable.renderable );
        baseInstance = Ogre::HlmsPbs::fillBuffersForV2( cache, queuedRenderable, casterPass, lastCacheHash, commandBuffer );
    }
    else
        baseInstance = Ogre::HlmsPbs::fillBuffersForV2( cache, queuedRenderable, casterPass, lastCacheHash, commandBuffer );
    WriteObjectIndex( queuedRenderable, casterPass );
    BindVertexTextures( queuedRenderable, commandBuffer );
    return baseInstance;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::setupRootLayout( Ogre::RootLayout& rootLayout )
{GUCEF_TRACE;

    Ogre::HlmsPbs::setupRootLayout( rootLayout );

    // the base class counts one read only buffer unless there is forward plus
    Ogre::DescBindingRange* ranges = rootLayout.mDescBindingRanges[ 0 ];
    if ( ranges[ Ogre::DescBindingTypes::ReadOnlyBuffer ].end < mReservedTexBufferSlots )
        ranges[ Ogre::DescBindingTypes::ReadOnlyBuffer ].end = mReservedTexBufferSlots;
    if ( ranges[ Ogre::DescBindingTypes::Texture ].start < mReservedTexBufferSlots )
        ranges[ Ogre::DescBindingTypes::Texture ].start = mReservedTexBufferSlots;
    if ( ranges[ Ogre::DescBindingTypes::Sampler ].start < mReservedTexBufferSlots )
        ranges[ Ogre::DescBindingTypes::Sampler ].start = mReservedTexBufferSlots;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::notifyPropertiesMergedPreGenerationStep( void )
{GUCEF_TRACE;

    // the sky light needs what the ambient light of a hemisphere does: the view, the reflection and the table of the environment.
    // So do the baked probes, the reflections of the picture and the specular light of the lightmaps
    const bool hasSkyLight = ( 0 != getProperty( COgreNextSkyLight::SkyLightProperty ) || 0 != getProperty( "gucef_screen_history" ) || 0 != getProperty( "gucef_baked_volume" ) || 0 != getProperty( "gucef_baked_probes" ) || 0 != getProperty( "gucef_baked_direction_map" ) ) &&
                             0 == getProperty( Ogre::PbsProperty::AmbientHemisphere );
    if ( hasSkyLight )
        setProperty( Ogre::PbsProperty::AmbientHemisphere, 1 );
    Ogre::HlmsPbs::notifyPropertiesMergedPreGenerationStep();
    if ( hasSkyLight )
        setProperty( Ogre::PbsProperty::AmbientHemisphere, 0 );

    // the pieces of these read the place of the pixel, which HLSL and Metal have as an argument of the shader only with this property
    if ( 0 != getProperty( COgreNextLevelFade::Property ) )
        setProperty( Ogre::HlmsBaseProp::VPos, 1 );
    if ( 0 == getProperty( Ogre::HlmsBaseProp::ShadowCaster ) &&
         ( 0 != getProperty( "gucef_volumetric_fog" ) || 0 != getProperty( "gucef_screen_ao" ) || 0 != getProperty( COgreNextDistanceFade::Property ) ) )
        setProperty( Ogre::HlmsBaseProp::VPos, 1 );

    // the slots are the same in all shaders, the names only where they are used
    static const char* const names[ 2 ] = { ObjectDataBufferName, ParameterBufferName };
    static const char* const users[ 2 ] = { "gucef_object_data", "gucef_parameters" };
    static const Ogre::uint8 slots[ 2 ] = { ObjectDataSlot, ParameterSlot };
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( 0 == getProperty( users[ i ] ) )
            continue;
        if ( mVaoManager->readOnlyIsTexBuffer() )
        {
            setTextureReg( Ogre::VertexShader, names[ i ], slots[ i ] );
            setTextureReg( Ogre::PixelShader, names[ i ], slots[ i ] );
        }
        else
            setProperty( names[ i ], slots[ i ] );
    }

    if ( 0 != getProperty( "gucef_graph_vs_textures" ) )
    {
        const Ogre::int32 count = getProperty( Ogre::PbsProperty::NumTextures );
        for ( Ogre::int32 i=0; i<count; ++i )
        {
            const CORE::CString name = "textureMaps" + CORE::ToString( i );
            setTextureReg( Ogre::VertexShader, name.C_String(), getProperty( name.C_String() ) );
        }
        setProperty( "gucef_graph_vs_sampler", getProperty( "samplerStateStart" ) );
    }

    m_listener.SetTextureSlots( *this, mSetProperties, 0 != getProperty( Ogre::HlmsBaseProp::ShadowCaster ), getProperty( Ogre::PbsProperty::Set0TextureSlotEnd ) );
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsDatablock*
COgreNextHlmsPbs::createDatablockImpl( Ogre::IdString datablockName, const Ogre::HlmsMacroblock* macroblock, const Ogre::HlmsBlendblock* blendblock, const Ogre::HlmsParamVec& paramVec )
{GUCEF_TRACE;

    Ogre::HlmsDatablock* datablock = Ogre::HlmsPbs::createDatablockImpl( datablockName, macroblock, blendblock, paramVec );
    // a datablock that was destroyed can have had the same address
    if ( 0 < m_extensions.erase( datablock ) )
        ++m_extensionChangeCount;
    m_graphMaterials->Forget( datablock );
    return datablock;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::SetOcclusionEnabled( bool isEnabled )
{GUCEF_TRACE;

    m_occlusionEnabled = isEnabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsPbs::IsOcclusionEnabled( void ) const
{GUCEF_TRACE;

    return m_occlusionEnabled;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::SetOcclusionStrength( Ogre::HlmsPbsDatablock& datablock, Ogre::Real strength )
{GUCEF_TRACE;

    datablock.setDetailMapWeight( OcclusionDetailMap, 0.0f );
    datablock.setDetailMapOffsetScale( OcclusionDetailMap, Ogre::Vector4( strength, 0.0f, 0.0f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsPbs::HasOcclusionMap( const Ogre::HlmsPbsDatablock& datablock )
{GUCEF_TRACE;

    const Ogre::Vector4 offsetScale = datablock.getDetailMapOffsetScale( OcclusionDetailMap );
    return 0.0f == offsetScale.z && 0.0f == offsetScale.w && 0.0f == datablock.getDetailMapWeight( OcclusionDetailMap ) &&
           GUCEF_NULL != datablock.getTexture( (Ogre::uint8) ( Ogre::PBSM_DETAIL0 + OcclusionDetailMap ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::RemoveOcclusionFromDetailMaps( const Ogre::HlmsPbsDatablock& datablock, Ogre::PiecesMap* inOutPieces )
{GUCEF_TRACE;

    unsetProperty( Ogre::PbsProperty::DetailMap3 );
    unsetProperty( "detail_map3_idx" );
    unsetProperty( "detail_map3_sampler" );
    unsetProperty( Ogre::PbsProperty::DetailOffsets3 );
    inOutPieces[ Ogre::PixelShader ].erase( *Ogre::PbsProperty::BlendModes[ OcclusionDetailMap ] );

    bool hasDiffuseMaps = false;
    bool hasWeights = false;
    for ( Ogre::uint8 i=0; i<4; ++i )
    {
        const bool isDiffuseMap = OcclusionDetailMap != i && GUCEF_NULL != datablock.getTexture( (Ogre::uint8) ( Ogre::PBSM_DETAIL0 + i ) );
        const bool isNormalMap = 0 != getProperty( Ogre::PbsProperty::DetailMapsNormal ) && GUCEF_NULL != datablock.getTexture( (Ogre::uint8) ( Ogre::PBSM_DETAIL0_NM + i ) );
        hasDiffuseMaps = hasDiffuseMaps || isDiffuseMap;
        hasWeights = hasWeights || ( ( isDiffuseMap || isNormalMap ) && 1.0f != datablock.getDetailMapWeight( i ) );
    }
    if ( !hasWeights )
        unsetProperty( Ogre::PbsProperty::DetailWeights );
    if ( !hasDiffuseMaps )
        unsetProperty( Ogre::PbsProperty::DetailMapsDiffuse );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::ApplyOcclusion( const Ogre::HlmsPbsDatablock& datablock, Ogre::PiecesMap* inOutPieces )
{GUCEF_TRACE;

    if ( !HasOcclusionMap( datablock ) || 0 == getProperty( Ogre::PbsProperty::DetailMap3 ) )
        return;
    if ( m_occlusionEnabled )
    {
        setProperty( OcclusionMapProperty, getProperty( Ogre::PbsProperty::DetailMap3 ) );
        setProperty( "gucef_occlusion_map_idx", getProperty( "detail_map3_idx" ) );
        setProperty( "gucef_occlusion_map_sampler", getProperty( "detail_map3_sampler" ) );
    }
    RemoveOcclusionFromDetailMaps( datablock, inOutPieces );
    if ( 0 == getProperty( Ogre::PbsProperty::DiffuseMap ) && 0 == getProperty( Ogre::PbsProperty::DetailMapsDiffuse ) )
    {
        // the opacity came from the textures of the colour: the occlusion map is none
        unsetProperty( Ogre::PbsProperty::UseTextureAlpha );
        unsetProperty( Ogre::PbsProperty::TransparentMode );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::ApplyGraph( const Ogre::HlmsPbsDatablock& datablock )
{GUCEF_TRACE;

    if ( 0 != getProperty( "gucef_graph_wants_tangents" ) )
    {
        const bool hasTangents = ( 0 != getProperty( Ogre::HlmsBaseProp::Normal ) && 0 != getProperty( Ogre::HlmsBaseProp::Tangent ) ) || 0 != getProperty( Ogre::HlmsBaseProp::QTangent );
        setProperty( Ogre::PbsProperty::NormalMap, hasTangents ? 1 : 0 );
    }
    if ( 0 != getProperty( "gucef_graph_alpha" ) )
    {
        // the stock HLMS takes the opacity only from textures of the colour
        setProperty( Ogre::PbsProperty::UseTextureAlpha, 1 );
        if ( Ogre::HlmsPbsDatablock::Transparent == datablock.getTransparencyMode() )
            setProperty( Ogre::PbsProperty::TransparentMode, 1 );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsPbs::IsVertexColourApplied( Ogre::int32 hasColour ) const
{GUCEF_TRACE;

    return 0 != hasColour && 0 == getProperty( "gucef_graph_ps" ) && 0 == getProperty( "gucef_graph_vs_colour" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::ApplyVertexColour( const Ogre::HlmsPbsDatablock& datablock )
{GUCEF_TRACE;

    if ( !IsVertexColourApplied( getProperty( Ogre::HlmsBaseProp::Colour ) ) )
        return;
    setProperty( VertexColourProperty, 1 );
    if ( 0 == getProperty( Ogre::HlmsBaseProp::AlphaBlend ) && 0 == getProperty( Ogre::HlmsBaseProp::AlphaToCoverage ) )
        return;
    // the stock HLMS takes the opacity only from textures of the colour
    setProperty( Ogre::PbsProperty::UseTextureAlpha, 1 );
    if ( Ogre::HlmsPbsDatablock::Transparent == datablock.getTransparencyMode() )
        setProperty( Ogre::PbsProperty::TransparentMode, 1 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::ApplyBounds( const Ogre::Renderable& renderable, Ogre::PiecesMap* inOutPieces )
{GUCEF_TRACE;

    if ( 0 == getProperty( "gucef_graph_bounds" ) )
        return;
    Ogre::Aabb bounds( Ogre::Vector3::ZERO, Ogre::Vector3::ZERO );
    Float32 radius = 0.0f;
    const Ogre::SubItem* item = dynamic_cast< const Ogre::SubItem* >( &renderable );
    const Ogre::v1::SubEntity* entity = dynamic_cast< const Ogre::v1::SubEntity* >( &renderable );
    if ( GUCEF_NULL != item )
    {
        bounds = item->getParent()->getMesh()->getAabb();
        radius = item->getParent()->getMesh()->getBoundingSphereRadius();
    }
    else
    if ( GUCEF_NULL != entity )
    {
        const Ogre::AxisAlignedBox& box = entity->getParent()->getMesh()->getBounds();
        if ( box.isFinite() )
            bounds = Ogre::Aabb( box.getCenter(), box.getHalfSize() );
        radius = entity->getParent()->getMesh()->getBoundingSphereRadius();
    }
    const Ogre::Vector3 size = bounds.mHalfSize * 2.0f;
    const CORE::CString text = "const float3 gucefBoundsCentre = float3( " + ToShaderNumber( bounds.mCenter.x ) + ", " + ToShaderNumber( bounds.mCenter.y ) + ", " + ToShaderNumber( bounds.mCenter.z ) + " );\n" +
                               "const float3 gucefBoundsSize = float3( " + ToShaderNumber( size.x ) + ", " + ToShaderNumber( size.y ) + ", " + ToShaderNumber( size.z ) + " );\n" +
                               "const float gucefBoundsRadius = " + ToShaderNumber( radius ) + ";\n";
    inOutPieces[ Ogre::VertexShader ][ "GucefGraph_bounds" ] = text.C_String();
    inOutPieces[ Ogre::PixelShader ][ "GucefGraph_bounds" ] = text.C_String();
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::calculateHashForPreCreate( Ogre::Renderable* renderable, Ogre::PiecesMap* inOutPieces )
{GUCEF_TRACE;

    Ogre::HlmsPbs::calculateHashForPreCreate( renderable, inOutPieces );

    const Ogre::HlmsPbsDatablock& datablock = *static_cast< Ogre::HlmsPbsDatablock* >( renderable->getDatablock() );
    ApplyOcclusion( datablock, inOutPieces );
    if ( Ogre::HlmsPbsDatablock::Transparent == datablock.getTransparencyMode() && 0 != getProperty( Ogre::HlmsBaseProp::AlphaBlend ) )
        setProperty( PremultipliedProperty, 1 );
    const COgreNextMaterialExtension* extension = GetMaterialExtension( datablock );
    if ( GUCEF_NULL != extension )
    {
        extension->AddProperties( mSetProperties, COgreNextMaterialExtension::PASS_COLOUR );
        extension->AddPieces( inOutPieces, COgreNextMaterialExtension::PASS_COLOUR );
        if ( 0 != getProperty( "gucef_graph" ) )
            ApplyGraph( datablock );
        ApplyBounds( *renderable, inOutPieces );
    }
    if ( 0 != ( renderable->mCustomParameter & COgreNextDistanceFade::RenderableFlag ) )
    {
        setProperty( "gucef_extension", 1 );
        setProperty( "gucef_object_data", 1 );
        setProperty( COgreNextDistanceFade::Property, 1 );
    }
    if ( 0 != ( renderable->mCustomParameter & COgreNextLevelFade::RenderableFlag ) )
    {
        setProperty( "gucef_extension", 1 );
        setProperty( "gucef_object_data", 1 );
        setProperty( COgreNextLevelFade::Property, 1 );
    }
    ApplyVertexColour( datablock );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::GetTextureProperties( TPropertyVector& properties ) const
{GUCEF_TRACE;

    static const char* const names[] = { "num_textures", "num_samplers", "diffuse_map", "specular_map", "roughness_map", "normal_map_tex", "emissive_map", "detail_weight_map",
                                         "detail_map0", "detail_map1", "detail_map2", "detail_map3", "detail_map_nm0", "detail_map_nm1", "detail_map_nm2", "detail_map_nm3" };
    for ( size_t i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
    {
        // of a slot the place of its texture and its sampler, which name them in the shader
        const CORE::CString keys[ 2 ] = { i < 2 ? CORE::CString( names[ i ] ) : CORE::CString( names[ i ] ) + "_idx", CORE::CString( names[ i ] ) + "_sampler" };
        for ( UInt32 k=0; k<( i < 2 ? 1u : 2u ); ++k )
        {
            const Ogre::IdString key( keys[ k ].C_String() );
            const Ogre::int32 value = getProperty( key, -1 );
            if ( value >= 0 )
                properties.push_back( TPropertyVector::value_type( key, value ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPbs::calculateHashForPreCaster( Ogre::Renderable* renderable, Ogre::PiecesMap* inOutPieces, const Ogre::PiecesMap* normalPassPieces )
{GUCEF_TRACE;

    // what the mesh has: the base class takes it out for shadow maps, a graph that moves the vertices reads it
    const Ogre::int32 hasNormal = getProperty( Ogre::HlmsBaseProp::Normal );
    const Ogre::int32 hasQTangent = getProperty( Ogre::HlmsBaseProp::QTangent );
    const Ogre::int32 hasColour = getProperty( Ogre::HlmsBaseProp::Colour );
    const Ogre::int32 uvCount = getProperty( Ogre::HlmsBaseProp::UvCount );
    Ogre::int32 uvSizes[ 8 ];
    for ( UInt32 i=0; i<8; ++i )
        uvSizes[ i ] = getProperty( *Ogre::HlmsBaseProp::UvCountPtrs[ i ] );

    TPropertyVector textures;
    if ( 0 != getProperty( "gucef_graph_vs_textures" ) )
        GetTextureProperties( textures );

    Ogre::HlmsPbs::calculateHashForPreCaster( renderable, inOutPieces, normalPassPieces );

    const Ogre::HlmsPbsDatablock& datablock = *static_cast< Ogre::HlmsPbsDatablock* >( renderable->getDatablock() );
    if ( HasOcclusionMap( datablock ) && 0 != getProperty( Ogre::PbsProperty::DetailMap3 ) )
        RemoveOcclusionFromDetailMaps( datablock, inOutPieces );
    const COgreNextMaterialExtension* extension = GetMaterialExtension( datablock );
    if ( GUCEF_NULL != extension )
    {
        // the base class has taken the properties of the colour passes out
        extension->AddProperties( mSetProperties, COgreNextMaterialExtension::PASS_CASTER );
        extension->AddPieces( inOutPieces, COgreNextMaterialExtension::PASS_CASTER );
        ApplyBounds( *renderable, inOutPieces );
        for ( size_t i=0; i<textures.size(); ++i )
            setProperty( textures[ i ].first, textures[ i ].second );

        if ( 0 != getProperty( "gucef_graph_vs_colour" ) || 0 != getProperty( "gucef_graph_ps_colour" ) )
            setProperty( Ogre::HlmsBaseProp::Colour, hasColour );
        if ( 0 != getProperty( "gucef_graph_vs_normal" ) )
        {
            setProperty( "gucef_graph_vs_caster_normal", 0 != hasNormal && 0 == hasQTangent ? 1 : 0 );
            setProperty( "gucef_graph_vs_caster_qtangent", hasQTangent );
        }
        bool readsUv = false;
        for ( UInt32 i=0; i<8; ++i )
            readsUv = readsUv || 0 != getProperty( VertexUvProperties[ i ] );
        if ( readsUv && 0 == getProperty( Ogre::HlmsBaseProp::AlphaTest ) )
        {
            setProperty( "gucef_graph_vs_caster_uv_count", uvCount );
            for ( Ogre::int32 i=0; i<uvCount && i<8; ++i )
                setProperty( VertexUvCountProperties[ i ], uvSizes[ i ] );
        }
    }
    if ( 0 != ( renderable->mCustomParameter & COgreNextLevelFade::RenderableFlag ) )
    {
        setProperty( "gucef_extension", 1 );
        setProperty( "gucef_object_data", 1 );
        setProperty( COgreNextLevelFade::Property, 1 );
    }
    if ( 0 != getProperty( Ogre::HlmsBaseProp::AlphaTest ) && IsVertexColourApplied( hasColour ) )
    {
        // the opacity of the vertices cuts holes into the shadow
        setProperty( Ogre::HlmsBaseProp::Colour, hasColour );
        setProperty( VertexColourProperty, 1 );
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
