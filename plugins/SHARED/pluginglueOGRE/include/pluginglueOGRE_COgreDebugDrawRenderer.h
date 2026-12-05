/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMaterial.h"

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class SceneManager; class SceneNode; class MovableObject; }

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreDebugDrawLayer;

/**
 *  Draws a GEOMETRY::CDebugDrawList (a gizmo, a skeleton overlay, a physics debug view) in an Ogre scene. Initialize() it
 *  with a scene manager, then Render() the list whenever it changed: what was drawn stays until the next Render() or
 *  Clear(). The points of the list are in the space of the scene node the renderer makes below the parent node.
 *
 *  What is drawn
 *    - Segments as lines, triangles (both sides) and spheres: solid ones (DRAWFLAG_SOLID) as an icosphere of 42 vertices,
 *      the others as three circles. The colours are taken as they are, with alpha blending and without light or fog; a
 *      producer that wants shading shades its colours.
 *    - Labels are not drawn: text is the application's, which has the fonts (GetLabelCount() says what it is left).
 *    - One movable object per layer of the list, in the render queue group SetRenderQueueGroup() (after the scene and the
 *      late skies, before the Ogre overlays). A layer is drawn over the layers below it. Scene queries do not find them.
 *
 *  Occlusion
 *    - Primitives without DRAWFLAG_XRAY are depth tested and write depth, as the rest of the scene.
 *    - Primitives with DRAWFLAG_XRAY write no depth and are drawn in two passes: where nothing is in front of them with
 *      their own alpha, where something is with that alpha times the x-ray alpha (0.45 by default; 1 draws on top, as a
 *      gizmo wants, which SetLayerXRayAlpha() sets for its layer alone). SetXRayEnabled( false ) leaves the pass of the
 *      hidden parts out. Among themselves they are drawn in the order of the list, spheres after triangles, lines last.
 *    - These settings apply from the next Render() on.
 *
 *  Materials of render systems without a fixed function pipeline need the run time shader system: give the viewport its
 *  material scheme, as for every other material (see COgreRootSetup).
 *
 *  Memory: the objects of a layer and the vertex buffers are made when a Render() first needs them, or needs them larger.
 *  Rendering a list that fits in what there is allocates nothing.
 *
 *  Use it on the thread that renders. Shutdown(), or destroy it, before the scene manager is destroyed or cleared and
 *  before the Root goes.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP COgreDebugDrawRenderer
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

    enum { DefaultRenderQueueGroup = 99 };
    enum { SolidSphereVertices = 240 };             /**< 80 triangles */
    enum { WireSphereSegments = 24 };               /**< of each of the three circles */

    COgreDebugDrawRenderer( void );

    ~COgreDebugDrawRenderer();

    /** Makes the scene node below 'parentNode' (the root node for NULL) and the materials; false without a scene manager or when already initialized */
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

    /** The object of a layer, NULL when the layer never held anything */
    Ogre::MovableObject* GetLayerObject( UInt8 layer ) const;

    /** How many vertices a batch of a layer draws */
    UInt32 GetVertexCount( UInt8 layer, ESection section ) const;

    /** How many hardware vertex buffers were made since Initialize(): stays the same while the lists fit */
    UInt32 GetBufferCreationCount( void ) const;

    /** The labels of the list of the last Render(), which were not drawn */
    UInt32 GetLabelCount( void ) const;

    private:

    enum { MaterialCount = 6 };

    bool CreateMaterials( void );
    void DestroyMaterials( void );
    COgreDebugDrawLayer* GetOrCreateLayer( UInt32 layer );
    void BuildSphereTables( void );

    COgreDebugDrawRenderer( const COgreDebugDrawRenderer& src );
    COgreDebugDrawRenderer& operator=( const COgreDebugDrawRenderer& src );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_node;
    Ogre::MaterialPtr m_materials[ MaterialCount ];
    COgreDebugDrawLayer* m_layers[ GEOMETRY::CDebugDrawList::LayerCount ];
    Float32 m_layerXRayAlpha[ GEOMETRY::CDebugDrawList::LayerCount ];
    Float32 m_solidSphere[ SolidSphereVertices ][ 3 ];  /**< the triangles of a sphere of radius 1 */
    Float32 m_circle[ WireSphereSegments ][ 2 ];        /**< cosine and sine */
    Float32 m_xrayAlpha;
    UInt32 m_bufferCreations;
    UInt32 m_labelCount;
    UInt8 m_queueGroup;
    bool m_xrayEnabled;
    bool m_visible;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H ? */
