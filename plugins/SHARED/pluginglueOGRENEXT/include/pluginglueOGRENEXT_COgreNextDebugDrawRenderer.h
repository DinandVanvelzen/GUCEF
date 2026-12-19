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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the Ogre classes, which live in a build dependent namespace of OgreNext */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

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

class COgreNextDebugDrawLayer;

/**
 *  Draws a GEOMETRY::CDebugDrawList (a gizmo, a skeleton overlay, a physics debug view) in an OgreNext scene. Initialize()
 *  it with a scene manager, then Render() the list whenever it changed: what was drawn stays until the next Render() or
 *  Clear(). The points of the list are in the space of the scene node the renderer makes below the parent node.
 *
 *  What is drawn
 *    - Segments as lines, triangles (both sides) and spheres: solid ones (DRAWFLAG_SOLID) as an icosphere of 42 vertices,
 *      the others as three circles. The colours are taken as they are, as vertex colours of unlit datablocks with alpha
 *      blending and without light or fog; a producer that wants shading shades its colours.
 *    - Labels are not drawn: text is the application's, which has the fonts (GetLabelCount() says what it is left).
 *    - Per layer of the list up to three v2 ManualObjects with three sections each, in dynamic scene nodes: one for the
 *      primitives without x-ray, one for the hidden parts of x-ray primitives and one for the parts in view. They are
 *      drawn in the three consecutive render queue groups from SetRenderQueueGroup(), in that order. The layers share the
 *      groups: the order of the layers within a group is the sorting of the render queue, not the order of their numbers.
 *      Scene queries do not find the objects and they cast no shadows.
 *
 *  Occlusion
 *    - Primitives without DRAWFLAG_XRAY are depth tested and write depth, as the rest of the scene.
 *    - Primitives with DRAWFLAG_XRAY write no depth and are drawn in two passes: where nothing is in front of them with
 *      their own alpha, where something is with that alpha times the x-ray alpha (0.45 by default; 1 draws on top, as a
 *      gizmo wants, which SetLayerXRayAlpha() sets for its layer alone). SetXRayEnabled( false ) leaves the pass of the
 *      hidden parts out. The two passes are two datablocks: depth function less or equal for the parts in view and
 *      greater for the hidden parts.
 *    - These settings apply from the next Render() on.
 *
 *  The datablocks are those of HlmsUnlit, which must be registered with the Root (COgreNextRootSetup::RegisterHlms()).
 *
 *  Memory: the objects of a layer and their buffers are made when a Render() first needs them, or needs them larger. A
 *  section keeps its size when a frame holds less (the rest is degenerate), so rendering a list that fits in what there is
 *  makes no buffers and, with the memory of the layers warm, allocates nothing in the renderer. A buffer can be written
 *  once per frame of the render system (RenderSystem::_update() ends a frame): a second Render() or Clear() in the same
 *  frame makes the buffers of the objects it writes again.
 *
 *  Use it on the thread that renders. Shutdown(), or destroy it, before the scene manager is destroyed or cleared and
 *  before the Root goes.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextDebugDrawRenderer
{
    public:

    /** The batches of a layer, in the order they are drawn */
    enum ESection
    {
        SECTION_SOLID_TRIANGLES = 0 ,   /**< without DRAWFLAG_XRAY */
        SECTION_SOLID_SPHERES       ,
        SECTION_SOLID_LINES         ,
        SECTION_HIDDEN_TRIANGLES    ,   /**< with DRAWFLAG_XRAY: the parts behind something */
        SECTION_HIDDEN_SPHERES      ,
        SECTION_HIDDEN_LINES        ,
        SECTION_VISIBLE_TRIANGLES   ,   /**< with DRAWFLAG_XRAY: the parts in view */
        SECTION_VISIBLE_SPHERES     ,
        SECTION_VISIBLE_LINES       ,
        SECTION_COUNT
    };

    /** The kinds of occlusion, each with its own object and render queue group */
    enum EOcclusion
    {
        OCCLUSION_SOLID = 0 ,
        OCCLUSION_HIDDEN    ,
        OCCLUSION_VISIBLE   ,
        OCCLUSION_COUNT
    };

    /** The first of the three render queue groups: queue groups below 100 hold v2 objects and are drawn before the v1 groups of 100 and up */
    enum { DefaultRenderQueueGroup = 96 };
    enum { SolidSphereVertices = 240 };             /**< 80 triangles */
    enum { WireSphereSegments = 24 };               /**< of each of the three circles */

    COgreNextDebugDrawRenderer( void );

    ~COgreNextDebugDrawRenderer();

    /**
     *  Makes the dynamic scene node below 'parentNode' (the root node for NULL) and the datablocks; false without a scene
     *  manager, without HlmsUnlit or when already initialized
     */
    bool Initialize( Ogre::SceneManager* sceneManager, Ogre::SceneNode* parentNode = GUCEF_NULL );

    /** Takes everything out of the scene again */
    void Shutdown( void );

    bool IsInitialized( void ) const;

    /** Replaces what is drawn with the content of the list; false when not initialized */
    bool Render( const GEOMETRY::CDebugDrawList& list );

    /** Draws nothing until the next Render(); the buffers are kept */
    void Clear( void );

    void SetVisible( bool visible );

    bool GetVisible( void ) const;

    /**
     *  Whether the target encodes what is written to it (an sRGB format): the colours of the list, which are those of the display,
     *  are then decoded to linear light. Off by default; it takes effect with the next Render()
     */
    void SetLinearLight( bool linear );

    bool GetLinearLight( void ) const;

    /** The first of the three consecutive render queue groups, at most 252 */
    void SetRenderQueueGroup( UInt8 queueGroup );

    UInt8 GetRenderQueueGroup( void ) const;

    void SetXRayEnabled( bool enabled );

    bool GetXRayEnabled( void ) const;

    /** The part of its alpha a hidden part of an x-ray primitive keeps, 0 to 1 */
    void SetXRayAlpha( Float32 alpha );

    Float32 GetXRayAlpha( void ) const;

    /** An x-ray alpha for one layer; a negative value: the common one again */
    void SetLayerXRayAlpha( UInt8 layer, Float32 alpha );

    /** The x-ray alpha that applies to a layer */
    Float32 GetLayerXRayAlpha( UInt8 layer ) const;

    /** The node the layers hang on, NULL when not initialized. Its transform places the list in the scene */
    Ogre::SceneNode* GetSceneNode( void ) const;

    /** The object of a layer for a kind of occlusion, NULL when none of its sections ever held anything */
    Ogre::ManualObject* GetLayerObject( UInt8 layer, EOcclusion occlusion ) const;

    /** How many vertices a batch of a layer draws */
    UInt32 GetVertexCount( UInt8 layer, ESection section ) const;

    /** How many vertices a batch of a layer has room for: the vertices beyond what it draws are degenerate */
    UInt32 GetVertexCapacity( UInt8 layer, ESection section ) const;

    /** The colour 0xRRGGBBAA of a vertex of a batch of a layer as the last Render() wrote it; 0 for a vertex that is not there */
    UInt32 GetVertexColour( UInt8 layer, ESection section, UInt32 vertex ) const;

    /** How many sections had their vertex and index buffers made since Initialize(): stays the same while the lists fit */
    UInt32 GetBufferCreationCount( void ) const;

    /** The labels of the list of the last Render(), which were not drawn */
    UInt32 GetLabelCount( void ) const;

    /** The name of the datablock of a kind of occlusion, with the one that culls the back faces for spheres; empty when not initialized */
    CORE::CString GetDatablockName( EOcclusion occlusion, bool spheres ) const;

    private:

    UInt32 GetFrameCount( void ) const;
    bool CreateDatablocks( void );
    void DestroyDatablocks( void );
    COgreNextDebugDrawLayer* GetOrCreateLayer( UInt32 layer );
    void BuildSphereTables( void );

    COgreNextDebugDrawRenderer( const COgreNextDebugDrawRenderer& src );
    COgreNextDebugDrawRenderer& operator=( const COgreNextDebugDrawRenderer& src );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_node;
    CORE::CString m_datablockNames[ 6 ];
    COgreNextDebugDrawLayer* m_layers[ GEOMETRY::CDebugDrawList::LayerCount ];
    Float32 m_layerXRayAlpha[ GEOMETRY::CDebugDrawList::LayerCount ];
    Float32 m_solidSphere[ SolidSphereVertices ][ 3 ];  /**< the triangles of a sphere of radius 1 */
    Float32 m_circle[ WireSphereSegments ][ 2 ];        /**< cosine and sine */
    Float32 m_xrayAlpha;
    UInt32 m_bufferCreations;
    UInt32 m_labelCount;
    UInt8 m_queueGroup;
    bool m_xrayEnabled;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDEBUGDRAWRENDERER_H ? */
