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

#ifndef GUCEF_VECTORGFX_CFIELDFRACTAL_H
#define GUCEF_VECTORGFX_CFIELDFRACTAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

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

/** The settings of a fractal sum of noise (CFieldNoise) */
class GUCEF_VECTORGFX_PUBLIC_CPP CFieldFractal
{
    public:

    enum EBasis { BASIS_PERLIN = 0, BASIS_CELLS };
    typedef enum EBasis TBasis;

    enum EFractal { FRACTAL_FBM = 0, FRACTAL_RIDGED, FRACTAL_BILLOW, FRACTAL_HYBRID };
    typedef enum EFractal TFractal;

    CFieldFractal( void );

    /** The noise that is summed */
    void SetBasis( TBasis basis );

    TBasis GetBasis( void ) const;

    /** How the octaves are summed */
    void SetFractal( TFractal fractal );

    TFractal GetFractal( void ) const;

    void SetSeed( UInt32 seed );

    UInt32 GetSeed( void ) const;

    /** At most 16 */
    void SetOctaves( UInt32 octaves );

    UInt32 GetOctaves( void ) const;

    void SetFrequency( Float64 frequency );

    Float64 GetFrequency( void ) const;

    void SetLacunarity( Float64 lacunarity );

    Float64 GetLacunarity( void ) const;

    void SetGain( Float64 gain );

    Float64 GetGain( void ) const;

    /** The offset of the hybrid multifractal */
    void SetHybridOffset( Float64 hybridOffset );

    Float64 GetHybridOffset( void ) const;

    /** The exponent (H) of the hybrid multifractal */
    void SetHybridExponent( Float64 hybridExponent );

    Float64 GetHybridExponent( void ) const;

    private:

    TBasis m_basis;
    TFractal m_fractal;
    UInt32 m_seed;
    UInt32 m_octaves;
    Float64 m_frequency;
    Float64 m_lacunarity;
    Float64 m_gain;
    Float64 m_hybridOffset;
    Float64 m_hybridExponent;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDFRACTAL_H ? */
