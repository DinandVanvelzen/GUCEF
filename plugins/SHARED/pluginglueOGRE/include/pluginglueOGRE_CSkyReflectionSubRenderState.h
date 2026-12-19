/*
 *  pluginglueOGRE: the sub render state of the run time shader system that adds the specular reflection of the sky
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"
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
 *  The sub render state "GucefSkyReflection" of the run time shader system: the specular layer of the image based
 *  lighting of Ogre's "image_based_lighting" state (Ogre::RTShader::ImageBasedLighting, the method of Filament) without
 *  its diffuse layer, which CSkyAmbientSubRenderState adds from the spherical harmonics of the sky instead of the
 *  roughest level of the cube. Per pixel: the DFG term from Ogre's prefiltered table "dfgLUTmultiscatter.dds" (the
 *  BRDF integration table, internal resource group) for the perceptual roughness and N.V, E = mix( dfg.x, dfg.y, f0 ),
 *  pixel.dfg set for the energy compensation of the lights, and E x the prefiltered radiance in the dominant reflection
 *  direction x the luminance factor x ambient occlusion added to the lit colour. The cube is the environment of the
 *  material scheme of the pass (SetEnvironmentTexture()): the prefiltered cube of CSkyLightCapture, in the texel space
 *  and with the level per roughness that Ogre's state expects (the last level for roughness 1). The luminance factor is
 *  the constant "gucefSkyLight" x of the shared parameter set "GucefSceneLook" (CSkyAmbientSubRenderState).
 *
 *  The state applies to passes with lighting and Ogre's Cook Torrance state, in a scheme with an environment, on render
 *  systems with cube level sampling in the fragment program (OpenGL ES 3 for GLSL ES); not to a pass with Ogre's own
 *  "image_based_lighting" state. Shader library GucefSkyLightPbr.glsl, with Ogre's RTSLib_IBL.glsl.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSkyReflectionSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefSkyReflection" */
    static const Ogre::String& GetTypeName( void );

    /** The name of the sampler of the environment in the fragment programs: CSkyAmbientSubRenderState looks for it */
    static const Ogre::String& GetEnvironmentSamplerName( void );

    /** The name of Ogre's DFG table texture in the internal resource group */
    static const Ogre::String& GetDfgTableName( void );

    /**
     *  The prefiltered environment cube that the passes of a material scheme sample, given to the states that are made
     *  for that scheme from now on; an empty pointer takes it away. The users of the scheme have to make the shaders of its
     *  materials again when it changes (COgreShaderTechniqueResolver::SetSchemeSubRenderStates() does).
     */
    static void SetEnvironmentTexture( const Ogre::String& schemeName, const Ogre::TexturePtr& texture );

    /** The environment cube of a scheme, empty when it has none */
    static Ogre::TexturePtr GetEnvironmentTexture( const Ogre::String& schemeName );

    CSkyReflectionSubRenderState( void );

    virtual ~CSkyReflectionSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                          const Ogre::Pass* pass                   ,
                                          const Ogre::AutoParamDataSource* source  ,
                                          const Ogre::LightList* lightList         ) GUCEF_VIRTUAL_OVERRIDE;

    /** The texture unit of the environment in the pass, -1 before preAddToRenderState() */
    Int32 GetEnvironmentSamplerIndex( void ) const;

    private:

    Ogre::RTShader::UniformParameterPtr m_skyLight;
    Ogre::GpuSharedParametersPtr m_sharedParameters;
    size_t m_skyLightIndex;
    Int32 m_dfgSamplerIndex;
    Int32 m_environmentSamplerIndex;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H ? */
