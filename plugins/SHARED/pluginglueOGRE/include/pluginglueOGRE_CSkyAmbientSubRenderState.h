/*
 *  pluginglueOGRE: the sub render state of the run time shader system that lights surfaces with the diffuse light of the sky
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"
#include "OgreGpuProgramParams.h"

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#include "gucefMATH_CSphericalHarmonicsL2.h"
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H
#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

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
 *  The sub render state "GucefSkyAmbient" of the run time shader system: the diffuse light of the sky per surface normal,
 *  from the level 2 spherical harmonics of the sky light (CSkyLightCapture), in the place of the constant ambient light of
 *  the scene. The irradiance divided by pi (CSphericalHarmonicsL2::EvaluateIrradiance, the value a Lambert surface of
 *  albedo 1 reflects) is a quadratic polynomial of the world normal; SetSharedSkyLight() turns the harmonics into its
 *  coefficients in the shared parameter set "GucefSceneLook" (CExposureSubRenderState). Shader library: GucefSkyLight.glsl
 *  and, for the metal roughness lighting, GucefSkyLightPbr.glsl.
 *
 *  - Passes with Ogre's Cook Torrance lighting: diffuseColour x irradiance x ambient occlusion is added in the lighting
 *    stage, times ( 1 - E ) when the pass has the specular layer of CSkyReflectionSubRenderState (E the directional
 *    albedo of the specular lobe from the DFG table that state reads): the split of the image based lighting of Filament.
 *    A pass with Ogre's own "image_based_lighting" state keeps that (its environment holds the diffuse light) and does
 *    not get this state.
 *  - Passes with the fixed function lighting (per vertex or per pixel): irradiance x the ambient colour of the material
 *    (the colour of the vertex when the pass tracks it as the ambient colour) is added to the lit colour before the
 *    texturing, as the fixed function pipeline adds the ambient light of the scene.
 *  - Passes without lighting do not get the state.
 *  The ambient light of the scene is added by Ogre's lighting too: the scene look sets it to black while the state is in
 *  its scheme, so the sky is counted once.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSkyAmbientSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The number of four component constants of the state in the shared parameter set */
    static const UInt32 SharedConstantCount = 9;

    /** The index of the constant "gucefSkyLight": x the luminance factor of the reflection cube, y 1 when a sky light is set */
    static const UInt32 SkyLightConstant = 7;

    /**
     *  The index of the constant "gucefIndirectScale" of the scene look: rgb the indirect diffuse colour x intensity, w the
     *  reflection intensity; ( 1, 1, 1, 1 ) by default. The states scale the sky light, the baked diffuse light and the
     *  reflections by it
     */
    static const UInt32 IndirectScaleConstant = 8;

    /** The type name of the state and of its factory: "GucefSkyAmbient" */
    static const Ogre::String& GetTypeName( void );

    /** The name of a constant of the state in the shared parameter set and in the programs, 'index' below SharedConstantCount */
    static const Ogre::String& GetSharedConstantName( UInt32 index );

    /**
     *  The shared parameter set "GucefSceneLook" (CExposureSubRenderState::GetSharedParameters()) with the constants of the
     *  sky light added when it lacks them (no light). NULL without a GPU program manager.
     */
    static Ogre::GpuSharedParametersPtr GetSharedParameters( void );

    /**
     *  Writes the sky light: the harmonics of its radiance in the world frame (+Y up) times 'intensity' for the diffuse
     *  light, and 'reflectionLuminance' as the factor of the prefiltered cube of CSkyReflectionSubRenderState. False
     *  without a GPU program manager.
     */
    static bool SetSharedSkyLight( const MATH::CSphericalHarmonicsL2& radiance, Float32 intensity, Float32 reflectionLuminance );

    /** Sets the sky light to none: no diffuse light, a reflection factor of 0; the indirect scale stays */
    static bool ClearSharedSkyLight( void );

    /** Writes the indirect scale of the scene look (IndirectScaleConstant); false without a GPU program manager */
    static bool SetSharedIndirectScale( const Float32 diffuse[ 3 ], Float32 reflection );

    /**
     *  Scales the values of shared constant 'index' as the states hand them to the programs: the irradiance polynomial per
     *  colour channel by the rgb of 'indirectScale', the reflection factor of SkyLightConstant by its w
     */
    static void ApplyIndirectScale( UInt32 index, const Float32 indirectScale[ 4 ], Float32 values[ 4 ] );

    /** The four values of a constant of the shared set, for tests and tools; false when the set or the constant does not exist */
    static bool GetSharedConstant( UInt32 index, Float32 values[ 4 ] );

    /**
     *  The polynomial coefficients of the irradiance divided by pi of 'radiance' for the shader, the seven constants
     *  shAr, shAg, shAb, shBr, shBg, shBb, shC of GucefSkyLight.glsl. Exact: the polynomial is the cosine convolution of the
     *  harmonics, sampled at 18 directions of the unit sphere.
     */
    static void GetIrradiancePolynomial( const MATH::CSphericalHarmonicsL2& radiance, Float32 constants[ 7 ][ 4 ] );

    /** Evaluates the polynomial of GetIrradiancePolynomial() for the unit normal ( x, y, z ) as the shader does (negative values become 0) */
    static void EvaluateIrradiancePolynomial( const Float32 constants[ 7 ][ 4 ], Float32 x, Float32 y, Float32 z, Float32 rgb[ 3 ] );

    CSkyAmbientSubRenderState( void );

    virtual ~CSkyAmbientSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                          const Ogre::Pass* pass                   ,
                                          const Ogre::AutoParamDataSource* source  ,
                                          const Ogre::LightList* lightList         ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the pass tracks the colour of its vertices as its ambient colour; known after preAddToRenderState() */
    bool IsVertexColourAmbient( void ) const;

    private:

    Ogre::RTShader::UniformParameterPtr m_constants[ SharedConstantCount ];
    Ogre::GpuSharedParametersPtr m_sharedParameters;
    size_t m_sharedIndices[ SharedConstantCount ];
    bool m_isVertexColourAmbient;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */
