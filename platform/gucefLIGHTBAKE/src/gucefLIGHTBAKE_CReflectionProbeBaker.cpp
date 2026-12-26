/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_MATH_CPCG32_H
#include "gucefMATH_CPcg32.h"
#define GUCEF_MATH_CPCG32_H
#endif /* GUCEF_MATH_CPCG32_H ? */

#include "gucefLIGHTBAKE_CBakeParallelRunner.h"
#include "gucefLIGHTBAKE_CReflectionProbeBaker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Bakes the rows of the 6 faces of a cube: item = face * size + row */
class CCubeRowProcessor : public CIBakeWorkProcessor
{
    public:

    CCubeRowProcessor( const CPathTracer& tracer, const TVector3& position, UInt32 probeIndex, UInt32 size,
                       IMAGE::CCubemapPrefilter::TFloatVector ( &faces )[ 6 ], const MT::CTAtomic< bool >* cancelFlag )
        : CIBakeWorkProcessor(), m_tracer( tracer ), m_position( position ), m_probeIndex( probeIndex ), m_size( size )
        , m_faces( faces ), m_cancelFlag( cancelFlag ) {}

    virtual void ProcessItem( UInt32 itemIndex ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt32 face = itemIndex / m_size;
        const UInt32 y = itemIndex % m_size;
        const CBakeSettings& settings = m_tracer.GetSettings();
        const UInt32 samples = settings.GetReflectionProbeSamples() > 0 ? settings.GetReflectionProbeSamples() : 1;
        for ( UInt32 x=0; x<m_size; ++x )
        {
            if ( GUCEF_NULL != m_cancelFlag && m_cancelFlag->Load() )
                return;
            Float32 raw[ 3 ];
            IMAGE::CCubemapPrefilter::GetTexelDirection( face, x, y, m_size, raw );
            TVector3 direction;
            if ( !TVector3( raw[ 0 ], raw[ 1 ], raw[ 2 ] ).TryNormalize( direction, 1.0e-12f ) )
                continue;

            const UInt32 texel = ( face * m_size + y ) * m_size + x;
            MATH::CRandomStream random( MATH::CPcg32( settings.GetSeed(), ( (UInt64) ( 0x200 + m_probeIndex ) << 32 ) | (UInt64) texel ) );
            TVector3 sum( 0.0f, 0.0f, 0.0f );
            for ( UInt32 s=0; s<samples; ++s )
            {
                const TVector3 radiance = m_tracer.TraceRadiance( m_position, direction, random, true );
                if ( radiance.IsFinite() )
                    sum = sum + radiance;
            }
            sum = sum * ( 1.0f / (Float32) samples );
            Float32* out = &m_faces[ face ][ ( (size_t) y * m_size + x ) * 4 ];
            out[ 0 ] = sum.x; out[ 1 ] = sum.y; out[ 2 ] = sum.z; out[ 3 ] = 1.0f;
        }
    }

    private:

    const CPathTracer& m_tracer;
    TVector3 m_position;
    UInt32 m_probeIndex;
    UInt32 m_size;
    IMAGE::CCubemapPrefilter::TFloatVector ( &m_faces )[ 6 ];
    const MT::CTAtomic< bool >* m_cancelFlag;
};

}

/*-------------------------------------------------------------------------*/

CReflectionProbeBaker::CReflectionProbeBaker( const CPathTracer& tracer )
    : m_tracer( tracer )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CReflectionProbeBaker::Bake( const TVector3& position, UInt32 probeIndex, IMAGE::CCubemapPrefilter::TConvention convention,
                             CBakedReflectionProbe& probe, const MT::CTAtomic< bool >* cancelFlag ) const
{GUCEF_TRACE;

    const UInt32 size = m_tracer.GetSettings().GetReflectionProbeSize();
    if ( size < 1 )
        return false;

    IMAGE::CCubemapPrefilter::TFloatVector faces[ 6 ];
    for ( UInt32 f=0; f<6; ++f )
        faces[ f ].assign( (size_t) size * size * 4, 0.0f );

    CCubeRowProcessor processor( m_tracer, position, probeIndex, size, faces, cancelFlag );
    CBakeParallelRunner runner;
    const UInt32 processed = runner.Run( 6 * size, processor, m_tracer.GetSettings().GetThreadCount(), cancelFlag );
    if ( processed < 6 * size || ( GUCEF_NULL != cancelFlag && cancelFlag->Load() ) )
        return false;

    const Float32* const facePointers[ 6 ] = { &faces[ 0 ][ 0 ], &faces[ 1 ][ 0 ], &faces[ 2 ][ 0 ], &faces[ 3 ][ 0 ], &faces[ 4 ][ 0 ], &faces[ 5 ][ 0 ] };
    IMAGE::CCubemapPrefilter prefilter( convention );
    probe.m_position = position;
    probe.m_size = size;
    probe.m_convention = convention;
    return prefilter.Prefilter( facePointers, size, probe.m_levels );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
