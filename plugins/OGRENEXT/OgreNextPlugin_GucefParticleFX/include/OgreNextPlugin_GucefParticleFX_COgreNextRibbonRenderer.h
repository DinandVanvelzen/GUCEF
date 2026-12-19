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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Particle system renderer "gucef_ribbon": one camera facing strip through the particles of the system in the order
 *  of their age, the youngest at the head. The width of the strip at a particle is the width of that particle, its
 *  colour the colour of the particle. The texture runs along the strip from the head (0) to the tail (1) by
 *  default ("uv_mode age": by the normalised age of the particle, "uv_mode index": evenly over the particles); across
 *  the strip it spans the texture. The strip is drawn with a v1::BillboardChain of the scene manager of the particle
 *  system; the chain is not an object of the scene, it only lends its geometry to the renderables of the system.
 *
 *  Parameters: uv_mode (age | index), uv_tiling (repeats of the texture along the strip).
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP COgreNextRibbonRenderer : public Ogre::ParticleSystemRenderer
{
    public:

    static const Ogre::String TypeName;     /**< "gucef_ribbon" */

    /** The memory manager is the one that the factory holds: it outlives the renderer */
    COgreNextRibbonRenderer( Ogre::SceneManager* sceneManager, Ogre::ObjectMemoryManager* memoryManager );

    virtual ~COgreNextRibbonRenderer() GUCEF_VIRTUAL_OVERRIDE;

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

    /** Whether the texture runs along the strip evenly over the particles instead of by their age */
    void SetUvByIndex( bool uvByIndex );

    bool GetUvByIndex( void ) const;

    /** The repeats of the texture along the strip */
    void SetUvTiling( float uvTiling );

    float GetUvTiling( void ) const;

    /** The number of elements of the strip after the last render queue update: the particles it went through */
    size_t GetElementCount( void ) const;

    /** The texture coordinate along the strip of the particles in the order of the strip, head first, after the last update */
    const GUCEF::vector< float >& GetTexCoords( void ) const;

    private:

    COgreNextRibbonRenderer( const COgreNextRibbonRenderer& src );              /**< not implemented */
    COgreNextRibbonRenderer& operator=( const COgreNextRibbonRenderer& src );   /**< not implemented */

    private:

    Ogre::v1::BillboardChain* m_chain;
    Ogre::Node* m_parent;
    bool m_keepLocal;
    bool m_uvByIndex;
    float m_uvTiling;
    Ogre::Real m_defaultWidth;
    GUCEF::vector< Ogre::Particle* > m_sorted;
    GUCEF::vector< float > m_texCoords;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H ? */
