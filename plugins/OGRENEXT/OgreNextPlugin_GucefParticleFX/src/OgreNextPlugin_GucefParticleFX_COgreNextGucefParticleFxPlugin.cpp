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

#include "OgreRoot.h"
#include "OgreAbiUtils.h"
#include "OgreParticleSystemManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextRibbonRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERERFACTORY_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextRibbonRendererFactory.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERERFACTORY_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERERFACTORY_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextTrailRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERERFACTORY_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextTrailRendererFactory.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERERFACTORY_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERERFACTORY_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERERFACTORY_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextSpriteSheetRendererFactory.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERERFACTORY_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTSPRITESHEETRENDERERFACTORY_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERERFACTORY_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextMeshRendererFactory.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERERFACTORY_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERERFACTORY_H ? */

#include "OgreNextPlugin_GucefParticleFX_COgreNextGucefParticleFxPlugin.h"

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

COgreNextGucefParticleFxPlugin::COgreNextGucefParticleFxPlugin( void )
    : Ogre::Plugin()
    , m_affectorFactories()
    , m_ribbonFactory( GUCEF_NULL )
    , m_trailFactory( GUCEF_NULL )
    , m_spriteSheetFactory( GUCEF_NULL )
    , m_meshFactory( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGucefParticleFxPlugin::~COgreNextGucefParticleFxPlugin()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextGucefParticleFxPlugin::getName( void ) const
{GUCEF_TRACE;

    static const Ogre::String name = "GucefParticleFX";
    return name;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefParticleFxPlugin::install( const Ogre::NameValuePairList* /* options */ )
{GUCEF_TRACE;

    if ( !m_affectorFactories.empty() )
        return;

    m_affectorFactories.push_back( OGRE_NEW CTParticleAffectorFactory< CColourCurveAffector >( "GucefColourCurve" ) );
    m_affectorFactories.push_back( OGRE_NEW CTParticleAffectorFactory< CSizeCurveAffector >( "GucefSizeCurve" ) );
    m_affectorFactories.push_back( OGRE_NEW CTParticleAffectorFactory< CDragAffector >( "GucefDrag" ) );
    m_affectorFactories.push_back( OGRE_NEW CTParticleAffectorFactory< CVortexAffector >( "GucefVortex" ) );
    m_affectorFactories.push_back( OGRE_NEW CTParticleAffectorFactory< CWindAffector >( "GucefWind" ) );
    m_affectorFactories.push_back( OGRE_NEW CTParticleAffectorFactory< COrbitAffector >( "GucefOrbit" ) );
    Ogre::ParticleSystemManager& manager = Ogre::ParticleSystemManager::getSingleton();
    for ( size_t i=0; i<m_affectorFactories.size(); ++i )
        manager.addAffectorFactory( m_affectorFactories[ i ] );
    m_ribbonFactory = OGRE_NEW COgreNextRibbonRendererFactory();
    manager.addRendererFactory( m_ribbonFactory );
    m_trailFactory = OGRE_NEW COgreNextTrailRendererFactory();
    manager.addRendererFactory( m_trailFactory );
    m_spriteSheetFactory = OGRE_NEW COgreNextSpriteSheetRendererFactory();
    manager.addRendererFactory( m_spriteSheetFactory );
    m_meshFactory = OGRE_NEW COgreNextMeshRendererFactory();
    manager.addRendererFactory( m_meshFactory );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextPlugin_GucefParticleFX: registered the affectors GucefColourCurve, GucefSizeCurve, GucefDrag, GucefVortex, GucefWind and GucefOrbit and the renderers gucef_ribbon, gucef_trail, gucef_sprite_sheet and gucef_mesh" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefParticleFxPlugin::initialise( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefParticleFxPlugin::shutdown( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefParticleFxPlugin::uninstall( void )
{GUCEF_TRACE;

    // the manager is gone when the Root is being destroyed, otherwise it takes the factories and what they made out
    Ogre::ParticleSystemManager* manager = Ogre::ParticleSystemManager::getSingletonPtr();
    if ( GUCEF_NULL != manager && !m_affectorFactories.empty() )
    {
        for ( size_t i=0; i<m_affectorFactories.size(); ++i )
            manager->removeAffectorFactory( m_affectorFactories[ i ] );
        manager->removeRendererFactory( m_ribbonFactory );
        manager->removeRendererFactory( m_trailFactory );
        manager->removeRendererFactory( m_spriteSheetFactory );
        manager->removeRendererFactory( m_meshFactory );
    }
    for ( size_t i=0; i<m_affectorFactories.size(); ++i )
        OGRE_DELETE m_affectorFactories[ i ];
    m_affectorFactories.clear();
    OGRE_DELETE m_ribbonFactory;
    m_ribbonFactory = GUCEF_NULL;
    OGRE_DELETE m_trailFactory;
    m_trailFactory = GUCEF_NULL;
    OGRE_DELETE m_spriteSheetFactory;
    m_spriteSheetFactory = GUCEF_NULL;
    OGRE_DELETE m_meshFactory;
    m_meshFactory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefParticleFxPlugin::getAbiCookie( Ogre::AbiCookie& outAbiCookie )
{GUCEF_TRACE;

    outAbiCookie = Ogre::generateAbiCookie();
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
