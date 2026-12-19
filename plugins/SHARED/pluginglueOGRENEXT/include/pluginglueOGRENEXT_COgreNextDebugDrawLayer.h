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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWLAYER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the Ogre classes, which live in a build dependent namespace of OgreNext */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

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

/**
 *  One layer of a debug draw list: nine batches of coloured vertices (three shapes in each of three kinds of occlusion),
 *  kept in memory that is reused from frame to frame, and the three v2 ManualObjects that draw them, one per kind of
 *  occlusion with one section per shape. A ManualObject cannot change the size of a section without making its buffers
 *  again, so every section has a capacity that only grows (6 vertices at least, doubled when a frame needs more) and the
 *  vertices beyond what a frame holds are degenerate (all at the origin, alpha 0). A frame that fits in the capacities
 *  writes the vertices and the indices of the sections again and makes no buffers.
 *
 *  The objects are made when a batch of their occlusion first holds a vertex. The three objects are drawn in three
 *  consecutive render queue groups, solid first, then the hidden parts of x-ray primitives, then the parts in view.
 *
 *  Used by COgreNextDebugDrawRenderer; not part of the interface of the module.
 */
class COgreNextDebugDrawLayer
{
    public:

    /** The three kinds of occlusion, in the order of their render queue groups */
    enum EOcclusion
    {
        OCCLUSION_SOLID = 0 ,
        OCCLUSION_HIDDEN    ,
        OCCLUSION_VISIBLE   ,
        OCCLUSION_COUNT
    };

    /** The shapes of a kind of occlusion, in the order of the sections of its object */
    enum EShape
    {
        SHAPE_TRIANGLES = 0 ,
        SHAPE_SPHERES       ,
        SHAPE_LINES         ,
        SHAPE_COUNT
    };

    enum { SectionCount = OCCLUSION_COUNT * SHAPE_COUNT };
    enum { DatablockCount = OCCLUSION_COUNT * 2 };
    enum { MinimumCapacity = 6 };

    /** The index of a batch: the batches of one occlusion are next to each other */
    static UInt32 GetSectionIndex( UInt32 occlusion, UInt32 shape );

    /** The index in the datablock names of an occlusion and shape: spheres have a datablock of their own, which culls the back faces */
    static UInt32 GetDatablockIndex( UInt32 occlusion, UInt32 shape );

    /**
     *  @param sceneManager the scene manager that makes the objects
     *  @param node the node the objects are attached to
     *  @param datablockNames DatablockCount names of unlit datablocks that exist, see GetDatablockIndex()
     */
    COgreNextDebugDrawLayer( Ogre::SceneManager* sceneManager, Ogre::SceneNode* node, const CORE::CString* datablockNames );

    ~COgreNextDebugDrawLayer();

    /** Starts a frame: nothing is counted, the hidden parts of x-ray primitives get 'hiddenAlpha' (0 to 256) of their alpha */
    void BeginFrame( UInt32 hiddenAlpha );

    /** Counts 'vertices' of a primitive with these flags and shape; every vertex is added with AddVertex() after BeginWrite() */
    void Count( UInt8 flags, UInt32 shape, UInt32 vertices );

    /** Sizes the memory for what was counted */
    void BeginWrite( void );

    /** Adds a vertex of a primitive with these flags and shape: to its batch, and for an x-ray primitive to the batch of its hidden parts as well */
    void AddVertex( UInt8 flags, UInt32 shape, Float32 x, Float32 y, Float32 z, UInt32 colour );

    /**
     *  Writes what was added into the objects; returns the number of sections whose buffers were made. A buffer can be
     *  written once per frame of the vertex array object manager ('frame', its frame count): an object that was written in
     *  this frame already is made again with new buffers.
     */
    UInt32 EndWrite( UInt32 frame );

    /** Draws nothing: the batches are empty; returns the number of sections whose buffers were made */
    UInt32 Clear( UInt32 frame );

    UInt32 GetTotalCount( void ) const;

    /** The vertices of a batch, without the degenerate ones that fill its capacity */
    UInt32 GetVertexCount( UInt32 section ) const;

    UInt32 GetCapacity( UInt32 section ) const;

    /** The colour 0xRRGGBBAA of a vertex of a batch as the last frame wrote it; 0 for a vertex that is not there */
    UInt32 GetVertexColour( UInt32 section, UInt32 vertex ) const;

    /** The object of an occlusion; NULL while none of its batches ever held a vertex */
    Ogre::ManualObject* GetObject( UInt32 occlusion ) const;

    void SetVisible( bool visible );

    /** Whether the colours are written to the vertices as linear light, see COgreNextDebugDrawRenderer::SetLinearLight() */
    void SetLinearLight( bool linear );

    /** The first of the three consecutive render queue groups: solid, hidden, visible */
    void SetRenderQueueGroup( UInt8 queueGroup );

    /** Leaves the objects where they are: for the case that the Root and with it the scene manager are gone */
    void Abandon( void );

    private:

    COgreNextDebugDrawLayer( const COgreNextDebugDrawLayer& src );
    COgreNextDebugDrawLayer& operator=( const COgreNextDebugDrawLayer& src );

    void Grow( UInt32 occlusion, Float32 x, Float32 y, Float32 z );
    UInt32 FlushOcclusion( UInt32 occlusion, UInt32 frame );
    void WriteSection( Ogre::ManualObject& object, UInt32 section, bool update );
    void DestroyObjects( void );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_node;
    Ogre::ManualObject* m_objects[ OCCLUSION_COUNT ];
    CORE::CString m_datablockNames[ DatablockCount ];
    GUCEF::vector< Float32 > m_positions[ SectionCount ];       /**< x, y, z of every vertex */
    GUCEF::vector< UInt32 > m_colours[ SectionCount ];          /**< 0xRRGGBBAA of every vertex */
    UInt32 m_counts[ SectionCount ];
    UInt32 m_cursors[ SectionCount ];
    UInt32 m_capacities[ SectionCount ];
    Float32 m_minimum[ OCCLUSION_COUNT ][ 3 ];
    Float32 m_maximum[ OCCLUSION_COUNT ][ 3 ];
    UInt32 m_writtenFrames[ OCCLUSION_COUNT ];                  /**< the frame in which the buffers of an object were written last */
    UInt32 m_hiddenAlpha;
    UInt8 m_queueGroup;
    bool m_visible;
    bool m_linearLight;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWLAYER_H ? */
