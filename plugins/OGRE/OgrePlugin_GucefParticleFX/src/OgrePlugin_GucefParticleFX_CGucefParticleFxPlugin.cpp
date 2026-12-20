/*
 *  OgrePlugin_GucefParticleFX: Ogre plugin with the particle affectors of GUCEF: curves over the age, forces and sprite sheets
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

#include "Ogre.h"
#include "OgreParticleSystemManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CRIBBONRENDERER_H
#include "OgrePlugin_GucefParticleFX_CRibbonRenderer.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CRIBBONRENDERER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CRIBBONRENDERER_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H
#include "OgrePlugin_GucefParticleFX_CSpriteSheetAffector.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETAFFECTOR_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H
#include "OgrePlugin_GucefParticleFX_CMeshParticleRendererFactory.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERERFACTORY_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTRAILRENDERER_H
#include "OgrePlugin_GucefParticleFX_CTrailRenderer.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTRAILRENDERER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTRAILRENDERER_H ? */

#include "OgrePlugin_GucefParticleFX_CGucefParticleFxPlugin.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGucefParticleFxPlugin::CGucefParticleFxPlugin( void )
    : Ogre::Plugin()
    , m_factories()
    , m_ribbonFactory( GUCEF_NULL )
    , m_trailFactory( GUCEF_NULL )
    , m_meshFactory( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGucefParticleFxPlugin::~CGucefParticleFxPlugin()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGucefParticleFxPlugin::getName( void ) const
{GUCEF_TRACE;

    static const Ogre::String name = "GucefParticleFX";
    return name;
}

/*-------------------------------------------------------------------------*/

void
CGucefParticleFxPlugin::install( void )
{GUCEF_TRACE;

    m_factories.push_back( OGRE_NEW CTParticleAffectorFactory< CColourCurveAffector >( "GucefColourCurve" ) );
    m_factories.push_back( OGRE_NEW CTParticleAffectorFactory< CSizeCurveAffector >( "GucefSizeCurve" ) );
    m_factories.push_back( OGRE_NEW CTParticleAffectorFactory< CDragAffector >( "GucefDrag" ) );
    m_factories.push_back( OGRE_NEW CTParticleAffectorFactory< CVortexAffector >( "GucefVortex" ) );
    m_factories.push_back( OGRE_NEW CTParticleAffectorFactory< CWindAffector >( "GucefWind" ) );
    m_factories.push_back( OGRE_NEW CTParticleAffectorFactory< COrbitAffector >( "GucefOrbit" ) );
    m_factories.push_back( OGRE_NEW CTParticleAffectorFactory< CSpriteSheetAffector >( "GucefSpriteSheet" ) );
    Ogre::ParticleSystemManager& manager = Ogre::ParticleSystemManager::getSingleton();
    for ( size_t i=0; i<m_factories.size(); ++i )
        manager.addAffectorFactory( m_factories[ i ] );
    m_ribbonFactory = OGRE_NEW CRibbonRendererFactory();
    manager.addRendererFactory( m_ribbonFactory );
    m_trailFactory = OGRE_NEW CTrailRendererFactory();
    manager.addRendererFactory( m_trailFactory );
    m_meshFactory = OGRE_NEW CMeshParticleRendererFactory();
    manager.addRendererFactory( m_meshFactory );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "OgrePlugin_GucefParticleFX: registered the affectors GucefColourCurve, GucefSizeCurve, GucefDrag, GucefVortex, GucefWind, GucefOrbit and GucefSpriteSheet and the renderers gucef_ribbon, gucef_trail and gucef_mesh" );
}

/*-------------------------------------------------------------------------*/

void
CGucefParticleFxPlugin::initialise( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGucefParticleFxPlugin::shutdown( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGucefParticleFxPlugin::uninstall( void )
{GUCEF_TRACE;

    // the manager is gone when the Root is being destroyed, otherwise it takes the factories and what they made out
    Ogre::ParticleSystemManager* manager = Ogre::ParticleSystemManager::getSingletonPtr();
    if ( GUCEF_NULL != manager && !m_factories.empty() )
    {
        for ( size_t i=0; i<m_factories.size(); ++i )
            manager->removeAffectorFactory( m_factories[ i ] );
        manager->removeRendererFactory( m_ribbonFactory );
        manager->removeRendererFactory( m_trailFactory );
        manager->removeRendererFactory( m_meshFactory );
    }
    for ( size_t i=0; i<m_factories.size(); ++i )
        OGRE_DELETE m_factories[ i ];
    m_factories.clear();
    OGRE_DELETE m_ribbonFactory;
    m_ribbonFactory = GUCEF_NULL;
    OGRE_DELETE m_trailFactory;
    m_trailFactory = GUCEF_NULL;
    OGRE_DELETE m_meshFactory;
    m_meshFactory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
