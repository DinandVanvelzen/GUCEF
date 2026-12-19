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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "gucefLIGHTBAKE_CBakeLight.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakeLight::CBakeLight( void )
    : m_type( LIGHTTYPE_POINT )
    , m_bakeMode( LIGHTBAKEMODE_BAKED )
    , m_colour( 1.0f, 1.0f, 1.0f )
    , m_intensity( 1.0f )
    , m_position( 0.0f, 0.0f, 0.0f )
    , m_direction( 0.0f, -1.0f, 0.0f )
    , m_range( 0.0f )
    , m_sourceRadius( 0.0f )
    , m_spotInnerAngle( 0.4f )
    , m_spotOuterAngle( 0.6f )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CBakeLight::SetDirection( const TVector3& direction )
{GUCEF_TRACE;

    TVector3 unit;
    if ( direction.TryNormalize( unit, 1.0e-12f ) )
        m_direction = unit;
}

/*-------------------------------------------------------------------------*/

bool
CBakeLight::EvaluateIncident( const TVector3& surfacePoint, TVector3& toLight, Float32& distance, TVector3& irradiance ) const
{GUCEF_TRACE;

    if ( LIGHTTYPE_DIRECTIONAL == m_type )
    {
        toLight = TVector3( -m_direction.x, -m_direction.y, -m_direction.z );
        distance = 3.0e+38f;
        irradiance = GetScaledColour();
        return true;
    }

    const TVector3 delta = m_position - surfacePoint;
    const Float32 squaredDistance = delta.GetSquaredLength();
    if ( squaredDistance <= 1.0e-12f )
        return false;
    distance = delta.GetLength();
    toLight = delta * ( 1.0f / distance );

    Float32 falloff = 1.0f / squaredDistance;
    if ( m_range > 0.0f )
    {
        if ( distance >= m_range )
            return false;
        const Float32 ratio = distance / m_range;
        const Float32 ratio2 = ratio * ratio;
        const Float32 window = 1.0f - ratio2 * ratio2;
        falloff *= window * window;
    }

    if ( LIGHTTYPE_SPOT == m_type )
    {
        // cosine of the angle between the light axis and the direction from the light to the point
        const Float32 cosAngle = -toLight.Dot( m_direction );
        const Float32 cosOuter = cosf( m_spotOuterAngle );
        const Float32 cosInner = cosf( m_spotInnerAngle );
        if ( cosAngle <= cosOuter )
            return false;
        if ( cosAngle < cosInner )
        {
            const Float32 t = ( cosAngle - cosOuter ) / ( cosInner - cosOuter );
            falloff *= t * t * ( 3.0f - 2.0f * t );
        }
    }

    irradiance = GetScaledColour() * falloff;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
