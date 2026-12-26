/*
 *  pluginglueOGRE: the material generator of the Ogre terrain for the terrain definitions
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#include "pluginglueOGRE_CGupTerrainMaterialGenerator.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H ? */

#ifdef OGRE_BUILD_COMPONENT_TERRAIN

#include <string.h>

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureUnitState.h"
#include "OgreSceneManager.h"
#include "OgreShadowCameraSetupPSSM.h"
#include "OgreTerrain.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHeightFogSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyReflectionSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#include "pluginglueOGRE_COgreShaderTechniqueResolver.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#include "pluginglueOGRE_CCloudShadowSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H
#include "pluginglueOGRE_CGupTerrainSurface.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H
#include "pluginglueOGRE_CGupTerrainLayerArrays.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRE_CRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H ? */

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

/** The number of users of the technique of the runtime virtual textures */
UInt32 g_virtualTextureUsers = 0;

/** The shadow mapping state of the receivers, as Ogre's terrain material generator makes it */
Ogre::RTShader::SubRenderState*
CreateShadowMapping( Ogre::PSSMShadowCameraSetup* pssm )
{GUCEF_TRACE;

    Ogre::RTShader::SubRenderState* state = Ogre::RTShader::ShaderGenerator::getSingleton().createSubRenderState( Ogre::RTShader::SRS_SHADOW_MAPPING );
    if ( GUCEF_NULL != pssm )
        state->setParameter( "split_points", pssm->getSplitPoints() );
    return state;
}

/** The render state of the first pass of the technique 'technique' of 'mat'; empty without one */
Ogre::RTShader::TargetRenderStatePtr
GetPassState( const Ogre::MaterialPtr& mat, unsigned short technique )
{GUCEF_TRACE;

    if ( !mat || technique >= mat->getNumTechniques() || 0 == mat->getTechnique( technique )->getNumPasses() )
        return Ogre::RTShader::TargetRenderStatePtr();
    const Ogre::Any& any = mat->getTechnique( technique )->getPass( 0 )->getUserObjectBindings().getUserAny( Ogre::RTShader::TargetRenderState::UserKey );
    const Ogre::RTShader::TargetRenderStatePtr* state = any.has_value() ? Ogre::any_cast< Ogre::RTShader::TargetRenderStatePtr >( &any ) : GUCEF_NULL;
    return GUCEF_NULL != state ? *state : Ogre::RTShader::TargetRenderStatePtr();
}

bool
StartsWith( const Ogre::String& text, const char* prefix )
{GUCEF_TRACE;

    return 0 == text.compare( 0, strlen( prefix ), prefix );
}

