/*
 *  gucefGUI_TestApp: Test application for the gucefGUI module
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

#include <string.h>
#include <string>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#include "gucefGUI_TestAssetFormSupport.h"
#include "gucefGUI_TestAllocationCounter.h"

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

using namespace GUITEST;

/*-------------------------------------------------------------------------*/

std::string
Number( UInt32 value )
{
    return CORE::UInt32ToString( value ).C_String();
}

/*-------------------------------------------------------------------------*/

/**
 *  The sidecar of a sprite as the photobooth writes it: whole frames of 8 x 6 with the pivot at (4, 5), 3 frames of 100, 50 and 150 ms in 2
 *  directions, looping. Frame f of direction d is a rectangle of 4 x 3 that was cut at (1 + f, 1 + d) and lies at (1 + 5 f, 1) of page d, which is 16 x 8.
 *  At another scale all sizes and places are so many times larger
 */
std::string
MakeSidecar( const std::string& name, UInt32 scale )
{
    static const UInt32 durations[ 3 ] = { 100, 50, 150 };
    std::string text = "{\n\"photobooth\": 1,\n\"image\": { \"file\": \"" + name + "_sheet0.png\", \"width\": " + Number( 8 * scale ) + ", \"height\": " + Number( 6 * scale ) +
                       ", \"colourSpace\": \"srgb\", \"alphaMode\": \"straight\", \"channels\": \"rgba\" },\n\"pivot\": { \"x\": " + Number( 4 * scale ) + ".0, \"y\": " + Number( 5 * scale ) + ".0 },\n" +
                       "\"animation\": { \"name\": \"spin\", \"kind\": \"turntable\", \"frames\": 3, \"directions\": 2, \"loop\": true, \"durationMs\": 300 },\n\"sheets\": [\n";
    for ( UInt32 page=0; page<2; ++page )
        text += "{ \"file\": \"" + name + "_sheet" + Number( page ) + ".png\", \"width\": " + Number( 16 * scale ) + ", \"height\": " + Number( 8 * scale ) + " }" + ( 0 == page ? ",\n" : "\n" );
    text += "],\n\"frames\": [\n";
    for ( UInt32 d=0; d<2; ++d )
        for ( UInt32 f=0; f<3; ++f )
            text += "{ \"file\": \"" + name + "_sheet" + Number( d ) + ".png\", \"x\": " + Number( ( 1 + 5 * f ) * scale ) + ", \"y\": " + Number( scale ) + ", \"width\": " + Number( 4 * scale ) +
                    ", \"height\": " + Number( 3 * scale ) + ", \"pivot\": { \"x\": " + Number( ( 3 - f ) * scale ) + ".0, \"y\": " + Number( ( 4 - d ) * scale ) + ".0 }, \"clip\": \"spin\", \"direction\": " + Number( d ) +
                    ", \"frame\": " + Number( f ) + ", \"durationMs\": " + Number( durations[ f ] ) + ", \"loop\": true, \"sheet\": " + Number( d ) + ", \"trimX\": " + Number( ( 1 + f ) * scale ) + ", \"trimY\": " +
                    Number( ( 1 + d ) * scale ) + ", \"sourceWidth\": " + Number( 8 * scale ) + ", \"sourceHeight\": " + Number( 6 * scale ) + " }" + ( 1 == d && 2 == f ? "\n" : ",\n" );
    return text + "]\n}\n";
}

/*-------------------------------------------------------------------------*/

/** The colour of a frame: another one for every frame and direction */
GUI::CColour
ColourOf( UInt32 frame, UInt32 direction )
{
    return GUI::CColour( (UInt8) ( 50 + 50 * frame ), (UInt8) ( 100 * direction ), 200, 255 );
}

/*-------------------------------------------------------------------------*/

