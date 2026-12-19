/*
 *  pluginglueOGRE: the pixel stage of a material graph as a run time shader system sub render state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#include "pluginglueOGRE_CMaterialGraphUniforms.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H ? */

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
 *  Sub render state "GucefMaterialGraph": runs the pixel stage of a material graph of CMaterialGraphLibrary
 *  (CMaterialGraphCompiler::CompilePixelStage) and leaves the surface in named locals of the pixel program for the
 *  lighting state GucefPbrLighting (CPbrLightingSubRenderState): GetSurfaceName() per CMaterialGraphCompiler::EPixelOutput
 *  and GetSurfaceNormalName() (the normal of the surface in the view, after the normal output and the side of the face),
 *  with the output anisotropy also GetSurfaceTangentName() and GetSurfaceBitangentName().
 *
 *  It has the execution order of the texturing of the shader generator, which it replaces: the textures of the pass are
 *  sampled by the graph, a texture of the graph from the texture unit of the pass with its name. The vertex stage of the
 *  graph and the transform are those of GUCEF_Transform (gucef_transform graph "<same graph>"), whose published locals
 *  (world position, object to world and normal matrices, instance values) this state passes on to the pixel program.
 *  A masked graph (blend "masked") discards the pixels whose opacityMask is below opacityMaskClip.
 *
 *  Script (in rtshader_system):
 *      gucef_material_graph "<graph resource>"
 *      gucef_material_param <name> <v0> [v1 v2 v3]     a value of a parameter of the graph for this material
 *      gucef_material_view <output>                    buffer view: the pixel shows a surface output as colour (an
 *                                                      output name of the graph, or worldNormal: the normal of the
 *                                                      surface in the world as n * 0.5 + 0.5) instead of the lit colour
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CMaterialGraphSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    typedef CMaterialGraphUniforms::TFloatVector TFloatVector;
    typedef CMaterialGraphUniforms::TGraphParameterMap TGraphParameterMap;

    /** The type of the state: "GucefMaterialGraph" */
    static const Ogre::String& GetTypeName( void );

    /** The name of the pixel program local of a surface output: "gSurf" + the output name ("gSurfBaseColor", ...) */
    static Ogre::String GetSurfaceName( CMaterialGraphCompiler::EPixelOutput output );

    /** The name of the pixel program local with the normal of the surface in the view: "gSurfNormalV" */
    static const Ogre::String& GetSurfaceNormalName( void );

    /**
     *  The names of the pixel program locals with the frame of the anisotropy in the view, made when the graph has the
     *  output anisotropy: "gSurfTangentV" the tangent output through the frame of the vertex (Filament's anisotropicT),
     *  "gSurfBitangentV" = normalize( cross( vertex normal of the face, gSurfTangentV ) ) (Filament's anisotropicB)
     */
    static const Ogre::String& GetSurfaceTangentName( void );
    static const Ogre::String& GetSurfaceBitangentName( void );

    /**
     *  The stage of the pixel program at which the state makes the normal of the surface (GetSurfaceNormalName()) and the
     *  frame of the anisotropy: FFP_PS_SAMPLING + 2. The outputs are made at FFP_PS_SAMPLING, so a state may change the
     *  surface outputs at FFP_PS_SAMPLING + 1 (the normal scale of GucefPbrLighting)
     */
    static int GetSurfaceNormalStage( void );

    /** The view value of an output name or worldNormal (GUCEF_MG_SurfaceView in GucefMaterialGraph.glsl); -1 when unknown */
    static Int32 GetViewIndex( const Ogre::String& view );

    CMaterialGraphSubRenderState( void );

    virtual ~CMaterialGraphSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    /** "graph" the graph resource, "param" "<name>=<v0> [v1 v2 v3]", "view" an output name or worldNormal */
    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* pass, const Ogre::AutoParamDataSource* source, const Ogre::LightList* lightList ) GUCEF_VIRTUAL_OVERRIDE;

    const Ogre::String& GetGraph( void ) const;

    const TGraphParameterMap& GetGraphParameters( void ) const;

    const Ogre::String& GetView( void ) const;

    /** Whether the graph of the state is loaded and its pixel stage can compile (set by preAddToRenderState) */
    bool IsGraphLoaded( void ) const;

    /** The loaded graph; NULL when IsGraphLoaded() is false */
    const MATERIAL::CMaterialGraph* GetGraphObject( void ) const;

    /** Whether the programs of the last render state that used this state run the graph */
    bool IsGraphApplied( void ) const;

    private:

    bool CreateVertexPart( Ogre::RTShader::ProgramSet& programSet, UInt32 needs, CMaterialGraphCompiler::TInputMap& inputs );

    /** The refraction: the colour of the pass is blended by its opacity over the opaque scene behind the surface (see CMaterialGraphCompiler) */
    bool ComposeRefraction( Ogre::RTShader::Program& psProgram, Ogre::RTShader::Function& psMain, const CMaterialGraphCompiler::TInputMap& inputs,
                            Ogre::RTShader::ParameterPtr refraction, Ogre::RTShader::UniformParameterPtr targetFlipped );

    CMaterialGraphSubRenderState( const CMaterialGraphSubRenderState& src );
    CMaterialGraphSubRenderState& operator=( const CMaterialGraphSubRenderState& src );

    Ogre::String m_graph;
    TGraphParameterMap m_graphParameters;
    Ogre::String m_view;
    const MATERIAL::CMaterialGraph* m_graphObject;
    CMaterialGraphCompiler::TTextureUnitMap m_textureUnits;
    CMaterialGraphUniforms m_graphUniforms;
    bool m_isGraphApplied;
    bool m_hasExposure;                                 /**< whether the exposure of the scene look is applied to the colour of the pass */
    Ogre::RTShader::UniformParameterPtr m_exposureUniform;  /**< the exposure that a read of the scene colour takes out */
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H ? */
