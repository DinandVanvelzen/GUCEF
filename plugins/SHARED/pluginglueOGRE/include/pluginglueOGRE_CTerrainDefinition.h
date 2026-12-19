/*
 *  pluginglueOGRE: The definition of a terrain: heights, layers and pages, the data of a ".gupterrain" file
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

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
 *  A terrain as the runtime builds it: a grid of 16 bit heights (a raw ".r16" file, little endian, row major, row 0 first),
 *  cut in square pages of pageQuads quads (a power of two; pages of pageQuads + 1 vertices), with per page the layers it uses
 *  and one blend image per layer except the first (the base). Stored as "<name>.gupterrain.<codec>" ("format": "gupterrain"):
 *  the data store codec is the last extension of the file name, a name that ends in ".gupterrain" is read as JSON.
 *
 *  The grid: column c lies at x = c * spacing and row r at z = r * spacing in the local space of the node of the terrain, the
 *  height of a sample is bias + scale * sample along +Y. Page (i, j) covers the columns i * pageQuads .. (i + 1) * pageQuads
 *  and the rows j * pageQuads .. (j + 1) * pageQuads. The heights file holds the padded grid of
 *  pagesX * pageQuads + 1 columns by pagesZ * pageQuads + 1 rows, so 'columns' and 'rows' are at least that many.
 *  This class holds data only and has no dependency on the Ogre terrain component.
 *
 *  The layer textures repeat in the local space of the node: a point (x, z) of the grid samples a layer at
 *  rotate( (x + offset[0], z + offset[1]), rotation ) / (repeat, repeatZ), continuous over the page borders.
 *  Version 1 documents have none of the members of version 2 and read with their defaults. A definition writes the version
 *  of 'formatVersion': version 1 holds the heights, the foliage file, the layers with name, textures, repeat and grass type names, and the pages with layers and blend
 *  images; GetVersion2Features() names what a definition holds beyond that.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CTerrainDefinition : public CORE::CIDataNodeSerializable
{
    public:

    static const char* const FormatName;        /**< "gupterrain" */
    static const UInt32 FormatVersion = 2;
    static const char* const FileExtension;     /**< "gupterrain": the first of the two extensions, the codec is the second */
    static const char* const DefaultCodec;      /**< "json": the codec of a file name that ends in the format extension */

    static const char* const BlendWeight;           /**< "weight": the blend images are the weights */
    static const char* const BlendHeight;           /**< "height": the weights are modified by the layer heights by the rule of Unreal */
    static const char* const BlendHeightTransition; /**< "heightTransition": the weights are modified by the layer heights by the rule of Unity */
    static const char* const BlendAlpha;            /**< "alpha": the blend image is the opacity of the layer, lerped over the blend of the layers that are not alpha layers, in layer order; the base layer of a page blends by weight */
    static const char* const DensityInstanceCount;  /**< "instanceCount": a texel of a detail density picture is a number of instances in its cell */
    static const char* const DensityCoverage;       /**< "coverage": a texel / 255 is the share of the density of the grass type */

    static const char* const GrassModeWeight;       /**< "weight": a texel / 255 of a grass map is the weight of the grass type (Unreal grass weight) */

    /** The grass type a layer or a grass map links to: the grass type 'grassType' of the foliage definition (resource name) 'foliage' */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SGrassLink
    {
        CORE::CString foliage;                  /**< resource name of a ".gupfoliage" file */
        CORE::CString grassType;                /**< name of the grass type in it */
        SGrassLink( void );
    };
    typedef GUCEF::vector< SGrassLink > TGrassLinkVector;

    /** A layer of the terrain (a record of the file): its textures, the length of one repeat and how it blends with the layers below */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SLayer
    {
        CORE::CString name;
        CORE::CString albedoSpecular;           /**< resource name: albedo in RGB, specular in A */
        CORE::CString normalHeight;             /**< resource name: normal in RGB, height in A */
        Float32 repeat;                         /**< world length of one repeat of the textures along x, metres */
        CORE::CString::StringVector grassTypes; /**< names of the grass types (of the foliage file of the terrain) that grow on the layer */
        Float32 repeatZ;                        /**< metres per repeat along z; 0: the same as repeat */
        Float32 offset[ 2 ];                    /**< metres added to the terrain-local x, z before dividing by the repeat */
        Float32 rotation;                       /**< radians, rotation of the layer UVs about the terrain-local origin */
        CORE::CString surface;                  /**< resource name: R metallic, G roughness, B occlusion; empty: none */
        CORE::CString albedoSpecularSlice;      /**< resource name: the picture again as a block compressed slice of a texture array (CGupTerrainLayerArrays::GetCompressed); empty: none */
        CORE::CString normalHeightSlice;        /**< as albedoSpecularSlice */
        CORE::CString surfaceSlice;             /**< as albedoSpecularSlice; also for a layer without a surface when another layer has one */
        CORE::CString blend;                    /**< BlendWeight (default), BlendHeight, BlendHeightTransition or BlendAlpha */
        Float32 heightTransition;               /**< the transition of BlendHeightTransition in the 0..1 height space; 0.1 */
        TGrassLinkVector grass;                 /**< the grass types that grow on the layer, with their foliage definitions */
        CORE::CString materialGraph;            /**< resource name of a "<name>.gupmatgraph.<codec>" whose pixel stage gives the surface of the layer (CGupTerrainSurface); empty: the pictures */

        SLayer( void );
    };
    typedef GUCEF::vector< SLayer > TLayerVector;

    /** A page: its place, the layers it uses (indices into the layers of the terrain, base first) and the blend images of all but the base */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SPage
    {
        UInt32 x;
        UInt32 z;
        GUCEF::vector< UInt32 > layers;
        CORE::CString::StringVector blend;      /**< resource names of 8 bit grey images of pageQuads + 1 square: one per layer after the first */
        CORE::CString holes;                    /**< resource name of an 8 bit picture, 255 hole; empty: no holes on the page */
        CORE::CString composite;                /**< resource name of an 8 bit RGBA picture of the colour of the page for the mesh terrain, compositeTexelsPerQuad * pageQuads square, row 0 at the smallest z; empty: the runtime blends it from the layers */

        SPage( void );
    };
    typedef GUCEF::vector< SPage > TPageVector;

    /** A painted density map (a record of the file) that feeds the grass at run time */
    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SDetail
    {
        public:

        CORE::CString name;
        CORE::CString grassType;                /**< name of a grass type of the foliage file */
        CORE::CString density;                  /**< resource name of the 8 bit density picture, resolution x resolution, row 0 at z = 0 */
        UInt32 resolution;
        CORE::CString mode;                     /**< DensityInstanceCount (default) or DensityCoverage */
        Float32 densityScale;                   /**< multiplies the instances; 1 */
        Float32 extent[ 2 ];                    /**< metres along x and z from the origin of the cooked grid that the picture covers */
        Float32 visibleTo;                      /**< metres, 0: no limit */

        SDetail( void );
    };
    typedef GUCEF::vector< SDetail > TDetailVector;

    /** The weight of a grass type over the terrain: per page a picture or a layer (a record of the file) */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SGrassMap
    {
        SGrassLink grass;
        CORE::CString mode;                     /**< GrassModeWeight */
        CORE::CString::StringVector pages;      /**< per page in the order of 'pages' (row by row): the resource name of an 8 bit picture of pageQuads + 1 square (the weight at the vertices), "layer:<i>" (the weight of layer i of the terrain), or empty (no weight on the page) */
        SGrassMap( void );
    };
    typedef GUCEF::vector< SGrassMap > TGrassMapVector;

    CORE::CString name;
    CORE::CString heightFile;                   /**< resource name of the raw heights */
    CORE::CString foliageFile;                  /**< resource name of the ".gupfoliage" file that holds the grass types the layers name; empty for none */
    UInt32 columns;                             /**< samples per row of the heights file */
    UInt32 rows;
    Float32 heightScale;
    Float32 heightBias;
    Float32 spacing;                            /**< metres between neighbouring vertices, equal along x and z */
    UInt32 pageQuads;
    UInt32 pagesX;
    UInt32 pagesZ;
    TLayerVector layers;
    TPageVector pages;
    CORE::CString::StringVector approximations; /**< what the cooker left out or approximated, as text */
    bool holesPerQuad;                          /**< page hole pictures are pageQuads square (one texel per quad, nearest) instead of pageQuads + 1 (per vertex, linear) */
    Float32 holeThreshold;                      /**< a point of a page is a hole where the (filtered) value of the hole picture is at least holeThreshold (0..1, exclusive of 0); 0.5 */
    bool castShadows;                           /**< true */
    Float32 maxPixelError;                      /**< the level of detail: screen pixels of height error; 0: the builder default */
    Float32 compositeMapDistance;               /**< metres beyond which the composite map is drawn; 0: the builder default */
    Float32 lod0ScreenSize;                     /**< mesh terrain: the screen size (share of the viewport height) at which the first step down of the level of detail of a tile starts; 0: the builder default */
    Float32 lod0Distribution;                   /**< mesh terrain: the distribution of the first step; 0: the builder default */
    Float32 lodDistribution;                    /**< mesh terrain: the factor between the steps; 0: the builder default */
    UInt32 compositeTexelsPerQuad;              /**< texels per quad of the composite pictures of the pages; 0 when no page has one */
    UInt32 formatVersion;                       /**< the version that Serialize() writes, 1 or 2 (FormatVersion); a loaded document keeps its own */
    UInt32 textureArraySize;                    /**< texels along both sides of a slice of the layer texture arrays, every layer picture is resampled to it; 0: the largest side of the layer pictures rounded up to a power of two */
    TDetailVector details;
    TGrassMapVector grassMaps;                  /**< the weight maps of the grass types over the terrain */

    CTerrainDefinition( void );
    CTerrainDefinition( const CTerrainDefinition& src );
    virtual ~CTerrainDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CTerrainDefinition& operator=( const CTerrainDefinition& src );

    /**
     *  A height file and a grid of at least pagesX * pageQuads + 1 by pagesZ * pageQuads + 1 samples, a positive spacing, a
     *  pageQuads that is a power of two of at least 2, layers with their textures, pagesX * pagesZ pages with distinct places
     *  inside the page grid, each with at least one layer, layer indices inside the layers and one blend image per layer but the first;
     *  known blend names with a finite heightTransition >= 0, finite offsets and rotations, a repeatZ >= 0, lod values >= 0, and details
     *  with a name of a grass type, a density picture of a resolution > 0, a known mode, a positive extent, with a foliage file;
     *  finite level of detail values >= 0, composite pictures only with compositeTexelsPerQuad > 0, a formatVersion of 1 or 2
     */
    bool Validate( CORE::CString& problem ) const;

    /**
     *  What the definition holds that a version 1 document cannot: one text per feature that is not at its default (layer repeat
     *  along z, offset, rotation, surface, compressed slices, blend mode, material graph, grass links, holes, details, grass maps, composite pictures,
     *  the shadow, level of detail and texture array settings). Empty: version 1 loses nothing.
     */
    void GetVersion2Features( CORE::CString::StringVector& features ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The data store codec of a file name: its last extension; DefaultCodec for a name that ends in ".gupterrain" or has no extension */
    static CORE::CString GetCodecOfFileName( const CORE::CString& fileName );

    /** The smallest value (1..255) of a byte of a hole picture that is a hole at a threshold (0..1): the byte is a hole when it is at least threshold * 255 */
    static UInt8 GetHoleMinimum( Float32 threshold );

    /** The smallest hole value of this terrain */
    UInt8 GetHoleMinimum( void ) const;

    /** Reads a ".gupterrain.<codec>" (or ".gupterrain") file at a VFS path with the codec of its name and validates it; 'problem' says why not */
    static bool Load( const CORE::CString& vfsPath, CTerrainDefinition& out, CORE::CString& problem );

    /** The same for a definition that is read from an access, with the codec of 'fileName' (the resource name, for example) */
    static bool Load( CORE::CIOAccess& access, const CORE::CString& fileName, CTerrainDefinition& out, CORE::CString& problem );

    /** The same for a definition in the DefaultCodec */
    static bool Load( CORE::CIOAccess& access, CTerrainDefinition& out, CORE::CString& problem );

    /** Writes the definition to a VFS path with the codec of its name; false for an invalid definition */
    static bool Save( const CORE::CString& vfsPath, const CTerrainDefinition& definition, CORE::CString& problem );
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */
