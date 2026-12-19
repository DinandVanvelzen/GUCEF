/*
 *  OgreNextPlugin_GucefParticleFX: OgreNext plugin with the particle affectors and renderers of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#include "OgreParticleSystemRenderer.h"
#include "OgreBillboardChain.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
#include "OgreNextPlugin_GucefParticleFX_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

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
 *  the particle to 1 at the end. The particles themselves are not drawn. The trails are drawn with one chain of a
 *  v1::BillboardChain of the scene manager of the particle system per particle; the chain is not an object of the
 *  scene, it only lends its geometry to the renderables of the system.
 *
 *  Parameters: trail_lifetime (a fraction of the lifetime of the particle), min_vertex_distance, max_elements (the
 *  positions of a trail at most), width_keys ("t w t w ..."), colour_keys ("t r g b a t r g b a ..."), inherit_colour.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP COgreNextTrailRenderer : public Ogre::ParticleSystemRenderer
{
    public:

    static const Ogre::String TypeName;     /**< "gucef_trail" */

    /** The memory manager is the one that the factory holds: it outlives the renderer */
    COgreNextTrailRenderer( Ogre::SceneManager* sceneManager, Ogre::ObjectMemoryManager* memoryManager );

    virtual ~COgreNextTrailRenderer() GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void _updateRenderQueue( Ogre::RenderQueue* queue                           ,
                                     Ogre::Camera* camera                               ,
                                     const Ogre::Camera* lodCamera                      ,
                                     Ogre::list< Ogre::Particle* >::type& currentParticles ,
                                     bool cullIndividually                              ,
                                     Ogre::RenderableArray& outRenderables              ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _setDatablock( Ogre::HlmsDatablock* datablock ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _setMaterialName( const Ogre::String& matName, const Ogre::String& resourceGroup ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyCurrentCamera( const Ogre::Camera* camera, const Ogre::Camera* lodCamera ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyAttached( Ogre::Node* parent ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyParticleQuota( size_t quota ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyDefaultDimensions( Ogre::Real width, Ogre::Real height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setRenderQueueGroup( Ogre::uint8 queueId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setRenderQueueSubGroup( Ogre::uint8 subGroupId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setKeepParticlesInLocalSpace( bool keepLocal ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::SortMode _getSortMode( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Keeps the positions of the particles: new positions, expired ones, the trails of particles that are gone */
    void UpdateTrails( const Ogre::list< Ogre::Particle* >::type& particles );

    /** The kept positions of the trail of a particle, 0 when it has none */
    size_t GetTrailPointCount( const Ogre::Particle* particle ) const;

    /** The number of trails */
    size_t GetTrailCount( void ) const;

    void SetTrailLifetime( float trailLifetime );
    float GetTrailLifetime( void ) const;

    void SetMinVertexDistance( float minVertexDistance );
    float GetMinVertexDistance( void ) const;

    void SetMaxElements( size_t maxElements );
    size_t GetMaxElements( void ) const;

    /** The keys "t w t w ...", empty: the width of the particle everywhere. A std::vector: the key parser of the affectors takes one */
    std::vector< float >& GetWidthKeys( void );
    const std::vector< float >& GetWidthKeys( void ) const;

    /** The keys "t r g b a t r g b a ...", empty: white */
    std::vector< float >& GetColourKeys( void );
    const std::vector< float >& GetColourKeys( void ) const;

    void SetInheritColour( bool inheritColour );
    bool GetInheritColour( void ) const;

    private:

    COgreNextTrailRenderer( const COgreNextTrailRenderer& src );              /**< not implemented */
    COgreNextTrailRenderer& operator=( const COgreNextTrailRenderer& src );   /**< not implemented */

    /**
     *  The positions that a particle had, the oldest first, with the age of the particle at each. A record that
     *  UpdateTrails() makes and changes; the layout is the one of an aggregate.
     */
    struct STrail
    {
        GUCEF::vector< Ogre::Vector3 > positions;
        GUCEF::vector< float > ages;
        float lastAge;
        float totalLife;
        bool seen;
    };
    typedef GUCEF::map< const Ogre::Particle*, STrail > TTrailMap;

    void ResizeChain( void );

    private:

    Ogre::v1::BillboardChain* m_chain;
    Ogre::Node* m_parent;
    bool m_keepLocal;
    Ogre::Real m_defaultWidth;
    size_t m_quota;
    float m_trailLifetime;
    float m_minVertexDistance;
    size_t m_maxElements;
    std::vector< float > m_widthKeys;
    std::vector< float > m_colourKeys;
    bool m_inheritColour;
    TTrailMap m_trails;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H ? */
