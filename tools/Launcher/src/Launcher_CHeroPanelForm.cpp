/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#include "gucefPRODMAN_CContentProductArt.h"
#define GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#endif /* GUCEF_PRODMAN_CCONTENTPRODUCTART_H ? */

#ifndef GUCEF_PRODMANGUI_CACCENTCOLOUR_H
#include "gucefPRODMANGUI_CAccentColour.h"
#define GUCEF_PRODMANGUI_CACCENTCOLOUR_H
#endif /* GUCEF_PRODMANGUI_CACCENTCOLOUR_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#include "gucefGUI_CLocalizedStrings.h"
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H
#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */

#include "Launcher_CHeroArtPlacement.h"
#include "Launcher_CLauncherTheme.h"
#include "Launcher_CHeroPanelForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CHeroPanelForm::DefaultAccentColour = "#4A8CF0";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHeroPanelForm::CHeroPanelForm( void )
    : GUI::CFormEx()
    , m_feed()
    , m_artBasePath()
    , m_productId()
    , m_name()
    , m_description()
    , m_storeBadge()
    , m_notice()
    , m_noticeFailure( false )
    , m_lineHeight( 22 )
    , m_shownHeroPath()
    , m_brokenPath()
    , m_heroShown( false )
    , m_logoShown( false )
    , m_shownLogoPath()
    , m_accent()
    , m_cropX( 0 )
    , m_cropY( 0 )
    , m_cropWidth( 0 )
    , m_cropHeight( 0 )
    , m_safeX( 0 )
    , m_safeY( 0 )
    , m_safeWidth( 0 )
    , m_safeHeight( 0 )
    , m_lastPanelWidth( 0 )
    , m_lastPanelHeight( 0 )
    , m_lastRevision( 0 )
    , m_dirty( true )
    , m_frameSubscribed( false )
    , m_skipped( 0 )
    , m_layoutCount( 0 )
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

CHeroPanelForm::CHeroPanelForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_feed()
    , m_artBasePath()
    , m_productId()
    , m_name()
    , m_description()
    , m_storeBadge()
    , m_notice()
    , m_noticeFailure( false )
    , m_lineHeight( 22 )
    , m_shownHeroPath()
    , m_brokenPath()
    , m_heroShown( false )
    , m_logoShown( false )
    , m_shownLogoPath()
    , m_accent()
    , m_cropX( 0 )
    , m_cropY( 0 )
    , m_cropWidth( 0 )
    , m_cropHeight( 0 )
    , m_safeX( 0 )
    , m_safeY( 0 )
    , m_safeWidth( 0 )
    , m_safeHeight( 0 )
    , m_lastPanelWidth( 0 )
    , m_lastPanelHeight( 0 )
    , m_lastRevision( 0 )
    , m_dirty( true )
    , m_frameSubscribed( false )
    , m_skipped( 0 )
    , m_layoutCount( 0 )
{GUCEF_TRACE;

    Initialize();
}

/*-------------------------------------------------------------------------*/

