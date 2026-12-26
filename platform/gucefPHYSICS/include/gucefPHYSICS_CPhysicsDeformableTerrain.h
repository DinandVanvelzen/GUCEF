/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CPHYSICSDEFORMABLETERRAIN_H
#define GUCEF_PHYSICS_CPHYSICSDEFORMABLETERRAIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD parameter block for Bekker-Wong pressure-sinkage soil model
struct STerrainBekkerWongParams
{
    Float64 kc;
    Float64 kphi;
    Float64 n;
    Float64 elastoplasticRecovery;
    Float64 bermRatio;
    Float64 maxSinkage;

    STerrainBekkerWongParams( void )
        : kc( 13700.0 )
        , kphi( 814000.0 )
        , n( 1.0 )
        , elastoplasticRecovery( 0.15 )
        , bermRatio( 1.0 )
        , maxSinkage( 0.5 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD tile coordinate identifying a modified terrain chunk
struct STerrainDirtyTile
{
    UInt32 tileX;
    UInt32 tileZ;

    STerrainDirtyTile( void )
        : tileX( 0U )
        , tileZ( 0U )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD configuration block for initializing a deformable heightfield terrain
struct SDeformableTerrainConfig
{
    UInt32 nx;
    UInt32 nz;
    Float64 cellSize;
    UInt32 tileSizeCells;
    Float64 initialHeight;
    STerrainBekkerWongParams soil;

    SDeformableTerrainConfig( void )
        : nx( 64U )
        , nz( 64U )
        , cellSize( 0.5 )
        , tileSizeCells( 8U )
        , initialHeight( 0.0 )
        , soil()
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD result summary returned after stamping a wheel rut imprint
struct SWheelImprintResult
{
    Float64 sinkage;
    Float64 rutDepth;
    Float64 displacedVolume;
    Float64 bermVolumeAdded;

    SWheelImprintResult( void )
        : sinkage( 0.0 )
        , rutDepth( 0.0 )
        , displacedVolume( 0.0 )
        , bermVolumeAdded( 0.0 )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Heightfield terrain with Bekker-Wong pressure-sinkage deformation,
 *  elastoplastic recovery, volume-conserving lateral berms/crater rims,
 *  and dirty-tile tracking for incremental normal and mesh updates.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsDeformableTerrain
{
    public:

    CPhysicsDeformableTerrain( void );
    ~CPhysicsDeformableTerrain();

    bool Initialize( const SDeformableTerrainConfig& config );
    void Reset( Float64 height = 0.0 );

    UInt32 GetNx( void ) const;
    UInt32 GetNz( void ) const;
    Float64 GetCellSize( void ) const;
    const STerrainBekkerWongParams& GetSoilParams( void ) const;

    static Float64 ComputeBekkerWongSinkage( Float64 contactPressure,
                                             Float64 tireWidthB,
                                             const STerrainBekkerWongParams& params );

    SWheelImprintResult ImprintWheelRut( Float64 worldX,
                                         Float64 worldZ,
                                         Float64 wheelRadius,
                                         Float64 tireWidthB,
                                         Float64 normalLoadN,
                                         Float64 headingRad = 0.0 );

    Float64 StampCrater( Float64 worldX,
                         Float64 worldZ,
                         Float64 radius,
                         Float64 depth,
                         Float64 rimRatio = 0.6 );

    void RecomputeDirtyNormals( void );
    void GetDirtyTiles( GUCEF::vector< STerrainDirtyTile >& outTiles ) const;
    UInt32 GetDirtyTileCount( void ) const;
    bool IsTileDirty( UInt32 tileX, UInt32 tileZ ) const;
    void ClearDirtyTiles( void );

    Float64 GetHeightAtCell( UInt32 x, UInt32 z ) const;
    Float64 SampleHeight( Float64 worldX, Float64 worldZ ) const;
    void SampleNormal( Float64 worldX,
                       Float64 worldZ,
                       Float64& outNx,
                       Float64& outNy,
                       Float64& outNz ) const;

    Float64 ComputeNetVolumeDelta( void ) const;

    private:

    void MarkCellTileDirty( UInt32 cellX, UInt32 cellZ );
    void ComputeNormalForCell( UInt32 cellX, UInt32 cellZ );

    UInt32 m_nx;
    UInt32 m_nz;
    Float64 m_cellSize;
    UInt32 m_tileSizeCells;
    UInt32 m_tilesX;
    UInt32 m_tilesZ;
    Float64 m_initialHeight;
    STerrainBekkerWongParams m_soil;

    GUCEF::vector< Float64 > m_heights;
    GUCEF::vector< Float64 > m_normalsX;
    GUCEF::vector< Float64 > m_normalsY;
    GUCEF::vector< Float64 > m_normalsZ;
    GUCEF::vector< UInt8 > m_dirtyTiles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSDEFORMABLETERRAIN_H ? */
