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


#ifndef GUCEF_LIGHTBAKE_CBAKESKY_H
#define GUCEF_LIGHTBAKE_CBAKESKY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#include "gucefMATH_CSphericalHarmonicsL2.h"
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H
#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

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
 *  The radiance that a ray sees when it leaves the scene without hitting anything: a constant colour, spherical
 *  harmonics (the frame of the scene) or a cube map. The result of Evaluate is multiplied by the intensity.
 *
 *  The cube map has 6 faces of size * size texels with 4 floats per texel in the layout of IMAGE::CCubemapPrefilter:
 *  faces +X, -X, +Y, -Y, +Z, -Z, rows top to bottom, for u and v in -1 ... 1 (u right, v down) the face directions
 *  are +X ( 1, -v, -u ), -X ( -1, -v, u ), +Y ( u, 1, v ), -Y ( u, -1, -v ), +Z ( u, -v, 1 ) and -Z ( -u, -v, -1 ).
 *  Lookups use the nearest texel.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeSky
{
    public:

    CBakeSky( void );

    TSkyKind GetKind( void ) const                                          { return m_kind; }

    /** A constant radiance */
    void SetConstant( const TVector3& radiance );

    /** The radiance as spherical harmonics */
    void SetSphericalHarmonics( const MATH::CSphericalHarmonicsL2& harmonics );

    /** A cube map from 6 * size * size * 4 floats, face after face */
    bool SetCube( UInt32 size, const Float32* faces );

    Float32 GetIntensity( void ) const                                      { return m_intensity; }
    void SetIntensity( Float32 intensity )                                  { m_intensity = intensity; }

    const TVector3& GetConstant( void ) const                               { return m_constant; }

    /** The radiance arriving from the unit direction 'direction' */
    TVector3 Evaluate( const TVector3& direction ) const;

    private:

    TSkyKind m_kind;
    TVector3 m_constant;
    Float32 m_intensity;
    MATH::CSphericalHarmonicsL2 m_harmonics;
    UInt32 m_cubeSize;
    GUCEF::vector< Float32 > m_cube;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKESKY_H ? */
