/*
 *  AssetWorkbenchStageOGRENEXT: the debug overlay of the stage of the cook target ogrenext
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

#include <OgreMovableObject.h>
#include <OgreManualObject2.h>

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageDebugOverlay.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageDebugOverlay::COgreNextStageDebugOverlay( CIWorkbenchStage& stage )
    : CIStageDebugOverlay()
    , m_stage( stage )
    , m_renderer()
    , m_kind( STAGEVISIBILITY_OVERLAY )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageDebugOverlay::~COgreNextStageDebugOverlay()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageDebugOverlay::Initialize( Ogre::SceneManager* sceneManager, Ogre::SceneNode* parentNode )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    // the surface of the stage encodes what the shaders write
    m_renderer.SetLinearLight( true );
    return m_renderer.Initialize( sceneManager, parentNode );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDebugOverlay::Shutdown( void )
{GUCEF_TRACE;

    if ( !m_renderer.IsInitialized() )
        return;
    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    m_renderer.Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageDebugOverlay::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_renderer.IsInitialized();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageDebugOverlay::Render( const GEOMETRY::CDebugDrawList& list )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    if ( !m_renderer.Render( list ) )
        return false;
    ApplyVisibilityKind();
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDebugOverlay::Clear( void )
{GUCEF_TRACE;

    if ( !m_renderer.IsInitialized() )
        return;
    m_renderer.Clear();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDebugOverlay::SetVisible( bool visible )
{GUCEF_TRACE;

    if ( !m_renderer.IsInitialized() )
        return;
    m_renderer.SetVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDebugOverlay::SetXRayEnabled( bool enabled )
{GUCEF_TRACE;

    m_renderer.SetXRayEnabled( enabled );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDebugOverlay::SetLayerXRayAlpha( UInt8 layer, Float32 alpha )
{GUCEF_TRACE;

    m_renderer.SetLayerXRayAlpha( layer, alpha );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDebugOverlay::SetRenderQueueGroup( UInt8 group )
{GUCEF_TRACE;

    m_renderer.SetRenderQueueGroup( group );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDebugOverlay::SetVisibilityKind( EStageVisibilityKind kind )
{GUCEF_TRACE;

    m_kind = kind;
    ApplyVisibilityKind();
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRENEXT::COgreNextDebugDrawRenderer&
COgreNextStageDebugOverlay::GetRenderer( void )
{GUCEF_TRACE;

    return m_renderer;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageDebugOverlay::ApplyVisibilityKind( void )
{GUCEF_TRACE;

    if ( !m_renderer.IsInitialized() )
        return;
    for ( UInt32 layer=0; layer<(UInt32) GEOMETRY::CDebugDrawList::LayerCount; ++layer )
    {
        for ( UInt32 occlusion=0; occlusion<(UInt32) PLUGINGLUE::OGRENEXT::COgreNextDebugDrawRenderer::OCCLUSION_COUNT; ++occlusion )
        {
            Ogre::ManualObject* object = m_renderer.GetLayerObject( (UInt8) layer, (PLUGINGLUE::OGRENEXT::COgreNextDebugDrawRenderer::EOcclusion) occlusion );
            if ( GUCEF_NULL != object )
                object->setVisibilityFlags( (Ogre::uint32) m_kind );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
