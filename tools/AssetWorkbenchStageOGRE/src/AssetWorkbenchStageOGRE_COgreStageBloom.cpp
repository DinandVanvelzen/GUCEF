/*
 *  pluginglueOGRE: The sub render state of the per instance record of a mesh particle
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

#include <math.h>

#include "OgreTexture.h"
#include "OgreCompositorManager.h"
#include "OgreCompositorChain.h"
#include "OgreCompositorInstance.h"
#include "OgreViewport.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H
#include "AssetWorkbenchStageOGRE_COgreStageBloom.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool g_isDefaultEnabled = false;
Float32 g_defaultExposureEv = 0.0f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void COgreStageBloom::SetDefaultEnabled( bool enabled ) { g_isDefaultEnabled = enabled; }
bool COgreStageBloom::IsDefaultEnabled( void ) { return g_isDefaultEnabled; }
void COgreStageBloom::SetDefaultExposureEv( Float32 ev ) { g_defaultExposureEv = ev; }
Float32 COgreStageBloom::GetDefaultExposureEv( void ) { return g_defaultExposureEv; }

/*-------------------------------------------------------------------------*/

COgreStageBloom::COgreStageBloom( void )
    : m_isEnabled( g_isDefaultEnabled )
    , m_isWarned( false )
    , m_exposureEv( g_defaultExposureEv )
    , m_settings()
    , m_listeners()
{GUCEF_TRACE;

    m_settings.bloomIntensity = 0.675f;
    m_settings.bloomThreshold = 1.0f;
    m_settings.bloomScatter = 0.7f;
}

/*-------------------------------------------------------------------------*/

COgreStageBloom::~COgreStageBloom()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void COgreStageBloom::SetEnabled( bool enabled ) { m_isEnabled = enabled; }
bool COgreStageBloom::IsEnabled( void ) const { return m_isEnabled; }
void COgreStageBloom::SetExposureEv( Float32 ev ) { m_exposureEv = ev; }
Float32 COgreStageBloom::GetExposureEv( void ) const { return m_exposureEv; }

/*-------------------------------------------------------------------------*/

void
COgreStageBloom::SetSettings( const GUCEF::PLUGINGLUE::OGRE::CLookSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

const GUCEF::PLUGINGLUE::OGRE::CLookSettings&
COgreStageBloom::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageBloom::Attach( Ogre::Viewport* viewport )
{GUCEF_TRACE;

    if ( !m_isEnabled || GUCEF_NULL == viewport || GUCEF_NULL == Ogre::CompositorManager::getSingletonPtr() )
        return false;
    Ogre::CompositorManager& compositors = Ogre::CompositorManager::getSingleton();
    try
    {
        if ( !compositors.getByName( GUCEF::PLUGINGLUE::OGRE::CSceneLookBloom::GetCompositorName() ) )
            throw Ogre::Exception( Ogre::Exception::ERR_ITEM_NOT_FOUND, "the compositor is not known", "COgreStageBloom::Attach" );
        Ogre::CompositorInstance* instance = compositors.addCompositor( viewport, GUCEF::PLUGINGLUE::OGRE::CSceneLookBloom::GetCompositorName() );
        if ( GUCEF_NULL == instance || GUCEF_NULL == instance->getTechnique() )
            throw Ogre::Exception( Ogre::Exception::ERR_NOT_IMPLEMENTED, "the render system does not support the float targets", "COgreStageBloom::Attach" );
        instance->setEnabled( true );
        GUCEF::PLUGINGLUE::OGRE::CSceneLookBloom* listener = GUCEF_NEW GUCEF::PLUGINGLUE::OGRE::CSceneLookBloom();
        m_listeners.push_back( listener );
        listener->SetExposure( (Float32) ::pow( 2.0, (double) m_exposureEv ) );
        listener->Attach( instance, &m_settings );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        if ( !m_isWarned )
        {
            m_isWarned = true;
            GUCEF_WARNING_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "COgreStageBloom: The bloom is not in the chain of the viewport: " << e.getDescription() );
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreStageBloom::Release( void )
{GUCEF_TRACE;

    // the compositor instances went with the viewports: the listeners are only released
    for ( TListenerVector::iterator i = m_listeners.begin(); i != m_listeners.end(); ++i )
        GUCEF_DELETE *i;
    m_listeners.clear();
}

/*-------------------------------------------------------------------------*/

size_t
COgreStageBloom::GetAttachedCount( void ) const
{GUCEF_TRACE;

    return m_listeners.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
