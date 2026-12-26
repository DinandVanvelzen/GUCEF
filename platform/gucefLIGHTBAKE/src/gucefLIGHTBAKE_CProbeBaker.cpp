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

#include <math.h>

#ifndef GUCEF_MATH_LOWDISCREPANCYSEQUENCES_H
#include "gucefMATH_LowDiscrepancySequences.h"
#define GUCEF_MATH_LOWDISCREPANCYSEQUENCES_H
#endif /* GUCEF_MATH_LOWDISCREPANCYSEQUENCES_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_CPCG32_H
#include "gucefMATH_CPcg32.h"
#define GUCEF_MATH_CPCG32_H
#endif /* GUCEF_MATH_CPCG32_H ? */

#include "gucefLIGHTBAKE_CBakeParallelRunner.h"
#include "gucefLIGHTBAKE_CProbeBaker.h"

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

/** Bakes the cells of a grid */
class CProbeCellProcessor : public CIBakeWorkProcessor
{
    public:

    CProbeCellProcessor( const CProbeBaker& baker, CBakedProbeField& field, const MT::CTAtomic< bool >* cancelFlag, MT::CTAtomic< UInt32 >* progressCells )
        : CIBakeWorkProcessor(), m_baker( baker ), m_field( field ), m_cancelFlag( cancelFlag ), m_progressCells( progressCells ) {}

    virtual void ProcessItem( UInt32 itemIndex ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_cancelFlag && m_cancelFlag->Load() )
            return;
        const TVector3 position = m_field.GetCellPosition( itemIndex );
        MATH::CSphericalHarmonicsL2 harmonics;
        const bool isValid = !m_baker.IsInsideGeometry( position );
        if ( isValid )
            m_baker.BakeProbe( position, itemIndex, harmonics );
        m_field.SetCell( itemIndex, isValid, harmonics );
        if ( GUCEF_NULL != m_progressCells )
            m_progressCells->FetchAdd( 1 );
    }

    private:

    const CProbeBaker& m_baker;
    CBakedProbeField& m_field;
    const MT::CTAtomic< bool >* m_cancelFlag;
    MT::CTAtomic< UInt32 >* m_progressCells;
};

}

/*-------------------------------------------------------------------------*/

CProbeBaker::CProbeBaker( const CPathTracer& tracer )
    : m_tracer( tracer )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CProbeBaker::BakeProbe( const TVector3& position, UInt32 probeIndex, MATH::CSphericalHarmonicsL2& harmonics ) const
{GUCEF_TRACE;

    harmonics.SetZero();
    const CBakeSettings& settings = m_tracer.GetSettings();
    const UInt32 count = settings.GetProbeSamples() > 0 ? settings.GetProbeSamples() : 1;
    MATH::CRandomStream random( MATH::CPcg32( settings.GetSeed(), 0x100000000ULL | (UInt64) probeIndex ) );

    const Float32 weight = 4.0f * MATH::CTMathConstants< Float32 >::Pi() / (Float32) count;
    for ( UInt32 i=0; i<count; ++i )
    {
        const TVector3 direction = MATH::FibonacciSphere< Float32 >( i, count );
        const TVector3 radiance = m_tracer.TraceRadiance( position, direction, random, true );
        if ( radiance.IsFinite() )
            harmonics.AddRadiance( direction.x, direction.y, direction.z, radiance.x, radiance.y, radiance.z, weight );
    }
}

/*-------------------------------------------------------------------------*/

bool
CProbeBaker::IsInsideGeometry( const TVector3& position ) const
{GUCEF_TRACE;

    const CBakeGeometry& geometry = m_tracer.GetGeometry();
    UInt32 backFaces = 0;
    UInt32 directions = 0;
    for ( Int32 z=-1; z<=1; ++z )
    {
        for ( Int32 y=-1; y<=1; ++y )
        {
            for ( Int32 x=-1; x<=1; ++x )
            {
                if ( 0 == x && 0 == y && 0 == z )
                    continue;
                const Int32 nonZero = ( 0 != x ? 1 : 0 ) + ( 0 != y ? 1 : 0 ) + ( 0 != z ? 1 : 0 );
                if ( 2 == nonZero )
                    continue;    // the 6 axes and the 8 diagonals
                const TVector3 direction = TVector3( (Float32) x, (Float32) y, (Float32) z ).Normalized();
                ++directions;
                CBakeHit hit;
                if ( geometry.Intersect( position, direction, geometry.GetExtent() * 4.0f + 1.0f, hit ) && !hit.IsFrontFace() )
                    ++backFaces;
            }
        }
    }
    return backFaces * 2 > directions;
}

/*-------------------------------------------------------------------------*/

bool
CProbeBaker::BakeField( CBakedProbeField& field, const MT::CTAtomic< bool >* cancelFlag, MT::CTAtomic< UInt32 >* progressCells ) const
{GUCEF_TRACE;

    const CBakeScene& scene = m_tracer.GetGeometry().GetScene();
    TVector3 minCorner;
    TVector3 maxCorner;
    if ( !scene.GetBounds( minCorner, maxCorner ) )
        return false;

    Float32 spacing = m_tracer.GetSettings().GetProbeSpacing();
    if ( spacing <= 0.0f )
        spacing = 1.0f;
    const TVector3 size = maxCorner - minCorner;
    const UInt32 countX = (UInt32) floorf( size.x / spacing ) + 1;
    const UInt32 countY = (UInt32) floorf( size.y / spacing ) + 1;
    const UInt32 countZ = (UInt32) floorf( size.z / spacing ) + 1;
    field.Initialize( minCorner, spacing, countX, countY, countZ );

    CProbeCellProcessor processor( *this, field, cancelFlag, progressCells );
    CBakeParallelRunner runner;
    const UInt32 processed = runner.Run( field.GetCellCount(), processor, m_tracer.GetSettings().GetThreadCount(), cancelFlag );
    return processed == field.GetCellCount() && !( GUCEF_NULL != cancelFlag && cancelFlag->Load() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
