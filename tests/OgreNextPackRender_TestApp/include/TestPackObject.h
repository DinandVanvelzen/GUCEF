/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#ifndef TESTPACKOBJECT_H
#define TESTPACKOBJECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreAxisAlignedBox.h"
#include "OgrePrerequisites.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#include "animpluginOGRENEXT_COgreNextAnimatedItem.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#include "pluginglueOGRENEXT_COgreNextSceneBinder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H ? */

#include "TestPackSceneImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackStage;

/** A cooked scene of the pack on a stage, with a clip of the pack when one is named */
class CPackObject
{
    public:

    CPackObject( void );

    ~CPackObject();

    /**
     *  "scene" is the "*.scene.json" in the pack; "x", "y", "z", "yaw" (degrees) and "scale" place it; "level" forces a level of detail; "skeleton",
     *  "clip" and "time" (seconds) pose it. What cannot be done goes to 'problems'
     */
    bool Create( CPackStage& stage, const GUCEF::CORE::CDataNode& description, GUCEF::CORE::CString::StringVector& problems );

    /** The box of what is seen, in the world; for a posed object the box around its bones */
    Ogre::AxisAlignedBox GetBounds( void ) const;

    void Update( CPackStage& stage );

    /** Adds the triangles of every level, the sub meshes and the duration of the clip */
    void Describe( GUCEF::CORE::CDataNode& result ) const;

    /** The triangles of the level that is shown */
    GUCEF::UInt32 GetTriangleCount( void ) const;

    void Clear( void );

    private:

    typedef GUCEF::vector< Ogre::Item* > TItemVector;

    CPackObject( const CPackObject& src );                /**< not implemented */
    CPackObject& operator=( const CPackObject& src );     /**< not implemented */

    void FindItems( Ogre::SceneNode& node );
    void ForceLevel( GUCEF::UInt32 level );
    bool Pose( const GUCEF::CORE::CDataNode& description, GUCEF::CORE::CString::StringVector& problems );
    GUCEF::UInt32 CountTriangles( GUCEF::UInt32 level ) const;
    GUCEF::UInt32 CountLevels( void ) const;

    CPackSceneImporter m_importer;
    GUCEF::PLUGINGLUE::OGRENEXT::COgreNextSceneBinder m_binder;
    GUCEF::ANIMATION::CAnimationPlayer m_player;
    GUCEF::ANIMPLUGINOGRENEXT::COgreNextAnimatedItem m_animated;
    Ogre::SceneNode* m_node;
    Ogre::SceneNode* m_staticNode;
    TItemVector m_items;
    Ogre::FastArray< Ogre::Real > m_levelValues;    /**< of the forced level; the items point at it */
    GUCEF::UInt32 m_level;
    GUCEF::Float32 m_clipDuration;
    GUCEF::UInt32 m_boundTracks;
    GUCEF::UInt32 m_clipTracks;
};

/*-------------------------------------------------------------------------*/

#endif /* TESTPACKOBJECT_H ? */
