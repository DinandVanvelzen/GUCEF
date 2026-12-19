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


#ifndef GUCEF_LIGHTBAKE_CBAKELIGHT_H
#define GUCEF_LIGHTBAKE_CBAKELIGHT_H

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
 *  A light of the bake scene.
 *
 *  - Directional: Colour * Intensity is the irradiance on a surface that faces the light. The direction is the
 *    direction the light travels. A source radius above 0 is the angular radius in radians of the light disc and
 *    gives soft shadows.
 *  - Point: Colour * Intensity is the radiant intensity; the irradiance on a surface facing the light at distance d is
 *    Colour * Intensity / d^2. A range above 0 fades the light to zero at that distance with the window
 *    ( 1 - ( d / range )^4 )^2. A source radius above 0 is the radius of a sphere light and gives soft shadows.
 *  - Spot: a point light inside a cone around the direction, full inside the inner angle, 0 outside the outer angle,
 *    smooth between them. The angles are the half angles in radians.
 *  Emissive surfaces of the scene are lights of their own and need no entry here.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeLight
{
    public:

    CBakeLight( void );

    TLightType GetType( void ) const                                        { return m_type; }
    void SetType( TLightType type )                                         { m_type = type; }

    TLightBakeMode GetBakeMode( void ) const                                { return m_bakeMode; }
    void SetBakeMode( TLightBakeMode mode )                                 { m_bakeMode = mode; }

    const TVector3& GetColour( void ) const                                 { return m_colour; }
    void SetColour( const TVector3& colour )                                { m_colour = colour; }

    Float32 GetIntensity( void ) const                                      { return m_intensity; }
    void SetIntensity( Float32 intensity )                                  { m_intensity = intensity; }

    const TVector3& GetPosition( void ) const                               { return m_position; }
    void SetPosition( const TVector3& position )                            { m_position = position; }

    /** The direction the light travels, normalised when set */
    const TVector3& GetDirection( void ) const                              { return m_direction; }
    void SetDirection( const TVector3& direction );

    Float32 GetRange( void ) const                                          { return m_range; }
    void SetRange( Float32 range )                                          { m_range = range; }

    Float32 GetSourceRadius( void ) const                                   { return m_sourceRadius; }
    void SetSourceRadius( Float32 radius )                                  { m_sourceRadius = radius; }

    Float32 GetSpotInnerAngle( void ) const                                 { return m_spotInnerAngle; }
    Float32 GetSpotOuterAngle( void ) const                                 { return m_spotOuterAngle; }
    void SetSpotAngles( Float32 innerAngle, Float32 outerAngle )            { m_spotInnerAngle = innerAngle; m_spotOuterAngle = outerAngle; }

    /** Colour times intensity */
    TVector3 GetScaledColour( void ) const                                  { return TVector3( m_colour.x * m_intensity, m_colour.y * m_intensity, m_colour.z * m_intensity ); }

    bool IsBaked( void ) const                                              { return LIGHTBAKEMODE_BAKED == m_bakeMode; }
    bool IsMixed( void ) const                                              { return LIGHTBAKEMODE_MIXED == m_bakeMode; }

    /**
     *  The irradiance factor of the light at 'surfacePoint' before the cosine of the surface normal and the visibility:
     *  the scaled colour times the falloff of distance, range and cone. 'toLight' receives the unit vector from the
     *  point towards the light and 'distance' the distance to it (a very large value for a directional light).
     *  False when the point receives nothing from the light.
     */
    bool EvaluateIncident( const TVector3& surfacePoint, TVector3& toLight, Float32& distance, TVector3& irradiance ) const;

    private:

    TLightType m_type;
    TLightBakeMode m_bakeMode;
    TVector3 m_colour;
    Float32 m_intensity;
    TVector3 m_position;
    TVector3 m_direction;
    Float32 m_range;
    Float32 m_sourceRadius;
    Float32 m_spotInnerAngle;
    Float32 m_spotOuterAngle;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKELIGHT_H ? */
