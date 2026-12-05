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

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#include "gucefPRODMAN_CContentProductArt.h"
#define GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#endif /* GUCEF_PRODMAN_CCONTENTPRODUCTART_H ? */

#ifndef GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#include "gucefPRODMAN_CResolvedNewsItem.h"
#define GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H
#endif /* GUCEF_PRODMAN_CRESOLVEDNEWSITEM_H ? */

#ifndef GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H
#include "gucefPRODMAN_CIEntitlementProvider.h"
#define GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H
#endif /* GUCEF_PRODMAN_CIENTITLEMENTPROVIDER_H ? */

#include "Launcher_CLauncherCommandLine.h"
#include "Launcher_CLauncherShots.h"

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

const char* const CLauncherShots::ProductNebula = "nebula-run";
const char* const CLauncherShots::ProductFrontier = "nebula-run-frontier";
const char* const CLauncherShots::ProductHarbor = "iron-harbor";
const char* const CLauncherShots::ProductForge = "sky-forge";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

UInt32
Mask( PRODMAN::CProductStatus::TProductAction action )
{
    return 1U << (UInt32) action;
}

/*-------------------------------------------------------------------------*/

struct SArtSpec
{
    const char* productId;
    const char* accent;
    UInt8 baseRed;
    UInt8 baseGreen;
    UInt8 baseBlue;
    UInt32 focalX;      /**< permille */
    UInt32 focalY;
};

const SArtSpec g_art[] =
{
    { "nebula-run", "#E0603A", 38, 20, 70, 680, 400 },
    { "nebula-run-frontier", "#D4A02E", 60, 40, 24, 600, 450 },
    { "iron-harbor", "#3AA0E0", 14, 40, 70, 300, 500 },
    { "sky-forge", "#58C078", 14, 58, 46, 540, 380 }
};

const UInt32 g_artCount = (UInt32) ( sizeof( g_art ) / sizeof( g_art[ 0 ] ) );

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
MakePixels( UInt32 width, UInt32 height )
{
    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
}

/*-------------------------------------------------------------------------*/

UInt8
Clamp( Int32 value )
{
    return (UInt8) ( value < 0 ? 0 : ( value > 255 ? 255 : value ) );
}

/*-------------------------------------------------------------------------*/

/** A gradient with a sun at the focal point, so a crop that loses the focal point is visible in the capture */
IMAGE::TPixelMapPtr
MakeHero( const SArtSpec& spec, UInt32 width, UInt32 height )
{
    IMAGE::TPixelMapPtr pixels = MakePixels( width, height );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    const Int32 fx = (Int32) ( (UInt64) width * spec.focalX / 1000 );
    const Int32 fy = (Int32) ( (UInt64) height * spec.focalY / 1000 );
    const Int32 radius = (Int32) ( height / 7 );
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x )
        {
            UInt8* p = data + ( (size_t) y * width + x ) * 4;
            const Int32 shade = (Int32) ( y * 60 / height ) - (Int32) ( x * 20 / width );
            Int32 red = spec.baseRed + shade + ( ( (Int32) x / 48 + (Int32) y / 48 ) % 2 ? 4 : 0 );
            Int32 green = spec.baseGreen + shade + ( ( (Int32) x / 48 + (Int32) y / 48 ) % 2 ? 4 : 0 );
            Int32 blue = spec.baseBlue + shade;
            const Int32 dx = (Int32) x - fx;
            const Int32 dy = (Int32) y - fy;
            const Int32 distance2 = dx * dx + dy * dy;
            if ( distance2 < radius * radius )
            {
                red = 250;
                green = 214;
                blue = 150;
            }
            else
            if ( distance2 < ( radius * 2 ) * ( radius * 2 ) )
            {
                red += 24;
                green += 20;
                blue += 10;
            }
            p[ 0 ] = Clamp( red );
            p[ 1 ] = Clamp( green );
            p[ 2 ] = Clamp( blue );
            p[ 3 ] = 255;
        }
    }
    return pixels;
}

/*-------------------------------------------------------------------------*/

/** A logo: bars in the accent colour on nothing */
IMAGE::TPixelMapPtr
MakeLogo( const CORE::CString& accent, UInt32 width, UInt32 height )
{
    IMAGE::TPixelMapPtr pixels = MakePixels( width, height );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    GUI::CColour colour( 230, 100, 50, 255 );
    GUI::CColour::FromString( accent, colour );
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x )
        {
            UInt8* p = data + ( (size_t) y * width + x ) * 4;
            const bool inFrame = x > width / 20 && x < width - width / 20 && y > height / 6 && y < height - height / 6;
            const bool bar = inFrame && ( ( x / ( width / 12 ) ) % 2 == 0 ) && y > height / 3;
            const bool top = inFrame && y < height / 3 + height / 12 && y > height / 3;
            if ( bar || top )
            {
                p[ 0 ] = colour.r;
                p[ 1 ] = colour.g;
                p[ 2 ] = colour.b;
                p[ 3 ] = 255;
            }
            else
            {
                p[ 0 ] = p[ 1 ] = p[ 2 ] = p[ 3 ] = 0;
            }
        }
    }
    return pixels;
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
MakeCard( UInt8 red, UInt8 green, UInt8 blue, UInt32 width, UInt32 height )
{
    IMAGE::TPixelMapPtr pixels = MakePixels( width, height );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x )
        {
            UInt8* p = data + ( (size_t) y * width + x ) * 4;
            const Int32 shade = (Int32) ( x * 50 / width ) - (Int32) ( y * 30 / height );
            p[ 0 ] = Clamp( red + shade );
            p[ 1 ] = Clamp( green + shade );
            p[ 2 ] = Clamp( blue + shade );
            p[ 3 ] = 255;
        }
    }
    return pixels;
}

/*-------------------------------------------------------------------------*/

bool
WritePng( VFS::CVFS& vfs, const IMAGE::TPixelMapPtr& pixels, const CORE::CString& vfsPath, CORE::CString& problem )
{
    CORE::CDynamicBuffer png;
    if ( !IMAGE::CPngImageCodec::EncodePixelMap( *pixels, png, problem ) )
        return false;
    const CORE::CString folder = CORE::StripFilename( vfsPath ).ReplaceChar( '\\', '/' );
    if ( !folder.IsNULLOrEmpty() && !vfs.DirExists( folder ) && !vfs.CreateDir( folder ) )
    {
        problem = "the folder \"" + folder + "\" cannot be made";
        return false;
    }
    if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, vfsPath, png ) )
    {
        problem = "the file \"" + vfsPath + "\" cannot be written";
        return false;
    }
    return true;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLauncherShots::CLauncherShots( void )
    : m_state()
    , m_products()
    , m_news()
    , m_loading( false )
    , m_offline( false )
    , m_storeManaged( false )
    , m_downloads( false )
    , m_selfUpdate( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherShots::~CLauncherShots()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLauncherShots::WriteArt( VFS::CVFS& vfs, const CORE::CString& vfsFolder, CORE::CString& problem )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<g_artCount; ++i )
    {
        const SArtSpec& spec = g_art[ i ];
        const CORE::CString base = vfsFolder + '/' + spec.productId;
        if ( !WritePng( vfs, MakeHero( spec, 1600, 900 ), base + "/hero-16x9.png", problem ) ||
             !WritePng( vfs, MakeHero( spec, 2100, 900 ), base + "/hero-21x9.png", problem ) ||
             !WritePng( vfs, MakeLogo( spec.accent, 480, 160 ), base + "/logo.png", problem ) ||
             !WritePng( vfs, MakeLogo( spec.accent, 96, 96 ), base + "/icon.png", problem ) )
            return false;
    }
    const CORE::CString news = vfsFolder + "/news";
    if ( !WritePng( vfs, MakeCard( 120, 60, 40, 640, 320 ), news + "/launch.png", problem ) ||
         !WritePng( vfs, MakeCard( 40, 90, 120, 640, 320 ), news + "/update.png", problem ) ||
         !WritePng( vfs, MakeCard( 60, 120, 80, 640, 320 ), news + "/event.png", problem ) )
        return false;
    return true;
}

