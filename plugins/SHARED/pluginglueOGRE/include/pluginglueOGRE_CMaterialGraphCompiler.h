/*
 *  pluginglueOGRE: compiles the material graph (MATERIAL::CMaterialGraph) into run time shader system programs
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"
#include "OgreShaderFunction.h"
#include "OgreShaderProgram.h"

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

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
 *  Turns the nodes of a material graph into calls in a program of the run time shader system: one local per node, in the
 *  evaluation order of the output, each a call of a function of the shader library "GucefMaterialGraph.glsl" (or a
 *  built-in such as dot or a vector constructor), so the shader generator writes it for every shader language it has.
 *  The numbers are those of MATERIAL::CMaterialGraphEvaluator: the library implements the same formulas.
 *
 *  The vertex stage (CompileVertexStage) is what the transform state GUCEF_Transform (CTransformSubRenderState) runs for
 *  the outputs worldPositionOffset and positionOS. The inputs are converted to the space of the source of the graph
 *  (sourceAxes, unitsPerMetre) and the output back to the engine. What the vertex stage gives:
 *  - worldPosition (every kind: the offset is added after the graph, so noOffsets is the same position), objectPosition
 *    (pivot, as decalPosition: the translation of the world or instance matrix; boundsCenter: the centre of the bounds of the mesh in the
 *    world), objectBounds (the size in the world of the bounds of the mesh), objectRadius, objectOrientation (the local Z
 *    axis in the world), cameraPosition, cameraVector, vertexNormalWS, vertexTangentWS, vertexColor, texCoord 0..7, time
 *    (real, game, period and delta: the clock of CMaterialParameterCollectionRegistry), perInstanceRandom, perInstanceFade;
 *  - the parameters (uniforms "gucefMgParam<i>", i the index in "parameters"), the collection entries (uniforms
 *    "gucefMgCollection<i>", i the index in "collections", values from the registry), the time (uniform "gucefMgTime":
 *    x real seconds, y game seconds, z game seconds of the last frame);
 *  - every math, vector and intrinsic op that the vertex stage may use, 'transform' included, and sample2d / sampleCube
 *    with an explicit level from a texture unit of the pass named after the texture (the vertex program samples it);
 *  - not: custom with code that CMaterialGraphCustomCode cannot read, and the inputs that
 *    the transform state does not have (exposure, viewSize, sunDirection, sunIlluminance, lightVector,
 *    particleColor, particleRandom, dynamicParameter): a graph that needs one is refused with a problem that names it.
 *
 *  The pixel stage (CompilePixelStage) is what the material graph state GucefMaterialGraph (CMaterialGraphSubRenderState)
 *  runs for the surface outputs of EPixelOutput. It has every input and op of the vertex stage (the values interpolated
 *  from the vertices, the object to world matrix passed on from the vertex program) and in addition: twoSidedSign, ddx,
 *  ddy, screenPosition (the pixel position input of the fragment and the size of the viewport; the origin at the lower left
 *  corner of the viewport whatever the flipping of the render target), dither (the 4 x 4 thresholds of the Dither node of
 *  Shader Graph at the pixel position), viewSize, sample2d with the mip modes default, bias, level and grad, sampleCube
 *  with default and level. Not (refused with a problem that names it): the shading models and the outputs that the lighting state GucefPbrLighting does not have
 *  (it has defaultLit, unlit, subsurface, twoSidedFoliage and cloth), anisotropy with a model other than defaultLit or
 *  unlit, the translucency lighting modes other than surfacePerPixel of a lit translucent graph, the inputs of later work
 *  (the light function), the scene textures 4 to 6 of sceneTexture (the values of the materials of the scene: no pass keeps them), the refraction modes other than indexOfRefraction, worldPosition kind noOffsets in a graph with
 *  a worldPositionOffset, ditherOpacityMask, and custom with code that CMaterialGraphCustomCode cannot read.
 *
 *  The inputs of both stages that come from the scene: viewSize, exposure (the scale the program multiplies its colour with, 1 for a program without
 *  the exposure state), sunDirection, sunIlluminance and lightVector (CHeightFogSubRenderState::SetSharedSun()), dynamicParameter (the custom
 *  parameter CTransformSubRenderState::DynamicParameterIndex + group of the renderable, 0 without it), particleColor (the colour of the vertices, where
 *  the billboards of a particle system have it) and particleRandom (the number of the instance: that of a particle that is drawn as an instance; the
 *  billboards of Ogre have none, theirs is 0). textureSize is the size of the largest level.
 *
 *  pixelNormalWS is the normal of the output 'normal'; the nodes that lead to that output get the normal of the vertex, as in a graph without
 *  the output. reflectionVectorWS and a fresnel without a normal operand take the same normal. pom marches through the height texture from the
 *  surface of the vertices; its shadow is that of the sun.
 *
 *  A graph of the domain decal is the surface of a CDecalObject: it needs a blend that is not opaque or masked, its opacity is multiplied by the alpha of
 *  the vertices, which holds the fades of the decal, and decalPosition is the place of the node of the decal.
 *
 *  The terrain layer stage (CompileTerrainLayer) is what the terrain surface state GupTerrainSurface (CGupTerrainSurface)
 *  runs per layer whose definition names a graph: the pixel stage of the graph gives the surface of the layer, which the
 *  terrain blends with the other layers by its blend rules. Several layers compile into one program: the locals and the
 *  uniforms of the parameters and collection entries of each get a prefix of their own. Its inputs are those of the
 *  pixel stage that a terrain has: worldPosition, objectPosition / objectToWorld (the world matrix of the terrain),
 *  vertexNormalWS (the normal of the terrain normal map), vertexTangentWS (the tangent of the terrain grid: +X made
 *  orthogonal to the normal), twoSidedSign, cameraPosition, cameraVector, time, and texCoord 0 (the coordinates of the
 *  layer pictures: GUP_layerUV, the repeat, offset and rotation of the layer), 1 (the position in the local space of the
 *  terrain grid, metres, x and z) and 2 (the texture coordinate of the page, 0 .. 1). Its outputs: baseColor, metallic,
 *  roughness, ambientOcclusion, normal (tangent space: in the frame of the terrain grid, tangent +X, bitangent +Z; or
 *  world space) and layerHeight (TERRAIN_LAYER_OUTPUT_HEIGHT). Refused with a problem that names it: the other outputs
 *  (the terrain has no emissive, opacity or subsurface surface, and its lighting has the reflectance of specular 0.5),
 *  a shading model other than defaultLit, and the inputs a terrain does not have (vertexColor, objectBounds,
 *  objectRadius, perInstanceRandom, perInstanceFade, texCoord 3 .. 7), besides what the pixel stage refuses.
 *
 *  The scene textures: pixelDepth (the depth along the view axis of the pixel), sceneDepth (the depth of the opaque scene at a
 *  position of the viewport, y up, default the pixel), sceneColor (its colour), sceneTexture (id 0 colour with alpha 1, id 1 depth in
 *  metres in the red channel, id 2 the normal in the world and the axes of the source, id 3 in the red channel the ambient occlusion as the effect of the scene look darkens
 *  the picture, 1 without the effect: both are made from the depth, the occlusion without the blur of the effect) and depthFade (opacity * saturate( ( sceneDepth - pixelDepth ) / distance )) read the targets of
 *  CSceneTextureCompositor through the texture units "scene:colour" and "scene:depth" of the pass (GetPixelStageNeeds() gives the
 *  bits of ESceneTexture the graph needs; CMaterialGraphSubRenderState adds the units). The depths are scaled by unitsPerMetre.
 *  The output 'refraction' (a graph with the blend translucent and the refraction mode indexOfRefraction) is the index of refraction of
 *  the medium behind the surface: CMaterialGraphSubRenderState shows the opaque scene along the ray of Snell's law at the normal of
 *  the surface, followed to the depth of the scene at the pixel, blended with the lit colour by the opacity (SURFACE_OUTPUT_REFRACTION).
 *
 *  CompileToText() writes the calls as text, one per line, without a shader generator: for checks without a GPU.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CMaterialGraphCompiler
{
    public:

    /** The values that the transform state hands to the vertex stage, in the axes of the engine and metres */
    enum EVertexInput
    {
        VERTEX_INPUT_WORLD_POSITION = 0,    /**< float4: the vertex in the world, after skinning and instancing */
        VERTEX_INPUT_OBJECT_TO_WORLD,       /**< mat4: the world matrix, the instance matrix when instanced */
        VERTEX_INPUT_NORMAL_WS,             /**< float3: the vertex normal in the world */
        VERTEX_INPUT_TANGENT_WS,            /**< float3: the vertex tangent in the world */
        VERTEX_INPUT_INSTANCE_RANDOM,       /**< float: a stable number in [0, 1) per instance */
        VERTEX_INPUT_INSTANCE_FADE,         /**< float: the fade of the visible range */
        VERTEX_INPUT_OBJECT_BOUNDS,         /**< float4: the centre of the bounds of the mesh (xyz, mesh space) and the radius (w) */
        VERTEX_INPUT_OBJECT_SIZE,           /**< float4: the size of the bounds of the mesh (xyz, mesh space) */

        VERTEX_INPUT_COUNT
    };

    /** The vertex outputs: both are float3 in the axes of the engine, in metres */
    enum EVertexOutput
    {
        VERTEX_OUTPUT_WORLD_POSITION_OFFSET = 0,
        VERTEX_OUTPUT_POSITION_OS
    };

    /**
     *  The values that the material graph state hands to the pixel stage, in the axes of the engine and metres: the first
     *  eight are those of the vertex stage, interpolated (the matrix and the bounds are the same for every pixel of an object)
     */
    enum EPixelInput
    {
        PIXEL_INPUT_WORLD_POSITION = VERTEX_INPUT_WORLD_POSITION,   /**< float4 */
        PIXEL_INPUT_OBJECT_TO_WORLD = VERTEX_INPUT_OBJECT_TO_WORLD, /**< mat4 */
        PIXEL_INPUT_NORMAL_WS = VERTEX_INPUT_NORMAL_WS,             /**< float3, not normalised */
        PIXEL_INPUT_TANGENT_WS = VERTEX_INPUT_TANGENT_WS,           /**< float3, not normalised */
        PIXEL_INPUT_INSTANCE_RANDOM = VERTEX_INPUT_INSTANCE_RANDOM,
        PIXEL_INPUT_INSTANCE_FADE = VERTEX_INPUT_INSTANCE_FADE,
        PIXEL_INPUT_OBJECT_BOUNDS = VERTEX_INPUT_OBJECT_BOUNDS,
        PIXEL_INPUT_OBJECT_SIZE = VERTEX_INPUT_OBJECT_SIZE,
        PIXEL_INPUT_TWO_SIDED_SIGN = VERTEX_INPUT_COUNT,            /**< float: 1 for a front face, -1 for a back face */
        PIXEL_INPUT_VERTEX_COLOUR,                                  /**< float4 */
        PIXEL_INPUT_TEXCOORD0,                                      /**< float2, sets 0 .. 7 follow */
        PIXEL_INPUT_FRAG_COORD = PIXEL_INPUT_TEXCOORD0 + 8,         /**< float4: the position of the fragment in pixels, the centre of the pixel (gl_FragCoord, SV_Position) */
        PIXEL_INPUT_TANGENT_FRAME,                                  /**< float4: the vertex tangent in the world and the sign of the bitangent, cross( normal, tangent ) * w */

        PIXEL_INPUT_COUNT
    };

    /** The surface outputs of the pixel stage that the lighting state GucefPbrLighting reads */
    enum EPixelOutput
    {
        PIXEL_OUTPUT_BASE_COLOR = 0,        /**< float3, default 0 */
        PIXEL_OUTPUT_METALLIC,              /**< float, default 0 */
        PIXEL_OUTPUT_SPECULAR,              /**< float, default 0.5 (a reflectance of 0.04) */
        PIXEL_OUTPUT_ROUGHNESS,             /**< float, default 0.5 */
        PIXEL_OUTPUT_EMISSIVE,              /**< float3, default 0 */
        PIXEL_OUTPUT_OPACITY,               /**< float, default 1 */
        PIXEL_OUTPUT_OPACITY_MASK,          /**< float, default 1 */
        PIXEL_OUTPUT_NORMAL,                /**< float3: tangent space when tangentSpaceNormal, else world space; default (0, 0, 1) / the vertex normal */
        PIXEL_OUTPUT_AMBIENT_OCCLUSION,     /**< float, default 1 */
        PIXEL_OUTPUT_SUBSURFACE_COLOR,      /**< float3, default (1, 1, 1): the subsurface colour, the fuzz colour of cloth */
        PIXEL_OUTPUT_CUSTOM_DATA0,          /**< float, default 1: the amount of cloth of the cloth model */
        PIXEL_OUTPUT_ANISOTROPY,            /**< float, default 0: -1 .. 1, the anisotropy of the specular lobe of defaultLit */
        PIXEL_OUTPUT_TANGENT,               /**< float3: the direction of the anisotropy; tangent space when tangentSpaceNormal, else world space; default (1, 0, 0) / the vertex tangent */
        PIXEL_OUTPUT_CLEAR_COAT,            /**< float, default 1: the strength of the clear coat layer of the model clearCoat */
        PIXEL_OUTPUT_CLEAR_COAT_ROUGHNESS,  /**< float, default 0: the perceptual roughness of the clear coat layer */
        PIXEL_OUTPUT_THICKNESS,             /**< float, default 1: 0 .. 1, the thickness of the thin transmission of the model subsurfaceProfile, mapped onto the thickness range of the profile */

        PIXEL_OUTPUT_COUNT
    };

    /** The output index of the refraction output of a surface graph, after the EPixelOutput outputs: float, the index of refraction of the medium behind the surface */
    enum ESurfaceOutput
    {
        SURFACE_OUTPUT_REFRACTION = PIXEL_OUTPUT_COUNT
    };

    /** The scene textures that the pixel stage reads (bits), which CSceneTextureCompositor makes: the colour of the opaque scene and its depth */
    enum ESceneTexture
    {
        SCENE_TEXTURE_COLOUR = 1,
        SCENE_TEXTURE_DEPTH = 2
    };

    /** The name of the texture unit of the pass that holds a scene texture ("scene:colour", "scene:depth") */
    static const char* GetSceneTextureUnitName( ESceneTexture texture );

    /** The output index of the layerHeight output of a terrain layer graph (CompileTerrainLayer), after the EPixelOutput outputs */
    enum ETerrainLayerOutput
    {
        TERRAIN_LAYER_OUTPUT_HEIGHT = PIXEL_OUTPUT_COUNT
    };

    typedef GUCEF::map< Int32, Ogre::RTShader::ParameterPtr > TInputMap;
    typedef GUCEF::map< Int32, Ogre::RTShader::ParameterPtr > TOutputMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TTextureUnitMap;

    /** Whether the graph has the output refraction (SURFACE_OUTPUT_REFRACTION) */
    static bool HasSurfaceRefraction( const MATERIAL::CMaterialGraph& graph );

    /** The name of the output in the graph */
    static const char* GetVertexOutputName( EVertexOutput output );

    /** The name of the output in the graph, its width and its value when the graph does not have it */
    static const char* GetPixelOutputName( EPixelOutput output );
    static UInt32 GetPixelOutputWidth( EPixelOutput output );
    static void GetPixelOutputDefault( EPixelOutput output, Float32 value[ 4 ] );

    /** Whether the graph has the output; CompilePixelStage gives an output the graph does not have its default */
    static bool HasPixelOutput( const MATERIAL::CMaterialGraph& graph, EPixelOutput output );

    /** The name of the uniform of a parameter (its index in "parameters"), of an entry of "collections" and of the time */
    static Ogre::String GetParameterUniformName( UInt32 parameterIndex );
    static Ogre::String GetCollectionUniformName( UInt32 collectionIndex );
    static const Ogre::String& GetTimeUniformName( void );

    /** The names of the uniforms of the inputs of the scene */
    static const Ogre::String& GetExposureUniformName( void );
    static const Ogre::String& GetSunUniformName( void );
    static const Ogre::String& GetSunIlluminanceUniformName( void );
    static const Ogre::String& GetSceneOcclusionUniformName( void );

    /** The groups of dynamicParameter and the name of the uniform of one */
    static const UInt32 DynamicParameterCount = 4;
    static Ogre::String GetDynamicParameterUniformName( UInt32 group );

    /**
     *  Checks that the vertex stage can compile the output and gives the inputs it needs: a bit (1 << EVertexInput) per
     *  input, and the names of the textures it samples. False with a problem for an op the vertex stage does not have.
     *  A graph without the output needs nothing (true, mask 0).
     */
    static bool GetVertexStageNeeds( const MATERIAL::CMaterialGraph& graph   ,
                                     EVertexOutput output                    ,
                                     UInt32& inputMask                       ,
                                     CORE::CString::StringSet& textures      ,
                                     CORE::CString& problem                  );

    /**
     *  Adds the calls of the output to 'stage' of the main function of the vertex program: 'out' (a float3 local) gets the
     *  output in the axes of the engine, in metres. 'inputs' holds every input GetVertexStageNeeds() named, 'textureUnits'
     *  the unit of every texture it named. 'localPrefix' starts the names of the locals, so two outputs compile into one
     *  program. The uniforms of the parameters, collections and time are made in the program (see the class comment).
     */
    static bool CompileVertexStage( const MATERIAL::CMaterialGraph& graph      ,
                                    EVertexOutput output                       ,
                                    Ogre::RTShader::Program& vsProgram         ,
                                    Ogre::RTShader::Function& vsMain           ,
                                    int stage                                  ,
                                    const TInputMap& inputs                    ,
                                    const TTextureUnitMap& textureUnits        ,
                                    const Ogre::String& localPrefix            ,
                                    Ogre::RTShader::ParameterPtr out           ,
                                    CORE::CString& problem                     );

    /**
     *  Checks that the pixel stage can compile the graph: its shading model is one of the lighting state (defaultLit, unlit,
     *  subsurface, twoSidedFoliage, cloth), it has no output of another model and every node of the surface outputs is one the pixel stage has. Gives the inputs it needs (a bit
     *  (1 << EPixelInput) per input) and the names of the textures it samples. False with a problem that names what it refuses.
     */
    static bool GetPixelStageNeeds( const MATERIAL::CMaterialGraph& graph   ,
                                    UInt32& inputMask                       ,
                                    CORE::CString::StringSet& textures      ,
                                    CORE::CString& problem                  ,
                                    UInt32* sceneTextures = GUCEF_NULL      );

    /**
     *  Adds the calls of every surface output to 'stage' of the main function of the pixel program: 'outputs' holds a local
     *  of the width of GetPixelOutputWidth() per EPixelOutput; an output the graph does not have gets its default. 'inputs'
     *  holds every input GetPixelStageNeeds() named, 'textureUnits' the unit of every texture it named.
     */
    static bool CompilePixelStage( const MATERIAL::CMaterialGraph& graph      ,
                                   Ogre::RTShader::Program& psProgram         ,
                                   Ogre::RTShader::Function& psMain           ,
                                   int stage                                  ,
                                   const TInputMap& inputs                    ,
                                   const TTextureUnitMap& textureUnits        ,
                                   const TOutputMap& outputs                  ,
                                   CORE::CString& problem                     );

    /**
     *  Checks that the terrain layer stage can compile the graph (see the class comment) and gives the inputs it needs (a bit
     *  (1 << EPixelInput) per input) and the names of the textures it samples. False with a problem that names what it refuses.
     */
    static bool GetTerrainLayerNeeds( const MATERIAL::CMaterialGraph& graph   ,
                                      UInt32& inputMask                       ,
                                      CORE::CString::StringSet& textures      ,
                                      CORE::CString& problem                  );

    /**
     *  Adds the calls of the surface of a terrain layer to 'stage' of the main function of the pixel program: 'outputs' holds
     *  a local for PIXEL_OUTPUT_BASE_COLOR, METALLIC, ROUGHNESS, AMBIENT_OCCLUSION and NORMAL (an output the graph does not
     *  have gets its default) and, when the graph has the output layerHeight, for TERRAIN_LAYER_OUTPUT_HEIGHT. 'localPrefix'
     *  starts the names of the locals, 'uniformPrefix' those of the uniforms of the parameters and collection entries
     *  (CMaterialGraphUniforms::Resolve takes the same prefix), so several layers compile into one program.
     */
    static bool CompileTerrainLayer( const MATERIAL::CMaterialGraph& graph      ,
                                     Ogre::RTShader::Program& psProgram         ,
                                     Ogre::RTShader::Function& psMain           ,
                                     int stage                                  ,
                                     const TInputMap& inputs                    ,
                                     const TTextureUnitMap& textureUnits        ,
                                     const TOutputMap& outputs                  ,
                                     const Ogre::String& localPrefix            ,
                                     const Ogre::String& uniformPrefix          ,
                                     CORE::CString& problem                     );

    /** The calls of the vertex outputs or of the surface outputs of the pixel stage as text, one per line */
    static bool CompileToText( const MATERIAL::CMaterialGraph& graph   ,
                               MATERIAL::CMaterialGraph::EStage stage  ,
                               CORE::CString& text                     ,
                               CORE::CString& problem                  );

    private:

    CMaterialGraphCompiler( void );
    ~CMaterialGraphCompiler();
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */
