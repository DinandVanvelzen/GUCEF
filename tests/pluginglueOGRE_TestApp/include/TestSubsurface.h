/*
 *  pluginglueOGRE_TestApp: Tests of the screen space subsurface scattering pass of the scene look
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSUBSURFACE_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSUBSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The subsurface scattering pass (CSubsurfaceCompositor, CSubsurfaceSchemeSubRenderState, the split output of the lighting state)
 *  against a CPU separable convolution, with the Ogre systems of PerformSceneLookRenderTests
 */
void PerformSubsurfaceRenderTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTSUBSURFACE_H ? */
