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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefLIGHTBAKE_CBakeGeometry.h"
#include "gucefLIGHTBAKE_CPathTracer.h"
#include "gucefLIGHTBAKE_CLightmapRasteriser.h"
#include "gucefLIGHTBAKE_CLightmapBaker.h"
#include "gucefLIGHTBAKE_CLightmapDenoiser.h"
#include "gucefLIGHTBAKE_CLightmapDilator.h"
#include "gucefLIGHTBAKE_CProbeBaker.h"
#include "gucefLIGHTBAKE_CReflectionProbeBaker.h"
#include "gucefLIGHTBAKE_CLightBaker.h"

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

CLightBaker::CLightBaker( const CBakeScene& scene, const CBakeSettings& settings )
    : m_scene( scene )
    , m_settings( settings )
    , m_geometry( GUCEF_NULL )
    , m_tracer( GUCEF_NULL )
    , m_listener( GUCEF_NULL )
    , m_cancelFlag( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CLightBaker::~CLightBaker()
{GUCEF_TRACE;

    GUCEF_DELETE m_tracer;
    GUCEF_DELETE m_geometry;
}

/*-------------------------------------------------------------------------*/

void
CLightBaker::SetProgressListener( CIBakeProgressListener* listener )
{GUCEF_TRACE;

    m_listener = listener;
}

/*-------------------------------------------------------------------------*/

void
CLightBaker::RequestCancel( void )
{GUCEF_TRACE;

    m_cancelFlag.Store( true );
}

/*-------------------------------------------------------------------------*/

void
CLightBaker::ResetCancel( void )
{GUCEF_TRACE;

    m_cancelFlag.Store( false );
}

/*-------------------------------------------------------------------------*/

bool
CLightBaker::IsCancelRequested( void ) const
{GUCEF_TRACE;

    return m_cancelFlag.Load();
}

/*-------------------------------------------------------------------------*/

void
CLightBaker::ReportProgress( TBakeStage stage, Float32 fraction ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_listener )
        m_listener->OnBakeProgress( stage, fraction );
}

/*-------------------------------------------------------------------------*/

bool
CLightBaker::EnsureTracer( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_tracer )
        return true;

    ReportProgress( BAKESTAGE_PREPARE, 0.0f );
    CBakeGeometry* geometry = GUCEF_NEW CBakeGeometry();
    if ( !geometry->Build( m_scene ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LightBaker: the scene is invalid or holds no triangles that cast shadows" );
        GUCEF_DELETE geometry;
        return false;
    }
    GUCEF_DELETE m_geometry;
    m_geometry = geometry;
    CPathTracer* tracer = GUCEF_NEW CPathTracer( *m_geometry, m_settings );
    m_tracer = tracer;
    ReportProgress( BAKESTAGE_PREPARE, 1.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightBaker::BakeLightmaps( CBakeResult& result )
{GUCEF_TRACE;

    result.Clear();
    if ( !EnsureTracer() )
        return false;

    // meshes that are not lightmapped need no atlas
    bool hasLightmapped = false;
    for ( UInt32 m=0; m<m_scene.GetMeshCount(); ++m )
    {
        if ( m_scene.GetMesh( m ).IsLightmapped() && m_scene.GetMesh( m ).GetTriangleCount() > 0 )
        {
            hasLightmapped = true;
            break;
        }
    }
    if ( !hasLightmapped )
    {
        ReportProgress( BAKESTAGE_DONE, 1.0f );
        return true;
    }

    ReportProgress( BAKESTAGE_ATLAS, 0.0f );
    if ( !result.m_atlas.Generate( m_scene, m_settings, &m_cancelFlag ) )
    {
        result.m_isCancelled = m_cancelFlag.Load();
        if ( !result.m_isCancelled )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LightBaker: the lightmap atlas could not be generated" );
        return false;
    }
    ReportProgress( BAKESTAGE_ATLAS, 1.0f );

    const bool hasDirection = m_settings.IsDirectionalLightmapEnabled();
    CLightmapBaker::GetShadowMaskLights( m_scene, result.m_shadowMaskLights );
    const bool hasShadowMask = !result.m_shadowMaskLights.empty();

    CLightmapRasteriser rasteriser;
    CLightmapBaker baker( *m_tracer );
    CLightmapDenoiser denoiser;
    CLightmapDilator dilator;
    const UInt32 pageCount = result.m_atlas.GetPageCount();
    result.m_pages.resize( pageCount );
    for ( UInt32 p=0; p<pageCount; ++p )
    {
        ReportProgress( BAKESTAGE_LIGHTMAPS, (Float32) p / (Float32) pageCount );
        rasteriser.Rasterise( m_scene, result.m_atlas, p, hasDirection, hasShadowMask, result.m_pages[ p ] );
        const UInt32 bakedTexels = baker.Bake( p, result.m_pages[ p ], &m_cancelFlag, GUCEF_NULL );
        result.m_bakedTexelCount += bakedTexels;
        if ( m_cancelFlag.Load() )
        {
            result.m_isCancelled = true;
            return false;
        }
        UInt32 coveredTexels = 0;
        for ( UInt32 t=0; t<result.m_pages[ p ].GetTexelCount(); ++t )
            coveredTexels += result.m_pages[ p ].IsCovered( t ) ? 1 : 0;
        if ( bakedTexels != coveredTexels )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LightBaker: " << coveredTexels - bakedTexels << " texels of lightmap page " << p << " could not be baked" );
            return false;
        }

        ReportProgress( BAKESTAGE_FILTER, (Float32) p / (Float32) pageCount );
        if ( m_settings.IsDenoiseEnabled() && m_settings.GetTexelsPerMetre() > 0.0f )
            denoiser.Denoise( result.m_pages[ p ], m_settings.GetDenoiseIterations(), 1.0f / m_settings.GetTexelsPerMetre() );
        dilator.Dilate( result.m_pages[ p ], m_settings.GetPadding() );
    }
    ReportProgress( BAKESTAGE_DONE, 1.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightBaker::BakeProbes( CBakedProbeField& field )
{GUCEF_TRACE;

    if ( !EnsureTracer() )
        return false;

    ReportProgress( BAKESTAGE_PROBES, 0.0f );
    CProbeBaker baker( *m_tracer );
    const bool done = baker.BakeField( field, &m_cancelFlag, GUCEF_NULL );
    ReportProgress( BAKESTAGE_PROBES, 1.0f );
    return done;
}

/*-------------------------------------------------------------------------*/

bool
CLightBaker::BakeReflectionProbes( const GUCEF::vector< TVector3 >& positions, IMAGE::CCubemapPrefilter::TConvention convention,
                                   GUCEF::vector< CBakedReflectionProbe >& probes )
{GUCEF_TRACE;

    probes.clear();
    if ( !EnsureTracer() )
        return false;

    CReflectionProbeBaker baker( *m_tracer );
    probes.resize( positions.size() );
    for ( size_t i=0; i<positions.size(); ++i )
    {
        ReportProgress( BAKESTAGE_REFLECTIONS, (Float32) i / (Float32) positions.size() );
        if ( !baker.Bake( positions[ i ], (UInt32) i, convention, probes[ i ], &m_cancelFlag ) )
            return false;
    }
    ReportProgress( BAKESTAGE_REFLECTIONS, 1.0f );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
