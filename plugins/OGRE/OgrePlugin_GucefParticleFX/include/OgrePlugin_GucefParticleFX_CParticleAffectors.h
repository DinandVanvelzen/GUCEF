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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgreParticleAffector.h"
#include "OgreParticleAffectorFactory.h"
#include "OgreColourValue.h"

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
 *  The affectors of GUCEF for ParticleFX of Ogre 14: what the asset cooker writes for particle systems that Ogre's own
 *  affectors express only roughly (six colour stages, a linear size change, no drag, no vortex). The values over the age
 *  are piecewise linear keys over the normalised age of a particle (0 at the birth, 1 at the death). The random value of
 *  a particle (for a random start colour or size) comes from its address, so it is the same at every frame of its life
 *  and nothing is stored per particle; each affector mixes in its own salt, so the random values of two affectors of a
 *  particle are independent. Script syntax, one line per parameter:
 *
 *      affector GucefColourCurve       keys <t r g b a>...   random_min <r g b a>   random_max <r g b a>
 *      affector GucefSizeCurve         keys <t x y>...       scale_range <min> <max>
 *      affector GucefDrag              drag <per second>     keys <t drag>...      quadratic <per unit>   speed_limit <units per second, 0: none>
 *      affector GucefVortex            axis <x y z>          tangential <acceleration>   radial <acceleration, + outward>
 *      affector GucefWind              velocity <x y z>      response <per second>
 *      affector GucefOrbit             keys <t x y z radial>...   keys_max <t x y z radial>...   offset <x y z>   world_axes <bool>
 *
 *  The colour of a particle is the key colour at its age times its random colour between random_min and random_max.
 *  The size is the default size of the system times the key at its age times its random scale. Drag slows the velocity
 *  by exp( -drag * dt ); with keys the drag is the key value at the age of the particle instead of 'drag'.
 *  The quadratic drag slows by the square of the speed, dv/dt = -quadratic * |v| * v, solved exactly per step as
 *  v / ( 1 + quadratic * |v| * dt ). The wind moves the velocity to its velocity by 1 - exp( -response * dt ) per step;
 *  its velocity is in the space the particles live in (the world in world space simulation). The vortex accelerates around the axis through the origin of the system (the node in world
 *  space simulation, the origin in local space).
 *  The orbit moves the positions of the particles, not their velocities: per step a particle turns around the centre
 *  (the origin of the system plus 'offset', in the axes of the system) by the angular velocity x y z (radians per
 *  second about the axes of the system, of the world with world_axes) and moves away from the centre by 'radial' (units per second, negative:
 *  towards it). With keys_max the values of a particle lie between those of keys and keys_max by its random value.
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CParticleAffectorUtils
{
    public:

    /** The random value 0..1 of a particle, the same for its whole life */
    static float RandomOf( const void* particle, unsigned int salt );

    /** Parses "t v0 v1 ..." groups of 1 + 'width' numbers, sorted by time; false when the count does not fit */
    static bool ParseKeys( const Ogre::String& text, unsigned int width, GUCEF::vector< float >& keys );

    static Ogre::String KeysToString( const GUCEF::vector< float >& keys );

    /** The values at the time of keys of 1 + 'width' numbers: linear between keys, the end values outside them */
    static void Evaluate( const GUCEF::vector< float >& keys, unsigned int width, float time, float* out );

    /**
     *  The colour codec of high dynamic range particle colours in the 8 bit colour of a particle (Ogre::Particle::mColour).
     *  With the scale K: encode stores rgb as pow( clamp( rgb / K, 0, 1 ), 1 / 2.2 ) and the alpha clamped to 0..1;
     *  decode gives pow( stored, 2.2 ) * K and the alpha. The shaders (GucefHdrColour.glsl) implement the same decode.
     *  'rgba' are 4 floats; 'scale' must be above 0.
     */
    static void EncodeHdrColour( const float rgba[ 4 ], float scale, float encoded[ 4 ] );
    static void DecodeHdrColour( const float encoded[ 4 ], float scale, float rgba[ 4 ] );

    /** The brightest channel becomes 1 and the alpha is multiplied with it (up to 1): a colour above 1 keeps its energy of an additive blend */
    static void FoldHdrColour( float rgba[ 4 ] );
};

/*-------------------------------------------------------------------------*/

