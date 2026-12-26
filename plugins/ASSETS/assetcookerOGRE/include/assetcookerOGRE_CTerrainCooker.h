/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H
#define GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTERRAIN_H
#include "AssetConverterLib_CAssetTerrain.h"
#define ASSETCONVERTERLIB_CASSETTERRAIN_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAIN_H ? */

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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_OGRELINE_H
#include "assetcookerOGRE_ogreline.h"
#define GUCEF_ASSETCOOKER_OGRE_OGRELINE_H
#endif /* GUCEF_ASSETCOOKER_OGRE_OGRELINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cooks one terrain of the intermediate (lengths in metres, as the normaliser leaves them) into the files the runtime
 *  builds a terrain from (CTerrainDefinition of the support library of the Ogre line):
 *
 *    - <stem>.<terrain>.gupterrain.json: the definition (version 2);
 *    - a raw height file of the padded grid (16 bit little endian, row major): the grid is cut into square pages of
 *      pageQuads quads (a power of two of at most 512, see ComputePages()), the far edges repeat the last row and column;
 *    - per page and per layer after the first of the page a blend image (8 bit grey, pageQuads + 1 square);
 *    - per layer an albedo_specular and a normal_height texture (the layout of the Ogre terrain material: albedo in RGB
 *      and 1 - roughness in A; the normal in RGB, its x and y scaled by the normal scale of the material, and the height
 *      picture of the layer in A, 1 without one) and, when the material has a metallic roughness or an occlusion texture
 *      or a metallic factor, a surface texture (R metallic, G roughness, B occlusion);
 *    - per page with holes a hole picture (8 bit, the weight of the hole, 255 a full hole, row 0 at the smallest z): pageQuads square
 *      for holes per quad, pageQuads + 1 square for holes per vertex; the padded area has no holes. A point is a hole where the value of the
 *      picture (filtered per vertex) is at least the hole threshold of the terrain (CAssetTerrain::holeThreshold, written as holeThreshold);
 *    - per detail layer whose grass type is a grass type of the foliage definition its density picture.
 *
 *  The textures of a material are read from their baked file when there is one, else from their first source when their
 *  operations change no texels, else their operations are run first into "<base>_<layer>_<slot>_src.png" beside the
 *  cooked files.
 *
 *  A grid whose spacing along the columns and the rows differs by more than 0.1 % is resampled to the smaller spacing:
 *  the heights and weights bilinear, the holes nearest; the detail pictures keep the extent of the grid in metres.
 *
 *  The columns and rows of the terrain run along +X and +Z in the local space of its node after the normalisation. A
 *  terrain whose axes run the other way (a negative axis, or the columns along Z) is read mirrored or transposed into
 *  that layout; a mirrored terrain lies on the negative side of its node origin, which GetOffset() gives.
 *
 *  A page uses the layers that have weight in it, in the order of the terrain; with the cook setting terrainMaxLayers
 *  (CAssetCook) other than 0 at most that many: the layers with the smallest weight are left out then, which is reported.
 *  The weights of the layers that blend by weight, height or height transition are converted to the sequential blend of
 *  Ogre (ConvertWeights()). The layers whose blend mode is alpha (or that have no weight blend) get the blend name "alpha"
 *  and their painted weight as blend image unchanged: the runtime lerps them over the blend of the other layers in layer
 *  order, they take nothing from the sequential conversion. The layer offset, rotation, repeat along the rows, blend mode and
 *  height transition, the level of detail and the shadow setting are copied into the definition.
 *
 *  The grass types of a layer (extras "grassTypes") that name a grass type of the foliage definition are linked by that
 *  name.
 *
 *  The grass maps of the terrain (CAssetTerrain::grassMaps) are written as the "grassMaps" array of the definition: per map { "foliage", "grassType", "mode": "weight", "pages" }. 'foliage' is the foliage
 *  definition of the grass type asset (CCookedAssetNames::DataFileOf() of the VFS path the map carries; a map without one links
 *  to the grass types of the foliage definition of this asset by name, else it is reported and left out) and 'grassType' the
 *  name of the grass type in it (the last part of the object path). 'pages' has one entry per page in the order of the pages
 *  of the definition (row by row): the picture of the page ("pageQuads + 1 square, 8 bit grey, 255: weight 1, the vertices of the
 *  cooked grid; 0 beyond the landscape"), "layer:<i>" for a map that is the weight of the layer i of the terrain (the page uses
 *  the layer; the runtime reads the weights of the layer from the blend images of the page), or an empty entry for a page
 *  without grass. The layers get the "grass" array { "foliage", "grassType" } of the grass types that grow on them, from the
 *  grass types of their extras that carry a "vfsPath" and from the grass maps that name the layer.
 *
 *  A layer whose material has a material graph marked as the surface of a terrain layer (OGRECOMMON::CMaterialGraphCook::IsTerrainLayer()) takes
 *  its surface from it where the terrain layer stage of the runtime accepts the graph (OGRECOMMON::CMaterialGraphCook::CookTerrainLayer()): the graph
 *  file is the "materialGraph" of the layer, its textures and collection files are referenced by the definition, and the pictures of the
 *  layer stay (the composite map and the refusal use them). What the stage refuses is reported with the reason.
 *
 *  The grass links of the layers and the grass maps are members of the definition (CLayer::GetGrass(), grassMaps), written with it.
 *
 *  The cookers of both Ogre lines compile this class. The terrain of OgreNext has no composite pictures, and its cook writes none.
 *
 *  Per page a composite picture (RGBA, compositeTexelsPerQuad texels per quad, the cook setting terrainCompositeTexelsPerQuad, 2 by
 *  default, 0 for none) is blended from the cooked layer pictures and blend images with CTerrainMeshBuilder::ComposePage(), the rules
 *  the mesh terrain applies at run time; a page whose pictures cannot be read has none and the runtime blends it. The level of
 *  detail values of the terrain (CAssetTerrain::lod0ScreenSize, lod0Distribution, lodDistribution) are written as "lod".
 *
 *  The cook setting terrainFormatVersion 1 writes a version 1 document (CTerrainDefinition): the heights, the layers
 *  with their textures and repeat length and the pages with their blend images. Everything else the terrain has is left out and
 *  reported by name as an approximation (CTerrainDefinition::GetVersion2Features()); no composite pictures are written then.
 *
 *  The height of a layer comes from CAssetTerrainLayer::height, else from the extension "GUCEF_terrain_layer" of its material
 *  { heightTexture (index into the textures of the scene), heightChannel (0..3, default 0), heightConstant (0..1) }: the texture
 *  channel, or the constant when the extension has no texture, goes into the A channel of the normal_height texture.
 */
