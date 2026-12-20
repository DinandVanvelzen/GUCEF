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

#include <algorithm>

#include <Ogre.h>
#include <OgreException.h>
#include <OgreRenderPassDescriptor.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorNodeDef.h>
#include <Compositor/OgreCompositorWorkspaceDef.h>
#include <Compositor/OgreCompositorWorkspace.h>
#include <Compositor/Pass/PassClear/OgreCompositorPassClearDef.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASS_H
#include "guidriverOgreNext_COgreNextGuiPass.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASS_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASS_H ? */

#include "guidriverOgreNext_COgreNextGuiPassProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextGuiPassProvider::CustomIdName = "gucef_gui";
const CORE::CString COgreNextGuiPassProvider::OverlayNodeName = "GucefGuiOverlayNode";
const CORE::CString COgreNextGuiPassProvider::OverlayWorkspaceName = "GucefGuiOverlayWorkspace";
const UInt8 COgreNextGuiPassProvider::ExecutionMaskClearPicture;
const UInt8 COgreNextGuiPassProvider::ExecutionMaskClearStencil;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The provider of the process, made by the first Acquire() and destroyed by the last Release() */
COgreNextGuiPassProvider* g_instance = GUCEF_NULL;

/** Name of the scene manager that the overlay workspaces share */
const char* const OverlaySceneManagerName = "GucefGuiOverlaySceneManager";

/** Orders the overlays: lower first. The sort is stable, so equal orders stay in the order of registration */
class COverlayOrderLess
{
    public:

    bool operator()( const CIOgreNextWindowOverlay* a, const CIOgreNextWindowOverlay* b ) const
    {
        return a->GetOverlayOrder() < b->GetOverlayOrder();
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Ogre::IdString
COgreNextGuiPassProvider::GetCustomId( void )
{GUCEF_TRACE;

    return Ogre::IdString( CustomIdName.C_String() );
}

/*-------------------------------------------------------------------------*/

COgreNextGuiPassProvider::COgreNextGuiPassProvider( Ogre::CompositorManager2* manager )
    : Ogre::CompositorPassProvider()
    , m_manager( manager )
    , m_chained( GUCEF_NULL )
    , m_root( GUCEF_NULL )
    , m_overlaySceneManager( GUCEF_NULL )
    , m_overlayCamera( GUCEF_NULL )
    , m_registrations()
    , m_externalPassTargets()
    , m_captureTarget( GUCEF_NULL )
    , m_soleOverlayTarget( GUCEF_NULL )
    , m_soleOverlay( GUCEF_NULL )
    , m_users( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGuiPassProvider::~COgreNextGuiPassProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGuiPassProvider*
COgreNextGuiPassProvider::GetInstance( void )
{GUCEF_TRACE;

    return g_instance;
}

/*-------------------------------------------------------------------------*/

COgreNextGuiPassProvider*
COgreNextGuiPassProvider::Acquire( Ogre::Root& root )
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_instance )
    {
        ++g_instance->m_users;
        return g_instance;
    }

    Ogre::CompositorManager2* manager = root.getCompositorManager2();
    if ( GUCEF_NULL == manager )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGuiPassProvider: The Root has no compositor manager: the GUI pass is not available" );
        return GUCEF_NULL;
    }

    COgreNextGuiPassProvider* provider = new COgreNextGuiPassProvider( manager );
    provider->m_root = &root;

    // a provider of the application that is there already gets the custom ids that are not ours
    Ogre::CompositorPassProvider* existing = manager->getCompositorPassProvider();
    if ( GUCEF_NULL != existing )
    {
        provider->m_chained = existing;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGuiPassProvider: The compositor pass provider of the application is kept as the chained provider" );
    }
    manager->setCompositorPassProvider( provider );
    g_instance = provider;

    if ( !provider->MakeOverlayInfrastructure( root ) )
    {
        provider->DestroyOverlayInfrastructure();
        manager->setCompositorPassProvider( provider->m_chained );
        g_instance = GUCEF_NULL;
        delete provider;
        return GUCEF_NULL;
    }
    return provider;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
        return;
    if ( g_instance->m_users > 1 )
    {
        --g_instance->m_users;
        return;
    }

    COgreNextGuiPassProvider* provider = g_instance;
    g_instance = GUCEF_NULL;

