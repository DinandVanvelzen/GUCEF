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

#ifndef GUCEF_MATH_SAMPLEWARPING_H
#include "gucefMATH_SampleWarping.h"
#define GUCEF_MATH_SAMPLEWARPING_H
#endif /* GUCEF_MATH_SAMPLEWARPING_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#include "gucefLIGHTBAKE_CPathTracer.h"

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

inline Float32
Luminance( const TVector3& colour )
{
    return MATH::GetRelativeLuminance( colour.x, colour.y, colour.z );
}

/*-------------------------------------------------------------------------*/

inline TVector3
Negated( const TVector3& v )
{
    return TVector3( -v.x, -v.y, -v.z );
}

/*-------------------------------------------------------------------------*/

inline TVector3
Multiplied( const TVector3& a, const TVector3& b )
{
    return TVector3( a.x * b.x, a.y * b.y, a.z * b.z );
}

/*-------------------------------------------------------------------------*/

inline Float32
MaxComponent( const TVector3& v )
{
    Float32 m = v.x > v.y ? v.x : v.y;
    return m > v.z ? m : v.z;
}

/*-------------------------------------------------------------------------*/

/** The direction to the light for a shadow ray: jittered over the source of the light; the distance is that to the jittered point */
void
GetLightTarget( const CBakeLight& light, const TVector3& position, MATH::CRandomStream& random, TVector3& toLight, Float32& distance )
{
    if ( LIGHTTYPE_DIRECTIONAL == light.GetType() )
    {
        toLight = Negated( light.GetDirection() );
        distance = 3.0e+38f;
        if ( light.GetSourceRadius() > 0.0f )
        {
            const Float32 u = random.NextFloat32();
            const Float32 v = random.NextFloat32();
            const TVector3 local = MATH::UniformCone< Float32 >( u, v, cosf( light.GetSourceRadius() ) );
            toLight = MATH::OrientAroundNormal( local, toLight );
        }
        return;
    }

    TVector3 target = light.GetPosition();
    if ( light.GetSourceRadius() > 0.0f )
    {
        const Float32 u = random.NextFloat32();
        const Float32 v = random.NextFloat32();
        target = target + MATH::UniformSphere< Float32 >( u, v ) * light.GetSourceRadius();
    }
    const TVector3 delta = target - position;
    distance = delta.GetLength();
    toLight = distance > 0.0f ? delta * ( 1.0f / distance ) : TVector3( 0.0f, 1.0f, 0.0f );
}

}

/*-------------------------------------------------------------------------*/

CPathTracer::CPathTracer( const CBakeGeometry& geometry, const CBakeSettings& settings )
    : m_geometry( geometry )
    , m_settings( settings )
    , m_lightCount( geometry.GetScene().GetLightCount() )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

TVector3
CPathTracer::SampleDirectLight( const CBakeLight& light, const TVector3& position, const TVector3& origin, const TVector3& geometricNormal,
                                const TVector3& shadingNormal, TRandomStream& random, TVector3* dominantDirection ) const
{GUCEF_TRACE;

    TVector3 toLight;
    Float32 distance;
    TVector3 irradiance;
    if ( !light.EvaluateIncident( position, toLight, distance, irradiance ) )
        return TVector3( 0.0f, 0.0f, 0.0f );

    // soft shadows: the shadow ray goes to a point of the source, the falloff stays that of its centre
    Float32 targetDistance = distance;
    if ( light.GetSourceRadius() > 0.0f )
        GetLightTarget( light, position, random, toLight, targetDistance );

    const Float32 cosShading = shadingNormal.Dot( toLight );
    const Float32 cosGeometric = geometricNormal.Dot( toLight );
    if ( cosShading <= 0.0f || cosGeometric <= 0.0f )
        return TVector3( 0.0f, 0.0f, 0.0f );

    const Float32 limit = LIGHTTYPE_DIRECTIONAL == light.GetType() ? m_geometry.GetExtent() * 4.0f + 1.0f : targetDistance - m_geometry.GetRayBias() * 2.0f;
    if ( limit > 0.0f && m_geometry.IsOccluded( origin, toLight, limit ) )
        return TVector3( 0.0f, 0.0f, 0.0f );

    const TVector3 contribution = irradiance * ( cosShading * MATH::CTMathConstants< Float32 >::InversePi() );
    if ( GUCEF_NULL != dominantDirection )
        *dominantDirection = *dominantDirection + toLight * Luminance( contribution );
    return contribution;
}

