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


#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPPAGE_H
#define GUCEF_LIGHTBAKE_CLIGHTMAPPAGE_H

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
 *  One lightmap page: width * height texels, row 0 on top. Per texel
 *  - coverage: 0 not covered by a triangle, 1 reached by a triangle but the texel centre is outside it
 *    (conservative), 2 texel centre inside a triangle; dilation sets 3 for texels it filled;
 *  - position and the shading and geometric normal of the surface the texel stands for (world space);
 *  - radiance: the diffuse light E / pi that a white Lambert surface at the texel reflects, linear RGB;
 *  - optional dominant direction: the unit direction towards the brightest incoming light in x, y, z as
 *    stored ( * 0.5 + 0.5 ), and in w the rebalancing factor of the Unity directional lightmap decoding
 *    ( dot( normal, direction ) + 0.5 );
 *  - optional shadow mask: up to 4 light visibilities in 0 ... 1.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CLightmapPage
{
    public:

    enum { MaxShadowMaskChannels = 4 };

    CLightmapPage( void );

    /** Sizes the page and clears every plane; the direction and shadow mask planes exist when asked for */
    void Initialize( UInt32 width, UInt32 height, bool hasDirection, bool hasShadowMask );

    UInt32 GetWidth( void ) const                                           { return m_width; }
    UInt32 GetHeight( void ) const                                          { return m_height; }
    UInt32 GetTexelCount( void ) const                                      { return m_width * m_height; }
    bool HasDirection( void ) const                                         { return !m_direction.empty(); }
    bool HasShadowMask( void ) const                                        { return !m_shadowMask.empty(); }

    UInt8 GetCoverage( UInt32 texel ) const                                 { return m_coverage[ texel ]; }
    void SetCoverage( UInt32 texel, UInt8 coverage )                        { m_coverage[ texel ] = coverage; }
    bool IsCovered( UInt32 texel ) const                                    { return 0 != m_coverage[ texel ]; }

    TVector3 GetPosition( UInt32 texel ) const                              { return Get3( m_position, texel ); }
    void SetPosition( UInt32 texel, const TVector3& value )                 { Set3( m_position, texel, value ); }
    TVector3 GetNormal( UInt32 texel ) const                                { return Get3( m_normal, texel ); }
    void SetNormal( UInt32 texel, const TVector3& value )                   { Set3( m_normal, texel, value ); }
    TVector3 GetGeometricNormal( UInt32 texel ) const                       { return Get3( m_geometricNormal, texel ); }
    void SetGeometricNormal( UInt32 texel, const TVector3& value )          { Set3( m_geometricNormal, texel, value ); }
    TVector3 GetRadiance( UInt32 texel ) const                              { return Get3( m_radiance, texel ); }
    void SetRadiance( UInt32 texel, const TVector3& value )                 { Set3( m_radiance, texel, value ); }

    /** The 4 stored direction values of a texel (x, y, z, w) */
    void GetDirection( UInt32 texel, Float32 ( &xyzw )[ 4 ] ) const;
    void SetDirection( UInt32 texel, const Float32 ( &xyzw )[ 4 ] );

    Float32 GetShadowMask( UInt32 texel, UInt32 channel ) const             { return m_shadowMask[ (size_t) texel * MaxShadowMaskChannels + channel ]; }
    void SetShadowMask( UInt32 texel, UInt32 channel, Float32 visibility )  { m_shadowMask[ (size_t) texel * MaxShadowMaskChannels + channel ] = visibility; }

    /** The radiance plane as width * height * 3 floats */
    const GUCEF::vector< Float32 >& GetRadianceData( void ) const           { return m_radiance; }
    const GUCEF::vector< Float32 >& GetDirectionData( void ) const          { return m_direction; }
    const GUCEF::vector< Float32 >& GetShadowMaskData( void ) const         { return m_shadowMask; }
    const GUCEF::vector< UInt8 >& GetCoverageData( void ) const             { return m_coverage; }

    private:

    static TVector3 Get3( const GUCEF::vector< Float32 >& plane, UInt32 texel )
    {
        const Float32* p = &plane[ (size_t) texel * 3 ];
        return TVector3( p[ 0 ], p[ 1 ], p[ 2 ] );
    }

    static void Set3( GUCEF::vector< Float32 >& plane, UInt32 texel, const TVector3& value )
    {
        Float32* p = &plane[ (size_t) texel * 3 ];
        p[ 0 ] = value.x; p[ 1 ] = value.y; p[ 2 ] = value.z;
    }

    UInt32 m_width;
    UInt32 m_height;
    GUCEF::vector< UInt8 > m_coverage;
    GUCEF::vector< Float32 > m_position;
    GUCEF::vector< Float32 > m_normal;
    GUCEF::vector< Float32 > m_geometricNormal;
    GUCEF::vector< Float32 > m_radiance;
    GUCEF::vector< Float32 > m_direction;
    GUCEF::vector< Float32 > m_shadowMask;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPPAGE_H ? */
