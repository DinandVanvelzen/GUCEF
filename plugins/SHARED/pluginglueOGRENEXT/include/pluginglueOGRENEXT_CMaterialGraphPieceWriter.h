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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlmsPbsPrerequisites.h>

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#include "gucefMATERIAL_CMaterialGraphStagePlan.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextMaterialExtension;

/**
 *  Writes a material graph as text for the PBS of GUCEF: one statement per node, for the vertex shader (world position offset, position and UV
 *  sets), the pixel shader (the surface) and the pixel shader of the shadow maps (the opacity mask of a masked material). The text is in
 *  the macro language of OgreNext, so it is the same for all shading languages. The pieces of the library that it goes into are
 *  GucefGraph_piece_all.any, GucefGraph_piece_vs.any and GucefGraph_piece_ps.any.
 *
 *  Equal graphs give equal text, and materials with equal text share their shaders: parameters, collection entries and the sizes
 *  of textures are in the parameter buffer, not in the text.
 *
 *  A graph is written as a whole or not at all. GetRefusedNodes() has the nodes that cannot be written:
 *  - dynamicParameter with another group than 0 to 3;
 *  - custom with code that MATERIAL::CMaterialGraphCustomCode cannot read;
 *  - the opaque scene (sceneDepth, sceneColor, sceneTexture, depthFade) in a material that is drawn with it, in shadow maps, in layers and
 *    in the vertex outputs, and sceneTexture with another id than 0 to 6;
 *  - more than MaxTextures textures or MaxMaskTextures in the opacity mask.
 *  GetIgnoredOutputs() has the outputs, and "shadingModel" and "ditherOpacityMask", that the material has and the surface does not: the graph
 *  is written without them.
 *
 *  The opaque scene is that of COgreNextScreenSpace: the material has the property gucef_graph_reads_scene, and its objects belong into a render queue from 200
 *  on. In a pass without it there is nothing behind the surface: the depth is a million metres, the colour black, the normal towards the camera, the occlusion 1 and the surface black, rough and no metal, with a normal along z. The normal is
 *  that of the triangles, worked out from the depth. The textures 4 to 6, the materials of the scene, ask for a pass that draws them: the material has the
 *  property gucef_graph_reads_surface too. The output 'refraction' reads it
 *  too: a translucent material with the refraction mode indexOfRefraction shows what is behind it along the refracted ray. The bounds of an object are those of its
 *  mesh.
 *
 *  The first cube has the slot of the environment map of the datablock, so its material has the reflections of the scene. The other cubes, and those of the
 *  opacity mask and of the vertex outputs, have slots of their own with the six faces as the slices of an array (CGraphMaterialBinding makes it), where a filter
 *  does not reach over the edge of a face. The textures of the vertex outputs are bound in shadow maps too. lightVector is the direction to the sun of
 *  COgreNextGraphPassData, the light of the first importance.
 *
 *  particleColor is the colour of the vertices, which a billboard has, particleRandom the third component of the first UV set (Ogre::v1::BillboardSet::setShadedVertices(), the
 *  renderer gucef_sprite_sheet), 0 for a mesh without it, and dynamicParameter the four user values from 4 * group on of the record of the object (COgreNextObjectData::SetUserValue()). The normal of
 *  a particle goes to the viewer.
 *
 *  A graph of the domain decal is written as a surface, for an object that lies on another one. decalPosition is the position of the object. The decals that OgreNext
 *  projects have no shader of their own: the cooker makes their pictures from the graph.
 *
 *  The shading models are defaultLit, unlit, clearCoat, subsurface, twoSidedFoliage, cloth, subsurfaceProfile and hair; another one is drawn as
 *  defaultLit. The outputs that belong to them:
 *  - defaultLit: anisotropy, with 'tangent' as the direction in the surface (without it the tangent of the mesh);
 *  - subsurface, twoSidedFoliage: subsurfaceColor, and for subsurface the opacity;
 *  - cloth: subsurfaceColor is the colour of the fuzz and customData0 how much of it there is;
 *  - subsurfaceProfile: thickness. The values of the profile are behind those of the graph (GetProfileOffset());
 *  - hair: 'metallic' is the scatter, customData0 the light that comes through from behind, 'tangent' the direction from the root to the tip
 *    (without it the direction of V on the surface).
 *
 *  A layer of a terrain is written with WriteLayer(). Its text is a block that reads the inputs of the pixel shader and sets a variable
 *  'gucefLayer' of the type GucefLayerSurface, so a shader has the text of each of its layers one behind the other. The textures of the layer are
 *  what the shader defines as gucefLayerTexture<n>, gucefLayerSampler<n> and gucefLayerSlice<n>, an array each: a texture
 *  of the kind 2dArray has its slices from gucefLayerSlice<n> on, and a cube its six faces (CGraphMaterialBinding::GetFaces()). gucefParameterOffset is a variable that the frame of
 *  the graph declares: the shader sets it to the values of the layer before its text.
 *
 *  pixelNormalWS and reflectionVectorWS take the normal of the vertex. The self shadowing of 'pom' is that of the sun
 *  (COgreNextGraphPassData). An opacity mask that reads a normal takes that of the triangle in shadow maps.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CMaterialGraphPieceWriter
{
    public:

    static const UInt32 MaxTextures = 14;
    static const UInt32 MaxMaskTextures = 6;
    static const UInt32 MaxTexturesWithoutTangents = 9;     /**< the slots behind them are those of normal maps, which the stock HLMS takes only with a mesh that has tangents */

    typedef GUCEF::vector< CORE::CString > TNameVector;

    CMaterialGraphPieceWriter( void );

    ~CMaterialGraphPieceWriter();

    /** Writes the text of a plan. False with the reason when there is something that cannot be written */
    bool Write( const MATERIAL::CMaterialGraphStagePlan& plan, CORE::CString& problem );

    /** Writes the text of a plan as a layer of a terrain, see the class: GetPixelText() is the block then. A layer has the outputs baseColor,
     *  metallic, specular, roughness, emissive, normal, ambientOcclusion and layerHeight; the others are among GetIgnoredOutputs() */
    bool WriteLayer( const MATERIAL::CMaterialGraphStagePlan& plan, CORE::CString& problem );

    /** Puts the pieces and the properties of the last Write() into an extension. After WriteLayer() these are the properties for the
     *  inputs of the layer, and the piece GucefGraph_ps_code with the layers in it is that of the caller */
    void AddTo( COgreNextMaterialExtension& extension ) const;

    /** Each as "node <id> (<op>): <reason>" */
    const TNameVector& GetRefusedNodes( void ) const;

    const TNameVector& GetIgnoredOutputs( void ) const;

    const CORE::CString& GetVertexText( void ) const;

    const CORE::CString& GetPixelText( void ) const;

    /** The text for shadow maps, empty for a material without a mask */
    const CORE::CString& GetCasterText( void ) const;

    /** The slot of the datablock for the texture 'index' of the plan */
    static Ogre::PbsTextureTypes GetTextureSlot( const MATERIAL::CMaterialGraphStagePlan& plan, UInt32 index );

    /** Whether a texture is the cube in the slot of the environment map; the other cubes have an array with their six faces in the slot */
    static bool IsCubeInCubeSlot( const MATERIAL::CMaterialGraphStagePlan& plan, UInt32 index );

    /** The vertex shader samples textures: the datablock has to say so (COgreNextHlmsPbs::SetHasVertexTextures()) */
    bool HasVertexTextures( void ) const;

    /** The size of the values of a material in the parameter buffer in float4 values: the block of the plan and behind it the sizes of the textures */
    UInt32 GetValueSize( void ) const;

    /** Where the size of the texture 'index' of the plan is among the values, in float4 values; -1 when no node reads it. The third value is
     *  the first slice of the texture in its array, for the vertex shader */
    Int32 GetTextureSizeOffset( UInt32 index ) const;

    /** Where the subsurface profile is among the values, in float4 values; -1 without one. The four values are: the factors of the two
     *  lobes for the roughness, their mix and the reflectance; the scale of the profile per colour and the smallest thickness, in metres; the
     *  tint of the light that comes through and the largest thickness; the number of its kernel (COgreNextSubsurfaceKernels) */
    Int32 GetProfileOffset( void ) const;

    bool HasClearCoat( void ) const;

    private:

    typedef MATERIAL::CMaterialGraphStagePlan   TPlan;
    typedef GUCEF::vector< Int32 >              TInt32Vector;

    /** The passes that have a text of their own */
    enum EText
    {
        TEXT_VERTEX = 0,
        TEXT_PIXEL,
        TEXT_CASTER,

        TEXT_COUNT
    };

    /** The values of the property gucef_shading_model */
    enum EModel
    {
        MODEL_LIT = 0,
        MODEL_SUBSURFACE,
        MODEL_TWOSIDEDFOLIAGE,
        MODEL_CLOTH,
        MODEL_SUBSURFACEPROFILE,
        MODEL_HAIR,

        MODEL_COUNT
    };

    void Clear( void );
    void SelectModel( void );
    bool IsSurfaceOutput( const CORE::CString& name ) const;
    bool WritePlan( const MATERIAL::CMaterialGraphStagePlan& plan, bool isLayer, CORE::CString& problem );
    void Refuse( Int32 node, const char* reason );
    bool WriteNodes( EText text, const TNameVector& outputs );
    void WriteSurface( EText text );
    void WriteModel( void );
    void WriteLayerSurface( void );
    void WriteVertexOutputs( void );
    bool GetExpression( EText text, Int32 id, CORE::CString& preamble, CORE::CString& expression );
    bool GetTransformExpression( Int32 id, CORE::CString& preamble, CORE::CString& expression ) const;
    bool GetSampleExpression( EText text, Int32 id, CORE::CString& preamble, CORE::CString& expression );
    bool GetSceneExpression( EText text, Int32 id, CORE::CString& preamble, CORE::CString& expression );
    bool GetPomExpression( Int32 id, CORE::CString& preamble, CORE::CString& expression );
    CORE::CString GetTextureArguments( Int32 texture ) const;
    CORE::CString GetTextureSlice( EText text, Int32 texture );

    /** The place of the size of a texture, which it gets with the first call */
    Int32 NeedTextureSize( Int32 texture );

    /** The value of a node as an operand of 'width' components: a scalar is repeated */
    CORE::CString Operand( Int32 id, UInt32 width ) const;

    /** The operand 'index' of a node with the width that it has */
    CORE::CString In( Int32 id, UInt32 index ) const;

    CORE::CString ToSource( const CORE::CString& name, bool isPosition ) const;
    CORE::CString ToEngine( const CORE::CString& name, bool isPosition ) const;
    bool HasOutput( const char* name ) const;
    CORE::CString GetOutput( const char* name, UInt32 width, const char* defaultValue ) const;
    CORE::CString GetSurfaceOutput( const char* name, UInt32 width, const char* defaultValue ) const;

    CMaterialGraphPieceWriter( const CMaterialGraphPieceWriter& src );              /**< not implemented */
    CMaterialGraphPieceWriter& operator=( const CMaterialGraphPieceWriter& src );   /**< not implemented */

    private:

    const TPlan* m_plan;                    /**< while Write() runs */
    CORE::CString m_texts[ TEXT_COUNT ];
    UInt32 m_needs[ TEXT_COUNT ];
    bool m_usesValues[ TEXT_COUNT ];
    bool m_usesParticleRandom[ TEXT_COUNT ];
    bool m_usesNoise;
    bool m_usesUnityNoise;
    bool m_usesColour;
    bool m_usesWind;
    bool m_isLayer;
    bool m_isUnlit;
    bool m_hasClearCoat;
    bool m_isAnisotropic;
    bool m_hasTangent;                      /**< the direction in the surface is that of the output 'tangent' */
    Int32 m_model;                          /**< EModel */
    bool m_isMasked;
    bool m_hasOpacity;
    bool m_hasOffset;
    bool m_hasOcclusion;
    bool m_readsScene;
    bool m_readsSurface;                    /**< the materials of the scene, with m_readsScene */
    bool m_hasCube;
    bool m_hasVertexTextures;
    bool m_usesFaces;                       /**< a cube as an array of its faces */
    bool m_hasRefraction;
    bool m_isTangentSpace;                  /**< the space of the outputs 'normal' and 'tangent' */
    Int32 m_normalSpace;                    /**< 0 no normal output, 1 tangent space, 2 world space */
    UInt32 m_customUvs;                     /**< the bits of the UV sets that the vertex shader makes */
    UInt32 m_valueBlockSize;                /**< float4 values of the plan */
    TInt32Vector m_textureSizeOffsets;
    UInt32 m_textureSizeCount;
    TNameVector m_refusedNodes;
    TNameVector m_ignoredOutputs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CMATERIALGRAPHPIECEWRITER_H ? */
