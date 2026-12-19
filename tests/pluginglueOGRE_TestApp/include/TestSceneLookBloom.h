/*
 *  pluginglueOGRE_TestApp: Tests of the bloom of the scene look (CSceneLookBloom)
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSCENELOOKBLOOM_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSCENELOOKBLOOM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The bloom of the scene look, with the Ogre systems of PerformSceneLookRenderTests: the pixels of a scene with colours above 1 against
 *  a CPU reference of the pyramid, a scene without colours above 1 that stays as it is with the bloom enabled, the scatter, and the
 *  prefilter amount
 */
void PerformBloomRenderTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSCENELOOKBLOOM_H ? */
