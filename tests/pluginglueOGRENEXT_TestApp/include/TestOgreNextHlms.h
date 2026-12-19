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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTHLMS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTHLMS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The HLMS registration and the shader caches of the support library: the HLMS Unlit and PBS registered on the NULL render
 *  system from the data files of the modules through the VFS, a cache written and read, and a cache that was written for another
 *  OgreNext build, render system, device or driver, or that is damaged, rejected
 */
void
PerformHlmsTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTHLMS_H ? */
