/*
 *  OgrePlugin_GucefParticleFX: Ogre plugin with the particle affectors of GUCEF: curves over the age, drag and vortex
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

#include "OgreVector3.h"
#include "OgreColourValue.h"
#include "OgreParticle.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLETRAILS_H
#include "OgrePlugin_GucefParticleFX_CParticleTrails.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLETRAILS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLETRAILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CParticleTrails::CParticleTrails( void )
    : m_trails()
{
}

/*-------------------------------------------------------------------------*/

CParticleTrails::~CParticleTrails()
{
}

/*-------------------------------------------------------------------------*/

void
CParticleTrails::Begin( void )
{
    for ( TTrailMap::iterator t = m_trails.begin(); t != m_trails.end(); ++t )
        (*t).second.seen = false;
}

/*-------------------------------------------------------------------------*/

void
CParticleTrails::Update( const Ogre::Particle& particle, float minDistance, float trailLifetime, size_t maxPoints )
{
    const float age = particle.mTotalTimeToLive - particle.mTimeToLive;
    CTrail& trail = m_trails[ &particle ];
    // the particles are pooled: one that is younger than it was, or has another lifetime, is a new particle
    const bool isNew = trail.positions.empty() || age < trail.lastAge || trail.totalLife != particle.mTotalTimeToLive;
    if ( isNew )
    {
        trail.positions.clear();
        trail.ages.clear();
        trail.totalLife = particle.mTotalTimeToLive;
    }
    if ( isNew || trail.positions.back().squaredDistance( particle.mPosition ) >= minDistance * minDistance )
    {
        trail.positions.push_back( particle.mPosition );
        trail.ages.push_back( age );
    }
    trail.lastAge = age;
    trail.seen = true;

    // what is older than the lifetime of the trail goes, and what is more than the most points
    const float span = trailLifetime * particle.mTotalTimeToLive;
    size_t drop = 0;
    while ( trail.positions.size() - drop > 1 && age - trail.ages[ drop ] > span )
        ++drop;
    if ( trail.positions.size() - drop > maxPoints )
        drop = trail.positions.size() - maxPoints;
    if ( drop > 0 )
    {
        trail.positions.erase( trail.positions.begin(), trail.positions.begin() + drop );
        trail.ages.erase( trail.ages.begin(), trail.ages.begin() + drop );
    }
}

/*-------------------------------------------------------------------------*/

void
CParticleTrails::End( void )
{
    TTrailMap::iterator t = m_trails.begin();
    while ( t != m_trails.end() )
    {
        if ( (*t).second.seen )
            ++t;
        else
            m_trails.erase( t++ );
    }
}

/*-------------------------------------------------------------------------*/

bool
CParticleTrails::GetStrip( const Ogre::Particle& particle, TVector3Vector& strip ) const
{
    strip.clear();
    TTrailMap::const_iterator found = m_trails.find( &particle );
    if ( found == m_trails.end() || (*found).second.positions.empty() )
        return false;
    const TVector3Vector& positions = (*found).second.positions;
    if ( positions.back().squaredDistance( particle.mPosition ) >= 1e-12f )
        strip.push_back( particle.mPosition );
    strip.insert( strip.end(), positions.rbegin(), positions.rend() );
    return strip.size() > 1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
