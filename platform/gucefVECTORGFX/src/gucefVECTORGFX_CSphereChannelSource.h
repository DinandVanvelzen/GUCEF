/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H
#define GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CFIELDGRAPH_H
#include "gucefVECTORGFX_CFieldGraph.h"
#define GUCEF_VECTORGFX_CFIELDGRAPH_H
#endif /* GUCEF_VECTORGFX_CFIELDGRAPH_H ? */

#ifndef GUCEF_VECTORGFX_CSPHEREMAP_H
#include "gucefVECTORGFX_CSphereMap.h"
#define GUCEF_VECTORGFX_CSPHEREMAP_H
#endif /* GUCEF_VECTORGFX_CSPHEREMAP_H ? */

#ifndef GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#include "gucefVECTORGFX_SphereFunctions.h"
#define GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_SPHEREFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Where the values of the channels come from: a baked map, or the graph itself */
class CSphereChannelSource
{
    public:

    CSphereChannelSource( const CFieldGraph& graph, const CSphereMap* map, Float64 maxFrequency );

    /**
     *  The values of the 'wanted' channels that 'has' marks at the points ( x, y, z after each other ) into targets[ channel ];
     *  the values of the others stay as they are
     */
    void SampleInto( const UInt32* wanted, UInt32 count, const bool* has, const Float64* points, UInt32 n, GUCEF::vector< Float64 >* const* targets );

    /** As SampleInto() with values[ channel ] as the targets */
    void Sample( const UInt32* wanted, UInt32 count, const bool* has, const Float64* points, UInt32 n, GUCEF::vector< Float64 >* values );

    private:

    const CFieldGraph& m_graph;
    const CSphereMap* m_map;
    Float64 m_maxFrequency;
    CFieldGraph::CScratch m_scratch;
    GUCEF::vector< CORE::CString > m_names;
    GUCEF::vector< Float64* > m_outputs;
    GUCEF::vector< Float64 > m_all;
    Int32 m_mapIndex[ CH_COUNT ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H ? */
