/*
 *  gucefMATERIAL: the code of the custom nodes of a material graph as nodes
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#define GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H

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
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns the 'custom' nodes of a material graph, which hold code in HLSL, into the ops of the graph, so that the evaluator and the compiler of
 *  every engine and shader language run them. The code is never given to a shader compiler.
 *
 *  The code is a body of statements that ends with a 'return', or one expression without it:
 *  - the inputs of the node by their names, and local variables of the types float, half and min16float with one to four components;
 *  - assignments with =, +=, -=, *= and /=, also to components (a.xy = b);
 *  - the operators + - * /, the comparisons < <= > >= == != of scalars as the condition of ? :, swizzles, the constructors float2 to float4;
 *  - abs acos asin atan atan2 ceil clamp cos cross ddx ddy distance dot exp exp2 floor fmod frac length lerp log log2 mad max min
 *    normalize pow rcp reflect round rsqrt saturate sign sin smoothstep sqrt step tan;
 *  - comments.
 *
 *  Anything else (branches, loops, functions, textures, integers and bools as types, the preprocessor, implicit truncation, a division of two integer
 *  numbers) leaves the node as it is, and GetProblem() has the reason. The arithmetic is that of the ops: pow takes max( x, 0 ), round is
 *  floor( x + 0.5 ), and both sides of ? : are evaluated.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CMaterialGraphCustomCode
{
    public:

    /** Makes the copy when the graph has 'custom' nodes. The graph has to be valid and to outlive this object */
    explicit CMaterialGraphCustomCode( const CMaterialGraph& graph );

    ~CMaterialGraphCustomCode();

    /** The graph with the same ids for its nodes; the nodes of the code come after them. The given graph itself when it has no code */
    const CMaterialGraph& GetGraph( void ) const;

    /** Why the first node that is still a 'custom' node is one; empty without such a node */
    const CORE::CString& GetProblem( void ) const;

    /** Turns the 'custom' nodes of the graph into other ops. False with the first reason when one of them stays */
    static bool Lower( CMaterialGraph& graph, CORE::CString& problem );

    private:

    CMaterialGraphCustomCode( const CMaterialGraphCustomCode& src );              /**< not implemented */
    CMaterialGraphCustomCode& operator=( const CMaterialGraphCustomCode& src );   /**< not implemented */

    private:

    const CMaterialGraph& m_graph;
    CMaterialGraph m_lowered;
    bool m_hasCode;
    CORE::CString m_problem;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H ? */
