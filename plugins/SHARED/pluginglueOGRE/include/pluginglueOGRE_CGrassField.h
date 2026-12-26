/*
 *  pluginglueOGRE: The grass of a terrain, paged around the camera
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


#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H
#define GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#ifndef GUCEF_SFX_CFOLIAGEDEFINITION_H
#include "gucefSFX_CFoliageDefinition.h"
#define GUCEF_SFX_CFOLIAGEDEFINITION_H
#endif /* GUCEF_SFX_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H
#include "pluginglueOGRE_CGrassCellJob.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#include "OgreVector.h"

namespace Ogre {
class SceneManager;
class SceneNode;
}

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/**
 *  The grass of one terrain, made as the camera moves. The grass types that grow on the terrain are the grass maps of its
 *  definition (a weight per page picture, or the weight of a layer) and the grass types that its layers link to; every
 *  grass type of a foliage definition has varieties, and every variety of every source is paged on its own: the square cells of
 *  SSettings::cellSize in the local space of the terrain whose distance to the camera (in the horizontal plane) is within the
 *  visible range of the variety (SType::visibleTo times SSettings::viewDistanceScale, SSettings::defaultViewDistance for a
 *  variety without a range) exist; a cell stays until it is further than the range plus SSettings::releaseMargin.
 *
 *  A cell is made in three steps. The main thread reads the weight pages that the cell reaches (once per page, kept in a cache
 *  of SSettings::maxCachedPages pages) and starts a CGrassCellJob on the task system, a thread pool of the task manager
 *  (without a pool the job runs in Update()). The job places the instances with CGrassScatter, from the CPU copy of the heights
 *  and the weight pages: the same cell gives the same instances on every run, because the seed is made of the terrain name, the
 *  grass type, the variety and the cell. Update() then builds the finished cells nearest first as one CInstancedCellRenderable
 *  per mesh entity (CInstanceBatchBuilder), at most SSettings::maxCellsPerUpdate cells and SSettings::maxInstancesPerUpdate
 *  instances per call, so that the frame time of the upload is bounded. The objects of a cell that goes away are taken out of
 *  the scene and its memory (cell, job and instance list) is kept for the next cell.
 *
 *  What cannot be exact is refused by name (GetRefusals()) and the source is left out: a grass map with a mode other than
 *  "weight", a weight of a layer whose blend mode needs the heights of the layer textures (height, heightTransition, alpha), a
 *  grass type or foliage definition that does not exist, a variety without a mesh.
 *
 *  The attach API: Attach() with the scene, the node of the terrain (the field makes its objects below it, in the local space of
 *  the terrain), its definition and the CPU heights; Update() every frame with the camera; Detach() before the terrain node or the
 *  scene goes. The page pictures are read through SSettings::imageReader, by default from the Ogre resource group of Attach().
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGrassField
{
    public:

    /** Reads an 8 bit grey picture of a resource group, row 0 first: 'size' is its side, which has to be a square; false with a text in 'problem' */
    typedef bool ( *TImageReader )( void* user, const CORE::CString& resourceName, const CORE::CString& resourceGroup, GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem );

    /** Gives the foliage definition of a resource name; false with a text in 'problem' */
    typedef bool ( *TFoliageLookup )( void* user, const CORE::CString& resourceName, SFX::CFoliageDefinition& out, CORE::CString& problem );

    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SSettings
    {
        public:

        Float32 cellSize;                       /**< metres, the side of a cell; 32 */
        Float32 defaultViewDistance;            /**< metres, the range of a variety without visibleTo; 150 */
        Float32 viewDistanceScale;              /**< multiplies visibleTo (the cull distance scale of the quality settings); 1 */
        Float32 releaseMargin;                  /**< metres beyond the range that a cell is kept; 8 */
        UInt32 maxCellsPerUpdate;               /**< the most cells built per Update(); 2 */
        UInt32 maxInstancesPerUpdate;           /**< the most instances built per Update(), the cell that reaches it included; 0: no limit */
        UInt32 maxJobsInFlight;                 /**< the most cells being generated at once; 4 */
        UInt32 maxInstancesPerCell;             /**< a cell keeps at most this many instances; 0: no limit; 20000 */
        UInt32 maxCachedPages;                  /**< the weight pages that stay in memory; 64 */
        Float32 lodDitherBand;                  /**< CInstanceBatchBuilder::SetLodDitherBand() */
        bool useTaskSystem;                     /**< generate on the task manager, else in Update(); true */
        CORE::CString threadPoolName;           /**< the thread pool of the jobs; "GucefGrass" */
        TImageReader imageReader;               /**< NULL: Ogre::Image from the resource group */
        void* imageReaderUser;
        TFoliageLookup foliageLookup;           /**< NULL: the definitions given to AddFoliage(), then the VFS path that is the resource name */
        void* foliageLookupUser;

        SSettings( void );
    };

    /** A grass type of a foliage definition with the weight it grows with */
    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SSource
    {
        public:

        CORE::CString foliage;                              /**< resource name of the foliage definition */
        CORE::CString grassType;
        CORE::CString seedName;                             /**< the grass type name of CGrassScatter::CellSeed(): the grass type, with "#<n>" for the n-th source of the same grass type after the first */
        SFX::CFoliageDefinition::TTypeVector varieties;
        CORE::CString::StringVector pageWeights;            /**< per page of the grid (pageZ * pagesX + pageX): a picture, "layer:<i>" or empty */
        Int32 detail;                                       /**< the index of the detail layer of the definition that this source is; -1: a grass map or layer link, with page weights */
        CORE::CString detailDensity;                        /**< resource name of the density picture of the detail layer */
        UInt32 detailResolution;
        bool detailAsCount;                                 /**< the picture holds counts of instances per cell (mode instanceCount), else shares (mode coverage) */
        Float32 detailScale;
        Float32 detailExtent[ 2 ];                          /**< metres that the picture covers along x and z */
        Float32 detailVisibleTo;                            /**< metres, the cull distance of the detail layer; 0: that of the varieties */
        SSource( void );
    };
    typedef GUCEF::vector< SSource > TSourceVector;

    /** A cell of a variety of a source */
    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SCellKey
    {
        public:

        UInt32 source;
        UInt32 variety;
        Int32 x;
        Int32 z;
        SCellKey( void );
        SCellKey( UInt32 s, UInt32 v, Int32 cx, Int32 cz );
        bool operator<( const SCellKey& other ) const;
        bool operator==( const SCellKey& other ) const;
    };

    CGrassField( void );
    ~CGrassField();

    /** The settings take effect at the next Attach() */
    void SetSettings( const SSettings& settings );
    const SSettings& GetSettings( void ) const;

    /** Makes a foliage definition known by its resource name (the 'foliage' of the links and the foliageFile of the definition) */
    void AddFoliage( const CORE::CString& resourceName, const SFX::CFoliageDefinition& definition );

    /**
     *  Starts the grass of a terrain: reads the sources, copies the heights, takes the thread pool. 'terrainNode' is the node of the grid
     *  of the terrain (column c at x = c * spacing, row r at z = r * spacing in its space). False with a text in 'problem' for an
     *  invalid definition, too few samples, or when it is attached already. A terrain without a usable source attaches and has no cells.
     */
    bool Attach( Ogre::SceneManager& scene, Ogre::SceneNode& terrainNode, const CTerrainDefinition& definition,
                 const GUCEF::vector< UInt16 >& samples, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Waits for the jobs, takes everything out of the scene and frees the memory; does nothing when not attached */
    void Detach( void );

    bool IsAttached( void ) const;

    /** Pages the cells for a camera at a point of the local space of the terrain (the height is not used), builds the finished ones */
    void Update( Float32 cameraX, Float32 cameraZ );

    /** The same for a camera position in the world */
    void Update( const Ogre::Vector3& cameraInWorld );

    /** The cells that are built or empty (nothing to build), those being generated or waiting for their build, and those that failed */
    UInt32 GetLiveCellCount( void ) const;
    UInt32 GetPendingCellCount( void ) const;
    UInt32 GetFailedCellCount( void ) const;

    /** The cells of a source and variety that are built or empty */
    UInt32 GetLiveCellCount( UInt32 source, UInt32 variety ) const;

    /** The instances that are in the scene */
    UInt32 GetInstanceCount( void ) const;

    /** The cells and instances built by the last Update() */
    UInt32 GetCellsBuiltByLastUpdate( void ) const;
    UInt32 GetInstancesBuiltByLastUpdate( void ) const;

    /** The cells generated, built and released since Attach() */
    UInt32 GetGeneratedCellCount( void ) const;
    UInt32 GetReleasedCellCount( void ) const;

    /** The cells (with their jobs) that wait in the pool for reuse */
    UInt32 GetPooledCellCount( void ) const;

    /** The cells made, ever: the pooled, the live and the pending; a pool that works keeps this near the most that were needed at once */
    UInt32 GetAllocatedCellCount( void ) const;

    /** The weight pages in memory */
    UInt32 GetCachedPageCount( void ) const;

    /** The jobs that ran in Update() instead of the task system */
    UInt32 GetSynchronousJobCount( void ) const;

    /** Whether no cell is being generated or waits for its build */
    bool IsIdle( void ) const;

    UInt32 GetSourceCount( void ) const;
    const SSource* GetSource( UInt32 index ) const;

    /** What was left out, as text: one entry per source or variety */
    const CORE::CString::StringVector& GetRefusals( void ) const;

    /** The first text of a cell that failed to build */
    const CORE::CString& GetLastProblem( void ) const;

    /** The batch builder, to inspect what is drawn */
    const CInstanceBatchBuilder& GetBuilder( void ) const;

    /** The names of the batch of a cell: unique per terrain, source, variety and cell */
    CORE::CString GetCellName( const SCellKey& key ) const;

    /**
     *  The sources of a terrain: one per grass map (modes other than "weight" refused), and one per layer grass link that no grass
     *  map names by "layer:<i>". 'refusals' is replaced by one text per source that is left out. Pure: needs no render system.
     */
    static void BuildSources( const CTerrainDefinition& definition, TFoliageLookup lookup, void* lookupUser,
                              TSourceVector& sources, CORE::CString::StringVector& refusals );

    /**
     *  The cells of the grid within 'range' metres (horizontal distance to the cell square) of a camera point, inside the extent
     *  0 .. extentX by 0 .. extentZ, nearest first and for equal distance by z then x. A negative range or an extent of 0 gives none.
     */
    static void SelectCells( Float32 cameraX, Float32 cameraZ, Float32 range, Float32 cellSize, Float32 extentX, Float32 extentZ,
                             GUCEF::vector< Int32 >& cellsX, GUCEF::vector< Int32 >& cellsZ );

    /** The horizontal distance from a point to the square of a cell */
    static Float32 GetCellDistance( Float32 cameraX, Float32 cameraZ, Int32 cellX, Int32 cellZ, Float32 cellSize );

    private:

    struct SCell;
    struct SPageData;
    typedef GUCEF::map< SCellKey, SCell* > TCellMap;
    typedef GUCEF::map< UInt64, SPageData* > TPageMap;
    typedef GUCEF::map< UInt32, GUCEF::vector< UInt8 >* > THoleMap;

    CGrassField( const CGrassField& src );              /**< not implemented */
    CGrassField& operator=( const CGrassField& src );   /**< not implemented */

    Float32 GetRange( const SSource& source, const SFX::CFoliageDefinition::SType& variety ) const;
    SPageData* GetDetailPicture( UInt32 source );
    bool IsWanted( const SCellKey& key, Float32 cameraX, Float32 cameraZ, Float32 margin ) const;
    bool HasWeightOn( const SSource& source, Int32 cellX, Int32 cellZ ) const;
    SPageData* GetPage( UInt32 source, UInt32 pageX, UInt32 pageZ );
    const GUCEF::vector< UInt8 >* GetHoles( UInt32 pageX, UInt32 pageZ );
    bool ReadPicture( const CORE::CString& name, GUCEF::vector< UInt8 >& bytes, UInt32& size, UInt32 expectedSize, CORE::CString& problem ) const;
    bool LoadLayerWeights( UInt32 gridIndex, UInt32 layer, GUCEF::vector< UInt8 >& weights );
    void Refuse( const CORE::CString& text );
    SCell* AcquireCell( void );
    void ReleaseCell( SCell* cell );
    bool StartJob( SCell& cell, const SCellKey& key );
    void EndJob( SCell& cell );
    bool BuildCell( SCell& cell );
    void DropCell( TCellMap::iterator& cell );
    void TrimPages( void );
    void WaitForJobs( void );

    SSettings m_settings;
    CORE::CString::StringVector m_foliageNames;
    GUCEF::vector< SFX::CFoliageDefinition > m_foliage;
    Ogre::SceneManager* m_scene;
    Ogre::SceneNode* m_node;
    CORE::CString m_resourceGroup;
    CTerrainDefinition m_definition;
    GUCEF::vector< UInt16 > m_samples;
    GUCEF::vector< Int32 > m_pageOfGrid;                /**< per page of the grid: the index in the pages of the definition, -1 for none */
    TSourceVector m_sources;
    CORE::CString::StringVector m_refusals;
    CORE::CString m_lastProblem;
    CInstanceBatchBuilder m_builder;
    TCellMap m_cells;
    GUCEF::vector< SCell* > m_pool;
    UInt32 m_allocatedCells;
    TPageMap m_pages;
    THoleMap m_holes;
    CORE::ThreadPoolPtr m_threadPool;
    UInt64 m_updateCounter;
    UInt32 m_generated;
    UInt32 m_released;
    UInt32 m_failed;
    UInt32 m_synchronousJobs;
    UInt32 m_cellsBuilt;
    UInt32 m_instancesBuilt;
    UInt32 m_pendingCount;
};

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H ? */
