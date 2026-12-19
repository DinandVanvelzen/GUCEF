/*
 *  pluginglueOGRE_TestApp: Tests of the LOD hysteresis listener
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTLODHYSTERESIS_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTLODHYSTERESIS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The LOD hysteresis listener, without Ogre systems: the level a sequence of camera distances gives with and without
 *  hysteresis, per level hysteresis, strategies where larger values are simpler, the document of a cooked mesh and the
 *  events that the listener does not touch
 */
void PerformLodHysteresisTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTLODHYSTERESIS_H ? */
