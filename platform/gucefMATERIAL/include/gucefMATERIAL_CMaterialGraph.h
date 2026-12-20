/*
 *  gucefMATERIAL: the engine-neutral material graph (IR)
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#define GUCEF_MATERIAL_CMATERIALGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A material as a graph of operations that no engine owns: what the lowering of an Unreal material graph, of a Unity
 *  Shader Graph or of the PBR values of a material makes, what the cooker writes as a ".gupmatgraph" file (the file is
 *  "<name>.gupmatgraph.<codec>": the codec is the LAST extension, as with every data file, and is never assumed to be
 *  JSON; the converters write JSON, a guppack holds the binary data node codec) and what the runtime compiles to a
 *  shader. The CPU evaluator (CMaterialGraphEvaluator) runs the same graph. A graph whose only output is
 *  worldPositionOffset (and/or positionOS) is a vertex offset graph (wind); a material graph has vertex and pixel
 *  outputs. The stage of a node follows from the outputs that need it (GetStageNodes()), a node has no stage member.
 *
 *  The file is one object:
 *  - "format": "gupmatgraph", "version": 1, "name", "source" ("unreal", "unity" or "template"), "unitsPerMetre" (the
 *    distance unit of the source; the evaluator and the compiler multiply the distance inputs by it and divide the
 *    position offset outputs by it), "sourceAxes" (nine floats x0 x1 x2 y0 y1 y2 z0 z1 z2: the x, y and z axes of the
 *    source expressed in the axes of the engine, the columns of the matrix A; absent for the identity). The graph runs
 *    on the numbers it was written for: the evaluator and the compiler convert the position inputs (worldPosition,
 *    objectPosition, cameraPosition, decalPosition) to the source as A^T * p * unitsPerMetre, the direction inputs
 *    (cameraVector, vertexNormalWS, vertexTangentWS, pixelNormalWS, reflectionVectorWS, sunDirection, lightVector,
 *    objectOrientation) as A^T * d and objectBounds as |A^T| * b * unitsPerMetre, and convert the outputs back:
 *    worldPositionOffset and positionOS as A * o / unitsPerMetre and normal as A * n when tangentSpaceNormal is false.
 *    'transform' with the frames world and local works in the source space. Unreal (left-handed, Z up, centimetres) and
 *    Unity (left-handed, Y up, metres) graphs run unchanged this way;
 *  - "domain": surface, decal, lightFunction, postProcess, volume or ui;
 *  - "shadingModel": defaultLit, unlit, subsurface, subsurfaceProfile, preintegratedSkin, clearCoat, twoSidedFoliage, cloth,
 *    thinTranslucent, singleLayerWater, hair, eye or perPixel (the output shadingModelId picks the model);
 *  - "subsurfaceProfile": the resource name of the subsurface profile of the shading model subsurfaceProfile ("<name>.gupsss.<codec>", the
 *    codec is the last extension; CSubsurfaceProfile). The shading model subsurfaceProfile needs it, no other model has one;
 *  - "blend": opaque, masked, translucent, additive, modulate, alphaComposite or alphaHoldout; "twoSided",
 *    "opacityMaskClip", "ditherOpacityMask", "tangentSpaceNormal";
 *  - "translucencyLighting": volumetricNonDirectional, volumetricDirectional, volumetricPerVertexNonDirectional,
 *    volumetricPerVertexDirectional, surface or surfacePerPixel; "refractionMode": indexOfRefraction, pixelNormalOffset or none;
 *  - "decal": { "blendMode", "sortOrder", "affects" }: "affects" is the set of surface properties a decal domain graph changes
 *    under it, the bits of EDecalAffects (absent: all of them); the decal of a scene takes it from the material that holds the graph;
 *  - "parameters": [ { "name", "type" (float, float2, float3, float4 or bool), "default" } ], "textures": [ { "name", "kind"
 *    (2d, cube or 2dArray), "default" (a resource), "srgb", "address" (two of wrap, clamp, mirror), "filter" (point, linear
 *    or trilinear: nearest texel and mip level, linear texels with the nearest mip level, linear texels and mip levels),
 *    "anisotropy" (2, 4, 8 or 16: anisotropic filtering at most that level, with a linear or trilinear filter) } ],
 *    "collections": [ { "collection" (a resource), "parameter", "type" (float or float4), "default" } ];
 *  - "nodes": [ { "op", "in": [node ids], "width", and the attributes of the op } ]: the id of a node is its index;
 *  - "outputs": { output name: node id }.
 *
 *  The nodes are in SSA form: a node has a type of one to four floats (a bool is a float of 0 or 1), the inputs are
 *  other nodes, there is no cycle. The operands of the componentwise ops have the same width or are scalars (a scalar is
 *  broadcast); 'swizzle' and 'append' change the width. The semantics of every op are those of CMaterialGraphEvaluator
 *  (the arithmetic) and CMaterialGraphIntrinsics (the intrinsics); the GLSL library of the runtime implements the same.
 *
 *  The ops, their inputs and results:
 *  - values: const (attribute "value": 1 to 4 floats), bool (attribute "value"), param (attribute "name": a parameter),
 *    textureObject (attribute "texture": a texture; it only feeds the sampling ops), collectionParam (attribute "index":
 *    an entry of "collections");
 *  - scene inputs, no operands: texCoord (attribute "set" 0..7, float2), vertexColor (4), time (1; attribute "kind": real,
 *    game, period with "period", or delta: the seconds of game time of the last frame), worldPosition (3; "kind": absolute, noOffsets or cameraRelative), objectPosition (3;
 *    "kind": pivot, the default, is the origin of the object, the translation of the instance when instanced; boundsCenter
 *    is the centre of the bounds), objectBounds, objectOrientation, cameraPosition, cameraVector (the unit vector to the camera), vertexNormalWS,
 *    vertexTangentWS, pixelNormalWS, reflectionVectorWS (all 3), objectRadius (1), screenPosition (2; "kind": viewport
 *    in 0..1 or pixel; the centre of the pixel, the origin at the lower left corner of the viewport, y up; the size of the viewport is viewSize), pixelDepth (1), twoSidedSign (1: 1 front face, -1 back face), perInstanceRandom, perInstanceFade,
 *    particleRandom, exposure (1), viewSize (2), sunDirection, sunIlluminance (3), lightVector, decalPosition (3),
 *    particleColor (4), dynamicParameter (4; attribute "group", 0 .. 3); with an optional float2 uv operand: sceneDepth (1),
 *    sceneColor (3); sceneTexture (4; attribute "id", optional uv operand);
 *  - componentwise, two operands (width of the wider): add sub mul div min max pow fmod atan2 (in: y, x) step (in: edge, x);
 *    one operand: abs sign floor ceil frac round saturate oneMinus negate sqrt rsqrt exp exp2 log log2 sin cos tan asin
 *    acos atan ddx ddy; three operands: clamp (x, min, max), lerp (a, b, t), smoothstep (min, max, x); remap (x, inMin,
 *    inMax, outMin, outMax); if (a, b, greater, equal, less; attribute "threshold"): a and b are scalars;
 *  - vectors: dot (same widths, 1), cross (3, 3), length (1), distance (same widths, 1), normalize, swizzle (attribute
 *    "mask": one to four of x y z w 0 1 and r g b a), append (two to four floats in total), transform (3; attributes
 *    "from" and "to": tangent, local, world, view, camera or instance; "kind": vector or position), rotateAboutAxis
 *    (axis, angle in radians, pivot, position: 3, the offset of the position);
 *  - textures: sample2d (textureObject, uv: float4; for a 2dArray the uv can have the slice as third component, which is rounded, and is the slice 0 without it; attribute "mip": default, bias, level or grad, with the bias or level
 *    as third operand or the two gradients as third and fourth), sampleCube (textureObject, direction; attribute "mip": default
 *    or level, with the level as third operand), textureSize (textureObject: float2);
 *  - intrinsics: noise (position, optional filter width: 1; attributes of CMaterialGraphIntrinsics::SNoiseParameters:
 *    "function" simplex, perlinGradient, fastGradient, gradient, value or voronoi, "quality", "levels", "scale",
 *    "turbulence", "outputMin", "outputMax", "levelScale", "tiling", "repeatSize"), unityGradientNoise (uv, scale: 1; attribute "hash":
 *    permutation, the default, or deterministic: the integer hash of the Unity nodes),
 *    unitySimpleNoise (uv, scale: 1; attribute "hash": sine, the default, or deterministic), unityVoronoi (uv, angleOffset, cellDensity: float2 of the distance and the cell
 *    value), dither (value, pixel position: width of the value), blackBody (kelvin: 3), sphereMask (a, b, radius, hardness:
 *    1), fresnel (exponent, baseReflect, optional normal: 1), depthFade (opacity, fade distance: 1), pom (textureObject,
 *    uv, heightRatio, minSteps, maxSteps, referencePlane; attributes "channel" 0..3 and "outputs": uv (2),
 *    pixelDepthOffset (1) or shadow (1)), custom (the named inputs; attributes "code", "language" hlsl, "inputNames",
 *    "outputWidth"; the code that CMaterialGraphCustomCode reads, everything else is refused), hueShift (colour, turns: 3), colourSpace (colour: 3; attributes "from" and
 *    "to": rgb, linear or hsv), speedTreeWind (position from the root of the tree, normal, wind direction and strength
 *    as float4, time in seconds, then one to eight float4 blocks with the bending of the trunk, the branches, the twigs and the leaves: 3, the offset
 *    of the position). CMaterialGraphIntrinsics::TreeWind() defines the blocks and the formulas; they are those of GUCEF, not of the SpeedTree SDK.
 *
 *  The scene textures (the opaque scene seen by a translucent surface): sceneDepth and sceneColor read it at the position of the
 *  viewport of the optional uv operand (y up, 0 .. 1; the pixel itself without it), sceneTexture ids 0 (the colour, alpha 1) and 1 (the
 *  depth in metres, red channel), 2 (the normal in the world and the axes of the source, -1 .. 1, alpha 1), 3 (the ambient occlusion, 0 .. 1, red channel; 1 without one), 4 (the base colour of the material, alpha 1), 5 (its metalness, roughness
 *  and reflectance as the output 'specular' has it, in red, green and blue) and 6 (its normal with the normal map, in the world and the axes of the source, -1 .. 1, alpha 1) are the same textures as the evaluator reserves them ("scene:colour", "scene:depth", "scene:<id>"); depth is the
 *  distance along the view axis. depthFade is opacity * saturate( ( sceneDepth - pixelDepth ) / distance ). The output 'refraction' of a graph
 *  with the blend translucent and the refraction mode indexOfRefraction is the index of refraction of the medium behind the surface (air outside,
 *  1): the surface shows the opaque scene along the ray refracted by Snell's law at the pixel normal, followed to the depth of the
 *  scene at the position of the pixel, blended with the lit colour by the opacity (the result of the pass is opaque). An index of 1 or
 *  below, total internal reflection and a ray that does not go into the depth show the scene behind the pixel unrefracted. The mode
 *  pixelNormalOffset has no definition in the runtime (the offset is defined by the engines that have it and not published).
 *
 *  Stages: the nodes that the vertex outputs (worldPositionOffset, positionOS, customizedUV0 .. customizedUV7) need may not
 *  use ddx, ddy, pixelNormalWS, pixelDepth, sceneDepth, sceneColor, sceneTexture, screenPosition, twoSidedSign, dither,
 *  pom, depthFade or fresnel without a normal operand, and sample2d and sampleCube there need the mip "level" (Validate()
 *  checks it). The lowering of a source that samples with default mips in a vertex input sets level 0.
 *
 *  The names of other graph vocabularies map onto this one before the graph is written: components -> width, mask ->
 *  swizzle, textureLod -> sample2d with mip level, panner -> uv + time * speed, objectPivot -> objectPosition with kind
 *  pivot, vertexNormal -> vertexNormalWS, rotateAboutAxis takes radians, a parameter collection is an entry of
 *  "collections" read by collectionParam, and a named engine function is expanded to nodes by the lowering.
 *
 *  The outputs (all optional, see GetOutputNames()): baseColor, metallic, specular, roughness, anisotropy, emissive,
 *  opacity, opacityMask, normal, tangent, worldPositionOffset, positionOS, subsurfaceColor, subsurfaceMask,
 *  diffusionProfile, clearCoat, clearCoatRoughness, clearCoatNormal, ambientOcclusion, refraction, pixelDepthOffset,
 *  shadingModelId, customData0, customData1, thickness, transmissionTint, water.scattering, water.absorption,
 *  water.phaseG, water.colorScaleBehind, lightFunction, emissiveOnly, layerHeight (the height 0..1 of a terrain layer
 *  for the height blends of the terrain surface) and customizedUV0 .. customizedUV7. An output node has the width of the
 *  output or is a scalar.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CMaterialGraph
{
    public:

    /** The ops; GetOpName() gives the name of the file */
    enum EOp
    {
        OP_CONST = 0, OP_BOOL, OP_PARAM, OP_TEXTUREOBJECT, OP_COLLECTIONPARAM,
        OP_TEXCOORD, OP_VERTEXCOLOR, OP_TIME, OP_WORLDPOSITION, OP_OBJECTPOSITION, OP_OBJECTBOUNDS, OP_OBJECTRADIUS,
        OP_OBJECTORIENTATION, OP_CAMERAPOSITION, OP_CAMERAVECTOR, OP_VERTEXNORMALWS, OP_VERTEXTANGENTWS, OP_PIXELNORMALWS,
        OP_REFLECTIONVECTORWS, OP_SCREENPOSITION, OP_PIXELDEPTH, OP_SCENEDEPTH, OP_SCENECOLOR, OP_SCENETEXTURE,
        OP_TWOSIDEDSIGN, OP_PERINSTANCERANDOM, OP_PERINSTANCEFADE, OP_VIEWSIZE, OP_EXPOSURE, OP_SUNDIRECTION,
        OP_SUNILLUMINANCE, OP_LIGHTVECTOR, OP_DECALPOSITION, OP_PARTICLECOLOR, OP_PARTICLERANDOM, OP_DYNAMICPARAMETER,
        OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MIN, OP_MAX, OP_POW, OP_FMOD, OP_ATAN2, OP_STEP,
        OP_ABS, OP_SIGN, OP_FLOOR, OP_CEIL, OP_FRAC, OP_ROUND, OP_SATURATE, OP_ONEMINUS, OP_NEGATE, OP_SQRT, OP_RSQRT,
        OP_EXP, OP_EXP2, OP_LOG, OP_LOG2, OP_SIN, OP_COS, OP_TAN, OP_ASIN, OP_ACOS, OP_ATAN, OP_DDX, OP_DDY,
        OP_CLAMP, OP_LERP, OP_SMOOTHSTEP, OP_REMAP, OP_IF,
        OP_DOT, OP_CROSS, OP_LENGTH, OP_DISTANCE, OP_NORMALIZE, OP_SWIZZLE, OP_APPEND, OP_TRANSFORM, OP_ROTATEABOUTAXIS,
        OP_SAMPLE2D, OP_SAMPLECUBE, OP_TEXTURESIZE,
        OP_NOISE, OP_UNITYGRADIENTNOISE, OP_UNITYSIMPLENOISE, OP_UNITYVORONOI, OP_DITHER, OP_BLACKBODY, OP_SPHEREMASK,
        OP_FRESNEL, OP_DEPTHFADE, OP_POM, OP_CUSTOM, OP_HUESHIFT, OP_COLOURSPACE, OP_SPEEDTREEWIND,

        OP_COUNT
    };

    class GUCEF_MATERIAL_PUBLIC_CPP SNode
    {
        public:

        CORE::CString op;
        GUCEF::vector< Int32 > in;
        CORE::CDataNode attributes;         /**< the attributes of the op: scalars as attributes, lists as children with values */
        UInt32 width;                       /**< the number of floats of the result, 1 .. 4 */

        SNode( void );
    };
    typedef GUCEF::vector< SNode > TNodeVector;

    /** The stages of a material: what runs per vertex and what runs per pixel */
    enum EStage
    {
        STAGE_VERTEX = 0,       /**< the outputs worldPositionOffset, positionOS and customizedUV0 .. customizedUV7 */
        STAGE_PIXEL             /**< every other output */
    };

    /** The bits of "affects" in "decal": the properties of the surface under a decal that the decal changes (the values of CAssetDecal::EAffects) */
    enum EDecalAffects
    {
        DECAL_AFFECTS_BASECOLOUR = 1,
        DECAL_AFFECTS_NORMAL     = 2,
        DECAL_AFFECTS_ROUGHNESS  = 4,
        DECAL_AFFECTS_METALLIC   = 8,
        DECAL_AFFECTS_OCCLUSION  = 16,
        DECAL_AFFECTS_EMISSIVE   = 32,
        DECAL_AFFECTS_ALL        = 63
    };

    CORE::CString name, source, domain, shadingModel, blend, translucencyLighting, refractionMode;
    CORE::CString subsurfaceProfile;    /**< the resource of the subsurface profile ("<name>.gupsss.<codec>", CSubsurfaceProfile) of the shading model subsurfaceProfile; empty for the other models */
    Float32 unitsPerMetre;
    Float32 sourceAxes[ 9 ];    /**< x0 x1 x2 y0 y1 y2 z0 z1 z2: the axes of the source in engine axes; the identity by default */
    bool twoSided;
    Float32 opacityMaskClip;
    bool ditherOpacityMask;
    bool tangentSpaceNormal;
    CORE::CDataNode decal, parameters, textures, collections;   /**< the arrays of the file: array nodes of object nodes */
    TNodeVector nodes;
    GUCEF::map< CORE::CString, Int32 > outputs;

    CMaterialGraph( void );

    /** The EDecalAffects bits of "decal.affects"; DECAL_AFFECTS_ALL when the graph has none */
    UInt32 GetDecalAffects( void ) const;

    /** Sets "decal.affects" */
    void SetDecalAffects( UInt32 affects );

    /** The id of the op of a name; -1 for another name */
    static Int32 FindOp( const CORE::CString& name );

    /** The name of the file of an op; empty for an id that is not one */
    static const char* GetOpName( Int32 op );

    /** The names of the outputs, in a fixed order */
    static const char* const* GetOutputNames( UInt32& count );

    /** The width of the node an output takes (1 for a scalar); 0 for a name that is not an output */
    static UInt32 GetOutputWidth( const CORE::CString& output );

    /**
     *  The width of the result of an op for operands of the given widths and the attributes of the node; 0 when the op is
     *  unknown, the operands do not fit it (their number, or widths that are neither equal nor scalar) or the width
     *  depends on the graph (param and collectionParam are resolved by Validate())
     */
    static UInt32 WidthOf( const CORE::CString& op, const GUCEF::vector< UInt32 >& inputWidths, const CORE::CDataNode& attributes );

    /**
     *  The sources of the components of a 'swizzle' mask: 0 .. 3 for x y z w (or r g b a), 4 for the constant 0 and 5 for
     *  the constant 1. The number of components (1 to 4), or -1 for a mask that is empty, longer than four or has another character
     */
    static Int32 ParseSwizzle( const CORE::CString& mask, Int32 components[ 4 ] );

    /** Adds a node; returns its id. The attributes are those of the op */
    Int32 AddNode( const CORE::CString& op, const GUCEF::vector< Int32 >& in, UInt32 width, const CORE::CDataNode* nodeAttributes = GUCEF_NULL );

    /** Adds a 'const' node of 1 to 4 floats */
    Int32 AddConstant( const Float32* values, UInt32 count );

    /** Adds a 'param' node of the parameter, which has to be defined (AddParameter); -1 when it is not */
    Int32 AddParameterNode( const CORE::CString& parameterName );

    /** Adds a 'textureObject' node of the texture, which has to be defined (AddTexture); -1 when it is not */
    Int32 AddTextureNode( const CORE::CString& textureName );

    /** Adds a 'collectionParam' node of the entry of "collections"; -1 for an index that is not one */
    Int32 AddCollectionNode( UInt32 collectionIndex );

    /** Defines a parameter ("float", "float2", "float3", "float4" or "bool") with its default values; false for another type or a name that is taken */
    bool AddParameter( const CORE::CString& parameterName, const CORE::CString& type, const Float32* defaults, UInt32 count );

    /** Defines a texture; false for a name that is taken */
    bool AddTexture( const CORE::CString& textureName, const CORE::CString& kind, bool srgb );

    /** Defines an entry of "collections" ("float" or "float4"); its index */
    UInt32 AddCollection( const CORE::CString& collection, const CORE::CString& parameter, const CORE::CString& type );

    /** The number of floats of a parameter; 0 when it is not defined */
    UInt32 GetParameterWidth( const CORE::CString& parameterName ) const;

    /** The number of floats of an entry of "collections" (1 or 4); 0 for an index that is not one */
    UInt32 GetCollectionWidth( UInt32 collectionIndex ) const;

    /** Whether a texture is defined */
    bool HasTexture( const CORE::CString& textureName ) const;

    /** "2d", "cube" or "2dArray"; empty for a texture that is not defined */
    CORE::CString GetTextureKind( const CORE::CString& textureName ) const;

    /**
     *  Checks the graph: known ops and outputs, the number and widths of the operands, the references to parameters,
     *  textures and collections, the widths of the nodes and of the outputs, the source axes (orthonormal), no cycle and
     *  the stage legality of the vertex outputs (see the class description). 'problem' names the first problem.
     */
    bool Validate( CORE::CString& problem ) const;

    /**
     *  The nodes that 'roots' need, operands before the nodes that use them, each once. False when the graph has a cycle
     *  or a root or operand that is not a node.
     */
    bool GetEvaluationOrder( const GUCEF::vector< Int32 >& roots, GUCEF::vector< Int32 >& order ) const;

    /**
     *  The nodes of one stage in evaluation order: the nodes that the outputs of the stage need. Nodes that both stages
     *  need are in both. False when the graph has a cycle or an output that is not a node.
     */
    bool GetStageNodes( EStage stage, GUCEF::vector< Int32 >& order ) const;

    /** Whether the output is computed per vertex (see EStage) */
    static bool IsVertexOutput( const CORE::CString& output );

    /** Whether the axes of the source are those of the engine */
    bool HasIdentityAxes( void ) const;

    /** Sets the axes of the source (nine floats, see sourceAxes) */
    void SetSourceAxes( const Float32* axes );

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a width that is not in the file is worked out. False for a file that is not a gupmatgraph or cannot be read */
    bool Deserialize( const CORE::CDataNode& node );

    protected:

    /** Writes the document; a subclass that needs a hash of the content writes it without the name */
    bool SerializeGraph( CORE::CDataNode& node, bool withName ) const;

    private:

    bool ResolveWidths( void );
    bool CheckStageLegality( CORE::CString& problem ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */
