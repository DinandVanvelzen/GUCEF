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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_TESTOGRELINEGUIDRIVERS_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_TESTOGRELINEGUIDRIVERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Case T12: the RmlUi and the ImGui GUI drivers of both lines in a window of each line on one thread: contexts with widgets
 *  drawn in both windows, drivers that refuse a window of the other line, RmlUi started once and stopped after the second driver
 */
void
PerformGuiDriverPairTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_TESTOGRELINEGUIDRIVERS_H ? */
