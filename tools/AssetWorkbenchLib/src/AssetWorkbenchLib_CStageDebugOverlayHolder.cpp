/*
 *  AssetWorkbenchLib: the debug overlay of a stage that a tool draws with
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

#include "AssetWorkbenchLib_CStageDebugOverlayHolder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageDebugOverlayHolder::CStageDebugOverlayHolder( CIWorkbenchStage& stage, const CORE::CString& name, bool inContentSpace )
    : m_stage( stage )
    , m_name( name )
    , m_inContentSpace( inContentSpace )
    , m_overlay( GUCEF_NULL )
    , m_hasKind( false )
    , m_kind( STAGEVISIBILITY_OVERLAY )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) GEOMETRY::CDebugDrawList::LayerCount; ++i )
        m_layerAlpha[ i ] = -1.0f;
}

/*-------------------------------------------------------------------------*/

CStageDebugOverlayHolder::~CStageDebugOverlayHolder()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CStageDebugOverlayHolder::SetLayerXRayAlpha( UInt8 layer, Float32 alpha )
{GUCEF_TRACE;

    if ( (UInt32) layer >= (UInt32) GEOMETRY::CDebugDrawList::LayerCount )
        return;
    m_layerAlpha[ layer ] = alpha;
    if ( GUCEF_NULL != m_overlay )
        m_overlay->SetLayerXRayAlpha( layer, alpha );
}

/*-------------------------------------------------------------------------*/

void
CStageDebugOverlayHolder::SetVisibilityKind( EStageVisibilityKind kind )
{GUCEF_TRACE;

    m_kind = kind;
    m_hasKind = true;
    if ( GUCEF_NULL != m_overlay )
        m_overlay->SetVisibilityKind( kind );
}

/*-------------------------------------------------------------------------*/

bool
CStageDebugOverlayHolder::Make( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_overlay )
        return true;
    if ( !m_stage.IsInitialized() )
        return false;
    m_overlay = m_stage.CreateDebugOverlay( m_name, m_inContentSpace );
    if ( GUCEF_NULL == m_overlay )
        return false;
    for ( UInt32 i=0; i<(UInt32) GEOMETRY::CDebugDrawList::LayerCount; ++i )
        if ( m_layerAlpha[ i ] >= 0.0f )
            m_overlay->SetLayerXRayAlpha( (UInt8) i, m_layerAlpha[ i ] );
    if ( m_hasKind )
        m_overlay->SetVisibilityKind( m_kind );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageDebugOverlayHolder::Draw( const GEOMETRY::CDebugDrawList& list )
{GUCEF_TRACE;

    // an overlay that the stage shut down when it was shut down itself cannot draw: it is made again once
    for ( UInt32 attempt=0; attempt<2; ++attempt )
    {
        if ( !Make() )
            return false;
        m_overlay->SetVisible( true );
        if ( m_overlay->Render( list ) )
            return true;
        Release();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CStageDebugOverlayHolder::Clear( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_overlay )
    {
        m_overlay->Clear();
        m_stage.MarkDirty();
    }
}

/*-------------------------------------------------------------------------*/

void
CStageDebugOverlayHolder::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_overlay )
        return;
    m_stage.DestroyDebugOverlay( m_overlay );
    m_overlay = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CStageDebugOverlayHolder::IsMade( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_overlay;
}

/*-------------------------------------------------------------------------*/

CIStageDebugOverlay*
CStageDebugOverlayHolder::GetOverlay( void ) const
{GUCEF_TRACE;

    return m_overlay;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
