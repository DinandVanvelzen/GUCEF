/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_ANIMATION_TESTAPP_TESTCLOTHSOLVER_H
#define GUCEF_ANIMATION_TESTAPP_TESTCLOTHSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the cloth runtime on synthetic garments: a sheet pinned on one edge that settles to a hanging sheet, vertices
 *  that follow their targets, collision with a capsule, tethers and the maximum distance, determinism, sleeping, the
 *  render mapping (direct and proxy) and the .gupcloth document form
 */
void
PerformClothSolverTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_TESTAPP_TESTCLOTHSOLVER_H ? */
