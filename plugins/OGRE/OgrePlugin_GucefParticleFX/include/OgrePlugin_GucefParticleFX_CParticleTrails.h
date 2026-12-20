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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLETRAILS_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLETRAILS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgrePrerequisites.h"
#include "OgreVector3.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#include "OgrePlugin_GucefParticleFX_ogreline.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_OGRELINE_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The positions that the particles of a system had, for the trail renderers of both Ogre lines. Per frame: Begin(),
 *  Update() for every active particle, End().
 *
 *  A position is kept when the particle has moved the smallest distance from the last kept one. It is dropped when it
 *  is older than the lifetime of the trail, or when there are more than the most points of a trail. The trail of a
 *  particle that was not updated between Begin() and End() goes.
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CParticleTrails
{
    public:

    typedef GUCEF::vector< Ogre::Vector3 > TVector3Vector;

    CParticleTrails( void );

    ~CParticleTrails();

    void Begin( void );

    /**
     *  @param particle the particle
     *  @param minDistance the distance a particle moves before its position is kept
     *  @param trailLifetime how long a position stays, as a fraction of the lifetime of the particle
     *  @param maxPoints the positions of a trail at most
     */
    void Update( const Ogre::Particle& particle, float minDistance, float trailLifetime, size_t maxPoints );

    void End( void );

    /**
     *  The strip of a particle: where it is now, then the kept positions from the newest to the oldest. A kept position
     *  that is where the particle is now is in it once.
     *
     *  @param particle the particle
     *  @param strip gets the positions
     *  @return whether there are two positions or more, so that there is something to draw
     */
    bool GetStrip( const Ogre::Particle& particle, TVector3Vector& strip ) const;

    /**
     *  The kept positions of a particle, 0 when it has no trail. Inline, as GetTrailCount(): a user that loads the
     *  plugin at run time reaches them through the renderer
     */
    size_t GetPointCount( const Ogre::Particle* particle ) const
    {
        TTrailMap::const_iterator found = m_trails.find( particle );
        return found != m_trails.end() ? (*found).second.positions.size() : 0;
    }

    /** The number of trails */
    size_t GetTrailCount( void ) const
    {
        return m_trails.size();
    }

    private:

    class CTrail
    {
        public:

        CTrail( void ) : positions(), ages(), lastAge( 0.0f ), totalLife( 0.0f ), seen( false ) {}

        TVector3Vector positions;       /**< the oldest first */
        GUCEF::vector< float > ages;      /**< the age of the particle when it was at each of the positions */
        float lastAge;
        float totalLife;
        bool seen;
    };
    typedef GUCEF::map< const Ogre::Particle*, CTrail > TTrailMap;

    CParticleTrails( const CParticleTrails& src );
    CParticleTrails& operator=( const CParticleTrails& src );

    TTrailMap m_trails;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLETRAILS_H ? */
