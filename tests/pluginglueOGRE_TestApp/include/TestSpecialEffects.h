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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSPECIALEFFECTS_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSPECIALEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The tests of the special effects: the definition, the library (through the VFS, with the visual and audio effects
 *  next to it), the attach point of the effect player and the special effect player with an audio engine on the null
 *  driver. The player tests make the Ogre systems with the OpenGL 3+ render system and its headless surface, so they
 *  are skipped with GUCEF_TEST_RENDER_GPU=0 and in a process with a display server.
 */
void
PerformSpecialEffectTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSPECIALEFFECTS_H ? */
