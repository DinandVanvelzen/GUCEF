/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CSPRITEIMAGECACHE_H
#include "gucefGUI_CSpriteImageCache.h"
#define GUCEF_GUI_CSPRITEIMAGECACHE_H
#endif /* GUCEF_GUI_CSPRITEIMAGECACHE_H ? */

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#include "gucefGUI_CWidgetPainter.h"
#define GUCEF_GUI_CWIDGETPAINTER_H
#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */

#include "gucefGUI_CSpriteImage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CSpriteImage::SpriteEventPassedEvent = "GUCEF::GUI::CSpriteImage::SpriteEventPassedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Where a column or a row of a picture of 'size' pixels is when the picture is 'room' wide or high, to the nearest whole pixel */
Int32
ScaledEdge( UInt32 position, Int32 room, UInt32 size )
{
    return (Int32) ( ( 2 * (Int64) position * room + size ) / ( 2 * (Int64) size ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CSpriteImage::RegisterEvents( void )
{GUCEF_TRACE;

    SpriteEventPassedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CSpriteImage::CSpriteImage( void )
    : CImageFrame( GetRegisteredTypeName() )
    , m_sheets()
    , m_player()
    , m_sheet( GUCEF_NULL )
    , m_shown( GUCEF_NULL )
    , m_shownImage()
    , m_wantedWidth( 0 )
    , m_wantedHeight( 0 )
    , m_wantedBudget( 0 )
    , m_heldBytes( 0 )
    , m_isSmaller( false )
    , m_timeRest( 0.0 )
    , m_problem()
    , m_reported( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CSpriteImage::~CSpriteImage()
{GUCEF_TRACE;

    LetGo();
}

/*-------------------------------------------------------------------------*/

CWidget*
CSpriteImage::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CSpriteImage();
}

/*-------------------------------------------------------------------------*/

IMAGE::TSpriteSheetSetPtr
CSpriteImage::GetSheets( void ) const
{GUCEF_TRACE;

    return m_sheets;
}

/*-------------------------------------------------------------------------*/

const CString&
CSpriteImage::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::Restart( void )
{GUCEF_TRACE;

    m_player.Restart();
    m_timeRest = 0.0;
}

/*-------------------------------------------------------------------------*/

const IMAGE::CSpritePlayer&
CSpriteImage::GetPlayer( void ) const
{GUCEF_TRACE;

    return m_player;
}

/*-------------------------------------------------------------------------*/

const IMAGE::CSpriteSheet*
CSpriteImage::GetShownSheet( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_shown ? m_sheet : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::Report( const CString& problem )
{GUCEF_TRACE;

    // said once for a sprite: the pages of one that has too little room come and go
    m_problem = problem;
    if ( m_reported || problem.IsNULLOrEmpty() )
        return;
    m_reported = true;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SpriteImage: \"" << GetName() << "\" has no picture: " << problem );
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::Open( const CString& path )
{GUCEF_TRACE;

    LetGo();
    m_player.SetAnimation( GUCEF_NULL );
    m_sheets.Unlink();
    m_timeRest = 0.0;
    m_reported = false;
    CGUIContext* context = GetContext();
    CString problem;
    if ( GUCEF_NULL != context && !path.IsNULLOrEmpty() )
    {
        m_sheets = context->GetSpriteImages().GetSheets( path, problem );
        if ( !m_sheets.IsNULL() )
        {
            const IMAGE::CSpriteSheetSet& sheets = *m_sheets;
            m_player.SetAnimation( &sheets.GetAnimation() );
            ApplyPlayMode();
            m_player.SetAngle( GetFloatProperty( EWidgetProperty_Angle ) );
        }
    }
    Report( problem );
    if ( GUCEF_NULL != context && !IsPropertySet( EWidgetProperty_Size ) )
        context->InvalidateLayout();
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::ApplyPlayMode( void )
{GUCEF_TRACE;

    const CString& mode = GetPropertyRef( EWidgetProperty_PlayMode );
    if ( mode == "Once" )
        m_player.SetMode( IMAGE::CSpritePlayer::MODE_ONCE );
    else
    if ( mode == "Loop" )
        m_player.SetMode( IMAGE::CSpritePlayer::MODE_LOOP );
    else
    if ( mode == "PingPong" )
        m_player.SetMode( IMAGE::CSpritePlayer::MODE_PINGPONG );
    else
    if ( GUCEF_NULL != m_player.GetAnimation() )
        m_player.SetMode( m_player.GetAnimation()->IsLooping() ? IMAGE::CSpritePlayer::MODE_LOOP : IMAGE::CSpritePlayer::MODE_ONCE );
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue )
{GUCEF_TRACE;

    switch ( property )
    {
        case EWidgetProperty_Source:
        {
            Open( newValue );
            break;
        }
        case EWidgetProperty_PlayMode:
        {
            ApplyPlayMode();
            break;
        }
        case EWidgetProperty_Angle:
        {
            m_player.SetAngle( GetFloatProperty( EWidgetProperty_Angle ) );
            break;
        }
        case EWidgetProperty_Image:
        {
            // another page: the size of the widget does not follow from it
            NotifyObservers( ImageChangedEvent );
            break;
        }
        default:
        {
            CImageFrame::OnPropertyChanged( property, oldValue, newValue );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpriteImage::NeedsUpdate( void ) const
{GUCEF_TRACE;

    return !m_sheets.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::OnUpdate( UInt32 deltaInMs )
{GUCEF_TRACE;

    if ( m_sheets.IsNULL() )
        return;
    if ( !IsEffectivelyVisible() )
    {
        LetGo();
        return;
    }
    const bool hadPicture = GUCEF_NULL != m_shown;
    if ( !HoldTier() )
        return;
    if ( GetBoolProperty( EWidgetProperty_ReducedMotion ) )
        m_player.SetFrame( 0 );
    else
    if ( hadPicture && !GetBoolProperty( EWidgetProperty_Paused ) )
        Advance( deltaInMs );

    // whoever handled an event can have set another sprite
    if ( !m_sheets.IsNULL() && GUCEF_NULL != m_sheet )
        ShowFrame();
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::Advance( UInt32 deltaInMs )
{GUCEF_TRACE;

    const Float64 speed = GetFloatProperty( EWidgetProperty_Speed );
    if ( !( speed > 0.0 ) )
        return;
    Float64 time = deltaInMs * speed + m_timeRest;
    const Float64 longest = 3600000.0;
    if ( time > longest )
        time = longest;
    const UInt32 step = (UInt32) time;
    m_timeRest = time - step;

    const bool wasFinished = m_player.IsFinished();
    m_player.Step( step );

    // the animation the names are in stays while they are told, and a handler that restarts the player ends the loop
    const IMAGE::TSpriteSheetSetPtr sheets( m_sheets );
    const bool finished = !wasFinished && m_player.IsFinished();
    for ( UInt32 i=0; i<m_player.GetPassedEventCount(); ++i )
    {
        const IMAGE::CSpriteAnimation::SEvent* passed = m_player.GetPassedEvent( i );
        if ( GUCEF_NULL == passed )
            break;
        TSpriteEventPassedEventData eventData( passed->name );
        NotifyObservers( SpriteEventPassedEvent, &eventData );
    }
    if ( finished )
        NotifyObservers( AnimationEndedEvent );
}

/*-------------------------------------------------------------------------*/

CRect
CSpriteImage::GetWholeRect( const CRect& area ) const
{GUCEF_TRACE;

    const IMAGE::CSpriteSheet* largest = m_sheets.IsNULL() ? GUCEF_NULL : m_sheets->GetTier( m_sheets->GetTierCount() - 1 );
    if ( GUCEF_NULL == largest )
        return CRect();
    return CWidgetPainter::FitImage( (Int32) largest->GetWidth(), (Int32) largest->GetHeight(), area, GetPropertyRef( EWidgetProperty_ScaleMode ) );
}

/*-------------------------------------------------------------------------*/

bool
CSpriteImage::HoldTier( void )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    const CRect whole = GetWholeRect( CRect( 0, 0, GetRect().width, GetRect().height ) );
    if ( GUCEF_NULL == context || whole.IsEmpty() )
        return false;
    CSpriteImageCache& cache = context->GetSpriteImages();
    const UInt32 width = (UInt32) whole.width * context->GetRenderScale();
    const UInt32 height = (UInt32) whole.height * context->GetRenderScale();
    // a sprite that had to take a smaller size looks again when others gave room back
    if ( GUCEF_NULL != m_sheet && width == m_wantedWidth && height == m_wantedHeight && cache.GetBudgetInBytes() == m_wantedBudget && !( m_isSmaller && cache.GetHeldBytes() < m_heldBytes ) )
        return true;
    m_wantedWidth = width;
    m_wantedHeight = height;
    m_wantedBudget = cache.GetBudgetInBytes();

    const IMAGE::CSpriteSheet* before = m_sheet;
    if ( GUCEF_NULL != before )
        cache.Release( *before );
    UInt32 tier = 0;
    cache.ChooseTier( *m_sheets, width, height, tier );
    const IMAGE::CSpriteSheet* sheet = m_sheets->GetTier( tier );
    if ( sheet != before )
        LetGoOfPage();
    m_sheet = sheet;
    cache.Hold( *m_sheet );
    m_isSmaller = tier < m_sheets->GetTierForSize( width, height );
    m_heldBytes = cache.GetHeldBytes();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::LetGoOfPage( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_shown && GUCEF_NULL != m_sheet && GUCEF_NULL != GetContext() )
        GetContext()->GetSpriteImages().UnlockPage( *m_sheet, m_shown->page );
    m_shown = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::LetGo( void )
{GUCEF_TRACE;

    LetGoOfPage();
    if ( GUCEF_NULL != m_sheet && GUCEF_NULL != GetContext() )
        GetContext()->GetSpriteImages().Release( *m_sheet );
    m_sheet = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CSpriteImage::ShowFrame( void )
{GUCEF_TRACE;

    const IMAGE::CSpriteSheet::SFrame* frame = m_player.GetPicture( *m_sheet );
    if ( frame == m_shown || GUCEF_NULL == frame )
        return;
    if ( GUCEF_NULL == m_shown || m_shown->page != frame->page )
    {
        // the page that showed goes first: the budget can have room for one of them only
        LetGoOfPage();
        IMAGE::TPixelMapPtr pixels;
        CString problem;
        if ( !GetContext()->GetSpriteImages().LockPage( *m_sheet, frame->page, pixels, problem ) )
        {
            Report( problem );
            Touch( EWidgetProperty_Image );
            return;
        }
        Report( CString::Empty );
        m_shownImage = CSpriteImageCache::GetImageAlias( m_sheet->GetPage( frame->page )->path );
    }
    m_shown = frame;
    SetProperty( EWidgetProperty_Image, m_shownImage );
    SetProperty( EWidgetProperty_SubRect, CRect( (Int32) frame->x, (Int32) frame->y, (Int32) frame->width, (Int32) frame->height ).ToString() );
    // frames with the same pixels share their place on the page and can still be at another place of the whole frame
    Touch( EWidgetProperty_Image );
}

/*-------------------------------------------------------------------------*/

bool
CSpriteImage::GetPicture( const CRect& area, CString& image, CRect& source, CRect& target ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_shown || GUCEF_NULL == m_sheet )
        return false;
    const CRect whole = GetWholeRect( area );
    const Int32 left = whole.left + ScaledEdge( m_shown->trimX, whole.width, m_sheet->GetWidth() );
    const Int32 top = whole.top + ScaledEdge( m_shown->trimY, whole.height, m_sheet->GetHeight() );
    const Int32 right = whole.left + ScaledEdge( m_shown->trimX + m_shown->width, whole.width, m_sheet->GetWidth() );
    const Int32 bottom = whole.top + ScaledEdge( m_shown->trimY + m_shown->height, whole.height, m_sheet->GetHeight() );
    image = m_shownImage;
    source = CRect( (Int32) m_shown->x, (Int32) m_shown->y, (Int32) m_shown->width, (Int32) m_shown->height );
    target = CRect( left, top, right - left, bottom - top );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpriteImage::GetNaturalSize( Int32& width, Int32& height ) const
{GUCEF_TRACE;

    width = height = 0;
    const IMAGE::CSpriteSheet* largest = m_sheets.IsNULL() ? GUCEF_NULL : m_sheets->GetTier( m_sheets->GetTierCount() - 1 );
    if ( GUCEF_NULL == largest )
        return false;
    width = (Int32) largest->GetWidth();
    height = (Int32) largest->GetHeight();
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CSpriteImage::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CSpriteImage";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
