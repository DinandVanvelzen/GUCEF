/*
 *  pluginglueOGRE: Generating the grass instances of one cell of a terrain, on a worker thread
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


#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H
#include "pluginglueOGRE_CFoliageDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#include "pluginglueOGRE_CInstanceBatchFile.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINHEIGHTSAMPLER_H
#include "pluginglueOGRE_CTerrainHeightSampler.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINHEIGHTSAMPLER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINHEIGHTSAMPLER_H ? */

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/**
 *  The work of one cell of the grass of a terrain for one variety of a grass type: the instances that CGrassScatter places in the
 *  square cell, with the weight of the weight pages and the surface of the CPU copy of the heights. A job reads data that the
 *  caller keeps unchanged until the job is done (the heights, the weight pages) and writes only its own members, so it can run
 *  on any thread, also the calling one. The instances come out in 'batch', in the layout CInstanceBatchBuilder takes: the
 *  positions relative to batch.origin, which lies 1 metre below and beside the smallest corner of the cell and the lowest
 *  instance, so that the positions are not negative and a builder with a cell size above the extent of the batch makes one cell.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGrassCellJob
{
    public:

    /** A page of a weight map: the 8 bit weights at the (pageQuads + 1) squared vertices, row k at z = (pageZ * pageQuads + k) * spacing; and the hole picture of the page */
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SPage
    {
        UInt32 x;
        UInt32 z;
        const GUCEF::vector< UInt8 >* weights;      /**< NULL: no weight on the page */
        const GUCEF::vector< UInt8 >* holes;        /**< NULL: no holes; values from 128 are a hole */
        SPage( void );
    };
    typedef GUCEF::vector< SPage > TPageVector;

    /** The margin in metres between the smallest corner of the cell and the origin of the batch */
    static const Float32 OriginMargin;

    // the input, set by the owner before Run()
    CORE::CString seedTerrain;                      /**< the terrain name of CGrassScatter::CellSeed() */
    CORE::CString seedGrassType;                    /**< the grass type name of CGrassScatter::CellSeed() */
    UInt32 varietyIndex;
    CFoliageDefinition::SType variety;
    Int32 cellX;
    Int32 cellZ;
    Float32 cellSize;
    CTerrainHeightSampler sampler;
    Float32 spacing;
    UInt32 pageQuads;
    UInt32 pagesX;
    UInt32 pagesZ;
    bool holesPerQuad;
    TPageVector pages;                              /**< the pages that the cell reaches */
    UInt32 maxInstances;                            /**< the most instances the cell keeps; 0: no limit */

    // the output
    CInstanceBatchFile::SBatch batch;               /**< the instances; the owner sets its name, mesh and range */
    UInt32 instanceCount;
    bool isDone;                                    /**< set at the end of Run() */

    CGrassCellJob( void );

    /** Places the instances; replaces what an earlier run left in 'batch' and keeps its memory */
    void Run( void );

    /** Empties the output and keeps the memory of 'batch' and 'pages' */
    void Reset( void );

    /** The weight at a point of the terrain from 'pages' (bilinear between the vertices, holes give 0, pages that are not listed give 0) */
    Float32 GetWeight( Float32 x, Float32 z ) const;

    private:

    static Float32 WeightOf( void* user, Float32 x, Float32 z );
    const SPage* FindPage( UInt32 x, UInt32 z ) const;
};

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLJOB_H ? */
