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

#ifndef GUCEF_VECTORGFX_CFIELDGRAPH_H
#define GUCEF_VECTORGFX_CFIELDGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDBATCH_H
#include "gucefVECTORGFX_CFieldBatch.h"
#define GUCEF_VECTORGFX_CFIELDBATCH_H
#endif /* GUCEF_VECTORGFX_CFIELDBATCH_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#include "gucefVECTORGFX_CFieldReadContext.h"
#define GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#endif /* GUCEF_VECTORGFX_CFIELDREADCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDNODE_H
#include "gucefVECTORGFX_CFieldNode.h"
#define GUCEF_VECTORGFX_CFIELDNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDNOISE_H
#include "gucefVECTORGFX_CFieldNoise.h"
#define GUCEF_VECTORGFX_CFIELDNOISE_H
#endif /* GUCEF_VECTORGFX_CFIELDNOISE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H
#include "gucefVECTORGFX_CFieldNodeKindRegistry.h"
#define GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H
#endif /* GUCEF_VECTORGFX_CFIELDNODEKINDREGISTRY_H ? */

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

/**
 *  A field graph: a description of scalar fields over 3D space ("channels": the elevation of a sphere, its humidity, its clouds) as a
 *  graph of nodes: gradient noise in fractal sums (fbm, ridged, billow, hybrid multifractal), domain warps, swirls, cells, craters,
 *  spots and arithmetic. Spheres sample it on the unit sphere, so it has no seams and no stretched poles; a 2D picture
 *  samples it on a plane.
 *
 *  The DataNode form (from any codec): a child 'nodes' with a child per node (the attributes 'id', 'kind' and the settings of the
 *  kind) and a child 'outputs' with an attribute per channel naming the node that gives it. Values can name parameters ("$name") and
 *  be expressions ("=..."); they are resolved by Read(), so a graph is read again for other parameters.
 *
 *  Evaluation is deterministic: the noise is GUCEF's own (CPerlinNoise with seeds from CSplitMix64), so the same graph gives the same
 *  values on every platform but for the last bits of the functions of the C library (sin, exp, pow). A graph is read once and then
 *  evaluated from any number of threads at the same time, each with its own CFieldScratch.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CFieldGraph
{
    public:

    typedef CFieldNodeKindRegistry::TNodeCreator TNodeCreator;

    /** Space for the values of the nodes during an evaluation: one per thread */
    class GUCEF_VECTORGFX_PUBLIC_CPP CScratch
    {
        public:
        CScratch( void );
        private:
        friend class CFieldGraph;
        GUCEF::vector< GUCEF::vector< Float64 > > m_buffers;
        GUCEF::vector< UInt32 > m_order;
        GUCEF::vector< CORE::CString > m_orderFor;
    };

    CFieldGraph( void );
    ~CFieldGraph();

    void Clear( void );

    /** Reads the graph with the parameters; false (and a logged error) when a node is not valid or a name is not known */
    bool Read( const CORE::CDataNode& field, const CDrawingParameters& parameters );

    bool HasChannel( const CORE::CString& channel ) const;

    /** The names of the channels of the graph */
    void GetChannels( GUCEF::vector< CORE::CString >& channels ) const;

    UInt32 GetNodeCount( void ) const;

    /**
     *  The values of the channels at the points of the batch: outputs[ i ] takes 'count' numbers of channels[ i ]. A channel that the
     *  graph does not have gives zeros. False when a channel names a node that gives points.
     */
    bool Evaluate( const CFieldBatch& batch, const GUCEF::vector< CORE::CString >& channels, Float64* const* outputs, CScratch& scratch ) const;

    /** Adds a kind of node (CFieldNodeKindRegistry of CGfxGlobal); false when the kind is there already. The built-in kinds are there from the start */
    static bool RegisterNodeKind( const CORE::CString& kind, TNodeCreator creator );

    /** The built-in kinds and those added */
    static void GetNodeKinds( GUCEF::vector< CORE::CString >& kinds );

    private:

    CFieldGraph( const CFieldGraph& src );
    CFieldGraph& operator=( const CFieldGraph& src );

    bool Order( const GUCEF::vector< CORE::CString >& channels, GUCEF::vector< UInt32 >& order ) const;
    bool Visit( UInt32 index, GUCEF::vector< UInt8 >& state, GUCEF::vector< UInt32 >& order ) const;

    GUCEF::vector< CFieldNode* > m_nodes;
    GUCEF::vector< CORE::CString > m_ids;
    GUCEF::vector< GUCEF::vector< Int32 > > m_inputIndices;   /**< per node per input: the node index, or -1 for the sample points */
    GUCEF::map< CORE::CString, UInt32 > m_byId;
    GUCEF::map< CORE::CString, UInt32 > m_outputs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDGRAPH_H ? */