const char* BoolText( bool value )
{GUCEF_TRACE;

    return value ? "true" : "false";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupTerrainMaterialGenerator::CGupTerrainMaterialGenerator( void )
    : Ogre::TerrainMaterialGeneratorA()
    , m_pages()
    , m_pbr( true )
    , m_textureArrays( true )
    , m_shadowCasterTemplate( "Ogre/TextureShadowCaster" )
{GUCEF_TRACE;

    mLayerDecl.clear();
    mLayerDecl.push_back( Ogre::TerrainLayerSampler( "albedo_specular", Ogre::PF_BYTE_RGBA ) );
    mLayerDecl.push_back( Ogre::TerrainLayerSampler( "normal_height", Ogre::PF_BYTE_RGBA ) );
    mLayerDecl.push_back( Ogre::TerrainLayerSampler( "surface", Ogre::PF_BYTE_RGBA ) );
}

/*-------------------------------------------------------------------------*/

CGupTerrainMaterialGenerator::~CGupTerrainMaterialGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupTerrainMaterialGenerator*
CGupTerrainMaterialGenerator::GetDefault( void )
{GUCEF_TRACE;

    Ogre::TerrainGlobalOptions* options = Ogre::TerrainGlobalOptions::getSingletonPtr();
    if ( GUCEF_NULL == options )
        return GUCEF_NULL;
    return dynamic_cast< CGupTerrainMaterialGenerator* >( options->getDefaultMaterialGenerator().get() );
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::SetPage( const Ogre::Terrain* terrain, const TDefinitionPtr& definition, UInt32 page )
{GUCEF_TRACE;

    if ( GUCEF_NULL == terrain )
        return;
    m_pages[ terrain ] = TPageReference( definition, page );
    _markChanged();
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::RemovePage( const Ogre::Terrain* terrain )
{GUCEF_TRACE;

    m_pages.erase( terrain );
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::FindPage( const Ogre::Terrain* terrain, TDefinitionPtr& definition, UInt32& page ) const
{GUCEF_TRACE;

    TPageMap::const_iterator i = m_pages.find( terrain );
    if ( i == m_pages.end() )
        return false;
    definition = (*i).second.first;
    page = (*i).second.second;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupTerrainMaterialGenerator::GetPageCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_pages.size();
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::SetPbrEnabled( bool enabled )
{GUCEF_TRACE;

    if ( enabled != m_pbr )
    {
        m_pbr = enabled;
        _markChanged();
    }
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::IsPbrEnabled( void ) const
{GUCEF_TRACE;

    return m_pbr;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::SetShadowCasterTemplate( const Ogre::String& materialName )
{GUCEF_TRACE;

    if ( materialName != m_shadowCasterTemplate )
    {
        m_shadowCasterTemplate = materialName;
        _markChanged();
    }
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGupTerrainMaterialGenerator::GetShadowCasterTemplate( void ) const
{GUCEF_TRACE;

    return m_shadowCasterTemplate;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::HasHoles( const Ogre::Terrain* terrain ) const
{GUCEF_TRACE;

    TDefinitionPtr definition;
    UInt32 page = 0;
    if ( !FindPage( terrain, definition, page ) || !definition || page >= definition->pages.size() )
        return false;
    return !definition->pages[ page ].GetHoles().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::IsShadowing( const Ogre::Terrain* terrain, bool lowLod ) const
{GUCEF_TRACE;

    return getReceiveDynamicShadowsEnabled() && ( !lowLod || getReceiveDynamicShadowsLowLod() ) &&
           GUCEF_NULL != terrain->getSceneManager() && terrain->getSceneManager()->isShadowTechniqueTextureBased();
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::HasLayerNormals( const Ogre::Terrain* terrain ) const
{GUCEF_TRACE;

    if ( 0 == terrain->getLayerCount() )
        return false;
    if ( !IsUsingTextureArrays() )
        return !terrain->getLayerTextureName( 0, 1 ).empty();

    // the normal array holds the pictures of all layers of the definition, else of the terrain
    TDefinitionPtr definition;
    UInt32 page = 0;
    if ( FindPage( terrain, definition, page ) && definition )
    {
        for ( size_t d=0; d<definition->layers.size(); ++d )
            if ( !definition->layers[ d ].GetNormalHeight().IsNULLOrEmpty() )
                return true;
        return false;
    }
    for ( UInt32 l=0; l<(UInt32) terrain->getLayerCount(); ++l )
        if ( !terrain->getLayerTextureName( (Ogre::uint8) l, 1 ).empty() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::SubRenderState*
CGupTerrainMaterialGenerator::CreateSurfaceState( bool holesOnly, bool forCompositeMap, bool normalMapping, bool surfaceTextures, bool cloudShadow ) const
{GUCEF_TRACE;

    Ogre::RTShader::SubRenderState* state = Ogre::RTShader::ShaderGenerator::getSingleton().createSubRenderState( CGupTerrainSurface::GetTypeName() );
    state->setParameter( "holes_only", BoolText( holesOnly ) );
    state->setParameter( "for_composite_map", BoolText( forCompositeMap ) );
    state->setParameter( "use_normal_mapping", BoolText( normalMapping ) );
    state->setParameter( "use_surface_textures", BoolText( surfaceTextures ) );
    state->setParameter( "use_pbr", BoolText( m_pbr && !forCompositeMap ) );
    state->setParameter( "cloud_shadow", BoolText( cloudShadow ) );
    state->setParameter( "use_texture_arrays", BoolText( m_textureArrays ) );
    return state;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::SetTextureArraysEnabled( bool enabled )
{GUCEF_TRACE;

    if ( m_textureArrays != enabled )
    {
        m_textureArrays = enabled;
        _markChanged();
    }
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::IsTextureArraysEnabled( void ) const
{GUCEF_TRACE;

    return m_textureArrays;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::IsUsingTextureArrays( void ) const
{GUCEF_TRACE;

    return m_textureArrays && CGupTerrainLayerArrays::IsSupported();
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::UpdateSurfaceStates( const Ogre::MaterialPtr& mat, unsigned short technique )
{GUCEF_TRACE;

    Ogre::RTShader::TargetRenderStatePtr state = GetPassState( mat, technique );
    if ( !state )
        return;
    const Ogre::RTShader::SubRenderStateList& states = state->getSubRenderStates();
    for ( size_t i=0; i<states.size(); ++i )
    {
        CGupTerrainSurface* surface = dynamic_cast< CGupTerrainSurface* >( states[ i ] );
        if ( GUCEF_NULL != surface )
            surface->UpdateParams();
    }
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
CGupTerrainMaterialGenerator::GenerateShadowCaster( const Ogre::Terrain* terrain ) const
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Ogre::MaterialManager& manager = Ogre::MaterialManager::getSingleton();
    const Ogre::String name = terrain->getMaterialName() + "/Caster";
    Ogre::MaterialPtr caster = manager.getByName( name, terrain->_getDerivedResourceGroup() );
    if ( !caster )
        caster = manager.create( name, terrain->_getDerivedResourceGroup() );
    caster->removeAllTechniques();
    Ogre::Pass* pass = caster->createTechnique()->createPass();

    // the fixed state of the template: Ogre sets the ambient light to the shadow colour while it draws the casters
    Ogre::MaterialPtr casterTemplate = manager.getByName( m_shadowCasterTemplate );
    if ( casterTemplate && casterTemplate->getNumTechniques() > 0 && casterTemplate->getTechnique( 0 )->getNumPasses() > 0 )
    {
        const Ogre::Pass* source = casterTemplate->getTechnique( 0 )->getPass( 0 );
        pass->setAmbient( source->getAmbient() );
        pass->setDiffuse( source->getDiffuse() );
        pass->setSpecular( source->getSpecular() );
        pass->setSelfIllumination( source->getSelfIllumination() );
        pass->setLightingEnabled( source->getLightingEnabled() );
        pass->setDepthBias( source->getDepthBiasConstant(), source->getDepthBiasSlopeScale() );
        pass->setCullingMode( source->getCullingMode() );
        pass->setManualCullingMode( source->getManualCullingMode() );
        pass->setFog( true, Ogre::FOG_NONE );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The shadow caster template material " << m_shadowCasterTemplate <<
                           " is not there, the caster of terrain " << terrain->getMaterialName() << " has the default pass state" );
        pass->setFog( true, Ogre::FOG_NONE );
    }
    pass->getUserObjectBindings().setUserAny( "Terrain", terrain );

    TargetRenderStatePtr state( new TargetRenderState() );
    try
    {
        // the lighting states read the vertex position and normal, which compressed terrain vertices do not have: the
        // surface state writes the caster colour and discards the holes
        state->link( { "TerrainTransform", SRS_VERTEX_COLOUR }, pass, pass );
        RenderState surfaceState;
        Ogre::RTShader::SubRenderState* surface = CreateSurfaceState( true, false, false, false );
        surface->setParameter( "shadow_caster", "true" );
        surfaceState.addTemplateSubRenderState( surface );
        state->link( surfaceState, pass, pass );
        state->acquirePrograms( pass );
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The shadow caster of terrain " << terrain->getMaterialName() << " cannot be made: " << e.what() );
        return Ogre::MaterialPtr();
    }
    pass->getUserObjectBindings().setUserAny( TargetRenderState::UserKey, state );
    caster->load();

    // the techniques of the terrain material hold the caster: it goes with that material, while the shader generator
    // still has the factories of its sub render states, and not with the material manager at its shutdown
    manager.remove( caster );
    return caster;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::UpdateShadowCaster( const Ogre::MaterialPtr& caster, const Ogre::Terrain* terrain )
{GUCEF_TRACE;

    if ( !caster || GUCEF_NULL == terrain || 0 == caster->getNumTechniques() || 0 == caster->getTechnique( 0 )->getNumPasses() )
        return;
    UpdateSurfaceStates( caster, 0 );
    SetTerrainTransformConstants( caster->getTechnique( 0 )->getPass( 0 ), terrain );
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::SetTerrainTransformConstants( Ogre::Pass* pass, const Ogre::Terrain* terrain )
{GUCEF_TRACE;

    // the constants of the vertex decoding of "TerrainTransform", which TerrainMaterialGeneratorA updates for the
    // techniques 0 and 1 only: the names are the names that state gives them plus the index of the parameter
    if ( GUCEF_NULL == pass || !terrain->_getUseVertexCompression() || !pass->hasVertexProgram() )
        return;
    Ogre::GpuProgramParametersSharedPtr parameters = pass->getVertexProgramParameters();
    const Ogre::GpuConstantDefinitionMap& constants = parameters->getConstantDefinitions().map;
    for ( Ogre::GpuConstantDefinitionMap::const_iterator i = constants.begin(); i != constants.end(); ++i )
    {
        if ( Ogre::GCT_MATRIX_4X4 == (*i).second.constType && StartsWith( (*i).first, "pointTrans" ) )
            parameters->setNamedConstant( (*i).first, Ogre::Matrix4( terrain->getPointTransform() ) );
        else if ( Ogre::GCT_FLOAT1 == (*i).second.constType && StartsWith( (*i).first, "baseUVScale" ) )
            parameters->setNamedConstant( (*i).first, (Ogre::Real) ( 1.0f / (Float32) ( terrain->getSize() - 1 ) ) );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::uint8
CGupTerrainMaterialGenerator::getMaxLayers( const Ogre::Terrain* terrain ) const
{GUCEF_TRACE;

    if ( IsUsingTextureArrays() )
    {
        // the layer pictures are 3 texture arrays: the texture units left over hold the blend textures of 4 layers each
        // (the base layer has none); every layer has 3 uniforms (placement, blend, slice) and the uniforms of the
        // lighting, shadow and look states are kept free
        const Ogre::RenderSystemCapabilities* capabilities = Ogre::Root::getSingleton().getRenderSystem()->getCapabilities();
        UInt32 fixedUnits = 2 + 3;                                  // the light map, the normal map and the 3 arrays
        if ( terrain->getGlobalColourMapEnabled() )
            ++fixedUnits;
        if ( HasHoles( terrain ) )
            ++fixedUnits;
        if ( CCloudShadowSubRenderState::GetSharedTexture() )
            ++fixedUnits;
        if ( IsShadowing( terrain, false ) )
        {
            const SM2Profile* profile = static_cast< const SM2Profile* >( getActiveProfile() );
            fixedUnits += ( GUCEF_NULL != profile && GUCEF_NULL != profile->getReceiveDynamicShadowsPSSM() ) ?
                            (UInt32) profile->getReceiveDynamicShadowsPSSM()->getSplitCount() : 1;
        }
        TStringVector lookSchemes;
        GUCEF::vector< TStringVector > lookTypes;
        GetLookSchemes( lookSchemes, lookTypes );
        UInt32 lookUnits = 0;
        for ( size_t i=0; i<lookTypes.size(); ++i )
            lookUnits = std::max( lookUnits, GetLookTextureUnits( lookTypes[ i ] ) );
        fixedUnits += lookUnits;
        const UInt32 available = (UInt32) capabilities->getNumTextureUnits();
        const UInt32 blendUnits = available > fixedUnits ? available - fixedUnits : 0;
        UInt32 layers = 4 * blendUnits + 1;
        const UInt32 constants = (UInt32) capabilities->getConstantFloatCount( Ogre::GPT_FRAGMENT_PROGRAM );
        if ( constants > 0 )
        {
            const UInt32 otherConstants = 64;
            const UInt32 constantLayers = constants > otherConstants ? ( constants - otherConstants ) / 3 : 1;
            layers = std::min( layers, constantLayers );
        }
        return (Ogre::uint8) std::min( layers, (UInt32) 255 );
    }

    // as Ogre's generator: 16 texture units, the layer surface textures are left out when the units are short
    Float32 freeUnits = 16.0f;
    freeUnits -= 2.0f;                                          // the light map and the normal map
    if ( terrain->getGlobalColourMapEnabled() )
        freeUnits -= 1.0f;
    if ( HasHoles( terrain ) )
        freeUnits -= 1.0f;
    if ( CCloudShadowSubRenderState::GetSharedTexture() )
        freeUnits -= 1.0f;                                      // the cloud shadow map
    if ( IsShadowing( terrain, false ) )
    {
        const SM2Profile* profile = static_cast< const SM2Profile* >( getActiveProfile() );
        freeUnits -= ( GUCEF_NULL != profile && GUCEF_NULL != profile->getReceiveDynamicShadowsPSSM() ) ?
                        (Float32) profile->getReceiveDynamicShadowsPSSM()->getSplitCount() : 1.0f;
    }
    // each layer: albedo, normal and a quarter of a blend texture
    return freeUnits > 0.0f ? (Ogre::uint8) ( freeUnits / 2.25f ) : (Ogre::uint8) 0;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::GetLookSchemes( TStringVector& schemes, GUCEF::vector< TStringVector >& types )
{GUCEF_TRACE;

    schemes.clear();
    types.clear();
    COgreShaderTechniqueResolver* resolver = COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
    if ( GUCEF_NULL == resolver )
        return;
    resolver->GetSchemesWithSubRenderStates( schemes );
    types.resize( schemes.size() );
    for ( size_t i=0; i<schemes.size(); ++i )
        resolver->GetSchemeSubRenderStates( schemes[ i ], types[ i ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CGupTerrainMaterialGenerator::GetLookTextureUnits( const TStringVector& lookTypes )
{GUCEF_TRACE;

    UInt32 units = 0;
    for ( size_t i=0; i<lookTypes.size(); ++i )
    {
        if ( lookTypes[ i ] == CHeightFogSubRenderState::GetTypeName() )
            units += 1;                                     // the aerial perspective table
        else if ( lookTypes[ i ] == CSkyReflectionSubRenderState::GetTypeName() )
            units += 2;                                     // the DFG table and the prefiltered cube
        else if ( lookTypes[ i ] == CCloudShadowSubRenderState::GetTypeName() )
            units += 1;                                     // the cloud shadow map
    }
    return units;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::CreateMainTechnique( Ogre::Material& mat, const Ogre::Terrain* terrain, const Ogre::String& schemeName,
                                                   const TStringVector& lookTypes, bool normalMapping, bool surfaceTextures ) const
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    // the cloud shadow of a look is part of the surface state: min( shadow mapping, light map ) x cloud shadow
    bool cloudShadow = false;
    bool heightFog = false;
    Ogre::StringVector lookStates;
    for ( size_t i=0; i<lookTypes.size(); ++i )
    {
        if ( lookTypes[ i ] == CCloudShadowSubRenderState::GetTypeName() )
            cloudShadow = CCloudShadowSubRenderState::GetSharedTexture() ? true : false;
        else
            lookStates.push_back( lookTypes[ i ] );
        if ( lookTypes[ i ] == CHeightFogSubRenderState::GetTypeName() )
            heightFog = true;
    }

    Ogre::Technique* technique = mat.createTechnique();
    if ( !schemeName.empty() )
        technique->setSchemeName( schemeName );
    Ogre::Pass* pass = technique->createPass();
    pass->getUserObjectBindings().setUserAny( "Terrain", terrain );
    pass->setSpecular( Ogre::ColourValue::White );
    if ( !m_pbr )
    {
        pass->setShininess( 32 );
        pass->setVertexColourTracking( Ogre::TVC_SPECULAR );
    }

    TargetRenderStatePtr mainState( new TargetRenderState() );
    const RenderState* templateState = getMainRenderState();
    mainState->setLightCount( GUCEF_NULL != templateState ? templateState->getLightCount() : 1 );
    if ( GUCEF_NULL != templateState )
        mainState->setHaveAreaLights( templateState->haveAreaLights() );
    try
    {
        RenderState main;
        main.addTemplateSubRenderStates( { "TerrainTransform" } );
        main.addTemplateSubRenderState( CreateSurfaceState( false, false, normalMapping, surfaceTextures, cloudShadow ) );
        main.addTemplateSubRenderStates( { m_pbr ? SRS_COOK_TORRANCE_LIGHTING : SRS_PER_PIXEL_LIGHTING } );
        // the height fog of a look in the place of the fixed function fog
        if ( !heightFog )
            main.addTemplateSubRenderStates( { SRS_FOG } );
        main.addTemplateSubRenderStates( lookStates );
        mainState->link( main, pass, pass );
        if ( IsShadowing( terrain, false ) )
        {
            const SM2Profile* profile = static_cast< const SM2Profile* >( getActiveProfile() );
            RenderState shadow;
            shadow.addTemplateSubRenderState( CreateShadowMapping( GUCEF_NULL != profile ? profile->getReceiveDynamicShadowsPSSM() : GUCEF_NULL ) );
            mainState->link( shadow, pass, pass );
        }
        mainState->acquirePrograms( pass );
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The material of terrain " << terrain->getMaterialName() << " cannot be made for the scheme \"" <<
                         schemeName << "\": " << e.what() );
        return false;
    }
    pass->getUserObjectBindings().setUserAny( TargetRenderState::UserKey, mainState );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::CreateVirtualTextureTechnique( Ogre::Material& mat, const Ogre::Terrain* terrain, bool normalMapping,
                                                             bool surfaceTextures ) const
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Ogre::Technique* technique = mat.createTechnique();
    technique->setSchemeName( CRuntimeVirtualTexture::GetSchemeName() );
    Ogre::Pass* pass = technique->createPass();
    pass->getUserObjectBindings().setUserAny( "Terrain", terrain );
    pass->setLightingEnabled( false );

    TargetRenderStatePtr state( new TargetRenderState() );
    try
    {
        RenderState surface;
        surface.addTemplateSubRenderStates( { "TerrainTransform" } );
        Ogre::RTShader::SubRenderState* surfaceState = CreateSurfaceState( false, false, normalMapping, surfaceTextures );
        surfaceState->setParameter( "use_pbr", "false" );
        surfaceState->setParameter( "virtual_texture", "true" );
        surface.addTemplateSubRenderState( surfaceState );
        state->link( surface, pass, pass );
        state->acquirePrograms( pass );
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The virtual texture technique of terrain " << terrain->getMaterialName() <<
                         " cannot be made: " << e.what() );
        mat.removeTechnique( (unsigned short) ( mat.getNumTechniques() - 1 ) );
        return false;
    }
    pass->getUserObjectBindings().setUserAny( TargetRenderState::UserKey, state );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::AddVirtualTextureUser( void )
{GUCEF_TRACE;

    ++g_virtualTextureUsers;
    if ( 1 == g_virtualTextureUsers )
    {
        CGupTerrainMaterialGenerator* generator = GetDefault();
        if ( GUCEF_NULL != generator )
            generator->_markChanged();
    }
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::RemoveVirtualTextureUser( void )
{GUCEF_TRACE;

    if ( 0 == g_virtualTextureUsers )
        return;
    --g_virtualTextureUsers;
    if ( 0 == g_virtualTextureUsers )
    {
        CGupTerrainMaterialGenerator* generator = GetDefault();
        if ( GUCEF_NULL != generator )
            generator->_markChanged();
    }
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::HasVirtualTextureTechnique( void )
{GUCEF_TRACE;

    return 0 < g_virtualTextureUsers;
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainMaterialGenerator::CreateDistantTechnique( Ogre::Material& mat, const Ogre::Terrain* terrain, const Ogre::String& schemeName,
                                                      const TStringVector& lookTypes ) const
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    // the lighting of the composite map is baked: of a look only the height fog and the exposure apply
    bool heightFog = false;
    Ogre::StringVector lookStates;
    for ( size_t i=0; i<lookTypes.size(); ++i )
    {
        if ( lookTypes[ i ] == CHeightFogSubRenderState::GetTypeName() )
        {
            heightFog = true;
            lookStates.push_back( lookTypes[ i ] );
        }
        else if ( lookTypes[ i ] == CExposureSubRenderState::GetTypeName() )
        {
            lookStates.push_back( lookTypes[ i ] );
        }
    }

    Ogre::Technique* technique = mat.createTechnique();
    if ( !schemeName.empty() )
        technique->setSchemeName( schemeName );
    technique->setLodIndex( 1 );
    Ogre::Pass* pass = technique->createPass();
    Ogre::TextureUnitState* unit = pass->createTextureUnitState();
    unit->setTexture( terrain->getCompositeMap() );
    unit->setTextureAddressingMode( Ogre::TAM_CLAMP );
    pass->getUserObjectBindings().setUserAny( "Terrain", terrain );

    TargetRenderStatePtr lowState( new TargetRenderState() );
    try
    {
        lowState->link( { "TerrainTransform", SRS_VERTEX_COLOUR, SRS_TEXTURING }, pass, pass );
        RenderState look;
        if ( !heightFog )
            look.addTemplateSubRenderStates( { SRS_FOG } );
        look.addTemplateSubRenderStates( lookStates );
        lowState->link( look, pass, pass );
        if ( HasHoles( terrain ) )
        {
            // after the texturing took its units: the hole picture is a unit of the surface state alone
            RenderState holeState;
            holeState.addTemplateSubRenderState( CreateSurfaceState( true, false, false, false ) );
            lowState->link( holeState, pass, pass );
        }
        if ( IsShadowing( terrain, true ) )
        {
            const SM2Profile* profile = static_cast< const SM2Profile* >( getActiveProfile() );
            lowState->setLightCount( 1 );
            RenderState shadow;
            shadow.addTemplateSubRenderState( CreateShadowMapping( GUCEF_NULL != profile ? profile->getReceiveDynamicShadowsPSSM() : GUCEF_NULL ) );
            lowState->link( shadow, pass, pass );
        }
        lowState->acquirePrograms( pass );
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The distant material of terrain " << terrain->getMaterialName() << " cannot be made for the scheme \"" <<
                         schemeName << "\": " << e.what() );
        return false;
    }
    pass->getUserObjectBindings().setUserAny( TargetRenderState::UserKey, lowState );
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
CGupTerrainMaterialGenerator::generate( const Ogre::Terrain* terrain )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == ShaderGenerator::getSingletonPtr() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The terrain material needs the run time shader system" );
        return Ogre::MaterialPtr();
    }

    Ogre::MaterialPtr mat = terrain->_getMaterial();
    if ( !mat )
    {
        Ogre::MaterialManager& manager = Ogre::MaterialManager::getSingleton();
        mat = manager.getByName( terrain->getMaterialName() );
        if ( !mat )
            mat = manager.create( terrain->getMaterialName(), terrain->_getDerivedResourceGroup() );
    }
    mat->removeAllTechniques();

    TDefinitionPtr definition;
    UInt32 pageIndex = 0;
    if ( !FindPage( terrain, definition, pageIndex ) || !definition || pageIndex >= definition->pages.size() )
        definition.reset();
    const bool holes = HasHoles( terrain );

    // the look schemes of the scene looks (COgreShaderTechniqueResolver): each gets a main and a distant technique of
    // its own with the sub render states of the look; the techniques of the default scheme stay first (Ogre's terrain
    // reads techniques 0 and 1)
    TStringVector lookSchemes;
    GUCEF::vector< TStringVector > lookTypes;
    GetLookSchemes( lookSchemes, lookTypes );
    UInt32 lookUnits = 0;
    for ( size_t i=0; i<lookTypes.size(); ++i )
        lookUnits = std::max( lookUnits, GetLookTextureUnits( lookTypes[ i ] ) );

    // the texture units: leave out the layer surface textures, then the layer normal maps, when there are too few
    const SM2Profile* profile = static_cast< const SM2Profile* >( getActiveProfile() );
    Ogre::PSSMShadowCameraSetup* pssm = GUCEF_NULL != profile ? profile->getReceiveDynamicShadowsPSSM() : GUCEF_NULL;
    UInt32 shadowUnits = 0;
    if ( IsShadowing( terrain, false ) )
        shadowUnits = GUCEF_NULL != pssm ? (UInt32) pssm->getSplitCount() : 1;
    // with texture arrays the albedo, normal and surface pictures of all layers take a unit each
    const bool arrays = IsUsingTextureArrays();
    const UInt32 layers = (UInt32) terrain->getLayerCount();
    UInt32 surfaceUnits = 0;
    for ( UInt32 l=0; l<layers; ++l )
        if ( m_pbr && !terrain->getLayerTextureName( (Ogre::uint8) l, 2 ).empty() )
            ++surfaceUnits;
    bool normalMapping = ( GUCEF_NULL == profile || profile->isLayerNormalMappingEnabled() ) && HasLayerNormals( terrain );
    const UInt32 layerUnits = arrays ? 1 : layers;
    if ( arrays && surfaceUnits > 0 )
        surfaceUnits = 1;
    const UInt32 baseUnits = 1 + ( holes ? 1 : 0 ) + ( terrain->getGlobalColourMap() ? 1 : 0 ) + ( terrain->getLightmap() ? 1 : 0 ) +
                             (UInt32) terrain->getBlendTextures().size() + shadowUnits + layerUnits + lookUnits;
    const Ogre::RenderSystemCapabilities* capabilities = Ogre::Root::getSingleton().getRenderSystem()->getCapabilities();
    const UInt32 available = (UInt32) capabilities->getNumTextureUnits();
    bool surfaceTextures = surfaceUnits > 0;
    if ( baseUnits + ( normalMapping ? layerUnits : 0 ) + surfaceUnits > available )
    {
        surfaceTextures = false;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The layer surface textures of terrain " << terrain->getMaterialName() <<
                           " are left out: the render system has " << available << " texture units" );
        if ( baseUnits + ( normalMapping ? layerUnits : 0 ) > available && normalMapping )
        {
            normalMapping = false;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The layer normal maps of terrain " << terrain->getMaterialName() <<
                               " are left out: the render system has " << available << " texture units" );
        }
    }

    // the main technique and the composite map at a distance with the holes of the page, of the default scheme
    const TStringVector noLook;
    if ( !CreateMainTechnique( *mat, terrain, Ogre::String(), noLook, normalMapping, surfaceTextures ) )
        return Ogre::MaterialPtr();
    if ( isCompositeMapEnabled() && !CreateDistantTechnique( *mat, terrain, Ogre::String(), noLook ) )
        return Ogre::MaterialPtr();

    // the same in every look scheme with its sub render states
    for ( size_t i=0; i<lookSchemes.size(); ++i )
    {
        if ( !CreateMainTechnique( *mat, terrain, lookSchemes[ i ], lookTypes[ i ], normalMapping, surfaceTextures ) )
            return Ogre::MaterialPtr();
        if ( isCompositeMapEnabled() && !CreateDistantTechnique( *mat, terrain, lookSchemes[ i ], lookTypes[ i ] ) )
            return Ogre::MaterialPtr();
    }

    // the surface of the runtime virtual textures (CRuntimeVirtualTexture) in a scheme of its own; without it the terrain
    // draws nothing into them and is drawn as before
    if ( 0 < g_virtualTextureUsers )
        CreateVirtualTextureTechnique( *mat, terrain, normalMapping, surfaceTextures );

    if ( isCompositeMapEnabled() )
    {
        Ogre::Real distance = Ogre::TerrainGlobalOptions::getSingleton().getCompositeMapDistance();
        if ( definition && definition->compositeMapDistance > 0.0f )
            distance = (Ogre::Real) definition->compositeMapDistance;
        Ogre::Material::LodValueList lods;
        lods.push_back( distance );
        mat->setLodLevels( lods );
    }

    // the shadow caster of all techniques, with the holes of the page
    if ( Ogre::TerrainGlobalOptions::getSingleton().getCastsDynamicShadows() )
    {
        Ogre::MaterialPtr caster = GenerateShadowCaster( terrain );
        for ( unsigned short t=0; t<mat->getNumTechniques(); ++t )
            mat->getTechnique( t )->setShadowCasterMaterial( caster );
    }

    updateParams( mat, terrain );
    return mat;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
CGupTerrainMaterialGenerator::generateForCompositeMap( const Ogre::Terrain* terrain )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == ShaderGenerator::getSingletonPtr() )
        return Ogre::MaterialPtr();

    Ogre::MaterialPtr mat = terrain->_getCompositeMapMaterial();
    if ( !mat )
    {
        Ogre::MaterialManager& manager = Ogre::MaterialManager::getSingleton();
        const Ogre::String name = terrain->getMaterialName() + "/comp";
        mat = manager.getByName( name );
        if ( !mat )
            mat = manager.create( name, terrain->_getDerivedResourceGroup() );
    }
    mat->removeAllTechniques();

    Ogre::Pass* pass = mat->createTechnique()->createPass();
    pass->getUserObjectBindings().setUserAny( "Terrain", terrain );

    // the layers lit by the light of the composite map, as Ogre's generator does; the holes are in the distant technique
    const SM2Profile* profile = static_cast< const SM2Profile* >( getActiveProfile() );
    const bool normalMapping = ( GUCEF_NULL == profile || profile->isLayerNormalMappingEnabled() ) && HasLayerNormals( terrain );
    TargetRenderStatePtr state( new TargetRenderState() );
    state->setLightCount( 1 );
    try
    {
        RenderState composite;
        composite.addTemplateSubRenderStates( { SRS_TRANSFORM } );
        composite.addTemplateSubRenderState( CreateSurfaceState( false, true, normalMapping, false ) );
        composite.addTemplateSubRenderStates( { SRS_PER_PIXEL_LIGHTING } );
        state->link( composite, pass, pass );
        state->acquirePrograms( pass );
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainMaterialGenerator: The composite map material of terrain " << terrain->getMaterialName() << " cannot be made: " << e.what() );
        return Ogre::MaterialPtr();
    }
    pass->getUserObjectBindings().setUserAny( TargetRenderState::UserKey, state );
    updateParamsForCompositeMap( mat, terrain );
    return mat;
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::updateParams( const Ogre::MaterialPtr& mat, const Ogre::Terrain* terrain )
{GUCEF_TRACE;

    if ( !mat || 0 == mat->getNumTechniques() || !GetPassState( mat, 0 ) )
        return;
    // the terrain transform of both techniques
    Ogre::TerrainMaterialGeneratorA::updateParams( mat, terrain );
    UpdateSurfaceStates( mat, 0 );
    // the other techniques: the composite map at a distance and those of the look schemes
    for ( unsigned short t=1; t<mat->getNumTechniques(); ++t )
    {
        UpdateSurfaceStates( mat, t );
        if ( mat->getTechnique( t )->getNumPasses() > 0 )
            SetTerrainTransformConstants( mat->getTechnique( t )->getPass( 0 ), terrain );
    }
    UpdateShadowCaster( mat->getTechnique( 0 )->getShadowCasterMaterial(), terrain );
}

/*-------------------------------------------------------------------------*/

void
CGupTerrainMaterialGenerator::updateParamsForCompositeMap( const Ogre::MaterialPtr& mat, const Ogre::Terrain* /*terrain*/ )
{GUCEF_TRACE;

    UpdateSurfaceStates( mat, 0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

/*-------------------------------------------------------------------------*/
