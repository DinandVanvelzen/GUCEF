/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#include "gucefIMAGE_CGupImgImageCodec.h"
#define GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CGUPIMGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_CPhotoAnimationWriter.h"
#include "AssetWorkbenchLib_CPhotoContactSheet.h"
#include "AssetWorkbenchLib_CPhotoFileNamer.h"
#include "AssetWorkbenchLib_CPhotoOutputWriter.h"
#include "AssetWorkbenchLib_CPhotoboothAnimation.h"
#include "AssetWorkbenchLib_CPhotoboothControl.h"
#include "AssetWorkbenchLib_CPhotoboothFraming.h"
#include "AssetWorkbenchLib_CPhotoboothJob.h"
#include "AssetWorkbenchLib_CPhotoboothMotion.h"
#include "AssetWorkbenchLib_CPhotoboothMotionStage.h"
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#include "AssetWorkbenchLib_CPhotoboothSheetSettings.h"
#include "AssetWorkbenchLib_CSpriteSheetPacker.h"
#include "AssetWorkbenchLib_CWorkbenchCapturePass.h"
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestStageBackend.h"
#include "TestAssetWorkbenchPhotoAnimation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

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

typedef MATH::CTVector3D< Float32 > TVector;
typedef MATH::CTQuaternion< Float32 > TQuaternion;

const Float32 HalfPi = 1.57079632679489661923f;

bool
Near( Float64 a, Float64 b, Float64 tolerance = 1e-5 )
{
    return fabs( a - b ) <= tolerance;
}

bool
IsAt( const TVector& v, Float32 x, Float32 y, Float32 z, Float64 tolerance = 1e-5 )
{
    return Near( v.x, x, tolerance ) && Near( v.y, y, tolerance ) && Near( v.z, z, tolerance );
}

/** Where the pose of a frame turns an axis of the content to */
TVector
Turned( const CPhotoboothMotion& motion, UInt32 frame, UInt32 direction, Float32 viewYaw, Float32 x, Float32 y, Float32 z )
{
    CPhotoboothMotion::SPose pose;
    motion.Evaluate( frame, direction, viewYaw, pose );
    return pose.rotation.Rotate( TVector( x, y, z ) );
}

bool
IsSamePose( const CPhotoboothMotion::SPose& a, const CPhotoboothMotion::SPose& b )
{
    return a.rotation == b.rotation && a.offset.x == b.offset.x && a.offset.y == b.offset.y && a.offset.z == b.offset.z &&
           a.clipTimeMs == b.clipTimeMs && a.lightAzimuthDegrees == b.lightAzimuthDegrees;
}

IMAGE::TPixelMapPtr
MakePicture( UInt32 width, UInt32 height )
{
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    memset( picture->GetDataPtr(), 0, (size_t) width * height * 4 );
    return picture;
}

UInt8*
PixelOf( const IMAGE::TPixelMapPtr& picture, UInt32 x, UInt32 y )
{
    return static_cast< UInt8* >( const_cast< IMAGE::CPixelMap& >( *picture ).GetDataPtr() ) + ( (size_t) y * picture->GetWidthInPixels() + x ) * 4;
}

/** A rectangle whose pixels all differ a little, so that a frame that moved or was cut wrong is noticed */
void
FillRect( const IMAGE::TPixelMapPtr& picture, UInt32 left, UInt32 top, UInt32 width, UInt32 height, UInt32 seed )
{
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x )
        {
            UInt8* p = PixelOf( picture, left + x, top + y );
            p[ 0 ] = (UInt8) ( 40 + seed * 37 + x * 5 );
            p[ 1 ] = (UInt8) ( 90 + seed * 11 + y * 7 );
            p[ 2 ] = (UInt8) ( seed * 71 + x + y );
            p[ 3 ] = (UInt8) ( 0 == ( x + y ) % 5 ? 128 : 255 );
        }
    }
}

void
FillColour( const IMAGE::TPixelMapPtr& picture, UInt32 left, UInt32 top, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{
    for ( UInt32 y=top; y<top + height; ++y )
    {
        for ( UInt32 x=left; x<left + width; ++x )
        {
            UInt8* p = PixelOf( picture, x, y );
            p[ 0 ] = r;
            p[ 1 ] = g;
            p[ 2 ] = b;
            p[ 3 ] = a;
        }
    }
}

/** The number of pixels that differ; the colour of pixels that are transparent in both counts only when 'exact' is set */
UInt32
CountDifferent( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b, bool exact )
{
    if ( a.IsNULL() || b.IsNULL() || a->GetWidthInPixels() != b->GetWidthInPixels() || a->GetHeightInPixels() != b->GetHeightInPixels() )
        return 0xFFFFFFFFU;
    UInt32 count = 0;
    for ( UInt32 y=0; y<a->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=0; x<a->GetWidthInPixels(); ++x )
        {
            const UInt8* pa = PixelOf( a, x, y );
            const UInt8* pb = PixelOf( b, x, y );
            if ( !exact && 0 == pa[ 3 ] && 0 == pb[ 3 ] )
                continue;
            if ( 0 != memcmp( pa, pb, 4 ) )
                ++count;
        }
    }
    return count;
}

/** The rectangle of a frame on its sheet, put back where it was cut from */
bool
Restore( const IMAGE::TPixelMapPtr& sheet, const CSpriteSheetPacker::SPlacement& place, IMAGE::TPixelMapPtr& picture )
{
    if ( sheet.IsNULL() || place.x + place.width > sheet->GetWidthInPixels() || place.y + place.height > sheet->GetHeightInPixels() )
        return false;
    IMAGE::TPixelMapPtr cut = MakePicture( place.width, place.height );
    for ( UInt32 y=0; y<place.height; ++y )
        memcpy( PixelOf( cut, 0, y ), PixelOf( sheet, place.x, place.y + y ), (size_t) place.width * 4 );
    return CSpriteSheetPacker::Untrim( *cut, place.trimX, place.trimY, place.sourceWidth, place.sourceHeight, picture );
}

typedef GUCEF::vector< IMAGE::TPixelMapPtr > TPictureVector;

/** Twelve frames of 40 x 30 with a rectangle in each: number 5 has the pixels of number 2 at another place, number 11 has nothing */
void
MakeFrames( TPictureVector& frames )
{
    frames.clear();
    for ( UInt32 i=0; i<12; ++i )
    {
        IMAGE::TPixelMapPtr frame = MakePicture( 40, 30 );
        const UInt32 like = 5 == i ? 2 : i;
        if ( 11 != i )
            FillRect( frame, 1 + i, 2 + i / 2, 9 + ( like * 7 ) % 17, 6 + ( like * 5 ) % 13, like );
        frames.push_back( frame );
    }
}

bool
AddTrimmed( CSpriteSheetPacker& packer, const TPictureVector& frames )
{
    for ( size_t i=0; i<frames.size(); ++i )
    {
        IMAGE::TPixelMapPtr trimmed;
        UInt32 trimX = 0, trimY = 0;
        if ( !CSpriteSheetPacker::Trim( *frames[ i ], trimmed, trimX, trimY ) ||
             !packer.AddFrame( trimmed, trimX, trimY, frames[ i ]->GetWidthInPixels(), frames[ i ]->GetHeightInPixels() ) )
            return false;
    }
    return true;
}

/** Whether every frame has the gutter around it, to the sides of its sheet and to every other frame that is not the same one */
bool
HasGutters( const CSpriteSheetPacker& packer, UInt32 gutter )
{
    for ( UInt32 i=0; i<packer.GetFrameCount(); ++i )
    {
        const CSpriteSheetPacker::SPlacement& a = packer.GetPlacement( i );
        UInt32 width = 0, height = 0;
        if ( !packer.GetSheetSize( a.sheet, width, height ) || a.x < gutter || a.y < gutter || a.x + a.width + gutter > width || a.y + a.height + gutter > height )
            return false;
        for ( UInt32 j=0; j<i; ++j )
        {
            const CSpriteSheetPacker::SPlacement& b = packer.GetPlacement( j );
            if ( a.sheet != b.sheet || a.sharedWith == b.sharedWith )
                continue;
            const bool apart = a.x + a.width + gutter <= b.x || b.x + b.width + gutter <= a.x || a.y + a.height + gutter <= b.y || b.y + b.height + gutter <= a.y;
            if ( !apart )
                return false;
        }
    }
    return true;
}

bool
IsPowerOfTwo( UInt32 value )
{
    return value > 0 && 0 == ( value & ( value - 1 ) );
}

UInt32
ReadUInt( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsUInt32( 0xFFFFFFFFU, true );
}

CORE::CString
ReadText( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

bool
ReadJson( const CORE::CString& path, CORE::CDataNode& tree )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && !codec.IsNULL() && codec->BuildDataTree( &tree, path );
}

/** Writes the tree as JSON and reads it back */
bool
JsonRoundTrip( const CORE::CDataNode& written, CORE::CDataNode& read )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
        return false;
    const CORE::CString path = CORE::CombinePath( MakeCleanTestDir( "photo_animation_json" ), "tree.json" );
    return codec->StoreDataTree( &written, path ) && codec->BuildDataTree( &read, path );
}

/** A turntable of 4 frames in 2 directions, 32 x 32 rendered, written as 32 x 32 and 16 x 16 */
CPhotoboothSettings
MakeAnimatedSettings( void )
{
    CPhotoboothSettings settings;
    settings.width = 32;
    settings.height = 32;
    settings.motion.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
    settings.motion.frames = 4;
    settings.motion.directions = 2;
    settings.motion.framesPerSecond = 12.0f;
    CPhotoboothSheetSettings::TryParseSizes( "32,16", settings.sheet.sizes );
    return settings;
}

/** The pictures of those settings: a rectangle that moves with the frame, in a colour of the direction */
bool
AddPictures( CPhotoboothAnimation& animation )
{
    CORE::CString problem;
    for ( UInt32 d=0; d<animation.GetMotion().directions; ++d )
    {
        for ( UInt32 f=0; f<animation.GetMotion().frames; ++f )
        {
            IMAGE::TPixelMapPtr picture = MakePicture( 32, 32 );
            FillColour( picture, 4 + 3 * f, 6 + 2 * d, 12, 16, (UInt8) ( 60 + 40 * f ), (UInt8) ( 200 * d ), 90, 255 );
            if ( !animation.AddPicture( f, d, *picture, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Photo animation: " << problem );
                return false;
            }
        }
    }
    return true;
}

/** What a capture gives with it: a picture, the light rig and the pivot */
void
MakeResult( UInt32 width, UInt32 height, CPhotoboothResult& result )
{
    result.Clear();
    result.success = true;
    result.picture = MakePicture( width, height );
    FillColour( result.picture, width / 4, height / 4, width / 2, height / 2, 200, 120, 40, 255 );
    result.tiles = 3;
    result.renderMs = 5;
    result.processMs = 7;
    result.glowPixels = 11;
    result.hasPivot = true;
    result.pivotX = 0.5f * (Float32) width;
    result.pivotY = 0.75f * (Float32) height;
    result.boundsX = width / 4;
    result.boundsY = height / 4;
    result.boundsWidth = width / 2;
    result.boundsHeight = height / 2;
    result.cookTarget = "ogre";
    result.renderer = "None";
    CStageLightRig::MakeSeeded( 1, result.lightRig );
}

/** The number of files of a folder of the disk */
UInt32
CountFiles( const CORE::CString& folder )
{
    UInt32 count = 0;
    struct CORE::SDI_Data* entries = CORE::DI_First_Dir_Entry( folder.C_String() );
    if ( GUCEF_NULL == entries )
        return 0;
    do
    {
        if ( 0 != CORE::DI_Is_It_A_File( entries ) )
            ++count;
    }
    while ( 0 != CORE::DI_Next_Dir_Entry( entries ) );
    CORE::DI_Cleanup( entries );
    return count;
}

}
/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestMotionPoses( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photo animation: a clip plays from its start to its end, as many frames as its length has at the frame rate, and a range that the clip does not have is refused" )
    try
    {
        CPhotoboothMotion motion;
        CORE::CString problem;
        ASSERT_FALSE( motion.IsAnimated() );
        motion.SetKind( CPhotoboothMotion::KIND_CLIP );
        motion.clip = "Step";
        motion.startMs = 100;
        motion.framesPerSecond = 10.0f;
        ASSERT_TRUE( motion.IsAnimated() && 0 == motion.frames && CPhotoboothMotion::PIVOT_ORIGIN == motion.pivot && "Step" == motion.GetOutputName() );

        // 800 ms at 10 frames per second: 8 frames of a loop, the end is the start again
        CPhotoboothMotion loop( motion );
        ASSERT_TRUE( loop.Resolve( 900, problem ) && 8 == loop.frames && 900 == loop.endMs );
        CPhotoboothMotion::SPose pose;
        loop.Evaluate( 0, 0, 0.0f, pose );
        ASSERT_TRUE( 100 == pose.clipTimeMs );
        loop.Evaluate( 1, 0, 0.0f, pose );
        ASSERT_TRUE( 200 == pose.clipTimeMs );
        loop.Evaluate( 7, 0, 0.0f, pose );
        ASSERT_TRUE( 800 == pose.clipTimeMs );

        // one more when it does not loop: the last frame is the end
        CPhotoboothMotion once( motion );
        once.loop = false;
        ASSERT_TRUE( once.Resolve( 900, problem ) && 9 == once.frames );
        once.Evaluate( 8, 0, 0.0f, pose );
        ASSERT_TRUE( 900 == pose.clipTimeMs );

        // a number of frames of its own spreads them over the range
        CPhotoboothMotion four( motion );
        four.frames = 4;
        ASSERT_TRUE( four.Resolve( 900, problem ) && 4 == four.frames );
        four.Evaluate( 3, 0, 0.0f, pose );
        ASSERT_TRUE( 700 == pose.clipTimeMs );

        CPhotoboothMotion late( motion );
        late.endMs = 1000;
        ASSERT_FALSE( late.Resolve( 900, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "900" ) >= 0 && 0 == late.frames );
        late = motion;
        ASSERT_FALSE( late.Resolve( 100, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: a turntable turns the content counter clockwise by equal steps, every direction starts a part of a turn further, and its axis leans towards the viewer or to the right" )
    try
    {
        CPhotoboothMotion motion;
        motion.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        motion.frames = 4;
        motion.directions = 2;
        ASSERT_TRUE( 360.0f == motion.degrees );
        ASSERT_TRUE( IsAt( Turned( motion, 0, 0, 0.0f, 0, 0, 1 ), 0, 0, 1 ) && IsAt( Turned( motion, 1, 0, 0.0f, 0, 0, 1 ), 1, 0, 0 ) );
        ASSERT_TRUE( IsAt( Turned( motion, 2, 0, 0.0f, 0, 0, 1 ), 0, 0, -1 ) && IsAt( Turned( motion, 3, 0, 0.0f, 0, 0, 1 ), -1, 0, 0 ) );
        ASSERT_TRUE( IsAt( Turned( motion, 0, 1, 0.0f, 0, 0, 1 ), 0, 0, -1 ) && IsAt( Turned( motion, 1, 1, 0.0f, 0, 0, 1 ), -1, 0, 0 ) );

        // a part of a turn that does not loop ends on its last angle
        CPhotoboothMotion part( motion );
        part.degrees = 90.0f;
        part.loop = false;
        part.frames = 3;
        ASSERT_TRUE( IsAt( Turned( part, 1, 0, 0.0f, 0, 0, 1 ), 0.70710678f, 0, 0.70710678f ) && IsAt( Turned( part, 2, 0, 0.0f, 0, 0, 1 ), 1, 0, 0 ) );

        // the axis leans a quarter: it points at the viewer, or to the right of the picture, in every frame
        CPhotoboothMotion leaning( motion );
        leaning.axisTilt = 90.0f;
        for ( UInt32 f=0; f<4; ++f )
        {
            leaning.axisTiltTowards = 0.0f;
            ASSERT_TRUE( IsAt( Turned( leaning, f, 0, 0.0f, 0, 1, 0 ), 0, 0, 1 ) && IsAt( Turned( leaning, f, 1, HalfPi, 0, 1, 0 ), 1, 0, 0 ) );
            leaning.axisTiltTowards = 90.0f;
            ASSERT_TRUE( IsAt( Turned( leaning, f, 0, 0.0f, 0, 1, 0 ), 1, 0, 0 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: a sway rolls to the right and to the left as the viewer sees it, a drift goes along the axes of the picture and back, a light sweep turns the lights alone" )
    try
    {
        CPhotoboothMotion::SPose pose;
        CPhotoboothMotion sway;
        sway.SetKind( CPhotoboothMotion::KIND_SWAY );
        sway.frames = 4;
        ASSERT_TRUE( 10.0f == sway.degrees );
        // sin 10 and cos 10 degrees
        ASSERT_TRUE( IsAt( Turned( sway, 0, 0, 0.0f, 0, 1, 0 ), 0, 1, 0 ) && IsAt( Turned( sway, 1, 0, 0.0f, 0, 1, 0 ), 0.17364818f, 0.98480775f, 0 ) );
        ASSERT_TRUE( IsAt( Turned( sway, 2, 0, 0.0f, 0, 1, 0 ), 0, 1, 0 ) && IsAt( Turned( sway, 3, 0, 0.0f, 0, 1, 0 ), -0.17364818f, 0.98480775f, 0 ) );
        // seen from the right side the right of the picture is -z
        ASSERT_TRUE( IsAt( Turned( sway, 1, 0, HalfPi, 0, 1, 0 ), 0, 0.98480775f, -0.17364818f ) );
        // a quarter of the phase starts it at the right
        sway.phase = 0.25f;
        ASSERT_TRUE( IsAt( Turned( sway, 0, 0, 0.0f, 0, 1, 0 ), 0.17364818f, 0.98480775f, 0 ) );

        CPhotoboothMotion drift;
        drift.SetKind( CPhotoboothMotion::KIND_DRIFT );
        drift.frames = 4;
        drift.offset[ 0 ] = 0.2f;
        drift.offset[ 1 ] = 0.1f;
        drift.offset[ 2 ] = 0.5f;
        drift.Evaluate( 0, 0, 0.0f, pose );
        ASSERT_TRUE( IsAt( pose.offset, 0, 0, 0 ) );
        drift.Evaluate( 1, 0, 0.0f, pose );
        ASSERT_TRUE( IsAt( pose.offset, 0.2f, 0.1f, 0.5f ) && IsAt( pose.rotation.Rotate( TVector( 0, 0, 1 ) ), 0, 0, 1 ) );
        drift.Evaluate( 3, 0, 0.0f, pose );
        ASSERT_TRUE( IsAt( pose.offset, -0.2f, -0.1f, -0.5f ) );
        drift.Evaluate( 1, 0, HalfPi, pose );
        ASSERT_TRUE( IsAt( pose.offset, 0.5f, 0.1f, -0.2f ) );

        CPhotoboothMotion sweep;
        sweep.SetKind( CPhotoboothMotion::KIND_LIGHT_SWEEP );
        sweep.frames = 4;
        const Float32 azimuths[ 4 ] = { 0.0f, 45.0f, 0.0f, -45.0f };
        for ( UInt32 f=0; f<4; ++f )
        {
            sweep.Evaluate( f, 0, 0.7f, pose );
            ASSERT_TRUE( azimuths[ f ] == pose.lightAzimuthDegrees && IsAt( pose.offset, 0, 0, 0 ) && IsAt( pose.rotation.Rotate( TVector( 1, 2, 3 ) ), 1, 2, 3 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMotionLoop( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photo animation: a frame past the last one is the first one again, exactly, for every kind, and the step across the seam is the step between any two frames" )
    try
    {
        for ( Int32 k=(Int32) CPhotoboothMotion::KIND_CLIP; k<(Int32) CPhotoboothMotion::KIND_COUNT; ++k )
        {
            CPhotoboothMotion motion;
            CORE::CString problem;
            motion.SetKind( static_cast< CPhotoboothMotion::EKind >( k ) );
            motion.frames = 7;
            motion.directions = 3;
            motion.phase = 0.3f;
            motion.axisTilt = 20.0f;
            ASSERT_TRUE( motion.IsValid( problem ) && motion.Resolve( 700, problem ) && 21 == motion.GetPictureCount() );
            CPhotoboothMotion::EKind named = CPhotoboothMotion::KIND_NONE;
            ASSERT_TRUE( CPhotoboothMotion::TryGetKind( CPhotoboothMotion::GetKindName( motion.kind ), named ) && named == motion.kind );
            for ( UInt32 d=0; d<3; ++d )
            {
                CPhotoboothMotion::SPose first, next, middle;
                motion.Evaluate( 0, d, 0.4f, first );
                motion.Evaluate( 7, d, 0.4f, next );
                ASSERT_TRUE( IsSamePose( first, next ) );
                motion.Evaluate( 3, d, 0.4f, middle );
                ASSERT_FALSE( IsSamePose( first, middle ) );
            }
        }

        // the angle between two frames of a turntable of 7 frames has the cosine 0.6234898, the last and the first one included
        CPhotoboothMotion turntable;
        turntable.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        turntable.frames = 7;
        for ( UInt32 f=0; f<7; ++f )
        {
            const TVector a = Turned( turntable, f, 0, 0.0f, 0, 0, 1 );
            const TVector b = Turned( turntable, f + 1, 0, 0.0f, 0, 0, 1 );
            ASSERT_TRUE( Near( a.x * b.x + a.y * b.y + a.z * b.z, 0.6234898 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: the durations of the frames are whole milliseconds that add up to the length, and motions that cannot be made are refused with the reason" )
    try
    {
        CPhotoboothMotion motion;
        CORE::CString reason;
        motion.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        motion.frames = 12;
        motion.framesPerSecond = 12.0f;
        ASSERT_TRUE( 83 == motion.GetFrameDurationInMs( 0 ) && 84 == motion.GetFrameDurationInMs( 1 ) && 83 == motion.GetFrameDurationInMs( 2 ) );
        UInt32 sum = 0;
        for ( UInt32 f=0; f<12; ++f )
            sum += motion.GetFrameDurationInMs( f );
        ASSERT_TRUE( 1000 == sum && 1000 == motion.GetTotalDurationInMs() );
        motion.frameDurationMs = 40;
        ASSERT_TRUE( 40 == motion.GetFrameDurationInMs( 5 ) && 480 == motion.GetTotalDurationInMs() );

        ASSERT_TRUE( motion.IsValid( reason ) && reason.IsNULLOrEmpty() );
        CPhotoboothMotion refused( motion );
        refused.degrees = 90.0f;
        ASSERT_TRUE( !refused.IsValid( reason ) && reason.HasSubstr( "360" ) >= 0 );
        refused.loop = false;
        ASSERT_TRUE( refused.IsValid( reason ) );
        refused.phase = 0.5f;
        ASSERT_FALSE( refused.IsValid( reason ) );
        refused = motion;
        refused.frames = 0;
        ASSERT_FALSE( refused.IsValid( reason ) );
        refused = motion;
        refused.directions = 0;
        ASSERT_FALSE( refused.IsValid( reason ) );
        refused = motion;
        refused.frames = CPhotoboothMotion::MaxFrames;
        refused.directions = CPhotoboothMotion::MaxDirections;
        ASSERT_FALSE( refused.IsValid( reason ) );
        refused = motion;
        refused.fill = 0.0f;
        ASSERT_FALSE( refused.IsValid( reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMotionFraming( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photo animation: one camera has a box that turns about a leaning axis inside the free border in every frame of every direction, and as large as that allows" )
    try
    {
        CPhotoboothMotion motion;
        motion.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        motion.frames = 16;
        motion.directions = 4;
        motion.axisTilt = 25.0f;
        motion.axisTiltTowards = 30.0f;
        const Float32 yaw = 0.4f, pitch = 0.3f;
        const TVector centre( 0.3f, 1.0f, -0.2f );
        for ( UInt32 projection=0; projection<2; ++projection )
        {
            CPhotoboothFraming framing( yaw, pitch, 40.0f, 1.5f, 1 == projection, 0.9f );
            CPhotoboothFraming::TVector target, minimum, maximum;
            Float32 distance = 0.0f;
            ASSERT_FALSE( framing.Solve( target, distance ) || framing.GetBounds( minimum, maximum ) );

            GUCEF::vector< CPhotoboothFraming::TVector > points;
            for ( UInt32 d=0; d<motion.directions; ++d )
            {
                for ( UInt32 f=0; f<motion.frames; ++f )
                {
                    CPhotoboothMotion::SPose pose;
                    motion.Evaluate( f, d, yaw, pose );
                    for ( UInt32 c=0; c<8; ++c )
                    {
                        const TVector corner( 0 != ( c & 1 ) ? 1.0f : -1.0f, 0 != ( c & 2 ) ? 0.5f : -0.5f, 0 != ( c & 4 ) ? 0.25f : -0.25f );
                        const TVector placed = centre + pose.rotation.Rotate( corner );
                        points.push_back( CPhotoboothFraming::TVector( placed.x, placed.y, placed.z ) );
                        framing.AddPoint( points.back() );
                    }
                }
            }
            ASSERT_TRUE( 512 == framing.GetPointCount() && framing.Solve( target, distance ) && framing.GetBounds( minimum, maximum ) && distance > 0.0f );
            Float32 left = 1.0f, right = 0.0f, top = 1.0f, bottom = 0.0f;
            for ( size_t i=0; i<points.size(); ++i )
            {
                Float32 x = 0.0f, y = 0.0f;
                ASSERT_TRUE( framing.Project( points[ i ], target, distance, x, y ) );
                left = x < left ? x : left;
                right = x > right ? x : right;
                top = y < top ? y : top;
                bottom = y > bottom ? y : bottom;
                ASSERT_TRUE( points[ i ].x >= minimum.x && points[ i ].y >= minimum.y && points[ i ].z >= minimum.z );
                ASSERT_TRUE( points[ i ].x <= maximum.x && points[ i ].y <= maximum.y && points[ i ].z <= maximum.z );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photo animation: the box covers " << left << " to " << right << " and " << top << " to " << bottom );
            // nine tenths of the picture, in the middle of it: the free border is a twentieth on every side
            ASSERT_TRUE( left >= 0.05f - 1e-4f && right <= 0.95f + 1e-4f && top >= 0.05f - 1e-4f && bottom <= 0.95f + 1e-4f );
            const bool fullWidth = Near( left, 0.05, 1e-3 ) && Near( right, 0.95, 1e-3 );
            const bool fullHeight = Near( top, 0.05, 1e-3 ) && Near( bottom, 0.95, 1e-3 );
            ASSERT_TRUE( fullWidth || fullHeight );
        }

        // the camera of the first frame alone would cut the others off: a long box seen from its short side
        CPhotoboothMotion quarter;
        quarter.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        quarter.frames = 4;
        CPhotoboothFraming first( 0.0f, 0.0f, 40.0f, 1.0f, false, 1.0f );
        for ( UInt32 c=0; c<8; ++c )
            first.AddPoint( CPhotoboothFraming::TVector( 0 != ( c & 1 ) ? 0.25f : -0.25f, 0 != ( c & 2 ) ? 0.5f : -0.5f, 0 != ( c & 4 ) ? 1.0f : -1.0f ) );
        CPhotoboothFraming::TVector target;
        Float32 distance = 0.0f, x = 0.0f, y = 0.0f;
        ASSERT_TRUE( first.Solve( target, distance ) );
        const TVector turned = Turned( quarter, 1, 0, 0.0f, 0.25f, 0.5f, 1.0f );
        ASSERT_TRUE( first.Project( CPhotoboothFraming::TVector( turned.x, turned.y, turned.z ), target, distance, x, y ) && x > 1.0f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: the angles a rotation is given to the stage with make that rotation again, also where two of the axes coincide" )
    try
    {
        const TVector axes[ 3 ] = { TVector( 1, 0, 0 ), TVector( 0, 1, 0 ), TVector( 0, 0, 1 ) };
        const Float32 angles[ 7 ][ 3 ] = { { 0, 0, 0 }, { 30, 0, 0 }, { 0, 135, 0 }, { 20, 90, -40 }, { 10, -90, 25 }, { -100, 50, 170 }, { 25, 180, 5 } };
        for ( UInt32 i=0; i<7; ++i )
        {
            TQuaternion rotation, again;
            Float32 degrees[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 a=0; a<3; ++a )
                rotation = TQuaternion::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( axes[ a ] ), MATH::CTRadian< Float32 >( angles[ i ][ a ] * HalfPi / 90.0f ) ) * rotation;
            CPhotoboothMotionStage::ToStageAngles( rotation, degrees );
            for ( UInt32 a=0; a<3; ++a )
                again = TQuaternion::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( axes[ a ] ), MATH::CTRadian< Float32 >( degrees[ a ] * HalfPi / 90.0f ) ) * again;
            for ( UInt32 a=0; a<3; ++a )
            {
                const TVector expected = rotation.Rotate( axes[ a ] );
                ASSERT_TRUE( IsAt( again.Rotate( axes[ a ] ), expected.x, expected.y, expected.z, 1e-3 ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSheetPacker( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photo animation: trimmed frames lie on a sheet without overlap with a gutter around each, equal ones share a place, and what was cut puts every frame back pixel for pixel" )
    try
    {
        TPictureVector frames;
        MakeFrames( frames );
        CORE::CString problem;
        CSpriteSheetPacker packer( 2, false, 512 );
        ASSERT_FALSE( packer.Pack( problem ) );
        ASSERT_TRUE( AddTrimmed( packer, frames ) && 12 == packer.GetFrameCount() && packer.Pack( problem ) && 1 == packer.GetSheetCount() );
        ASSERT_TRUE( HasGutters( packer, 2 ) );

        // frame 5 has the pixels of frame 2, cut from another place
        const CSpriteSheetPacker::SPlacement& second = packer.GetPlacement( 2 );
        const CSpriteSheetPacker::SPlacement& fifth = packer.GetPlacement( 5 );
        ASSERT_TRUE( 2 == fifth.sharedWith && fifth.x == second.x && fifth.y == second.y && fifth.sheet == second.sheet );
        ASSERT_TRUE( 3 == second.trimX && 3 == second.trimY && 6 == fifth.trimX && 4 == fifth.trimY && 23 == second.width && 16 == second.height );
        // a frame without anything has one transparent pixel
        ASSERT_TRUE( 1 == packer.GetPlacement( 11 ).width && 1 == packer.GetPlacement( 11 ).height && 11 == packer.GetPlacement( 11 ).sharedWith );

        IMAGE::TPixelMapPtr plain, dilated;
        ASSERT_TRUE( packer.MakeSheet( 0, false, plain ) && packer.MakeSheet( 0, true, dilated ) && !packer.MakeSheet( 1, false, plain ) );
        for ( UInt32 i=0; i<12; ++i )
        {
            IMAGE::TPixelMapPtr restored;
            ASSERT_TRUE( Restore( plain, packer.GetPlacement( i ), restored ) && 0 == CountDifferent( frames[ i ], restored, true ) );
            ASSERT_TRUE( Restore( dilated, packer.GetPlacement( i ), restored ) && 0 == CountDifferent( frames[ i ], restored, false ) );
        }

        // the gutter is transparent and has the colour of the frame next to it
        const UInt8* corner = PixelOf( dilated, second.x, second.y + 3 );
        const UInt8* gutter = PixelOf( dilated, second.x - 1, second.y + 3 );
        ASSERT_TRUE( 0 == gutter[ 3 ] && corner[ 3 ] > 0 && 0 == memcmp( corner, gutter, 3 ) );
        ASSERT_TRUE( 0 == PixelOf( plain, second.x - 1, second.y + 3 )[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: frames that do not fit on the largest sheet go on further ones, sheets have powers of two when asked, a frame larger than a sheet is refused, and the same frames give the same sheets" )
    try
    {
        TPictureVector frames;
        MakeFrames( frames );
        CORE::CString problem;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            const bool powerOfTwo = 1 == pass;
            CSpriteSheetPacker packer( 3, powerOfTwo, 64 ), again( 3, powerOfTwo, 64 );
            for ( size_t i=0; i<frames.size(); ++i )
                ASSERT_TRUE( packer.AddFrame( frames[ i ] ) && again.AddFrame( frames[ i ] ) );
            // a frame of 40 x 30 is 46 x 36 with its gutter: a second one fits neither beside it (89) nor below it (69)
            ASSERT_TRUE( packer.Pack( problem ) && again.Pack( problem ) && 12 == packer.GetSheetCount() && HasGutters( packer, 3 ) );
            ASSERT_TRUE( packer.GetSheetCount() == again.GetSheetCount() );
            for ( UInt32 s=0; s<packer.GetSheetCount(); ++s )
            {
                UInt32 width = 0, height = 0;
                IMAGE::TPixelMapPtr a, b;
                ASSERT_TRUE( packer.GetSheetSize( s, width, height ) && width <= 64 && height <= 64 && ( !powerOfTwo || ( IsPowerOfTwo( width ) && IsPowerOfTwo( height ) ) ) );
                ASSERT_TRUE( packer.MakeSheet( s, true, a ) && again.MakeSheet( s, true, b ) && 0 == CountDifferent( a, b, true ) );
            }
            for ( UInt32 i=0; i<packer.GetFrameCount(); ++i )
            {
                const CSpriteSheetPacker::SPlacement& a = packer.GetPlacement( i );
                const CSpriteSheetPacker::SPlacement& b = again.GetPlacement( i );
                ASSERT_TRUE( a.sheet == b.sheet && a.x == b.x && a.y == b.y && a.width == b.width && a.height == b.height && a.sharedWith == b.sharedWith );
                IMAGE::TPixelMapPtr sheet, restored;
                ASSERT_TRUE( packer.MakeSheet( a.sheet, false, sheet ) && Restore( sheet, a, restored ) && 0 == CountDifferent( frames[ i ], restored, true ) );
            }
        }

        CSpriteSheetPacker trimmed( 2, true, 32 );
        ASSERT_TRUE( AddTrimmed( trimmed, frames ) && trimmed.Pack( problem ) && trimmed.GetSheetCount() > 1 && trimmed.GetSheetCount() < 12 && HasGutters( trimmed, 2 ) );

        CSpriteSheetPacker small( 2, false, 43 );
        ASSERT_TRUE( small.AddFrame( frames[ 0 ] ) && !small.Pack( problem ) && problem.HasSubstr( "40 x 30" ) >= 0 );
        CSpriteSheetPacker exact( 2, false, 44 );
        ASSERT_TRUE( exact.AddFrame( frames[ 0 ] ) && exact.Pack( problem ) && 1 == exact.GetSheetCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAnimationSizes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photo animation: every size is made from the render, in linear light and weighted by the alpha, with the pivot at its place, and the memory is that of the sizes" )
    try
    {
        const CPhotoboothSettings settings = MakeAnimatedSettings();
        CPhotoboothAnimation animation( settings.motion, settings.sheet, settings.width, settings.height );
        ASSERT_TRUE( 2 == animation.GetSizeCount() && 32 == animation.GetSize( 0 ).width && 16 == animation.GetSize( 1 ).height && !animation.IsComplete() );
        ASSERT_TRUE( AddPictures( animation ) && animation.IsComplete() );
        CORE::CString problem;
        ASSERT_FALSE( animation.AddPicture( 0, 0, *MakePicture( 16, 16 ), problem ) );

        IMAGE::TPixelMapPtr whole, source = MakePicture( 32, 32 );
        FillColour( source, 4 + 3 * 2, 6 + 2, 12, 16, 140, 200, 90, 255 );
        ASSERT_TRUE( 10 == animation.GetFrame( 0, 2, 1 ).trimX && 8 == animation.GetFrame( 0, 2, 1 ).trimY && 12 == animation.GetFrame( 0, 2, 1 ).picture->GetWidthInPixels() );
        ASSERT_TRUE( animation.MakeWholeFrame( 0, 2, 1, false, whole ) && 0 == CountDifferent( source, whole, true ) );
        ASSERT_TRUE( animation.MakeWholeFrame( 1, 2, 1, false, whole ) && 16 == whole->GetWidthInPixels() );
        ASSERT_TRUE( PixelIs( whole, 8, 8, 140, 200, 90, 2 ) && PixelOf( whole, 8, 8 )[ 3 ] >= 250 && 0 == PixelOf( whole, 0, 15 )[ 3 ] );

        Float32 x = 0.0f, y = 0.0f;
        ASSERT_FALSE( animation.HasPivot() || animation.GetPivot( 0, x, y ) );
        animation.SetPivot( 16.0f, 24.0f );
        ASSERT_TRUE( animation.GetPivot( 0, x, y ) && 16.0f == x && 24.0f == y );
        ASSERT_TRUE( animation.GetPivot( 1, x, y ) && 8.0f == x && 12.0f == y );
        UInt32 left = 0, top = 0, width = 0, height = 0;
        ASSERT_TRUE( animation.GetCoveredBox( 0, left, top, width, height ) && 4 == left && 6 == top && 21 == width && 18 == height );

        // columns of white and black, and of white and nothing, at half the size: half of the light is 188 in sRGB, and white stays white
        CPhotoboothMotion single;
        single.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        single.frames = 1;
        CPhotoboothSheetSettings half;
        ASSERT_TRUE( CPhotoboothSheetSettings::TryParseSizes( "16", half.sizes ) );
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            IMAGE::TPixelMapPtr stripes = MakePicture( 32, 32 );
            for ( UInt32 column=0; column<32; ++column )
            {
                if ( 0 == column % 2 )
                    FillColour( stripes, column, 0, 1, 32, 255, 255, 255, 255 );
                else
                if ( 0 == pass )
                    FillColour( stripes, column, 0, 1, 32, 0, 0, 0, 255 );
            }
            CPhotoboothAnimation filtered( single, half, 32, 32 );
            ASSERT_TRUE( filtered.AddPicture( 0, 0, *stripes, problem ) && filtered.MakeWholeFrame( 0, 0, 0, false, whole ) );
            const UInt8* p = PixelOf( whole, 8, 8 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Photo animation: stripes at half the size give " << (UInt32) p[ 0 ] << " with alpha " << (UInt32) p[ 3 ] );
            if ( 0 == pass )
                ASSERT_TRUE( p[ 0 ] >= 180 && p[ 0 ] <= 196 && 255 == p[ 3 ] );
            else
                ASSERT_TRUE( p[ 0 ] >= 253 && p[ 3 ] >= 120 && p[ 3 ] <= 136 );
        }

        // a hundred renders of a megapixel in small sizes: the renders are not kept
        CPhotoboothMotion hundred( single );
        hundred.frames = 100;
        ASSERT_TRUE( CPhotoboothAnimation::EstimateMemory( hundred, half, 1024, 1024, 2 ) < (UInt64) 16 * 1024 * 1024 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: the gupimg file of a direction reads back with the frames, their durations and the loop" )
    try
    {
        CPhotoboothSettings settings = MakeAnimatedSettings();
        // the ends of the frames at 12 per second are 83, 167, 250 and 333 ms
        const UInt32 durations[ 4 ] = { 83, 84, 83, 83 };
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            settings.motion.loop = 0 == pass;
            CPhotoboothAnimation animation( settings.motion, settings.sheet, settings.width, settings.height );
            CORE::CString problem;
            CORE::CDynamicBuffer data;
            ASSERT_FALSE( CPhotoAnimationWriter::EncodeClip( animation, 0, 0, true, data, problem ) );
            ASSERT_TRUE( AddPictures( animation ) && CPhotoAnimationWriter::EncodeClip( animation, 1, 1, false, data, problem ) );
            CORE::CDynamicBufferAccess access( data );
            IMAGE::CGupImgImageCodec codec;
            IMAGE::CImage image;
            ASSERT_TRUE( codec.Decode( access, image ) && 4 == image.GetFrameCount() && ( 0 == pass ? 0U : 1U ) == image.GetLoopCount() );
            for ( UInt32 f=0; f<4; ++f )
            {
                IMAGE::TPixelMapPtr whole;
                ASSERT_TRUE( durations[ f ] == image.GetFrameDurationInMs( f ) );
                ASSERT_TRUE( animation.MakeWholeFrame( 1, f, 1, false, whole ) && 0 == CountDifferent( whole, image.GetPixelMap( f, 0 ), true ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: the contact sheet has the first, the middle and the last frame of every direction, and the seam of a loop, which is black where nothing jumps" )
    try
    {
        ASSERT_TRUE( 0 == CPhotoContactSheet::GetFrameOfCell( 16, 0 ) && 8 == CPhotoContactSheet::GetFrameOfCell( 16, 1 ) && 15 == CPhotoContactSheet::GetFrameOfCell( 16, 2 ) );
        CPhotoboothSettings settings = MakeAnimatedSettings();
        CORE::CString problem;
        IMAGE::TPixelMapPtr sheet;
        {
            CPhotoboothAnimation animation( settings.motion, settings.sheet, settings.width, settings.height );
            ASSERT_FALSE( CPhotoContactSheet::Make( animation, 0, sheet, problem ) );
            ASSERT_TRUE( AddPictures( animation ) && CPhotoContactSheet::Make( animation, 0, sheet, problem ) );
            // four cells and two rows of 32 pixels with 4 between and around them
            ASSERT_TRUE( 148 == sheet->GetWidthInPixels() && 76 == sheet->GetHeightInPixels() );
            // direction 1: frame 2 in the second cell, frame 3 in the third
            ASSERT_TRUE( PixelIs( sheet, 4 + 36 + 11, 4 + 36 + 9, 140, 200, 90, 0 ) && PixelIs( sheet, 4 + 72 + 20, 4 + 36 + 9, 180, 200, 90, 0 ) );
            ASSERT_TRUE( 0 == PixelOf( sheet, 2, 2 )[ 3 ] );
            // the seam of direction 0: only the first frame covers 6,8, neither covers 0,0
            const UInt8* covered = PixelOf( sheet, 4 + 108 + 6, 4 + 8 );
            const UInt8* bare = PixelOf( sheet, 4 + 108, 4 );
            ASSERT_TRUE( 60 == covered[ 0 ] && 0 == covered[ 1 ] && 90 == covered[ 2 ] && 255 == covered[ 3 ] );
            ASSERT_TRUE( 0 == bare[ 0 ] && 0 == bare[ 1 ] && 0 == bare[ 2 ] && 255 == bare[ 3 ] );
            IMAGE::TPixelMapPtr whole, seam;
            ASSERT_TRUE( animation.MakeWholeFrame( 0, 1, 0, false, whole ) && CPhotoContactSheet::MakeDifference( *whole, *whole, seam ) );
            IMAGE::TPixelMapPtr black = MakePicture( 32, 32 );
            FillColour( black, 0, 0, 32, 32, 0, 0, 0, 255 );
            ASSERT_TRUE( 0 == CountDifferent( black, seam, true ) );
        }
        settings.motion.loop = false;
        CPhotoboothAnimation once( settings.motion, settings.sheet, settings.width, settings.height );
        ASSERT_TRUE( AddPictures( once ) && CPhotoContactSheet::Make( once, 0, sheet, problem ) && 112 == sheet->GetWidthInPixels() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAnimationFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photo animation: the files of all sizes have one number, the sidecar of a size says where every frame is, and a photo that was cancelled or lacks a frame leaves no file" )
    try
    {
        CPhotoboothSettings settings = MakeAnimatedSettings();
        settings.sheet.contactSheet = true;
        settings.sidecar = true;
        CPhotoboothAnimation animation( settings.motion, settings.sheet, settings.width, settings.height );
        animation.SetPivot( 16.0f, 24.0f );
        const CORE::CString dir = MakeCleanTestDir( "photo_animation_files" );
        CPhotoOutputWriter writer;
        CORE::CString problem;
        CPhotoboothResult result;
        ASSERT_TRUE( writer.Open( dir, problem ) );

        // frames that are missing
        MakeResult( 32, 32, result );
        ASSERT_FALSE( writer.Write( settings, "packs/Disc.glb", animation, result ) );
        ASSERT_TRUE( !result.success && !result.problem.IsNULLOrEmpty() && 0 == CountFiles( dir ) );

        // cancelled before the first file
        ASSERT_TRUE( AddPictures( animation ) );
        MakeResult( 32, 32, result );
        CPhotoboothControl control;
        ASSERT_TRUE( control.RequestCancel() );
        ASSERT_FALSE( writer.Write( settings, "packs/Disc.glb", animation, result, &control ) );
        ASSERT_TRUE( result.files.empty() && 0 == CountFiles( dir ) );

        MakeResult( 32, 32, result );
        ASSERT_TRUE( writer.Write( settings, "packs/Disc.glb", animation, result ) );
        const CORE::CString base = "Disc_Three_point_turntable_0001";
        ASSERT_TRUE( base == result.baseName && base + "_32x32_d00.gupimg" == result.mainFile && base + "_32x32.json" == result.sidecarFile );
        // two clips, a sheet and a sidecar per size, and the contact sheet of the first
        ASSERT_TRUE( 9 == result.files.size() && 9 == CPhotoAnimationWriter::GetExpectedFileCount( settings ) && 9 == CountFiles( dir ) );
        const char* const suffixes[ 9 ] = { "_32x32_d00.gupimg", "_32x32_d01.gupimg", "_32x32_sheet0.png", "_32x32_contact.png", "_16x16_d00.gupimg", "_16x16_d01.gupimg", "_16x16_sheet0.png",
                                            "_32x32.json", "_16x16.json" };
        for ( UInt32 i=0; i<9; ++i )
            ASSERT_TRUE( base + suffixes[ i ] == result.files[ i ].name && CORE::FileExists( CORE::CombinePath( dir, base + suffixes[ i ] ) ) );

        IMAGE::CImageCodecCapabilities::SImageCodecInfo png;
        const bool canReadPng = IMAGE::CImageCodecCapabilities::TryGetCodec( "png", png ) && png.canDecode;
        const UInt32 durations[ 4 ] = { 83, 84, 83, 83 };
        for ( UInt32 s=0; s<2; ++s )
        {
            const UInt32 side = 0 == s ? 32 : 16;
            const CORE::CString sizeBase = base + CPhotoFileNamer::MakeSizeSuffix( side, side );
            CORE::CDataNode sidecar;
            ASSERT_TRUE( ReadJson( CORE::CombinePath( dir, sizeBase + ".json" ), sidecar ) && 1 == ReadUInt( sidecar, "photobooth" ) );
            const CORE::CDataNode* info = sidecar.FindChild( "animation" );
            ASSERT_TRUE( GUCEF_NULL != info && "turntable" == ReadText( *info, "name" ) && 4 == ReadUInt( *info, "frames" ) && 2 == ReadUInt( *info, "directions" ) && 333 == ReadUInt( *info, "durationMs" ) );
            ASSERT_TRUE( GUCEF_NULL != sidecar.FindChild( "clips" ) && 2 == sidecar.FindChild( "clips" )->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( GUCEF_NULL != sidecar.FindChild( "sheets" ) && 1 == sidecar.FindChild( "sheets" )->GetNrOfDirectChildNodes() );
            const CORE::CDataNode* frames = sidecar.FindChild( "frames" );
            ASSERT_TRUE( GUCEF_NULL != frames && 8 == frames->GetNrOfDirectChildNodes() );
            IMAGE::TPixelMapPtr sheet;
            if ( canReadPng )
                ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMapOfPath( CORE::CombinePath( dir, sizeBase + "_sheet0.png" ), sheet, problem ) );
            UInt32 index = 0;
            for ( CORE::CDataNode::const_iterator i = frames->ConstBegin(); i != frames->ConstEnd(); ++i, ++index )
            {
                const CORE::CDataNode& entry = *(*i);
                ASSERT_TRUE( index / 4 == ReadUInt( entry, "direction" ) && index % 4 == ReadUInt( entry, "frame" ) && durations[ index % 4 ] == ReadUInt( entry, "durationMs" ) );
                ASSERT_TRUE( "turntable" == ReadText( entry, "clip" ) && entry.GetAttributeValueOrChildValueByName( "loop" ).AsBool( false, true ) && 0 == ReadUInt( entry, "sheet" ) );
                ASSERT_TRUE( sizeBase + "_sheet0.png" == ReadText( entry, "file" ) && side == ReadUInt( entry, "sourceWidth" ) && side == ReadUInt( entry, "sourceHeight" ) );
                CSpriteSheetPacker::SPlacement place;
                place.x = ReadUInt( entry, "x" );
                place.y = ReadUInt( entry, "y" );
                place.width = ReadUInt( entry, "width" );
                place.height = ReadUInt( entry, "height" );
                place.trimX = ReadUInt( entry, "trimX" );
                place.trimY = ReadUInt( entry, "trimY" );
                place.sourceWidth = side;
                place.sourceHeight = side;
                // the pivot of a frame counts from its rectangle: with what was cut it is at one place of all of them
                const CORE::CDataNode* pivot = entry.FindChild( "pivot" );
                ASSERT_TRUE( GUCEF_NULL != pivot );
                ASSERT_TRUE( Near( pivot->GetAttributeValueOrChildValueByName( "x" ).AsFloat32( -999.0f, true ) + (Float32) place.trimX, 0.5 * side, 1e-3 ) );
                ASSERT_TRUE( Near( pivot->GetAttributeValueOrChildValueByName( "y" ).AsFloat32( -999.0f, true ) + (Float32) place.trimY, 0.75 * side, 1e-3 ) );
                IMAGE::TPixelMapPtr restored, whole;
                if ( canReadPng )
                    ASSERT_TRUE( Restore( sheet, place, restored ) && animation.MakeWholeFrame( s, index % 4, index / 4, false, whole ) && 0 == CountDifferent( whole, restored, false ) );
            }
        }

        // the next photo has the next number
        MakeResult( 32, 32, result );
        ASSERT_TRUE( writer.Write( settings, "packs/Disc.glb", animation, result ) && "Disc_Three_point_turntable_0002" == result.baseName && 18 == CountFiles( dir ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: the sidecar of a still has the bytes it always had" )
    try
    {
        CPhotoboothSettings settings;
        settings.width = 8;
        settings.height = 8;
        settings.sidecar = true;
        const CORE::CString dir = MakeCleanTestDir( "photo_animation_still" );
        CPhotoOutputWriter writer;
        CORE::CString problem;
        CPhotoboothResult result;
        MakeResult( 8, 8, result );
        ASSERT_TRUE( writer.Open( dir, problem ) && writer.Write( settings, "packs/Disc.glb", result ) && 2 == result.files.size() );

        // the tree of a still, member by member
        CORE::CDataNode expected;
        expected.SetNodeType( GUCEF_DATATYPE_OBJECT );
        expected.SetAttribute( "photobooth", (UInt32) 1 );
        expected.SetAttribute( "model", CORE::CString( "packs/Disc.glb" ) );
        expected.SetAttribute( "cookTarget", CORE::CString( "ogre" ) );
        expected.SetAttribute( "renderer", CORE::CString( "None" ) );
        CORE::CDataNode* section = expected.AddChild( "settings", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( settings.SaveConfig( *section ) );
        const CORE::CDataNode* saved = section->FindChild( CPhotoboothSettings::ConfigSectionName );
        ASSERT_TRUE( GUCEF_NULL != saved && GUCEF_NULL == saved->FindChild( "motion" ) && GUCEF_NULL == saved->FindChild( "sheet" ) );
        ASSERT_TRUE( result.lightRig.SaveConfig( *expected.AddChild( "lightRig", GUCEF_DATATYPE_OBJECT )->AddChild( CStageLightRig::RigNodeName, GUCEF_DATATYPE_OBJECT ) ) );
        CORE::CDataNode* image = expected.AddChild( "image", GUCEF_DATATYPE_OBJECT );
        image->SetAttribute( "file", CORE::CString( "Disc_Three_point_0001.png" ) );
        image->SetAttribute( "width", (UInt32) 8 );
        image->SetAttribute( "height", (UInt32) 8 );
        image->SetAttribute( "colourSpace", CORE::CString( "srgb" ) );
        image->SetAttribute( "alphaMode", CORE::CString( "straight" ) );
        image->SetAttribute( "channels", CORE::CString( "rgba" ) );
        CORE::CDataNode* pivot = expected.AddChild( "pivot", GUCEF_DATATYPE_OBJECT );
        pivot->SetAttribute( "x", 4.0f );
        pivot->SetAttribute( "y", 6.0f );
        CORE::CDataNode* bounds = expected.AddChild( "bounds", GUCEF_DATATYPE_OBJECT );
        bounds->SetAttribute( "x", (UInt32) 2 );
        bounds->SetAttribute( "y", (UInt32) 2 );
        bounds->SetAttribute( "width", (UInt32) 4 );
        bounds->SetAttribute( "height", (UInt32) 4 );
        CORE::CDataNode* frame = expected.AddChild( "frames", GUCEF_DATATYPE_ARRAY )->AddChild( "frame", GUCEF_DATATYPE_OBJECT );
        frame->SetAttribute( "file", CORE::CString( "Disc_Three_point_0001.png" ) );
        frame->SetAttribute( "x", (UInt32) 0 );
        frame->SetAttribute( "y", (UInt32) 0 );
        frame->SetAttribute( "width", (UInt32) 8 );
        frame->SetAttribute( "height", (UInt32) 8 );
        pivot = frame->AddChild( "pivot", GUCEF_DATATYPE_OBJECT );
        pivot->SetAttribute( "x", 4.0f );
        pivot->SetAttribute( "y", 6.0f );
        CORE::CDataNode* statistics = expected.AddChild( "statistics", GUCEF_DATATYPE_OBJECT );
        statistics->SetAttribute( "tiles", (UInt32) 3 );
        statistics->SetAttribute( "renderMs", (UInt32) 5 );
        statistics->SetAttribute( "processMs", (UInt32) 7 );
        statistics->SetAttribute( "glowPixelsDropped", (UInt32) 11 );

        CORE::CDynamicBuffer expectedText, text;
        ASSERT_TRUE( CPhotoOutputWriter::EncodeJson( expected, expectedText ) && text.LoadContentFromFile( CORE::CombinePath( dir, result.sidecarFile ) ) );
        ASSERT_TRUE( expectedText.GetDataSize() == text.GetDataSize() && 0 == memcmp( expectedText.GetConstBufferPtr(), text.GetConstBufferPtr(), text.GetDataSize() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAnimationSettings( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photo animation: the motion and the files round trip through the settings and JSON, the settings of a still have neither, and loading a still ends a motion" )
    try
    {
        CPhotoboothSettings written = MakeAnimatedSettings();
        written.motion.name = "spin";
        written.motion.axisTilt = 12.5f;
        written.motion.axisTiltTowards = -30.0f;
        written.motion.offset[ 1 ] = 0.25f;
        written.motion.phase = 0.25f;
        written.motion.frameDurationMs = 40;
        written.motion.pivot = CPhotoboothMotion::PIVOT_ORIGIN;
        written.motion.fill = 0.75f;
        written.sheet.gupimg = false;
        written.sheet.contactSheet = true;
        written.sheet.trim = false;
        written.sheet.gutter = 3;
        written.sheet.powerOfTwo = true;
        written.sheet.maxSide = 512;
        CORE::CString reason;
        ASSERT_TRUE( written.IsValid( reason ) );
        CORE::CDataNode tree, read;
        ASSERT_TRUE( written.SaveConfig( tree ) && JsonRoundTrip( tree, read ) );
        CPhotoboothSettings loaded;
        ASSERT_TRUE( loaded.Load( read, reason ) );
        ASSERT_TRUE( CPhotoboothMotion::KIND_TURNTABLE == loaded.motion.kind && "spin" == loaded.motion.name && 360.0f == loaded.motion.degrees && 12.5f == loaded.motion.axisTilt && -30.0f == loaded.motion.axisTiltTowards );
        ASSERT_TRUE( 0.0f == loaded.motion.offset[ 0 ] && 0.25f == loaded.motion.offset[ 1 ] && 4 == loaded.motion.frames && 2 == loaded.motion.directions && 12.0f == loaded.motion.framesPerSecond );
        ASSERT_TRUE( 40 == loaded.motion.frameDurationMs && 0.25f == loaded.motion.phase && loaded.motion.loop && CPhotoboothMotion::PIVOT_ORIGIN == loaded.motion.pivot && 0.75f == loaded.motion.fill );
        ASSERT_TRUE( "32x32,16x16" == loaded.sheet.GetSizesText() && !loaded.sheet.gupimg && loaded.sheet.atlas && loaded.sheet.contactSheet && !loaded.sheet.trim );
        ASSERT_TRUE( 3 == loaded.sheet.gutter && loaded.sheet.powerOfTwo && 512 == loaded.sheet.maxSide );

        written.motion.SetKind( CPhotoboothMotion::KIND_CLIP );
        written.motion.clip = "Step";
        written.motion.startMs = 10;
        written.motion.endMs = 20;
        written.motion.loop = false;
        written.motion.phase = 0.0f;
        CORE::CDataNode clipTree, clipRead;
        ASSERT_TRUE( written.SaveConfig( clipTree ) && JsonRoundTrip( clipTree, clipRead ) && loaded.Load( clipRead, reason ) );
        ASSERT_TRUE( CPhotoboothMotion::KIND_CLIP == loaded.motion.kind && "Step" == loaded.motion.clip && 10 == loaded.motion.startMs && 20 == loaded.motion.endMs && 0 == loaded.motion.frames && !loaded.motion.loop );

        CORE::CDataNode stillTree;
        ASSERT_TRUE( CPhotoboothSettings().SaveConfig( stillTree ) );
        const CORE::CDataNode* section = stillTree.FindChild( CPhotoboothSettings::ConfigSectionName );
        ASSERT_TRUE( GUCEF_NULL != section && GUCEF_NULL == section->FindChild( "motion" ) && GUCEF_NULL == section->FindChild( "sheet" ) );
        ASSERT_TRUE( loaded.Load( stillTree, reason ) && !loaded.motion.IsAnimated() );

        // a kind that does not exist
        CORE::CDataNode* motion = GUCEF_NULL != tree.FindChild( CPhotoboothSettings::ConfigSectionName ) ? tree.FindChild( CPhotoboothSettings::ConfigSectionName )->FindChild( "motion" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != motion );
        motion->SetAttribute( "kind", CORE::CString( "wobble" ) );
        ASSERT_FALSE( loaded.Load( tree, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "wobble" ) >= 0 && !loaded.motion.IsAnimated() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photo animation: sizes are read from a list, and settings that no animated photo can be made of are refused with the reason" )
    try
    {
        CPhotoboothSheetSettings::TSizeVector sizes;
        ASSERT_TRUE( CPhotoboothSheetSettings::TryParseSizes( "32x16, 8", sizes ) && 2 == sizes.size() && 16 == sizes[ 0 ].height && 8 == sizes[ 1 ].width && 8 == sizes[ 1 ].height );
        ASSERT_FALSE( CPhotoboothSheetSettings::TryParseSizes( "12x", sizes ) || CPhotoboothSheetSettings::TryParseSizes( "0", sizes ) || CPhotoboothSheetSettings::TryParseSizes( "a", sizes ) );
        ASSERT_TRUE( 2 == sizes.size() && CPhotoboothSheetSettings::TryParseSizes( "", sizes ) && sizes.empty() );

        CORE::CString reason;
        const CPhotoboothSettings settings = MakeAnimatedSettings();
        ASSERT_TRUE( settings.IsValid( reason ) );
        CPhotoboothSettings refused( settings );
        refused.mipsEnabled = true;
        ASSERT_TRUE( !refused.IsValid( reason ) && !reason.IsNULLOrEmpty() );
        refused = settings;
        refused.separateMask = true;
        ASSERT_FALSE( refused.IsValid( reason ) );
        refused = settings;
        refused.sheet.gupimg = false;
        refused.sheet.atlas = false;
        ASSERT_FALSE( refused.IsValid( reason ) );
        refused = settings;
        ASSERT_TRUE( CPhotoboothSheetSettings::TryParseSizes( "64", refused.sheet.sizes ) );
        ASSERT_TRUE( !refused.IsValid( reason ) && reason.HasSubstr( "64x64" ) >= 0 );
        ASSERT_TRUE( CPhotoboothSheetSettings::TryParseSizes( "16,16x16", refused.sheet.sizes ) );
        ASSERT_FALSE( refused.IsValid( reason ) );

        // the budget is that of all frames in all sizes
        ASSERT_TRUE( CPhotoboothJob::CheckRequest( settings, 1, reason ) );
        refused = settings;
        refused.motion.frames = 64;
        refused.motion.directions = 16;
        ASSERT_FALSE( CPhotoboothJob::CheckRequest( refused, 1, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "stitchBudgetMiB" ) >= 0 && CPhotoboothJob::CheckRequest( refused, 0, reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDataFilesBeforePhoto( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Capture pass: a backend whose data files are missing gives no capture, with the reason, before anything is loaded or drawn" )
    try
    {
        CTestStageBackend ogre( "ogre", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) );
        CAssetCapture own( GUI::TWindowContextPtr(), ogre );
        CWorkbenchCapturePass pass( registry, &own, 256 );
        CORE::CString problem;
        const UInt32 stages = ogre.GetStagesRequested();       // the capture has a stage of its own from the start
        ogre.SetDataFilesThere( false );
        ASSERT_FALSE( pass.Open( CORE::CString::Empty, problem ) );
        ASSERT_TRUE( "the data files of the test backend are missing" == problem && GUCEF_NULL == pass.GetCapture() && stages == ogre.GetStagesRequested() && 0 == ogre.GetFramesRequested() );
        ogre.SetDataFilesThere( true );
        ASSERT_TRUE( pass.Open( CORE::CString::Empty, problem ) && &own == pass.GetCapture() );
        pass.Close();
        ASSERT_TRUE( registry.Unregister( ogre ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchPhotoAnimationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.PhotoAnimation" );

    TestMotionPoses();
    TestMotionLoop();
    TestMotionFraming();
    TestSheetPacker();
    TestAnimationSizes();
    TestAnimationFiles();
    TestAnimationSettings();
    TestDataFilesBeforePhoto();
}

/*-------------------------------------------------------------------------*/
