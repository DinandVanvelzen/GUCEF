/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The look of the meshes of CSteppedSurfaceMesher. The setters clamp to the ranges given, which are chosen such that no
 *  combination of settings moves the drawn surface further from the cells than the limits documented at the mesher.
 *
 *  Heights and wavelengths are in units of the surface, thought of as metres with cells of 2 m; values in half cells
 *  scale with the cell size. Meshes that have to fit together need equal settings.
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceSettings
{
    public:

    enum { StrataCount = 16 };              /**< entries of the strata profile */
    enum { MaxOcclusionRadius = 12 };       /**< in cells */

    CSteppedSurfaceSettings( void );

    /** Seed of all noise */
    void SetSeed( UInt32 seed );
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetSeed( void ) const { return m_seed; }

    /**
     *  How far the large-scale occlusion looks, in cells, 0 for none, at most MaxOcclusionRadius. It needs the far heights
     *  of the view; without them it is limited to the border of the chunk.
     */
    void SetOcclusionRadius( UInt32 cells );
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetOcclusionRadius( void ) const { return m_occlusionRadius; }

    /** One entry of the profile that runs along all walls at constant height: -1 (recedes) to 1 (stands out) */
    void SetStrata( UInt32 index, Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetStrata( UInt32 index ) const { return m_strata[ index % StrataCount ]; }

    /** How far the smooth ground may leave the bilinear height of the cells. 0.0 to 0.15 */
    void SetSmoothingLimit( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetSmoothingLimit( void ) const { return m_smoothingLimit; }

    /** Amplitude of the relief added to the ground. The height error of a vertex is at most the sum of this and the smoothing limit. 0.0 to 0.1 */
    void SetReliefHeight( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetReliefHeight( void ) const { return m_reliefHeight; }

    /** Distance over which the relief changes. 1.0 to 1000.0 */
    void SetReliefWavelength( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetReliefWavelength( void ) const { return m_reliefWavelength; }

    /** Factor on the relief of the ground below a liquid. 0.0 to 1.0 */
    void SetLiquidReliefFactor( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetLiquidReliefFactor( void ) const { return m_liquidReliefFactor; }

    /** Sideways noise on the drawn edges, in half cells. 0.0 to 0.35 */
    void SetEdgeNoise( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetEdgeNoise( void ) const { return m_edgeNoise; }

    /** Distance over which the edge noise changes. 2.0 to 1000.0 */
    void SetEdgeNoiseWavelength( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetEdgeNoiseWavelength( void ) const { return m_edgeNoiseWavelength; }

    /** How much the ground drops at an upper edge, which rounds it. 0.0 to 0.2 */
    void SetLipDrop( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetLipDrop( void ) const { return m_lipDrop; }

    /** How much dry ground rises at the foot of a wall. 0.0 to 0.1 */
    void SetScreeHeight( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetScreeHeight( void ) const { return m_screeHeight; }

    /** How far a wall may recede below its upper edge, in half cells. 0.0 to 0.5 */
    void SetWallInward( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetWallInward( void ) const { return m_wallInward; }

    /** How far a wall may lean out above the clear height, in half cells. 0.0 to 0.5 */
    void SetWallOutward( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetWallOutward( void ) const { return m_wallOutward; }

    /** Height above the lower ground below which a wall does not lean out. 3.0 to 1000.0 */
    void SetWallClearHeight( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetWallClearHeight( void ) const { return m_wallClearHeight; }

    /** Distance over which the wall noise changes. 0.5 to 1000.0 */
    void SetWallNoiseWavelength( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetWallNoiseWavelength( void ) const { return m_wallNoiseWavelength; }

    /** Height after which the strata profile repeats. 0.5 to 1000.0 */
    void SetStrataPeriod( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetStrataPeriod( void ) const { return m_strataPeriod; }

    /** Height of a row of wall vertices at level 0; it doubles with each level. 0.1 to 1000.0 */
    void SetWallRowHeight( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetWallRowHeight( void ) const { return m_wallRowHeight; }

    /** How far a wall continues below the lower ground. 0.0 to 10.0 */
    void SetFootDepth( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetFootDepth( void ) const { return m_footDepth; }

    /** Height of the skirt along the border of a chunk. 0.0 to 10.0 */
    void SetSkirtDepth( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetSkirtDepth( void ) const { return m_skirtDepth; }

    /** How far a wall beside a cell without ground goes down. 1.0 to 1000.0 */
    void SetVoidDepth( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetVoidDepth( void ) const { return m_voidDepth; }

    /** Liquid heights of neighbours that differ by more than this are joined by a vertical fall. 0.0 to 1000.0 */
    void SetLiquidStep( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetLiquidStep( void ) const { return m_liquidStep; }

    /** Thickness of a deck. 0.01 to 10.0 */
    void SetDeckThickness( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetDeckThickness( void ) const { return m_deckThickness; }

    /** Width of the beams along the open sides of a deck, in half cells. 0.0 to 0.5 */
    void SetDeckBeamWidth( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetDeckBeamWidth( void ) const { return m_deckBeamWidth; }

    /** Height of the beams above a deck. 0.0 to 0.25 */
    void SetDeckBeamHeight( Float32 value );
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetDeckBeamHeight( void ) const { return m_deckBeamHeight; }

    private:

    UInt32 m_seed;
    UInt32 m_occlusionRadius;
    Float32 m_smoothingLimit;
    Float32 m_reliefHeight;
    Float32 m_reliefWavelength;
    Float32 m_liquidReliefFactor;
    Float32 m_edgeNoise;
    Float32 m_edgeNoiseWavelength;
    Float32 m_lipDrop;
    Float32 m_screeHeight;
    Float32 m_wallInward;
    Float32 m_wallOutward;
    Float32 m_wallClearHeight;
    Float32 m_wallNoiseWavelength;
    Float32 m_strataPeriod;
    Float32 m_wallRowHeight;
    Float32 m_footDepth;
    Float32 m_skirtDepth;
    Float32 m_voidDepth;
    Float32 m_liquidStep;
    Float32 m_deckThickness;
    Float32 m_deckBeamWidth;
    Float32 m_deckBeamHeight;
    Float32 m_strata[ StrataCount ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H ? */
