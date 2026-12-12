/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTSOCKETEFFECTS_H
#define GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTSOCKETEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The parts of the animation effect bridge that need no Ogre: payload parsing and seeds
 */
void
PerformAnimationEffectBridgeDataTests( void );

/**
 *  Sockets of the cooked creature as an effect socket source (COgreSocketAttacher) and animation events turned into
 *  effects (CAnimationEffectBridge), with the effect player of pluginglueOGRE. Needs the rendering Ogre set up; loads
 *  OgrePlugin_ParticleFX for the particle comparisons and leaves those out when it is not there.
 */
void
PerformSocketEffectTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTSOCKETEFFECTS_H ? */