/** The PNG of page d at a scale: every frame in its colour, the rest is a clear green that must never be seen */
bool
MakePage( UInt32 direction, UInt32 scale, CORE::CDynamicBuffer& png )
{
    IMAGE::CPixelMap pixels( GUCEF_NULL, 16 * scale, 8 * scale, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
    UInt8* data = static_cast< UInt8* >( pixels.GetDataPtr() );
    for ( UInt32 y=0; y<8 * scale; ++y )
    {
        for ( UInt32 x=0; x<16 * scale; ++x, data+=4 )
        {
            const UInt32 column = x / scale;
            const bool covered = y >= scale && y < 4 * scale && column >= 1 && ( column - 1 ) % 5 < 4;
            const GUI::CColour colour = covered ? ColourOf( ( column - 1 ) / 5, direction ) : GUI::CColour( 0, 255, 0, 0 );
            data[ 0 ] = colour.r;
            data[ 1 ] = colour.g;
            data[ 2 ] = colour.b;
            data[ 3 ] = colour.a;
        }
    }
    CORE::CString problem;
    return IMAGE::CPngImageCodec::EncodePixelMap( pixels, png, problem );
}

/*-------------------------------------------------------------------------*/

/** A folder of the file system that is mounted in the VFS while the object lives */
class CSpriteFolder
{
    public:

    CSpriteFolder( void )
        : m_dir( "guispriteimage" )
        , m_archiveName( TESTFW::UniqueTestName( "GuiSpriteDir" ) )
        , m_root( TESTFW::UniqueTestName( "guispritetest" ) )
        , m_mounted( false )
    {
        m_mounted = VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_dir.GetPath(), m_archiveName, false, false, m_root );
    }

    ~CSpriteFolder()
    {
        if ( m_mounted )
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_archiveName );
    }

    CORE::CString VfsPath( const CORE::CString& file ) const { return m_root + "/" + file; }

    bool Write( const std::string& file, const void* data, UInt32 size )
    {
        CORE::CFileAccess access;
        if ( !m_mounted || !access.Open( CORE::CombinePath( m_dir.GetPath(), file.c_str() ), "wb" ) || size != access.Write( data, 1, size ) )
            return false;
        access.Close();
        return true;
    }

    /** The sidecar and the pages of a sprite at a scale */
    bool WriteSprite( const std::string& base, UInt32 scale )
    {
        const std::string name = base + "_" + Number( 8 * scale ) + "x" + Number( 6 * scale );
        const std::string sidecar = MakeSidecar( name, scale );
        CORE::CDynamicBuffer first, second;
        return MakePage( 0, scale, first ) && MakePage( 1, scale, second ) && Write( name + ".json", sidecar.c_str(), (UInt32) sidecar.size() ) &&
               Write( name + "_sheet0.png", first.GetConstBufferPtr(), first.GetDataSize() ) && Write( name + "_sheet1.png", second.GetConstBufferPtr(), second.GetDataSize() );
    }

    private:

    CSpriteFolder( const CSpriteFolder& src );
    CSpriteFolder& operator=( const CSpriteFolder& src );

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_archiveName;
    CORE::CString m_root;
    bool m_mounted;
};

/*-------------------------------------------------------------------------*/

typedef GUI::TGuiContextPtr ( *TContextMaker )( void );

/*-------------------------------------------------------------------------*/

/** The sprite "spin" in the sizes 8 x 6, 16 x 12 and 32 x 24, and a widget of 32 x 24 at (12, 20) that shows it */
class CSpriteScene
{
    public:

    CSpriteFolder folder;
    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CWidget* screen;
    GUI::CSpriteImage* sprite;

