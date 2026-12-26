/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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
#include "OgreCamera.h"
#include "OgreMath.h"
#include "OgreMatrix4.h"

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H
#include "pluginglueOGRENEXT_COgreNextScreenWarp.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

namespace {

// a source this close to the plane of the camera, in the w of the clip space, has no place in the picture
const Float32 SmallestW = 0.01f;
// in heights of the picture
const Float32 SmallestRadius = 0.0005f;
const Float32 LargestRadius = 8.0f;
// what a ripple of 1 moves the picture by, as a part of the radius
const Float32 RippleSize = 0.12f;
// the largest pull that leaves the picture in one piece
const Float32 LargestPull = 0.95f;

}

/*-------------------------------------------------------------------------*/

COgreNextScreenWarp::CSource::CSource( void )
    : isUsed( false )
    , position( Ogre::Vector3::ZERO )
    , radius( 0.0f )
    , pull( 0.0f )
    , swirl( 0.0f )
    , ripple( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextScreenWarp::COgreNextScreenWarp( void )
    : m_sourceCount( 0 )
    , m_strength( 1.0f )
    , m_fringe( 0.0f )
    , m_ringCount( 3.0f )
    , m_ringsPerSecond( 1.0f )
    , m_phase( 0.0f )
    , m_filterStrength( 0.0f )
    , m_dark( 1.0f, 1.0f, 1.0f, 0.0f )
    , m_bright( 1.0f, 1.0f, 1.0f, 0.0f )
    , m_grade( 1.0f, 1.0f, 0.0f, 0.0f )
    , m_edge( 0.0f )
    , m_aspect( 1.0f )
    , m_visibleCount( 0 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxSources; ++i )
        m_places[ i ] = m_effects[ i ] = Ogre::Vector4::ZERO;
}

/*-------------------------------------------------------------------------*/

COgreNextScreenWarp::~COgreNextScreenWarp()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::SetStrength( Float32 strength )
{GUCEF_TRACE;

    m_strength = MATH::Clamp( strength, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextScreenWarp::GetStrength( void ) const
{GUCEF_TRACE;

    return m_strength;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextScreenWarp::SetSource( UInt32 index, const Ogre::Vector3& position, Float32 radius, Float32 pull, Float32 swirl, Float32 ripple )
{GUCEF_TRACE;

    if ( index >= MaxSources )
        return false;
    CSource& source = m_sources[ index ];
    m_sourceCount += source.isUsed ? 0 : 1;
    source.isUsed = true;
    source.position = position;
    source.radius = radius > 0.0f ? radius : 0.0f;
    source.pull = MATH::Clamp( pull, -1.0f, 1.0f );
    source.swirl = MATH::Clamp( swirl, -1.0f, 1.0f );
    source.ripple = MATH::Clamp( ripple, 0.0f, 1.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::RemoveSource( UInt32 index )
{GUCEF_TRACE;

    if ( !HasSource( index ) )
        return;
    m_sources[ index ].isUsed = false;
    --m_sourceCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::RemoveAllSources( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxSources; ++i )
        m_sources[ i ].isUsed = false;
    m_sourceCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextScreenWarp::HasSource( UInt32 index ) const
{GUCEF_TRACE;

    return index < MaxSources && m_sources[ index ].isUsed;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::SetRippleRings( Float32 count, Float32 perSecond )
{GUCEF_TRACE;

    m_ringCount = count > 0.0f ? count : 0.0f;
    m_ringsPerSecond = perSecond;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::SetFringe( Float32 fringe )
{GUCEF_TRACE;

    m_fringe = MATH::Clamp( fringe, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextScreenWarp::GetFringe( void ) const
{GUCEF_TRACE;

    return m_fringe;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::SetFilterStrength( Float32 strength )
{GUCEF_TRACE;

    m_filterStrength = MATH::Clamp( strength, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextScreenWarp::GetFilterStrength( void ) const
{GUCEF_TRACE;

    return m_filterStrength;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::SetFilter( const Ogre::ColourValue& dark, const Ogre::ColourValue& bright, Float32 saturation, Float32 contrast, Float32 edge )
{GUCEF_TRACE;

    m_dark = Ogre::Vector4( dark.r, dark.g, dark.b, 0.0f );
    m_bright = Ogre::Vector4( bright.r, bright.g, bright.b, 0.0f );
    m_grade = Ogre::Vector4( saturation, contrast, 0.0f, 0.0f );
    m_edge = MATH::Clamp( edge, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextScreenWarp::IsWarpOn( void ) const
{GUCEF_TRACE;

    return m_strength > 0.0f && ( 0 != m_sourceCount || m_fringe > 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextScreenWarp::IsFilterOn( void ) const
{GUCEF_TRACE;

    return m_filterStrength > 0.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::Update( const Ogre::Camera& camera, Float32 aspect, Float32 deltaSeconds )
{GUCEF_TRACE;

    m_aspect = aspect > 0.0f ? aspect : 1.0f;
    m_phase += deltaSeconds * m_ringsPerSecond;
    m_phase -= floorf( m_phase );
    m_visibleCount = 0;
    if ( 0 == m_sourceCount )
        return;
    const Ogre::Matrix4& projection = camera.getProjectionMatrix();
    const Ogre::Matrix4 viewProjection = projection * camera.getViewMatrix( true );
    for ( UInt32 i=0; i<MaxSources; ++i )
    {
        const CSource& source = m_sources[ i ];
        if ( !source.isUsed )
            continue;
        const Ogre::Vector4 clip = viewProjection * Ogre::Vector4( source.position );
        if ( clip.w < SmallestW )
            continue;
        const Float32 size = source.radius * projection[ 1 ][ 1 ] * 0.5f / clip.w;
        if ( size < SmallestRadius )
            continue;
        const Float32 radius = size < LargestRadius ? size : LargestRadius;
        const Ogre::Vector2 middle( clip.x / clip.w * 0.5f + 0.5f, 0.5f - clip.y / clip.w * 0.5f );
        if ( middle.x * m_aspect < -radius || ( middle.x - 1.0f ) * m_aspect > radius || middle.y < -radius || middle.y - 1.0f > radius )
            continue;
        m_places[ m_visibleCount ] = Ogre::Vector4( middle.x, middle.y, radius, source.pull * LargestPull * m_strength );
        m_effects[ m_visibleCount ] = Ogre::Vector4( source.swirl * Ogre::Math::PI * m_strength, source.ripple * RippleSize * radius * m_strength, 0.0f, 0.0f );
        ++m_visibleCount;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextScreenWarp::SetParameters( Ogre::GpuProgramParameters& parameters, bool withWarp, bool withFilter ) const
{GUCEF_TRACE;

    parameters.setNamedConstant( "warpParams", Ogre::Vector4( withWarp ? (Ogre::Real) m_visibleCount : 0.0f, withWarp ? m_fringe * m_strength : 0.0f, m_ringCount, m_phase ) );
    if ( withWarp && 0 != m_visibleCount )
    {
        parameters.setNamedConstant( "warpPlaces", m_places[ 0 ].ptr(), MaxSources, 4 );
        parameters.setNamedConstant( "warpEffects", m_effects[ 0 ].ptr(), MaxSources, 4 );
    }
    parameters.setNamedConstant( "filterDark", Ogre::Vector4( m_dark.x, m_dark.y, m_dark.z, withFilter ? m_filterStrength : 0.0f ) );
    parameters.setNamedConstant( "filterBright", Ogre::Vector4( m_bright.x, m_bright.y, m_bright.z, m_edge ) );
    parameters.setNamedConstant( "filterGrade", m_grade );
}

/*-------------------------------------------------------------------------*/

Ogre::Vector2
COgreNextScreenWarp::GetUndistortedPlace( const Ogre::Vector2& place ) const
{GUCEF_TRACE;

    // GUCEF_warpedPlace() of GucefFinish.any
    Ogre::Vector2 result = place;
    if ( !IsWarpOn() )
        return result;
    for ( UInt32 i=0; i<m_visibleCount; ++i )
    {
        const Ogre::Vector2 away( ( place.x - m_places[ i ].x ) * m_aspect, place.y - m_places[ i ].y );
        const Float32 distance = away.length();
        const Float32 share = distance / m_places[ i ].z;
        if ( share >= 1.0f )
            continue;
        const Float32 weight = ( 1.0f - share * share ) * ( 1.0f - share * share );
        const Float32 angle = m_effects[ i ].x * weight;
        const Float32 factor = 1.0f + m_places[ i ].w * weight;
        const Float32 ring = m_effects[ i ].y * weight * sinf( ( share * m_ringCount - m_phase ) * Ogre::Math::TWO_PI ) / ( distance > 1e-5f ? distance : 1e-5f );
        const Ogre::Vector2 turned( away.x * cosf( angle ) - away.y * sinf( angle ), away.x * sinf( angle ) + away.y * cosf( angle ) );
        const Ogre::Vector2 moved = turned * factor + away * ring - away;
        result.x += moved.x / m_aspect;
        result.y += moved.y;
    }
    return Ogre::Vector2( MATH::Clamp( result.x, 0.0f, 1.0f ), MATH::Clamp( result.y, 0.0f, 1.0f ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
