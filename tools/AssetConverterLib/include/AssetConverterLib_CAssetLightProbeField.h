/*
 *  a field of baked light probes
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

#ifndef ASSETCONVERTERLIB_CASSETLIGHTPROBEFIELD_H
#define ASSETCONVERTERLIB_CASSETLIGHTPROBEFIELD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A field of light probes: spherical harmonics irradiance at positions (Unity tetrahedralised probes, Unreal indirect
 *  lighting cache samples), on a grid (rebaked probes) or as bricks (the Unreal volumetric lightmap, kept as the VLM
 *  layers in a file). The spherical harmonics are irradiance ready: 27 values per probe, red 9, green 9, blue 9, in the
 *  axes that 'sourceAxes' names. A value type. Serialize() writes the facts and the sizes of the arrays; the arrays are
 *  kept as buffers by the carriage and Deserialize() leaves them empty.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetLightProbeField
{
    public:

    typedef GUCEF::vector< CAssetLightProbeField > TLightProbeFieldVector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    enum EKind
    {
        KIND_TETRAHEDRA = 0,
        KIND_BRICKS,
        KIND_SAMPLES,
        KIND_GRID
    };

    EKind kind;
    CORE::CString sourceAxes;               /**< "unreal", "unity" or "scene": the axes of the spherical harmonics coefficients */
    TFloatVector positions;                 /**< 3 per probe, scene units (tetrahedra, samples, grid) */
    TFloatVector sh;                        /**< 27 per probe */
    TInt32Vector tetrahedra;                /**< Unity: per cell 4 probe indices and 4 neighbour cells */
    TFloatVector tetraMatrices;             /**< Unity: 12 per cell, the 3x4 matrix that takes a position to barycentric coordinates */
    TFloatVector hullRays;                  /**< Unity: 3 per hull probe */
    TFloatVector sampleRadii;               /**< samples: one per sample */
    Float32 boundsMin[ 3 ];                 /**< bricks and grid, scene units; the bricks are axis aligned in the source frame */
    Float32 boundsMax[ 3 ];
    Int32 indirectionDims[ 3 ];             /**< bricks */
    Int32 brickSize;                        /**< bricks */
    Int32 brickDataDims[ 3 ];               /**< bricks */
    Int32 gridDims[ 3 ];                    /**< grid: the number of probes along each axis */
    CORE::CString bricksFile;               /**< bricks: the intermediate-relative path of the VLM layers as they were read */

    CAssetLightProbeField( void );

    static const char* GetKindName( EKind kind );

    /** The number of probes: the positions, or for bricks the cells of the indirection texture */
    UInt32 GetProbeCount( void ) const;

    /** Whether the arrays are consistent for the kind; 'problem' says what is not */
    bool IsValid( CORE::CString& problem ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false when the kind is not known. The arrays are left empty */
    bool Deserialize( const CORE::CDataNode& node );

    /** Scales the distances: positions, hull rays, radii, bounds and the translation free part of the tetrahedra matrices. The coefficients stay */
    void ScaleDistances( Float32 scale );

    /**
     *  Converts to another coordinate system: 'p' is the column major 3x3 that takes the source axes to the target axes
     *  (position' = scale * P * position). Positions, hull rays and the matrices of the tetrahedra follow; the bounds of a grid
     *  follow with its dimensions; the bounds of bricks are scaled only (they stay in the source frame). The coefficients
     *  stay in 'sourceAxes'.
     */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETLIGHTPROBEFIELD_H ? */
