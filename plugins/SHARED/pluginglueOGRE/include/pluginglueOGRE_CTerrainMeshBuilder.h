/*
 *  pluginglueOGRE: The terrain as meshes: tiles of the height grid with levels of detail, skirts, holes and composite page textures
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


#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

namespace Ogre {
class SceneManager;
class SceneNode;
class Entity;
class Camera;
}

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/**
 *  The terrain of a ".gupterrain" definition drawn as ordinary meshes, for the platforms without the Ogre terrain component and as
 *  the fallback of the terrain path: no render system feature beyond a textured mesh is needed. Every page is cut in square tiles of
 *  tileQuads quads. A tile is one mesh with one vertex buffer (the grid vertices of the tile and four rows of skirt vertices, copies of
 *  the border vertices lowered by SOptions::skirtDepth, which hide the cracks between neighbouring tiles of other levels of detail)
 *  and one submesh per level of detail: the level with step s uses every s-th vertex of the grid. Update() shows the submesh of the
 *  level that SelectTileLod() gives for the screen size of the tile. Holes remove the quads whose corners are all hole vertices.
 *
 *  The colour of a page is the composite picture that its definition names (cooked, compositeTexelsPerQuad of the definition texels per quad) or else
 *  a composite texture of SOptions::compositeTexelsPerQuad texels per quad, blended on the CPU from the layer pictures
 *  with the weight rules of CGupTerrainSurface::GetLayerWeights() at the layer coordinates of the surface shader; the material of the
 *  page shows it (lit by the lights of the scene, or unlit with SOptions::lighting false). The surface pictures, the normal pictures
 *  of the layers (only their height in the alpha is read, for the height blend modes), the layer material graphs and the
 *  per-pixel normals of the layers are not part of this path: a layer with a material graph is blended with its pictures.
 *  Everything this class makes is taken out of the scene by Destroy(), which has to run before the parent node or the scene goes.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CTerrainMeshBuilder
{
    public:

    /** Reads an 8 bit RGBA picture of a resource group, row 0 first; false with a text in 'problem' */
    typedef bool ( *TColourReader )( void* user, const CORE::CString& resourceName, const CORE::CString& resourceGroup,
                                     GUCEF::vector< UInt8 >& rgba, UInt32& width, UInt32& height, CORE::CString& problem );

    /** Reads an 8 bit grey picture (a blend image or a hole picture), a square, row 0 first */
    typedef bool ( *TGreyReader )( void* user, const CORE::CString& resourceName, const CORE::CString& resourceGroup,
                                   GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem );

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SOptions
    {
        UInt32 tileQuads;                   /**< quads along a tile, a power of two that divides the quads of a page; 16 */
        UInt32 lodCount;                    /**< levels of detail per tile, level k uses every 2^k-th vertex; at most 1 + log2( tileQuads ); 4 */
        Float32 lod0ScreenSize;             /**< SelectTileLod(): the screen size (share of the viewport height) at which the first step down starts; 0.5 */
        Float32 lod0Distribution;           /**< SelectTileLod(): 1.25 */
        Float32 lodDistribution;            /**< SelectTileLod(): the factor between the steps; 3 */
        Float32 skirtDepth;                 /**< metres; 2 */
        UInt32 compositeTexelsPerQuad;      /**< 2 */
        bool lighting;                      /**< the page materials have lighting on; true */
        TColourReader colourReader;         /**< NULL: Ogre::Image from the resource group */
        TGreyReader greyReader;             /**< NULL: Ogre::Image from the resource group */
        void* readerUser;

        SOptions( void );
    };

    CTerrainMeshBuilder( void );
    ~CTerrainMeshBuilder();

    void SetOptions( const SOptions& options );
    const SOptions& GetOptions( void ) const;

    /**
     *  Makes the tiles of all pages of the definition below 'parent' (the node of the grid of the terrain: column c at x = c * spacing,
     *  row r at z = r * spacing in its space). False with a text in 'problem' for an invalid definition, too few samples or when a
     *  picture cannot be read; what was made stays until Destroy().
     */
    bool Build( const CTerrainDefinition& definition, const GUCEF::vector< UInt16 >& samples, const CORE::CString& resourceGroup,
                Ogre::SceneManager& scene, Ogre::SceneNode& parent, CORE::CString& problem );

    /** Takes the entities, nodes, meshes, textures and materials out of Ogre */
    void Destroy( void );

    /** Chooses the level of detail of every tile for a camera and shows that submesh */
    void Update( const Ogre::Camera& camera );

    UInt32 GetPageCount( void ) const;
    UInt32 GetTileCount( void ) const;
    UInt32 GetTileLod( UInt32 tile ) const;
    UInt32 GetTileLodCount( void ) const;

    /** The entity of a tile; NULL for an index out of range */
    Ogre::Entity* GetTileEntity( UInt32 tile ) const;

    /** The triangles of a level of detail of a tile as built (the grid part and the skirt part); false for an index out of range */
    bool GetTileTriangleCounts( UInt32 tile, UInt32 lod, UInt32& gridTriangles, UInt32& skirtTriangles ) const;

    /** The CPU copy of the composite texture of a page (RGBA, 'size' square); false for an index out of range */
    bool GetPageComposite( UInt32 page, GUCEF::vector< UInt8 >& rgba, UInt32& size ) const;

    /**
     *  The composite texture of a page of the definition: layer l of the page at the layer coordinates of the surface shader
     *  (local x z plus offset, rotated, divided by the repeat lengths; wrapping, bilinear), the shares of the layers by
     *  CGupTerrainSurface::GetLayerWeights() from the blend images (bilinear between their vertices) and the heights of the layer
     *  (alpha of the normal picture; 0 without one). Texel (i, j) of the picture is the centre of the cell of the page at row j (z
     *  increasing). Needs no render system. Build() reads the cooked composite picture of a page instead when its definition has one.
     */
    bool ComposePage( const CTerrainDefinition& definition, UInt32 pageIndex, const CORE::CString& resourceGroup,
                      GUCEF::vector< UInt8 >& rgba, UInt32& size, CORE::CString& problem ) const;

    /**
     *  The indices (triangle list) of the grid part of a tile of tileQuads quads at a level of detail: the vertices of the tile are
     *  (tileQuads + 1) squared, vertex (i, j) is j * (tileQuads + 1) + i; the level takes every lodStep-th vertex along both axes
     *  (lodStep is clamped to tileQuads and rounded down to a power of two). 'holes' has a value per vertex (non zero: hole) or is NULL:
     *  a quad of the level is left out when its four corners are holes. Two triangles per quad, seen from above (+y) counter clockwise.
     */
    static void BuildTileIndices( UInt32 tileQuads, UInt32 lodStep, const UInt8* holes, GUCEF::vector< UInt32 >& indices );

    /** The same for a hole mask per quad (tileQuads squared, non zero: hole): a quad of the level is left out when all the quads it covers are holes */
    static void BuildTileIndicesPerQuad( UInt32 tileQuads, UInt32 lodStep, const UInt8* quadHoles, GUCEF::vector< UInt32 >& indices );

    /**
     *  The skirt of a tile at a level of detail: triangles between the border vertices (every lodStep-th) and their skirt copies.
     *  The skirt vertices follow the (tileQuads + 1) squared grid vertices: the rows of the borders j = 0, j = tileQuads, i = 0 and
     *  i = tileQuads, tileQuads + 1 vertices each, the vertex at position k of border b is (tileQuads + 1)^2 + b * (tileQuads + 1) + k.
     *  The faces point outwards.
     */
    static void BuildSkirtIndices( UInt32 tileQuads, UInt32 lodStep, GUCEF::vector< UInt32 >& indices );

    /**
     *  The vertices of a tile as 8 Float32 each (position, normal, uv), the grid part and then the skirt part, in the local space of
     *  the terrain. The uv covers the page 0 .. 1 with v along +z; the normals are central differences of the samples.
     */
    static void BuildTileVertices( const CTerrainDefinition& definition, const GUCEF::vector< UInt16 >& samples, UInt32 pageX, UInt32 pageZ,
                                   UInt32 tileX, UInt32 tileZ, UInt32 tileQuads, Float32 skirtDepth, GUCEF::vector< Float32 >& vertices );

    /** The largest difference in metres between the heights of a tile ((tileQuads + 1) squared) and the bilinear patches of its level of detail */
    static Float32 TileLodError( const Float32* heights, UInt32 tileQuads, UInt32 lodStep );

    /** The share of the viewport height that a sphere of 'radius' at 'distance' covers for the vertical projection scale 1 / tan( fov / 2 ) */
    static Float32 GetScreenSize( Float32 radius, Float32 distance, Float32 projectionScale );

    /**
     *  The level of detail for a screen size: level k >= 1 starts below lod0ScreenSize / ( lod0Distribution * lodDistribution^( k - 1 ) ).
     *  Never rises with a falling size; 0 for fewer than 2 levels or a distribution that is not above 0.
     */
    static UInt32 SelectTileLod( Float32 screenSize, UInt32 lodCount, Float32 lod0ScreenSize, Float32 lod0Distribution, Float32 lodDistribution );

    private:

    struct STile;
    typedef GUCEF::vector< STile* > TTileVector;

    CTerrainMeshBuilder( const CTerrainMeshBuilder& src );              /**< not implemented */
    CTerrainMeshBuilder& operator=( const CTerrainMeshBuilder& src );   /**< not implemented */

    SOptions m_options;
    Ogre::SceneManager* m_scene;
    Ogre::SceneNode* m_root;
    CORE::CString m_group;
    CORE::CString m_name;
    TTileVector m_tiles;
    CORE::CString::StringVector m_meshes;
    CORE::CString::StringVector m_textures;
    CORE::CString::StringVector m_materials;
    Float32 m_lodValues[ 3 ];                           /**< lod0ScreenSize, lod0Distribution and lodDistribution of the built terrain: those of its definition when above 0, else those of the options */
    GUCEF::vector< GUCEF::vector< UInt8 > > m_composites;
    GUCEF::vector< UInt32 > m_compositeSizes;
    UInt32 m_lodCount;
};

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H ? */
