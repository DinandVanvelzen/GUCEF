/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTEFFECTS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreSceneManager.h"

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The unlit datablock that the effects of the tests are drawn with */
extern const char* const EffectTestDatablock;

/** The lit datablock of the item that MakeEffectTestItem() makes */
extern const char* const EffectTestBodyDatablock;

/**
 *  Loads the support library with a render system, the VFS plugin and the ParticleFX plugin, and initialises the Root with a
 *  window without a display and the HLMS, with the PBS of GUCEF or the stock one. False when the render system cannot be used on this system
 */
bool
SetUpEffectSystems( const char* renderSystemPlugin = "OgreNextRenderSystem_NULL", const char* renderer = "Null", bool gucefPbs = true );

void
TearDownEffectSystems( void );

/*-------------------------------------------------------------------------*/

/** An effect player in a scene manager of its own */
class CEffectTestRig
{
    public:

    Ogre::SceneManager* sm;
    GUCEF::SFX::CEffectLibrary library;
    GUCEF::PLUGINGLUE::OGRENEXT::CEffectPlayer player;

    CEffectTestRig( void );
    ~CEffectTestRig();

    private:

    CEffectTestRig( const CEffectTestRig& src );              /**< not implemented */
    CEffectTestRig& operator=( const CEffectTestRig& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

/** The objects of a movable type, all of them or the shown ones */
GUCEF::UInt32
CountObjects( Ogre::SceneManager* sm, const char* type, bool onlyShown );

/** The first object of a movable type that is shown, NULL for none */
Ogre::MovableObject*
FindShown( Ogre::SceneManager* sm, const char* type );

/** An item of a unit plane with the lit datablock on a node of its own; 'meshName' is made unless it exists */
Ogre::Item*
MakeEffectTestItem( Ogre::SceneManager* sm, const char* meshName, Ogre::SceneNode*& node );

/** The name of the datablock of a sub item */
Ogre::String
GetDatablockName( Ogre::Item* item, GUCEF::UInt32 subItem );

/*-------------------------------------------------------------------------*/

/**
 *  The effect player on the NULL render system: playing, stopping with a fade, ages and seeds, budgets, targets with tints,
 *  the way layers point, the pool of the OgreNext objects and a scene manager that goes before the player.
 */
void
PerformEffectTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTEFFECTS_H ? */