void
CLauncherShots::MakeProductArt( PRODMAN::CContentProductArt::TVector& products )
{GUCEF_TRACE;

    products.clear();
    for ( UInt32 i=0; i<g_artCount; ++i )
    {
        const SArtSpec& spec = g_art[ i ];
        PRODMAN::CContentProductArt art;
        art.SetProductId( spec.productId );
        art.SetAccentColour( spec.accent );
        art.SetLogoPath( CORE::CString( spec.productId ) + "/logo.png" );
        art.SetIconPath( CORE::CString( spec.productId ) + "/icon.png" );
        for ( UInt32 shape=0; shape<2; ++shape )
        {
            PRODMAN::CContentHeroImage hero;
            hero.SetPath( CORE::CString( spec.productId ) + ( 0 == shape ? "/hero-16x9.png" : "/hero-21x9.png" ) );
            hero.SetAspectWidth( 0 == shape ? 16 : 21 );
            hero.SetAspectHeight( 0 == shape ? 9 : 9 );
            hero.SetFocalX( spec.focalX );
            hero.SetFocalY( spec.focalY );
            hero.SetSafeX( 40 );
            hero.SetSafeY( 520 );
            hero.SetSafeWidth( 0 == shape ? 380 : 300 );
            hero.SetSafeHeight( 420 );
            art.AddHero( hero );
        }
        products.push_back( art );
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherShots::MakeProducts( PRODMAN::CProductStatus::TProductState state )
{GUCEF_TRACE;

    m_products.clear();
    typedef PRODMAN::CProductStatus TStatus;

    TStatus nebula;
    nebula.SetProductId( ProductNebula );
    nebula.SetName( "Nebula Run" );
    nebula.SetDescription( "Chart a course through the nebula, trade with the stations on the rim and outrun the patrols that want your cargo." );
    nebula.SetChannel( "stable" );
    nebula.SetState( state );
    nebula.SetLastKnownState( state );
    nebula.SetAggregateState( state );
    nebula.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_OWNED );
    nebula.SetChildCount( 1 );
    nebula.SetLaunchable( true );
    nebula.SetInstalledVersion( "1.2.0" );
    nebula.SetInstalledSequence( 12 );
    nebula.SetAvailableVersion( "1.2.0" );
    nebula.SetAvailableSequence( 12 );
    UInt32 actions = 0;
    switch ( state )
    {
        case TStatus::PRODUCTSTATE_UPDATE_AVAILABLE :
            nebula.SetAvailableVersion( "1.3.0" );
            nebula.SetAvailableSequence( 13 );
            nebula.SetBytesTotal( 1288490188ULL );
            actions = Mask( TStatus::PRODUCTACTION_UPDATE ) | Mask( TStatus::PRODUCTACTION_REPAIR );
            break;
        case TStatus::PRODUCTSTATE_DOWNLOADING :
            nebula.SetAvailableVersion( "1.3.0" );
            nebula.SetAvailableSequence( 13 );
            nebula.SetPhaseText( "Downloading" );
            nebula.SetBytesTotal( 10737418240ULL );
            nebula.SetBytesDone( 6657199308ULL );
            nebula.SetBytesPerSecond( 12.4 * 1048576.0 );
            nebula.SetEtaMs( 5 * 60 * 1000 + 40000 );
            actions = Mask( TStatus::PRODUCTACTION_PAUSE );
            break;
        case TStatus::PRODUCTSTATE_APPLYING :
            nebula.SetAvailableVersion( "1.3.0" );
            nebula.SetAvailableSequence( 13 );
            nebula.SetPhaseText( "Applying" );
            nebula.SetBytesTotal( 10737418240ULL );
            nebula.SetBytesDone( 10737418240ULL );
            break;
        case TStatus::PRODUCTSTATE_READY :
            actions = Mask( TStatus::PRODUCTACTION_PLAY ) | Mask( TStatus::PRODUCTACTION_REPAIR );
            break;
        case TStatus::PRODUCTSTATE_RUNNING :
            break;
        case TStatus::PRODUCTSTATE_FAILED :
            nebula.SetLastError( "not enough free space on the drive" );
            nebula.SetRetryCount( 3 );
            actions = Mask( TStatus::PRODUCTACTION_RETRY ) | Mask( TStatus::PRODUCTACTION_REPAIR );
            break;
        case TStatus::PRODUCTSTATE_UNAVAILABLE :
            nebula.SetLastKnownState( TStatus::PRODUCTSTATE_READY );
            nebula.SetLastError( "no repository can be reached" );
            actions = Mask( TStatus::PRODUCTACTION_PLAY );
            break;
        default :
            break;
    }
    nebula.SetActions( actions );
    m_products.push_back( nebula );

    TStatus frontier;
    frontier.SetProductId( ProductFrontier );
    frontier.SetName( "Nebula Run: Frontier" );
    frontier.SetDescription( "The expansion: ten new sectors and the frontier fleets." );
    frontier.SetParentId( ProductNebula );
    frontier.SetState( TStatus::PRODUCTSTATE_NOT_INSTALLED );
    frontier.SetLastKnownState( TStatus::PRODUCTSTATE_NOT_INSTALLED );
    frontier.SetAggregateState( TStatus::PRODUCTSTATE_NOT_INSTALLED );
    frontier.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_OWNED );
    frontier.SetAvailableVersion( "1.0.0" );
    frontier.SetBytesTotal( 2147483648ULL );
    frontier.SetActions( Mask( TStatus::PRODUCTACTION_INSTALL ) );
    m_products.push_back( frontier );

    TStatus harbor;
    harbor.SetProductId( ProductHarbor );
    harbor.SetName( "Iron Harbor" );
    harbor.SetDescription( "Build a port city from the first pier to the last crane." );
    harbor.SetChannel( "stable" );
    harbor.SetState( TStatus::PRODUCTSTATE_READY );
    harbor.SetLastKnownState( TStatus::PRODUCTSTATE_READY );
    harbor.SetAggregateState( TStatus::PRODUCTSTATE_READY );
    harbor.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_OWNED );
    harbor.SetInstalledVersion( "2.0.1" );
    harbor.SetAvailableVersion( "2.0.1" );
    harbor.SetLaunchable( true );
    harbor.SetActions( Mask( TStatus::PRODUCTACTION_PLAY ) );
    m_products.push_back( harbor );

    TStatus forge;
    forge.SetProductId( ProductForge );
    forge.SetName( "Sky Forge" );
    forge.SetDescription( "Forge airships in the clouds." );
    forge.SetChannel( "stable" );
    forge.SetState( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
    forge.SetLastKnownState( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
    forge.SetAggregateState( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
    forge.SetEntitlement( PRODMAN::CIEntitlementProvider::ENTITLEMENT_OWNED );
    forge.SetInstalledVersion( "0.9.0" );
    forge.SetAvailableVersion( "0.9.5" );
    forge.SetLaunchable( true );
    forge.SetActions( Mask( TStatus::PRODUCTACTION_UPDATE ) );
    m_products.push_back( forge );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherShots::Prepare( const CORE::CString& state )
{GUCEF_TRACE;

    if ( !CLauncherCommandLine::IsKnownShotState( state ) )
        return false;
    typedef PRODMAN::CProductStatus TStatus;
    m_state = state;
    m_products.clear();
    m_news.clear();
    m_loading = false;
    m_offline = false;
    m_storeManaged = false;
    m_downloads = false;
    m_selfUpdate = false;

    TStatus::TProductState nebula = TStatus::PRODUCTSTATE_READY;
    bool news = true;
    if ( "loading" == state )
    {
        m_loading = true;
        news = false;
    }
    else
    if ( "product-list" == state )
        m_selfUpdate = true;
    else
    if ( "update-available" == state )
        nebula = TStatus::PRODUCTSTATE_UPDATE_AVAILABLE;
    else
    if ( "downloading" == state )
    {
        nebula = TStatus::PRODUCTSTATE_DOWNLOADING;
        m_downloads = true;
    }
    else
    if ( "applying" == state )
        nebula = TStatus::PRODUCTSTATE_APPLYING;
    else
    if ( "running" == state )
        nebula = TStatus::PRODUCTSTATE_RUNNING;
    else
    if ( "failed" == state )
        nebula = TStatus::PRODUCTSTATE_FAILED;
    else
    if ( "offline" == state )
    {
        nebula = TStatus::PRODUCTSTATE_UNAVAILABLE;
        m_offline = true;
    }
    else
    if ( "store-managed" == state )
        m_storeManaged = true;
    else
    if ( "news-absent" == state )
        news = false;

    if ( !m_loading )
        MakeProducts( nebula );
    if ( m_storeManaged && !m_products.empty() )
    {
        m_products[ 0 ].SetStoreManaged( true );
        m_products[ 0 ].SetStoreId( "examplestore" );
    }

    if ( news )
    {
        PRODMAN::CResolvedNewsItem launch;
        launch.SetId( "launch" );
        launch.SetTitle( "Frontier is out" );
        launch.SetBody( "The **Frontier** expansion adds ten sectors, a new fleet and the long haul contracts.\n\n- ten sectors\n- frontier fleets" );
        launch.SetImagePath( "news/launch.png" );
        launch.SetPriority( 10 );
        launch.SetActionKind( "install-product" );
        launch.SetActionTarget( ProductFrontier );
        m_news.push_back( launch );

        PRODMAN::CResolvedNewsItem update;
        update.SetId( "notes" );
        update.SetTitle( "Update 1.3.0" );
        update.SetBody( "Faster station docking, fixes for the trade screen and a new difficulty option." );
        update.SetImagePath( "news/update.png" );
        update.SetPriority( 5 );
        update.SetActionKind( "open-release-notes" );
        update.SetActionTarget( ProductNebula );
        m_news.push_back( update );

        PRODMAN::CResolvedNewsItem event;
        event.SetId( "event" );
        event.SetTitle( "Harbor festival" );
        event.SetBody( "A week of lantern boats and double rewards in Iron Harbor." );
        event.SetImagePath( "news/event.png" );
        event.SetPriority( 1 );
        event.SetActionKind( "select-product" );
        event.SetActionTarget( ProductHarbor );
        m_news.push_back( event );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherShots::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

const PRODMAN::CProductStatus::TVector&
CLauncherShots::GetProducts( void ) const
{GUCEF_TRACE;

    return m_products;
}

/*-------------------------------------------------------------------------*/

const PRODMAN::CResolvedNewsItem::TVector&
CLauncherShots::GetNews( void ) const
{GUCEF_TRACE;

    return m_news;
}

/*-------------------------------------------------------------------------*/

void
CLauncherShots::Apply( CLauncherShellForm& shell, const CORE::CString& artBasePath, PRODMAN::CContentFeedPtr& feed )
{GUCEF_TRACE;

    CStaticContentFeed* staticFeed = GUCEF_NEW CStaticContentFeed();
    PRODMAN::CContentProductArt::TVector art;
    MakeProductArt( art );
    staticFeed->SetProducts( art );
    staticFeed->SetNews( m_news );
    staticFeed->SetContentSource( PRODMAN::CIContentFeed::CONTENTSOURCE_BUNDLED );
    feed = PRODMAN::CContentFeedPtr( staticFeed );

    shell.SetContentFeed( feed, artBasePath );
    shell.SetNewsRequest( m_storeManaged ? CORE::CString( "examplestore" ) : CORE::CString( "direct" ), "en", "en", false );
    if ( m_storeManaged )
        shell.SetStore( "examplestore", "Example Store" );
    shell.SetInjectedProducts( m_products );
    shell.SetLoading( m_loading );
    shell.SetOffline( m_offline, m_offline ? CORE::CString( "no repository can be reached" ) : CORE::CString::Empty );
    shell.SetConnection( m_loading ? CLauncherShellForm::CONNECTION_CONNECTING : ( m_offline ? CLauncherShellForm::CONNECTION_OFFLINE : CLauncherShellForm::CONNECTION_ONLINE ) );
    shell.RefreshNews( 0 );
    if ( m_selfUpdate )
        shell.SetSelfUpdate( CLauncherShellForm::SELFUPDATEVIEW_AVAILABLE, "0.2.0" );
    if ( m_downloads )
        shell.ShowDownloads( true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

