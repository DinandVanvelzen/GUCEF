/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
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

#include "OgreRenderSystem.h"
#include "OgreCommon.h"
#include "Compositor/OgreCompositorNode.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreNextTest_CGuiPass.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CGuiPass::CGuiPass( const CGuiPassDef* definition, Ogre::CompositorNode* parentNode, const Ogre::RenderTargetViewDef* rtv )
    : Ogre::CompositorPass( definition, parentNode )
    , m_definition( definition )
{GUCEF_TRACE;

    initialize( rtv );
}

/*-------------------------------------------------------------------------*/

CGuiPass::~CGuiPass()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGuiPass::analyzeBarriers( const bool bClearBarriers )
{GUCEF_TRACE;

    Ogre::CompositorPass::analyzeBarriers( bClearBarriers );

    // textures that the material samples must be in the texture layout when the pass draws
    CGuiMaterial* material = m_definition->GetMaterial();
    for ( GUCEF::UInt32 i=0; i<CGuiMaterial::NumTextures; ++i )
    {
        Ogre::TextureGpu* texture = material->GetTexture( i );
        if ( GUCEF_NULL != texture )
            resolveTransition( texture, Ogre::ResourceLayout::Texture, Ogre::ResourceAccess::Read, Ogre::c_allGraphicStagesMask );
    }
}

/*-------------------------------------------------------------------------*/

void
CGuiPass::execute( const Ogre::Camera* lodCamera )
{GUCEF_TRACE;

    // execute a limited number of times?
    if ( mNumPassesLeft != std::numeric_limits< GUCEF::UInt32 >::max() )
    {
        if ( 0 == mNumPassesLeft )
            return;
        --mNumPassesLeft;
    }

    profilingBegin();
    notifyPassEarlyPreExecuteListeners();

    CGuiMaterial* material = m_definition->GetMaterial();
    Ogre::RenderSystem* renderSystem = mParentNode->getRenderSystem();

    // the geometry of the frame goes into the buffers of the frame before the pass starts
    material->UploadFrame( m_definition->GetCommands(), m_definition->GetNumCommands() );

    analyzeBarriers();
    executeResourceTransitions();
    setRenderPassDescToCurrent();
    notifyPassPreExecuteListeners();
    renderSystem->executeRenderPassDescriptorDelayedActions();

    material->BeginDrawing();
    const SGuiDrawCommand* commands = m_definition->GetCommands();
    for ( GUCEF::UInt32 i=0; i<m_definition->GetNumCommands(); ++i )
        material->Draw( i, commands[ i ] );
    material->EndDrawing();

    notifyPassPosExecuteListeners();
    profilingEnd();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/
