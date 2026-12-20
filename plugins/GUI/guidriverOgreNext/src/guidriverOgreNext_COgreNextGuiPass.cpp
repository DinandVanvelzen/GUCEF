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

#include <limits>

#include <OgreRenderSystem.h>
#include <OgreTextureGpu.h>
#include <OgreRenderPassDescriptor.h>
#include <Compositor/OgreCompositorNode.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#include "guidriverOgreNext_COgreNextGuiPassProvider.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIPASSPROVIDER_H ? */

#include "guidriverOgreNext_COgreNextGuiPass.h"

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

COgreNextGuiPass::COgreNextGuiPass( const COgreNextGuiPassDef* definition ,
                                    Ogre::CompositorNode* parentNode      ,
                                    const Ogre::RenderTargetViewDef* rtv  )
    : Ogre::CompositorPass( definition, parentNode )
    , m_definition( definition )
    , m_target( GUCEF_NULL )
    , m_madeExternalPass( false )
    , m_drawContext()
    , m_overlays()
    , m_sampledTextures()
{GUCEF_TRACE;

    initialize( rtv );

    m_target = mRenderPassDesc->mColour[ 0 ].texture;
    if ( GUCEF_NULL == m_target )
        m_target = mAnyTargetTexture;

    // a pass of an application: the window context draws no overlay workspace for the same window
    if ( !m_definition->IsOverlayWorkspacePass() )
    {
        m_madeExternalPass = true;
        COgreNextGuiPassProvider::NotifyExternalPassMade( m_target );
    }
}

/*-------------------------------------------------------------------------*/

COgreNextGuiPass::~COgreNextGuiPass()
{GUCEF_TRACE;

    if ( m_madeExternalPass )
        COgreNextGuiPassProvider::NotifyExternalPassDestroyed( m_target );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextGuiPass::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPass::analyzeBarriers( const bool bClearBarriers )
{GUCEF_TRACE;

    Ogre::CompositorPass::analyzeBarriers( bClearBarriers );

    // render textures that the overlays sample must be in the texture layout when the pass draws
    for ( size_t i=0; i<m_sampledTextures.size(); ++i )
    {
        if ( GUCEF_NULL != m_sampledTextures[ i ] )
            resolveTransition( m_sampledTextures[ i ], Ogre::ResourceLayout::Texture, Ogre::ResourceAccess::Read, Ogre::c_allGraphicStagesMask );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiPass::execute( const Ogre::Camera* lodCamera )
{GUCEF_TRACE;

    // execute a limited number of times?
    if ( mNumPassesLeft != std::numeric_limits< UInt32 >::max() )
    {
        if ( 0 == mNumPassesLeft )
            return;
        --mNumPassesLeft;
    }

    profilingBegin();
    notifyPassEarlyPreExecuteListeners();

    // the overlays of the window and what they sample
    m_overlays.clear();
    m_sampledTextures.clear();
    COgreNextGuiPassProvider* provider = COgreNextGuiPassProvider::GetInstance();
    if ( GUCEF_NULL != provider )
        provider->GetOverlays( m_target, m_overlays );
    for ( size_t i=0; i<m_overlays.size(); ++i )
        m_overlays[ i ]->GetSampledRenderTextures( m_sampledTextures );

    Ogre::RenderSystem* renderSystem = mParentNode->getRenderSystem();
    analyzeBarriers();
    executeResourceTransitions();
    setRenderPassDescToCurrent();
    notifyPassPreExecuteListeners();
    renderSystem->executeRenderPassDescriptorDelayedActions();

    if ( !m_overlays.empty() )
    {
        m_drawContext.Update( renderSystem, m_target, mRenderPassDesc, GUCEF_NULL != provider && provider->IsCaptureTarget( m_target ),
                              GUCEF_NULL != provider && provider->HasSoleOverlay( m_target ) );
        for ( size_t i=0; i<m_overlays.size(); ++i )
            m_overlays[ i ]->RenderOverlay( m_drawContext );
    }

    notifyPassPosExecuteListeners();
    profilingEnd();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
