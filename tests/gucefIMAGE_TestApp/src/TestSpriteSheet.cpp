/*
 *  gucefIMAGE_TestApp: Test application for the gucefIMAGE module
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
#include <map>
#include <string>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#include "TestSpriteSheet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Files in memory, with how often each was read */
class CMemorySource : public IMAGE::CISpriteSheetSource
{
    public:

    typedef std::map< std::string, CORE::CDynamicBuffer > TFileMap;

    TFileMap files;
    std::map< std::string, UInt32 > reads;

    void Set( const std::string& name, const std::string& text )
    {
        CORE::CDynamicBuffer bytes;
        bytes.Append( text.c_str(), (UInt32) text.size() );
        files[ name ] = bytes;
    }

    virtual bool HasFile( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE
    {
        return files.find( path.C_String() ) != files.end();
    }

    virtual bool GetFile( const CORE::CString& path, CORE::CDynamicBuffer& bytes ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++reads[ path.C_String() ];
        const TFileMap::const_iterator i = files.find( path.C_String() );
        if ( i == files.end() )
            return false;
        bytes = (*i).second;
        return true;
    }

    virtual void GetFileNames( const CORE::CString& folder, CORE::CString::StringVector& names ) GUCEF_VIRTUAL_OVERRIDE
    {
        names.clear();
        const std::string start( folder.C_String() );
        for ( TFileMap::const_iterator i=files.begin(); i!=files.end(); ++i )
        {
            const std::string& name = (*i).first;
            if ( 0 == name.compare( 0, start.size(), start ) && std::string::npos == name.find( '/', start.size() ) )
                names.push_back( CORE::CString( name.c_str() + start.size() ) );
        }
    }
};

/*-------------------------------------------------------------------------*/

/** A cache that keeps what it was told about its pages */
class CRecordingCache : public IMAGE::CSpriteSheetCache
{
    public:

    std::string told;

    CRecordingCache( IMAGE::CISpriteSheetSource& source, UInt64 budget )
        : IMAGE::CSpriteSheetCache( source, budget ), told() {}

    protected:

    virtual void OnPageLoaded( const CORE::CString& pagePath, const IMAGE::TPixelMapPtr& pixels ) GUCEF_VIRTUAL_OVERRIDE
    {
        told += std::string( pixels.IsNULL() ? "?" : "+" ) + pagePath.C_String() + " ";
    }

    virtual void OnPageDropped( const CORE::CString& pagePath ) GUCEF_VIRTUAL_OVERRIDE
    {
        told += std::string( "-" ) + pagePath.C_String() + " ";
    }
};

/*-------------------------------------------------------------------------*/

std::string
Number( UInt32 value )
{
    return CORE::UInt32ToString( value ).C_String();
}

/*-------------------------------------------------------------------------*/

/**
 *  The sidecar of a sprite "spin" as the photobooth writes it: whole frames of 8 x 6 with the pivot at (4, 5), 3 frames of 100, 50 and 150 ms in 2
 *  directions, looping. Frame f of direction d is a rectangle of 4 x 3 that was cut at (1 + f, 1 + d) and lies at (1 + 5 f, 1) of page d, which is 16 x 8.
 *  At another scale all sizes and places are so many times larger
 */
std::string
MakeSidecar( const std::string& base, UInt32 scale )
{
    static const UInt32 durations[ 3 ] = { 100, 50, 150 };
    const std::string name = base + "_" + Number( 8 * scale ) + "x" + Number( 6 * scale );
    std::string text = "{\n\"photobooth\": 1,\n\"model\": \"test/spin.glb\",\n\"image\": { \"file\": \"" + name + "_sheet0.png\", \"width\": " + Number( 8 * scale ) + ", \"height\": " + Number( 6 * scale ) +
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
    return text + "],\n\"statistics\": { \"tiles\": 6 }\n}\n";
}

/*-------------------------------------------------------------------------*/

/** The PNG of page d at a scale: frame f has the colour (50 + 50 f, 100 d, 200), the rest is clear */
std::string
MakePage( UInt32 direction, UInt32 scale )
{
    IMAGE::CPixelMap pixels( GUCEF_NULL, 16 * scale, 8 * scale, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
    UInt8* data = static_cast< UInt8* >( pixels.GetDataPtr() );
    memset( data, 0, pixels.GetTotalSizeInBytes() );
    for ( UInt32 y=scale; y<4 * scale; ++y )
    {
        for ( UInt32 f=0; f<3; ++f )
        {
            for ( UInt32 x=( 1 + 5 * f ) * scale; x<( 5 + 5 * f ) * scale; ++x )
            {
                UInt8* pixel = data + ( y * 16 * scale + x ) * 4;
                pixel[ 0 ] = (UInt8) ( 50 + 50 * f );
                pixel[ 1 ] = (UInt8) ( 100 * direction );
                pixel[ 2 ] = 200;
                pixel[ 3 ] = 255;
            }
        }
    }
    CORE::CDynamicBuffer png;
    CORE::CString problem;
    if ( !IMAGE::CPngImageCodec::EncodePixelMap( pixels, png, problem ) )
        return std::string();
    return std::string( static_cast< const char* >( png.GetConstBufferPtr() ), png.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

/** Puts a sprite in a source: the sidecar and its two pages */
void
AddSprite( CMemorySource& source, const std::string& base, UInt32 scale )
{
    const std::string name = base + "_" + Number( 8 * scale ) + "x" + Number( 6 * scale );
    const std::string::size_type slash = base.rfind( '/' );
    source.Set( name + ".json", MakeSidecar( std::string::npos == slash ? base : base.substr( slash + 1 ), scale ) );
    source.Set( name + "_sheet0.png", MakePage( 0, scale ) );
    source.Set( name + "_sheet1.png", MakePage( 1, scale ) );
}

/*-------------------------------------------------------------------------*/

/** Replaces the occurrence with that index; false when there is none */
bool
Replace( std::string& text, const std::string& from, const std::string& to, UInt32 index = 0 )
{
    std::string::size_type at = text.find( from );
    for ( ; index > 0 && std::string::npos != at; --index )
        at = text.find( from, at + 1 );
    if ( std::string::npos == at )
        return false;
    text.replace( at, from.size(), to );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Has( const CORE::CString& text, const char* part )
{
    return std::string::npos != std::string( text.C_String() ).find( part );
}

/*-------------------------------------------------------------------------*/

bool
LoadJsonCodec( void )
{
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    CORE::CPluginControl& plugins = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !registry.IsRegistered( "json" ) && !plugins.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "spritesheettests", true ) )
        plugins.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "spritesheettests", true );
    return registry.IsRegistered( "json" );
}

/*-------------------------------------------------------------------------*/

bool
LoadPngDecoder( void )
{
    IMAGE::CImageCodecCapabilities::SImageCodecInfo codec;
    if ( IMAGE::CImageCodecCapabilities::TryGetCodec( "png", codec ) && codec.canDecode )
        return true;
    CORE::CPluginMetaData plugin;
    plugin.SetPluginType( "GucefImageCodecPlugin" );
    plugin.SetFullModulePath( "$MODULEDIR$" );
    plugin.SetModuleFilename( "imgpluginFreeImage" );
    plugin.SetAltModuleFilename( "imgpluginFreeImage_d" );
    plugin.SetAllLinkBackModules( "gucefCORE,gucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( plugin, "spritesheettests", true, true );
    return IMAGE::CImageCodecCapabilities::TryGetCodec( "png", codec ) && codec.canDecode;
}

/*-------------------------------------------------------------------------*/

/** Whether the player passed these events with its last step, in this order: their names with a space behind each */
bool
Passed( const IMAGE::CSpritePlayer& player, const char* names )
{
    std::string passed;
    for ( UInt32 i=0; i<player.GetPassedEventCount(); ++i )
        passed += std::string( player.GetPassedEvent( i )->name.C_String() ) + " ";
    return passed == names && GUCEF_NULL == player.GetPassedEvent( player.GetPassedEventCount() );
}

/*-------------------------------------------------------------------------*/

/** 3 frames of 100, 50 and 150 ms in 2 directions, with the events a on frame 0, b and b2 on frame 1 and c on frame 2 */
bool
MakeCourse( IMAGE::CSpriteAnimation& animation, bool loops )
{
    IMAGE::CSpriteAnimation::TUInt32Vector durations;
    durations.push_back( 100 );
    durations.push_back( 50 );
    durations.push_back( 150 );
    CORE::CString reason;
    return animation.Set( "spin", durations, 2, loops, reason ) && animation.AddEvent( "c", 2 ) && animation.AddEvent( "b", 1 ) && animation.AddEvent( "a", 0 ) && animation.AddEvent( "b2", 1 );
}

/*-------------------------------------------------------------------------*/

bool
LockAndUnlock( IMAGE::CSpriteSheetCache& cache, const IMAGE::CSpriteSheet& sheet, UInt32 page )
{
    IMAGE::TPixelMapPtr pixels;
    CORE::CString reason;
    if ( !cache.LockPage( sheet, page, pixels, reason ) )
        return false;
    cache.UnlockPage( sheet, page );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The sidecar of the turntable that the tests of the photobooth writer make: 4 frames at 12 per second in 2 directions, whole frames of 32 x 32 with a
 *  rectangle of 12 x 16 at (4 + 3 f, 6 + 2 d), on one sheet with a gutter of 2
 */
const char* const TurntableSidecar =
    "{\n"
    "  \"photobooth\": 1,\n"
    "  \"model\": \"packs/Disc.glb\",\n"
    "  \"image\": { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"width\": 32, \"height\": 32, \"colourSpace\": \"srgb\", \"alphaMode\": \"straight\", \"channels\": \"rgba\" },\n"
    "  \"pivot\": { \"x\": 16.0, \"y\": 24.0 },\n"
    "  \"bounds\": { \"x\": 4, \"y\": 6, \"width\": 21, \"height\": 18 },\n"
    "  \"animation\": { \"name\": \"turntable\", \"kind\": \"turntable\", \"frames\": 4, \"directions\": 2, \"loop\": true, \"durationMs\": 333, \"framesPerSecond\": 12.0 },\n"
    "  \"clips\": [ { \"file\": \"Disc_Three_point_turntable_0001_32x32_d00.gupimg\", \"direction\": 0 }, { \"file\": \"Disc_Three_point_turntable_0001_32x32_d01.gupimg\", \"direction\": 1 } ],\n"
    "  \"sheets\": [ { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"width\": 58, \"height\": 38 } ],\n"
    "  \"contactSheet\": \"Disc_Three_point_turntable_0001_32x32_contact.png\",\n"
    "  \"frames\": [\n"
    "    { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"x\": 2, \"y\": 2, \"width\": 12, \"height\": 16, \"pivot\": { \"x\": 12.0, \"y\": 18.0 }, \"clip\": \"turntable\", \"direction\": 0, \"frame\": 0, \"durationMs\": 83, \"loop\": true, \"sheet\": 0, \"trimX\": 4, \"trimY\": 6, \"sourceWidth\": 32, \"sourceHeight\": 32 },\n"
    "    { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"x\": 16, \"y\": 2, \"width\": 12, \"height\": 16, \"pivot\": { \"x\": 9.0, \"y\": 18.0 }, \"clip\": \"turntable\", \"direction\": 0, \"frame\": 1, \"durationMs\": 84, \"loop\": true, \"sheet\": 0, \"trimX\": 7, \"trimY\": 6, \"sourceWidth\": 32, \"sourceHeight\": 32 },\n"
    "    { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"x\": 30, \"y\": 2, \"width\": 12, \"height\": 16, \"pivot\": { \"x\": 6.0, \"y\": 18.0 }, \"clip\": \"turntable\", \"direction\": 0, \"frame\": 2, \"durationMs\": 83, \"loop\": true, \"sheet\": 0, \"trimX\": 10, \"trimY\": 6, \"sourceWidth\": 32, \"sourceHeight\": 32 },\n"
    "    { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"x\": 44, \"y\": 2, \"width\": 12, \"height\": 16, \"pivot\": { \"x\": 3.0, \"y\": 18.0 }, \"clip\": \"turntable\", \"direction\": 0, \"frame\": 3, \"durationMs\": 83, \"loop\": true, \"sheet\": 0, \"trimX\": 13, \"trimY\": 6, \"sourceWidth\": 32, \"sourceHeight\": 32 },\n"
    "    { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"x\": 2, \"y\": 20, \"width\": 12, \"height\": 16, \"pivot\": { \"x\": 12.0, \"y\": 16.0 }, \"clip\": \"turntable\", \"direction\": 1, \"frame\": 0, \"durationMs\": 83, \"loop\": true, \"sheet\": 0, \"trimX\": 4, \"trimY\": 8, \"sourceWidth\": 32, \"sourceHeight\": 32 },\n"
    "    { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"x\": 16, \"y\": 20, \"width\": 12, \"height\": 16, \"pivot\": { \"x\": 9.0, \"y\": 16.0 }, \"clip\": \"turntable\", \"direction\": 1, \"frame\": 1, \"durationMs\": 84, \"loop\": true, \"sheet\": 0, \"trimX\": 7, \"trimY\": 8, \"sourceWidth\": 32, \"sourceHeight\": 32 },\n"
    "    { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"x\": 30, \"y\": 20, \"width\": 12, \"height\": 16, \"pivot\": { \"x\": 6.0, \"y\": 16.0 }, \"clip\": \"turntable\", \"direction\": 1, \"frame\": 2, \"durationMs\": 83, \"loop\": true, \"sheet\": 0, \"trimX\": 10, \"trimY\": 8, \"sourceWidth\": 32, \"sourceHeight\": 32 },\n"
    "    { \"file\": \"Disc_Three_point_turntable_0001_32x32_sheet0.png\", \"x\": 44, \"y\": 20, \"width\": 12, \"height\": 16, \"pivot\": { \"x\": 3.0, \"y\": 16.0 }, \"clip\": \"turntable\", \"direction\": 1, \"frame\": 3, \"durationMs\": 83, \"loop\": true, \"sheet\": 0, \"trimX\": 13, \"trimY\": 8, \"sourceWidth\": 32, \"sourceHeight\": 32 }\n"
    "  ],\n"
    "  \"statistics\": { \"tiles\": 8, \"renderMs\": 0, \"processMs\": 0, \"glowPixelsDropped\": 0 }\n"
    "}\n";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSpriteSheetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.SpriteSheet" );

    GUCEF_TESTFW_TESTCASE( "Sprite animation: its limits, the nearest direction of an angle, and events in the order of their frames" )
    try
    {
        IMAGE::CSpriteAnimation animation;
        IMAGE::CSpriteAnimation::TUInt32Vector durations;
        CORE::CString reason;
        ASSERT_FALSE( animation.Set( "x", durations, 1, false, reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( MakeCourse( animation, true ) );
        ASSERT_TRUE( 3 == animation.GetFrameCount() && 300 == animation.GetTotalDurationInMs() && 2 == animation.GetDirectionCount() && animation.IsLooping() && "spin" == animation.GetName() );
        ASSERT_TRUE( 50 == animation.GetFrameDurationInMs( 1 ) && 0 == animation.GetFrameDurationInMs( 3 ) );
        const IMAGE::CSpriteAnimation::TEventVector& events = animation.GetEvents();
        ASSERT_TRUE( 4 == events.size() && "a" == events[ 0 ].name && "b" == events[ 1 ].name && "b2" == events[ 2 ].name && "c" == events[ 3 ].name && 2 == events[ 3 ].frame );
        ASSERT_FALSE( animation.AddEvent( "", 0 ) );
        ASSERT_FALSE( animation.AddEvent( "d", 3 ) );

        // what is refused changes nothing
        durations.assign( 1024, 1 );
        ASSERT_TRUE( !animation.Set( "x", durations, 5, false, reason ) && 3 == animation.GetFrameCount() && 4 == animation.GetEvents().size() );
        durations.push_back( 1 );
        ASSERT_FALSE( animation.Set( "x", durations, 1, false, reason ) );
        durations.assign( 1, 60001 );
        ASSERT_FALSE( animation.Set( "x", durations, 1, false, reason ) );
        durations.assign( 1, 0 );
        ASSERT_FALSE( animation.Set( "x", durations, 1, false, reason ) );
        durations.assign( 1, 60000 );
        ASSERT_FALSE( animation.Set( "x", durations, 0, false, reason ) );
        ASSERT_FALSE( animation.Set( "x", durations, 65, false, reason ) );
        ASSERT_TRUE( animation.Set( "x", durations, 8, false, reason ) && animation.GetEvents().empty() );

        // directions of 45 degrees: each has 22.5 at both sides
        ASSERT_TRUE( 0 == animation.GetDirectionForAngle( 0.0f ) && 0 == animation.GetDirectionForAngle( 22.0f ) && 1 == animation.GetDirectionForAngle( 22.5f ) && 1 == animation.GetDirectionForAngle( 67.0f ) );
        ASSERT_TRUE( 7 == animation.GetDirectionForAngle( -45.0f ) && 7 == animation.GetDirectionForAngle( 337.0f ) && 0 == animation.GetDirectionForAngle( 338.0f ) && 0 == animation.GetDirectionForAngle( -22.0f ) );
        ASSERT_TRUE( 1 == animation.GetDirectionForAngle( 765.0f ) && 0 == animation.GetDirectionForAngle( 1.0e30f ) );
        ASSERT_TRUE( animation.Set( "x", durations, 1, false, reason ) && 0 == animation.GetDirectionForAngle( 180.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite player: once stops at the last frame, a loop goes round, and ping pong goes back without showing the ends twice" )
    try
    {
        IMAGE::CSpriteAnimation looping, once;
        ASSERT_TRUE( MakeCourse( looping, true ) && MakeCourse( once, false ) );
        IMAGE::CSpritePlayer player;
        ASSERT_TRUE( !player.Step( 10 ) && 0 == player.GetFrame() && !player.SetFrame( 0 ) && !player.SetDirection( 0 ) );

        player.SetAnimation( &looping );
        ASSERT_TRUE( IMAGE::CSpritePlayer::MODE_LOOP == player.GetMode() );
        ASSERT_TRUE( !player.Step( 99 ) && 0 == player.GetFrame() );
        ASSERT_TRUE( player.Step( 1 ) && 1 == player.GetFrame() );
        ASSERT_TRUE( player.Step( 50 ) && 2 == player.GetFrame() );
        ASSERT_TRUE( !player.Step( 149 ) && 2 == player.GetFrame() );
        ASSERT_TRUE( player.Step( 1 ) && 0 == player.GetFrame() );
        ASSERT_TRUE( !player.Step( 300 ) && 0 == player.GetFrame() );
        // ten rounds and 120: 20 ms in frame 1, which has 30 left
        ASSERT_TRUE( player.Step( 3120 ) && 1 == player.GetFrame() && !player.Step( 29 ) && player.Step( 1 ) && 2 == player.GetFrame() && !player.IsFinished() );

        player.SetAnimation( &once );
        ASSERT_TRUE( IMAGE::CSpritePlayer::MODE_ONCE == player.GetMode() && 0 == player.GetFrame() );
        ASSERT_TRUE( player.Step( 299 ) && 2 == player.GetFrame() && !player.IsFinished() );
        ASSERT_TRUE( !player.Step( 1 ) && 2 == player.GetFrame() && player.IsFinished() );
        ASSERT_TRUE( !player.Step( 100000 ) && 2 == player.GetFrame() && player.IsFinished() );
        player.Restart();
        ASSERT_TRUE( 0 == player.GetFrame() && !player.IsFinished() );
        // a step past the end stops there
        ASSERT_TRUE( player.Step( GUCEF_UINT32MAX ) && 2 == player.GetFrame() && player.IsFinished() );

        // 0 to 100 frame 0, to 150 frame 1, to 300 frame 2, to 350 frame 1, and round
        player.SetAnimation( &once );
        player.SetMode( IMAGE::CSpritePlayer::MODE_PINGPONG );
        ASSERT_TRUE( player.Step( 310 ) && 1 == player.GetFrame() );
        ASSERT_TRUE( player.Step( 40 ) && 0 == player.GetFrame() );
        ASSERT_TRUE( player.Step( 100 ) && 1 == player.GetFrame() );
        ASSERT_TRUE( !player.Step( 7 * 350 + 200 ) && 1 == player.GetFrame() && !player.IsFinished() );      // at 300
        ASSERT_TRUE( player.Step( 50 ) && 0 == player.GetFrame() );
        // the frame that shows stays when the mode changes on the way back
        ASSERT_TRUE( player.Step( 310 ) && 1 == player.GetFrame() );
        player.SetMode( IMAGE::CSpritePlayer::MODE_LOOP );
        ASSERT_TRUE( 1 == player.GetFrame() && player.Step( 40 ) && 2 == player.GetFrame() );

        ASSERT_TRUE( player.SetDirection( 1 ) && !player.SetDirection( 2 ) && 1 == player.GetDirection() );
        player.SetAngle( 350.0f );
        ASSERT_TRUE( 0 == player.GetDirection() );
        player.SetAngle( 100.0f );
        ASSERT_TRUE( 1 == player.GetDirection() );
        player.SetAnimation( &looping );
        ASSERT_TRUE( 1 == player.GetDirection() );
        player.SetAnimation( GUCEF_NULL );
        ASSERT_TRUE( 0 == player.GetDirection() && 0 == player.GetFrame() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite player: the events that were passed, those of the first frame at the start, and each once in a step of many rounds" )
    try
    {
        IMAGE::CSpriteAnimation animation;
        ASSERT_TRUE( MakeCourse( animation, true ) );
        IMAGE::CSpritePlayer player;
        player.SetAnimation( &animation );
        ASSERT_TRUE( Passed( player, "" ) );
        player.Step( 0 );
        ASSERT_TRUE( Passed( player, "a " ) );
        player.Step( 0 );
        ASSERT_TRUE( Passed( player, "" ) );
        player.Step( 120 );
        ASSERT_TRUE( Passed( player, "b b2 " ) );
        player.Step( 40 );
        ASSERT_TRUE( Passed( player, "c " ) );
        player.Step( 10 );
        ASSERT_TRUE( Passed( player, "" ) );
        // from 170 on: a round and 250, which is up to 120 of the next one
        player.Step( 1000 * 300 + 250 );
        ASSERT_TRUE( Passed( player, "a b b2 c " ) && 1 == player.GetFrame() );
        player.Restart();
        player.Step( 100 );
        ASSERT_TRUE( Passed( player, "a b b2 " ) );
        ASSERT_TRUE( player.SetFrame( 2 ) && !player.SetFrame( 3 ) && Passed( player, "" ) );
        player.Step( 10 );
        ASSERT_TRUE( Passed( player, "" ) );
        // back and forth: from 290 to 310 the way back passes frame 1 again
        player.SetMode( IMAGE::CSpritePlayer::MODE_PINGPONG );
        player.Restart();
        player.Step( 290 );
        ASSERT_TRUE( Passed( player, "a b b2 c " ) );
        player.Step( 20 );
        ASSERT_TRUE( Passed( player, "b b2 " ) );
        player.SetMode( IMAGE::CSpritePlayer::MODE_ONCE );
        player.Step( 10000 );
        ASSERT_TRUE( Passed( player, "c " ) && player.IsFinished() );
        player.Step( 10000 );
        ASSERT_TRUE( Passed( player, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite sheet: everything the sidecar says about the pages and the frames" )
    GUCEF_TESTFW_SKIP_IF( !LoadJsonCodec(), "the JSON codec plugin is not there" );
    try
    {
        CMemorySource source;
        AddSprite( source, "units/spin", 1 );
        IMAGE::CSpriteSheet sheet;
        CORE::CString reason;
        ASSERT_TRUE( sheet.Load( "units/spin_8x6.json", source, reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() && "units/spin_8x6.json" == sheet.GetPath() && 8 == sheet.GetWidth() && 6 == sheet.GetHeight() );
        Float32 x = 0.0f, y = 0.0f;
        ASSERT_TRUE( sheet.GetPivot( x, y ) && 4.0f == x && 5.0f == y );
        const IMAGE::CSpriteAnimation& animation = sheet.GetAnimation();
        ASSERT_TRUE( "spin" == animation.GetName() && 3 == animation.GetFrameCount() && 2 == animation.GetDirectionCount() && animation.IsLooping() && 300 == animation.GetTotalDurationInMs() );
        ASSERT_TRUE( 100 == animation.GetFrameDurationInMs( 0 ) && 50 == animation.GetFrameDurationInMs( 1 ) && 150 == animation.GetFrameDurationInMs( 2 ) );
        ASSERT_TRUE( 2 == sheet.GetPageCount() && GUCEF_NULL == sheet.GetPage( 2 ) && 512 == sheet.GetPageSizeInBytes( 1 ) && 0 == sheet.GetPageSizeInBytes( 2 ) && 1024 == sheet.GetSizeInBytes() );
        ASSERT_TRUE( "units/spin_8x6_sheet1.png" == sheet.GetPage( 1 )->path && 16 == sheet.GetPage( 1 )->width && 8 == sheet.GetPage( 1 )->height );
        const IMAGE::CSpriteSheet::SFrame* frame = sheet.GetFrame( 1, 2 );
        ASSERT_TRUE( GUCEF_NULL != frame && 1 == frame->page && 11 == frame->x && 1 == frame->y && 4 == frame->width && 3 == frame->height && 3 == frame->trimX && 2 == frame->trimY );
        ASSERT_TRUE( GUCEF_NULL != frame && 1.0f == frame->pivotX && 3.0f == frame->pivotY );
        ASSERT_TRUE( GUCEF_NULL == sheet.GetFrame( 2, 0 ) && GUCEF_NULL == sheet.GetFrame( 0, 3 ) );

        // the player finds its frame on it
        IMAGE::CSpritePlayer player;
        ASSERT_TRUE( GUCEF_NULL == player.GetPicture( sheet ) );
        player.SetAnimation( &animation );
        player.SetAngle( 180.0f );
        player.Step( 200 );
        ASSERT_TRUE( frame == player.GetPicture( sheet ) );

        // frame 1 has the pixels of frame 0 at another place of the whole frame: it shares the rectangle. Its pivot is outside of that
        std::string text = MakeSidecar( "spin", 1 );
        ASSERT_TRUE( Replace( text, "\"x\": 6, \"y\": 1", "\"x\": 1, \"y\": 1" ) && Replace( text, "\"x\": 2.0, \"y\": 4.0", "\"x\": -2.5, \"y\": 7.0" ) );
        source.Set( "units/spin_8x6.json", text );
        ASSERT_TRUE( sheet.Load( "units/spin_8x6.json", source, reason ) );
        const IMAGE::CSpriteSheet::SFrame* first = sheet.GetFrame( 0, 0 );
        const IMAGE::CSpriteSheet::SFrame* second = sheet.GetFrame( 0, 1 );
        ASSERT_TRUE( GUCEF_NULL != first && GUCEF_NULL != second && first->x == second->x && first->y == second->y && 1 == first->trimX && 2 == second->trimX );
        ASSERT_TRUE( GUCEF_NULL != second && -2.5f == second->pivotX && 7.0f == second->pivotY );

        // a sheet without a pivot is one too
        text = MakeSidecar( "spin", 1 );
        ASSERT_TRUE( Replace( text, "\"pivot\": { \"x\": 4.0, \"y\": 5.0 },", "" ) );
        while ( Replace( text, "\"pivot\"", "\"other\"" ) ) {}
        source.Set( "units/spin_8x6.json", text );
        ASSERT_TRUE( sheet.Load( "units/spin_8x6.json", source, reason ) && !sheet.GetPivot( x, y ) );

        ASSERT_TRUE( "a/b/" == IMAGE::CSpriteSheet::GetFolderOfPath( "a/b/c.json" ) && "c.json" == IMAGE::CSpriteSheet::GetFileNameOfPath( "a/b/c.json" ) );
        ASSERT_TRUE( IMAGE::CSpriteSheet::GetFolderOfPath( "c.json" ).IsNULLOrEmpty() && "c.json" == IMAGE::CSpriteSheet::GetFileNameOfPath( "c.json" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite sheet: a sidecar that is newer, broken or at odds with itself is refused with the reason, and what was loaded stays" )
    GUCEF_TESTFW_SKIP_IF( !LoadJsonCodec(), "the JSON codec plugin is not there" );
    try
    {
        struct SCase
        {
            const char* from;
            UInt32 index;
            const char* to;
            const char* reason;
        };
        static const SCase cases[] =
        {
            { "\"photobooth\": 1",                  0, "\"photobooth\": 2",                 "version 2, which is newer than the 1"              },
            { "\"photobooth\": 1",                  0, "\"photobooth\": 0",                 "\"photobooth\" is \"0\""                           },
            { "\"photobooth\": 1",                  0, "\"photobooth\": 1.5",               "\"photobooth\" is \"1.5"                           },
            { "\"photobooth\": 1",                  0, "\"other\": 1",                      "not a sidecar of the photobooth"                   },
            { "\"image\"",                          0, "\"picture\"",                       "how large a frame is"                              },
            { "\"width\": 8",                       0, "\"width\": 0",                      "not a whole number from 1 to 16384"                },
            { "\"width\": 8",                       0, "\"width\": 16385",                  "not a whole number from 1 to 16384"                },
            { "\"width\": 8",                       0, "\"width\": -8",                     "not a whole number from 1 to 16384"                },
            { "\"width\": 8",                       0, "\"width\": \"8 pixels\"",           "not a whole number from 1 to 16384"                },
            { "\"straight\"",                       0, "\"premultiplied\"",                 "not straight or opaque"                            },
            { "\"x\": 4.0",                         0, "\"x\": \"left\"",                   "which is no place"                                 },
            { "\"x\": 4.0",                         0, "\"x\": 1e30",                       "which is no place"                                 },
            { "\"sheets\"",                         0, "\"pages\"",                         "has no sheets"                                     },
            { "\"sheets\"",                         0, "\"clips\"",                         "has no sheets, only a clip per direction"          },
            { "\"file\": \"spin_8x6_sheet0.png\"",  1, "\"file\": \"../sheet0.png\"",       "not the name of a file beside the sidecar"         },
            { "\"file\": \"spin_8x6_sheet0.png\"",  1, "\"file\": \"C:sheet0.png\"",        "not the name of a file beside the sidecar"         },
            { "\"file\": \"spin_8x6_sheet0.png\"",  1, "\"file\": \"\"",                    "not the name of a file beside the sidecar"         },
            { "\"file\": \"spin_8x6_sheet0.png\"",  1, "\"file\": \"gone.png\"",            "the file \"gone.png\" is missing"                  },
            { "\"width\": 16",                      0, "\"width\": 14",                     "entry 2 of the frames: \"x\" is \"11\""            },
            { "\"width\": 16",                      0, "\"width\": 3",                      "entry 0 of the frames: it is larger than its sheet" },
            { "\"animation\"",                      0, "\"motion\"",                        "it is a still"                                     },
            { "\"frames\": 3",                      0, "\"frames\": 1025",                  "not a whole number from 1 to 1024"                 },
            { "\"frames\": 3",                      0, "\"frames\": 4",                     "lists 6 frames where 4 frames in 2 directions are 8" },
            { "\"directions\": 2",                  0, "\"directions\": 65",                "not a whole number from 1 to 64"                   },
            { "\"loop\": true",                     0, "\"loop\": 7",                       "does not say whether the animation loops"          },
            { "\"durationMs\": 300",                0, "\"durationMs\": 301",               "last 300 ms together, not the 301"                 },
            { "\"durationMs\": 100",                0, "\"durationMs\": 0",                 "entry 0 of the frames: \"durationMs\" is \"0\""    },
            { "\"durationMs\": 100",                0, "\"durationMs\": 60001",             "entry 0 of the frames: \"durationMs\" is \"60001\"" },
            { "\"durationMs\": 100",                1, "\"durationMs\": 90",                "entry 3 of the frames: frame 0 does not last as long in every direction" },
            { "\"frame\": 2",                       1, "\"frame\": 1",                      "entry 5 of the frames: frame 1 of direction 1 is there twice" },
            { "\"frame\": 2",                       1, "\"frame\": 3",                      "entry 5 of the frames: \"frame\" is \"3\""         },
            { "\"direction\": 1",                   0, "\"direction\": 2",                  "entry 3 of the frames: \"direction\" is \"2\""     },
            { "\"x\": 6",                           0, "\"x\": -1",                         "entry 1 of the frames: \"x\" is \"-1\""            },
            { "\"x\": 6",                           0, "\"x\": 6.5",                        "entry 1 of the frames: \"x\" is \"6.5"             },
            { "\"y\": 1,",                          0, "\"y\": 6,",                         "entry 0 of the frames: \"y\" is \"6\", not a whole number from 0 to 5" },
            { "\"height\": 3",                      0, "\"height\": 7",                     "entry 0 of the frames: \"height\" is \"7\""        },
            { "\"trimX\": 3",                       0, "\"trimX\": 5",                      "entry 2 of the frames: \"trimX\" is \"5\", not a whole number from 0 to 4" },
            { "\"sourceWidth\": 8",                 0, "\"sourceWidth\": 9",                "entry 0 of the frames: \"sourceWidth\" is \"9\""   },
            { "\"sheet\": 1",                       0, "\"sheet\": 2",                      "entry 3 of the frames: \"sheet\" is \"2\""         },
            { "\"sheet\": 1",                       0, "\"sheet\": 0",                      "entry 3 of the frames: its file is not that of its sheet" },
            { "\"pivot\"",                          0, "\"other\"",                         "it has a pivot and the sheet has none"             },
            { "\"pivot\"",                          1, "\"other\"",                         "it has no pivot and the sheet has one"             }
        };
        CMemorySource source;
        AddSprite( source, "spin", 1 );
        AddSprite( source, "good", 1 );
        IMAGE::CSpriteSheet sheet;
        CORE::CString reason;
        ASSERT_TRUE( sheet.Load( "good_8x6.json", source, reason ) );
        for ( size_t i=0; i<sizeof( cases ) / sizeof( cases[ 0 ] ); ++i )
        {
            std::string text = MakeSidecar( "spin", 1 );
            ASSERT_TRUE( Replace( text, cases[ i ].from, cases[ i ].to, cases[ i ].index ) );
            source.Set( "spin_8x6.json", text );
            const bool loaded = sheet.Load( "spin_8x6.json", source, reason );
            if ( loaded || !Has( reason, cases[ i ].reason ) || !Has( reason, "spin_8x6.json" ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "case " << (UInt32) i << " (" << cases[ i ].to << "): " << ( loaded ? "it is not refused" : reason.C_String() ) );
            ASSERT_FALSE( loaded );
            ASSERT_TRUE( Has( reason, cases[ i ].reason ) && Has( reason, "spin_8x6.json" ) );
        }
        ASSERT_TRUE( "good_8x6.json" == sheet.GetPath() && 3 == sheet.GetAnimation().GetFrameCount() && GUCEF_NULL != sheet.GetFrame( 1, 2 ) );

        ASSERT_TRUE( !sheet.Load( "nothing.json", source, reason ) && Has( reason, "there is no file" ) );
        source.Set( "empty.json", "" );
        ASSERT_TRUE( !sheet.Load( "empty.json", source, reason ) && Has( reason, "there is no file" ) );
        source.Set( "text.json", "this is not a sidecar" );
        ASSERT_FALSE( sheet.Load( "text.json", source, reason ) );
        source.Set( "list.json", "[ 1, 2 ]" );
        ASSERT_FALSE( sheet.Load( "list.json", source, reason ) );
        source.Set( "cut.json", MakeSidecar( "spin", 1 ).substr( 0, 900 ) );
        ASSERT_FALSE( sheet.Load( "cut.json", source, reason ) );
        ASSERT_TRUE( "good_8x6.json" == sheet.GetPath() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite sheet: the turntable of the tests of the photobooth writer" )
    GUCEF_TESTFW_SKIP_IF( !LoadJsonCodec(), "the JSON codec plugin is not there" );
    try
    {
        const std::string base = "photos/Disc_Three_point_turntable_0001_32x32";
        CMemorySource source;
        source.Set( base + ".json", TurntableSidecar );
        IMAGE::CSpriteSheet sheet;
        CORE::CString reason;
        ASSERT_TRUE( !sheet.Load( ( base + ".json" ).c_str(), source, reason ) && Has( reason, "_sheet0.png\" is missing" ) );
        source.Set( base + "_sheet0.png", "only its name counts here" );
        ASSERT_TRUE( sheet.Load( ( base + ".json" ).c_str(), source, reason ) );
        const IMAGE::CSpriteAnimation& animation = sheet.GetAnimation();
        ASSERT_TRUE( "turntable" == animation.GetName() && 4 == animation.GetFrameCount() && 2 == animation.GetDirectionCount() && animation.IsLooping() && 333 == animation.GetTotalDurationInMs() );
        ASSERT_TRUE( 83 == animation.GetFrameDurationInMs( 0 ) && 84 == animation.GetFrameDurationInMs( 1 ) && 83 == animation.GetFrameDurationInMs( 2 ) && 83 == animation.GetFrameDurationInMs( 3 ) );
        ASSERT_TRUE( 1 == sheet.GetPageCount() && 58 * 38 * 4 == sheet.GetSizeInBytes() );
        Float32 x = 0.0f, y = 0.0f;
        ASSERT_TRUE( sheet.GetPivot( x, y ) && 16.0f == x && 24.0f == y );
        for ( UInt32 d=0; d<2; ++d )
        {
            for ( UInt32 f=0; f<4; ++f )
            {
                const IMAGE::CSpriteSheet::SFrame* frame = sheet.GetFrame( d, f );
                ASSERT_TRUE( GUCEF_NULL != frame && 2 + 14 * f == frame->x && 2 + 18 * d == frame->y && 12 == frame->width && 16 == frame->height );
                ASSERT_TRUE( GUCEF_NULL != frame && 4 + 3 * f == frame->trimX && 6 + 2 * d == frame->trimY );
                // with what was cut the pivot is at one place of all frames
                ASSERT_TRUE( GUCEF_NULL != frame && 16.0f == frame->pivotX + (Float32) frame->trimX && 24.0f == frame->pivotY + (Float32) frame->trimY );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite sheet set: the other sizes beside a sidecar are found, a broken one is left out, and the size for a number of pixels" )
    GUCEF_TESTFW_SKIP_IF( !LoadJsonCodec(), "the JSON codec plugin is not there" );
    try
    {
        CMemorySource source;
        AddSprite( source, "units/spin", 1 );
        AddSprite( source, "units/spin", 2 );
        AddSprite( source, "units/spin", 4 );
        AddSprite( source, "units/spin_big", 8 );
        AddSprite( source, "spin", 8 );
        source.Set( "units/spin_24x18.json", "{ \"photobooth\": 9 }" );
        IMAGE::CSpriteSheetSet sheets;
        CORE::CString reason;
        ASSERT_TRUE( 0 == sheets.GetTierCount() && 0 == sheets.GetTierForSize( 5, 5 ) && GUCEF_NULL == sheets.GetTier( 0 ) );
        ASSERT_TRUE( sheets.Load( "units/spin_16x12.json", source, reason ) );
        ASSERT_TRUE( 3 == sheets.GetTierCount() && 8 == sheets.GetTier( 0 )->GetWidth() && 16 == sheets.GetTier( 1 )->GetWidth() && 32 == sheets.GetTier( 2 )->GetWidth() && GUCEF_NULL == sheets.GetTier( 3 ) );
        ASSERT_TRUE( 3 == sheets.GetAnimation().GetFrameCount() );
        ASSERT_TRUE( 0 == sheets.GetTierForSize( 0, 0 ) && 0 == sheets.GetTierForSize( 8, 6 ) && 1 == sheets.GetTierForSize( 9, 6 ) && 1 == sheets.GetTierForSize( 8, 7 ) );
        ASSERT_TRUE( 1 == sheets.GetTierForSize( 16, 12 ) && 2 == sheets.GetTierForSize( 17, 12 ) && 2 == sheets.GetTierForSize( 500, 500 ) );

        // what does not belong to it
        IMAGE::CSpriteSheet other;
        ASSERT_TRUE( other.Load( "spin_64x48.json", source, reason ) && sheets.AddTier( other, reason ) && 4 == sheets.GetTierCount() );
        ASSERT_TRUE( !sheets.AddTier( other, reason ) && Has( reason, "has the size of" ) );
        std::string text = MakeSidecar( "spin", 8 );
        ASSERT_TRUE( Replace( text, "\"loop\": true", "\"loop\": false" ) );
        source.Set( "spin_64x48.json", text );
        ASSERT_TRUE( other.Load( "spin_64x48.json", source, reason ) && !sheets.AddTier( other, reason ) && Has( reason, "another animation" ) );
        text = MakeSidecar( "spin", 8 );
        ASSERT_TRUE( Replace( text, "\"height\": 48", "\"height\": 60" ) );
        while ( Replace( text, "\"sourceHeight\": 48", "\"sourceHeight\": 60" ) ) {}
        source.Set( "spin_64x48.json", text );
        ASSERT_TRUE( other.Load( "spin_64x48.json", source, reason ) && !sheets.AddTier( other, reason ) && Has( reason, "other proportions" ) );
        ASSERT_TRUE( !sheets.AddTier( IMAGE::CSpriteSheet(), reason ) && 4 == sheets.GetTierCount() );

        // the one that is asked for has to be good
        ASSERT_TRUE( !sheets.Load( "units/spin_24x18.json", source, reason ) && Has( reason, "newer" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite sheet cache: the size that fits in what others leave of the budget" )
    GUCEF_TESTFW_SKIP_IF( !LoadJsonCodec(), "the JSON codec plugin is not there" );
    try
    {
        CMemorySource source;
        AddSprite( source, "spin", 1 );
        AddSprite( source, "spin", 2 );
        AddSprite( source, "spin", 4 );
        AddSprite( source, "walk", 1 );
        AddSprite( source, "walk", 2 );
        // two pages of 16 x 8 pixels of 4 bytes: 1024, 4096 and 16384 bytes
        IMAGE::CSpriteSheetCache cache( source, 5000 );
        CORE::CString reason;
        const IMAGE::TSpriteSheetSetPtr spin = cache.GetSheets( "spin_8x6.json", reason );
        const IMAGE::TSpriteSheetSetPtr walk = cache.GetSheets( "walk_8x6.json", reason );
        ASSERT_TRUE( !spin.IsNULL() && 3 == spin->GetTierCount() && !walk.IsNULL() && 2 == walk->GetTierCount() );
        ASSERT_TRUE( cache.GetSheets( "spin_8x6.json", reason ).GetPointerAlways() == spin.GetPointerAlways() && 1 == source.reads[ "spin_8x6.json" ] );
        ASSERT_TRUE( cache.GetSheets( "gone_8x6.json", reason ).IsNULL() && Has( reason, "there is no file" ) );
        UInt32 tier = 9;
        ASSERT_TRUE( cache.ChooseTier( *spin, 8, 6, tier ) && 0 == tier );
        ASSERT_TRUE( cache.ChooseTier( *spin, 32, 24, tier ) && 1 == tier );
        cache.Hold( *spin->GetTier( 1 ) );
        cache.Hold( *spin->GetTier( 1 ) );
        ASSERT_TRUE( 4096 == cache.GetHeldBytes() && 0 == cache.GetUsedBytes() );
        // 904 bytes are left: not enough for any size of the other, and the held one is counted already
        ASSERT_TRUE( !cache.ChooseTier( *walk, 16, 12, tier ) && 0 == tier );
        ASSERT_TRUE( cache.ChooseTier( *spin, 16, 12, tier ) && 1 == tier );
        cache.SetBudgetInBytes( 5120 );
        ASSERT_TRUE( cache.ChooseTier( *walk, 16, 12, tier ) && 0 == tier );
        cache.Release( *spin->GetTier( 1 ) );
        ASSERT_TRUE( 4096 == cache.GetHeldBytes() );
        cache.Release( *spin->GetTier( 1 ) );
        cache.Release( *spin->GetTier( 1 ) );
        ASSERT_TRUE( 0 == cache.GetHeldBytes() && cache.ChooseTier( *walk, 16, 12, tier ) && 1 == tier );
        cache.SetBudgetInBytes( 96 * 1024 * 1024 );
        ASSERT_TRUE( IMAGE::CSpriteSheetCache::DefaultBudgetInBytes == cache.GetBudgetInBytes() && cache.ChooseTier( *spin, 32, 24, tier ) && 2 == tier );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite sheet cache: pages come in when they are locked, the one that was not used the longest goes first, and a locked one stays" )
    GUCEF_TESTFW_SKIP_IF( !LoadJsonCodec() || !LoadPngDecoder(), "the JSON codec plugin or an image plugin that reads PNG is not there" );
    try
    {
        CMemorySource source;
        AddSprite( source, "a", 1 );
        AddSprite( source, "b", 1 );
        // pages of 512 bytes: two of them fit
        CRecordingCache cache( source, 1200 );
        CORE::CString reason;
        const IMAGE::TSpriteSheetSetPtr aSet = cache.GetSheets( "a_8x6.json", reason );
        const IMAGE::TSpriteSheetSetPtr bSet = cache.GetSheets( "b_8x6.json", reason );
        ASSERT_TRUE( !aSet.IsNULL() && !bSet.IsNULL() );
        const IMAGE::CSpriteSheet& a = *aSet->GetTier( 0 );
        const IMAGE::CSpriteSheet& b = *bSet->GetTier( 0 );
        ASSERT_TRUE( 0 == source.reads[ "a_8x6_sheet0.png" ] && 0 == cache.GetUsedBytes() );

        // the pixels are RGBA: frame 2 of direction 1 is at (11, 1)
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( cache.LockPage( a, 1, pixels, reason ) && !pixels.IsNULL() && 16 == pixels->GetWidthInPixels() && 8 == pixels->GetHeightInPixels() );
        ASSERT_TRUE( IMAGE::PSF_RGBA == pixels->GetPixelStorageFormat() );
        const UInt8* pixel = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( 1 * 16 + 11 ) * 4;
        ASSERT_TRUE( 150 == pixel[ 0 ] && 100 == pixel[ 1 ] && 200 == pixel[ 2 ] && 255 == pixel[ 3 ] && 0 == pixel[ -1 ] );
        cache.UnlockPage( a, 1 );
        ASSERT_TRUE( 512 == cache.GetUsedBytes() && cache.HasPage( "a_8x6_sheet1.png" ) && !cache.HasPage( "a_8x6_sheet0.png" ) );

        ASSERT_TRUE( LockAndUnlock( cache, a, 0 ) && LockAndUnlock( cache, a, 1 ) && 1024 == cache.GetUsedBytes() && 1 == source.reads[ "a_8x6_sheet1.png" ] );
        ASSERT_TRUE( cache.LockPage( b, 0, pixels, reason ) );
        ASSERT_TRUE( !cache.HasPage( "a_8x6_sheet0.png" ) && cache.HasPage( "a_8x6_sheet1.png" ) && cache.HasPage( "b_8x6_sheet0.png" ) && 1024 == cache.GetUsedBytes() );
        ASSERT_TRUE( cache.told == "+a_8x6_sheet1.png +a_8x6_sheet0.png -a_8x6_sheet0.png +b_8x6_sheet0.png " );

        // two are locked: there is no room for a third, and nothing goes for it
        ASSERT_TRUE( cache.LockPage( a, 1, pixels, reason ) );
        ASSERT_TRUE( !cache.LockPage( b, 1, pixels, reason ) && Has( reason, "budget of 1200" ) && 1024 == cache.GetUsedBytes() && 0 == source.reads[ "b_8x6_sheet1.png" ] );
        cache.UnlockPage( a, 1 );
        ASSERT_TRUE( LockAndUnlock( cache, b, 1 ) && !cache.HasPage( "a_8x6_sheet1.png" ) && cache.HasPage( "b_8x6_sheet0.png" ) );
        ASSERT_TRUE( !cache.LockPage( b, 2, pixels, reason ) && Has( reason, "no page 2" ) );

        // a smaller budget drops what is not locked
        cache.SetBudgetInBytes( 100 );
        ASSERT_TRUE( cache.HasPage( "b_8x6_sheet0.png" ) && 512 == cache.GetUsedBytes() );
        cache.UnlockPage( b, 0 );
        ASSERT_TRUE( 0 == cache.GetUsedBytes() && !cache.HasPage( "b_8x6_sheet0.png" ) );
        cache.SetBudgetInBytes( 5000 );
        ASSERT_TRUE( LockAndUnlock( cache, b, 0 ) );
        cache.DropUnused();
        ASSERT_TRUE( 0 == cache.GetUsedBytes() && 1 == source.reads[ "a_8x6.json" ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sprite sheet cache: a page that is no picture, has another size or a type nothing reads is refused, and read again after the unused was dropped" )
    GUCEF_TESTFW_SKIP_IF( !LoadJsonCodec() || !LoadPngDecoder(), "the JSON codec plugin or an image plugin that reads PNG is not there" );
    try
    {
        CMemorySource source;
        AddSprite( source, "a", 1 );
        source.Set( "a_8x6_sheet0.png", "this is not a picture" );
        source.Set( "a_8x6_sheet1.png", MakePage( 1, 2 ) );
        CRecordingCache cache( source, 100000 );
        CORE::CString reason;
        const IMAGE::TSpriteSheetSetPtr sheets = cache.GetSheets( "a_8x6.json", reason );
        ASSERT_TRUE( !sheets.IsNULL() );
        const IMAGE::CSpriteSheet& a = *sheets->GetTier( 0 );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( !cache.LockPage( a, 0, pixels, reason ) && Has( reason, "cannot be read as png" ) );
        ASSERT_TRUE( !cache.LockPage( a, 1, pixels, reason ) && Has( reason, "is 32 x 16 pixels, its sheet says 16 x 8" ) );
        ASSERT_TRUE( !cache.LockPage( a, 1, pixels, reason ) && Has( reason, "is 32 x 16 pixels" ) && 1 == source.reads[ "a_8x6_sheet1.png" ] );
        ASSERT_TRUE( 0 == cache.GetUsedBytes() && cache.told.empty() && !cache.HasPage( "a_8x6_sheet1.png" ) );
        source.Set( "a_8x6_sheet1.png", MakePage( 1, 1 ) );
        ASSERT_FALSE( LockAndUnlock( cache, a, 1 ) );
        cache.DropUnused();
        ASSERT_TRUE( LockAndUnlock( cache, a, 1 ) && 512 == cache.GetUsedBytes() );

        std::string text = MakeSidecar( "b", 1 );
        while ( Replace( text, "_sheet0.png", "_sheet0.nothing" ) ) {}
        source.Set( "b_8x6.json", text );
        source.Set( "b_8x6_sheet0.nothing", "x" );
        source.Set( "b_8x6_sheet1.png", MakePage( 1, 1 ) );
        const IMAGE::TSpriteSheetSetPtr unknown = cache.GetSheets( "b_8x6.json", reason );
        ASSERT_TRUE( !unknown.IsNULL() && !cache.LockPage( *unknown->GetTier( 0 ), 0, pixels, reason ) && Has( reason, "there is no codec that reads" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // other tests count on the codecs of the module itself
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "spritesheettests" );
}

/*-------------------------------------------------------------------------*/
