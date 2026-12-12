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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CRIBBONRENDERER_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CRIBBONRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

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
 *  Particle system renderer "gucef_ribbon": one camera facing strip through the particles of the system in the order
 *  of their age, the youngest at the head. The width of the strip at a particle is the width of that particle, its
 *  colour the colour of the particle. The texture runs along the strip from the head (0) to the tail (1) by
 *  default ("uv_mode age": by the normalised age of the particle, "uv_mode index": evenly over the particles); across
 *  the strip it spans the texture. This is the ribbon of particle editors such as Niagara, drawn with Ogre's
 *  BillboardChain.
 *
 *  Parameters: uv_mode (age | index), uv_tiling (repeats of the texture along the strip).
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP CRibbonRenderer : public Ogre::ParticleSystemRenderer
{
    public:

    static const Ogre::String TypeName;

    CRibbonRenderer( const Ogre::String& name );

    virtual ~CRibbonRenderer();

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

    /** The number of elements of the strip after the last render queue update: the particles it went through */
    size_t GetElementCount( void ) const;

    /** The texture coordinate along the strip of the particles in the order of the strip, head first, after the last update */
    const std::vector< float >& GetTexCoords( void ) const;

    bool uvByIndex;
    float uvTiling;

    private:

    CRibbonRenderer( const CRibbonRenderer& src );
    CRibbonRenderer& operator=( const CRibbonRenderer& src );

    Ogre::BillboardChain* m_chain;
    Ogre::Node* m_parent;
    bool m_keepLocal;
    Ogre::Real m_defaultWidth;
    std::vector< Ogre::Particle* > m_sorted;
    std::vector< float > m_texCoords;
};

/*-------------------------------------------------------------------------*/

/** The factory of the "gucef_ribbon" renderer */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP CRibbonRendererFactory : public Ogre::ParticleSystemRendererFactory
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

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CRIBBONRENDERER_H ? */
