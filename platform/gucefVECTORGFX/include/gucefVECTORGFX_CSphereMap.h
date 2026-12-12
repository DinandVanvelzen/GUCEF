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

#ifndef GUCEF_VECTORGFX_CSPHEREMAP_H
#define GUCEF_VECTORGFX_CSPHEREMAP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CFIELDGRAPH_H
#include "gucefVECTORGFX_CFieldGraph.h"
#define GUCEF_VECTORGFX_CFIELDGRAPH_H
#endif /* GUCEF_VECTORGFX_CFIELDGRAPH_H ? */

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
 *  Channels of a field graph baked on the sphere: a cube map of 6 faces of N x N texels per channel, each face with a border of one
 *  texel (a gutter) that holds the values just past its edge, taken from the field itself. Bilinear sampling therefore has no seams
 *  between the faces. A map is baked once per recipe, parameters and size and then sampled under any rotation, so all spheres of a
 *  kind share it.
 *
 *  A face of N texels has about N / 2 texels per unit of the sphere's radius in its centre: draw a sphere of R pixels from a map of at
 *  least 2 R. Values are stored as 32 bit floats. Baking runs from several threads at once (BakeRows of different rows, each thread
 *  with its own scratch); sampling is const and thread safe.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereMap
{
    public:

    CSphereMap( void );

    /** Takes away the channels and gives the memory of the values back */
    void Clear( void );

    /** Makes room for the channels at the face size (all values 0) */
    bool Setup( UInt32 faceSize, const GUCEF::vector< CORE::CString >& channels );

    UInt32 GetFaceSize( void ) const;

    /** The number of rows per face, gutter included: GetFaceSize() + 2 */
    UInt32 GetRowCount( void ) const;

    const GUCEF::vector< CORE::CString >& GetChannels( void ) const;

    /** The index of the channel, or -1 */
    Int32 FindChannel( const CORE::CString& channel ) const;

    /** The memory the values take */
    UInt64 GetByteSize( void ) const;

    /** The detail limit that suits the face size: N / 4 */
    Float64 GetMaxFrequency( void ) const;

    /** Bakes the rows [ rowBegin, rowEnd ) of a face ( 0 .. 5 ), gutter rows included ( 0 .. GetRowCount() ) */
    bool BakeRows( const CFieldGraph& graph, UInt32 face, UInt32 rowBegin, UInt32 rowEnd, CFieldGraph::CScratch& scratch );

    /** Bakes all faces with 'threads' threads (1: on the calling thread) */
    bool Bake( const CFieldGraph& graph, UInt32 threads );

    /** The value of the channel in the direction (need not be of unit length): bilinear, and continuous across the edges of the faces */
    Float64 Sample( UInt32 channel, Float64 x, Float64 y, Float64 z ) const;

    /** The values of all channels in the direction, as Sample() gives them: 'values' takes GetChannels().size() numbers. Faster than one Sample() per channel */
    void SampleAll( Float64 x, Float64 y, Float64 z, Float64* values ) const;

    /** The point on the unit sphere of a texel of a face, gutter included ( column and row 0 .. GetRowCount() ) */
    void TexelDirection( UInt32 face, UInt32 column, UInt32 row, Float64* direction ) const;

    private:

    /** Adds 'weight' times the bilinear values of the channels [ first, first + count ) on one face; 'along' is the absolute value of the direction along the axis of the face */
    void AccumulateFace( UInt32 face, Float64 x, Float64 y, Float64 z, Float64 along, Float64 weight, UInt32 first, UInt32 count, Float64* values ) const;

    void SampleRange( UInt32 first, UInt32 count, Float64 x, Float64 y, Float64 z, Float64* values ) const;

    UInt32 m_faceSize;
    GUCEF::vector< CORE::CString > m_channels;
    GUCEF::vector< Float32 > m_values;      /**< 6 faces of ( N + 2 )^2 texels, each with the values of all channels after each other */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHEREMAP_H ? */
