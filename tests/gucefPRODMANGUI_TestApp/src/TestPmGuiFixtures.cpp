/*
 *  gucefPRODMANGUI_TestApp: GUCEF test application for the gucefPRODMANGUI module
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

#include <stdlib.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "TestPmGuiFixtures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PmGuiTest {

/*-------------------------------------------------------------------------*/

UInt32
Mask( PRODMAN::CProductStatus::TProductAction first )
{
    return 1u << first;
}

/*-------------------------------------------------------------------------*/

UInt32
Mask( PRODMAN::CProductStatus::TProductAction first, PRODMAN::CProductStatus::TProductAction second )
{
    return Mask( first ) | Mask( second );
}

/*-------------------------------------------------------------------------*/

UInt32
Mask( PRODMAN::CProductStatus::TProductAction first, PRODMAN::CProductStatus::TProductAction second, PRODMAN::CProductStatus::TProductAction third )
{
    return Mask( first ) | Mask( second ) | Mask( third );
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductStatus
MakeStatus( const CORE::CString& productId, const CORE::CString& name, PRODMAN::CProductStatus::TProductState state, UInt32 actionMask )
{
    PRODMAN::CProductStatus status;
    status.SetProductId( productId );
    status.SetName( name );
    status.SetState( state );
    status.SetLastKnownState( state );
    status.SetAggregateState( state );
    status.SetActions( actionMask );
    status.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_OWNED );
    return status;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductStatus
MakeTransfer( const CORE::CString& productId, const CORE::CString& name, PRODMAN::CProductStatus::TProductState state, UInt64 bytesDone, UInt64 bytesTotal, Float64 bytesPerSecond, Int64 etaMs )
{
    PRODMAN::CProductStatus status = MakeStatus( productId, name, state, Mask( PRODMAN::CProductStatus::PRODUCTACTION_PAUSE ) );
    status.SetBytesDone( bytesDone );
    status.SetBytesTotal( bytesTotal );
    status.SetBytesPerSecond( bytesPerSecond );
    status.SetEtaMs( etaMs );
    return status;
}

/*-------------------------------------------------------------------------*/

CFormFixture::CFormFixture( void )
    : contextPtr( CreateFormContext() )
    , context( ContextOf( contextPtr ) )
    , widgetsBefore( 0 )
{
    widgetsBefore = WidgetCount();
}

/*-------------------------------------------------------------------------*/

CFormFixture::~CFormFixture()
{
}

/*-------------------------------------------------------------------------*/

void
CFormFixture::Settle( void )
{
    if ( GUCEF_NULL != context )
    {
        context->FlushChanges();
        context->RenderFrame( 16 );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CFormFixture::WidgetCount( void ) const
{
    return GUCEF_NULL == context ? 0 : (UInt32) context->GetOwnedWidgets().size();
}

/*-------------------------------------------------------------------------*/

GUI::CColour
PixelOf( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    if ( pixels.IsNULL() || x < 0 || y < 0 || (UInt32) x >= pixels->GetWidthInPixels() || (UInt32) y >= pixels->GetHeightInPixels() )
        return GUI::CColour( 0, 0, 0, 0 );
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return GUI::CColour( data[ 0 ], data[ 1 ], data[ 2 ], data[ 3 ] );
}

/*-------------------------------------------------------------------------*/

bool
SameColour( const GUI::CColour& first, const GUI::CColour& second, Int32 tolerance )
{
    return abs( (Int32) first.r - (Int32) second.r ) <= tolerance && abs( (Int32) first.g - (Int32) second.g ) <= tolerance && abs( (Int32) first.b - (Int32) second.b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

UInt32
CountColours( const IMAGE::TPixelMapPtr& pixels, const GUI::CRect& rect )
{
    GUCEF::vector< GUI::CColour > seen;
    for ( Int32 y=rect.top; y<rect.top+rect.height && seen.size() < 64; ++y )
    {
        for ( Int32 x=rect.left; x<rect.left+rect.width && seen.size() < 64; ++x )
        {
            const GUI::CColour pixel = PixelOf( pixels, x, y );
            bool known = false;
            for ( UInt32 i=0; i<(UInt32) seen.size() && !known; ++i )
                known = SameColour( seen[ i ], pixel, 0 );
            if ( !known )
                seen.push_back( pixel );
        }
    }
    return (UInt32) seen.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace PmGuiTest */

/*-------------------------------------------------------------------------*/
