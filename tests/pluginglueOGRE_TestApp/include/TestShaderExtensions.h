/*
 *  pluginglueOGRE_TestApp: Tests of the shared hooks of the run time shader system: the sub render state factories of
 *  pluginglueOGRE and the post processing programs of its data folder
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSHADEREXTENSIONS_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSHADEREXTENSIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  COgreShaderExtensions with the shader generator of COgreRootSetup, and the programs of data/GucefPostProcess.program.
 *  The cases that need a render system skip without one (run them with DISPLAY and WAYLAND_DISPLAY unset).
 */
void PerformShaderExtensionsTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSHADEREXTENSIONS_H ? */
