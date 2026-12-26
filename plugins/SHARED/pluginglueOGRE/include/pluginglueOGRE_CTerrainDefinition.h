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

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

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
 *  This class holds data only and has no dependency on the Ogre terrain component. Both Ogre lines compile it, each in its own namespace.
 *
 *  The layer textures repeat in the local space of the node: a point (x, z) of the grid samples a layer at
 *  rotate( (x + offset[0], z + offset[1]), rotation ) / (repeat, repeatZ), continuous over the page borders.
 *  Version 1 documents have none of the members of version 2 and read with their defaults. A definition writes the version
 *  of 'formatVersion': version 1 holds the heights, the foliage file, the layers with name, textures, repeat and grass type names, and the pages with layers and blend
 *  images; GetVersion2Features() names what a definition holds beyond that.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CTerrainDefinition : public CORE::CIDataNodeSerializable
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
    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CGrassLink
    {
        public:

        CGrassLink( void );

        /** Resource name of a ".gupfoliage" file */
        const CORE::CString& GetFoliage( void ) const { return m_foliage; }
        void SetFoliage( const CORE::CString& value ) { m_foliage = value; }

        /** Name of the grass type in it */
        const CORE::CString& GetGrassType( void ) const { return m_grassType; }
        void SetGrassType( const CORE::CString& value ) { m_grassType = value; }

        private:

        CORE::CString m_foliage;
        CORE::CString m_grassType;
    };
    typedef GUCEF::vector< CGrassLink > TGrassLinkVector;

    /** A layer of the terrain (a record of the file): its textures, the length of one repeat and how it blends with the layers below */
    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CLayer
    {
        public:

        CLayer( void );

        const CORE::CString& GetName( void ) const { return m_name; }
        void SetName( const CORE::CString& value ) { m_name = value; }

        /** Resource name: albedo in RGB, specular in A */
        const CORE::CString& GetAlbedoSpecular( void ) const { return m_albedoSpecular; }
        void SetAlbedoSpecular( const CORE::CString& value ) { m_albedoSpecular = value; }

        /** Resource name: normal in RGB, height in A */
        const CORE::CString& GetNormalHeight( void ) const { return m_normalHeight; }
        void SetNormalHeight( const CORE::CString& value ) { m_normalHeight = value; }

        /** World length of one repeat of the textures along x, metres */
        Float32 GetRepeat( void ) const { return m_repeat; }
        void SetRepeat( Float32 value ) { m_repeat = value; }

        /** Names of the grass types (of the foliage file of the terrain) that grow on the layer */
        const CORE::CString::StringVector& GetGrassTypes( void ) const { return m_grassTypes; }
        CORE::CString::StringVector& GetGrassTypes( void ) { return m_grassTypes; }

        /** Metres per repeat along z; 0: the same as repeat */
        Float32 GetRepeatZ( void ) const { return m_repeatZ; }
        void SetRepeatZ( Float32 value ) { m_repeatZ = value; }

        /** Metres added to the terrain-local x, z before dividing by the repeat */
        const Float32* GetOffset( void ) const { return m_offset; }
        Float32* GetOffset( void ) { return m_offset; }
        Float32 GetOffset( UInt32 index ) const { return m_offset[ index ]; }
        void SetOffset( UInt32 index, Float32 value ) { m_offset[ index ] = value; }

        /** Radians, rotation of the layer UVs about the terrain-local origin */
        Float32 GetRotation( void ) const { return m_rotation; }
        void SetRotation( Float32 value ) { m_rotation = value; }

        /** Resource name: R metallic, G roughness, B occlusion; empty: none */
        const CORE::CString& GetSurface( void ) const { return m_surface; }
        void SetSurface( const CORE::CString& value ) { m_surface = value; }

        /** Resource name: the picture again as a block compressed slice of a texture array (CGupTerrainLayerArrays::GetCompressed); empty: none */
        const CORE::CString& GetAlbedoSpecularSlice( void ) const { return m_albedoSpecularSlice; }
        void SetAlbedoSpecularSlice( const CORE::CString& value ) { m_albedoSpecularSlice = value; }

        /** As albedoSpecularSlice */
        const CORE::CString& GetNormalHeightSlice( void ) const { return m_normalHeightSlice; }
        void SetNormalHeightSlice( const CORE::CString& value ) { m_normalHeightSlice = value; }

        /** As albedoSpecularSlice; also for a layer without a surface when another layer has one */
        const CORE::CString& GetSurfaceSlice( void ) const { return m_surfaceSlice; }
        void SetSurfaceSlice( const CORE::CString& value ) { m_surfaceSlice = value; }

        /** BlendWeight (default), BlendHeight, BlendHeightTransition or BlendAlpha */
        const CORE::CString& GetBlend( void ) const { return m_blend; }
        void SetBlend( const CORE::CString& value ) { m_blend = value; }

        /** The transition of BlendHeightTransition in the 0..1 height space; 0.1 */
        Float32 GetHeightTransition( void ) const { return m_heightTransition; }
        void SetHeightTransition( Float32 value ) { m_heightTransition = value; }

        /** The grass types that grow on the layer, with their foliage definitions */
        const TGrassLinkVector& GetGrass( void ) const { return m_grass; }
        TGrassLinkVector& GetGrass( void ) { return m_grass; }
        void SetGrass( const TGrassLinkVector& value ) { m_grass = value; }

        /** Resource name of a "<name>.gupmatgraph.<codec>" whose pixel stage gives the surface of the layer (CGupTerrainSurface); empty: the pictures */
        const CORE::CString& GetMaterialGraph( void ) const { return m_materialGraph; }
        void SetMaterialGraph( const CORE::CString& value ) { m_materialGraph = value; }

        private:

        CORE::CString m_name;
        CORE::CString m_albedoSpecular;
        CORE::CString m_normalHeight;
        Float32 m_repeat;
        CORE::CString::StringVector m_grassTypes;
        Float32 m_repeatZ;
        Float32 m_offset[ 2 ];
        Float32 m_rotation;
        CORE::CString m_surface;
        CORE::CString m_albedoSpecularSlice;
        CORE::CString m_normalHeightSlice;
        CORE::CString m_surfaceSlice;
        CORE::CString m_blend;
        Float32 m_heightTransition;
        TGrassLinkVector m_grass;
        CORE::CString m_materialGraph;
    };
    typedef GUCEF::vector< CLayer > TLayerVector;

    /** A page: its place, the layers it uses (indices into the layers of the terrain, base first) and the blend images of all but the base */
    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CPage
    {
        public:

        CPage( void );

        UInt32 GetX( void ) const { return m_x; }
        void SetX( UInt32 value ) { m_x = value; }

        UInt32 GetZ( void ) const { return m_z; }
        void SetZ( UInt32 value ) { m_z = value; }

        const GUCEF::vector< UInt32 >& GetLayers( void ) const { return m_layers; }
        GUCEF::vector< UInt32 >& GetLayers( void ) { return m_layers; }
        void SetLayers( const GUCEF::vector< UInt32 >& value ) { m_layers = value; }

        /** Resource names of 8 bit grey images of pageQuads + 1 square: one per layer after the first */
        const CORE::CString::StringVector& GetBlend( void ) const { return m_blend; }
        CORE::CString::StringVector& GetBlend( void ) { return m_blend; }
        void SetBlend( const CORE::CString::StringVector& value ) { m_blend = value; }

        /** Resource name of an 8 bit picture, 255 hole; empty: no holes on the page */
        const CORE::CString& GetHoles( void ) const { return m_holes; }
        void SetHoles( const CORE::CString& value ) { m_holes = value; }

        /** Resource name of an 8 bit RGBA picture of the colour of the page for the mesh terrain, compositeTexelsPerQuad * pageQuads square, row 0 at the smallest z; empty: the runtime blends it from the layers */
        const CORE::CString& GetComposite( void ) const { return m_composite; }
        void SetComposite( const CORE::CString& value ) { m_composite = value; }

        private:

        UInt32 m_x;
        UInt32 m_z;
        GUCEF::vector< UInt32 > m_layers;
        CORE::CString::StringVector m_blend;
        CORE::CString m_holes;
        CORE::CString m_composite;
    };
    typedef GUCEF::vector< CPage > TPageVector;

    /** A painted density map (a record of the file) that feeds the grass at run time */
    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CDetail
    {
        public:

        CDetail( void );

        const CORE::CString& GetName( void ) const { return m_name; }
        void SetName( const CORE::CString& value ) { m_name = value; }

        /** Name of a grass type of the foliage file */
        const CORE::CString& GetGrassType( void ) const { return m_grassType; }
        void SetGrassType( const CORE::CString& value ) { m_grassType = value; }

        /** Resource name of the 8 bit density picture, resolution x resolution, row 0 at z = 0 */
        const CORE::CString& GetDensity( void ) const { return m_density; }
        void SetDensity( const CORE::CString& value ) { m_density = value; }

        UInt32 GetResolution( void ) const { return m_resolution; }
        void SetResolution( UInt32 value ) { m_resolution = value; }

        /** DensityInstanceCount (default) or DensityCoverage */
        const CORE::CString& GetMode( void ) const { return m_mode; }
        void SetMode( const CORE::CString& value ) { m_mode = value; }

        /** Multiplies the instances; 1 */
        Float32 GetDensityScale( void ) const { return m_densityScale; }
        void SetDensityScale( Float32 value ) { m_densityScale = value; }

        /** Metres along x and z from the origin of the cooked grid that the picture covers */
        const Float32* GetExtent( void ) const { return m_extent; }
        Float32* GetExtent( void ) { return m_extent; }
        Float32 GetExtent( UInt32 index ) const { return m_extent[ index ]; }
        void SetExtent( UInt32 index, Float32 value ) { m_extent[ index ] = value; }

        /** Metres, 0: no limit */
        Float32 GetVisibleTo( void ) const { return m_visibleTo; }
        void SetVisibleTo( Float32 value ) { m_visibleTo = value; }

        private:

        CORE::CString m_name;
        CORE::CString m_grassType;
        CORE::CString m_density;
        UInt32 m_resolution;
        CORE::CString m_mode;
        Float32 m_densityScale;
        Float32 m_extent[ 2 ];
        Float32 m_visibleTo;
    };
    typedef GUCEF::vector< CDetail > TDetailVector;

    /** The weight of a grass type over the terrain: per page a picture or a layer (a record of the file) */
    class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CGrassMap
    {
        public:

        CGrassMap( void );

        const CGrassLink& GetGrass( void ) const { return m_grass; }
        CGrassLink& GetGrass( void ) { return m_grass; }
        void SetGrass( const CGrassLink& value ) { m_grass = value; }

        /** GrassModeWeight */
        const CORE::CString& GetMode( void ) const { return m_mode; }
        void SetMode( const CORE::CString& value ) { m_mode = value; }

        /** Per page in the order of 'pages' (row by row): the resource name of an 8 bit picture of pageQuads + 1 square (the weight at the vertices), "layer:<i>" (the weight of layer i of the terrain), or empty (no weight on the page) */
        const CORE::CString::StringVector& GetPages( void ) const { return m_pages; }
        CORE::CString::StringVector& GetPages( void ) { return m_pages; }
        void SetPages( const CORE::CString::StringVector& value ) { m_pages = value; }

        private:

        CGrassLink m_grass;
        CORE::CString m_mode;
        CORE::CString::StringVector m_pages;
    };
    typedef GUCEF::vector< CGrassMap > TGrassMapVector;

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

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */
