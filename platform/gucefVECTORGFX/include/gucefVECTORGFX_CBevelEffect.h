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

#ifndef GUCEF_VECTORGFX_CBEVELEFFECT_H
#define GUCEF_VECTORGFX_CBEVELEFFECT_H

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

/**
 *  A bevel of a shape: a lit edge laid over the shape along its inside. The edge that faces the light gets the highlight colour and the edge that faces
 *  away gets the shade colour, both fading to nothing towards the inside over the depth in pixels.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBevelEffect
{
    public:

    CBevelEffect( void );

    /** How far the lit edge reaches into the shape, in pixels */
    void SetDepth( Float64 depth );

    Float64 GetDepth( void ) const;

    /** Extra softness of the transition, in pixels */
    void SetSoften( Float64 soften );

    Float64 GetSoften( void ) const;

    /** The direction towards the light in the space of the target (y points down), a unit vector: x */
    void SetLightX( Float64 lightX );

    Float64 GetLightX( void ) const;

    /** The direction towards the light: y */
    void SetLightY( Float64 lightY );

    Float64 GetLightY( void ) const;

    /** The colour of the edge that faces the light; its alpha is the strength where the edge faces the light fully */
    void SetHighlight( const SRgba8& highlight );

    const SRgba8& GetHighlight( void ) const;

    /** The colour of the edge that faces away */
    void SetShade( const SRgba8& shade );

    const SRgba8& GetShade( void ) const;

    /** Multiplies both, 0 .. 1 */
    void SetStrength( Float32 strength );

    Float32 GetStrength( void ) const;

    private:

    Float64 m_depth;
    Float64 m_soften;
    Float64 m_lightX;
    Float64 m_lightY;
    SRgba8 m_highlight;
    SRgba8 m_shade;
    Float32 m_strength;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBEVELEFFECT_H ? */