/*-------------------------------------------------------------------------*/

TVector3
CPathTracer::SampleEmitters( const TVector3& position, const TVector3& origin, const TVector3& geometricNormal,
                             const TVector3& shadingNormal, TRandomStream& random, TVector3* dominantDirection ) const
{GUCEF_TRACE;

    if ( 0 == m_geometry.GetEmitterCount() )
        return TVector3( 0.0f, 0.0f, 0.0f );

    const Float32 xi0 = random.NextFloat32();
    const Float32 xi1 = random.NextFloat32();
    const Float32 xi2 = random.NextFloat32();
    UInt32 triangle;
    TVector3 point;
    TVector3 normal;
    Float32 pdfArea;
    if ( !m_geometry.SampleEmitter( xi0, xi1, xi2, triangle, point, normal, pdfArea ) )
        return TVector3( 0.0f, 0.0f, 0.0f );

    const TVector3 delta = point - position;
    const Float32 squaredDistance = delta.GetSquaredLength();
    if ( squaredDistance < 1.0e-10f )
        return TVector3( 0.0f, 0.0f, 0.0f );
    const Float32 distance = sqrtf( squaredDistance );
    const TVector3 toLight = delta * ( 1.0f / distance );

    const Float32 cosShading = shadingNormal.Dot( toLight );
    const Float32 cosGeometric = geometricNormal.Dot( toLight );
    if ( cosShading <= 0.0f || cosGeometric <= 0.0f )
        return TVector3( 0.0f, 0.0f, 0.0f );

    const TVector3 emission = m_geometry.GetEmission( triangle, Negated( toLight ) );
    const Float32 cosLight = fabsf( normal.Dot( toLight ) );
    if ( cosLight <= 1.0e-6f || ( emission.x <= 0.0f && emission.y <= 0.0f && emission.z <= 0.0f ) )
        return TVector3( 0.0f, 0.0f, 0.0f );

    const Float32 limit = distance * 0.999f - m_geometry.GetRayBias() * 2.0f;
    if ( limit > 0.0f && m_geometry.IsOccluded( origin, toLight, limit ) )
        return TVector3( 0.0f, 0.0f, 0.0f );

    // multiple importance sampling with the cosine sampling of the paths: the power heuristic of the two densities
    // over solid angle, which keeps a receiver next to an emitter free of the spikes of the area sampling
    const Float32 pdfEmitter = pdfArea * squaredDistance / cosLight;
    const Float32 pdfCosine = cosShading * MATH::CTMathConstants< Float32 >::InversePi();
    const Float32 ratio = pdfCosine / pdfEmitter;
    const Float32 misWeight = 1.0f / ( 1.0f + ratio * ratio );
    const Float32 weight = cosShading * cosLight / ( squaredDistance * pdfArea ) * MATH::CTMathConstants< Float32 >::InversePi() * misWeight;
    const TVector3 contribution = emission * weight;
    if ( GUCEF_NULL != dominantDirection )
        *dominantDirection = *dominantDirection + toLight * Luminance( contribution );
    return contribution;
}

/*-------------------------------------------------------------------------*/