class GUCEF_ASSETCOOKER_OGRELINE_EXPORT_CPP CTerrainCooker
{
    public:

    /** Receives a cooked file: the resource name, its bytes and the resource names of the files it references. False when it cannot be written */
    typedef bool ( *TFileCallback )( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references );

    /** Reports a file that is on disk already (a texture, a blend image): the resource name and the resource names it references */
    typedef void ( *TReferenceCallback )( void* context, const CORE::CString& name, const CORE::CString::StringVector& references );

    static const UInt32 DefaultMaxLayers = 0;   /**< no cap: a page uses every layer that has weight in it */
    static const UInt32 MaxPageQuads = 512;

    CTerrainCooker( OGRECOMMON::COutputNames& names                         ,
                    ASSETCONVERTER::CTextureCooker& textures                    ,
                    const CORE::CString& resourcePath           ,
                    ASSETCONVERTER::CConversionReport& report   );

    /** The most layers one page uses (the cook setting terrainMaxLayers); 0 is no limit */
    void SetMaxLayers( UInt32 maxLayers );

    /** The texels along both sides of a slice of the layer texture arrays of the runtime (the cook setting terrainTextureArraySize), written as textureArraySize; 0 lets the runtime choose */
    void SetTextureArraySize( UInt32 texels );

    /**
     *  Whether the pictures of the layers are written a second time as block compressed slices of the texture arrays (the cook
     *  setting terrainLayerSlices), in the formats of the profile, at one size per kind of picture and with mipmaps. True by
     *  default. The pictures stay for hardware without the format
     */
    void SetWriteSlices( bool writeSlices );

