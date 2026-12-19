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

#ifndef GUCEF_VECTORGFX_CSPHEREFRAME_H
#define GUCEF_VECTORGFX_CSPHEREFRAME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSPHEREINSTANCE_H
#include "gucefVECTORGFX_CSphereInstance.h"
#define GUCEF_VECTORGFX_CSPHEREINSTANCE_H
#endif /* GUCEF_VECTORGFX_CSPHEREINSTANCE_H ? */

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

class CSphereShader;

/**
 *  One frame of a sphere: the instance turned to a moment, at a radius, ready to be rendered in rows (from several threads at once).
 *  Made by CSphereShader::Prepare().
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereFrame
{
    public:

    CSphereFrame( void );

    /** The side of the picture in pixels */
    UInt32 GetSize( void ) const;

    UInt32 GetSupersampling( void ) const;

    /** Where the centre of the sphere is in the picture, in pixels from its left (and top) edge */
    Float64 GetCentre( void ) const;

    private:

    friend class CSphereShader;

    CSphereInstance m_instance;
    Float64 m_turn;
    bool m_lightsOn;
    UInt32 m_supersampling;
    Float64 m_r;                    /**< the radius in fine (supersampled) pixels */
    UInt32 m_fineSize;
    UInt32 m_size;
    Float64 m_half;
    Float64 m_maxFrequency;
    CMatrix3D m_view;               /**< sphere -> view at the turn */
    CVector3D m_lightOnSphere;
    CMatrix3D m_cloudFrame;
    CMatrix3D m_hueShift;

    // the records of the pixels are read in the inner loops of the shading: their accessors are inline

    /** A fine pixel on the disc, with what its place alone decides (the same in every frame of a radius) */
    class CPixel
    {
        public:

        CPixel( void ) : m_column( 0 ), m_normalZ( 0.0 ), m_lightFacing( 0.0f ), m_daylight( 0.0f ), m_terminatorGlow( 0.0f ), m_specular( 0.0f ), m_rim( 0.0f ), m_emissiveVisibility( 0.0f ), m_cloudLight( 0.0f ), m_cover( 0.0f ), m_limb( 0.0f ) {}

        /** The column of the pixel in the fine row */
        void SetColumn( UInt32 column ) { m_column = column; }
        UInt32 GetColumn( void ) const { return m_column; }

        /** The normal toward the viewer */
        void SetNormalZ( Float64 normalZ ) { m_normalZ = normalZ; }
        Float64 GetNormalZ( void ) const { return m_normalZ; }

        /** The normal along the direction of the light */
        void SetLightFacing( Float32 lightFacing ) { m_lightFacing = lightFacing; }
        Float32 GetLightFacing( void ) const { return m_lightFacing; }

        /** How much of the light reaches the pixel */
        void SetDaylight( Float32 daylight ) { m_daylight = daylight; }
        Float32 GetDaylight( void ) const { return m_daylight; }

        /** The glow of the terminator */
        void SetTerminatorGlow( Float32 terminatorGlow ) { m_terminatorGlow = terminatorGlow; }
        Float32 GetTerminatorGlow( void ) const { return m_terminatorGlow; }

        /** The highlight of the light on liquid */
        void SetSpecular( Float32 specular ) { m_specular = specular; }
        Float32 GetSpecular( void ) const { return m_specular; }

        /** The atmosphere at the rim */
        void SetRim( Float32 rim ) { m_rim = rim; }
        Float32 GetRim( void ) const { return m_rim; }

        /** How much of the light of its own shows */
        void SetEmissiveVisibility( Float32 emissiveVisibility ) { m_emissiveVisibility = emissiveVisibility; }
        Float32 GetEmissiveVisibility( void ) const { return m_emissiveVisibility; }

        /** The light on the clouds */
        void SetCloudLight( Float32 cloudLight ) { m_cloudLight = cloudLight; }
        Float32 GetCloudLight( void ) const { return m_cloudLight; }

        /** How much of the pixel the disc covers */
        void SetCover( Float32 cover ) { m_cover = cover; }
        Float32 GetCover( void ) const { return m_cover; }

        /** The darkening of the limb of a glowing sphere */
        void SetLimb( Float32 limb ) { m_limb = limb; }
        Float32 GetLimb( void ) const { return m_limb; }

        private:

        UInt32 m_column;
        Float64 m_normalZ;
        Float32 m_lightFacing;
        Float32 m_daylight;
        Float32 m_terminatorGlow;
        Float32 m_specular;
        Float32 m_rim;
        Float32 m_emissiveVisibility;
        Float32 m_cloudLight;
        Float32 m_cover;
        Float32 m_limb;
    };

    /** A fine pixel of the halo or the aura */
    class CGlow
    {
        public:

        CGlow( void ) : m_column( 0 ), m_directionX( 0.0 ), m_directionY( 0.0 ), m_distance( 0.0f ), m_alpha( 0.0f ), m_edge( 0.0f ) {}

        /** The column of the pixel in the fine row */
        void SetColumn( UInt32 column ) { m_column = column; }
        UInt32 GetColumn( void ) const { return m_column; }

        /** The direction from the centre, unit length */
        void SetDirectionX( Float64 directionX ) { m_directionX = directionX; }
        Float64 GetDirectionX( void ) const { return m_directionX; }

        void SetDirectionY( Float64 directionY ) { m_directionY = directionY; }
        Float64 GetDirectionY( void ) const { return m_directionY; }

        /** The distance out from the disc, 0 .. 1 over the aura */
        void SetDistance( Float32 distance ) { m_distance = distance; }
        Float32 GetDistance( void ) const { return m_distance; }

        /** The opacity of the glow */
        void SetAlpha( Float32 alpha ) { m_alpha = alpha; }
        Float32 GetAlpha( void ) const { return m_alpha; }

        /** How much of the pixel lies outside the disc */
        void SetEdge( Float32 edge ) { m_edge = edge; }
        Float32 GetEdge( void ) const { return m_edge; }

        private:

        UInt32 m_column;
        Float64 m_directionX;
        Float64 m_directionY;
        Float32 m_distance;
        Float32 m_alpha;
        Float32 m_edge;
    };

    /** What the place of a fine pixel decides of its look from a baked surface (CSphereSurface): the same every frame of a radius */
    class CFast
    {
        public:

        CFast( void ) : m_row( 0 ), m_shadowRow( 0 ), m_rowWeight( 0.0f ), m_shadowRowWeight( 0.0f ), m_column( 0.0f ), m_shadowColumn( 0.0f ), m_lightAlong( 0.0f ), m_lightAcross( 0.0f ) {}

        /** The row of the grid above the pixel */
        void SetRow( UInt32 row ) { m_row = row; }
        UInt32 GetRow( void ) const { return m_row; }

        /** The row of the grid above the point of the shadow of its clouds */
        void SetShadowRow( UInt32 shadowRow ) { m_shadowRow = shadowRow; }
        UInt32 GetShadowRow( void ) const { return m_shadowRow; }

        /** The weight of the next row */
        void SetRowWeight( Float32 rowWeight ) { m_rowWeight = rowWeight; }
        Float32 GetRowWeight( void ) const { return m_rowWeight; }

        void SetShadowRowWeight( Float32 shadowRowWeight ) { m_shadowRowWeight = shadowRowWeight; }
        Float32 GetShadowRowWeight( void ) const { return m_shadowRowWeight; }

        /** The column of the grid in texels at a turn of 0, not yet wrapped */
        void SetColumn( Float32 column ) { m_column = column; }
        Float32 GetColumn( void ) const { return m_column; }

        void SetShadowColumn( Float32 shadowColumn ) { m_shadowColumn = shadowColumn; }
        Float32 GetShadowColumn( void ) const { return m_shadowColumn; }

        /** The light along the first direction of the relief at the pixel */
        void SetLightAlong( Float32 lightAlong ) { m_lightAlong = lightAlong; }
        Float32 GetLightAlong( void ) const { return m_lightAlong; }

        /** The light along the second direction of the relief at the pixel */
        void SetLightAcross( Float32 lightAcross ) { m_lightAcross = lightAcross; }
        Float32 GetLightAcross( void ) const { return m_lightAcross; }

        private:

        UInt32 m_row;
        UInt32 m_shadowRow;
        Float32 m_rowWeight;
        Float32 m_shadowRowWeight;
        Float32 m_column;
        Float32 m_shadowColumn;
        Float32 m_lightAlong;
        Float32 m_lightAcross;
    };

    GUCEF::vector< UInt32 > m_pixelStart;   /**< per fine row: its first pixel in m_pixels, and the end */
    GUCEF::vector< CPixel > m_pixels;
    GUCEF::vector< UInt32 > m_glowStart;
    GUCEF::vector< CGlow > m_glow;
    const void* m_geometryOf;               /**< the shader, its setup, the radius and size the pixels are of */
    UInt32 m_geometryGeneration;
    UInt32 m_geometryBuilds;                /**< counts the makings of the pixels */
    GUCEF::vector< CFast > m_fast;          /**< per pixel of m_pixels, for the surface of that height */
    UInt32 m_fastBuilds;
    UInt32 m_fastHeight;
    Float64 m_surfaceTurns;                 /**< the longitude the grid is read at, in turns, from that at a turn of 0 */
    Float64 m_cloudTurns;                   /**< the same for the clouds */
    Float64 m_geometryR;
    UInt32 m_geometryFine;
    UInt32 m_geometrySupersampling;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHEREFRAME_H ? */
