/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTREALMODELCHAIN_H
#define GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTREALMODELCHAIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A real rigged model, cooked: a chain of its bones driven by a gucefANIMATION clip through the glue, rendered before
 *  and after; then the chain driven by a procedural graph (a serpentSlither wave and a springChain), rendered in
 *  ANIMPLUGINOGRE_REALMODEL_FRAMES frames over one wave (default 6) from above and from behind, with the bend
 *  ANIMPLUGINOGRE_REALMODEL_AMPLITUDE in degrees per chain length (default 140). Render system; skipped unless
 *  ANIMPLUGINOGRE_REALMODEL_DIR, _MESH and _BONES are set
 */
void
PerformRealModelChainTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTREALMODELCHAIN_H ? */
