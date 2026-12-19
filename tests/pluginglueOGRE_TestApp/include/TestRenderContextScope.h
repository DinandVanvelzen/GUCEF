/*
 *  pluginglueOGRE_TestApp: Tests of the activation of the thread-current context owner of the Ogre 1.x line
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTRENDERCONTEXTSCOPE_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTRENDERCONTEXTSCOPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the owner of the thread-current context of the Ogre 1.x line and its scope: the owner is registered with the
 *  arbiter while the support library is loaded, and the entries of the library into the line (plugin start and stop,
 *  Root creation, work queue and destruction) make it the active owner and release the owner that was active
 */
void
PerformRenderContextScopeTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTRENDERCONTEXTSCOPE_H ? */
