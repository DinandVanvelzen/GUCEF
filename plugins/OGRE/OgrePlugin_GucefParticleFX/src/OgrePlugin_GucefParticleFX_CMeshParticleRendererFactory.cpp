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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H
#include "OgrePlugin_GucefParticleFX_CMeshParticleRendererFactory.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H ? */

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
//      IMPLEMENTATION                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CMeshParticleRendererFactory::getType( void ) const
{GUCEF_TRACE;

    return CMeshParticleRenderer::TypeName;
}

/*-------------------------------------------------------------------------*/

Ogre::ParticleSystemRenderer*
CMeshParticleRendererFactory::createInstance( const Ogre::String& name )
{GUCEF_TRACE;

    return OGRE_NEW CMeshParticleRenderer( name );
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRendererFactory::destroyInstance( Ogre::ParticleSystemRenderer* renderer )
{GUCEF_TRACE;

    OGRE_DELETE renderer;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
