/*
 *  pluginglueOGRE: the run time shader system sub render state for height fog, aerial perspective and cloud shadow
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"
#include "OgreGpuProgramParams.h"
#include "OgreTexture.h"

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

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
 *  The sub render state "GucefHeightFog" of the run time shader system: the fog of the look scheme. Per pixel it
 *  integrates analytically up to two exponential height fog layers with the inscattering luminance, the directional
 *  inscattering towards the sun, the start distance, the cutoff distance and the maximum opacity; the exp2 and linear
 *  fog of Unity are modes of the same state, and its exp fog and the mean free path fog of the Unity HDRP are the
 *  exponential mode with a height falloff of 0 or the falloff of their height range. When the scheme has an aerial
 *  perspective table (SetAerialPerspectiveTexture(), CAtmosphereLuts) the inscattering and transmittance of the
 *  atmosphere along the view are applied first. The cloud shadow is the share of the sun light that reaches the fog:
 *  when the program reads the cloud shadow map (a CCloudShadowSubRenderState or the terrain surface made its sampler
 *  before the fog stage) the mean of the map at 4 points along the part of the ray beyond the fog start distance, for
 *  the aerial perspective and the directional inscattering, else the value of SetSharedSun() (the CPU value at the
 *  camera), 1 without clouds. The state runs in the fog stage of the fragment program, before the exposure
 *  state, on linear colours. The shader library is "GucefHeightFog.glsl" in the data of the module.
 *
 *  The fog of a ray of length d from the camera at height c along the unit direction r (up is +Y), with the part
 *  nearer than the start distance s left out, is the optical depth
 *      D = density x e^( -falloff x ( h0 - height ) ) x ( 1 - e^( -falloff x r.y x l ) ) / ( falloff x r.y ) for l = d - s,
 *  h0 = c.y + r.y x s (plus the same for the second layer), the transmittance T = max( e^-D, 1 - maxOpacity ) and the
 *  colour = colour x T + inscattering x ( 1 - T ) + directional x lobe x ( 1 - T' ), T' the transmittance of the part
 *  beyond the start of the directional inscattering, lobe = max( r . sun, 0 )^exponent. This is the exponential height
 *  fog of Unreal with its base 2 and centimetre units turned into natural exponents per metre (density = FogDensity /
 *  1000 x 100 x ln 2, falloff = FogHeightFalloff / 1000 x 100 x ln 2). Exp2 mode: T = e^-( density x d )^2; linear:
 *  T = 1 - ( d - start ) / ( end - start ), clamped.
 *
 *  All values live in the shared parameter set "GucefSceneLook" of CExposureSubRenderState, so the states need no
 *  parameters of their own; every renderable copies them into the uniforms of its programs. A pass whose material
 *  overrides the fog with "none" (fog_override true none) does not get the state.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHeightFogSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The number of four component constants of the state in the shared parameter set */
    static const UInt32 SharedConstantCount = 8;

    /** The type name of the state and of its factory: "GucefHeightFog" */
    static const Ogre::String& GetTypeName( void );

    /** The name of a constant of the state in the shared parameter set and in the programs, 'index' below SharedConstantCount */
    static const Ogre::String& GetSharedConstantName( UInt32 index );

    /**
     *  The shared parameter set "GucefSceneLook" (CExposureSubRenderState::GetSharedParameters()) with the constants of the
     *  fog, the sun and the aerial perspective added when it lacks them (fog off, the sun straight up, no clouds, no aerial
     *  perspective). NULL without a GPU program manager.
     */
    static Ogre::GpuSharedParametersPtr GetSharedParameters( void );

    /** Writes the fog of a look into the shared set; FOGMODE_NONE switches the fog off. False without a GPU program manager */
    static bool SetSharedFog( const MATERIAL::CSceneLookDefinition::SFog& fog );

    /**
     *  Writes the sun: the unit vector towards it (up is +Y), its illuminance above the atmosphere per colour channel (lux
     *  times the colour) and the share of it that the clouds let through (1 without clouds)
     */
    static bool SetSharedSun( const Float32 direction[ 3 ], const Float32 illuminance[ 3 ], Float32 cloudTransmittance );

    /** The direction towards the sun and its illuminance of the last SetSharedSun(). False without a GPU program manager, the values are as they were */
    static bool GetSharedSun( Float32 direction[ 3 ], Float32 illuminance[ 3 ] );

    /**
     *  Writes the aerial perspective: whether it is applied, the distance in metres the table covers, the distance in
     *  metres where it starts and the scale of the view distances
     */
    static bool SetSharedAerialPerspective( bool enabled, Float32 maxDistance, Float32 startDistance, Float32 distanceScale );

    /** The four values of a constant of the shared set, for tests and tools; false when the set or the constant does not exist */
    static bool GetSharedConstant( UInt32 index, Float32 values[ 4 ] );

    /**
     *  The aerial perspective table that the passes of a material scheme sample, given to the states that are made for
     *  that scheme from now on; an empty pointer takes it away. The users of the scheme have to make the shaders of its
     *  materials again when it changes (COgreShaderTechniqueResolver::SetSchemeSubRenderStates() does).
     */
    static void SetAerialPerspectiveTexture( const Ogre::String& schemeName, const Ogre::TexturePtr& texture );

    /** The aerial perspective table of a scheme, empty when it has none */
    static Ogre::TexturePtr GetAerialPerspectiveTexture( const Ogre::String& schemeName );

    CHeightFogSubRenderState( void );

    virtual ~CHeightFogSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                          const Ogre::Pass* pass                   ,
                                          const Ogre::AutoParamDataSource* source  ,
                                          const Ogre::LightList* lightList         ) GUCEF_VIRTUAL_OVERRIDE;

    /** The texture unit of the aerial perspective table in the pass, -1 without one */
    Int32 GetAerialPerspectiveSamplerIndex( void ) const;

    private:

    Ogre::RTShader::UniformParameterPtr m_constants[ SharedConstantCount ];
    Ogre::GpuSharedParametersPtr m_sharedParameters;
    size_t m_sharedIndices[ SharedConstantCount ];
    Int32 m_aerialSamplerIndex;
    bool m_isMultiplicative;                /**< the colour of the pass is a factor on what is behind it: the fog takes it towards 1 */
    Ogre::RTShader::UniformParameterPtr m_cloudShadowConstants[ 2 ];   /**< CCloudShadowSubRenderState::SharedConstantCount: when the program reads the map */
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */
