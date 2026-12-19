/*
 *  assetcookerOGRE_TestApp: tests of the cooker of the intermediate into Ogre 1.x runtime files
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



#ifndef GUCEF_ASSETCOOKER_OGRE_TESTAPP_TESTCOOKIMPOSTORCOOK_H
#define GUCEF_ASSETCOOKER_OGRE_TESTAPP_TESTCOOKIMPOSTORCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The impostor level of cooked meshes: settings, thresholds, the files and what the runtime classes read back, the last manual LOD level, refusals by name */
void PerformCookImpostorCookTests( void );

/** The fade between the levels of a LOD group of the source is refused by name in the report, whatever the LOD policy */
void PerformCookLodFadeTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_TESTAPP_TESTCOOKIMPOSTORCOOK_H ? */
