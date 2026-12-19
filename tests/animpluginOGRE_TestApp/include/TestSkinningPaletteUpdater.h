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

#ifndef GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTSKINNINGPALETTEUPDATER_H
#define GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTSKINNINGPALETTEUPDATER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  With a render system: COgreSkinningPaletteUpdater puts the bone matrices of an entity by bone handle in the palette texture of
 *  the GUCEF skinning, hands out blocks per entity, and refuses an entity with a listener, without a skeleton or with too many bones
 */
void
PerformSkinningPaletteUpdaterTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTSKINNINGPALETTEUPDATER_H ? */
