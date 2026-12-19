/*
 *  assetpluginUNITY_TestApp: Tests of the conversion of the Unity Cloth component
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYSHADERGRAPH_H
#define GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYSHADERGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Shader Graph reader and its lowering to the material graph IR, with synthetic graphs: the objects of the file,
 *  properties, keywords, sub graphs, the master stack, the values of the nodes on the CPU evaluator and the nodes that are
 *  refused by name
 */
void PerformUnityShaderGraphTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_TESTAPP_TESTUNITYSHADERGRAPH_H ? */
