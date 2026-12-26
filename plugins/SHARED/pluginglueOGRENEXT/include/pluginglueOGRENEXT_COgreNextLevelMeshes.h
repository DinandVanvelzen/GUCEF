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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the Ogre classes, which live in a build dependent namespace of OgreNext */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "OgreMesh2.h"

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  Levels of detail that are meshes of their own. OgreNext switches the levels in a mesh at once; for these the class makes an item per level
 *  on the node of the item of the first level and shows the one that the size of the object on the screen asks for.
 *
 *  A level starts where the share that the bounding sphere covers of a square as high as the screen falls below its value. With the strategy screen_ratio_pixel_count
 *  of the levels in a mesh it is the share of the whole screen, so that levels start nearer on a wide screen; here they start at a height in pixels.
 *
 *  The levels fade into each other (COgreNextLevelFade): around the distance of the change both are drawn, and every pixel of a pattern shows one of them, more and more the
 *  next one. How far the fade is follows from the size on the screen alone, so a camera that stands still or shakes there sees no change. When the size changes fast, as in a
 *  zoom, the fade takes a shortest time. A size that changes much from one frame to the next, as with another view, shows its level at once. SetFade() with a
 *  band of 0 switches at once, and so do levels with materials of another HLMS than COgreNextHlmsPbs.
 *
 *  With a shadow level above 0 that level casts the shadow of all, whichever is shown: the shadow does not change with the levels, and what falls on the object
 *  itself stays the same. With 0 the level that is shown casts it, and shadows fade as the picture does.
 *
 *  Items that are not shown have no visibility flags, so making a node visible does not show them. Use from the thread that renders. Update() allocates nothing.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextLevelMeshes
{
    public:

    typedef GUCEF::vector< Ogre::Item* > TItemVector;
    typedef GUCEF::vector< Ogre::MeshPtr > TMeshVector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    static const Float32 DefaultBand;               /**< 0.3 */
    static const Float32 DefaultShortestSeconds;    /**< 0.3 */

    COgreNextLevelMeshes( void );

    ~COgreNextLevelMeshes();

    /**
     *  How the levels change.
     *  @param band the part of the distance of the change before and behind it in which the levels fade, 0 to switch at once
     *  @param shortestSeconds the time that a fade takes at least
     */
    void SetFade( Float32 band, Float32 shortestSeconds );

    /**
     *  Adds the item of the first level with its further levels: the 'lodMeshes' array of a node of a cooked .scene.gucef.json ('mesh'
     *  and 'strategyValue' of each). The levels get the flags, the render queue, the rendering distance and the skeleton of the item, and
     *  its datablock where it has another than its mesh. 'levelItems' gets the items made. False with the reason in 'problem' when no level can be made; a level that cannot is left out.
     *  @param shadowLevel the level that casts the shadow of all levels, 0 for the one that is shown
     */
    bool AddItem( Ogre::SceneManager& sceneManager, Ogre::Item& item, const CORE::CDataNode& levelMeshes, const CORE::CString& group, UInt32 shadowLevel, TItemVector& levelItems, CORE::CString& problem );

    /** The same with the meshes of the further levels and the shares of the screen where they start */
    bool AddItem( Ogre::SceneManager& sceneManager, Ogre::Item& item, const TMeshVector& meshes, const TFloatVector& values, UInt32 shadowLevel, TItemVector& levelItems, CORE::CString& problem );

    /** Takes the levels of an item away, before the item goes: the items made are destroyed. False for an item that has none */
    bool RemoveItem( const Ogre::Item& item );

    /**
     *  Bends the levels of the item that was added last in the wind (COgreNextLevelFade), from its lowest point on.
     *  @param way that of the top in a wind of strength 1, as a part of the height; 0 for none
     */
    void SetSway( Float32 way );

    /** Destroys the items made and shows the first levels; before the items of the first levels go */
    void Clear( void );

    /** The number of items that have levels */
    UInt32 GetItemCount( void ) const;

    /** The level that is shown, 0 for the first; the one of which more is shown in a fade */
    UInt32 GetShownLevel( UInt32 index ) const;

    /** The level with the part of the fade to the next one: 1.25 shows a quarter of the pixels of level 2 and the others of level 1 */
    Float32 GetLevelPosition( UInt32 index ) const;

    /** Shows the levels of every item for the camera, 'seconds' after the last time. The bounds of the items are those of the last update of the scene */
    void Update( const Ogre::Camera& camera, Float32 seconds );

    /** The share that the bounding sphere of an object covers of a square as high as the screen: the value that a level is compared with. The bias of the camera scales it */
    static Float32 GetScreenShare( Ogre::MovableObject& object, const Ogre::Camera& camera );

    /**
     *  Makes a mesh of its own of every level in a mesh, for AddItem(): they use the buffers of the mesh, which has to stay. The first of 'meshes' is that of the first level, for the item
     *  itself; 'values' has a value per mesh, the first of which has no meaning. False for a mesh with one level, with a skeleton or poses, or when the values are not shares of
     *  the screen. The meshes are found again by a second call, and ReleaseSplitMeshes() takes them away.
     */
    static bool SplitMesh( const Ogre::MeshPtr& mesh, TMeshVector& meshes, TFloatVector& values );

    /** Takes the meshes away that SplitMesh() made, before the mesh goes and behind the items that show them */
    static void ReleaseSplitMeshes( const Ogre::MeshPtr& mesh );

    private:

    class CLevelSet;

    COgreNextLevelMeshes( const COgreNextLevelMeshes& src );             /**< not implemented */
    COgreNextLevelMeshes& operator=( const COgreNextLevelMeshes& src );  /**< not implemented */

    /** Makes the item of a level and adds it to the set; false with the reason when it cannot be made */
    bool AddLevel( CLevelSet& set, Ogre::Item& item, const Ogre::MeshPtr& mesh, Float32 value, TItemVector& levelItems, CORE::CString& problem );

    /** Keeps a set with more than one level; false for another, which is deleted */
    bool Keep( CLevelSet* set, CORE::CString& problem );

    void Destroy( CLevelSet* set );

    private:

    Ogre::SceneManager* m_sceneManager;
    Float32 m_band;
    Float32 m_shortestSeconds;
    GUCEF::vector< CLevelSet* > m_sets;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELMESHES_H ? */
