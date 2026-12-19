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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTGUCEFSKINNING_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTGUCEFSKINNING_H

/**
 *  The vertex layout rules of CSkinningLayout, the blocks and texel layout of CSkinningPaletteTexture, the parameters of
 *  GUCEF_Skinning, and offscreen drawing of meshes with 8, 12 and 16 influences per vertex against the same meshes skinned
 *  on the CPU (lit, every pixel), with a mesh cut to the four strongest influences as the control that the test sees a
 *  difference; the drawing skips without a render system the way the other rendering tests do
 */
void PerformGucefSkinningTests( void );

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTGUCEFSKINNING_H ? */