    /** The texels per quad of the composite pictures of the pages (the cook setting terrainCompositeTexelsPerQuad); 2 by default, 0 writes none */
    void SetCompositeTexelsPerQuad( UInt32 texelsPerQuad );

    /** The version of the definition document (the cook setting terrainFormatVersion): 2 by default, 1 for the version 1 layout; other values are taken as 2 */
    void SetFormatVersion( UInt32 version );

    /** The codec of the material graph files of the layers (the data codec of the cook, "json" by default) */
    void SetGraphCodec( const CORE::CString& codec );

    /** The parameter collections the graphs of the layers read, when the scene has none (those of the sidecar) */
    void SetParameterCollections( const GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection >& collections );

    /**
     *  Cooks the terrain. 'foliageFile' is the resource name of the foliage definition of the asset (empty for none) and
     *  'grassTypes' its grass types, which the layers link to. The resource name of the definition is in 'definitionName' and
     *  the files it was written with in 'files'. False, reported, when the terrain cannot be cooked
     */
    bool Cook( const ASSETCONVERTER::CAssetTerrain& terrain                                 ,
               const ASSETCONVERTER::CAssetScene& scene                                     ,
               const CORE::CString& foliageFile                                             ,
               const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes          ,
               CORE::CString& definitionName                                                ,
               CORE::CString::StringVector& files                                           ,
               TFileCallback addFile                                                        ,
               TReferenceCallback addReference                                              ,
               void* context                                                                );

    /** The settings of a cook: terrainMaxLayers, terrainTextureArraySize, terrainLayerSlices, terrainCompositeTexelsPerQuad, terrainFormatVersion and the data codec */
    void SetSettings( const CORE::CDataNode& settings );

    /**
     *  Cooks the terrains of the sidecar, else those of the scene, each with Cook(), and names the definition in the property "terrain" of its node;
     *  the properties "terrainOffsetX" and "terrainOffsetZ" are there when GetOffset() is not 0. The definitions are added to 'definitions'.
     *  False, reported, when one of them cannot be cooked
     */
    bool CookScene( const ASSETCONVERTER::CAssetScene& scene                                    ,
                    const CORE::CDataNode& sidecar                                              ,
                    const CORE::CString& foliageFile                                            ,
                    const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes         ,
                    OGRECOMMON::CIScenePropertySink& properties                                 ,
                    CORE::CString::StringVector& definitions                                    ,
                    TFileCallback addFile                                                       ,
                    TReferenceCallback addReference                                             ,
                    void* context                                                               );

    /** The offset of the origin of the cooked grid from the origin of the node (x, z): not 0 for a terrain read mirrored; of the last Cook() */
    const Float32* GetOffset( void ) const;

    /**
     *  The page layout of a grid of 'columns' by 'rows' vertices: 'quads' is the number of quads of a page, a power of two of
     *  2 to MaxPageQuads that covers the longest side up to that maximum, and the grid is 'pagesX' by 'pagesZ' pages
     */
    static void ComputePages( UInt32 columns, UInt32 rows, UInt32& quads, UInt32& pagesX, UInt32& pagesZ );

    /**
     *  The blend values of the layers of a page at one vertex from the weights (0..255) of its 'count' layers, the first
     *  being the base. 'alpha' holds per layer 1 when its weight is its own alpha, else 0. 'blend' receives count - 1 values for the layers
     *  after the first: the weight itself for an alpha layer. The weights of the other layers are normalised (all zero: the base shows)
     *  and converted from the top: blend[ k ] = weight[ k ] / ( total - weights above k ); the alpha layers take no part in it
     */
    static void ConvertWeights( const UInt8* weights, const UInt8* alpha, UInt32 count, UInt8* blend );

    /**
     *  Chooses the layers of a page from the weight sum of every layer of the terrain: the layers with a sum above zero, and when
     *  there are more than 'maxLayers' (0: no limit) of them without the layers with the smallest sums. 'kept' and 'dropped' hold layer indices in
     *  ascending order; 'kept' is never empty when 'sums' is not (the first layer when none has weight)
     */
    static void SelectLayers( const GUCEF::vector< Float64 >& sums, UInt32 maxLayers, GUCEF::vector< UInt32 >& kept, GUCEF::vector< UInt32 >& dropped );

