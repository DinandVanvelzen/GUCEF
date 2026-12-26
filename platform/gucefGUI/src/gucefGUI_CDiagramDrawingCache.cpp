/*
 *  gucefGUI: the drawings of a diagram as the GUI knows them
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H
#include "gucefVECTORGFX_CBoardDrawingBuilder.h"
#define GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H
#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGBUILDER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#include "gucefVECTORGFX_CBoardDrawingOptions.h"
#define GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H
#endif /* GUCEF_VECTORGFX_CBOARDDRAWINGOPTIONS_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_GUI_CDIAGRAMCANVASLIMITS_H
#include "gucefGUI_CDiagramCanvasLimits.h"
#define GUCEF_GUI_CDIAGRAMCANVASLIMITS_H
#endif /* GUCEF_GUI_CDIAGRAMCANVASLIMITS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CDiagramDrawingCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

namespace {

enum EDiagramLook
{
    LOOK_SELECTED = 1 ,
    LOOK_SIMPLIFIED = 2 ,
    LOOK_HIGHLIGHTED = 4
};

/** Below this zoom lines are made wider so that they stay visible, which makes the drawing depend on the zoom */
const Float64 ThinLineZoom = 0.7;

/*-------------------------------------------------------------------------*/

void
AddToKey( CString& key, Float64 value )
{
    key += CORE::Int32ToString( (Int32) ( value * 4.0 ) );
    key += ',';
}

/*-------------------------------------------------------------------------*/

void
AddToKey( CString& key, const VECTORGFX::SRgba8& colour )
{
    key += CORE::UInt32ToString( ( (UInt32) colour.r << 24 ) | ( (UInt32) colour.g << 16 ) | ( (UInt32) colour.b << 8 ) | colour.a );
    key += ',';
}

/*-------------------------------------------------------------------------*/

/** What a route looks like at a zoom, without its place */
CString
MakeRouteKey( const VECTORGFX::CBoardConnectorRoute& route, Float64 zoom )
{
    CString key;
    AddToKey( key, (Float64) route.GetStyle() );
    AddToKey( key, zoom < 1.0 ? zoom * 256.0 : 0.0 );
    AddToKey( key, route.GetBounds().GetWidth() );
    AddToKey( key, route.GetBounds().GetHeight() );
    for ( size_t i=0; i<route.GetPoints().size(); ++i )
    {
        AddToKey( key, route.GetPoints()[ i ].x - route.GetBounds().GetX() );
        AddToKey( key, route.GetPoints()[ i ].y - route.GetBounds().GetY() );
    }
    return key;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

CDiagramDrawingCache::CEntry::CEntry( void )
    : m_name()
    , m_revision( 0 )
    , m_look( 0 )
    , m_zoom( 0.0 )
    , m_width( 0.0 )
    , m_height( 0.0 )
    , m_lastFrame( 0 )
    , m_sizes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDiagramDrawingCache::CDiagramDrawingCache( CGUIContext& context )
    : m_context( &context )
    , m_elements()
    , m_labels()
    , m_symbols()
    , m_arrows()
    , m_preview()
    , m_prefix( "diagram:" + CORE::PointerToString( this ) + ":" )
    , m_made( 0 )
    , m_newMeshes( CDiagramCanvasLimits::GetMaxNewMeshesPerFrame() )
    , m_refused( 0 )
    , m_frame( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDiagramDrawingCache::~CDiagramDrawingCache()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CDiagramDrawingCache::BeginFrame( UInt32 maxNewMeshes )
{GUCEF_TRACE;

    ++m_frame;
    m_newMeshes = maxNewMeshes;
    m_refused = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramDrawingCache::GetRefusedCount( void ) const
{GUCEF_TRACE;

    return m_refused;
}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramDrawingCache::GetMadeCount( void ) const
{GUCEF_TRACE;

    return m_made;
}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramDrawingCache::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_elements.size() + m_labels.size() + m_symbols.size() + m_arrows.size() );
}

/*-------------------------------------------------------------------------*/

template< typename TMap >
void
CDiagramDrawingCache::Trim( TMap& entries, UInt32 maxCount )
{GUCEF_TRACE;

    if ( entries.size() <= maxCount )
        return;
    // the frame before which half of them were shown last
    GUCEF::vector< UInt64 > frames;
    frames.reserve( entries.size() );
    for ( typename TMap::const_iterator i = entries.begin(); i != entries.end(); ++i )
        frames.push_back( (*i).second.GetLastFrame() );
    std::nth_element( frames.begin(), frames.begin() + frames.size() / 2, frames.end() );
    const UInt64 limit = frames[ frames.size() / 2 ];
    for ( typename TMap::iterator i = entries.begin(); i != entries.end(); )
    {
        if ( (*i).second.GetLastFrame() <= limit && (*i).second.GetLastFrame() != m_frame )
        {
            Drop( (*i).second );
            entries.erase( i++ );
        }
        else
        {
            ++i;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDiagramDrawingCache::EndFrame( void )
{GUCEF_TRACE;

    const UInt32 maxCount = CDiagramCanvasLimits::GetMaxDrawings();
    Trim( m_elements, maxCount );
    Trim( m_labels, maxCount / 4 );
    Trim( m_symbols, maxCount / 8 );
    Trim( m_arrows, maxCount / 8 );
}

/*-------------------------------------------------------------------------*/

void
CDiagramDrawingCache::Drop( CEntry& entry )
{GUCEF_TRACE;

    if ( !entry.GetName().IsNULLOrEmpty() )
        m_context->UnregisterVectorDrawing( entry.GetName(), true );
    entry.SetName( CString() );
    entry.GetSizes().clear();
}

/*-------------------------------------------------------------------------*/

void
CDiagramDrawingCache::Register( CEntry& entry, const VECTORGFX::TDrawingNoLockPtr& drawing )
{GUCEF_TRACE;

    Drop( entry );
    if ( drawing.IsNULL() || drawing->GetWidth() <= 0.0 || drawing->GetHeight() <= 0.0 )
        return;
    entry.SetWidth( drawing->GetWidth() );
    entry.SetHeight( drawing->GetHeight() );
    entry.SetName( m_prefix + CORE::UInt32ToString( ++m_made ) );
    m_context->RegisterVectorDrawing( entry.GetName(), drawing, true );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramDrawingCache::MayDraw( CEntry& entry, Int32 width, Int32 height )
{GUCEF_TRACE;

    const UInt64 size = ( (UInt64) (UInt32) width << 32 ) | (UInt32) height;
    if ( entry.GetSizes().end() != std::find( entry.GetSizes().begin(), entry.GetSizes().end(), size ) )
        return true;
    if ( 0 == m_newMeshes )
    {
        ++m_refused;
        return false;
    }
    --m_newMeshes;
    if ( entry.GetSizes().size() >= 12 )
        entry.GetSizes().erase( entry.GetSizes().begin() );
    entry.GetSizes().push_back( size );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramDrawingCache::GetDrawing( VECTORGFX::CBoardController& board, UInt64 elementId, const VECTORGFX::CBoardDrawingOptions& options, Int32 width, Int32 height, CString& name )
{GUCEF_TRACE;

    const VECTORGFX::CBoardContext& context = board.GetContext();
    const VECTORGFX::CSceneElement* element = GUCEF_NULL != context.GetDocument() ? context.GetDocument()->FindElement( elementId ) : GUCEF_NULL;
    name = CString();
    if ( GUCEF_NULL == element )
        return false;
    const VECTORGFX::CBoardConnectorRoute* route = VECTORGFX::CBoardContext::IsConnector( *element ) ? board.GetRoutes().FindRoute( elementId ) : GUCEF_NULL;
    if ( GUCEF_NULL == route && VECTORGFX::CBoardContext::IsConnector( *element ) )
        return false;
    const UInt64 revision = board.GetElementRevision( elementId );
    const UInt32 look = ( options.IsSelected() ? LOOK_SELECTED : 0 ) | ( options.IsSimplified() ? LOOK_SIMPLIFIED : 0 ) | ( options.IsHighlighted() ? LOOK_HIGHLIGHTED : 0 );
    const Float64 zoom = options.IsSimplified() || ( GUCEF_NULL != route && options.GetZoom() < ThinLineZoom ) ? options.GetZoom() : 0.0;

    CEntry& entry = m_elements[ elementId ];
    const bool isNew = 0 == entry.GetLastFrame();
    entry.SetLastFrame( m_frame );
    if ( isNew || entry.GetRevision() != revision || entry.GetLook() != look || entry.GetZoom() != zoom )
    {
        if ( 0 == m_newMeshes )
        {
            // the drawing is made in the frame that shows it
            entry.SetLastFrame( isNew ? 0 : m_frame );
            ++m_refused;
            name = "...";
            return false;
        }
        entry.SetRevision( revision );
        entry.SetLook( look );
        entry.SetZoom( zoom );
        if ( GUCEF_NULL != route )
            Register( entry, VECTORGFX::CBoardDrawingBuilder::BuildConnector( context, elementId, *route, options ) );
        else
            Register( entry, VECTORGFX::CBoardDrawingBuilder::BuildElement( context, board.GetMeasure(), elementId, options ) );
    }
    name = entry.GetName();
    return !name.IsNULLOrEmpty() && MayDraw( entry, width, height );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramDrawingCache::GetConnectorLabel( VECTORGFX::CBoardController& board, UInt64 connectorId, const VECTORGFX::CBoardDrawingOptions& options, CString& name, Float64& width, Float64& height )
{GUCEF_TRACE;

    const UInt64 revision = board.GetElementRevision( connectorId );
    CEntry& entry = m_labels[ connectorId ];
    if ( 0 == entry.GetLastFrame() || entry.GetRevision() != revision )
    {
        entry.SetRevision( revision );
        Register( entry, VECTORGFX::CBoardDrawingBuilder::BuildConnectorLabel( board.GetContext(), connectorId, options ) );
    }
    entry.SetLastFrame( m_frame );
    name = entry.GetName();
    width = entry.GetWidth();
    height = entry.GetHeight();
    return !name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CString
CDiagramDrawingCache::GetSymbol( const VECTORGFX::CBoardContext& context, const CString& text, const VECTORGFX::SRgba8& plate, const VECTORGFX::SRgba8& letters )
{GUCEF_TRACE;

    CString key;
    AddToKey( key, plate );
    AddToKey( key, letters );
    CEntry& entry = m_symbols[ key + text ];
    if ( 0 == entry.GetLastFrame() )
        Register( entry, VECTORGFX::CBoardDrawingBuilder::BuildSymbol( context, text, plate, letters ) );
    entry.SetLastFrame( m_frame );
    return entry.GetName();
}

/*-------------------------------------------------------------------------*/

CString
CDiagramDrawingCache::GetOrderArrow( const VECTORGFX::CBoardConnectorRoute& arrow, const VECTORGFX::CBoardDrawingOptions& options )
{GUCEF_TRACE;

    CEntry& entry = m_arrows[ MakeRouteKey( arrow, options.GetZoom() ) ];
    if ( 0 == entry.GetLastFrame() )
        Register( entry, VECTORGFX::CBoardDrawingBuilder::BuildOrderArrow( arrow, options ) );
    entry.SetLastFrame( m_frame );
    return entry.GetName();
}

/*-------------------------------------------------------------------------*/

CString
CDiagramDrawingCache::GetPreviewRoute( const VECTORGFX::CBoardController& board, const VECTORGFX::CBoardConnectorRoute& route, const VECTORGFX::CBoardDrawingOptions& options )
{GUCEF_TRACE;

    Register( m_preview, VECTORGFX::CBoardDrawingBuilder::BuildConnector( board.GetContext(), 0, route, options ) );
    return m_preview.GetName();
}

/*-------------------------------------------------------------------------*/

void
CDiagramDrawingCache::Invalidate( UInt64 elementId )
{GUCEF_TRACE;

    TElementMap::iterator i = m_elements.find( elementId );
    if ( i != m_elements.end() )
    {
        Drop( (*i).second );
        m_elements.erase( i );
    }
    i = m_labels.find( elementId );
    if ( i != m_labels.end() )
    {
        Drop( (*i).second );
        m_labels.erase( i );
    }
}

/*-------------------------------------------------------------------------*/

void
CDiagramDrawingCache::Clear( void )
{GUCEF_TRACE;

    for ( TElementMap::iterator i = m_elements.begin(); i != m_elements.end(); ++i )
        Drop( (*i).second );
    for ( TElementMap::iterator i = m_labels.begin(); i != m_labels.end(); ++i )
        Drop( (*i).second );
    for ( TNamedMap::iterator i = m_symbols.begin(); i != m_symbols.end(); ++i )
        Drop( (*i).second );
    for ( TNamedMap::iterator i = m_arrows.begin(); i != m_arrows.end(); ++i )
        Drop( (*i).second );
    Drop( m_preview );
    m_elements.clear();
    m_labels.clear();
    m_symbols.clear();
    m_arrows.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
