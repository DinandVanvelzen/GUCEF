/*
 *  gucefMATERIAL_TestApp: Builders and evaluation helpers of the tests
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

#ifndef GUCEF_MATERIAL_TESTAPP_TESTMATERIALSUPPORT_H
#define GUCEF_MATERIAL_TESTAPP_TESTMATERIALSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef GUCEF::vector< GUCEF::Int32 > TIds;

/** Whether two floats are within the tolerance */
bool Near( GUCEF::Float32 a, GUCEF::Float32 b, GUCEF::Float32 tolerance = 1e-4f );

/** The operand ids given, up to five; an id below zero ends the list */
TIds Ids( GUCEF::Int32 a, GUCEF::Int32 b = -1, GUCEF::Int32 c = -1, GUCEF::Int32 d = -1, GUCEF::Int32 e = -1 );

/** Adds the node of an op with the width that follows from its operands; -1 when the operands do not fit */
GUCEF::Int32 Op( GUCEF::MATERIAL::CMaterialGraph& graph, const char* op, const TIds& in, const GUCEF::CORE::CDataNode* attributes = GUCEF_NULL );

/** Adds a swizzle of the node */
GUCEF::Int32 Swz( GUCEF::MATERIAL::CMaterialGraph& graph, GUCEF::Int32 node, const char* mask );

/** Adds a constant of one, two or three floats */
GUCEF::Int32 K1( GUCEF::MATERIAL::CMaterialGraph& graph, GUCEF::Float32 a );
GUCEF::Int32 K2( GUCEF::MATERIAL::CMaterialGraph& graph, GUCEF::Float32 a, GUCEF::Float32 b );
GUCEF::Int32 K3( GUCEF::MATERIAL::CMaterialGraph& graph, GUCEF::Float32 a, GUCEF::Float32 b, GUCEF::Float32 c );

/**
 *  Evaluates a node on a default context: the node becomes the output roughness (scalar), baseColor (three wide) or
 *  emissive (other widths) of the graph. False when the graph does not validate or the output cannot be evaluated.
 */
bool EvaluateNode( GUCEF::MATERIAL::CMaterialGraph& graph, GUCEF::Int32 node, GUCEF::Float32 out[ 4 ], GUCEF::UInt32& width, GUCEF::CORE::CString::StringSet* problems = GUCEF_NULL );

/** The first component of a scalar result; -999 when it could not be evaluated */
GUCEF::Float32 Scalar( GUCEF::MATERIAL::CMaterialGraph& graph, GUCEF::Int32 node );

/** A graph that multiplies the parameter "Tint" with the rgb of the texture "Known" at texCoord 0 (baseColor) and has the roughness 0.25 */
GUCEF::MATERIAL::CMaterialGraph MakeSmallGraph( void );

/** The axes of Unreal in a Y up, right handed engine: x forward (engine -Z), y right (engine +X), z up (engine +Y) */
const GUCEF::Float32* UnrealAxes( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_TESTAPP_TESTMATERIALSUPPORT_H ? */
