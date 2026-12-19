/*
 *  pluginglueOGRE: the run time shader system sub render state for the shadow of the clouds on lit surfaces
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"
#include "OgreShaderProgram.h"
#include "OgreGpuProgramParams.h"
#include "OgreTexture.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The sub render state "GucefCloudShadow" of the run time shader system: the sun light of lit passes times the share of
 *  it that the clouds let through, read from the cloud shadow map (CCloudShadowMap) at the place where the ray from the
 *  pixel to the sun meets the bottom of the cloud layer. Shader library: GucefCloudShadow.glsl.
 *
 *  The state multiplies the shadow factor of the first light ("lShadowFactor", the array of Ogre's shadow mapping state
 *  that the per pixel and the Cook Torrance lighting read; the sun is the first light, directional lights come first)
 *  after the shadow mapping wrote it (FFP_PS_COLOUR_BEGIN + 1). Without shadow mapping it makes that array of one
 *  element with the value 1. It applies to passes with lighting whose render state has the per pixel lighting or the
 *  Cook Torrance lighting: the per vertex lighting applies the shadow factor before the state could change it. A pass
 *  of a terrain (user any "Terrain") does not get it: CGupTerrainSurface applies the cloud shadow itself.
 *
 *  The constants are those of the shared parameter set "GucefSceneLook" (CExposureSubRenderState::GetSharedParameters):
 *  "gucefCloudShadow" (on, the bottom altitude of the clouds, 1 / the extent of the map, 0) and "gucefCloudShadowCentre"
 *  (the centre of the map in x and z, sun.x / sun.y, sun.z / sun.y), written by CCloudShadowMap::Update(). The map is
 *  one per process: SetSharedTexture().
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CCloudShadowSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The number of four component constants of the state in the shared parameter set */
    static const UInt32 SharedConstantCount = 2;

    /** The type name of the state and of its factory: "GucefCloudShadow" */
    static const Ogre::String& GetTypeName( void );

    /** The name of a constant of the state in the shared parameter set and in the programs, 'index' below SharedConstantCount */
    static const Ogre::String& GetSharedConstantName( UInt32 index );

    /** The name of the sampler of the map in the programs, before the unit number the shader generator appends: "gucefCloudShadowMap" */
    static const Ogre::String& GetSamplerName( void );

    /**
     *  The shared parameter set "GucefSceneLook" (CExposureSubRenderState::GetSharedParameters()) with the constants of the
     *  cloud shadow added when it lacks them (off). NULL without a GPU program manager.
     */
    static Ogre::GpuSharedParametersPtr GetSharedParameters( void );

    /**
     *  Writes the constants of the cloud shadow: 'isOn', the bottom altitude of the clouds, the extent of the map and its
     *  centre (x, z) in metres, and the unit vector towards the sun (its y above 0 when 'isOn'). False without a GPU
     *  program manager.
     */
    static bool SetSharedCloudShadow( bool isOn, Float32 bottomAltitude, Float32 extent, const Float32 centre[ 2 ], const Float32 sunDirection[ 3 ] );

    /** The four values of a constant of the shared set, for tests and tools; false when the set or the constant does not exist */
    static bool GetSharedConstant( UInt32 index, Float32 values[ 4 ] );

    /** The cloud shadow map of the process; NULL takes it away. Passes that were made while there was none have no cloud shadow. */
    static void SetSharedTexture( const Ogre::TexturePtr& texture );

    static const Ogre::TexturePtr& GetSharedTexture( void );

    /**
     *  For the states that read the map: the world position of the pixel (from the clip space position of the vertex
     *  program and the inverse view projection matrix), the parameter of the fragment program. NULL when the programs
     *  lack the clip space position.
     */
    static Ogre::RTShader::ParameterPtr ResolveWorldPosition( Ogre::RTShader::Program& vsProgram, Ogre::RTShader::Program& psProgram );

    /** For the states that read the map: the uniforms of the shared constants in the fragment program; false when one cannot be made */
    static bool ResolveConstants( Ogre::RTShader::Program& psProgram, Ogre::RTShader::UniformParameterPtr constants[ SharedConstantCount ] );

    /** For the states that read the map: writes the values of the shared set into the uniforms of ResolveConstants() */
    static void WriteConstants( const Ogre::RTShader::UniformParameterPtr constants[ SharedConstantCount ] );

    /** The sampler of the map that a state made in 'psProgram' (the name GetSamplerName() and a unit number); NULL when there is none */
    static Ogre::RTShader::UniformParameterPtr FindSampler( Ogre::RTShader::Program& psProgram );

    /**
     *  Multiplies element 0 of 'shadowFactor' by the cloud shadow at 'worldPosition' at the stage FFP_PS_COLOUR_BEGIN + 1:
     *  after Ogre's shadow mapping wrote it, before the per pixel lighting reads it
     */
    static void ApplyToShadowFactor( Ogre::RTShader::Program& psProgram                                         ,
                                     const Ogre::RTShader::UniformParameterPtr& sampler                         ,
                                     const Ogre::RTShader::UniformParameterPtr constants[ SharedConstantCount ] ,
                                     const Ogre::RTShader::ParameterPtr& worldPosition                          ,
                                     const Ogre::RTShader::ParameterPtr& shadowFactor                           );

    CCloudShadowSubRenderState( void );

    virtual ~CCloudShadowSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                          const Ogre::Pass* pass                   ,
                                          const Ogre::AutoParamDataSource* source  ,
                                          const Ogre::LightList* lightList         ) GUCEF_VIRTUAL_OVERRIDE;

    /** The texture unit of the map in the pass, -1 before preAddToRenderState() */
    Int32 GetSamplerIndex( void ) const;

    private:

    Ogre::RTShader::UniformParameterPtr m_constants[ SharedConstantCount ];
    Int32 m_samplerIndex;
    bool m_hasShadowMapping;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H ? */
