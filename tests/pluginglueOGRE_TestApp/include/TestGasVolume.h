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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTGASVOLUME_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTGASVOLUME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The tests of the gas volume (CGasVolumeRenderable: a ray march of uniform and lit boxes against the CPU reference
 *  of the model, the camera outside and inside the box) and of the GAS layer of the effect player (a gas layer plays,
 *  the grid is capped, particle layers feed it). They make their own Ogre systems with the OpenGL 3+ render system and
 *  a headless window, and are skipped under the same conditions as the other render tests.
 */
void
PerformGasVolumeTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTGASVOLUME_H ? */
