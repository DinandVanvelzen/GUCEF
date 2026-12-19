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
 *  Levels of detail that are meshes of their own. OgreNext switches the levels in a mesh; for these the class makes an item per level
 *  on the node of the item of the first level and shows the one that the size of the object on the screen asks for.
 *
 *  A level starts where the share of the screen that the bounding sphere covers falls below its value, as with the strategy
 *  screen_ratio_pixel_count of the levels in a mesh. Items that are not shown have no visibility flags, so making a node visible does
 *  not show them. Use from the thread that renders. Update() allocates nothing.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextLevelMeshes
{
    public:

    typedef GUCEF::vector< Ogre::Item* > TItemVector;

    COgreNextLevelMeshes( void );

    ~COgreNextLevelMeshes();

    /**
     *  Adds the item of the first level with its further levels: the 'lodMeshes' array of a node of a cooked .scene.gucef.json ('mesh'
     *  and 'strategyValue' of each). The levels get the flags, the render queue, the rendering distance and the skeleton of the item, and
     *  its datablock where it has another than its mesh. 'levelItems' gets the items made. False with the reason in 'problem' when no level can be made; a level that cannot is left out.
     */
    bool AddItem( Ogre::SceneManager& sceneManager, Ogre::Item& item, const CORE::CDataNode& levelMeshes, const CORE::CString& group, TItemVector& levelItems, CORE::CString& problem );

    /** Destroys the items made and shows the first levels; before the items of the first levels go */
    void Clear( void );

    /** The number of items that have levels */
    UInt32 GetItemCount( void ) const;

    /** The level that is shown, 0 for the first */
    UInt32 GetShownLevel( UInt32 index ) const;

    /** Shows the level of every item for the camera. The bounds of the items are those of the last update of the scene */
    void Update( const Ogre::Camera& camera );

    /** The share of the screen that the bounding sphere of an object covers: the value that a level is compared with */
    static Float32 GetScreenShare( Ogre::MovableObject& object, const Ogre::Camera& camera );

    private:

    class CLevelSet;

    COgreNextLevelMeshes( const COgreNextLevelMeshes& src );             /**< not implemented */
    COgreNextLevelMeshes& operator=( const COgreNextLevelMeshes& src );  /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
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
