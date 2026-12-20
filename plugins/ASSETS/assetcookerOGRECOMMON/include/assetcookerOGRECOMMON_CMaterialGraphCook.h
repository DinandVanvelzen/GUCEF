/*
 *  assetcookerOGRECOMMON: Cooks the material graph of a material into a .gupmatgraph file and the data the script of the material needs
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H
#include "assetcookerOGRECOMMON_CIMaterialGraphChecker.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#include "assetcookerOGRECOMMON_CMaterialFactors.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#include "assetcookerOGRECOMMON_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cooks the material graph of a material (the extension GUCEF_material_graph of CAssetMaterial) for the runtime of either line. What the
 *  runtime draws of a graph is the answer of a CIMaterialGraphChecker.
 *
 *  The graph is taken from CAssetScene::materialGraphs (by the hash of the extension) or read from the file the extension
 *  names ("graph": "<stem>.materialgraphs/<hash>.gupmatgraph.<codec>" of the intermediate, read by the codec of its last
 *  extension). It is written as "<material resource stem>.gupmatgraph.<codec>" (the codec is the data store codec of the cook
 *  setting "dataCodec", "json" by default, never assumed: an unregistered codec is an error and nothing is written). Every
 *  texture of the graph is bound through the "textureBindings" of the extension (name -> index of the texture of the scene),
 *  cooked with the texture cooker and named by its resource name in the "default" of the texture of the written graph; the
 *  texture unit of the pass that holds it is named after the graph texture; its address mode is the "address" of the graph
 *  texture (two of wrap, clamp, mirror: the sampler the material fixes) else the wrap modes of the texture of the scene. Its filter is the
 *  "filter" of the graph texture: "point" (nearest texel, nearest mip level), "linear" or "bilinear" (linear texels, nearest mip level),
 *  "trilinear" (linear texels and mip levels) written as the 'filtering' of the texture unit; the "anisotropy" (2, 4, 8 or 16) of a filter other than point
 *  makes the unit 'filtering anisotropic' with that 'max_anisotropy'. A graph texture without a "filter" keeps the filter of the
 *  unit as the runtime sets it; a filter that is none of these, or an anisotropy that is not 2, 4, 8 or 16 or that goes with a point filter,
 *  is a warning and the unit keeps its filter. The parameters of the instance
 *  ("parameters" of the extension: name -> 1 to 4 floats) become script values. The entries of "collections" whose collection is
 *  a parameter collection of the scene are written as "<collection>.gupmpc.<codec>" (CMaterialParameterCollection) and renamed
 *  to that resource; the reserved collection "gucef:wind" (CWindSettings) and collections that the scene does not have keep their
 *  name and the defaults of the graph.
 *
 *  The vertex stage applies when the graph has a vertex output that the checker takes; the pixel stage applies when the graph has a
 *  surface output and the checker takes it. The graph is of the surface domain, or of the decal domain when the checker takes that. What is refused is reported as an approximation, and the material keeps its
 *  plain values. Both stages use the same resource. The wind disable distance (metres) is the largest of the instance batches of the scene
 *  whose mesh uses the material, or the attribute "windDisableDistance" of the extension; the attribute "ditheredLodTransition" of
 *  the extension (bool) turns the dither of the level of detail transition on.
 *
 *  The shading models clearCoat (pixel outputs clearCoat and clearCoatRoughness) and subsurfaceProfile (pixel output thickness)
 *  have their outputs in the graph. The profile named by the "subsurfaceProfile" of
 *  the graph is a profile of the scene (by name) or a file of the intermediate (".gupsss" in any codec, the name as a path or
 *  next to the file of the graph); it is checked with CSubsurfaceProfile::IsValid() and GetUnsupportedControls(), written as
 *  "<name>.gupsss.<codec>" with the codec of the cook, named by that resource in the "subsurfaceProfile" of the cooked graph and
 *  listed in SCookedGraph::files. A profile that is missing, is no profile, is not valid or has a control that the runtime does
 *  not have is reported as an approximation naming the profile and the control, and the graph is not applied.
 *
 *  A material without a graph whose extensions say more than the material of the line can hold (CIMaterialGraphChecker::NeedsTemplate(),
 *  for example a clear coat, a sheen or the textures of either) is drawn by a graph that is made of its values
 *  (CMaterialGraphTemplateBuilder). An extension that the runtime refuses in the graph is left out of it and reported. A decal keeps its plain values.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CMaterialGraphCook
{
    public:

    typedef CFoliageCook::TFileCallback TFileCallback;

    /** A texture of the graph as the pass holds it */
    class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP STexture
    {
        public:

        CORE::CString unitName;                         /**< the name of the graph texture: the name of the texture unit */
        CORE::CString cookedName;                       /**< the resource name; of a cube the base name of its six faces */
        bool isCube;
        bool isArray;                                   /**< the graph declares an array texture: a picture is its only slice */
        IMAGE::TWrapMode wrapS;
        IMAGE::TWrapMode wrapT;
        CORE::CString filter;                           /**< "point", "linear", "trilinear" or "anisotropic" (the texture filter of the graph texture); empty: the filter of the unit is not set */
        UInt32 anisotropy;                              /**< the highest anisotropy level (2 to 16) of the filter "anisotropic"; 0 for the other filters */
        CORE::CString::StringVector files;              /**< the resource names of the files of the texture */

        STexture( void );
    };
    typedef GUCEF::vector< STexture > TTextureVector;
    typedef GUCEF::map< CORE::CString, GUCEF::vector< Float32 > > TParameterMap;

    /** What the script of the material needs of a cooked graph */
    class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP SCookedGraph
    {
        public:

        CORE::CString resource;                         /**< the resource name of the graph file; empty when no graph applies */
        MATERIAL::CMaterialGraph graph;                 /**< the graph as it is in the file */
        bool hasVertexStage;                            /**< the graph has a vertex output that the transform state compiles */
        bool hasPixelStage;                             /**< the graph has surface outputs that the material graph state compiles */
        CORE::CString shadingModel;                     /**< the value of gucef_lighting */
        CORE::CString subsurfaceProfile;                /**< the resource name of the cooked "<name>.gupsss.<codec>" of the shading model subsurfaceProfile (the option profile of gucef_lighting); empty for the other models */
        CORE::CString blend;                            /**< opaque, masked, translucent, additive, modulate, alphaComposite or alphaHoldout */
        bool isTwoSided;
        Float32 opacityMaskClip;
        TTextureVector textures;                        /**< the textures of the graph that are bound and cooked */
        CORE::CString::StringVector vertexTextures;     /**< the names of the textures that the vertex stage samples */
        TParameterMap parameters;                       /**< the values of the instance by parameter name: 1 to 4 floats */
        Float32 windDisableDistance;                    /**< metres; 0: never */
        bool isLodDithered;
        bool isTemplate;                                /**< the graph is made of the plain values of the material, which has none of its own */
        CORE::CString::StringVector files;              /**< the resource names of every file written for the graph, textures excluded */

        SCookedGraph( void );
    };

    CMaterialGraphCook( const ASSETCONVERTER::CAssetScene& scene     ,
                        COutputNames& names                          ,
                        ASSETCONVERTER::CTextureCooker& textures                     ,
                        ASSETCONVERTER::CConversionReport& report ,
                        const CORE::CString& sourceName            ,
                        const CIMaterialGraphChecker& checker         );

    /** The codec of the files: the name of a registered data store codec ("json" by default) */
    void SetCodec( const CORE::CString& codec );

    /** The parameter collections of the asset when the scene has none (those of the sidecar) */
    void SetParameterCollections( const GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection >& collections );

    /** The subsurface profiles of the asset when the scene has none (those of the sidecar) */
    void SetSubsurfaceProfiles( const GUCEF::vector< ASSETCONVERTER::CAssetSubsurfaceProfile >& profiles );

    /** Where the files go: the callback is called with the resource name, the bytes and the resource names the file refers to */
    void SetFileSink( TFileCallback addFile, void* context );

    /**
     *  For a cooked graph that is made of plain values (SCookedGraph::isTemplate): adds which parameters of the graph hold the factors of the
     *  material with index 'material' of the scene
     */
    static void AddTemplateFactors( const CORE::CString& materialName, Int32 material, const SCookedGraph& cooked, CMaterialFactors& factors );

    /** Whether the material has the extension GUCEF_material_graph */
    static bool HasGraph( const ASSETCONVERTER::CAssetMaterial& material );

    /** Whether the extension has the number 'member' with another value than 'neutral', which is its default */
    static bool HasValue( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& extensionName, const CORE::CString& member, Float32 neutral );

    /** Whether the extension has the colour 'member' with a component other than 'neutral' */
    static bool HasColour( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& extensionName, const CORE::CString& member, Float32 neutral );

    /** Whether the extension has something named 'member', for example a texture */
    static bool HasMember( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& extensionName, const CORE::CString& member );

    /** The graph that the extension of a material names: one of the scene, or else its file. False with the reason when there is none */
    static bool LoadGraph( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, CORE::CString& problem );

    /**
     *  Whether the graph of the material is the surface of a terrain layer: the attribute "terrainLayer" of the extension. Cook()
     *  leaves such a graph alone, CookTerrainLayer() cooks it.
     */
    static bool IsTerrainLayer( const ASSETCONVERTER::CAssetMaterial& material );

    /**
     *  Cooks the graph of the material named 'materialName'. True when a stage applies (SCookedGraph::resource is set). False
     *  when the material has no graph or none applies; why is in the report (an approximation, or an error for a codec that is
     *  not registered or a file that cannot be written). Without 'allowTemplate' a material that has no graph of its own gets none: a graph
     *  made of the plain values does not multiply the base colour with the colours of the vertices.
     */
    bool Cook( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, SCookedGraph& cooked, bool allowTemplate = true );

    /**
     *  Cooks the graph of a terrain layer, whose pixel stage runs per layer: the same files as Cook() (the graph, its
     *  textures bound through the "textureBindings", the collections), checked with CIMaterialGraphChecker::CheckTerrainLayer()
     *  instead of the stages of the materials; there is no vertex stage and no script state. The values of the parameters are the
     *  defaults of the graph. True when the layer takes its surface from the graph (SCookedGraph::resource is set); false, reported as an
     *  approximation with the reason, when the graph has none or the terrain layer stage refuses it: the layer keeps its pictures.
     */
    bool CookTerrainLayer( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, SCookedGraph& cooked );

    /** The names of the materials with a graph of their own that Cook() has written */
    const CORE::CString::StringSet& GetGraphMaterials( void ) const;

    /** By the collection name that the cooked graphs read: the name that the runtime knows it by, which is its resource name when the asset has the collection */
    const CORE::CString::StringMap& GetCollectionNames( void ) const;

    private:

    bool CookGraph( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, bool isTerrainLayer, SCookedGraph& cooked );

    bool LoadOwnGraph( const CORE::CString& materialName, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph );

    /** The graph of the plain values of the material and what its textures are ('extension'); false when the plain values are enough or no such graph is drawn */
    bool BuildTemplate( const CORE::CString& materialName, const ASSETCONVERTER::CAssetMaterial& material, ASSETCONVERTER::CAssetMaterialGraph& graph, CORE::CDataNode& extension );

    void ReadFilter( const CORE::CString& materialName, const CORE::CDataNode& texture, STexture& entry );
    void CookTextures( const CORE::CString& materialName, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, SCookedGraph& cooked );

    void ReadParameters( const CORE::CString& materialName, const CORE::CDataNode& extension, const ASSETCONVERTER::CAssetMaterialGraph& graph, SCookedGraph& cooked );

    void CookCollections( const CORE::CString& materialName, ASSETCONVERTER::CAssetMaterialGraph& graph, SCookedGraph& cooked );

    /** Finds, checks and writes the subsurface profile of the shading model subsurfaceProfile; false (reported) when the graph is not applied */
    bool CookSubsurfaceProfile( const CORE::CString& materialName, const CORE::CDataNode& extension, ASSETCONVERTER::CAssetMaterialGraph& graph, SCookedGraph& cooked );

    Float32 GetWindDisableDistance( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CDataNode& extension ) const;

    /** Writes the document under 'stem' once per content; the resource name */
    bool WriteDocument( const CORE::CString& stem, const CORE::CString& kindExtension, const CORE::CDataNode& document, const CORE::CString::StringVector& references, CORE::CString& resource );

    CMaterialGraphCook( const CMaterialGraphCook& src );              /**< not implemented */
    CMaterialGraphCook& operator=( const CMaterialGraphCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    ASSETCONVERTER::CTextureCooker& m_textures;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourceName;
    const CIMaterialGraphChecker& m_checker;
    CORE::CString m_codec;
    TFileCallback m_addFile;
    void* m_context;
    GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection > m_collections;
    GUCEF::vector< ASSETCONVERTER::CAssetSubsurfaceProfile > m_profiles;
    CORE::CString::StringSet m_graphMaterials;
    CORE::CString::StringMap m_collectionNames;
    GUCEF::map< CORE::CString, CORE::CString > m_written;     /**< by the extension and the hash of the content: the resource written for it */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H ? */