    explicit CSpriteScene( TContextMaker maker = &CreateNullContext )
        : folder(), contextPtr( (*maker)() ), context( GUCEF_NULL ), screen( GUCEF_NULL ), sprite( GUCEF_NULL )
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context || !folder.WriteSprite( "spin", 1 ) || !folder.WriteSprite( "spin", 2 ) || !folder.WriteSprite( "spin", 4 ) )
            return;
        screen = MakeScreen( context );
        sprite = Add( "Spin", 12, 32, 24 );
        sprite->SetProperty( "Source", folder.VfsPath( "spin_8x6.json" ) );
        context->FlushChanges();
    }

    GUI::CSpriteImage* Add( const char* name, Int32 left, Int32 width, Int32 height )
    {
        GUI::CWidget* widget = context->CreateWidget( "SpriteImage", name, screen );
        widget->SetProperty( "Position", "0," + CORE::Int32ToString( left ) + " 0,20" );
        widget->SetProperty( "Size", "0," + CORE::Int32ToString( width ) + " 0," + CORE::Int32ToString( height ) );
        return static_cast< GUI::CSpriteImage* >( widget );
    }

    /** Whether the last drawn frame has the colour of a frame in all of the rectangle, and nowhere else */
    bool Shows( UInt32 frame, UInt32 direction, const GUI::CRect& where )
    {
        const GUI::CColour wanted = ColourOf( frame, direction );
        IMAGE::TPixelMapPtr pixels;
        if ( !context->CaptureFrame( pixels ) || pixels.IsNULL() )
            return false;
        const UInt8* pixel = static_cast< const UInt8* >( pixels->GetDataPtr() );
        Int32 inside = 0, outside = 0;
        for ( Int32 y=0; y<(Int32) pixels->GetHeightInPixels(); ++y )
        {
            for ( Int32 x=0; x<(Int32) pixels->GetWidthInPixels(); ++x, pixel+=4 )
            {
                if ( wanted.r == pixel[ 0 ] && wanted.g == pixel[ 1 ] && wanted.b == pixel[ 2 ] )
                    ++( x >= where.left && x < where.Right() && y >= where.top && y < where.Bottom() ? inside : outside );
            }
        }
        return inside == where.width * where.height && 0 == outside;
    }

    UInt32 GetShownWidth( const GUI::CSpriteImage* widget ) const
    {
        return GUCEF_NULL != widget->GetShownSheet() ? widget->GetShownSheet()->GetWidth() : 0;
    }

    CORE::CString GetAlias( const char* page ) const
    {
        return GUI::CSpriteImageCache::GetImageAlias( folder.VfsPath( page ) );
    }
};

/*-------------------------------------------------------------------------*/