    /**
     *  The grid of equal spacing for a grid of 'columns' by 'rows' vertices with the spacings 'spacingX' and 'spacingZ': the smaller
     *  spacing, and as many vertices as cover the same extent at it (rounded)
     */
    static void ComputeSquareGrid( UInt32 columns, UInt32 rows, Float32 spacingX, Float32 spacingZ, UInt32& outColumns, UInt32& outRows, Float32& spacing );

    /**
     *  Resamples a picture of 'width' by 'height' values (row 0 first) whose neighbours lie 'spacingX' and 'spacingZ' apart to
     *  'outWidth' by 'outHeight' values 'spacing' apart. 'cells': the values are cells (texel centres at half a spacing), else
     *  vertices (the first value at 0). 'nearest': the nearest value, else bilinear. Positions beyond the picture take its edge.
     */
    static void ResampleToSquare( const GUCEF::vector< Float32 >& source, UInt32 width, UInt32 height, Float32 spacingX, Float32 spacingZ,
                                  UInt32 outWidth, UInt32 outHeight, Float32 spacing, bool cells, bool nearest, GUCEF::vector< Float32 >& out );

    /**
     *  The hole picture of page (pageX, pageZ) from the holes of the cooked grid ('width' by 'height' values, row 0 at z 0; the values
     *  are the weights of the source, the runtime compares the filtered value with the hole threshold): per quad a picture of
     *  pageQuads square, else of pageQuads + 1 square; values beyond the holes picture are 0. Returns whether the page has a value of
     *  'minimum' (the smallest hole value, see the hole threshold of the terrain) or more
     */
    static bool CutPageHoles( const GUCEF::vector< UInt8 >& holes, UInt32 width, UInt32 height, bool perQuad, UInt32 pageQuads,
                              UInt32 pageX, UInt32 pageZ, GUCEF::vector< UInt8 >& out, UInt8 minimum = 128 );

    /**
     *  The grass weight picture of page (pageX, pageZ) from the weights of the vertices of the cooked grid ('width' by 'height' values,
     *  row 0 at z 0): pageQuads + 1 square, values beyond the grid are 0. Returns whether the page has a weight above 0
     */
    static bool CutPageWeights( const GUCEF::vector< UInt8 >& weights, UInt32 width, UInt32 height, UInt32 pageQuads,
                                UInt32 pageX, UInt32 pageZ, GUCEF::vector< UInt8 >& out );

    private:

    struct SGrid;
    struct SLayerTextures;
    struct SGrassLink;
    struct SGrassMapEntry;

    /** Where a grass type is: the foliage definition and the name of the grass type in it; false (reported) when the grass type of 'objectPath' cannot be linked */
    bool MakeGrassLink( const CORE::CString& objectPath, const CORE::CString& vfsPath, const CORE::CString& foliageFile,
                        const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes, SGrassLink& link ) const;

    /**
     *  Cooks the grass maps of the terrain: the pictures of the pages are written and the entries made. 'pageLayers' holds per page
     *  (row by row) the layers it uses. The maps that cannot be linked or read are reported and left out
     */
    bool CookGrassMaps( const ASSETCONVERTER::CAssetTerrain& terrain, const CORE::CString& subject, const SGrid& grid, bool resampled,
                        Float32 spacingX, Float32 spacingZ, UInt32 nx, UInt32 nz, Float32 spacing, UInt32 quads, UInt32 pagesX, UInt32 pagesZ,
                        const GUCEF::vector< GUCEF::vector< UInt32 > >& pageLayers, const CORE::CString& foliageFile,
                        const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes, GUCEF::vector< SGrassMapEntry >& entries,
                        CORE::CString::StringVector& references, CORE::CString::StringVector& files );

    /** Adds 'link' to 'links' unless it is there; whether it was added */
    static bool AddUniqueLink( GUCEF::vector< SGrassLink >& links, const SGrassLink& link );

    /** A picture of the cooked textures as the composite blend reads it, kept after the first read */
    class SCachedPicture
    {
        public:

        bool ok;
        UInt32 width;
        UInt32 height;
        GUCEF::vector< UInt8 > bytes;       /**< RGBA for a colour read, one channel for a grey read */
        CORE::CString problem;
        SCachedPicture( void ) : ok( false ), width( 0 ), height( 0 ), bytes(), problem() {}
    };
    typedef GUCEF::map< CORE::CString, SCachedPicture > TPictureMap;

    /** CTerrainMeshBuilder readers of the cooked pictures (resource names of the cooked files) */
    static bool ReadCookedColour( void* user, const CORE::CString& resourceName, const CORE::CString& resourceGroup,
                                  GUCEF::vector< UInt8 >& rgba, UInt32& width, UInt32& height, CORE::CString& problem );
    static bool ReadCookedGrey( void* user, const CORE::CString& resourceName, const CORE::CString& resourceGroup,
                                GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem );

    /** Reads a cooked picture through the cache: 'colour' keeps RGBA, else the first channel */
    const SCachedPicture& GetCookedPicture( const CORE::CString& resourceName, bool colour );

    /** Writes the composite picture of every page and names it in the page; pages whose pictures cannot be read are reported and keep none */
    /** The slices of the pictures of all layers, see SetWriteSlices() */
    bool CookSlices( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition& definition, const CORE::CString& subject, TReferenceCallback addReference, void* context,
                     CORE::CString::StringVector& references, CORE::CString::StringVector& files );

    bool CookComposites( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition& definition, const CORE::CString& subject, TReferenceCallback addReference, void* context,
                         CORE::CString::StringVector& references, CORE::CString::StringVector& files );

    bool MakeFlatTextures( const ASSETCONVERTER::CAssetMaterial* material, SLayerTextures& textures );

    bool CookLayerTextures( const ASSETCONVERTER::CAssetTerrainLayer& layer, const ASSETCONVERTER::CAssetScene& scene, SLayerTextures& textures );

    bool CookSurface( const ASSETCONVERTER::CAssetTerrainLayer& layer, const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMaterial& material, SLayerTextures& textures );

    /** The path of a plain picture of a texture: its baked file, its first source when its operations change no texels, else its operations run into a picture beside the cooked files */
    bool ResolveTexture( const ASSETCONVERTER::CAssetTexture& texture, const CORE::CString& layerName, const CORE::CString& slot, CORE::CString& path );

    /** The same for a texture of a material; false when the reference is not used */
    bool ResolveReference( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& layerName,
                           const CORE::CString& slot, CORE::CString& path );

    /** Reads the first channel of a picture into the cooked layout of the grid ('width' by 'height' values read through 'grid') */
    static bool LoadGridPicture( const CORE::CString& path, const SGrid& grid, bool cells, GUCEF::vector< Float32 >& values, CORE::CString& problem );

    bool WriteGreyPicture( const CORE::CString& name, const GUCEF::vector< UInt8 >& texels, UInt32 width, UInt32 height, TReferenceCallback addReference, void* context );

    CORE::CString WriteFlatTexture( const CORE::CString& stem, UInt8 r, UInt8 g, UInt8 b, UInt8 a );

    CTerrainCooker( const CTerrainCooker& src );              /**< not implemented */
    CTerrainCooker& operator=( const CTerrainCooker& src );   /**< not implemented */

    private:

    OGRECOMMON::COutputNames& m_names;
    ASSETCONVERTER::CTextureCooker& m_textures;
    CORE::CString m_resourcePath;
    ASSETCONVERTER::CConversionReport& m_report;
    UInt32 m_maxLayers;
    UInt32 m_textureArraySize;
    bool m_writeSlices;
    UInt32 m_compositeTexelsPerQuad;
    UInt32 m_formatVersion;
    TPictureMap m_pictures;
    CORE::CString m_graphCodec;
    GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection > m_collections;
    bool m_hasCollections;
    Float32 m_offset[ 2 ];
    CORE::CString m_base;                       /**< the stem of the files of the terrain of the last Cook() */
    CORE::CString::StringSet m_reported;        /**< the resource names of the textures reported already */
    TReferenceCallback m_addReference;
    void* m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H ? */
