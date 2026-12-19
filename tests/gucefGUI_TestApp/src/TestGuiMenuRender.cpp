/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GUI_CRADIALMENU_H
#include "gucefGUI_CRadialMenu.h"
#define GUCEF_GUI_CRADIALMENU_H
#endif /* GUCEF_GUI_CRADIALMENU_H ? */

#ifndef GUCEF_GUI_CLISTMENU_H
#include "gucefGUI_CListMenu.h"
#define GUCEF_GUI_CLISTMENU_H
#endif /* GUCEF_GUI_CLISTMENU_H ? */

#include "gucefGUI_TestCommon.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef GUI::CMenuItem TItem;
typedef CORE::CString TString;
typedef GUI::TGuiContextPtr ( *TContextFactory )( void );

const Int32 Width = 640;
const Int32 Height = 480;

/** The drawings of the default menu skins, by skin name */
const char* const SkinNames[ 11 ] = { "gucefGUI.menu.item.tile", "gucefGUI.menu.item.round", "gucefGUI.menu.wedge", "gucefGUI.menu.hub",
                                      "gucefGUI.menu.label", "gucefGUI.menu.hold", "gucefGUI.menu.tether", "gucefGUI.menu.icons",
                                      "gucefGUI.menu.list.panel", "gucefGUI.menu.list.sheet", "gucefGUI.menu.list.row" };

GUI::CColour
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return GUI::CColour( data[ 0 ], data[ 1 ], data[ 2 ], data[ 3 ] );
}

bool
SameRgb( const GUI::CColour& a, const GUI::CColour& b )
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

/** The share of pixels (0 to 1) that differ by more than 'tolerance' in a channel */
Float32
DifferentShare( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b, Int32 tolerance )
{
    UInt32 different = 0;
    for ( Int32 y=0; y<Height; ++y )
    {
        for ( Int32 x=0; x<Width; ++x )
        {
            const GUI::CColour p = PixelAt( a, x, y );
            const GUI::CColour q = PixelAt( b, x, y );
            if ( abs( (Int32) p.r - (Int32) q.r ) > tolerance || abs( (Int32) p.g - (Int32) q.g ) > tolerance || abs( (Int32) p.b - (Int32) q.b ) > tolerance )
                ++different;
        }
    }
    return (Float32) different / (Float32) ( Width * Height );
}

/*
 *  A PNG of a capture for a person to look at, written when GUCEF_TEST_SHOT_DIR names a directory:
 *  RGBA scan lines in stored deflate blocks
 */

UInt32
Crc32( const UInt8* data, size_t size, UInt32 crc )
{
    static UInt32 table[ 256 ];
    static bool tableMade = false;
    if ( !tableMade )
    {
        for ( UInt32 n=0; n<256; ++n )
        {
            UInt32 c = n;
            for ( UInt32 k=0; k<8; ++k )
                c = ( c & 1 ) ? 0xedb88320u ^ ( c >> 1 ) : c >> 1;
            table[ n ] = c;
        }
        tableMade = true;
    }
    crc = ~crc;
    for ( size_t i=0; i<size; ++i )
        crc = table[ ( crc ^ data[ i ] ) & 0xff ] ^ ( crc >> 8 );
    return ~crc;
}

void
Put32( GUCEF::vector< UInt8 >& out, UInt32 value )
{
    out.push_back( (UInt8) ( value >> 24 ) );
    out.push_back( (UInt8) ( value >> 16 ) );
    out.push_back( (UInt8) ( value >> 8 ) );
    out.push_back( (UInt8) value );
}

void
PutChunk( GUCEF::vector< UInt8 >& out, const char* type, const GUCEF::vector< UInt8 >& data )
{
    Put32( out, (UInt32) data.size() );
    GUCEF::vector< UInt8 > body( type, type + 4 );
    body.insert( body.end(), data.begin(), data.end() );
    out.insert( out.end(), body.begin(), body.end() );
    Put32( out, Crc32( &body[ 0 ], body.size(), 0 ) );
}

bool
WriteShot( const IMAGE::TPixelMapPtr& pixels, const TString& name )
{
    TString directory = CORE::GetEnv( "GUCEF_TEST_SHOT_DIR" );
    if ( directory.IsNULLOrEmpty() || pixels.IsNULL() )
        return false;
    UInt32 width = pixels->GetWidthInPixels();
    UInt32 height = pixels->GetHeightInPixels();
    const UInt8* rgba = static_cast< const UInt8* >( pixels->GetDataPtr() );

    GUCEF::vector< UInt8 > raw;
    raw.reserve( (size_t) height * ( width * 4 + 1 ) );
    for ( UInt32 y=0; y<height; ++y )
    {
        raw.push_back( 0 );
        raw.insert( raw.end(), rgba + (size_t) y * width * 4, rgba + (size_t) ( y + 1 ) * width * 4 );
    }
    GUCEF::vector< UInt8 > zlib;
    zlib.push_back( 0x78 );
    zlib.push_back( 0x01 );
    size_t position = 0;
    UInt32 a = 1, b = 0;
    for ( size_t i=0; i<raw.size(); ++i )
    {
        a = ( a + raw[ i ] ) % 65521;
        b = ( b + a ) % 65521;
    }
    do
    {
        size_t count = raw.size() - position;
        if ( count > 65535 )
            count = 65535;
        bool last = position + count >= raw.size();
        zlib.push_back( last ? 1 : 0 );
        zlib.push_back( (UInt8) ( count & 0xff ) );
        zlib.push_back( (UInt8) ( count >> 8 ) );
        zlib.push_back( (UInt8) ( ~count & 0xff ) );
        zlib.push_back( (UInt8) ( ( ~count >> 8 ) & 0xff ) );
        zlib.insert( zlib.end(), raw.begin() + position, raw.begin() + position + count );
        position += count;
    }
    while ( position < raw.size() );
    Put32( zlib, ( b << 16 ) | a );

    GUCEF::vector< UInt8 > header;
    Put32( header, width );
    Put32( header, height );
    header.push_back( 8 );
    header.push_back( 6 );
    header.push_back( 0 );
    header.push_back( 0 );
    header.push_back( 0 );

    GUCEF::vector< UInt8 > png;
    static const UInt8 signature[ 8 ] = { 0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a };
    png.insert( png.end(), signature, signature + 8 );
    PutChunk( png, "IHDR", header );
    PutChunk( png, "IDAT", zlib );
    PutChunk( png, "IEND", GUCEF::vector< UInt8 >() );

    TString path = directory;
    CORE::AppendToPath( path, name + ".png" );
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && png.size() == file.Write( &png[ 0 ], 1, (UInt32) png.size() );
}

/** info (primary, N), ok NE, settings E, search SE (disabled), delete S (consequential), copy W, share NW; SW is empty */
void
MakeModel( GUI::CMenuModel& model )
{
    model.Clear();
    model.SetSubject( "Test article" );
    model.SetSubjectDetail( "Generic item" );
    model.AddItem( TItem( "info", "Info", "info", TItem::COMPASS_N ) ).SetRole( TItem::ROLE_PRIMARY );
    model.AddItem( TItem( "ok", "OK", "ok", TItem::COMPASS_NE ) );
    model.AddItem( TItem( "settings", "Settings", "settings", TItem::COMPASS_E ) );
    model.AddItem( TItem( "search", "Search", "search", TItem::COMPASS_SE ) ).SetEnabled( false, "Nothing to search" );
    model.AddItem( TItem( "delete", "Delete", "delete", TItem::COMPASS_S ) ).SetRole( TItem::ROLE_CONSEQUENTIAL );
    model.AddItem( TItem( "copy", "Copy", "copy", TItem::COMPASS_W ) ).SetSeparatorBefore( true );
    model.AddItem( TItem( "share", "Share", "share", TItem::COMPASS_NW ) ).SetChecked( true );
}

