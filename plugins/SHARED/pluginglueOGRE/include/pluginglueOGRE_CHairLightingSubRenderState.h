/*
 *  pluginglueOGRE: The hair lighting sub render state: the shading of hair strands as a run time shader system sub render state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"
#include "OgreShaderFunctionAtom.h"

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
 *  Lights the strands of a groom as hair fibres. It replaces the lighting of the pass (execution order of the lighting state) and
 *  reads the vertex layout of CHairRibbonSubRenderState: the vertex normal is the unit tangent of the strand (root to tip) and the
 *  texture coordinate set CHairRibbonSubRenderState::TEXCOORD_COLOUR holds the colour of the point. The base colour of the hair is the
 *  diffuse colour of the pass times the colour of the stages before it (the texture units) times the colour of the point; the
 *  alpha is that of the diffuse colour of the pass times that of the stages before.
 *
 *  Models (GucefHairLighting.glsl has the formulas):
 *  - marschner: the hair model of Unreal Engine (Karis, "Physically Based Hair Shading in Unreal", 2016): the R, TT and TRT lobes of
 *    Marschner et al. 2003 and a multiple scattering diffuse term. 'specular' scales R, 'backlit' scales TT, 'scatter' the diffuse
 *    term, 'shift' is the tilt of the cuticle scales in radians, 'roughness' gives the widths of the lobes.
 *  - kajiyaKay: Kajiya and Kay 1989 with the two shifted highlights of Scheuermann 2004: a white one scaled by 'specular' and one tinted
 *    by the base colour, the exponent from 'roughness' (2 / roughness^2 - 2), the diffuse scaled by 'scatter'; 'backlit' is not used.
 *  The lights are those of the pass (directional, point, spot and their shadow factors, the ambient light, as the lighting of
 *  Ogre takes them) and the rect (area) lights: the light of a rect on a fibre is the integral of the per direction function of the
 *  model over the solid angle of the rect times its radiance, evaluated by the midpoint rule with a grid whose spacing seen from the
 *  fibre is at most 0.75 times the width of the narrowest lobe of the model, at most 32 x 32 samples (the error bound is in
 *  data/GucefHairLighting.glsl: 0.6 % of the integral of a lobe cut by an edge of the rect while the cap of samples is not reached).
 *  The shadow factor of a light is blended with 1 by the shadow density of
 *  the renderable (CHairRibbonSubRenderState::GetShadowDensityCustomIndex()): lerp( 1, factor, density).
 *
 *  Parameters (setParameter, script "gucef_hair_lighting <name> <value> ..."): "model" (marschner or kajiyaKay, default marschner),
 *  "roughness" (0.001 to 1, default 0.3), "specular" (0 and up, default 0.5), "scatter" (0 and up, default 1), "backlit" (0 and up,
 *  default 0), "shift" (-0.5 to 0.5, default 0.035).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CHairLightingSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    enum EHairModel
    {
        HAIR_MODEL_MARSCHNER = 0,       /**< the value of GUCEF_HAIR_MODEL_MARSCHNER in data/GucefHairLighting.glsl */
        HAIR_MODEL_KAJIYA_KAY           /**< GUCEF_HAIR_MODEL_KAJIYA_KAY */
    };

    /** The type of the state: "GucefHairLighting" */
    static const Ogre::String& GetTypeName( void );

    /** The name of a model as the script writes it: "marschner", "kajiyaKay" */
    static const char* GetModelName( EHairModel model );

    /** The model of a name; false for a name of no model */
    static bool ParseModel( const Ogre::String& name, EHairModel& model );

    CHairLightingSubRenderState( void );

    virtual ~CHairLightingSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The vertex stage part of the hair lighting that every state that lights hair shares: the colour of the point of the strand
     *  (the vertex layout of CHairRibbonSubRenderState) goes to the pixel program. Returns the colour (float4) as the pixel program
     *  reads it, NULL when the program set has none of the ingredients.
     */
    static Ogre::RTShader::ParameterPtr AddPointColour( Ogre::RTShader::ProgramSet& programSet );

    /**
     *  The pixel stage part: the light loop (all lights of the pass, rect lights when 'isUsingAreaLights') and the ambient light,
     *  added to 'outDiffuse' in the stage FFP_PS_PBR_LIGHTING_END, for the hair of the base colour 'baseColour' (float3). 'params0' holds
     *  ( roughness, specular, scatter, backlit ) and 'params1' ( shift, 0, 0, 0 ) as float4 operands, 'occlusion' the ambient occlusion
     *  (float) that scales the ambient light. 'viewTangent' is the tangent of the strand in the view space and 'viewPos' the position in
     *  the view space, both as the pixel program reads them. Adds the preprocessor define LIGHT_COUNT and the dependency of the
     *  library to the pixel program.
     */
    static bool AddLights( Ogre::RTShader::ProgramSet& programSet, UInt32 lightCount, bool isUsingAreaLights, EHairModel model,
                           const Ogre::RTShader::ParameterPtr& viewTangent, const Ogre::RTShader::ParameterPtr& viewPos,
                           const Ogre::RTShader::ParameterPtr& baseColour, const Ogre::RTShader::Operand& params0, const Ogre::RTShader::Operand& params1,
                           const Ogre::RTShader::Operand& occlusion, const Ogre::RTShader::ParameterPtr& outDiffuse );

    EHairModel GetModel( void ) const;
    Float32 GetRoughness( void ) const;
    Float32 GetSpecular( void ) const;
    Float32 GetScatter( void ) const;
    Float32 GetBacklit( void ) const;
    Float32 GetShift( void ) const;

    /** The setters refuse a value outside the range of the parameter and return false then */
    void SetModel( EHairModel model );
    bool SetRoughness( Float32 roughness );
    bool SetSpecular( Float32 specular );
    bool SetScatter( Float32 scatter );
    bool SetBacklit( Float32 backlit );
    bool SetShift( Float32 shift );

    private:

    CHairLightingSubRenderState( const CHairLightingSubRenderState& src );
    CHairLightingSubRenderState& operator=( const CHairLightingSubRenderState& src );

    EHairModel m_model;
    Float32 m_roughness;
    Float32 m_specular;
    Float32 m_scatter;
    Float32 m_backlit;
    Float32 m_shift;
    UInt32 m_lightCount;
    bool m_isUsingAreaLights;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H ? */
