/*
 *  pluginglueOGRE: the run time shader system sub render state that applies the exposure to the final colour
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"
#include "OgreGpuProgramParams.h"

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
 *  The sub render state "GucefExposure" of the run time shader system: multiplies the final colour (rgb, not alpha) by the
 *  float 'gucefExposure' of the shared parameter set "GucefSceneLook". Lighting is linear in every light and emissive term,
 *  so the multiply of the output equals the exposure of every term; it happens in 32 bit float before the 16 bit target
 *  so a sun of 100,000 lux does not overflow. The execution order is after the fog stage and after the height fog sub
 *  render state: FFP_PS_POST_PROCESS + 10; the multiply is placed in the fragment stage FFP_PS_FOG + 50, after the fog
 *  and before the colour transfer of the post process stage. The state has no parameters and no per pass data. The
 *  shader library is "GucefExposure.glsl" in the data of the module.
 *
 *  A program with the state draws into a linear high dynamic range target: the state defines USE_LINEAR_COLOURS and
 *  TARGET_CONSUMES_LINEAR in its vertex and fragment program and marks both as using linear colours, which is what
 *  ShaderGenerator::setTargetLinearColours( true ) does for every program, here only for the programs of the passes
 *  that have the state. Material, light and vertex colours and textures are taken as sRGB and made linear, and the
 *  output is not gamma encoded.
 *
 *  The exposure is a plain uniform of the fragment program, set for every renderable from the shared parameter set (so
 *  every render system and shader language works, also those without uniform blocks). CSceneLook writes the value of
 *  the set before its target is drawn; without a scene look it is 1.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CExposureSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefExposure" */
    static const Ogre::String& GetTypeName( void );

    /** The name of the shared parameter set that holds 'gucefExposure': "GucefSceneLook" */
    static const Ogre::String& GetSharedParameterSetName( void );

    /** The name of the exposure constant in the shared parameter set and of the uniform in the programs: "gucefExposure" */
    static const Ogre::String& GetExposureParameterName( void );

    /**
     *  The shared parameter set "GucefSceneLook" of the GPU program manager, made with the constant 'gucefExposure' (value 1)
     *  when it does not exist and given that constant when it lacks it. Other parts of the look add their constants to the
     *  same set. NULL without a GPU program manager.
     */
    static Ogre::GpuSharedParametersPtr GetSharedParameters( void );

    /** Writes 'gucefExposure' of the shared parameter set; false without a GPU program manager */
    static bool SetSharedExposure( Ogre::Real exposure );

    /** The value of 'gucefExposure' in the shared parameter set; 1 when there is no set */
    static Ogre::Real GetSharedExposure( void );

    /**
     *  Whether a pass multiplies what is behind it with its colour (scene_blend modulate: dest_colour zero, or zero src_colour).
     *  Its colour is a factor and no light: it gets no exposure, and fog takes it towards 1.
     */
    static bool IsMultiplicative( const Ogre::Pass* pass );

    CExposureSubRenderState( void );

    virtual ~CExposureSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                          const Ogre::Pass* pass                   ,
                                          const Ogre::AutoParamDataSource* source  ,
                                          const Ogre::LightList* lightList         ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    Ogre::RTShader::UniformParameterPtr m_exposure;
    Ogre::GpuSharedParametersPtr m_sharedParameters;
    size_t m_exposureIndex;
    bool m_isMultiplicative;                /**< the colour of the pass is a factor: no exposure */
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */
