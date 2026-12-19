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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTHLMSEXTENSION_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTHLMSEXTENSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the PBS of GUCEF adds to the stock one: the library that leaves stock materials as they are, the names of the pieces it replaces,
 *  the pass features, the object data with its index in each draw, and the shader cache. On OpenGL and Vulkan; the text also in
 *  HLSL and Metal.
 */
void PerformOgreNextHlmsExtensionTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTHLMSEXTENSION_H ? */