TVector3
CPathTracer::SampleDirect( const TVector3& position, const TVector3& geometricNormal, const TVector3& shadingNormal,
                           TRandomStream& random, bool includeMixedDirect, TVector3* dominantDirection ) const
{GUCEF_TRACE;

    const TVector3 origin = position + geometricNormal * m_geometry.GetRayBias();
    TVector3 result( 0.0f, 0.0f, 0.0f );
    for ( UInt32 i=0; i<m_lightCount; ++i )
    {
        const CBakeLight& light = m_geometry.GetScene().GetLight( i );
        if ( !light.IsBaked() && !( includeMixedDirect && light.IsMixed() ) )
            continue;
        result = result + SampleDirectLight( light, position, origin, geometricNormal, shadingNormal, random, dominantDirection );
    }
    result = result + SampleEmitters( position, origin, geometricNormal, shadingNormal, random, dominantDirection );
    return result;
}

/*-------------------------------------------------------------------------*/

TVector3
CPathTracer::SampleIndirect( const TVector3& position, const TVector3& geometricNormal, const TVector3& shadingNormal, UInt32 bouncesLeft,
                             TRandomStream& random, TVector3* dominantDirection ) const
{GUCEF_TRACE;

    const CBakeScene& scene = m_geometry.GetScene();
    const Float32 maxDistance = m_geometry.GetExtent() * 4.0f + 1.0f;

    TVector3 result( 0.0f, 0.0f, 0.0f );
    TVector3 throughput( 1.0f, 1.0f, 1.0f );
    TVector3 point = position;
    TVector3 geometric = geometricNormal;
    TVector3 shading = shadingNormal;
    TVector3 firstDirection( 0.0f, 0.0f, 0.0f );

    for ( UInt32 bounce=0; ; ++bounce )
    {
        const Float32 u = random.NextFloat32();
        const Float32 v = random.NextFloat32();
        const TVector3 local = MATH::CosineHemisphere< Float32 >( u, v );
        const TVector3 direction = MATH::OrientAroundNormal( local, shading );
        if ( direction.Dot( geometric ) <= 1.0e-4f )
            break;
        if ( 0 == bounce )
            firstDirection = direction;

        CBakeHit hit;
        if ( !m_geometry.Intersect( point + geometric * m_geometry.GetRayBias(), direction, maxDistance, hit ) )
        {
            result = result + Multiplied( throughput, scene.GetSky().Evaluate( direction ) );
            break;
        }

        // the emission this ray reaches: the other half of the multiple importance sampling of SampleEmitters
        const TVector3 emission = m_geometry.GetEmission( hit.GetTriangle(), Negated( direction ) );
        if ( emission.x > 0.0f || emission.y > 0.0f || emission.z > 0.0f )
        {
            Float32 misWeight = 1.0f;
            const Float32 pdfArea = m_geometry.GetEmitterPdfArea( hit.GetTriangle() );
            if ( pdfArea > 0.0f )
            {
                const Float32 cosLight = fabsf( hit.GetGeometricNormal().Dot( direction ) );
                const Float32 pdfCosine = shading.Dot( direction ) * MATH::CTMathConstants< Float32 >::InversePi();
                if ( cosLight <= 1.0e-6f )
                {
                    misWeight = 1.0f;
                }
                else
                {
                    const Float32 pdfEmitter = pdfArea * hit.GetDistance() * hit.GetDistance() / cosLight;
                    const Float32 ratio = pdfEmitter / pdfCosine;
                    misWeight = 1.0f / ( 1.0f + ratio * ratio );
                }
            }
            result = result + Multiplied( throughput, emission ) * misWeight;
        }
        if ( bounce >= bouncesLeft )
            break;

        const CBakeMaterial& material = scene.GetMaterial( hit.GetMaterialIndex() );
        const TVector3 albedo = material.EvaluateAlbedo( hit.GetSurfaceUv().x, hit.GetSurfaceUv().y );
        const TVector3 direct = SampleDirect( hit.GetPosition(), hit.GetGeometricNormal(), hit.GetShadingNormal(), random, true, GUCEF_NULL );
        result = result + Multiplied( throughput, Multiplied( albedo, direct ) );
        throughput = Multiplied( throughput, albedo );

        const Float32 peak = MaxComponent( throughput );
        if ( peak <= 1.0e-5f )
            break;
        if ( bounce + 1 >= m_settings.GetRussianRouletteFromBounce() )
        {
            Float32 survive = peak;
            if ( survive > 0.95f ) survive = 0.95f;
            if ( survive < 0.05f ) survive = 0.05f;
            if ( random.NextFloat32() >= survive )
                break;
            throughput = throughput * ( 1.0f / survive );
        }

        point = hit.GetPosition();
        geometric = hit.GetGeometricNormal();
        shading = hit.GetShadingNormal();
    }

    if ( GUCEF_NULL != dominantDirection )
        *dominantDirection = *dominantDirection + firstDirection * Luminance( result );
    return result;
}

