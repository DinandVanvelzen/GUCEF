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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefVECTORGFX_CSphereChannelSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSphereChannelSource::CSphereChannelSource( const CFieldGraph& graph, const CSphereMap* map, Float64 maxFrequency )
    : m_graph( graph )
    , m_map( map )
    , m_maxFrequency( maxFrequency )
    , m_scratch()
    , m_names()
    , m_outputs()
    , m_all()
{GUCEF_TRACE;

    for ( UInt32 c=0; c<CH_COUNT; ++c )
        m_mapIndex[ c ] = GUCEF_NULL != map ? map->FindChannel( GetSphereChannelName( c ) ) : -1;
    if ( GUCEF_NULL != map )
        m_all.resize( map->GetChannels().size() );
}

/*-------------------------------------------------------------------------*/

void
CSphereChannelSource::SampleInto( const UInt32* wanted, UInt32 count, const bool* has, const Float64* points, UInt32 n, GUCEF::vector< Float64 >* const* targets )
{GUCEF_TRACE;

    if ( 0 == n )
        return;
    if ( GUCEF_NULL != m_map )
    {
        UInt32 present = 0, only = 0;
        for ( UInt32 k=0; k<count; ++k )
            if ( has[ wanted[ k ] ] && m_mapIndex[ wanted[ k ] ] >= 0 )
            {
                ++present;
                only = wanted[ k ];
            }
        if ( 0 == present )
            return;
        if ( 1 == present )
        {
            const UInt32 index = (UInt32) m_mapIndex[ only ];
            Float64* target = &( *targets[ only ] )[ 0 ];
            for ( UInt32 i=0; i<n; ++i )
                target[ i ] = m_map->Sample( index, points[ 3 * i ], points[ 3 * i + 1 ], points[ 3 * i + 2 ] );
            return;
        }
        for ( UInt32 i=0; i<n; ++i )
        {
            m_map->SampleAll( points[ 3 * i ], points[ 3 * i + 1 ], points[ 3 * i + 2 ], &m_all[ 0 ] );
            for ( UInt32 k=0; k<count; ++k )
            {
                const UInt32 c = wanted[ k ];
                if ( has[ c ] && m_mapIndex[ c ] >= 0 )
                    ( *targets[ c ] )[ i ] = m_all[ m_mapIndex[ c ] ];
            }
        }
        return;
    }
    m_names.clear();
    m_outputs.clear();
    for ( UInt32 k=0; k<count; ++k )
        if ( has[ wanted[ k ] ] )
        {
            m_names.push_back( GetSphereChannelName( wanted[ k ] ) );
            m_outputs.push_back( &( *targets[ wanted[ k ] ] )[ 0 ] );
        }
    if ( m_names.empty() )
        return;
    const CFieldBatch batch( points, n, m_maxFrequency );
    m_graph.Evaluate( batch, m_names, &m_outputs[ 0 ], m_scratch );
}

/*-------------------------------------------------------------------------*/

void
CSphereChannelSource::Sample( const UInt32* wanted, UInt32 count, const bool* has, const Float64* points, UInt32 n, GUCEF::vector< Float64 >* values )
{GUCEF_TRACE;

    GUCEF::vector< Float64 >* targets[ CH_COUNT ];
    for ( UInt32 c=0; c<CH_COUNT; ++c )
        targets[ c ] = &values[ c ];
    SampleInto( wanted, count, has, points, n, targets );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