CHeroPanelForm::~CHeroPanelForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::Initialize( void )
{GUCEF_TRACE;

    GUI::CLocalizedStrings& strings = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
    TEventCallback texts( this, &CHeroPanelForm::OnFeedChanged );
    SubscribeTo( &strings, GUI::CLocalizedStrings::LanguageChangedEvent, texts );
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::BuildLayout( CORE::CDataNode& layout )
{GUCEF_TRACE;

    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "HeroPanel", "0,0 0,0", "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *root, GUI::EWidgetProperty_StyleClass, "Hero" );

    CORE::CDataNode* image = GUI::CFormLayout::AddWidgetNode( *root, "ImageFrame", "HeroImage", "0,0 0,0", "1,0 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *image, GUI::EWidgetProperty_ScaleMode, "Stretch" );
    GUI::CFormLayout::SetWidgetNodeProperty( *image, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *image, GUI::EWidgetProperty_Visible, "false" );

    CORE::CDataNode* shade = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "Shade", "0,0 0,0", "0,0 0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *shade, GUI::EWidgetProperty_StyleClass, "HeroShade" );
    GUI::CFormLayout::SetWidgetNodeProperty( *shade, GUI::EWidgetProperty_InputTransparent, "true" );

    CORE::CDataNode* accent = GUI::CFormLayout::AddWidgetNode( *root, "Panel", "AccentBar", "0,0 0,0", "1,0 0,4" );
    GUI::CFormLayout::SetWidgetNodeProperty( *accent, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *accent, GUI::EWidgetProperty_BorderWidth, "0" );

    CORE::CDataNode* logo = GUI::CFormLayout::AddWidgetNode( *root, "ImageFrame", "Logo", "0,0 0,0", "0,0 0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *logo, GUI::EWidgetProperty_ScaleMode, "Fit" );
    GUI::CFormLayout::SetWidgetNodeProperty( *logo, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *logo, GUI::EWidgetProperty_Visible, "false" );

    CORE::CDataNode* name = GUI::CFormLayout::AddWidgetNode( *root, "Label", "ProductName", "0,0 0,0", "0,0 0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *name, GUI::EWidgetProperty_StyleClass, "ProductTitle" );
    GUI::CFormLayout::SetWidgetNodeProperty( *name, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    GUI::CFormLayout::SetWidgetNodeProperty( *name, GUI::EWidgetProperty_InputTransparent, "true" );

    CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( *root, "Label", "ProductText", "0,0 0,0", "0,0 0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *text, GUI::EWidgetProperty_WordWrap, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *text, GUI::EWidgetProperty_TextColour, "225,229,238,255" );
    GUI::CFormLayout::SetWidgetNodeProperty( *text, GUI::EWidgetProperty_InputTransparent, "true" );

    CORE::CDataNode* badge = GUI::CFormLayout::AddWidgetNode( *root, "Label", "StoreBadge", "1,-260 0,16", "0,244 0,28" );
    GUI::CFormLayout::SetWidgetNodeProperty( *badge, GUI::EWidgetProperty_StyleClass, "Badge" );
    GUI::CFormLayout::SetWidgetNodeProperty( *badge, GUI::EWidgetProperty_HTextAlign, "Center" );
    GUI::CFormLayout::SetWidgetNodeProperty( *badge, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *badge, GUI::EWidgetProperty_Visible, "false" );

    CORE::CDataNode* notice = GUI::CFormLayout::AddWidgetNode( *root, "Label", "Notice", "0,16 1,-44", "1,-32 0,28" );
    GUI::CFormLayout::SetWidgetNodeProperty( *notice, GUI::EWidgetProperty_StyleClass, "Notice" );
    GUI::CFormLayout::SetWidgetNodeProperty( *notice, GUI::EWidgetProperty_InputTransparent, "true" );
    GUI::CFormLayout::SetWidgetNodeProperty( *notice, GUI::EWidgetProperty_Visible, "false" );
}

/*-------------------------------------------------------------------------*/

bool
CHeroPanelForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );
    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    BuildLayout( layout );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();

    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context && !m_frameSubscribed )
    {
        m_frameSubscribed = true;
        TEventCallback frame( this, &CHeroPanelForm::OnFrameStarted );
        SubscribeTo( context, GUI::CGUIContext::FrameStartedEvent, frame );
    }
    m_dirty = true;
    m_lastPanelWidth = m_lastPanelHeight = 0;
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::SetContentFeed( const PRODMAN::CContentFeedPtr& feed )
{GUCEF_TRACE;

    if ( !m_feed.IsNULL() )
        UnsubscribeFrom( m_feed.GetPointerAlways() );
    m_feed = feed;
    if ( !m_feed.IsNULL() )
    {
        TEventCallback changed( this, &CHeroPanelForm::OnFeedChanged );
        SubscribeTo( m_feed.GetPointerAlways(), PRODMAN::CIContentFeed::ContentChangedEvent, changed );
    }
    m_dirty = true;
    m_brokenPath.Clear();
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::SetArtBasePath( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    m_artBasePath = vfsFolder;
    m_dirty = true;
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::SetProduct( const CORE::CString& productId, const CORE::CString& name, const CORE::CString& description )
{GUCEF_TRACE;

    if ( m_productId == productId && m_name == name && m_description == description )
        return;
    m_productId = productId;
    m_name = name;
    m_description = description;
    m_dirty = true;
    Refresh();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHeroPanelForm::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::SetStoreBadge( const CORE::CString& text )
{GUCEF_TRACE;

    m_storeBadge = text;
    m_dirty = true;
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::SetNotice( const CORE::CString& text, bool failure )
{GUCEF_TRACE;

    m_notice = text;
    m_noticeFailure = failure;
    m_dirty = true;
    Refresh();
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::SetLineHeight( Int32 lineHeight )
{GUCEF_TRACE;

    if ( lineHeight < 8 )
        lineHeight = 8;
    m_lineHeight = lineHeight;
    m_dirty = true;
    Refresh();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHeroPanelForm::MakePath( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    if ( relativePath.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    if ( m_artBasePath.IsNULLOrEmpty() )
        return relativePath;
    return CORE::CombinePath( m_artBasePath, relativePath ).ReplaceChar( '\\', '/' );
}

/*-------------------------------------------------------------------------*/

bool
CHeroPanelForm::LoadImagePath( const CORE::CString& path, UInt32& width, UInt32& height )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == context || path.IsNULLOrEmpty() )
        return false;
    Int32 w = 0;
    Int32 h = 0;
    if ( !context->GetImageLogicalSize( path, w, h ) || w <= 0 || h <= 0 )
        return false;
    width = (UInt32) w;
    height = (UInt32) h;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::SetPlacement( const char* widgetName, Int32 x, Int32 y, Int32 width, Int32 height )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( widgetName );
    if ( GUCEF_NULL == widget )
        return;
    widget->SetProperty( GUI::EWidgetProperty_Position, "0," + CORE::ToString( x ) + " 0," + CORE::ToString( y ) );
    widget->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::ToString( width < 0 ? 0 : width ) + " 0," + CORE::ToString( height < 0 ? 0 : height ) );
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::SetLabel( const char* widgetName, const CORE::CString& text, bool shown )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( widgetName );
    if ( GUCEF_NULL == widget )
        return;
    widget->SetProperty( GUI::EWidgetProperty_Text, text );
    widget->SetProperty( GUI::EWidgetProperty_Visible, shown ? "true" : "false" );
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::Refresh( void )
{GUCEF_TRACE;

    GUI::CWidget* root = GetRootWidget();
    if ( GUCEF_NULL == root )
        return;
    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context )
        context->FlushChanges();
    const GUI::CRect& rect = root->GetRect();
    ApplyLayout( rect.width > 0 ? (UInt32) rect.width : 0, rect.height > 0 ? (UInt32) rect.height : 0 );
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::ApplyLayout( UInt32 panelWidth, UInt32 panelHeight )
{GUCEF_TRACE;

    const UInt64 revision = m_feed.IsNULL() ? 0 : m_feed->GetRevision();
    if ( !m_dirty && panelWidth == m_lastPanelWidth && panelHeight == m_lastPanelHeight && revision == m_lastRevision )
        return;
    if ( panelWidth == 0 || panelHeight == 0 )
    {
        // not laid out yet: the shape is not known
        m_dirty = true;
        return;
    }
    if ( revision != m_lastRevision )
        m_brokenPath.Clear();
    m_dirty = false;
    m_lastPanelWidth = panelWidth;
    m_lastPanelHeight = panelHeight;
    m_lastRevision = revision;
    ++m_layoutCount;

    // the art of the product and the hero image for the shape of the panel
    PRODMAN::CContentProductArt art;
    const bool hasArt = !m_feed.IsNULL() && !m_productId.IsNULLOrEmpty() && m_feed->GetProductArt( m_productId, art );
    m_accent = hasArt ? art.GetAccentColour() : CORE::CString::Empty;

    PRODMAN::CContentHeroImage hero;
    const bool hasHero = hasArt && m_feed->GetHeroImage( m_productId, panelWidth, panelHeight, hero );

    GUI::CWidget* heroImage = GetWidget( "HeroImage" );
    UInt32 imageWidth = 0;
    UInt32 imageHeight = 0;
    m_heroShown = false;
    m_shownHeroPath.Clear();
    if ( hasHero )
    {
        const CORE::CString path = MakePath( hero.GetPath() );
        if ( path != m_brokenPath && LoadImagePath( path, imageWidth, imageHeight ) )
        {
            m_heroShown = true;
            m_shownHeroPath = path;
        }
        else
        {
            if ( path != m_brokenPath )
            {
                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "HeroPanel: The hero image \"" << path << "\" cannot be used and is skipped" );
                ++m_skipped;
                m_brokenPath = path;
            }
        }
    }

    if ( m_heroShown && GUCEF_NULL != heroImage )
    {
        CHeroArtPlacement::ComputeCoverCrop( imageWidth, imageHeight, panelWidth, panelHeight, hero.GetFocalX(), hero.GetFocalY(), m_cropX, m_cropY, m_cropWidth, m_cropHeight );
        if ( heroImage->GetProperty( GUI::EWidgetProperty_Image ) != m_shownHeroPath )
            heroImage->SetProperty( GUI::EWidgetProperty_Image, m_shownHeroPath );
        heroImage->SetProperty( GUI::EWidgetProperty_SubRect, CHeroArtPlacement::SubRectText( m_cropX, m_cropY, m_cropWidth, m_cropHeight ) );
        heroImage->SetProperty( GUI::EWidgetProperty_Visible, "true" );
        CHeroArtPlacement::MapSafeArea( hero, imageWidth, imageHeight, panelWidth, panelHeight, m_safeX, m_safeY, m_safeWidth, m_safeHeight );
    }
    else
    {
        if ( GUCEF_NULL != heroImage )
        {
            heroImage->SetProperty( GUI::EWidgetProperty_Visible, "false" );
            heroImage->SetProperty( GUI::EWidgetProperty_Image, "" );
            heroImage->SetProperty( GUI::EWidgetProperty_SubRect, "" );
        }
        m_cropX = m_cropY = 0;
        m_cropWidth = m_cropHeight = 0;
        CHeroArtPlacement::GetDefaultSafeArea( panelWidth, panelHeight, m_safeX, m_safeY, m_safeWidth, m_safeHeight );
    }

    // the accent bar, in the accent colour of the product
    GUI::CWidget* bar = GetWidget( "AccentBar" );
    if ( GUCEF_NULL != bar )
    {
        PRODMANGUI::CAccentColour accent;
        const CORE::CString accentText = m_accent.IsNULLOrEmpty() ? CORE::CString( DefaultAccentColour ) : m_accent;
        if ( !accent.SetFromText( accentText ) )
            accent.SetFromText( DefaultAccentColour );
        bar->SetProperty( GUI::EWidgetProperty_BackgroundColour, accent.GetColour().ToString() );
    }

    // the text in the safe area: the logo or the name, then the description, over a veil that keeps the text readable
    const Int32 line = m_lineHeight;
    const Int32 gap = line / 2;
    Int32 top = m_safeY;
    const Int32 sx = m_safeX;
    const Int32 sw = (Int32) m_safeWidth;
    Int32 bottom = m_safeY + (Int32) m_safeHeight;
    // the line of notice has its room at the foot of the panel: the text stays above it
    if ( !m_notice.IsNULLOrEmpty() )
    {
        const Int32 noticeTop = (Int32) panelHeight - line - 20;
        if ( bottom > noticeTop - 6 )
            bottom = noticeTop - 6;
    }

    m_logoShown = false;
    m_shownLogoPath.Clear();
    GUI::CWidget* logo = GetWidget( "Logo" );
    if ( hasArt && !art.GetLogoPath().IsNULLOrEmpty() )
    {
        const CORE::CString logoPath = MakePath( art.GetLogoPath() );
        UInt32 logoWidth = 0;
        UInt32 logoHeight = 0;
        if ( logoPath != m_brokenPath && LoadImagePath( logoPath, logoWidth, logoHeight ) )
        {
            m_logoShown = true;
            m_shownLogoPath = logoPath;
        }
        else
        if ( logoPath != m_brokenPath )
        {
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "HeroPanel: The logo \"" << logoPath << "\" cannot be used and is skipped" );
            ++m_skipped;
        }
    }
    if ( GUCEF_NULL != logo )
    {
        if ( m_logoShown )
        {
            Int32 logoBox = (Int32) m_safeHeight / 3;
            if ( logoBox > line * 6 )
                logoBox = line * 6;
            if ( logoBox < line * 2 )
                logoBox = line * 2;
            logo->SetProperty( GUI::EWidgetProperty_Image, m_shownLogoPath );
            logo->SetProperty( GUI::EWidgetProperty_Tooltip, m_name );
            SetPlacement( "Logo", sx, top, sw, logoBox );
            logo->SetProperty( GUI::EWidgetProperty_Visible, "true" );
            top += logoBox + gap;
        }
        else
        {
            logo->SetProperty( GUI::EWidgetProperty_Visible, "false" );
        }
    }

    const bool hasName = !m_name.IsNULLOrEmpty();
    const Int32 nameHeight = line * 2 + gap;
    SetLabel( "ProductName", m_name, hasName && !m_logoShown );
    if ( hasName && !m_logoShown )
    {
        SetPlacement( "ProductName", sx, top, sw, nameHeight );
        top += nameHeight + gap / 2;
    }
    const Int32 textHeight = bottom - top;
    const bool hasText = !m_description.IsNULLOrEmpty() && textHeight >= line;
    SetLabel( "ProductText", m_description, hasText );
    if ( hasText )
        SetPlacement( "ProductText", sx, top, sw, textHeight < line * 6 ? textHeight : line * 6 );

    GUI::CWidget* shade = GetWidget( "Shade" );
    if ( GUCEF_NULL != shade )
    {
        const bool shaded = hasName || m_logoShown || hasText;
        // the veil stays inside the panel
        Int32 shadeLeft = sx - gap < 0 ? 0 : sx - gap;
        Int32 shadeTop = m_safeY - gap < 0 ? 0 : m_safeY - gap;
        Int32 shadeRight = sx + sw + gap > (Int32) panelWidth ? (Int32) panelWidth : sx + sw + gap;
        Int32 shadeBottom = bottom + gap > (Int32) panelHeight ? (Int32) panelHeight : bottom + gap;
        SetPlacement( "Shade", shadeLeft, shadeTop, shadeRight - shadeLeft, shadeBottom - shadeTop );
        shade->SetProperty( GUI::EWidgetProperty_Visible, shaded && m_heroShown ? "true" : "false" );
    }

    // the badge of a store-managed product and the notice
    SetLabel( "StoreBadge", m_storeBadge, !m_storeBadge.IsNULLOrEmpty() );
    GUI::CWidget* notice = GetWidget( "Notice" );
    if ( GUCEF_NULL != notice )
    {
        notice->SetProperty( GUI::EWidgetProperty_StyleClass, m_noticeFailure ? "Failure" : "Notice" );
        notice->SetProperty( GUI::EWidgetProperty_Text, m_notice );
        notice->SetProperty( GUI::EWidgetProperty_Tooltip, m_notice );
        notice->SetProperty( GUI::EWidgetProperty_Visible, m_notice.IsNULLOrEmpty() ? "false" : "true" );
        notice->SetProperty( GUI::EWidgetProperty_Position, "0,16 0," + CORE::ToString( (Int32) panelHeight - line - 20 ) );
        notice->SetProperty( GUI::EWidgetProperty_Size, "1,-32 0," + CORE::ToString( line + 4 ) );
    }
    GUI::CWidget* badge = GetWidget( "StoreBadge" );
    if ( GUCEF_NULL != badge )
        badge->SetProperty( GUI::EWidgetProperty_Size, "0,244 0," + CORE::ToString( line + 6 ) );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHeroPanelForm::GetShownHeroPath( void ) const
{GUCEF_TRACE;

    return m_shownHeroPath;
}

/*-------------------------------------------------------------------------*/

bool
CHeroPanelForm::IsHeroShown( void ) const
{GUCEF_TRACE;

    return m_heroShown;
}

/*-------------------------------------------------------------------------*/

bool
CHeroPanelForm::GetCrop( Int32& x, Int32& y, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    x = m_cropX;
    y = m_cropY;
    width = m_cropWidth;
    height = m_cropHeight;
    return m_heroShown;
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::GetSafeArea( Int32& x, Int32& y, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    x = m_safeX;
    y = m_safeY;
    width = m_safeWidth;
    height = m_safeHeight;
}

/*-------------------------------------------------------------------------*/

bool
CHeroPanelForm::IsLogoShown( void ) const
{GUCEF_TRACE;

    return m_logoShown;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHeroPanelForm::GetAccentColourText( void ) const
{GUCEF_TRACE;

    return m_accent;
}

/*-------------------------------------------------------------------------*/

UInt32
CHeroPanelForm::GetSkippedImageCount( void ) const
{GUCEF_TRACE;

    return m_skipped;
}

/*-------------------------------------------------------------------------*/

UInt32
CHeroPanelForm::GetLayoutCount( void ) const
{GUCEF_TRACE;

    return m_layoutCount;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHeroPanelForm::GetNameText( void )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "ProductName" );
    return GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Visible ) ? widget->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHeroPanelForm::GetNoticeText( void )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "Notice" );
    return GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Visible ) ? widget->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHeroPanelForm::GetBadgeText( void )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "StoreBadge" );
    return GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Visible ) ? widget->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::OnFeedChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_dirty = true;
    m_brokenPath.Clear();
}

/*-------------------------------------------------------------------------*/

void
CHeroPanelForm::OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // a change of the shape of the panel, of the art or of the product is worked out at the start of the frame
    Refresh();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHeroPanelForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CHeroPanelForm";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

