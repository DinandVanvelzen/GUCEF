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

#include <OgreHlmsManager.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreRenderSystem.h>
#include <OgreResourceGroupManager.h>
#include <OgreTextureBox.h>
#include <OgreTextureFilters.h>
#include <OgreTextureGpuManager.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#include "pluginglueOGRENEXT_CGraphMaterialBinding.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H ? */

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

Ogre::TextureAddressingMode
GetAddressMode( const CORE::CString& name )
{
    return "clamp" == name ? Ogre::TAM_CLAMP : ( "mirror" == name ? Ogre::TAM_MIRROR : Ogre::TAM_WRAP );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGraphMaterialBinding::CGraphMaterialBinding( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock )
    : m_hlms( hlms )
    , m_datablock( datablock )
    , m_plan()
    , m_writer()
    , m_values()
    , m_offset( 0 )
    , m_size( 0 )
    , m_isCreated( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGraphMaterialBinding::~CGraphMaterialBinding()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CGraphMaterialBinding::Release( void )
{GUCEF_TRACE;

    if ( !m_isCreated )
        return;
    Abandon();
    for ( UInt32 i=0; i<m_plan.GetTextures().size(); ++i )
        m_datablock.setTexture( CMaterialGraphPieceWriter::GetTextureSlot( m_plan, i ), (Ogre::TextureGpu*) GUCEF_NULL );
    COgreNextHlmsPbs::SetHasVertexTextures( m_datablock, false );
    m_hlms.SetMaterialExtension( m_datablock, COgreNextMaterialExtension() );
}

/*-------------------------------------------------------------------------*/

void
CGraphMaterialBinding::Abandon( void )
{GUCEF_TRACE;

    m_isCreated = false;
    if ( 0 != m_offset )
        m_hlms.GetParameterBuffer().Free( m_offset, m_size );
    m_offset = m_size = 0;
    m_values.clear();
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CGraphMaterialBinding::LoadTexture( const MATERIAL::CMaterialGraphStagePlan::STexture& texture, const CORE::CString& resourceGroup ) const
{GUCEF_TRACE;

    if ( texture.defaultResource.IsNULLOrEmpty() || !Ogre::ResourceGroupManager::getSingleton().resourceExists( resourceGroup.C_String(), texture.defaultResource.C_String() ) )
        return GUCEF_NULL;
    Ogre::uint32 flags = Ogre::TextureFlags::AutomaticBatching;
    const bool isCube = "cube" == texture.kind;
    const bool isArray = "2dArray" == texture.kind;
    if ( isCube || isArray )
        flags = 0;      // the shader has it as a cube and not as an array of cubes, and an array has the slices of one file only
    if ( texture.srgb )
        flags |= Ogre::TextureFlags::PrefersLoadingFromFileAsSRGB;
    // the name is a different texture when it is loaded with and without sRGB
    const CORE::CString alias = texture.defaultResource + ( texture.srgb ? "#srgb" : "#linear" );
    return m_hlms.getRenderSystem()->getTextureGpuManager()->createOrRetrieveTexture( texture.defaultResource.C_String(), alias.C_String(), Ogre::GpuPageOutStrategy::Discard, flags,
                                                                                      isCube ? Ogre::TextureTypes::TypeCube : ( isArray ? Ogre::TextureTypes::Type2DArray : Ogre::TextureTypes::Type2D ), resourceGroup.C_String(), Ogre::TextureFilter::TypeGenerateDefaultMipmaps );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CGraphMaterialBinding::GetFaces( Ogre::TextureGpu& cube )
{GUCEF_TRACE;

    if ( Ogre::TextureTypes::TypeCube != cube.getTextureType() )
        return &cube;       // the owner has made the array
    cube.scheduleTransitionTo( Ogre::GpuResidency::Resident );
    cube.waitForData();
    Ogre::TextureGpuManager& manager = *cube.getTextureManager();
    const Ogre::String name = cube.getNameStr() + "#faces";
    Ogre::TextureGpu* faces = manager.findTextureNoThrow( name );
    if ( GUCEF_NULL != faces && ( faces->getWidth() != cube.getWidth() || faces->getNumMipmaps() != cube.getNumMipmaps() || faces->getPixelFormat() != cube.getPixelFormat() ) )
    {
        // another cube with the name of one that is gone
        manager.destroyTexture( faces );
        faces = GUCEF_NULL;
    }
    if ( GUCEF_NULL == faces )
    {
        faces = manager.createTexture( name, Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
        faces->setResolution( cube.getWidth(), cube.getHeight(), 6 );
        faces->setPixelFormat( cube.getPixelFormat() );
        faces->setNumMipmaps( cube.getNumMipmaps() );
        faces->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    }
    for ( Ogre::uint8 mip=0; mip<cube.getNumMipmaps(); ++mip )
        cube.copyTo( faces, faces->getEmptyBox( mip ), mip, cube.getEmptyBox( mip ), mip );
    return faces;
}

/*-------------------------------------------------------------------------*/

void
CGraphMaterialBinding::ApplySettings( void )
{GUCEF_TRACE;

    const MATERIAL::CMaterialGraph& graph = m_plan.GetGraph();
    const bool isMasked = "masked" == graph.blend;
    const bool isOpaque = isMasked || graph.blend.IsNULLOrEmpty() || "opaque" == graph.blend;

    m_datablock.setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
    m_datablock.setClearCoat( m_writer.HasClearCoat() ? 1.0f : 0.0f );
    m_datablock.setTwoSidedLighting( graph.twoSided );
    m_datablock.setAlphaTest( isMasked ? Ogre::CMPF_GREATER_EQUAL : Ogre::CMPF_ALWAYS_PASS );
    m_datablock.setTransparency( 1.0f, isOpaque ? Ogre::HlmsPbsDatablock::None : Ogre::HlmsPbsDatablock::Fade );
    if ( isOpaque || "translucent" == graph.blend )
        return;
    Ogre::HlmsBlendblock blendblock;
    if ( "additive" == graph.blend )
    {
        blendblock.mSourceBlendFactor = Ogre::SBF_SOURCE_ALPHA;
        blendblock.mDestBlendFactor = Ogre::SBF_ONE;
    }
    else
    if ( "modulate" == graph.blend )
    {
        blendblock.mSourceBlendFactor = Ogre::SBF_DEST_COLOUR;
        blendblock.mDestBlendFactor = Ogre::SBF_ZERO;
    }
    else
    {
        // alphaComposite has a colour that the opacity is in already, alphaHoldout takes away what is behind
        blendblock.mSourceBlendFactor = "alphaHoldout" == graph.blend ? Ogre::SBF_ZERO : Ogre::SBF_ONE;
        blendblock.mDestBlendFactor = Ogre::SBF_ONE_MINUS_SOURCE_ALPHA;
    }
    blendblock.calculateSeparateBlendMode();
    m_datablock.setBlendblock( blendblock );
}

/*-------------------------------------------------------------------------*/

void
CGraphMaterialBinding::ApplyTexture( UInt32 index, Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    const MATERIAL::CMaterialGraphStagePlan::STexture& description = m_plan.GetTextures()[ index ];
    const Ogre::PbsTextureTypes slot = CMaterialGraphPieceWriter::GetTextureSlot( m_plan, index );
    Ogre::HlmsSamplerblock sampler;
    sampler.mU = GetAddressMode( description.address[ 0 ] );
    sampler.mV = GetAddressMode( description.address[ 1 ] );
    sampler.mW = Ogre::TAM_WRAP;
    if ( "cube" == description.kind && Ogre::PBSM_REFLECTION != slot )
    {
        sampler.mU = sampler.mV = Ogre::TAM_CLAMP;
        if ( GUCEF_NULL != texture )
            texture = GetFaces( *texture );
    }
    if ( description.anisotropy > 1 && "point" != description.filter )
    {
        sampler.setFiltering( Ogre::TFO_ANISOTROPIC );
        sampler.mMaxAnisotropy = (Ogre::Real) description.anisotropy;
    }
    else
        sampler.setFiltering( "point" == description.filter ? Ogre::TFO_NONE : ( "linear" == description.filter ? Ogre::TFO_BILINEAR : Ogre::TFO_TRILINEAR ) );
    if ( "point" == description.filter )
        sampler.mMipFilter = Ogre::FO_POINT;

    // the stock HLMS checks that the mesh has the UV set of each slot
    UInt32 uvSet = 0;
    while ( uvSet < 7 && 0 == ( description.uvSets & ( 1u << uvSet ) ) && 0 != description.uvSets )
        ++uvSet;
    if ( Ogre::PBSM_REFLECTION != slot )
        m_datablock.setTextureUvSource( slot, (Ogre::uint8) uvSet );
    m_datablock.setTexture( slot, texture, &sampler );

    const Int32 sizeOffset = m_writer.GetTextureSizeOffset( index );
    if ( sizeOffset >= 0 && GUCEF_NULL != texture )
    {
        texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
        texture->waitForMetadata();
        m_values[ sizeOffset * 4 ] = (Float32) texture->getWidth();
        m_values[ sizeOffset * 4 + 1 ] = (Float32) texture->getHeight();
        m_values[ sizeOffset * 4 + 2 ] = (Float32) texture->getInternalSliceStart();
    }
}

/*-------------------------------------------------------------------------*/

void
CGraphMaterialBinding::SetValue( const MATERIAL::CMaterialGraphStagePlan::SValue& value, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<value.width; ++c )
        m_values[ value.offset + c ] = 1 == count ? values[ 0 ] : ( c < count ? values[ c ] : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CGraphMaterialBinding::WriteValues( void )
{GUCEF_TRACE;

    if ( 0 != m_offset )
        m_hlms.GetParameterBuffer().Write( m_offset, &m_values[ 0 ], m_size );
}

/*-------------------------------------------------------------------------*/

void
CGraphMaterialBinding::ApplyProfile( const MATERIAL::CSubsurfaceProfile& profile )
{GUCEF_TRACE;

    // light comes through where the graph has a thickness or the profile is that of a thin surface
    const MATERIAL::CMaterialGraph& graph = m_plan.GetGraph();
    const bool isTransmitting = "thin" == profile.transmissionMode || graph.outputs.end() != graph.outputs.find( "thickness" );
    Float32* values = &m_values[ m_writer.GetProfileOffset() * 4 ];
    values[ 0 ] = profile.roughness0;
    values[ 1 ] = profile.roughness1;
    values[ 2 ] = profile.lobeMix;
    values[ 3 ] = profile.GetSpecularF0();
    profile.GetBurleyScales( values + 4 );
    values[ 7 ] = profile.thicknessRemap[ 0 ];
    for ( UInt32 c=0; c<3; ++c )
        values[ 8 + c ] = isTransmitting ? profile.transmissionTint[ c ] : 0.0f;
    values[ 11 ] = profile.thicknessRemap[ 1 ];
    // the kernel of the blur, 0 for none
    values[ 12 ] = (Float32) m_hlms.GetSubsurfaceKernels().GetSlot( profile );
    values[ 13 ] = values[ 14 ] = values[ 15 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CGraphMaterialBinding::SetSubsurfaceProfile( const MATERIAL::CSubsurfaceProfile& profile, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_isCreated || m_writer.GetProfileOffset() < 0 )
    {
        problem = "the material has not the shading model subsurfaceProfile";
        return false;
    }
    if ( !profile.IsValid( problem ) )
        return false;
    ApplyProfile( profile );
    WriteValues();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGraphMaterialBinding::Create( const MATERIAL::CMaterialGraph& graph, const TTextureMap& textures, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    // what can fail comes before the datablock is changed
    MATERIAL::CMaterialGraphStagePlan plan;
    CMaterialGraphPieceWriter writer;
    if ( !plan.Build( graph, problem ) || !writer.Write( plan, problem ) )
        return false;
    GUCEF::vector< Ogre::TextureGpu* > found;
    for ( size_t i=0; i<plan.GetTextures().size(); ++i )
    {
        const TTextureMap::const_iterator given = textures.find( plan.GetTextures()[ i ].name );
        Ogre::TextureGpu* texture = given != textures.end() ? (*given).second : LoadTexture( plan.GetTextures()[ i ], resourceGroup );
        if ( GUCEF_NULL == texture )
        {
            problem = "the texture '" + plan.GetTextures()[ i ].name + "' is not there: '" + plan.GetTextures()[ i ].defaultResource + "'";
            return false;
        }
        found.push_back( texture );
    }
    MATERIAL::CSubsurfaceProfile profile;
    if ( writer.GetProfileOffset() >= 0 )
    {
        CORE::CDataNode document;
        if ( !COgreNextSceneExtras::ReadDocument( graph.subsurfaceProfile, resourceGroup, document, problem ) )
            return false;
        if ( !profile.Deserialize( document ) || !profile.IsValid( problem ) )
        {
            problem = "the subsurface profile " + graph.subsurfaceProfile + " cannot be used: " + problem;
            return false;
        }
        const CORE::CString unsupported = profile.GetUnsupportedControls();
        if ( !unsupported.IsNULLOrEmpty() )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGraphMaterialBinding: the subsurface profile " << graph.subsurfaceProfile << " is drawn without " << unsupported );
    }
    UInt32 offset = 0;
    if ( writer.GetValueSize() > 0 )
    {
        offset = m_hlms.GetParameterBuffer().Allocate( writer.GetValueSize() );
        if ( 0 == offset )
        {
            problem = "the parameter buffer is full";
            return false;
        }
    }
    Release();
    m_offset = offset;
    m_size = writer.GetValueSize();
    m_values.assign( m_size * 4, 0.0f );
    m_isCreated = true;
    m_plan.Build( graph, problem );
    m_writer.Write( m_plan, problem );

    ApplySettings();
    for ( UInt32 i=0; i<found.size(); ++i )
        ApplyTexture( i, found[ i ] );
    for ( size_t i=0; i<m_plan.GetValues().size(); ++i )
        SetValue( m_plan.GetValues()[ i ], m_plan.GetValues()[ i ].defaults, 4 );
    if ( m_writer.GetProfileOffset() >= 0 )
        ApplyProfile( profile );
    WriteValues();
    m_datablock.setUserValue( 0, Ogre::Vector4( (Ogre::Real) m_offset, 0.0f, 0.0f, 0.0f ) );
    COgreNextHlmsPbs::SetHasVertexTextures( m_datablock, m_writer.HasVertexTextures() );

    COgreNextMaterialExtension extension;
    m_writer.AddTo( extension );
    m_hlms.SetMaterialExtension( m_datablock, extension );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGraphMaterialBinding::SetParameter( const CORE::CString& name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    return SetCollectionValue( CORE::CString::Empty, name, values, count );
}

/*-------------------------------------------------------------------------*/

bool
CGraphMaterialBinding::GetParameter( const CORE::CString& name, Float32 values[ 4 ], UInt32& width ) const
{GUCEF_TRACE;

    return GetCollectionValue( CORE::CString::Empty, name, values, width );
}

/*-------------------------------------------------------------------------*/

bool
CGraphMaterialBinding::GetCollectionValue( const CORE::CString& collection, const CORE::CString& name, Float32 values[ 4 ], UInt32& width ) const
{GUCEF_TRACE;

    const MATERIAL::CMaterialGraphStagePlan::TValueVector& all = m_plan.GetValues();
    for ( size_t i=0; m_isCreated && i<all.size(); ++i )
    {
        if ( all[ i ].name != name || all[ i ].collection != collection || collection.IsNULLOrEmpty() != ( all[ i ].collectionIndex < 0 ) )
            continue;
        width = all[ i ].width;
        for ( UInt32 c=0; c<4; ++c )
            values[ c ] = c < width ? m_values[ all[ i ].offset + c ] : 0.0f;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGraphMaterialBinding::SetCollectionValue( const CORE::CString& collection, const CORE::CString& name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( !m_isCreated || 0 == count )
        return false;
    const MATERIAL::CMaterialGraphStagePlan::TValueVector& all = m_plan.GetValues();
    bool isFound = false;
    for ( size_t i=0; i<all.size(); ++i )
    {
        if ( all[ i ].name != name || all[ i ].collection != collection || collection.IsNULLOrEmpty() != ( all[ i ].collectionIndex < 0 ) )
            continue;
        SetValue( all[ i ], values, count );
        isFound = true;
    }
    if ( isFound )
        WriteValues();
    return isFound;
}

/*-------------------------------------------------------------------------*/

bool
CGraphMaterialBinding::SetTexture( const CORE::CString& name, Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    if ( !m_isCreated || GUCEF_NULL == texture )
        return false;
    for ( UInt32 i=0; i<m_plan.GetTextures().size(); ++i )
    {
        if ( m_plan.GetTextures()[ i ].name != name )
            continue;
        ApplyTexture( i, texture );
        WriteValues();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CGraphMaterialBinding::GetParameterOffset( void ) const
{GUCEF_TRACE;

    return m_offset;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< Float32 >&
CGraphMaterialBinding::GetValues( void ) const
{GUCEF_TRACE;

    return m_values;
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CMaterialGraphStagePlan&
CGraphMaterialBinding::GetPlan( void ) const
{GUCEF_TRACE;

    return m_plan;
}

/*-------------------------------------------------------------------------*/

const CMaterialGraphPieceWriter::TNameVector&
CGraphMaterialBinding::GetIgnoredOutputs( void ) const
{GUCEF_TRACE;

    return m_writer.GetIgnoredOutputs();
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
