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


#ifndef GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H
#define GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H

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

class CProbeBaker;

/**
 *  A regular grid of light probes: cell ( x, y, z ) sits at origin + ( x, y, z ) * spacing and has index
 *  ( z * countY + y ) * countX + x. A cell holds the spherical harmonics of the radiance arriving at its position,
 *  or is invalid when the position lies inside geometry.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakedProbeField
{
    public:

    CBakedProbeField( void );

    const TVector3& GetOrigin( void ) const                                 { return m_origin; }
    Float32 GetSpacing( void ) const                                        { return m_spacing; }
    UInt32 GetCountX( void ) const                                          { return m_countX; }
    UInt32 GetCountY( void ) const                                          { return m_countY; }
    UInt32 GetCountZ( void ) const                                          { return m_countZ; }

    UInt32 GetCellCount( void ) const                                       { return (UInt32) m_harmonics.size(); }
    UInt32 GetValidCellCount( void ) const;

    bool IsCellValid( UInt32 cell ) const                                   { return 0 != m_isValid[ cell ]; }
    const MATH::CSphericalHarmonicsL2& GetHarmonics( UInt32 cell ) const    { return m_harmonics[ cell ]; }
    TVector3 GetCellPosition( UInt32 cell ) const;

    /** Sets the layout and clears all cells to invalid */
    void Initialize( const TVector3& origin, Float32 spacing, UInt32 countX, UInt32 countY, UInt32 countZ );

    void SetCell( UInt32 cell, bool isValid, const MATH::CSphericalHarmonicsL2& harmonics );

    private:

    TVector3 m_origin;
    Float32 m_spacing;
    UInt32 m_countX;
    UInt32 m_countY;
    UInt32 m_countZ;
    GUCEF::vector< UInt8 > m_isValid;
    GUCEF::vector< MATH::CSphericalHarmonicsL2 > m_harmonics;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEDPROBEFIELD_H ? */
