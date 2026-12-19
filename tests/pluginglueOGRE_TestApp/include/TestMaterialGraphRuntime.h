/*
 *  pluginglueOGRE_TestApp: Tests of the run time of material graphs: the vertex stage compiler, the graph library, the
 *  parameter collection registry, the wind settings and the graph in the transform state GUCEF_Transform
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

#ifndef GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTMATERIALGRAPHRUNTIME_H
#define GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTMATERIALGRAPHRUNTIME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The compiler without a GPU (the calls as text, the ops the vertex stage refuses), the graph library with two data store
 *  codecs, and offscreen drawing that compares where the GPU puts the vertices with MATERIAL::CMaterialGraphEvaluator;
 *  the drawing skips without a render system the way the other rendering tests do
 */
void PerformMaterialGraphRuntimeTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_TESTAPP_TESTMATERIALGRAPHRUNTIME_H ? */