/** Whether the JSON codec and something that reads PNG are there */
bool
HaveCodecs( void )
{
    IMAGE::CImageCodecCapabilities::SImageCodecInfo codec;
    if ( !( IMAGE::CImageCodecCapabilities::TryGetCodec( "png", codec ) && codec.canDecode ) )
    {
        CORE::CPluginMetaData plugin;
        plugin.SetPluginType( "GucefImageCodecPlugin" );
        plugin.SetFullModulePath( "$MODULEDIR$" );
        plugin.SetModuleFilename( "imgpluginFreeImage" );
        plugin.SetAltModuleFilename( "imgpluginFreeImage_d" );
        plugin.SetAllLinkBackModules( "gucefCORE,gucefIMAGE" );
        CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( plugin, "spriteimagetests", true, true );
    }
    return LoadLayoutCodecs() && IMAGE::CImageCodecCapabilities::TryGetCodec( "png", codec ) && codec.canDecode;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiSpriteImageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.SpriteImage" );
    const bool haveCodecs = HaveCodecs();

    GUCEF_TESTFW_TESTCASE( "SpriteImage: frame and direction drawn at the place they were cut from, through the pages as images of the context" )
    GUCEF_TESTFW_SKIP_IF( !haveCodecs, "the JSON codec plugin or an image plugin that reads PNG is not there" );
    try
    {
        CSpriteScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.sprite );
        GUI::CSpriteImage* sprite = scene.sprite;
        ASSERT_TRUE( "SpriteImage" == sprite->GetType() );
        ASSERT_TRUE( !sprite->GetSheets().IsNULL() && 3 == sprite->GetSheets()->GetTierCount() && sprite->GetProblem().IsNULLOrEmpty() );
        Int32 width = 0, height = 0;
        ASSERT_TRUE( sprite->GetNaturalSize( width, height ) && 32 == width && 24 == height );
        ASSERT_TRUE( GUCEF_NULL == sprite->GetShownSheet() );

        // the first picture is frame 0, however long it took to come: cut at (4, 4) of the size 32 x 24
        scene.context->RenderFrame( 70 );
        ASSERT_TRUE( 32 == scene.GetShownWidth( sprite ) );
        ASSERT_TRUE( scene.Shows( 0, 0, GUI::CRect( 12 + 4, 20 + 4, 16, 12 ) ) );
        ASSERT_TRUE( scene.GetAlias( "spin_32x24_sheet0.png" ) == sprite->GetProperty( "Image" ) && scene.context->HasImage( sprite->GetProperty( "Image" ) ) );
        ASSERT_TRUE( GUI::CRect( 4, 4, 16, 12 ) == sprite->GetRectProperty( "SubRect" ) );
        scene.context->RenderFrame( 99 );
        ASSERT_TRUE( scene.Shows( 0, 0, GUI::CRect( 12 + 4, 20 + 4, 16, 12 ) ) );
        scene.context->RenderFrame( 1 );
        ASSERT_TRUE( scene.Shows( 1, 0, GUI::CRect( 12 + 8, 20 + 4, 16, 12 ) ) );
        scene.context->RenderFrame( 50 );
        ASSERT_TRUE( scene.Shows( 2, 0, GUI::CRect( 12 + 12, 20 + 4, 16, 12 ) ) );

        // turned around: the other direction is on the other page
        sprite->SetProperty( "Angle", "170" );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( scene.Shows( 2, 1, GUI::CRect( 12 + 12, 20 + 8, 16, 12 ) ) );
        ASSERT_TRUE( scene.GetAlias( "spin_32x24_sheet1.png" ) == sprite->GetProperty( "Image" ) && GUI::CRect( 44, 4, 16, 12 ) == sprite->GetRectProperty( "SubRect" ) );
        scene.context->RenderFrame( 150 );
        ASSERT_TRUE( scene.Shows( 0, 1, GUI::CRect( 12 + 4, 20 + 8, 16, 12 ) ) );

        // twice as large as the largest size, in a widget that is wider than the picture: 64 x 48 in the middle of 84
        sprite->SetProperty( "Size", "0,84 0,48" );
        scene.context->FlushChanges();
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 32 == scene.GetShownWidth( sprite ) && scene.Shows( 0, 1, GUI::CRect( 12 + 10 + 8, 20 + 16, 32, 24 ) ) );
        sprite->SetProperty( "ScaleMode", "None" );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( scene.Shows( 0, 1, GUI::CRect( 12 + 4, 20 + 8, 16, 12 ) ) );

        // nothing is left of it without a source
        sprite->SetProperty( "Source", "" );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( sprite->GetSheets().IsNULL() && scene.Shows( 0, 1, GUI::CRect() ) && 0 == scene.context->GetSpriteImages().GetHeldBytes() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpriteImage: the play modes, the speed, pause and reduced motion, the end and the events" )
    GUCEF_TESTFW_SKIP_IF( !haveCodecs, "the JSON codec plugin or an image plugin that reads PNG is not there" );
    try
    {
        CSpriteScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.sprite );
        GUI::CSpriteImage* sprite = scene.sprite;
        CEventRecorder ended( sprite, GUI::CImageFrame::AnimationEndedEvent );
        CEventRecorder passed( sprite, GUI::CSpriteImage::SpriteEventPassedEvent );
        ASSERT_TRUE( sprite->GetSheets()->GetAnimation().AddEvent( "step", 1 ) );
        scene.context->RenderFrame( 0 );
        scene.context->RenderFrame( 99 );
        ASSERT_TRUE( 0 == passed.count );
        scene.context->RenderFrame( 1 );
        ASSERT_TRUE( 1 == passed.count && GUCEF_NULL != passed.Last< GUI::CSpriteImage::TSpriteEventPassedEventData >() && "step" == passed.Last< GUI::CSpriteImage::TSpriteEventPassedEventData >()->GetData() );
        scene.context->RenderFrame( 300 );
        ASSERT_TRUE( 2 == passed.count && 1 == sprite->GetPlayer().GetFrame() && 0 == ended.count );

        // once: the end is told once and the last frame stays
        sprite->SetProperty( "PlayMode", "Once" );
        sprite->Restart();
        scene.context->RenderFrame( 299 );
        ASSERT_TRUE( 2 == sprite->GetPlayer().GetFrame() && 0 == ended.count );
        scene.context->RenderFrame( 1 );
        scene.context->RenderFrame( 500 );
        ASSERT_TRUE( 2 == sprite->GetPlayer().GetFrame() && 1 == ended.count );

        // there and back: at 310 on the way back
        sprite->SetProperty( "PlayMode", "PingPong" );
        sprite->Restart();
        scene.context->RenderFrame( 310 );
        ASSERT_TRUE( 1 == sprite->GetPlayer().GetFrame() );
        scene.context->RenderFrame( 40 );
        ASSERT_TRUE( 0 == sprite->GetPlayer().GetFrame() );

        // half the speed: 199 ms are 99.5 of the animation, and the half is kept
        sprite->SetProperty( "PlayMode", "Auto" );
        sprite->SetProperty( "Speed", "0.5" );
        sprite->Restart();
        scene.context->RenderFrame( 67 );
        scene.context->RenderFrame( 67 );
        scene.context->RenderFrame( 65 );
        ASSERT_TRUE( 0 == sprite->GetPlayer().GetFrame() );
        scene.context->RenderFrame( 1 );
        ASSERT_TRUE( 1 == sprite->GetPlayer().GetFrame() );
        sprite->SetProperty( "Speed", "0" );
        scene.context->RenderFrame( 1000 );
        ASSERT_TRUE( 1 == sprite->GetPlayer().GetFrame() );
        sprite->SetProperty( "Speed", "1" );
        sprite->SetProperty( "Paused", "true" );
        scene.context->RenderFrame( 1000 );
        ASSERT_TRUE( 1 == sprite->GetPlayer().GetFrame() );
        sprite->SetProperty( "Paused", "false" );
        scene.context->RenderFrame( 50 );
        ASSERT_TRUE( 2 == sprite->GetPlayer().GetFrame() );
        sprite->SetProperty( "ReducedMotion", "true" );
        scene.context->RenderFrame( 100 );
        scene.context->RenderFrame( 100 );
        ASSERT_TRUE( 0 == sprite->GetPlayer().GetFrame() && scene.Shows( 0, 0, GUI::CRect( 12 + 4, 20 + 4, 16, 12 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpriteImage: the size follows the pixels on the screen and what other sprites leave of the budget; a sprite that is hidden or gone gives its memory back" )
    GUCEF_TESTFW_SKIP_IF( !haveCodecs, "the JSON codec plugin or an image plugin that reads PNG is not there" );
    try
    {
        CSpriteScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.sprite );
        GUI::CSpriteImage* sprite = scene.sprite;
        GUI::CSpriteImageCache& cache = scene.context->GetSpriteImages();
        sprite->SetProperty( "Paused", "true" );
        sprite->SetProperty( "Size", "0,8 0,6" );
        scene.context->FlushChanges();
        scene.context->RenderFrame( 0 );
        // two pages of 16 x 8 pixels of 4 bytes, of which one is read
        ASSERT_TRUE( 8 == scene.GetShownWidth( sprite ) && 1024 == cache.GetHeldBytes() && 512 == cache.GetUsedBytes() );
        ASSERT_TRUE( scene.Shows( 0, 0, GUI::CRect( 12 + 1, 20 + 1, 4, 3 ) ) );
        sprite->SetProperty( "Size", "0,9 0,7" );
        scene.context->FlushChanges();
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 16 == scene.GetShownWidth( sprite ) && 4096 == cache.GetHeldBytes() );
        sprite->SetProperty( "Size", "0,16 0,12" );
        scene.context->SetRenderScale( 2 );
        scene.context->FlushChanges();
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 32 == scene.GetShownWidth( sprite ) && 16384 == cache.GetHeldBytes() );
        scene.context->SetRenderScale( 1 );
        sprite->SetProperty( "Size", "0,32 0,24" );

        // 20000 bytes: 3616 are left next to the sprite of 16384, which is the smallest size of the other one
        ASSERT_TRUE( scene.folder.WriteSprite( "walk", 1 ) && scene.folder.WriteSprite( "walk", 2 ) && scene.folder.WriteSprite( "walk", 4 ) );
        cache.SetBudgetInBytes( 20000 );
        scene.context->FlushChanges();
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 32 == scene.GetShownWidth( sprite ) );
        GUI::CSpriteImage* walk = scene.Add( "Walk", 100, 32, 24 );
        walk->SetProperty( "Source", scene.folder.VfsPath( "walk_32x24.json" ) );
        scene.context->FlushChanges();
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 8 == scene.GetShownWidth( walk ) && 32 == scene.GetShownWidth( sprite ) && 16384 + 1024 == cache.GetHeldBytes() && cache.GetUsedBytes() <= 20000 );

        // the same sprite twice costs its memory once
        GUI::CSpriteImage* twin = scene.Add( "Twin", 200, 32, 24 );
        twin->SetProperty( "Source", scene.folder.VfsPath( "spin_8x6.json" ) );
        scene.context->FlushChanges();
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 32 == scene.GetShownWidth( twin ) && 16384 + 1024 == cache.GetHeldBytes() );
        scene.context->DestroyWidget( twin );
        ASSERT_TRUE( 16384 + 1024 == cache.GetHeldBytes() );

        // hidden: the other one gets the room
        sprite->SetProperty( "Visible", "false" );
        scene.context->RenderFrame( 0 );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 0 == scene.GetShownWidth( sprite ) && 32 == scene.GetShownWidth( walk ) && 16384 == cache.GetHeldBytes() );
        scene.context->DestroyWidget( walk );
        ASSERT_TRUE( 0 == cache.GetHeldBytes() );
        cache.DropUnused();
        ASSERT_TRUE( 0 == cache.GetUsedBytes() && !scene.context->HasImage( scene.GetAlias( "spin_32x24_sheet0.png" ) ) );
        sprite->SetProperty( "Visible", "true" );
        scene.context->FlushChanges();
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 32 == scene.GetShownWidth( sprite ) && scene.context->HasImage( scene.GetAlias( "spin_32x24_sheet0.png" ) ) && scene.Shows( 0, 0, GUI::CRect( 12 + 4, 20 + 4, 16, 12 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpriteImage: with room for one page the pages take turns, without any there is no picture but a reason, as for a source that is refused" )
    GUCEF_TESTFW_SKIP_IF( !haveCodecs, "the JSON codec plugin or an image plugin that reads PNG is not there" );
    try
    {
        CSpriteScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.sprite );
        GUI::CSpriteImage* sprite = scene.sprite;
        GUI::CSpriteImageCache& cache = scene.context->GetSpriteImages();
        cache.SetBudgetInBytes( 600 );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 8 == scene.GetShownWidth( sprite ) && 512 == cache.GetUsedBytes() );
        // the smallest size at four times its size
        ASSERT_TRUE( scene.Shows( 0, 0, GUI::CRect( 12 + 4, 20 + 4, 16, 12 ) ) );
        sprite->SetProperty( "Angle", "180" );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( scene.Shows( 0, 1, GUI::CRect( 12 + 4, 20 + 8, 16, 12 ) ) && 512 == cache.GetUsedBytes() );
        ASSERT_TRUE( scene.context->HasImage( scene.GetAlias( "spin_8x6_sheet1.png" ) ) && !scene.context->HasImage( scene.GetAlias( "spin_8x6_sheet0.png" ) ) );

        cache.SetBudgetInBytes( 100 );
        sprite->SetProperty( "Angle", "0" );
        scene.context->RenderFrame( 0 );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 0 == scene.GetShownWidth( sprite ) && 0 == cache.GetUsedBytes() && !sprite->GetProblem().IsNULLOrEmpty() && scene.Shows( 0, 1, GUI::CRect() ) );
        cache.SetBudgetInBytes( 100000 );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( 32 == scene.GetShownWidth( sprite ) && sprite->GetProblem().IsNULLOrEmpty() && scene.Shows( 0, 0, GUI::CRect( 12 + 4, 20 + 4, 16, 12 ) ) );

        sprite->SetProperty( "Source", scene.folder.VfsPath( "gone_8x6.json" ) );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( sprite->GetSheets().IsNULL() && !sprite->GetProblem().IsNULLOrEmpty() && scene.Shows( 0, 0, GUI::CRect() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpriteImage: a step of the player and the choice of the picture take no memory" )
    GUCEF_TESTFW_SKIP_IF( !GuiAllocationCounter::IsAvailable(), "allocations cannot be counted in this build" );
    try
    {
        IMAGE::CSpriteAnimation::TUInt32Vector durations( 8, 83 );
        IMAGE::CSpriteAnimation animation;
        CORE::CString reason;
        ASSERT_TRUE( animation.Set( "walk", durations, 8, true, reason ) && animation.AddEvent( "left", 0 ) && animation.AddEvent( "right", 4 ) );
        IMAGE::CSpritePlayer player;
        player.SetAnimation( &animation );
        UInt32 passed = 0;
        GuiAllocationCounter::StartCounting();
        for ( UInt32 i=0; i<1000; ++i )
        {
            player.SetAngle( (Float32) i );
            player.Step( 16 );
            passed += player.GetPassedEventCount();
        }
        const UInt32 allocations = GuiAllocationCounter::StopCounting();
        ASSERT_TRUE( 0 == allocations );
        // 16000 ms of rounds of 664: 24 whole rounds and 64 ms, so frame 0 started 25 times and frame 4 24 times
        ASSERT_TRUE( 49 == passed && 0 == player.GetFrame() );
        GuiAllocationCounter::StartCounting();
        GuiAllocationCounter::AllocateProbe();
        ASSERT_TRUE( 1 == GuiAllocationCounter::StopCounting() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SpriteImage (ImGui): the same frames at the same place" )
    GUCEF_TESTFW_SKIP_IF( !haveCodecs, "the JSON codec plugin or an image plugin that reads PNG is not there" );
    try
    {
        CSpriteScene scene( &CreateImGuiContext );
        if ( GUCEF_NULL == scene.context )
            GUCEF_TESTFW_SKIP( "there is no ImGui driver or no window to draw in" );
        ASSERT_TRUE( GUCEF_NULL != scene.sprite );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( scene.Shows( 0, 0, GUI::CRect( 12 + 4, 20 + 4, 16, 12 ) ) );
        scene.context->RenderFrame( 100 );
        ASSERT_TRUE( scene.Shows( 1, 0, GUI::CRect( 12 + 8, 20 + 4, 16, 12 ) ) );
        scene.sprite->SetProperty( "Angle", "180" );
        scene.context->RenderFrame( 50 );
        ASSERT_TRUE( scene.Shows( 2, 1, GUI::CRect( 12 + 12, 20 + 8, 16, 12 ) ) );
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

    GUCEF_TESTFW_TESTCASE( "SpriteImage (RmlUi): the same frames at the same place" )
    GUCEF_TESTFW_SKIP_IF( !haveCodecs, "the JSON codec plugin or an image plugin that reads PNG is not there" );
    try
    {
        CSpriteScene scene( &CreateRmlUiContext );
        if ( GUCEF_NULL == scene.context )
            GUCEF_TESTFW_SKIP( "there is no RmlUi driver or no window to draw in" );
        ASSERT_TRUE( GUCEF_NULL != scene.sprite );
        scene.context->RenderFrame( 0 );
        ASSERT_TRUE( scene.Shows( 0, 0, GUI::CRect( 12 + 4, 20 + 4, 16, 12 ) ) );
        scene.context->RenderFrame( 100 );
        ASSERT_TRUE( scene.Shows( 1, 0, GUI::CRect( 12 + 8, 20 + 4, 16, 12 ) ) );
        scene.sprite->SetProperty( "Angle", "180" );
        scene.context->RenderFrame( 50 );
        ASSERT_TRUE( scene.Shows( 2, 1, GUI::CRect( 12 + 12, 20 + 8, 16, 12 ) ) );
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

    // other tests count on the codecs of the module itself
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "spriteimagetests" );
}

/*-------------------------------------------------------------------------*/
