/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTEFFECTLAYERSAREA_H
#define GUCEF_PLUGINGLUE_OGRE_TESTEFFECTLAYERSAREA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRoot.h"
#include "OgreSceneManager.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#include "pluginglueOGRE_CEffectLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#include "pluginglueOGRE_CEffectPlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTPLAYER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The material of the tests: unlit, no depth write; the decal, icon, beam and trail tests use it by name */
extern const char* const EffectLayerTestMaterial;

/** Empty when the render system tests can run; otherwise the reason they are skipped */
GUCEF::CORE::CString
GetEffectLayerSkipReason( void );

/** Makes the Ogre systems with the OpenGL 3+ render system and a hidden window, and the test material; false when that fails */
bool
SetUpEffectLayerOgre( void );

void
TearDownEffectLayerOgre( void );

/** A player with a library in its own scene manager, destroyed in the right order */
struct SEffectLayerRig
{
    Ogre::SceneManager* sm;
    GUCEF::PLUGINGLUE::OGRE::CEffectLibrary library;
    GUCEF::PLUGINGLUE::OGRE::CEffectPlayer player;

    SEffectLayerRig( void ) : sm( Ogre::Root::getSingleton().createSceneManager() ) {}
    ~SEffectLayerRig()
    {
        player.Shutdown();
        Ogre::Root::getSingleton().destroySceneManager( sm );
    }
};

/**
 *  The tests of the ground decal, icon, mesh shell and light layers of the effect player. They make their own Ogre
 *  systems with a render system, like the effect tests, and are skipped under the same conditions.
 */
void
PerformEffectLayersAreaTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTEFFECTLAYERSAREA_H ? */
