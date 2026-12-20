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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextMeshRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERER_H ? */

#include "OgreNextPlugin_GucefParticleFX_COgreNextMeshRendererFactory.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextMeshRendererFactory::COgreNextMeshRendererFactory( void )
    : Ogre::ParticleSystemRendererFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextMeshRendererFactory::~COgreNextMeshRendererFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextMeshRendererFactory::getType( void ) const
{GUCEF_TRACE;

    return COgreNextMeshRenderer::TypeName;
}

/*-------------------------------------------------------------------------*/

Ogre::ParticleSystemRenderer*
COgreNextMeshRendererFactory::createInstance( const Ogre::String& /* name */ )
{GUCEF_TRACE;

    return OGRE_NEW COgreNextMeshRenderer();
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRendererFactory::destroyInstance( Ogre::ParticleSystemRenderer* renderer )
{GUCEF_TRACE;

    OGRE_DELETE renderer;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