class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CColourCurveAffector : public Ogre::ParticleAffector
{
    public:

    explicit CColourCurveAffector( Ogre::ParticleSystem* system );

    virtual void _affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void _initParticle( Ogre::Particle* particle ) GUCEF_VIRTUAL_OVERRIDE;

    GUCEF::vector< float > keys;              /**< t r g b a */
    Ogre::ColourValue randomMin;
    Ogre::ColourValue randomMax;
    bool hdrFold;                           /**< colours brighter than 1 keep their energy in the alpha; ignored with hdrScale */
    float hdrScale;                         /**< above 0: the colour is stored with EncodeHdrColour and this scale, so channels up to it reach the shaders; 0: off */

    private:

    void Apply( Ogre::Particle* particle ) const;
};

/*-------------------------------------------------------------------------*/

class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CSizeCurveAffector : public Ogre::ParticleAffector
{
    public:

    explicit CSizeCurveAffector( Ogre::ParticleSystem* system );

    virtual void _affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void _initParticle( Ogre::Particle* particle ) GUCEF_VIRTUAL_OVERRIDE;

    GUCEF::vector< float > keys;              /**< t x y */
    float scaleMin;
    float scaleMax;

    private:

    void Apply( Ogre::Particle* particle ) const;
};

/*-------------------------------------------------------------------------*/

class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CDragAffector : public Ogre::ParticleAffector
{
    public:

    explicit CDragAffector( Ogre::ParticleSystem* system );

    virtual void _affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed ) GUCEF_VIRTUAL_OVERRIDE;

    float drag;
    GUCEF::vector< float > keys;              /**< t drag: the drag over the normalised age, none: 'drag' */
    float quadratic;
    float speedLimit;
};

/*-------------------------------------------------------------------------*/

class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CVortexAffector : public Ogre::ParticleAffector
{
    public:

    explicit CVortexAffector( Ogre::ParticleSystem* system );

    virtual void _affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed ) GUCEF_VIRTUAL_OVERRIDE;

    Ogre::Vector3 axis;
    float tangential;
    float radial;
};

/*-------------------------------------------------------------------------*/

class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP CWindAffector : public Ogre::ParticleAffector
{
    public:

    explicit CWindAffector( Ogre::ParticleSystem* system );

    virtual void _affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed ) GUCEF_VIRTUAL_OVERRIDE;

    Ogre::Vector3 velocity;
    float response;
};

/*-------------------------------------------------------------------------*/

class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_LINE_EXPORT_CPP COrbitAffector : public Ogre::ParticleAffector
{
    public:

    explicit COrbitAffector( Ogre::ParticleSystem* system );

    virtual void _affectParticles( Ogre::ParticleSystem* system, Ogre::Real timeElapsed ) GUCEF_VIRTUAL_OVERRIDE;

    /** Moves the position 'position' around 'centre' by the angular velocity 'angular' and the radial speed 'radial' over 'seconds' */
    static Ogre::Vector3 Move( const Ogre::Vector3& position, const Ogre::Vector3& centre, const Ogre::Vector3& angular, float radial, float seconds );

    GUCEF::vector< float > keys;              /**< t x y z radial: the angular velocity and the radial speed over the normalised age */
    GUCEF::vector< float > keysMax;           /**< t x y z radial: the other end of the random range; none: 'keys' alone */
    Ogre::Vector3 offset;                   /**< the centre of the orbit from the origin of the system, in its axes */
    bool worldAxes;                         /**< the angular velocity is about the axes of the world, not of the system */
};

/*-------------------------------------------------------------------------*/

/** The factory of an affector class: 'T' with a constructor from the particle system */
template< class T >
class CTParticleAffectorFactory : public Ogre::ParticleAffectorFactory
{
    public:

    explicit CTParticleAffectorFactory( const Ogre::String& name )
        : Ogre::ParticleAffectorFactory()
        , m_name( name )
    {
    }

    virtual Ogre::String getName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return m_name;
    }

    virtual Ogre::ParticleAffector* createAffector( Ogre::ParticleSystem* system ) GUCEF_VIRTUAL_OVERRIDE
    {
        Ogre::ParticleAffector* affector = OGRE_NEW T( system );
        mAffectors.push_back( affector );
        return affector;
    }

    private:

    Ogre::String m_name;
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

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */
