/*
 *  pluginglueOGRE_TestApp: Tests of the sky: the atmosphere tables, the sky renderable and the sky light capture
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSKY_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSKY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The sky: the atmosphere tables, the sky renderable with its kinds and clouds, and the capture of the sky light
 */
void PerformSkyTests( void );

/**
 *  The drawing of the sky, with the Ogre systems of PerformSceneLookRenderTests: the atmosphere tables against
 *  MATERIAL::CAtmosphereModel, the sky kinds and the sky light capture
 */
void PerformSkyRenderTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSKY_H ? */
