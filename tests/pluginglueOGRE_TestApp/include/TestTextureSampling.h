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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTEXTURESAMPLING_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTEXTURESAMPLING_H

/**
 *  The default sampler that COgreRootSetup configures, and block compressed colour textures with sRGB sampling against the
 *  same colours without compression, on the OpenGL 3+ render system. The drawing skips without a render system the way the
 *  other rendering tests do
 */
void PerformTextureSamplingTests( void );

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTTEXTURESAMPLING_H ? */
