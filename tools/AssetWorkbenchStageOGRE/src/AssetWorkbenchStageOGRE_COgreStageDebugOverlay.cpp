/*
 *  AssetWorkbenchStageOGRE: a debug draw list drawn by the Ogre 1.x debug draw renderer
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

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageDebugOverlay.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageDebugOverlay::COgreStageDebugOverlay( CIWorkbenchStage& stage )
    : CIStageDebugOverlay()
    , m_stage( stage )
    , m_renderer()
    , m_kind( STAGEVISIBILITY_OVERLAY )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageDebugOverlay::~COgreStageDebugOverlay()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageDebugOverlay::Initialize( Ogre::SceneManager* sceneManager, Ogre::SceneNode* parentNode )
{GUCEF_TRACE;

    return m_renderer.Initialize( sceneManager, parentNode );
}

/*-------------------------------------------------------------------------*/

void
COgreStageDebugOverlay::Shutdown( void )
{GUCEF_TRACE;

    m_renderer.Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageDebugOverlay::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_renderer.IsInitialized();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageDebugOverlay::Render( const GEOMETRY::CDebugDrawList& list )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !m_renderer.Render( list ) )
        return false;
    ApplyVisibilityKind();
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageDebugOverlay::Clear( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !m_renderer.IsInitialized() )
        return;
    m_renderer.Clear();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageDebugOverlay::SetVisible( bool visible )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !m_renderer.IsInitialized() )
        return;
    m_renderer.SetVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageDebugOverlay::SetXRayEnabled( bool enabled )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_renderer.SetXRayEnabled( enabled );
}

/*-------------------------------------------------------------------------*/

void
COgreStageDebugOverlay::SetLayerXRayAlpha( UInt8 layer, Float32 alpha )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_renderer.SetLayerXRayAlpha( layer, alpha );
}

/*-------------------------------------------------------------------------*/

void
COgreStageDebugOverlay::SetRenderQueueGroup( UInt8 group )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_renderer.SetRenderQueueGroup( group );
}

/*-------------------------------------------------------------------------*/

void
COgreStageDebugOverlay::SetVisibilityKind( EStageVisibilityKind kind )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_kind = kind;
    ApplyVisibilityKind();
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::COgreDebugDrawRenderer&
COgreStageDebugOverlay::GetRenderer( void )
{GUCEF_TRACE;

    return m_renderer;
}

/*-------------------------------------------------------------------------*/

void
COgreStageDebugOverlay::ApplyVisibilityKind( void )
{GUCEF_TRACE;

    if ( !m_renderer.IsInitialized() )
        return;
    for ( UInt32 layer=0; layer<(UInt32) GEOMETRY::CDebugDrawList::LayerCount; ++layer )
    {
        Ogre::MovableObject* object = m_renderer.GetLayerObject( (UInt8) layer );
        if ( GUCEF_NULL != object )
            object->setVisibilityFlags( (Ogre::uint32) m_kind );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