/*-------------------------------------------------------------------------*/

TVector3
CPathTracer::SampleIrradiance( const TVector3& position, const TVector3& geometricNormal, const TVector3& shadingNormal,
                               TRandomStream& random, bool includeMixedDirect, TVector3* dominantDirection ) const
{GUCEF_TRACE;

    const TVector3 direct = SampleDirect( position, geometricNormal, shadingNormal, random, includeMixedDirect, dominantDirection );
    const TVector3 indirect = SampleIndirect( position, geometricNormal, shadingNormal, m_settings.GetBounces(), random, dominantDirection );
    return direct + indirect;
}

/*-------------------------------------------------------------------------*/

TVector3
CPathTracer::ShadeHit( const CBakeHit& hit, UInt32 bouncesLeft, TRandomStream& random ) const
{GUCEF_TRACE;

    const CBakeMaterial& material = m_geometry.GetScene().GetMaterial( hit.GetMaterialIndex() );
    const TVector3 albedo = material.EvaluateAlbedo( hit.GetSurfaceUv().x, hit.GetSurfaceUv().y );
    const TVector3 direct = SampleDirect( hit.GetPosition(), hit.GetGeometricNormal(), hit.GetShadingNormal(), random, true, GUCEF_NULL );
    const TVector3 indirect = SampleIndirect( hit.GetPosition(), hit.GetGeometricNormal(), hit.GetShadingNormal(), bouncesLeft, random, GUCEF_NULL );
    return Multiplied( albedo, direct + indirect );
}

/*-------------------------------------------------------------------------*/

TVector3
CPathTracer::TraceRadiance( const TVector3& origin, const TVector3& direction, TRandomStream& random, bool includeEmission ) const
{GUCEF_TRACE;

    CBakeHit hit;
    if ( !m_geometry.Intersect( origin, direction, m_geometry.GetExtent() * 4.0f + 1.0f, hit ) )
        return m_geometry.GetScene().GetSky().Evaluate( direction );

    TVector3 radiance = ShadeHit( hit, m_settings.GetBounces(), random );
    if ( includeEmission )
        radiance = radiance + m_geometry.GetEmission( hit.GetTriangle(), Negated( direction ) );
    return radiance;
}

/*-------------------------------------------------------------------------*/

Float32
CPathTracer::SampleLightVisibility( UInt32 lightIndex, const TVector3& position, const TVector3& geometricNormal, TRandomStream& random ) const
{GUCEF_TRACE;

    const CBakeLight& light = m_geometry.GetScene().GetLight( lightIndex );
    TVector3 toLight;
    Float32 distance;
    GetLightTarget( light, position, random, toLight, distance );
    if ( geometricNormal.Dot( toLight ) <= 0.0f )
        return 0.0f;

    const TVector3 origin = position + geometricNormal * m_geometry.GetRayBias();
    const Float32 limit = LIGHTTYPE_DIRECTIONAL == light.GetType() ? m_geometry.GetExtent() * 4.0f + 1.0f : distance - m_geometry.GetRayBias() * 2.0f;
    if ( limit > 0.0f && m_geometry.IsOccluded( origin, toLight, limit ) )
        return 0.0f;
    return 1.0f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
