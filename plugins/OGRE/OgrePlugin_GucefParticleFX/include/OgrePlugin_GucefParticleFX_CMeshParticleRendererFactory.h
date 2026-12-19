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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreParticleSystemRenderer.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERER_H
#include "OgrePlugin_GucefParticleFX_CMeshParticleRenderer.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERER_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
#include "OgrePlugin_GucefParticleFX_macros.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/


/** The factory of the "gucef_mesh" renderer */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP CMeshParticleRendererFactory : public Ogre::ParticleSystemRendererFactory
{
    public:

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::ParticleSystemRenderer* createInstance( const Ogre::String& name ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void destroyInstance( Ogre::ParticleSystemRenderer* renderer ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H ? */
