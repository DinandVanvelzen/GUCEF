/*
 *  pluginglueOGRE_TestApp: Tests of the pixel stage of material graphs: the pixel stage compiler, the material graph state
 *  GucefMaterialGraph and the lighting state GucefPbrLighting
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTMATERIALGRAPHPIXELSTAGE_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTMATERIALGRAPHPIXELSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The pixel stage compiler without a GPU (the calls as text, what it refuses), and offscreen drawing that compares the
 *  surface outputs the GPU draws (buffer views) with MATERIAL::CMaterialGraphEvaluator, the masked discard, the lighting
 *  of GucefPbrLighting with Ogre's CookTorrance lighting, unlit and an instanced batch with a graph; the drawing skips
 *  without a render system the way the other rendering tests do
 */
void PerformMaterialGraphPixelStageTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTMATERIALGRAPHPIXELSTAGE_H ? */
