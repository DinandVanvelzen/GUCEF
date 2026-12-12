/*
 *  OgrePlugin_GucefParticleFX: GUCEF particle affectors and renderers for Ogre's ParticleFX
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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTRAILRENDERER_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTRAILRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>
#include <deque>
#include <map>

#include "OgreParticleSystemRenderer.h"
#include "OgreBillboardChain.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
#include "OgrePlugin_GucefParticleFX_macros.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Particle system renderer "gucef_trail": a camera facing strip behind every particle, through the positions it had,
 *  as the particle trails of Unity. A position is kept when the particle has moved min_vertex_distance from the last
 *  kept one; it is dropped when it is older than trail_lifetime times the lifetime of the particle, and the trail goes
 *  with its particle. Along the trail, from the particle (0) to the end (1): the width is the width of the particle
 *  times width_keys, the colour that of the particle (inherit_colour) times colour_keys; the texture runs from 0 at
 *  the particle to 1 at the end. The particles themselves are not drawn.
 *
 *  Parameters: trail_lifetime (a fraction of the lifetime of the particle), min_vertex_distance, max_elements (the
 *  positions of a trail at most), width_keys ("t w t w ..."), colour_keys ("t r g b a t r g b a ..."), inherit_colour.
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP CTrailRenderer : public Ogre::ParticleSystemRenderer
{
    public:

    static const Ogre::String TypeName;

    struct SPoint
    {
        Ogre::Vector3 position;
        float age;                  /**< the age of the particle when it was here */
    };
    typedef std::deque< SPoint > TPointDeque;

    CTrailRenderer( const Ogre::String& name );

    virtual ~CTrailRenderer();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void _updateRenderQueue( Ogre::RenderQueue* queue, std::vector< Ogre::Particle* >& currentParticles, bool cullIndividually ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _setMaterial( Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyCurrentCamera( Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyAttached( Ogre::Node* parent, bool isTagPoint = false ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyParticleQuota( size_t quota ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyDefaultDimensions( Ogre::Real width, Ogre::Real height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setRenderQueueGroup( Ogre::uint8 queueId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setRenderQueueGroupAndPriority( Ogre::uint8 queueId, Ogre::ushort priority ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setKeepParticlesInLocalSpace( bool keepLocal ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::SortMode _getSortMode( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables = false ) GUCEF_VIRTUAL_OVERRIDE;

    /** Keeps the positions of the particles: new positions, expired ones, the trails of particles that are gone */
    void UpdateTrails( const std::vector< Ogre::Particle* >& particles );

    /**
     *  The kept positions of the trail of a particle, 0 when it has none. Inline, as GetTrailCount(): a user that loads
     *  the plugin at run time reaches them through the renderer of a system of type TypeName
     */
    size_t GetTrailPointCount( const Ogre::Particle* particle ) const
    {
        TTrailMap::const_iterator found = m_trails.find( particle );
        return found != m_trails.end() ? (*found).second.points.size() : 0;
    }

    /** The number of trails */
    size_t GetTrailCount( void ) const
    {
        return m_trails.size();
    }

    /** The value of keys "t v t v ..." (components values per key) at t, linear between the keys */
    static void EvaluateKeys( const std::vector< float >& keys, size_t components, float t, float* value );

    float trailLifetime;
    float minVertexDistance;
    size_t maxElements;
    std::vector< float > widthKeys;
    std::vector< float > colourKeys;
    bool inheritColour;

    private:

    CTrailRenderer( const CTrailRenderer& src );
    CTrailRenderer& operator=( const CTrailRenderer& src );

    struct STrail
    {
        TPointDeque points;
        float lastAge;
        float totalLife;
        bool seen;
    };
    typedef std::map< const Ogre::Particle*, STrail > TTrailMap;

    void ResizeChain( void );

    Ogre::BillboardChain* m_chain;
    Ogre::Node* m_parent;
    bool m_keepLocal;
    Ogre::Real m_defaultWidth;
    size_t m_quota;
    TTrailMap m_trails;
};

/*-------------------------------------------------------------------------*/

/** The factory of the "gucef_trail" renderer */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP CTrailRendererFactory : public Ogre::ParticleSystemRendererFactory
{
    public:

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::ParticleSystemRenderer* createInstance( const Ogre::String& name ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void destroyInstance( Ogre::ParticleSystemRenderer* renderer ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTRAILRENDERER_H ? */
