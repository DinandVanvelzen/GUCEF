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


#ifndef GUCEF_LIGHTBAKE_CBAKEMATERIAL_H
#define GUCEF_LIGHTBAKE_CBAKEMATERIAL_H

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
 *  The surface properties the baker needs of one material: a diffuse (Lambert) albedo, an emission and an opacity.
 *
 *  - Albedo: the factor times the optional texture (linear RGB, 4 floats per texel red, green, blue, alpha, rows
 *    in the order of the surface UV coordinates, bilinear filtering, repeat addressing).
 *  - Opacity: the alpha of the texture. A material that IsAlphaMasked lets rays pass where the opacity is below the
 *    alpha cutoff (foliage, fences); all other materials are opaque.
 *  - Emission: radiance in W / ( sr m^2 ) per colour channel, constant over the surface. A one sided emission leaves
 *    the front of a triangle (the side its counter clockwise winding faces), a two sided one both sides.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeMaterial
{
    public:

    CBakeMaterial( void );

    const TVector3& GetAlbedoFactor( void ) const                           { return m_albedoFactor; }
    void SetAlbedoFactor( const TVector3& albedo )                          { m_albedoFactor = albedo; }

    const TVector3& GetEmission( void ) const                               { return m_emission; }
    void SetEmission( const TVector3& radiance )                            { m_emission = radiance; }
    bool IsEmissive( void ) const                                           { return m_emission.x > 0 || m_emission.y > 0 || m_emission.z > 0; }

    bool IsEmissionTwoSided( void ) const                                   { return m_isEmissionTwoSided; }
    void SetIsEmissionTwoSided( bool isTwoSided )                           { m_isEmissionTwoSided = isTwoSided; }

    bool IsAlphaMasked( void ) const                                        { return m_isAlphaMasked; }
    void SetIsAlphaMasked( bool isMasked )                                  { m_isAlphaMasked = isMasked; }

    Float32 GetAlphaCutoff( void ) const                                    { return m_alphaCutoff; }
    void SetAlphaCutoff( Float32 cutoff )                                   { m_alphaCutoff = cutoff; }

    /** Sets the albedo texture from width * height * 4 floats; width or height 0 removes the texture */
    void SetAlbedoTexture( UInt32 width, UInt32 height, const Float32* rgba );

    bool HasAlbedoTexture( void ) const                                     { return m_textureWidth > 0 && m_textureHeight > 0; }
    UInt32 GetAlbedoTextureWidth( void ) const                              { return m_textureWidth; }
    UInt32 GetAlbedoTextureHeight( void ) const                             { return m_textureHeight; }

    /** The albedo at the surface coordinate ( u, v ): the factor times the texture */
    TVector3 EvaluateAlbedo( Float32 u, Float32 v ) const;

    /** The opacity at ( u, v ): the texture alpha, 1 without a texture */
    Float32 EvaluateOpacity( Float32 u, Float32 v ) const;

    /** False when the surface at ( u, v ) lets a ray pass: the material is alpha masked and the opacity is below the cutoff */
    bool IsOpaqueAt( Float32 u, Float32 v ) const;

    private:

    void SampleTexture( Float32 u, Float32 v, Float32 ( &rgba )[ 4 ] ) const;

    TVector3 m_albedoFactor;
    TVector3 m_emission;
    Float32 m_alphaCutoff;
    UInt32 m_textureWidth;
    UInt32 m_textureHeight;
    GUCEF::vector< Float32 > m_texture;
    bool m_isEmissionTwoSided;
    bool m_isAlphaMasked;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEMATERIAL_H ? */
