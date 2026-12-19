/*
 *  pluginglueOGRE_TestApp: tests of the pluginglueOGRE plugin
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTIMPOSTOR_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTIMPOSTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The impostor rules of SFX::CImpostorMath (frame directions, mappings, frame choice and weights, frame space), the
 *  ".gupimpostor.<codec>" definition, and offscreen drawing of the GUCEF_Impostor sub render state with a synthetic atlas
 *  of a coloured box (baked by ray casting in the test) against SFX::CImpostorMath::EvaluateRay on the CPU, unlit and lit;
 *  the drawing skips without a render system the way the other rendering tests do
 */
void PerformImpostorTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTIMPOSTOR_H ? */
