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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CGUCEFPARTICLEFXPLUGIN_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CGUCEFPARTICLEFXPLUGIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#include "OgrePlugin.h"
#include "OgreParticleAffectorFactory.h"
#include "OgreParticleSystemRenderer.h"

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
 *  The Ogre plugin that registers the particle affectors of GUCEF (CParticleAffectors.h) with the particle system
 *  manager: GucefColourCurve, GucefSizeCurve, GucefDrag, GucefVortex, GucefWind and GucefOrbit, and the renderers gucef_ribbon
 *  (CRibbonRenderer.h) and gucef_trail (CTrailRenderer.h). Particle scripts that use them load after the plugin is installed; they need the emitters of
 *  the ParticleFX plugin of Ogre as well.
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP CGucefParticleFxPlugin : public Ogre::Plugin
{
    public:

    CGucefParticleFxPlugin( void );

    virtual ~CGucefParticleFxPlugin();

    virtual const Ogre::String& getName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void install( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void initialise( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void shutdown( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void uninstall( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    std::vector< Ogre::ParticleAffectorFactory* > m_factories;
    Ogre::ParticleSystemRendererFactory* m_ribbonFactory;
    Ogre::ParticleSystemRendererFactory* m_trailFactory;
    Ogre::ParticleSystemRendererFactory* m_meshFactory;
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

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CGUCEFPARTICLEFXPLUGIN_H ? */
