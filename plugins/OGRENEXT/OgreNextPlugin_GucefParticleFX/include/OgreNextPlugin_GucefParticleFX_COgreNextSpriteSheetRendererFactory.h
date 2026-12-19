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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERERFACTORY_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERERFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreParticleSystemRenderer.h"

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

/** The factory of the "gucef_sprite_sheet" renderer. It holds the object memory manager that its renderers use */
class GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP COgreNextSpriteSheetRendererFactory : public Ogre::ParticleSystemRendererFactory
{
    public:

    COgreNextSpriteSheetRendererFactory( void );

    virtual ~COgreNextSpriteSheetRendererFactory() GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::ParticleSystemRenderer* createInstance( const Ogre::String& name ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void destroyInstance( Ogre::ParticleSystemRenderer* renderer ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextSpriteSheetRendererFactory( const COgreNextSpriteSheetRendererFactory& src );              /**< not implemented */
    COgreNextSpriteSheetRendererFactory& operator=( const COgreNextSpriteSheetRendererFactory& src );   /**< not implemented */

    private:

    Ogre::ObjectMemoryManager* m_memoryManager;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERERFACTORY_H ? */