/** A context of a driver with the dark theme, the default menu skins, a screen, a radial and a list menu */
class CMenuRenderScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CRadialMenu* radial;
    GUI::CListMenu* list;
    bool skinsLoaded;

    explicit CMenuRenderScene( TContextFactory factory )
        : contextPtr( factory() )
        , context( GUCEF_NULL )
        , radial( GUCEF_NULL )
        , list( GUCEF_NULL )
        , skinsLoaded( false )
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        context->RegisterFont( "Test", MakeTestFont( 7, 12 ) );
        CORE::CDataNode theme( "Theme" );
        GUI::BuildDarkTheme( theme, "Test" );
        if ( LoadLayoutCodecs() && GUI::CGuiGlobal::Instance()->MountData() )
        {
            GUI::AddDefaultMenuSkins( theme, "gucefGUI/skins/menus" );
            skinsLoaded = true;
        }
        context->SetTheme( theme );
        if ( skinsLoaded )
        {
            for ( UInt32 i=0; i<11; ++i )
                skinsLoaded = skinsLoaded && context->HasVectorDrawing( SkinNames[ i ] );
        }
        GUI::CWidget* screen = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
        screen->SetProperty( "Size", "1,0 1,0" );
        context->ShowRoot( screen, false );
        radial = GUI::CWidget::As< GUI::CRadialMenu >( context->CreateWidget( "RadialMenu", "Radial", GUCEF_NULL ) );
        list = GUI::CWidget::As< GUI::CListMenu >( context->CreateWidget( "ListMenu", "List", GUCEF_NULL ) );
    }

    bool IsValid( void ) const { return GUCEF_NULL != radial && GUCEF_NULL != list; }

    bool Capture( IMAGE::TPixelMapPtr& pixels )
    {
        context->RenderFrame( 16 );
        return context->CaptureFrame( pixels ) && !pixels.IsNULL() && Width == (Int32) pixels->GetWidthInPixels();
    }

    /** state 0: a key-opened ring with the focus on E; 1: a gamepad hold half way on the consequential item; 2: a touch ring with the hold */
    bool RenderRadial( const char* style, UInt32 state, IMAGE::TPixelMapPtr& pixels )
    {
        GUI::CMenuModel model;
        MakeModel( model );
        radial->SetProperty( "RadialStyle", style );
        radial->SetOpeningInputDevice( 2 == state ? GUI::MENUINPUTDEVICE_TOUCH : GUI::MENUINPUTDEVICE_MOUSE );
        radial->SetModel( model );
        bool ok = false;
        if ( 0 == state )
        {
            ok = radial->ShowAtPoint( 300, 230, GUI::MENUOPENTRIGGER_KEY );
            radial->SetFocusedItem( "settings" );
            radial->AdvanceTime( 600 );
            ok = ok && Capture( pixels );
        }
        else
        if ( 1 == state )
        {
            ok = radial->ShowAtPoint( 300, 230, GUI::MENUOPENTRIGGER_GAMEPAD );
            radial->AdvanceTime( 600 );
            radial->SetFocusedItem( "delete" );
            radial->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            radial->AdvanceTime( 284 );
            ok = ok && Capture( pixels );
            radial->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
        }
        else
        {
            ok = radial->ShowAtPoint( 320, 240, GUI::MENUOPENTRIGGER_RELEASED );
            radial->AdvanceTime( 600 );
            const GUI::CRect item = radial->GetLayout().GetItemRect( 4 );
            radial->HandlePointer( GUI::MENUPOINTER_DOWN, GUI::MENUINPUTDEVICE_TOUCH, 1, item.left + item.width / 2, item.top + item.height / 2, GUI::MOUSEBUTTON_LEFT );
            radial->AdvanceTime( 284 );
            ok = ok && Capture( pixels );
            radial->HandlePointer( GUI::MENUPOINTER_CANCEL, GUI::MENUINPUTDEVICE_TOUCH, 1, 0, 0, GUI::MOUSEBUTTON_LEFT );
        }
        radial->Close();
        return ok;
    }

    /** state 0: at a point with the focus on E; 1: a gamepad hold half way on the consequential row */
    bool RenderList( UInt32 state, IMAGE::TPixelMapPtr& pixels )
    {
        GUI::CMenuModel model;
        MakeModel( model );
        list->SetModel( model );
        bool ok = list->ShowAtPoint( 180, 60, 0 == state ? GUI::MENUOPENTRIGGER_KEY : GUI::MENUOPENTRIGGER_GAMEPAD );
        list->SetFocusedItem( 0 == state ? "settings" : "delete" );
        if ( 1 == state )
        {
            list->HandleAccept( true, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
            list->AdvanceTime( 284 );
        }
        ok = ok && Capture( pixels );
        if ( 1 == state )
            list->HandleAccept( false, GUI::MENUINPUTDEVICE_GAMEPAD, 1 );
        list->Close();
        return ok;
    }
};

const char* const Styles[ 3 ] = { "Tile", "Round", "Wedge" };
const char* const StateNames[ 3 ] = { "focus", "hold", "touch" };

/** Renders every style and the list in a context of the driver, writes the pictures, compares with the reference pictures when given */
void
RenderMenus( const char* driverName, TContextFactory factory, GUCEF::vector< IMAGE::TPixelMapPtr >* reference, GUCEF::vector< IMAGE::TPixelMapPtr >& pictures )
{
    CMenuRenderScene scene( factory );
    ASSERT_TRUE( scene.IsValid() );
    if ( !scene.IsValid() )
        return;
    ASSERT_TRUE( scene.skinsLoaded );
    TString driver = TString( driverName ).Lowercase();

    IMAGE::TPixelMapPtr empty;
    ASSERT_TRUE( scene.Capture( empty ) );
    const GUI::CColour background = PixelAt( empty, 5, 5 );

    for ( UInt32 s=0; s<3; ++s )
    {
        for ( UInt32 state=0; state<3; ++state )
        {
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( scene.RenderRadial( Styles[ s ], state, pixels ) );
            if ( pixels.IsNULL() )
                continue;
            WriteShot( pixels, "menu_" + TString( Styles[ s ] ).Lowercase() + "_" + StateNames[ state ] + "_" + driver );
            pictures.push_back( pixels );
            // the focused item is drawn (a quarter down its box is inside the body of every style), the corner is the screen
            const GUI::CRadialLayout& layout = scene.radial->GetLayout();
            const GUI::CRect focus = layout.GetItemRect( 0 == state ? 2 : 4 );
            ASSERT_FALSE( SameRgb( background, PixelAt( pixels, focus.left + focus.width / 2, focus.top + focus.height / 4 ) ) );
            ASSERT_TRUE( SameRgb( background, PixelAt( pixels, 2, Height - 3 ) ) );
            if ( GUCEF_NULL != reference && pictures.size() <= reference->size() )
            {
                const Float32 share = DifferentShare( ( *reference )[ pictures.size() - 1 ], pixels, 40 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Menu render " << driverName << " " << Styles[ s ] << " " << StateNames[ state ] << ": " << share * 100.0f << " % of the pixels differ from the reference" );
                ASSERT_TRUE( share < 0.03f );
            }
        }
    }
    for ( UInt32 state=0; state<2; ++state )
    {
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( scene.RenderList( state, pixels ) );
        if ( pixels.IsNULL() )
            continue;
        WriteShot( pixels, "menu_list_" + TString( StateNames[ state ] ) + "_" + driver );
        pictures.push_back( pixels );
        const GUI::CRect panel = scene.list->GetPanelRect();
        ASSERT_FALSE( SameRgb( background, PixelAt( pixels, panel.left + 3, panel.top + panel.height / 2 ) ) );
        if ( GUCEF_NULL != reference && pictures.size() <= reference->size() )
        {
            const Float32 share = DifferentShare( ( *reference )[ pictures.size() - 1 ], pixels, 40 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Menu render " << driverName << " list " << StateNames[ state ] << ": " << share * 100.0f << " % of the pixels differ from the reference" );
            ASSERT_TRUE( share < 0.03f );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiMenuRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.MenuRender" );

    GUCEF_TESTFW_TESTCASE( "Menu render: the default menu drawings load and are registered with a theme" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( !LoadLayoutCodecs() || !GUI::CGuiGlobal::Instance()->MountData() )
            GUCEF_TESTFW_SKIP( "no JSON codec or no data of gucefGUI" );
        CORE::CDataNode theme( "Theme" );
        GUI::AddDefaultMenuSkins( theme, "gucefGUI/skins/menus" );
        ASSERT_TRUE( 11 == theme.FindChildrenOfType( "Skin" ).size() );
        ASSERT_TRUE( context->SetTheme( theme ) );
        for ( UInt32 i=0; i<11; ++i )
        {
            ASSERT_TRUE( context->HasVectorDrawing( SkinNames[ i ] ) );
            const GUI::CISkin* skin = context->FindSkin( SkinNames[ i ] );
            ASSERT_TRUE( GUCEF_NULL != skin && "vector" == skin->GetKind() );
        }
    }
    catch ( const TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF::vector< IMAGE::TPixelMapPtr > reference;
    GUCEF_TESTFW_TESTCASE( "Menu render (Null): the three radial styles in focus, hold and touch states and the list, drawn by the software reference renderer (pictures with GUCEF_TEST_SHOT_DIR)" )
    try
    {
        RenderMenus( "Null", &CreateNullContext, GUCEF_NULL, reference );
        ASSERT_TRUE( 11 == reference.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu render (ImGui): the same scenes through Dear ImGui in an offscreen window, close to the reference" )
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    GUCEF_TESTFW_SKIP( "the ImGui driver is not part of the web build of this test" );
    #endif
    try
    {
        GUI::TGuiContextPtr probe = CreateImGuiContext();
        if ( probe.IsNULL() )
            GUCEF_TESTFW_SKIP( "there is no ImGui driver, no FreeType font plugin or no offscreen window" );
        probe.Unlink();
        GUCEF::vector< IMAGE::TPixelMapPtr > pictures;
        RenderMenus( "ImGui", &CreateImGuiContext, &reference, pictures );
        ASSERT_TRUE( 11 == pictures.size() );
    }
    catch ( const TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Menu render (RmlUi): the same scenes through RmlUi in an offscreen window, close to the reference" )
    try
    {
        GUI::TGuiContextPtr probe = CreateRmlUiContext();
        if ( probe.IsNULL() )
            GUCEF_TESTFW_SKIP( "there is no RmlUi driver or no window to draw in" );
        probe.Unlink();
        GUCEF::vector< IMAGE::TPixelMapPtr > pictures;
        RenderMenus( "RmlUi", &CreateRmlUiContext, &reference, pictures );
        ASSERT_TRUE( 11 == pictures.size() );
    }
    catch ( const TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
