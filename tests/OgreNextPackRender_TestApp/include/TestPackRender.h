/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#ifndef TESTPACKRENDER_H
#define TESTPACKRENDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Mounts a pack as the only source of files and draws from it. By default that is a pack made of the example project of the pack designer. The
 *  environment can name another one:
 *
 *    GUCEF_TEST_RENDER_PACK    the pack file; its mount description is beside it
 *    GUCEF_TEST_RENDER_SHOTS   the JSON file with what to draw, see CPackShots
 *    GUCEF_TEST_SHOT_DIR       a folder for the pictures and for "results.json"
 */
void PerformPackRenderTests( void );

/*-------------------------------------------------------------------------*/

#endif /* TESTPACKRENDER_H ? */
