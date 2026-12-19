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

#ifndef GUCEF_MATH_CPCG32_H
#include "gucefMATH_CPcg32.h"
#define GUCEF_MATH_CPCG32_H
#endif /* GUCEF_MATH_CPCG32_H ? */

#include "gucefLIGHTBAKE_CBakeParallelRunner.h"
#include "gucefLIGHTBAKE_CLightmapBaker.h"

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

/** The edge of the square groups of texels that are the work items */
const UInt32 TileSize = 16;

/*-------------------------------------------------------------------------*/

/** Bakes the texels of the tiles of a page */
class CTileProcessor : public CIBakeWorkProcessor
{
    public:

    CTileProcessor( const CPathTracer& tracer, UInt32 pageIndex, CLightmapPage& page, const GUCEF::vector< UInt32 >& tiles,
                    const GUCEF::vector< UInt32 >& shadowMaskLights, const MT::CTAtomic< bool >* cancelFlag, MT::CTAtomic< UInt32 >& bakedTexels, MT::CTAtomic< UInt32 >* progressTexels )
        : CIBakeWorkProcessor()
        , m_tracer( tracer ), m_pageIndex( pageIndex ), m_page( page ), m_tiles( tiles )
        , m_shadowMaskLights( shadowMaskLights ), m_cancelFlag( cancelFlag ), m_bakedTexels( &bakedTexels ), m_progressTexels( progressTexels )
        , m_tilesPerRow( ( page.GetWidth() + TileSize - 1 ) / TileSize )
    {
    }

    virtual void ProcessItem( UInt32 itemIndex ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt32 tile = m_tiles[ itemIndex ];
        const UInt32 x0 = ( tile % m_tilesPerRow ) * TileSize;
        const UInt32 y0 = ( tile / m_tilesPerRow ) * TileSize;
        for ( UInt32 y=y0; y<y0+TileSize && y<m_page.GetHeight(); ++y )
        {
            for ( UInt32 x=x0; x<x0+TileSize && x<m_page.GetWidth(); ++x )
            {
                const UInt32 texel = y * m_page.GetWidth() + x;
                if ( !m_page.IsCovered( texel ) )
                    continue;
                if ( GUCEF_NULL != m_cancelFlag && m_cancelFlag->Load() )
                    return;
                if ( !BakeTexel( texel ) )
                    return;
                m_bakedTexels->FetchAdd( 1 );
                if ( GUCEF_NULL != m_progressTexels )
                    m_progressTexels->FetchAdd( 1 );
            }
        }
    }

    private:

    /** Returns false when the bake was cancelled before the texel was finished */
    bool BakeTexel( UInt32 texel )
    {GUCEF_TRACE;

        const CBakeSettings& settings = m_tracer.GetSettings();
        MATH::CRandomStream random( MATH::CPcg32( settings.GetSeed(), ( (UInt64) m_pageIndex << 32 ) | (UInt64) texel ) );

        const TVector3 position = m_page.GetPosition( texel );
        const TVector3 normal = m_page.GetNormal( texel );
        const TVector3 geometricNormal = m_page.GetGeometricNormal( texel );
        const bool wantsDirection = m_page.HasDirection();

        const UInt32 samples = settings.GetSamplesPerTexel() > 0 ? settings.GetSamplesPerTexel() : 1;
        TVector3 sum( 0.0f, 0.0f, 0.0f );
        TVector3 dominant( 0.0f, 0.0f, 0.0f );
        for ( UInt32 s=0; s<samples; ++s )
        {
            if ( 0 == ( s & 63 ) && GUCEF_NULL != m_cancelFlag && m_cancelFlag->Load() )
                return false;
            const TVector3 sample = m_tracer.SampleIrradiance( position, geometricNormal, normal, random, false, wantsDirection ? &dominant : GUCEF_NULL );
            // an unlit or invalid sample counts as black
            if ( sample.IsFinite() )
                sum = sum + sample;
        }
        m_page.SetRadiance( texel, sum * ( 1.0f / (Float32) samples ) );

        if ( wantsDirection )
        {
            TVector3 direction;
            if ( !dominant.TryNormalize( direction, 1.0e-12f ) )
                direction = normal;
            Float32 rebalance = direction.Dot( normal ) + 0.5f;
            if ( rebalance < 1.0e-4f )
                rebalance = 1.0e-4f;
            const Float32 stored[ 4 ] = { direction.x * 0.5f + 0.5f, direction.y * 0.5f + 0.5f, direction.z * 0.5f + 0.5f, rebalance };
            m_page.SetDirection( texel, stored );
        }

        if ( m_page.HasShadowMask() )
        {
            const UInt32 maskSamples = samples < 64 ? samples : 64;
            for ( size_t channel=0; channel<m_shadowMaskLights.size() && channel<CLightmapPage::MaxShadowMaskChannels; ++channel )
            {
                Float32 visible = 0.0f;
                for ( UInt32 s=0; s<maskSamples; ++s )
                    visible += m_tracer.SampleLightVisibility( m_shadowMaskLights[ channel ], position, geometricNormal, random );
                m_page.SetShadowMask( texel, (UInt32) channel, visible / (Float32) maskSamples );
            }
        }
        return true;
    }

