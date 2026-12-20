/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#include <Ogre.h>
#include <OgreException.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorWorkspace.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#include "guidriverOgreNext_COgreNextGuiPassProvider.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H ? */

#include "guidriverOgreNext_COgreNextGuiOverlayWorkspace.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGuiOverlayWorkspace::COgreNextGuiOverlayWorkspace( void )
    : m_target( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_clearsPicture( true )
    , m_clearsToTransparent( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGuiOverlayWorkspace::~COgreNextGuiOverlayWorkspace()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorWorkspace*
COgreNextGuiOverlayWorkspace::GetWorkspace( void ) const
{GUCEF_TRACE;

    return m_workspace;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiOverlayWorkspace::Create( Ogre::TextureGpu* target )
{GUCEF_TRACE;

    Destroy();
    m_target = target;
    return AddWorkspace();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiOverlayWorkspace::AddWorkspace( void )
{GUCEF_TRACE;

    COgreNextGuiPassProvider* provider = COgreNextGuiPassProvider::GetInstance();
    if ( GUCEF_NULL == provider || GUCEF_NULL == m_target )
        return false;

    try
    {
        Ogre::CompositorManager2* manager = provider->GetCompositorManager();
        m_workspace = manager->addWorkspace( provider->GetOverlaySceneManager(), m_target, provider->GetOverlayCamera(),
                                             COgreNextGuiPassProvider::OverlayWorkspaceName.C_String(), true, -1, GUCEF_NULL,
                                             GUCEF_NULL, Ogre::Vector4::ZERO, 0x00, 0xFF );
        SetClearsPicture( m_clearsPicture );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGuiOverlayWorkspace: The overlay workspace could not be made: " << e.getFullDescription() );
    }
    m_workspace = GUCEF_NULL;
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiOverlayWorkspace::Destroy( void )
{GUCEF_TRACE;

    COgreNextGuiPassProvider* provider = COgreNextGuiPassProvider::GetInstance();
    if ( GUCEF_NULL != m_workspace && GUCEF_NULL != provider )
    {
        try
        {
            provider->GetCompositorManager()->removeWorkspace( m_workspace );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGuiOverlayWorkspace: The overlay workspace could not be removed: " << e.getFullDescription() );
        }
    }
    m_workspace = GUCEF_NULL;
    m_target = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiOverlayWorkspace::KeepLast( void )
{GUCEF_TRACE;

    COgreNextGuiPassProvider* provider = COgreNextGuiPassProvider::GetInstance();
    if ( GUCEF_NULL == m_workspace || GUCEF_NULL == provider )
        return false;
    if ( !provider->GetCompositorManager()->hasWorkspaceBehind( m_workspace ) )
        return false;

    // the workspaces that came after this one are updated after it: it is made again, which puts it at the end
    const bool enabled = m_workspace->getEnabled();
    try
    {
        provider->GetCompositorManager()->removeWorkspace( m_workspace );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGuiOverlayWorkspace: The overlay workspace could not be removed: " << e.getFullDescription() );
    }
    m_workspace = GUCEF_NULL;
    if ( !AddWorkspace() )
        return false;
    m_workspace->setEnabled( enabled );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiOverlayWorkspace::SetClearsPicture( bool clearsPicture )
{GUCEF_TRACE;

    m_clearsPicture = clearsPicture;
    if ( GUCEF_NULL != m_workspace )
    {
        UInt8 mask = COgreNextGuiPassProvider::ExecutionMaskClearStencil;
        if ( clearsPicture )
            mask |= m_clearsToTransparent ? COgreNextGuiPassProvider::ExecutionMaskClearTransparent : COgreNextGuiPassProvider::ExecutionMaskClearPicture;
        m_workspace->setExecutionMask( mask );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiOverlayWorkspace::GetClearsPicture( void ) const
{GUCEF_TRACE;

    return m_clearsPicture;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiOverlayWorkspace::SetClearsToTransparent( bool clearsToTransparent )
{GUCEF_TRACE;

    m_clearsToTransparent = clearsToTransparent;
    SetClearsPicture( m_clearsPicture );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiOverlayWorkspace::GetClearsToTransparent( void ) const
{GUCEF_TRACE;

    return m_clearsToTransparent;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