    // the Root may be gone already, with everything that was made in it
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() && Ogre::Root::getSingletonPtr() == provider->m_root )
    {
        provider->DestroyOverlayInfrastructure();
        if ( provider->m_manager->getCompositorPassProvider() == provider )
            provider->m_manager->setCompositorPassProvider( provider->m_chained );
    }
    delete provider;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiPassProvider::MakeOverlayInfrastructure( Ogre::Root& root )
{GUCEF_TRACE;

    try
    {
        // the overlay workspaces need a scene manager and a camera; nothing is rendered with them
        m_overlaySceneManager = root.createSceneManager( Ogre::ST_GENERIC, 0, OverlaySceneManagerName );
        m_overlayCamera = m_overlaySceneManager->createCamera( OverlaySceneManagerName );

        // node: the window texture comes in; a pass clears the picture for windows without a workspace of the
        // application, another one clears it to transparent black for the picture of an overlay alone, a pass clears the
        // stencil so that the GUI stencil mask starts from 0, and the GUI pass draws over what is there
        Ogre::CompositorNodeDef* nodeDef = m_manager->addNodeDefinition( OverlayNodeName.C_String() );
        nodeDef->addTextureSourceName( "WindowRT", 0, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
        nodeDef->setNumTargetPass( 1 );
        Ogre::CompositorTargetDef* targetDef = nodeDef->addTargetPass( "WindowRT" );
        targetDef->setNumPasses( 4 );

        Ogre::CompositorPassClearDef* clearPicture = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
        clearPicture->setAllClearColours( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 1.0f ) );
        clearPicture->setBuffersToClear( Ogre::RenderPassDescriptor::Colour0 | Ogre::RenderPassDescriptor::Depth );
        clearPicture->mExecutionMask = ExecutionMaskClearPicture;

        Ogre::CompositorPassClearDef* clearTransparent = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
        clearTransparent->setAllClearColours( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ) );
        clearTransparent->setBuffersToClear( Ogre::RenderPassDescriptor::Colour0 | Ogre::RenderPassDescriptor::Depth );
        clearTransparent->mExecutionMask = ExecutionMaskClearTransparent;

        Ogre::CompositorPassClearDef* clearStencil = static_cast< Ogre::CompositorPassClearDef* >( targetDef->addPass( Ogre::PASS_CLEAR ) );
        clearStencil->setBuffersToClear( Ogre::RenderPassDescriptor::Stencil );
        clearStencil->mClearStencil = 0;
        clearStencil->mExecutionMask = ExecutionMaskClearPicture | ExecutionMaskClearTransparent | ExecutionMaskClearStencil;

        targetDef->addPass( Ogre::PASS_CUSTOM, GetCustomId() );

        Ogre::CompositorWorkspaceDef* workspaceDef = m_manager->addWorkspaceDefinition( OverlayWorkspaceName.C_String() );
        workspaceDef->connectExternal( 0, nodeDef->getName(), 0 );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGuiPassProvider: The overlay workspace definitions could not be made: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::DestroyOverlayInfrastructure( void )
{GUCEF_TRACE;

    try
    {
        if ( m_manager->hasWorkspaceDefinition( OverlayWorkspaceName.C_String() ) )
            m_manager->removeWorkspaceDefinition( OverlayWorkspaceName.C_String() );
        if ( m_manager->hasNodeDefinition( OverlayNodeName.C_String() ) )
            m_manager->removeNodeDefinition( OverlayNodeName.C_String() );
        if ( GUCEF_NULL != m_overlaySceneManager )
        {
            if ( GUCEF_NULL != m_overlayCamera )
                m_overlaySceneManager->destroyCamera( m_overlayCamera );
            m_root->destroySceneManager( m_overlaySceneManager );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextGuiPassProvider: The overlay workspace definitions could not be removed: " << e.getFullDescription() );
    }
    m_overlayCamera = GUCEF_NULL;
    m_overlaySceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreNextGuiPassDef*
COgreNextGuiPassProvider::AddGuiPass( Ogre::CompositorTargetDef& targetDef )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
        return GUCEF_NULL;
    return static_cast< COgreNextGuiPassDef* >( targetDef.addPass( Ogre::PASS_CUSTOM, GetCustomId() ) );
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorPassDef*
COgreNextGuiPassProvider::addPassDef( Ogre::CompositorPassType passType          ,
                                      Ogre::IdString customId                    ,
                                      Ogre::CompositorTargetDef* parentTargetDef ,
                                      Ogre::CompositorNodeDef* parentNodeDef     )
{GUCEF_TRACE;

    if ( Ogre::PASS_CUSTOM == passType && GetCustomId() == customId )
    {
        const bool isOverlayNode = GUCEF_NULL != parentNodeDef && Ogre::IdString( OverlayNodeName.C_String() ) == parentNodeDef->getName();
        return OGRE_NEW COgreNextGuiPassDef( parentTargetDef, isOverlayNode );
    }
    if ( GUCEF_NULL != m_chained )
        return m_chained->addPassDef( passType, customId, parentTargetDef, parentNodeDef );

    OGRE_EXCEPT( Ogre::Exception::ERR_ITEM_NOT_FOUND, "COgreNextGuiPassProvider: unknown custom pass id", "COgreNextGuiPassProvider::addPassDef" );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorPass*
COgreNextGuiPassProvider::addPass( const Ogre::CompositorPassDef* definition ,
                                   Ogre::Camera* defaultCamera               ,
                                   Ogre::CompositorNode* parentNode          ,
                                   const Ogre::RenderTargetViewDef* rtvDef   ,
                                   Ogre::SceneManager* sceneManager          )
{GUCEF_TRACE;

    const COgreNextGuiPassDef* guiDefinition = dynamic_cast< const COgreNextGuiPassDef* >( definition );
    if ( GUCEF_NULL != guiDefinition )
        return OGRE_NEW COgreNextGuiPass( guiDefinition, parentNode, rtvDef );
    if ( GUCEF_NULL != m_chained )
        return m_chained->addPass( definition, defaultCamera, parentNode, rtvDef, sceneManager );

    OGRE_EXCEPT( Ogre::Exception::ERR_ITEM_NOT_FOUND, "COgreNextGuiPassProvider: the definition is not a GUI pass definition", "COgreNextGuiPassProvider::addPass" );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorPassProvider*
COgreNextGuiPassProvider::GetChained( void ) const
{GUCEF_TRACE;

    return m_chained;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::SetChained( Ogre::CompositorPassProvider* chained )
{GUCEF_TRACE;

    // a provider that chains to itself would never end
    m_chained = chained != this ? chained : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiPassProvider::IsInstalled( void ) const
{GUCEF_TRACE;

    return m_manager->getCompositorPassProvider() == this;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::RegisterOverlay( const Ogre::TextureGpu* target, CIOgreNextWindowOverlay* overlay )
{GUCEF_TRACE;

    if ( GUCEF_NULL == target || GUCEF_NULL == overlay )
        return;
    for ( size_t i=0; i<m_registrations.size(); ++i )
    {
        if ( m_registrations[ i ].overlay == overlay )
            return;
    }
    COverlayRegistration registration;
    registration.target = target;
    registration.overlay = overlay;
    m_registrations.push_back( registration );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::UnregisterOverlay( CIOgreNextWindowOverlay* overlay )
{GUCEF_TRACE;

    for ( TOverlayRegistrationVector::iterator i=m_registrations.begin(); i!=m_registrations.end(); ++i )
    {
        if ( (*i).overlay == overlay )
        {
            m_registrations.erase( i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::UnregisterOverlaysOfTarget( const Ogre::TextureGpu* target )
{GUCEF_TRACE;

    for ( TOverlayRegistrationVector::iterator i=m_registrations.begin(); i!=m_registrations.end(); )
    {
        if ( (*i).target == target )
            i = m_registrations.erase( i );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::GetOverlays( const Ogre::TextureGpu* target, TOverlayVector& overlays ) const
{GUCEF_TRACE;

    if ( HasSoleOverlay( target ) )
    {
        overlays.push_back( m_soleOverlay );
        return;
    }
    const size_t first = overlays.size();
    for ( size_t i=0; i<m_registrations.size(); ++i )
    {
        if ( m_registrations[ i ].target == target )
            overlays.push_back( m_registrations[ i ].overlay );
    }
    std::stable_sort( overlays.begin() + first, overlays.end(), COverlayOrderLess() );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiPassProvider::GetOverlayCount( const Ogre::TextureGpu* target ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_registrations.size(); ++i )
    {
        if ( m_registrations[ i ].target == target )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::NotifyExternalPassMade( const Ogre::TextureGpu* target )
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_instance )
        g_instance->m_externalPassTargets.push_back( target );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::NotifyExternalPassDestroyed( const Ogre::TextureGpu* target )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
        return;
    TTargetVector& targets = g_instance->m_externalPassTargets;
    TTargetVector::iterator found = std::find( targets.begin(), targets.end(), target );
    if ( found != targets.end() )
        targets.erase( found );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiPassProvider::HasExternalPass( const Ogre::TextureGpu* target ) const
{GUCEF_TRACE;

    return std::find( m_externalPassTargets.begin(), m_externalPassTargets.end(), target ) != m_externalPassTargets.end();
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::SetCaptureTarget( const Ogre::TextureGpu* target )
{GUCEF_TRACE;

    m_captureTarget = target;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiPassProvider::IsCaptureTarget( const Ogre::TextureGpu* target ) const
{GUCEF_TRACE;

    return GUCEF_NULL != target && m_captureTarget == target;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPassProvider::SetSoleOverlay( const Ogre::TextureGpu* target, CIOgreNextWindowOverlay* overlay )
{GUCEF_TRACE;

    m_soleOverlayTarget = target;
    m_soleOverlay = overlay;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiPassProvider::HasSoleOverlay( const Ogre::TextureGpu* target ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_soleOverlay && m_soleOverlayTarget == target;
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorManager2*
COgreNextGuiPassProvider::GetCompositorManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager*
COgreNextGuiPassProvider::GetOverlaySceneManager( void ) const
{GUCEF_TRACE;

    return m_overlaySceneManager;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
COgreNextGuiPassProvider::GetOverlayCamera( void ) const
{GUCEF_TRACE;

    return m_overlayCamera;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