    const CPathTracer& m_tracer;
    UInt32 m_pageIndex;
    CLightmapPage& m_page;
    const GUCEF::vector< UInt32 >& m_tiles;
    const GUCEF::vector< UInt32 >& m_shadowMaskLights;
    const MT::CTAtomic< bool >* m_cancelFlag;
    MT::CTAtomic< UInt32 >* m_bakedTexels;
    MT::CTAtomic< UInt32 >* m_progressTexels;
    UInt32 m_tilesPerRow;
};

}

/*-------------------------------------------------------------------------*/

CLightmapBaker::CLightmapBaker( const CPathTracer& tracer )
    : m_tracer( tracer )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CLightmapBaker::GetShadowMaskLights( const CBakeScene& scene, GUCEF::vector< UInt32 >& lightIndices )
{GUCEF_TRACE;

    lightIndices.clear();
    for ( UInt32 i=0; i<scene.GetLightCount() && lightIndices.size() < CLightmapPage::MaxShadowMaskChannels; ++i )
    {
        if ( scene.GetLight( i ).IsMixed() )
            lightIndices.push_back( i );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CLightmapBaker::Bake( UInt32 pageIndex, CLightmapPage& page, const MT::CTAtomic< bool >* cancelFlag, MT::CTAtomic< UInt32 >* progressTexels ) const
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > shadowMaskLights;
    if ( page.HasShadowMask() )
        GetShadowMaskLights( m_tracer.GetGeometry().GetScene(), shadowMaskLights );

    // the tiles that hold at least one covered texel
    const UInt32 tilesPerRow = ( page.GetWidth() + TileSize - 1 ) / TileSize;
    const UInt32 tilesPerColumn = ( page.GetHeight() + TileSize - 1 ) / TileSize;
    GUCEF::vector< UInt32 > tiles;
    for ( UInt32 ty=0; ty<tilesPerColumn; ++ty )
    {
        for ( UInt32 tx=0; tx<tilesPerRow; ++tx )
        {
            bool hasCovered = false;
            for ( UInt32 y=ty*TileSize; y<( ty + 1 ) * TileSize && y<page.GetHeight() && !hasCovered; ++y )
            {
                for ( UInt32 x=tx*TileSize; x<( tx + 1 ) * TileSize && x<page.GetWidth(); ++x )
                {
                    if ( page.IsCovered( y * page.GetWidth() + x ) )
                    {
                        hasCovered = true;
                        break;
                    }
                }
            }
            if ( hasCovered )
                tiles.push_back( ty * tilesPerRow + tx );
        }
    }

    MT::CTAtomic< UInt32 > baked( 0 );
    CTileProcessor processor( m_tracer, pageIndex, page, tiles, shadowMaskLights, cancelFlag, baked, progressTexels );
    CBakeParallelRunner runner;
    runner.Run( (UInt32) tiles.size(), processor, m_tracer.GetSettings().GetThreadCount(), cancelFlag );

    return baked.Load();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
