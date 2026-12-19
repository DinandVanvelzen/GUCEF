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

#include "OgreSceneManager.h"
#include "OgreId.h"
#include "Math/Array/OgreObjectMemoryManager.h"

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextSpriteSheetRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERER_H ? */

#include "OgreNextPlugin_GucefParticleFX_COgreNextSpriteSheetRendererFactory.h"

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

COgreNextSpriteSheetRendererFactory::COgreNextSpriteSheetRendererFactory( void )
    : Ogre::ParticleSystemRendererFactory()
    , m_memoryManager( GUCEF_NEW Ogre::ObjectMemoryManager() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextSpriteSheetRendererFactory::~COgreNextSpriteSheetRendererFactory()
{GUCEF_TRACE;

    GUCEF_DELETE m_memoryManager;
    m_memoryManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextSpriteSheetRendererFactory::getType( void ) const
{GUCEF_TRACE;

    return COgreNextSpriteSheetRenderer::TypeName;
}

/*-------------------------------------------------------------------------*/

Ogre::ParticleSystemRenderer*
COgreNextSpriteSheetRendererFactory::createInstance( const Ogre::String& /* name */ )
{GUCEF_TRACE;

    return OGRE_NEW COgreNextSpriteSheetRenderer( Ogre::Id::generateNewId< Ogre::ParticleSystemRenderer >(), m_memoryManager, mCurrentSceneManager );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSpriteSheetRendererFactory::destroyInstance( Ogre::ParticleSystemRenderer* renderer )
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
