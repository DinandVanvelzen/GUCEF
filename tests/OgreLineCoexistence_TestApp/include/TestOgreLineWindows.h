/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_TESTOGRELINEWINDOWS_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_TESTOGRELINEWINDOWS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Cases T6 to T10 and T13: a window of each line on one thread, pairs of render systems, shutdown orders and start-up cost */
void
PerformWindowPairTests( void );

/**
 *  Case T11: both lines draw offscreen pixels in a process without a display (Ogre 1.x OpenGL on the EGL device, OgreNext
 *  Vulkan with a null window or OpenGL on headless EGL), in both shutdown orders
 */
void
PerformHeadlessPairTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_TESTOGRELINEWINDOWS_H ? */
