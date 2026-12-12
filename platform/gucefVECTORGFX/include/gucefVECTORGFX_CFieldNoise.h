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

#ifndef GUCEF_VECTORGFX_CFIELDNOISE_H
#define GUCEF_VECTORGFX_CFIELDNOISE_H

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

#ifndef GUCEF_VECTORGFX_CFIELDFRACTAL_H
#include "gucefVECTORGFX_CFieldFractal.h"
#define GUCEF_VECTORGFX_CFIELDFRACTAL_H
#endif /* GUCEF_VECTORGFX_CFIELDFRACTAL_H ? */

#ifndef GUCEF_MATH_CPERLINNOISE_H
#include "gucefMATH_CPerlinNoise.h"
#define GUCEF_MATH_CPERLINNOISE_H
#endif /* GUCEF_MATH_CPERLINNOISE_H ? */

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
 *  The noise functions of the field graph, for code that samples the same fields as a recipe without a graph (the aura of a glowing sphere).
 *  All are deterministic as described at CFieldGraph.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CFieldNoise
{
    public:

    /** The octave noises for the settings: made once, sampled from any thread */
    explicit CFieldNoise( const CFieldFractal& settings );
    CFieldNoise( void );

    void Setup( const CFieldFractal& settings );

    const CFieldFractal& GetSettings( void ) const;

    /**
     *  The fractal sum at 'count' points (x, y, z after each other), normalised so that about 98 of every 100 values are within -1..1
     *  for every kind; octaves above 'maxFrequency' (0: no limit) fade out
     */
    void Sample( const Float64* points, UInt32 count, Float64 maxFrequency, Float64* values ) const;

    /** Gradient noise of one octave: CPerlinNoise( seed ).Noise3D */
    static Float64 Perlin( UInt32 seed, Float64 x, Float64 y, Float64 z );

    /** A hash of a lattice cell to 0..1 */
    static Float64 CellHash( Int32 x, Int32 y, Int32 z, UInt32 seed, UInt32 salt );

    /** Distances to the nearest and second nearest feature point of jittered cells (cell size 1) and the hash of the nearest cell */
    static void Cells( Float64 x, Float64 y, Float64 z, UInt32 seed, Float64 jitter, Float64& f1, Float64& f2, Float64& id );

    /** The fixed rotation of an octave */
    static const CMatrix3D& OctaveRotation( UInt32 octave );

    private:

    GUCEF::vector< MATH::CPerlinNoise > m_noises;     /**< the noise of each octave */
    CFieldFractal m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDNOISE_H ? */
