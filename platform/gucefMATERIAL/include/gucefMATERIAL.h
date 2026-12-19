/*
 *  gucefMATERIAL: GUCEF module providing the engine-neutral material graph: the IR, its CPU evaluator, the intrinsics and parameter collections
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

#ifndef GUCEF_MATERIAL_H
#define GUCEF_MATERIAL_H

/*
 *      This is the main include header for the gucefMATERIAL library.
 *      It is part of a framework called GUCEF.
 *      The library holds the engine-neutral material graph that no engine owns: the graph (IR) and its file format,
 *      the CPU evaluator, the CPU twins of the intrinsic ops and the parameter collection documents. Converters
 *      write the graph, the runtime of an engine compiles it to a shader.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CONFIG_H
#include "gucefMATERIAL_config.h"
#define GUCEF_MATERIAL_CONFIG_H
#endif /* GUCEF_MATERIAL_CONFIG_H ? */

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

#ifndef GUCEF_MATERIAL_ETYPES_H
#include "gucefMATERIAL_ETypes.h"
#define GUCEF_MATERIAL_ETYPES_H
#endif /* GUCEF_MATERIAL_ETYPES_H ? */

#ifdef __cplusplus

#ifndef GUCEF_MATERIAL_CMODULE_H
#include "gucefMATERIAL_CModule.h"
#define GUCEF_MATERIAL_CMODULE_H
#endif /* GUCEF_MATERIAL_CMODULE_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

#ifndef GUCEF_MATERIAL_CLTCAREALIGHT_H
#include "gucefMATERIAL_CLtcAreaLight.h"
#define GUCEF_MATERIAL_CLTCAREALIGHT_H
#endif /* GUCEF_MATERIAL_CLTCAREALIGHT_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#include "gucefMATERIAL_CMaterialGraphIntrinsics.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#include "gucefMATERIAL_CMaterialParameterCollection.h"
#define GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#endif /* GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H ? */

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_H ? */
