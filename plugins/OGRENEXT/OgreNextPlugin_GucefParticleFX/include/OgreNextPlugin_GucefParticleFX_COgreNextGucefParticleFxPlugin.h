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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTGUCEFPARTICLEFXPLUGIN_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTGUCEFPARTICLEFXPLUGIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePlugin.h"
#include "OgreParticleAffectorFactory.h"
#include "OgreParticleSystemRenderer.h"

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
 *  The OgreNext plugin that registers the particle affectors of GUCEF with the particle system manager of OgreNext:
 *  GucefColourCurve, GucefSizeCurve, GucefDrag, GucefVortex, GucefWind and GucefOrbit, and the particle system
 *  renderers gucef_ribbon (COgreNextRibbonRenderer), gucef_trail (COgreNextTrailRenderer), gucef_sprite_sheet (COgreNextSpriteSheetRenderer) and gucef_mesh
 *  (COgreNextMeshRenderer). The names are those of
 *  the plugin of Ogre 1.x: every line has a particle system manager of its own. Particle scripts that use them load
 *  after the plugin is installed; they need the emitters of the ParticleFX plugin of OgreNext as well.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP COgreNextGucefParticleFxPlugin : public Ogre::Plugin
{
    public:

    COgreNextGucefParticleFxPlugin( void );

    virtual ~COgreNextGucefParticleFxPlugin() GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::String& getName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void install( const Ogre::NameValuePairList* options ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void initialise( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void shutdown( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void uninstall( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void getAbiCookie( Ogre::AbiCookie& outAbiCookie ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextGucefParticleFxPlugin( const COgreNextGucefParticleFxPlugin& src );              /**< not implemented */
    COgreNextGucefParticleFxPlugin& operator=( const COgreNextGucefParticleFxPlugin& src );   /**< not implemented */

    private:

    GUCEF::vector< Ogre::ParticleAffectorFactory* > m_affectorFactories;
    Ogre::ParticleSystemRendererFactory* m_ribbonFactory;
    Ogre::ParticleSystemRendererFactory* m_trailFactory;
    Ogre::ParticleSystemRendererFactory* m_spriteSheetFactory;
    Ogre::ParticleSystemRendererFactory* m_meshFactory;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTGUCEFPARTICLEFXPLUGIN_H ? */
