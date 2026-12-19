/*
 *  pluginglueOGRE: Samples a light probe field of the baked lighting at a position on the CPU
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROBESAMPLER_H
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROBESAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#include "gucefMATH_CSphericalHarmonicsL2.h"
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H
#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGDATA_H
#include "pluginglueOGRE_CBakedLightingData.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGDATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Samples one light probe field (CBakedLightingData::CProbeField) at positions of the scene and gives the radiance
 *  harmonics in the scene frame (CSphericalHarmonicsL2: EvaluateIrradiance of the result is the diffuse light of a
 *  surface normal). SetField() turns the coefficients of every probe into that form once.
 *
 *  - Tetrahedra: the cell that holds the position, found by a walk over the neighbours from the cell of the previous
 *    sample (the hint), or by a search of all cells when the walk does not end. Inner cells: the barycentric weights of
 *    the 4 probes. Outer cells (3 hull probes, the 4th index -1): the triangle that the hull rays push through the
 *    position, P_i + t R_i with t >= 0, and its barycentric weights. A position no cell holds takes the nearest probe.
 *  - Samples: the inverse distance weights of the samples whose radius holds the position; none: the nearest sample.
 *  - Grid: trilinear between the probes at the corners of the cell (probe i at boundsMin + i ( boundsMax - boundsMin ) /
 *    ( dims - 1 )), the position clamped to the bounds.
 *  - Bricks (volumetric lightmap): the position in the source frame, the indirection cell, the brick texel of it, then
 *    trilinear filtering of the ambient and coefficient texels as a texture unit filters them, then the coefficient
 *    i = ( t * 2 - 1 ) * ambient * denormalisation of each band, as the source shades them.
 *
 *  Not thread safe; the sampling functions are const and allocate nothing.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLightProbeSampler
{
    public:

    CLightProbeSampler( void );

    /**
     *  Takes a copy of 'field' and prepares it for sampling. False with a text in 'problem' for an invalid field or a
     *  tetrahedron without volume.
     */
    bool SetField( const CBakedLightingData::CProbeField& field, CORE::CString& problem );

    /** Whether a field is set */
    bool IsReady( void ) const;

    /** The kind of the field that is set */
    CBakedLightingData::EBlockKind GetKind( void ) const;

    /**
     *  The radiance harmonics at 'position' (scene frame) in the scene frame. 'cellHint' is the cell to start the walk of
     *  tetrahedra from and becomes the cell that held the position (-1: start anywhere). False when no field is set.
     */
    bool Sample( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance, Int32& cellHint ) const;

    /** As above without a hint */
    bool Sample( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance ) const;

    /**
     *  Tetrahedra and samples: the probes and their weights at 'position', the number of them (up to 4 for tetrahedra; for
     *  samples the 4 heaviest, the weights of the others are 0 here but count in Sample()). 0 when no field is set.
     */
    UInt32 GetWeights( const Float32 position[ 3 ], Int32& cellHint, Int32 probes[ 4 ], Float32 weights[ 4 ] ) const;

    /** The radiance harmonics of probe 'index' in the scene frame, as SetField() prepared them */
    bool GetProbe( UInt32 index, MATH::CSphericalHarmonicsL2& radiance ) const;

    /**
     *  Turns 27 coefficients of an encoding in the frame 'basis' maps to the scene (row major, source to scene) into
     *  radiance harmonics in the scene frame
     */
    static void ToSceneRadiance( CBakedLightingData::EShEncoding encoding, const Float32 coefficients[ 27 ], const Float32 basis[ 9 ],
                                 MATH::CSphericalHarmonicsL2& radiance );

    private:

    typedef GUCEF::vector< MATH::CSphericalHarmonicsL2 > TShVector;
    typedef GUCEF::vector< Float64 > TFloat64Vector;

    bool FindTetrahedronWeights( const Float64 p[ 3 ], Int32& cell, Int32 probes[ 4 ], Float64 weights[ 4 ] ) const;
    bool GetCellWeights( Int32 cell, const Float64 p[ 3 ], Float64 weights[ 4 ], Int32& worstVertex ) const;
    bool GetOuterCellWeights( Int32 cell, const Float64 p[ 3 ], Float64 weights[ 3 ] ) const;
    UInt32 GetNearestProbe( const Float64 p[ 3 ] ) const;
    void SampleGrid( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance ) const;
    void SampleSamples( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance ) const;
    void SampleBricks( const Float32 position[ 3 ], MATH::CSphericalHarmonicsL2& radiance ) const;
    void FetchBrickTexel( Int32 x, Int32 y, Int32 z, Float32 values[ 27 ] ) const;

    CBakedLightingData::CProbeField m_field;
    TShVector m_probes;                     /**< scene frame radiance per probe (tetrahedra, samples, grid) */
    TFloat64Vector m_cellInverses;          /**< 9 per cell: the inverse of the edge matrix of an inner cell */
    bool m_isReady;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROBESAMPLER_H ? */
