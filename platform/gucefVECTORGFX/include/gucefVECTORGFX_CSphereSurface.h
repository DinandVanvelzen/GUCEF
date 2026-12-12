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

#ifndef GUCEF_VECTORGFX_CSPHERESURFACE_H
#define GUCEF_VECTORGFX_CSPHERESURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CFIELDGRAPH_H
#include "gucefVECTORGFX_CFieldGraph.h"
#define GUCEF_VECTORGFX_CFIELDGRAPH_H
#endif /* GUCEF_VECTORGFX_CFIELDGRAPH_H ? */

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
 *  The surface of one sphere, baked once for the fast way of drawing it on a CPU (CSphereShader::BakeSurfaceRows()): a latitude and
 *  longitude grid ( 2 x H texels wide, H high, north up, in the frame of the sphere ) of what a point of the sphere decides on its own
 *  and does not change as the sphere turns: its colour, the slope of its relief, how much of it is open liquid or has a light of its
 *  own, and the clouds above it. A frame of the sphere then looks the texels up with the longitude moved by the turn and adds the
 *  light, which costs a few reads per pixel instead of the sampling of all the channels of the sphere. The look is near that of
 *  CSphereShader::Render(), not the same: the relief and the detail are those of the grid.
 *
 *  Different rows of the grid can be baked from different threads at once.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereSurface
{
    public:

    /** The smallest and the largest height of a grid */
    static const UInt32 MinHeight = 32;
    static const UInt32 MaxHeight = 512;

    CSphereSurface( void );

    /** Takes away the grid and gives the memory back */
    void Clear( void );

    /** Makes room for a grid of that height (width twice that) with the clouds when 'clouds'; all texels 0 */
    bool Setup( UInt32 height, bool clouds );

    /** 0 while there is no grid */
    UInt32 GetHeight( void ) const;

    UInt32 GetWidth( void ) const;

    bool HasClouds( void ) const;

    UInt64 GetByteSize( void ) const;

    private:

    friend class CSphereShader;

    /**
     *  What of a point is kept: colour (0 .. ColourRange in 16 bits), the slope of the relief along and across the surface (times the strength
     *  of the bump), liquid and light of its own (0 .. 255). 12 bytes, read per pixel in the inner loops of the shading: the accessors are inline
     */
    class CTexel
    {
        public:

        CTexel( void ) : m_red( 0 ), m_green( 0 ), m_blue( 0 ), m_liquid( 0 ), m_emissive( 0 ), m_slopeAlong( 0 ), m_slopeAcross( 0 ) {}

        void SetRed( UInt16 red ) { m_red = red; }
        UInt16 GetRed( void ) const { return m_red; }

        void SetGreen( UInt16 green ) { m_green = green; }
        UInt16 GetGreen( void ) const { return m_green; }

        /** The colour, 0 .. ColourRange */
        void SetBlue( UInt16 blue ) { m_blue = blue; }
        UInt16 GetBlue( void ) const { return m_blue; }

        /** How much of the point is open liquid, where a light gives a glint */
        void SetLiquid( UInt8 liquid ) { m_liquid = liquid; }
        UInt8 GetLiquid( void ) const { return m_liquid; }

        /** The light of its own, after the rules for the solid surface */
        void SetEmissive( UInt8 emissive ) { m_emissive = emissive; }
        UInt8 GetEmissive( void ) const { return m_emissive; }

        /** The slope of the relief along the surface, SlopeScale per unit */
        void SetSlopeAlong( Int16 slopeAlong ) { m_slopeAlong = slopeAlong; }
        Int16 GetSlopeAlong( void ) const { return m_slopeAlong; }

        /** The slope of the relief across the surface */
        void SetSlopeAcross( Int16 slopeAcross ) { m_slopeAcross = slopeAcross; }
        Int16 GetSlopeAcross( void ) const { return m_slopeAcross; }

        private:

        UInt16 m_red;
        UInt16 m_green;
        UInt16 m_blue;
        UInt8 m_liquid;
        UInt8 m_emissive;
        Int16 m_slopeAlong;
        Int16 m_slopeAcross;
    };

    /** The values 65535 of the colour and 1 of the slope stand for */
    static const Float32 ColourRange;
    static const Float32 SlopeScale;

    UInt32 m_height;
    UInt32 m_width;
    bool m_clouds;
    GUCEF::vector< CTexel > m_texels;
    GUCEF::vector< UInt8 > m_cloud;         /**< the clouds ( 0 .. 255 ) where the sphere has them, in the frame of the clouds */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHERESURFACE_H ? */
