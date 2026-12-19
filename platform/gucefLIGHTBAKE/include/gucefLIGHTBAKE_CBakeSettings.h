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


#ifndef GUCEF_LIGHTBAKE_CBAKESETTINGS_H
#define GUCEF_LIGHTBAKE_CBAKESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_LIGHTBAKE_MACROS_H
#include "gucefLIGHTBAKE_macros.h"
#define GUCEF_LIGHTBAKE_MACROS_H
#endif /* GUCEF_LIGHTBAKE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The parameters of a bake. The defaults give a medium quality bake.
 *
 *  - Bounces: the number of indirect bounces after the direct light: 0 gives direct light only, 1 adds light that
 *    reflected once, and so on. Russian roulette ends paths from the bounce RussianRouletteFromBounce on.
 *  - Determinism: a bake with the same scene, settings and seed gives the same bytes on the same build, whatever the
 *    thread count: every texel and probe draws its random numbers from a generator seeded by the seed and its own index.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeSettings
{
    public:

    CBakeSettings( void );

    /** The lightmap density in texels per metre of surface */
    Float32 GetTexelsPerMetre( void ) const                                 { return m_texelsPerMetre; }
    void SetTexelsPerMetre( Float32 texelsPerMetre )                        { m_texelsPerMetre = texelsPerMetre; }

    /** The largest lightmap page, in texels per side */
    UInt32 GetMaxPageSize( void ) const                                     { return m_maxPageSize; }
    void SetMaxPageSize( UInt32 size )                                      { m_maxPageSize = size; }

    /** The texels between charts that the dilation fills so that filtering does not bleed */
    UInt32 GetPadding( void ) const                                         { return m_padding; }
    void SetPadding( UInt32 padding )                                       { m_padding = padding; }

    UInt32 GetSamplesPerTexel( void ) const                                 { return m_samplesPerTexel; }
    void SetSamplesPerTexel( UInt32 samples )                               { m_samplesPerTexel = samples; }

    UInt32 GetBounces( void ) const                                         { return m_bounces; }
    void SetBounces( UInt32 bounces )                                       { m_bounces = bounces; }

    UInt32 GetRussianRouletteFromBounce( void ) const                       { return m_russianRouletteFromBounce; }
    void SetRussianRouletteFromBounce( UInt32 bounce )                      { m_russianRouletteFromBounce = bounce; }

    /** True when a dominant direction map is baked next to the lightmap */
    bool IsDirectionalLightmapEnabled( void ) const                         { return m_isDirectionalLightmapEnabled; }
    void SetIsDirectionalLightmapEnabled( bool isEnabled )                  { m_isDirectionalLightmapEnabled = isEnabled; }

    bool IsDenoiseEnabled( void ) const                                     { return m_isDenoiseEnabled; }
    void SetIsDenoiseEnabled( bool isEnabled )                              { m_isDenoiseEnabled = isEnabled; }

    UInt32 GetDenoiseIterations( void ) const                               { return m_denoiseIterations; }
    void SetDenoiseIterations( UInt32 iterations )                          { m_denoiseIterations = iterations; }

    /** The distance between light probes of the grid in metres */
    Float32 GetProbeSpacing( void ) const                                   { return m_probeSpacing; }
    void SetProbeSpacing( Float32 spacing )                                 { m_probeSpacing = spacing; }

    /** The directions sampled per light probe */
    UInt32 GetProbeSamples( void ) const                                    { return m_probeSamples; }
    void SetProbeSamples( UInt32 samples )                                  { m_probeSamples = samples; }

    /** The size of the cube faces of a reflection probe, a power of two */
    UInt32 GetReflectionProbeSize( void ) const                             { return m_reflectionProbeSize; }
    void SetReflectionProbeSize( UInt32 size )                              { m_reflectionProbeSize = size; }

    /** The path samples per texel of a reflection probe face */
    UInt32 GetReflectionProbeSamples( void ) const                          { return m_reflectionProbeSamples; }
    void SetReflectionProbeSamples( UInt32 samples )                        { m_reflectionProbeSamples = samples; }

    UInt64 GetSeed( void ) const                                            { return m_seed; }
    void SetSeed( UInt64 seed )                                             { m_seed = seed; }

    /** The number of worker tasks; 0 uses one per logical CPU */
    UInt32 GetThreadCount( void ) const                                     { return m_threadCount; }
    void SetThreadCount( UInt32 threadCount )                               { m_threadCount = threadCount; }

    private:

    Float32 m_texelsPerMetre;
    UInt32 m_maxPageSize;
    UInt32 m_padding;
    UInt32 m_samplesPerTexel;
    UInt32 m_bounces;
    UInt32 m_russianRouletteFromBounce;
    bool m_isDirectionalLightmapEnabled;
    bool m_isDenoiseEnabled;
    UInt32 m_denoiseIterations;
    Float32 m_probeSpacing;
    UInt32 m_probeSamples;
    UInt32 m_reflectionProbeSize;
    UInt32 m_reflectionProbeSamples;
    UInt64 m_seed;
    UInt32 m_threadCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKESETTINGS_H ? */
