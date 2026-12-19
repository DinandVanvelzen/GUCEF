/*
 *  assetpluginMAX_TestApp: tests of the importer on real 3ds Max files that the user of the test application lists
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

#ifndef GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXREALFILES_H
#define GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXREALFILES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Imports the .max files that are listed, one path per line, in the text file named by the environment variable
 *  GUCEF_ASSETPLUGINMAX_REALFILES and logs, per file, the numbers of nodes, meshes, triangles, materials and textures and
 *  the report items. A file that does not import, or that yields no node, fails the test case. Without the variable no test
 *  case is added: the repository holds no real files.
 */
void PerformMaxRealFileTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXREALFILES_H ? */
