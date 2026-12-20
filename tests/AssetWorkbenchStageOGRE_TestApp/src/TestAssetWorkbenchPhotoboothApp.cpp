/*
 *  AssetWorkbenchStageOGRE_TestApp: tests of the asset workbench and its stage on the Ogre engine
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

#include <Ogre.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_FILEMANAGERLAUNCHER_H
#include "gucefCORE_FileManagerLauncher.h"
#define GUCEF_CORE_FILEMANAGERLAUNCHER_H
#endif /* GUCEF_CORE_FILEMANAGERLAUNCHER_H ? */

#ifndef GUCEF_CORE_CIFILEMANAGERHANDLER_H
#include "gucefCORE_CIFileManagerHandler.h"
#define GUCEF_CORE_CIFILEMANAGERHANDLER_H
#endif /* GUCEF_CORE_CIFILEMANAGERHANDLER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#include "gucefGUI_CDeveloperConsoleForm.h"
#define GUCEF_GUI_CDEVELOPERCONSOLEFORM_H
#endif /* GUCEF_GUI_CDEVELOPERCONSOLEFORM_H ? */

#ifndef GUCEF_GUI_CTEXTBOX_H
#include "gucefGUI_CTextbox.h"
#define GUCEF_GUI_CTEXTBOX_H
#endif /* GUCEF_GUI_CTEXTBOX_H ? */

#ifndef GUCEF_GUI_CLAYOUTLINT_H
#include "gucefGUI_CLayoutLint.h"
#define GUCEF_GUI_CLAYOUTLINT_H
#endif /* GUCEF_GUI_CLAYOUTLINT_H ? */

#ifndef GUCEF_GUI_CLAYOUTLINTMATRIX_H
#include "gucefGUI_CLayoutLintMatrix.h"
#define GUCEF_GUI_CLAYOUTLINTMATRIX_H
#endif /* GUCEF_GUI_CLAYOUTLINTMATRIX_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#include "gucefIMAGE_CGupImgImageCodec.h"
#define GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CGUPIMGIMAGECODEC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "AssetWorkbenchLib.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchPhotoboothApp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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

CORE::CString
BoothMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/avbooth";
}

CORE::CString
BoothModel( void )
{
    return "/" + BoothMount() + "/model.gltf";
}

/** The names of the files of a folder of the disk, sorted, joined with a space */
CORE::CString
FilesOf( const CORE::CString& folder )
{
    CORE::CString::StringSet names;
    CPhotoOutputWriter writer;
    CORE::CString problem;
    if ( !writer.Open( folder, problem ) )
        return problem;
    VFS::CVFS::TStringVector files;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, writer.GetVfsFolder(), false, false, CORE::CString::Empty );
    for ( size_t i=0; i<files.size(); ++i )
        names.insert( files[ i ] );
    CORE::CString joined;
    for ( CORE::CString::StringSet::const_iterator i = names.begin(); i != names.end(); ++i )
        joined += ( *i ) + " ";
    return joined;
}

/** A file manager that only remembers what it was asked to show: no window opens */
class CFakeFileManager : public CORE::CIFileManagerHandler
{
    public:

    CORE::CString lastPath;
    UInt32 count;
    bool accept;

    CFakeFileManager( void ) : CORE::CIFileManagerHandler(), lastPath(), count( 0 ), accept( true ), m_before( CORE::SetFileManagerHandler( this ) ) {}
    virtual ~CFakeFileManager() { CORE::SetFileManagerHandler( m_before ); }

    virtual bool ShowPath( const CORE::CString& nativePath, bool isFile ) GUCEF_VIRTUAL_OVERRIDE
    {
        lastPath = nativePath;
        ++count;
        return accept;
    }

    private:

    CORE::CIFileManagerHandler* m_before;
};

/** A knob with three ridges and a nose towards +x, of a dark metal that is not polished: it looks different from every side */
CORE::CString BuildMetalKnobGltf( void );

/** The workbench in a window of the tests with the test model mounted and shown; photos go into 'outputDir'. The knob is there too, as knob.gltf */
class CBoothFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    CORE::CString outputDir;
    bool ready;

    explicit CBoothFixture( const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , window( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , outputDir()
        , ready( false )
    {
        window = AsOgreWindow( GetMainTestWindow() );
        dir = MakeCleanTestDir( name );
        outputDir = CAssetMounter::NormalizeDiskPath( MakeCleanTestDir( name + "_photos" ) );
        if ( !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !WriteTestPng( dir + "/checker.png", 8, 8 ) || !WriteTestPng( dir + "/back.png", 16, 16 ) ||
             !WriteTestFile( dir + "/knob.gltf", BuildMetalKnobGltf() ) ||
             !mounter.Mount( BoothMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        if ( !shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) ) || GUCEF_NULL == shell->GetPhotobooth() )
            return;
        CPhotoboothSettings& settings = shell->GetPreferences().photobooth;
        settings.outputFolder = outputDir;
        settings.width = 96;
        settings.height = 64;
        settings.supersample = 1;
        ready = shell->OpenAsset( BoothModel() );
        Frames( 4 );
    }

    ~CBoothFixture()
    {
        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
    }

    IMAGE::TPixelMapPtr Frames( UInt32 count )
    {
        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 i=0; i<count; ++i )
        {
            shell->Update( 5 );
            window->RenderFrame( &pixels );
        }
        return pixels;
    }

    CPhotoboothMode& Booth( void ) { return *shell->GetPhotobooth(); }

    /** Clicks the middle of a widget as the user does */
    bool Click( GUI::CWidget* widget )
    {
        if ( GUCEF_NULL == widget || !widget->IsEffectivelyVisible() || widget->GetRect().IsEmpty() )
            return false;
        const GUI::CRect rect = widget->GetRect();
        context->InjectMouseMove( rect.left + rect.width / 2, rect.top + rect.height / 2 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        Frames( 1 );
        return true;
    }

    /** Frames until no photo is taken any more; false after about twenty seconds */
    bool WaitForPhoto( CPhotoboothJob& job )
    {
        for ( UInt32 i=0; i<2000 && job.IsBusy(); ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            Frames( 1 );
            MT::PrecisionDelay( 5 );
        }
        return !job.IsBusy();
    }
};

/** Runs a job without a window of the workbench until it is done, noting whether its progress only goes up */
bool
RunJob( CPhotoboothJob& job, GUI::CActivityService* activity, Float32& highest, bool& monotone )
{
    highest = 0.0f;
    monotone = true;
    for ( UInt32 i=0; i<4000 && job.IsBusy(); ++i )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        job.Update();
        if ( GUCEF_NULL != activity )
            activity->Update();
        const Float32 progress = job.GetProgress();
        monotone = monotone && ( progress >= highest || !job.IsBusy() );
        highest = progress > highest ? progress : highest;
        MT::PrecisionDelay( 2 );
    }
    return !job.IsBusy();
}

/** Reads a gupimg file of a folder of the disk; false when it does not have this many frames */
bool
ReadClip( const CORE::CString& folder, const CORE::CString& name, UInt32 frames, IMAGE::CImage& image )
{
    CORE::CDynamicBuffer data;
    if ( !data.LoadContentFromFile( CORE::CombinePath( folder, name ) ) )
        return false;
    CORE::CDynamicBufferAccess access( data );
    IMAGE::CGupImgImageCodec codec;
    return codec.Decode( access, image ) && frames == image.GetFrameCount();
}

/** The bytes of a pixel, with an alpha of 255 when the picture has none */
void
ReadPixel( const IMAGE::TPixelMapPtr& picture, UInt32 x, UInt32 y, Int32 rgba[ 4 ] )
{
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* p = static_cast< const UInt8* >( picture->GetDataPtr() ) + ( (size_t) y * picture->GetWidthInPixels() + x ) * channels;
    for ( UInt32 c=0; c<4; ++c )
        rgba[ c ] = c < channels ? (Int32) p[ c ] : 255;
}

/** Whether a difference is larger than a limit, either way */
bool
IsApart( Int32 a, Int32 b, Int32 limit )
{
    return a > b + limit || b > a + limit;
}

/** Whether something is drawn in a picture and nothing of it is nearer to a side than 'border' pixels */
bool
IsInsideBorder( const IMAGE::TPixelMapPtr& picture, UInt32 border )
{
    const UInt32 width = picture->GetWidthInPixels();
    const UInt32 height = picture->GetHeightInPixels();
    UInt32 covered = 0;
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x )
        {
            Int32 rgba[ 4 ];
            ReadPixel( picture, x, y, rgba );
            if ( rgba[ 3 ] < 8 )
                continue;
            ++covered;
            if ( x < border || y < border || x + border >= width || y + border >= height )
                return false;
        }
    }
    return covered > width * height / 50;
}

/** The part of the pixels that differ by more than a little in colour over black or in alpha */
Float32
GetDifferentPart( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b )
{
    if ( a->GetWidthInPixels() != b->GetWidthInPixels() || a->GetHeightInPixels() != b->GetHeightInPixels() )
        return 1.0f;
    UInt32 count = 0;
    for ( UInt32 y=0; y<a->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=0; x<a->GetWidthInPixels(); ++x )
        {
            Int32 pa[ 4 ];
            Int32 pb[ 4 ];
            ReadPixel( a, x, y, pa );
            ReadPixel( b, x, y, pb );
            bool differs = IsApart( pa[ 3 ], pb[ 3 ], 24 );
            for ( UInt32 c=0; c<3; ++c )
                differs = differs || IsApart( pa[ c ] * pa[ 3 ], pb[ c ] * pb[ 3 ], 24 * 255 );
            if ( differs )
                ++count;
        }
    }
    return (Float32) count / (Float32) ( a->GetWidthInPixels() * a->GetHeightInPixels() );
}

CORE::CString
BuildMetalKnobGltf( void )
{
    const UInt32 rows = 32;
    const UInt32 columns = 64;
    const Float32 pi = 3.14159265358979323846f;
    GUCEF::vector< MATH::CTVector3D< Float32 > > places;
    for ( UInt32 r=0; r<=rows; ++r )
    {
        for ( UInt32 c=0; c<=columns; ++c )
        {
            const Float32 down = pi * (Float32) r / (Float32) rows;
            const Float32 around = 2.0f * pi * (Float32) c / (Float32) columns;
            const Float32 fromNose = c <= columns / 2 ? around : 2.0f * pi - around;
            const Float32 radius = 0.7f + 0.08f * cosf( 3.0f * around ) * sinf( down ) * sinf( down ) +
                                   0.4f * expf( -8.0f * ( fromNose * fromNose + ( down - 0.5f * pi ) * ( down - 0.5f * pi ) ) );
            places.push_back( MATH::CTVector3D< Float32 >( radius * sinf( down ) * cosf( around ), radius * cosf( down ), radius * sinf( down ) * sinf( around ) ) );
        }
    }
    GUCEF::vector< Float32 > values;
    for ( size_t i=0; i<places.size(); ++i )
    {
        values.push_back( places[ i ].x );
        values.push_back( places[ i ].y );
        values.push_back( places[ i ].z );
    }
    const UInt32 stride = columns + 1;
    for ( UInt32 r=0; r<=rows; ++r )
    {
        for ( UInt32 c=0; c<=columns; ++c )
        {
            MATH::CTVector3D< Float32 > normal( 0.0f, 0 == r ? 1.0f : -1.0f, 0.0f );
            if ( r > 0 && r < rows )
            {
                const MATH::CTVector3D< Float32 > along = places[ r * stride + ( c + 1 ) % columns ] - places[ r * stride + ( c + columns - 1 ) % columns ];
                const MATH::CTVector3D< Float32 > downwards = places[ ( r + 1 ) * stride + c ] - places[ ( r - 1 ) * stride + c ];
                normal = along.Cross( downwards ).Normalized();
            }
            values.push_back( normal.x );
            values.push_back( normal.y );
            values.push_back( normal.z );
        }
    }
    GUCEF::vector< UInt16 > indices;
    for ( UInt32 r=0; r<rows; ++r )
    {
        for ( UInt32 c=0; c<columns; ++c )
        {
            const UInt32 first = r * stride + c;
            const UInt32 corners[ 6 ] = { first, first + 1, first + stride, first + 1, first + stride + 1, first + stride };
            for ( UInt32 i=0; i<6; ++i )
                indices.push_back( (UInt16) corners[ i ] );
        }
    }
    CORE::CDynamicBuffer data;
    data.Append( &values[ 0 ], (UInt32) ( values.size() * sizeof( Float32 ) ) );
    data.Append( &indices[ 0 ], (UInt32) ( indices.size() * sizeof( UInt16 ) ) );
    const CORE::CString vertices = CORE::UInt32ToString( (UInt32) places.size() );
    const CORE::CString vectorBytes = CORE::UInt32ToString( (UInt32) ( places.size() * 12 ) );
    const CORE::CString indexCount = CORE::UInt32ToString( (UInt32) indices.size() );
    return "{\"asset\":{\"version\":\"2.0\"},\"scene\":0,\"scenes\":[{\"nodes\":[0]}],\"nodes\":[{\"name\":\"Knob\",\"mesh\":0}],"
           "\"meshes\":[{\"name\":\"KnobMesh\",\"primitives\":[{\"attributes\":{\"POSITION\":0,\"NORMAL\":1},\"indices\":2,\"material\":0}]}],"
           "\"materials\":[{\"name\":\"KnobMetal\",\"pbrMetallicRoughness\":{\"baseColorFactor\":[0.15,0.15,0.15,1.0],\"metallicFactor\":1.0,\"roughnessFactor\":0.4}}],"
           "\"accessors\":[{\"bufferView\":0,\"componentType\":5126,\"count\":" + vertices + ",\"type\":\"VEC3\",\"min\":[-1.2,-1.2,-1.2],\"max\":[1.2,1.2,1.2]},"
           "{\"bufferView\":1,\"componentType\":5126,\"count\":" + vertices + ",\"type\":\"VEC3\"},"
           "{\"bufferView\":2,\"componentType\":5123,\"count\":" + indexCount + ",\"type\":\"SCALAR\"}],"
           "\"bufferViews\":[{\"buffer\":0,\"byteOffset\":0,\"byteLength\":" + vectorBytes + ",\"target\":34962},"
           "{\"buffer\":0,\"byteOffset\":" + vectorBytes + ",\"byteLength\":" + vectorBytes + ",\"target\":34962},"
           "{\"buffer\":0,\"byteOffset\":" + CORE::UInt32ToString( (UInt32) ( places.size() * 24 ) ) + ",\"byteLength\":" + CORE::UInt32ToString( (UInt32) ( indices.size() * 2 ) ) + ",\"target\":34963}],"
           "\"buffers\":[{\"byteLength\":" + CORE::UInt32ToString( data.GetDataSize() ) + ",\"uri\":\"data:application/octet-stream;base64," +
           CORE::Base64Encode( data.GetConstBufferPtr(), data.GetDataSize() ) + "\"}]}";
}

/** The mean and the largest brightness (0 to 255) of the pixels a picture covers */
Float32
GetBrightness( const IMAGE::TPixelMapPtr& picture, Float32& highest )
{
    Float64 sum = 0.0;
    UInt32 count = 0;
    highest = 0.0f;
    for ( UInt32 y=0; y<picture->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=0; x<picture->GetWidthInPixels(); ++x )
        {
            Int32 rgba[ 4 ];
            ReadPixel( picture, x, y, rgba );
            if ( rgba[ 3 ] < 250 )
                continue;
            const Float32 brightness = 0.2126f * (Float32) rgba[ 0 ] + 0.7152f * (Float32) rgba[ 1 ] + 0.0722f * (Float32) rgba[ 2 ];
            highest = brightness > highest ? brightness : highest;
            sum += brightness;
            ++count;
        }
    }
    return count > 0 ? (Float32) ( sum / count ) : 0.0f;
}

UInt64
FakeClock( void* userData )
{
    return *static_cast< UInt64* >( userData );
}

class CEventCount : public CORE::CObserver
{
    public:

    UInt32 count;

    CEventCount( CORE::CNotifier* notifier, const CORE::CEvent& id ) : CORE::CObserver(), count( 0 ), m_id( id ) { SubscribeTo( notifier, id ); }
    virtual ~CEventCount() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id == m_id )
            ++count;
    }

    private:

    CORE::CEvent m_id;
};

}

#define NEEDS_WINDOW    if ( GetMainTestWindow().IsNULL() ) GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() )

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestPhotoboothControl( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a cancel is taken until the first file is written, and not after it" )
    try
    {
        CPhotoboothControl cancelled;
        ASSERT_TRUE( cancelled.RequestCancel() && cancelled.IsCancelled() );
        ASSERT_FALSE( cancelled.TryBeginWriting() );
        CPhotoboothControl writing;
        ASSERT_TRUE( writing.TryBeginWriting() && writing.TryBeginWriting() && writing.IsWriting() );
        ASSERT_FALSE( writing.RequestCancel() );
        ASSERT_FALSE( writing.IsCancelled() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothJob( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a photo taken over frames and tasks has monotone progress up to 100 % and writes its files; cancel while it renders writes nothing and gives the scene back; one photo at a time" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_job" );
        ASSERT_TRUE( fixture.ready );
        COgreWorkbenchStage& stage = OgreStageOf( *fixture.shell );
        CPhotoboothJob job( stage, GetMainTestWindow(), GetOgreTestBackend(), GUCEF_NULL );
        CEventCount taken( &job, CPhotoboothJob::PhotoTakenEvent );

        CPhotoboothSettings settings;
        settings.outputFolder = fixture.outputDir;
        settings.width = 300;
        settings.height = 200;
        settings.supersample = 2;
        settings.maxRenderTile = 256;
        settings.separateMask = true;
        const Float32 timeFactor = Ogre::ControllerManager::getSingleton().getTimeFactor();
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        ASSERT_TRUE( job.IsBusy() && job.IsRendering() && stage.IsCaptureFrozen() );
        ASSERT_TRUE( 0.0f == Ogre::ControllerManager::getSingleton().getTimeFactor() );
        // one photo at a time
        ASSERT_FALSE( job.Begin( settings, BoothModel() ) );
        Float32 highest = 0.0f;
        bool monotone = false;
        ASSERT_TRUE( RunJob( job, GUCEF_NULL, highest, monotone ) );
        const CPhotoboothResult& result = job.GetLastResult();
        ASSERT_TRUE( result.success && result.tiles > 1 && monotone && 1.0f == job.GetProgress() && 1 == taken.count );
        ASSERT_TRUE( 3 == result.files.size() && !result.mainFile.IsNULLOrEmpty() );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( fixture.outputDir, result.mainFile ) ) );
        ASSERT_TRUE( !stage.IsCaptureFrozen() && timeFactor == Ogre::ControllerManager::getSingleton().getTimeFactor() );
        const CORE::CString written = FilesOf( fixture.outputDir );

        // cancel while it renders
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        job.Update();
        ASSERT_TRUE( job.IsRendering() && stage.IsCaptureFrozen() );
        ASSERT_TRUE( job.Cancel() );
        ASSERT_TRUE( !job.IsBusy() && job.WasLastCancelled() && !job.GetLastResult().success && 2 == taken.count );
        ASSERT_TRUE( !stage.IsCaptureFrozen() && timeFactor == Ogre::ControllerManager::getSingleton().getTimeFactor() );
        ASSERT_TRUE( RunJob( job, GUCEF_NULL, highest, monotone ) );
        for ( UInt32 i=0; i<40; ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            job.Update();
            MT::PrecisionDelay( 5 );
        }
        ASSERT_TRUE( written == FilesOf( fixture.outputDir ) );

        // a request that cannot be made is refused before anything is rendered
        CPhotoboothSettings refused( settings );
        refused.png = false;
        refused.separateMask = false;
        ASSERT_FALSE( job.Begin( refused, BoothModel() ) );
        ASSERT_TRUE( job.GetLastResult().problem.HasSubstr( "no picture file" ) >= 0 );
        refused = settings;
        refused.outputFolder = "relative/folder";
        ASSERT_FALSE( job.Begin( refused, BoothModel() ) );
        job.SetStitchBudgetMiB( 1 );
        refused = settings;
        refused.width = 2000;
        ASSERT_FALSE( job.Begin( refused, BoothModel() ) );
        ASSERT_TRUE( job.GetLastResult().problem.HasSubstr( "stitchBudgetMiB" ) >= 0 && !job.IsBusy() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photobooth: a quick photo shows no activity, a slow one shows it within 300 ms and a large one at once; the cancel of the activity stops the photo; the job is listed" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_activity" );
        ASSERT_TRUE( fixture.ready );
        UInt64 now = 1000;
        GUI::CActivityService activity;
        activity.SetClock( &FakeClock, &now );
        CWorkbenchJobRegistry registry;
        registry.SetClock( &FakeClock, &now );
        registry.SetActivityService( &activity );
        CPhotoboothJob job( fixture.shell->GetStage(), GetMainTestWindow(), GetOgreTestBackend(), &activity );
        job.SetJobRegistry( &registry );

        CPhotoboothSettings settings;
        settings.outputFolder = fixture.outputDir;
        settings.width = 48;
        settings.height = 48;
        settings.supersample = 1;
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        UInt32 shown = 0;
        for ( UInt32 i=0; i<2000 && job.IsBusy(); ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            job.Update();
            activity.Update();
            shown += activity.GetShownCount();
            MT::PrecisionDelay( 2 );
        }
        ASSERT_TRUE( !job.IsBusy() && job.GetLastResult().success && 0 == shown && 0 == activity.GetActiveCount() );

        // slow: the same photo while the clock moves on
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        now += 301;
        activity.Update();
        ASSERT_TRUE( 1 == activity.GetShownCount() );
        ASSERT_TRUE( job.Cancel() );
        activity.Update();
        ASSERT_TRUE( 0 == activity.GetActiveCount() );

        // large: announced to take long, shown at once, and cancelled through the activity service
        settings.width = 2048;
        settings.height = 2048;
        settings.supersample = 2;
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) );
        activity.Update();
        ASSERT_TRUE( 1 == activity.GetShownCount() );
        ASSETSTORE::TAssetJobEntryVector jobs;
        registry.GetJobs( jobs );
        ASSERT_TRUE( !jobs.empty() );
        ASSERT_TRUE( activity.RequestCancel( job.GetCurrentActivity() ) );
        activity.Update();
        ASSERT_TRUE( !job.IsBusy() && job.WasLastCancelled() && 0 == activity.GetActiveCount() );

        // a job that goes while a photo runs lets it go
        {
            CPhotoboothJob other( fixture.shell->GetStage(), GetMainTestWindow(), GetOgreTestBackend(), &activity );
            ASSERT_TRUE( other.Begin( settings, BoothModel() ) );
            other.Update();
        }
        activity.Update();
        ASSERT_TRUE( 0 == activity.GetActiveCount() && !fixture.shell->GetStage().IsCaptureFrozen() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAnimatedPhoto( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: an animated photo of 4 frames in 2 directions is one job that writes clips, sheets and sidecars in two sizes with one camera for all frames; cancel leaves no files; the scene is given back" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_animated" );
        ASSERT_TRUE( fixture.ready );
        COgreWorkbenchStage& stage = OgreStageOf( *fixture.shell );
        CPhotoboothJob job( stage, GetMainTestWindow(), GetOgreTestBackend(), GUCEF_NULL );
        job.SetModelView( &fixture.shell->GetModelView() );
        CEventCount taken( &job, CPhotoboothJob::PhotoTakenEvent );

        CPhotoboothSettings settings;
        settings.outputFolder = fixture.outputDir;
        settings.width = 96;
        settings.height = 96;
        settings.supersample = 2;
        settings.maxRenderTile = 128;
        settings.sidecar = true;
        settings.motion.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        settings.motion.frames = 4;
        settings.motion.directions = 2;
        settings.motion.axisTilt = 10.0f;
        settings.motion.framesPerSecond = 12.0f;
        settings.sheet.contactSheet = true;
        ASSERT_TRUE( CPhotoboothSheetSettings::TryParseSizes( "96,48", settings.sheet.sizes ) );

        const CStageLightRig rig = stage.GetLightRig();
        const Ogre::Quaternion turned = stage.GetContentNode()->_getDerivedOrientation();
        const Ogre::Vector3 placed = stage.GetContentNode()->_getDerivedPosition();

        // cancelled in the middle of the frames: nothing is written
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) && job.IsRendering() && stage.IsCaptureFrozen() );
        for ( UInt32 i=0; i<3; ++i )
            job.Update();
        ASSERT_TRUE( job.Cancel() );
        ASSERT_TRUE( !job.IsBusy() && job.WasLastCancelled() && !stage.IsCaptureFrozen() && 1 == taken.count );
        for ( UInt32 i=0; i<40; ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            job.Update();
            MT::PrecisionDelay( 5 );
        }
        ASSERT_TRUE( FilesOf( fixture.outputDir ).IsNULLOrEmpty() );
        // asking the stage brings the kept transforms of the nodes below the moved node up to date
        MATH::CTTransform3D< Float32 > contentToWorld;
        stage.GetContentToWorld( contentToWorld );
        ASSERT_TRUE( placed.positionEquals( stage.GetContentNode()->_getDerivedPosition(), 1e-3f ) && turned.equals( stage.GetContentNode()->_getDerivedOrientation(), Ogre::Radian( 1e-2f ) ) );

        Float32 highest = 0.0f;
        bool monotone = false;
        ASSERT_TRUE( job.Begin( settings, BoothModel() ) && RunJob( job, GUCEF_NULL, highest, monotone ) );
        const CPhotoboothResult result = job.GetLastResult();
        ASSERT_TRUE( result.success && monotone && 1.0f == job.GetProgress() && 2 == taken.count && !stage.IsCaptureFrozen() );
        // two clips, a sheet and a sidecar per size and the contact sheet
        ASSERT_TRUE( 9 == result.files.size() && CORE::FileExists( CORE::CombinePath( fixture.outputDir, result.sidecarFile ) ) );
        stage.GetContentToWorld( contentToWorld );
        ASSERT_TRUE( placed.positionEquals( stage.GetContentNode()->_getDerivedPosition(), 1e-3f ) && turned.equals( stage.GetContentNode()->_getDerivedOrientation(), Ogre::Radian( 1e-2f ) ) );

        const UInt32 sides[ 2 ] = { 96, 48 };
        const UInt32 durations[ 4 ] = { 83, 84, 83, 83 };
        for ( UInt32 s=0; s<2; ++s )
        {
            const CORE::CString base = result.baseName + CPhotoFileNamer::MakeSizeSuffix( sides[ s ], sides[ s ] );
            IMAGE::CImage clips[ 2 ];
            bool complete = true;
            for ( UInt32 d=0; d<2; ++d )
            {
                const bool read = ReadClip( fixture.outputDir, base + CPhotoFileNamer::MakeDirectionSuffix( d ), 4, clips[ d ] );
                ASSERT_TRUE( read && 0 == clips[ d ].GetLoopCount() );
                complete = complete && read;
                for ( UInt32 f=0; read && f<4; ++f )
                {
                    const IMAGE::TPixelMapPtr picture = clips[ d ].GetPixelMap( f, 0 );
                    DumpPicture( picture, "photobooth_animated_" + CORE::UInt32ToString( sides[ s ] ) + "_d" + CORE::UInt32ToString( d ) + "_f" + CORE::UInt32ToString( f ) );
                    ASSERT_TRUE( sides[ s ] == picture->GetWidthInPixels() && sides[ s ] == picture->GetHeightInPixels() && durations[ f ] == clips[ d ].GetFrameDurationInMs( f ) );
                    // the framing leaves a twentieth of the picture free on every side, in every frame
                    ASSERT_TRUE( IsInsideBorder( picture, sides[ s ] / 20 - 1 ) );
                }
            }
            if ( !complete )
                continue;
            // a quarter turn shows another side; the second direction starts half a turn further, where the first one is after two frames
            ASSERT_TRUE( GetDifferentPart( clips[ 0 ].GetPixelMap( 0, 0 ), clips[ 0 ].GetPixelMap( 1, 0 ) ) > 0.02f );
            ASSERT_TRUE( GetDifferentPart( clips[ 1 ].GetPixelMap( 0, 0 ), clips[ 0 ].GetPixelMap( 2, 0 ) ) < 0.01f );
        }

        // the lights go round and are where they were after it
        settings.motion.SetKind( CPhotoboothMotion::KIND_LIGHT_SWEEP );
        settings.motion.directions = 1;
        settings.sheet.atlas = false;
        settings.sheet.contactSheet = false;
        CPhotoboothResult swept;
        ASSERT_TRUE( job.Run( settings, BoothModel(), swept ) && 4 == swept.files.size() && stage.GetLightRig() == rig );
        IMAGE::CImage lit;
        ASSERT_TRUE( ReadClip( fixture.outputDir, swept.mainFile, 4, lit ) && GetDifferentPart( lit.GetPixelMap( 1, 0 ), lit.GetPixelMap( 3, 0 ) ) > 0.0f );

        // the clip of the model, and one that it does not have
        settings.motion.SetKind( CPhotoboothMotion::KIND_CLIP );
        settings.motion.clip = "Wave";
        settings.motion.frames = 4;
        settings.motion.loop = false;
        CPhotoboothResult waved;
        ASSERT_TRUE( job.Run( settings, BoothModel(), waved ) && waved.baseName.HasSubstr( "Wave" ) >= 0 );
        IMAGE::CImage wave;
        const bool waving = ReadClip( fixture.outputDir, waved.mainFile, 4, wave );
        ASSERT_TRUE( waving && 1 == wave.GetLoopCount() );
        for ( UInt32 f=0; waving && f<4; ++f )
        {
            DumpPicture( wave.GetPixelMap( f, 0 ), "photobooth_wave_f" + CORE::UInt32ToString( f ) );
            ASSERT_TRUE( IsInsideBorder( wave.GetPixelMap( f, 0 ), 3 ) );
            // the clip goes one way: every frame shows more of it, the last one its end
            if ( f > 0 )
                ASSERT_TRUE( GetDifferentPart( wave.GetPixelMap( f, 0 ), wave.GetPixelMap( f - 1, 0 ) ) > 0.01f );
        }
        ASSERT_TRUE( waving && GetDifferentPart( wave.GetPixelMap( 0, 0 ), wave.GetPixelMap( 3, 0 ) ) > 0.01f );
        const CORE::CString written = FilesOf( fixture.outputDir );
        settings.motion.clip = "Nothing";
        ASSERT_FALSE( job.Run( settings, BoothModel(), waved ) );
        ASSERT_TRUE( waved.problem.HasSubstr( "Wave" ) >= 0 && !stage.IsCaptureFrozen() && written == FilesOf( fixture.outputDir ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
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

static void
TestAnimatedMetalPhoto( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: a model of dark metal turns with the directions in their order, and is brighter in the Product rig than in the Three point rig without losing its highlights" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_metal" );
        const CORE::CString model = "/" + BoothMount() + "/knob.gltf";
        ASSERT_TRUE( fixture.ready && fixture.shell->OpenAsset( model ) );
        fixture.Frames( 4 );
        COgreWorkbenchStage& stage = OgreStageOf( *fixture.shell );
        CPhotoboothJob job( stage, GetMainTestWindow(), GetOgreTestBackend(), GUCEF_NULL );
        job.SetModelView( &fixture.shell->GetModelView() );

        CPhotoboothSettings settings;
        settings.outputFolder = fixture.outputDir;
        settings.width = 200;
        settings.height = 200;
        settings.supersample = 2;
        settings.cameraYaw = 0.0f;
        settings.motion.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        settings.motion.frames = 4;
        settings.motion.directions = 4;
        settings.sheet.contactSheet = true;

        Float32 means[ 2 ] = { 0.0f, 0.0f };
        Float32 highlights[ 2 ] = { 0.0f, 0.0f };
        const UInt32 rigs[ 2 ] = { 1, 4 };
        for ( UInt32 r=0; r<2; ++r )
        {
            CStageLightRig rig;
            ASSERT_TRUE( CStageLightRig::MakeSeeded( rigs[ r ], rig ) );
            stage.SetLightRig( rig );
            CPhotoboothResult result;
            ASSERT_TRUE( job.Run( settings, model, result ) );
            IMAGE::CImage clips[ 4 ];
            bool complete = true;
            for ( UInt32 d=0; d<4; ++d )
                complete = ReadClip( fixture.outputDir, result.baseName + CPhotoFileNamer::MakeSizeSuffix( 200, 200 ) + CPhotoFileNamer::MakeDirectionSuffix( d ), 4, clips[ d ] ) && complete;
            ASSERT_TRUE( complete );
            if ( !complete )
                continue;
            means[ r ] = GetBrightness( clips[ 0 ].GetPixelMap( 0, 0 ), highlights[ r ] );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth metal | " << rig.name << " | mean " << means[ r ] << " | highest " << highlights[ r ] );
            for ( UInt32 d=0; d<4; ++d )
            {
                DumpPicture( clips[ d ].GetPixelMap( 0, 0 ), "photobooth_metal_" + CPhotoFileNamer::Sanitise( rig.name ) + "_d" + CORE::UInt32ToString( d ) );
                // a direction is a quarter turn, as is a frame
                ASSERT_TRUE( GetDifferentPart( clips[ d ].GetPixelMap( 0, 0 ), clips[ 0 ].GetPixelMap( d, 0 ) ) < 0.01f );
                if ( d > 0 )
                    ASSERT_TRUE( GetDifferentPart( clips[ d ].GetPixelMap( 0, 0 ), clips[ d - 1 ].GetPixelMap( 0, 0 ) ) > 0.05f );
            }
        }
        ASSERT_TRUE( means[ 0 ] > 0.0f && means[ 1 ] > 1.2f * means[ 0 ] );
        // brighter highlights, that are not burnt to white
        ASSERT_TRUE( highlights[ 1 ] > 1.2f * highlights[ 0 ] && highlights[ 1 ] < 250.0f );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photobooth: how long a sheet of 32 frames in 8 directions takes, and how large it is (GUCEF_TEST_PHOTO_SHEET_DIR names the folder it is written into)" )
    try
    {
        NEEDS_WINDOW;
        const CORE::CString folder = CORE::CString( ::GUCEF::TESTFW::GetEnvVar( "GUCEF_TEST_PHOTO_SHEET_DIR" ).c_str() );
        if ( folder.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_PHOTO_SHEET_DIR is not set" );
        CBoothFixture fixture( "booth_sheet" );
        const CORE::CString model = "/" + BoothMount() + "/knob.gltf";
        ASSERT_TRUE( fixture.ready && fixture.shell->OpenAsset( model ) );
        fixture.Frames( 4 );
        COgreWorkbenchStage& stage = OgreStageOf( *fixture.shell );
        CStageLightRig rig;
        ASSERT_TRUE( CStageLightRig::MakeSeeded( 4, rig ) );
        stage.SetLightRig( rig );
        CPhotoboothJob job( stage, GetMainTestWindow(), GetOgreTestBackend(), GUCEF_NULL );
        job.SetModelView( &fixture.shell->GetModelView() );
        CORE::CreatePathDirectories( folder + "/" );

        CPhotoboothSettings settings;
        settings.outputFolder = folder;
        settings.width = 300;
        settings.height = 300;
        settings.supersample = 2;
        settings.cameraYaw = 0.0f;
        settings.motion.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        // the turn from one direction to the next, so that no two of the 256 pictures are the same
        settings.motion.degrees = 45.0f;
        settings.motion.loop = false;
        settings.motion.axisTilt = 15.0f;
        settings.motion.frames = 32;
        settings.motion.directions = 8;
        settings.sheet.contactSheet = true;
        ASSERT_TRUE( CPhotoboothSheetSettings::TryParseSizes( "300,150", settings.sheet.sizes ) );
        const UInt64 start = MT::PrecisionTickCount();
        Float32 highest = 0.0f;
        bool monotone = false;
        ASSERT_TRUE( job.Begin( settings, model ) && RunJob( job, GUCEF_NULL, highest, monotone ) );
        const UInt64 took = ( MT::PrecisionTickCount() - start ) * 1000 / MT::PrecisionTimerResolution();
        const CPhotoboothResult result = job.GetLastResult();
        ASSERT_TRUE( result.success && monotone );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth sheet | 256 pictures in " << took << " ms | rendered " << result.renderMs << " ms | processed " << result.processMs << " ms" );
        for ( size_t i=0; i<result.files.size(); ++i )
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Photobooth sheet | " << result.files[ i ].name << " | " << result.files[ i ].size << " bytes" );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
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

static void
TestPhotoboothMode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: Ctrl+F12 and the toolbar switch the mode, which frames the photo and shows its panel, and give everything back; F12 outside only switches it on, inside it takes the picture; the settings are kept" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_mode" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        COgreWorkbenchStage& stage = OgreStageOf( shell );
        CPhotoboothMode& booth = fixture.Booth();
        CEventCount kept( &shell, CWorkbenchShell::PreferencesChangedEvent );
        Float32 before[ 4 ];
        stage.GetBackgroundColour( before[ 0 ], before[ 1 ], before[ 2 ], before[ 3 ] );

        // F12 outside the mode switches it on and takes nothing
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, 0 ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( booth.IsOn() && !booth.GetJob()->IsBusy() && FilesOf( fixture.outputDir ).IsNULLOrEmpty() );
        ASSERT_TRUE( shell.GetViewport()->GetToggleChecked( "photobooth" ) );
        ASSERT_TRUE( fabsf( stage.GetViewFrameAspect() - 1.5f ) < 0.001f && 1 == stage.GetViewCount() );
        ASSERT_TRUE( booth.GetForm()->GetRootWidget()->IsEffectivelyVisible() );
        ASSERT_FALSE( shell.GetInspector()->GetRootWidget()->IsEffectivelyVisible() );
        Float32 shownColour[ 4 ];
        stage.GetBackgroundColour( shownColour[ 0 ], shownColour[ 1 ], shownColour[ 2 ], shownColour[ 3 ] );
        ASSERT_TRUE( 0.0f == shownColour[ 3 ] && stage.IsTransparencyBackdropVisible() );
        DumpPicture( fixture.Frames( 3 ), "photobooth_mode_" + CORE::CString( GetTestRenderer() ) );

        // F12 inside takes the picture of what is framed
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, 0 ) );
        ASSERT_TRUE( booth.GetJob()->IsBusy() && booth.GetForm()->IsBusy() );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) );
        ASSERT_TRUE( booth.GetJob()->GetLastResult().success );
        ASSERT_TRUE( !booth.GetForm()->IsBusy() && booth.GetStatus().HasSubstr( booth.GetJob()->GetLastResult().mainFile ) >= 0 );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( fixture.outputDir, booth.GetJob()->GetLastResult().mainFile ) ) );
        ASSERT_TRUE( CPhotoboothSettings::CAMERAFRAME_KEEP == shell.GetPreferences().photobooth.cameraFrame );

        // the Take picture button of the panel, and the cancel of a photo when another asset is opened
        const CORE::CString first = booth.GetJob()->GetLastResult().mainFile;
        ASSERT_TRUE( fixture.Click( booth.GetForm()->GetWidget( "Take" ) ) );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) );
        ASSERT_TRUE( booth.GetJob()->GetLastResult().success && !( first == booth.GetJob()->GetLastResult().mainFile ) );
        const CORE::CString written = FilesOf( fixture.outputDir );
        shell.GetPreferences().photobooth.width = 1024;
        shell.GetPreferences().photobooth.height = 1024;
        ASSERT_TRUE( booth.TakePicture() );
        ASSERT_TRUE( booth.GetJob()->IsRendering() );
        ASSERT_TRUE( shell.OpenAsset( BoothModel() ) );
        ASSERT_TRUE( !booth.GetJob()->IsBusy() && booth.GetJob()->WasLastCancelled() && !stage.IsCaptureFrozen() );
        fixture.Frames( 3 );
        ASSERT_TRUE( written == FilesOf( fixture.outputDir ) && booth.IsOn() );

        // Ctrl+F12 gives the view back
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_F12, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( !booth.IsOn() && !booth.GetForm()->GetRootWidget()->IsEffectivelyVisible() );
        Float32 after[ 4 ];
        stage.GetBackgroundColour( after[ 0 ], after[ 1 ], after[ 2 ], after[ 3 ] );
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( before[ i ] == after[ i ] );
        ASSERT_TRUE( 0.0f == stage.GetViewFrameAspect() && !stage.IsTransparencyBackdropVisible() && !shell.GetViewport()->GetToggleChecked( "photobooth" ) );
        ASSERT_TRUE( shell.GetInspector()->GetRootWidget()->IsEffectivelyVisible() && kept.count > 0 );
        ASSERT_TRUE( Ogre::Vector3::ZERO == stage.GetContentTransformNode()->getPosition() );

        // the action switches it on (the Photobooth mode); its toolbar toggle (the tool bar of the mode has it) switches it off
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionPhotobooth ) );
        ASSERT_TRUE( booth.IsOn() && shell.GetViewport()->GetToggleChecked( "photobooth" ) );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChecked( "photobooth", false ) );
        ASSERT_FALSE( booth.IsOn() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photobooth: the panel changes the view at once: background colour and picture, projection, model transform, size and lights; the settings and the limits round trip" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_panel" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        COgreWorkbenchStage& stage = OgreStageOf( shell );
        CPhotoboothMode& booth = fixture.Booth();
        ASSERT_TRUE( booth.SetOn( true ) );
        fixture.Frames( 3 );
        CPhotoboothForm& form = *booth.GetForm();

        // transparent off: the backdrop goes
        ASSERT_TRUE( fixture.Click( form.GetWidget( "Transparent" ) ) );
        ASSERT_TRUE( !shell.GetPreferences().photobooth.transparent && !stage.IsTransparencyBackdropVisible() );

        CPhotoboothSettings settings = booth.GetSettings();
        settings.backgroundMode = CPhotoboothSettings::BACKGROUNDMODE_IMAGE;
        settings.backgroundImage = fixture.dir + "/back.png";
        settings.projection = CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC;
        settings.modelRotation[ 1 ] = 90.0f;
        settings.modelOffset[ 0 ] = 0.5f;
        settings.width = 200;
        settings.height = 100;
        CORE::CString problem;
        ASSERT_TRUE( booth.SetSettings( settings, problem ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( stage.HasBackgroundImage() && CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == stage.GetMainProjection() );
        ASSERT_TRUE( fabsf( stage.GetViewFrameAspect() - 2.0f ) < 0.001f );
        ASSERT_FALSE( Ogre::Quaternion::IDENTITY == stage.GetContentTransformNode()->getOrientation() );
        DumpPicture( fixture.Frames( 3 ), "photobooth_picture_" + CORE::CString( GetTestRenderer() ) );

        // the preferences keep the settings
        CORE::CDataNode section;
        section.SetName( "AssetWorkbench" );
        shell.GetPreferences().Save( section );
        CWorkbenchPreferences read;
        read.Load( section );
        ASSERT_TRUE( CPhotoboothSettings::BACKGROUNDMODE_IMAGE == read.photobooth.backgroundMode && settings.backgroundImage == read.photobooth.backgroundImage );
        ASSERT_TRUE( 200 == read.photobooth.width && 90.0f == read.photobooth.modelRotation[ 1 ] && fixture.outputDir == read.photobooth.outputFolder );

        // a light rig inline in settings is read, and written back inline
        CPhotoboothSettings inlined;
        inlined.hasInlineLightRig = true;
        CStageLightRig::MakeSeeded( 2, inlined.inlineLightRig );
        inlined.inlineLightRig.name = "Mine";
        CORE::CDataNode tree;
        ASSERT_TRUE( inlined.SaveConfig( tree ) );
        CPhotoboothSettings back;
        ASSERT_TRUE( back.Load( tree, problem ) );
        ASSERT_TRUE( back.hasInlineLightRig && back.lightRigName == "Mine" && back.inlineLightRig == inlined.inlineLightRig );
        ASSERT_TRUE( booth.SetSettings( back, problem ) );
        ASSERT_TRUE( "Mine" == stage.GetLightRig().name && GUCEF_NULL != shell.GetPreferences().FindLightRig( "Mine" ) );
        ASSERT_TRUE( "Mine" == form.GetLightRigForm()->GetRigName() );

        // an edit of the lights lights the view and is kept under the rig
        form.SetSectionExpanded( CPhotoboothForm::SECTION_LIGHTS, true );
        fixture.Frames( 3 );
        ASSERT_TRUE( form.GetLightRigForm()->AddLight() );
        ASSERT_TRUE( stage.GetLightRig().lights.size() == shell.GetPreferences().FindLightRig( "Mine" )->lights.size() );

        // settings that name no rig there is are refused
        CPhotoboothSettings unknown = booth.GetSettings();
        unknown.lightRigName = "No such rig";
        ASSERT_FALSE( booth.SetSettings( unknown, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "No such rig" ) >= 0 );

        // the limits of the application configuration
        CORE::CDataNode config;
        CPhotoboothLimits limits;
        limits.maxOutputSide = 1000;
        limits.maxTilesInFlight = 3;
        limits.Save( config );
        CPhotoboothLimits loaded;
        loaded.Load( config );
        ASSERT_TRUE( 1000 == loaded.maxOutputSide && 3 == loaded.maxTilesInFlight && 2048 == loaded.maxRenderTile );
        shell.SetPhotoboothLimits( loaded );
        ASSERT_TRUE( 1000 == booth.GetSettings().maxOutputSide );

        // the help of the photobooth is there
        CWorkbenchHelp help;
        CORE::CString::StringVector problems;
        ASSERT_TRUE( help.GetCatalogue().HasTopic( CWorkbenchHelp::TopicPhotobooth ) && help.Validate( problems ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothOpenFolder( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: Open photo output directory makes a missing folder and hands it to the file manager; a refused path shows the reason" )
    try
    {
        NEEDS_WINDOW;
        CFakeFileManager fileManager;
        CBoothFixture fixture( "booth_folder" );
        ASSERT_TRUE( fixture.ready );
        CPhotoboothMode& booth = fixture.Booth();
        const CORE::CString missing = CORE::CombinePath( fixture.outputDir, "not yet there" );
        fixture.shell->GetPreferences().photobooth.outputFolder = missing;
        ASSERT_TRUE( booth.SetOn( true ) );
        fixture.Frames( 3 );
        ASSERT_FALSE( CORE::DirExists( missing ) );
        ASSERT_TRUE( fixture.Click( booth.GetForm()->GetWidget( "OpenFolder" ) ) );
        ASSERT_TRUE( CORE::DirExists( missing ) && 1 == fileManager.count && CAssetMounter::NormalizeDiskPath( missing ) == fileManager.lastPath );

        fileManager.accept = false;
        ASSERT_TRUE( fixture.Click( booth.GetForm()->GetWidget( "OpenFolder" ) ) );
        ASSERT_TRUE( 2 == fileManager.count && booth.GetStatus().HasSubstr( "cannot be shown" ) >= 0 );

        fixture.shell->GetPreferences().photobooth.outputFolder = "not/a/full/path";
        ASSERT_FALSE( booth.OpenOutputFolder() );
        ASSERT_TRUE( 2 == fileManager.count && booth.GetStatus().HasSubstr( "not a full path" ) >= 0 );

        // the result of a photo is shown in the file manager when it is clicked
        fileManager.accept = true;
        fixture.shell->GetPreferences().photobooth.outputFolder = fixture.outputDir;
        ASSERT_TRUE( booth.TakePicture() );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) && booth.GetJob()->GetLastResult().success );
        ASSERT_TRUE( booth.ShowLastResult() );
        ASSERT_TRUE( fileManager.lastPath.HasSubstr( booth.GetJob()->GetLastResult().mainFile ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothConsole( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the console command photo takes pictures with values for one picture, prints, exports and imports the settings, opens the folder and lists the rigs" )
    try
    {
        NEEDS_WINDOW;
        CFakeFileManager fileManager;
        CBoothFixture fixture( "booth_console" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        CPhotoboothMode& booth = fixture.Booth();
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        GUI::CTextbox* output = console.GetWidgetAs< GUI::CTextbox >( "Output" );
        ASSERT_TRUE( GUCEF_NULL != output );

        ASSERT_TRUE( commands.Run( "photo" ) );
        ASSERT_TRUE( booth.IsOn() && booth.GetJob()->IsBusy() && output->GetTextAsString().HasSubstr( "taking picture ..." ) >= 0 );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) && booth.GetJob()->GetLastResult().success );
        ASSERT_TRUE( 96 == booth.GetJob()->GetLastResult().boundsWidth || booth.GetJob()->GetLastResult().boundsWidth <= 96 );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( booth.GetJob()->GetLastResult().mainFile ) >= 0 );

        const CORE::CString other = CORE::CombinePath( fixture.outputDir, "other folder" );
        ASSERT_TRUE( commands.Run( "photo take 64x64 ss=2 rig=Three point out=" + other ) );
        ASSERT_TRUE( fixture.WaitForPhoto( *booth.GetJob() ) && booth.GetJob()->GetLastResult().success );
        const CORE::CString one = booth.GetJob()->GetLastResult().mainFile;
        ASSERT_TRUE( one.HasSubstr( "Three_point" ) >= 0 && CORE::FileExists( CORE::CombinePath( other, one ) ) );
        CORE::CDynamicBuffer png;
        ASSERT_TRUE( png.LoadContentFromFile( CORE::CombinePath( other, one ) ) && png.GetDataSize() > 24 );
        const UInt8* header = static_cast< const UInt8* >( png.GetConstBufferPtr() );
        ASSERT_TRUE( 64 == header[ 19 ] && 64 == header[ 23 ] );
        // the values were for that picture only, and the view keeps its rig
        ASSERT_TRUE( 96 == shell.GetPreferences().photobooth.width && fixture.outputDir == shell.GetPreferences().photobooth.outputFolder );
        ASSERT_TRUE( shell.GetPreferences().activeLightRig == shell.GetStage().GetLightRig().name );

        ASSERT_TRUE( commands.Run( "photo take ss=3" ) );
        ASSERT_TRUE( !booth.GetJob()->IsBusy() && output->GetTextAsString().HasSubstr( "has to be 1, 2 or 4" ) >= 0 );
        ASSERT_TRUE( commands.Run( "photo take rig=Nothing" ) );
        ASSERT_TRUE( !booth.GetJob()->IsBusy() && output->GetTextAsString().HasSubstr( "no light rig of the name" ) >= 0 );

        ASSERT_TRUE( commands.Run( "photo settings" ) );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( "supersample" ) >= 0 );
        const CORE::CString file = CORE::CombinePath( fixture.outputDir, "shot settings.json" );
        ASSERT_TRUE( commands.Run( "photo export " + file ) );
        ASSERT_TRUE( CORE::FileExists( file ) );
        CPhotoboothSettings exported;
        CORE::CString problem;
        ASSERT_TRUE( CPhotoboothFiles::LoadSettings( file, exported, problem ) && exported.hasInlineLightRig && exported.inlineLightRig == shell.GetStage().GetLightRig() );
        const size_t rigs = shell.GetPreferences().lightRigs.size();
        shell.GetPreferences().photobooth.width = 32;
        ASSERT_TRUE( commands.Run( "photo import " + file ) );
        ASSERT_TRUE( 96 == shell.GetPreferences().photobooth.width && 96 == booth.GetForm()->GetSettings().width );
        ASSERT_TRUE( rigs == shell.GetPreferences().lightRigs.size() );
        // a rig of the file that has the name of a rig of the user and other lights does not replace it
        exported.inlineLightRig.ambient[ 0 ] = 0.9f;
        ASSERT_TRUE( booth.SetSettings( exported, problem ) );
        ASSERT_TRUE( rigs + 1 == shell.GetPreferences().lightRigs.size() && shell.GetStage().GetLightRig().name == exported.inlineLightRig.name + " (imported)" );
        ASSERT_TRUE( 0.9f != shell.GetPreferences().FindLightRig( exported.inlineLightRig.name )->ambient[ 0 ] );
        ASSERT_TRUE( commands.Run( "photo import " + file + ".missing" ) );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( "There is no settings file" ) >= 0 );

        ASSERT_TRUE( commands.Run( "photo folder" ) );
        ASSERT_TRUE( 1 == fileManager.count && fixture.outputDir == fileManager.lastPath );
        ASSERT_TRUE( commands.Run( "photo rigs" ) );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( "Studio" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothCommandLine( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the options of the command line are read" )
    try
    {
        const char* arguments[] = { "AssetWorkbench", "--offscreen", "--photobooth", "shot.json", "town/House.fbx", "--photobooth-out", "/tmp/out", "--photobooth-result", "r.json" };
        CWorkbenchApp app( 9, const_cast< char** >( arguments ) );
        ASSERT_TRUE( app.ParseCommandLine() && app.IsCapturing() );
        const CPhotoboothCommandLine& line = app.GetPhotoboothCommandLine();
        ASSERT_TRUE( line.IsAsked() && "shot.json" == line.settingsFile && "town/House.fbx" == line.model && "/tmp/out" == line.outputFolder && "r.json" == line.resultFile );
        const char* alone[] = { "AssetWorkbench", "--photobooth-out", "/tmp/out" };
        CWorkbenchApp refused( 3, const_cast< char** >( alone ) );
        ASSERT_FALSE( refused.ParseCommandLine() );
        const char* mode[] = { "AssetWorkbench", "--photobooth-mode" };
        CWorkbenchApp window( 2, const_cast< char** >( mode ) );
        ASSERT_TRUE( window.ParseCommandLine() && window.IsPhotoboothModeAsked() && !window.IsCapturing() );
        ASSERT_TRUE( "photobooth" == window.GetStartMode() );
        // --mode names the mode the window starts in; --photobooth-mode is the same as --mode photobooth
        const char* importMode[] = { "AssetWorkbench", "--mode", "Import" };
        CWorkbenchApp importWindow( 3, const_cast< char** >( importMode ) );
        ASSERT_TRUE( importWindow.ParseCommandLine() && "import" == importWindow.GetStartMode() && !importWindow.IsPhotoboothModeAsked() );
        const char* photoMode[] = { "AssetWorkbench", "--mode", "photobooth" };
        CWorkbenchApp photoWindow( 3, const_cast< char** >( photoMode ) );
        ASSERT_TRUE( photoWindow.ParseCommandLine() && photoWindow.IsPhotoboothModeAsked() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Photobooth: --photobooth writes the files and the result file of a model of a mount or of the disk and exits 0; invalid settings exit 2 with the reason, a model that is not there 3" )
    try
    {
        NEEDS_WINDOW;
        const CORE::CString dir = MakeCleanTestDir( "booth_cli" );
        const CORE::CString out = CAssetMounter::NormalizeDiskPath( MakeCleanTestDir( "booth_cli_out" ) );
        ASSERT_TRUE( WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) && WriteTestPng( dir + "/checker.png", 8, 8 ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "boothcli", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        CWorkbenchPreferences preferences;
        CPhotoboothLimits limits;

        CPhotoboothSettings settings;
        settings.width = 128;
        settings.height = 96;
        settings.separateMask = true;
        settings.outputFolder = CORE::CombinePath( out, "from settings" );
        CORE::CString problem;
        CPhotoboothCommandLine line;
        line.settingsFile = CORE::CombinePath( dir, "shot.json" );
        ASSERT_TRUE( CPhotoboothFiles::SaveSettings( line.settingsFile, settings, problem ) );
        line.model = "boothcli/model.gltf";
        line.outputFolder = out;
        line.resultFile = CORE::CombinePath( out, "result.json" );
        CPhotoboothResult result;
        ASSERT_TRUE( CPhotoboothCommandLine::ExitWritten == line.Run( mounter, capture, preferences, limits, result ) );
        ASSERT_TRUE( result.success && out == result.outputFolder && 3 == result.files.size() );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( out, result.mainFile ) ) );
        ASSERT_TRUE( result.boundsWidth > 8 && result.boundsWidth < 128 && result.boundsHeight > 8 );
        CORE::CString text;
        ASSERT_TRUE( CORE::LoadTextFileAsString( line.resultFile, text ) );
        ASSERT_TRUE( text.HasSubstr( result.mainFile ) >= 0 && text.HasSubstr( "statistics" ) >= 0 );

        // a file of the disk as the model
        line.model = CORE::CombinePath( dir, "model.gltf" );
        line.resultFile.Clear();
        ASSERT_TRUE( CPhotoboothCommandLine::ExitWritten == line.Run( mounter, capture, preferences, limits, result ) );

        // an animated photo: a clip, a sheet and a sidecar, the clip is the file the result names first
        CPhotoboothSettings animated( settings );
        animated.separateMask = false;
        animated.motion.SetKind( CPhotoboothMotion::KIND_TURNTABLE );
        animated.motion.frames = 2;
        line.model = "boothcli/model.gltf";
        line.settingsFile = CORE::CombinePath( dir, "animated.json" );
        ASSERT_TRUE( CPhotoboothFiles::SaveSettings( line.settingsFile, animated, problem ) );
        ASSERT_TRUE( CPhotoboothCommandLine::ExitWritten == line.Run( mounter, capture, preferences, limits, result ) );
        ASSERT_TRUE( result.success && 3 == result.files.size() && result.mainFile.HasSubstr( "_128x96_d00.gupimg" ) > 0 );

        line.model = "boothcli/nothing.gltf";
        ASSERT_TRUE( CPhotoboothCommandLine::ExitFailed == line.Run( mounter, capture, preferences, limits, result ) );

        line.model = "boothcli/model.gltf";
        line.resultFile = CORE::CombinePath( out, "refused.json" );
        ASSERT_TRUE( WriteTestFile( dir + "/bad.json", "{ \"Photobooth\": { \"width\": 0 } }" ) );
        line.settingsFile = CORE::CombinePath( dir, "bad.json" );
        ASSERT_TRUE( CPhotoboothCommandLine::ExitInvalid == line.Run( mounter, capture, preferences, limits, result ) );
        ASSERT_TRUE( CORE::LoadTextFileAsString( line.resultFile, text ) );
        ASSERT_TRUE( text.HasSubstr( "width" ) >= 0 && text.HasSubstr( "false" ) >= 0 );
        ASSERT_TRUE( WriteTestFile( dir + "/rig.json", "{ \"Photobooth\": { \"lightRig\": \"Nobody\" } }" ) );
        line.settingsFile = CORE::CombinePath( dir, "rig.json" );
        ASSERT_TRUE( CPhotoboothCommandLine::ExitInvalid == line.Run( mounter, capture, preferences, limits, result ) );
        line.settingsFile = CORE::CombinePath( dir, "no.json" );
        ASSERT_TRUE( CPhotoboothCommandLine::ExitInvalid == line.Run( mounter, capture, preferences, limits, result ) );
        capture.Shutdown();
        mounter.UnmountAll();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPhotoboothLint( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Photobooth: the panel has no layout lint findings of the severities warning and error, with every group open and with a photo running, from 1000 x 700 to 3440 x 1440" )
    try
    {
        NEEDS_WINDOW;
        CBoothFixture fixture( "booth_lint" );
        ASSERT_TRUE( fixture.ready );
        CPhotoboothMode& booth = fixture.Booth();
        ASSERT_TRUE( booth.SetOn( true ) );
        CPhotoboothForm& form = *booth.GetForm();
        const Int32 sizes[] = { 1600, 900, 1000, 700, 1280, 720, 1920, 1080, 3440, 1440 };
        for ( UInt32 s=0; s<sizeof( sizes ) / sizeof( sizes[ 0 ] ); s+=2 )
        {
            fixture.context->SetLogicalResolution( sizes[ s ], sizes[ s+1 ] );
            for ( UInt32 state=0; state<4; ++state )
            {
                // 0: as it starts, 1 and 2: every group open (perspective and a colour, orthographic and a picture), 3: busy
                for ( UInt32 i=0; i<(UInt32) CPhotoboothForm::SECTION_COUNT; ++i )
                    form.SetSectionExpanded( static_cast< CPhotoboothForm::ESection >( i ), 0 != state || CPhotoboothForm::SECTION_BACKGROUND == i || CPhotoboothForm::SECTION_SIZE == i );
                CPhotoboothSettings shown = booth.GetSettings();
                shown.backgroundMode = 2 == state ? CPhotoboothSettings::BACKGROUNDMODE_IMAGE : CPhotoboothSettings::BACKGROUNDMODE_COLOUR;
                shown.projection = 2 == state ? CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC : CWorkbenchViewLayout::PROJECTION_PERSPECTIVE;
                shown.mipsEnabled = 2 == state;
                form.SetSettings( shown );
                form.SetBusy( 3 == state, 0.5f );
                form.SetStatus( "Saved model_Three_point_0001.png, model_Three_point_0001.json in " + fixture.outputDir + " (click to show)" );
                fixture.Frames( 4 );
                GUI::CLayoutLintOptions options;
                options.root = form.GetRootWidget();
                GUI::TLayoutLintFindingVector findings;
                GUI::CLayoutLint lint;
                lint.Run( *fixture.context, options, findings );
                const UInt32 problems = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
                if ( 0 != problems )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Photobooth lint at " << sizes[ s ] << "x" << sizes[ s+1 ] << " state " << state << ": " << GUI::CLayoutLint::Report( findings, 30 ) );
                ASSERT_TRUE( 0 == problems );
                if ( 1 >= state && 2 >= s )
                    DumpPicture( fixture.Frames( 1 ), "photobooth_panel_" + CORE::Int32ToString( sizes[ s ] ) + "_" + CORE::UInt32ToString( state ) );
                form.SetBusy( false, 0.0f );
            }
        }
        fixture.context->SetLogicalResolution( 0, 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchPhotoboothAppTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.PhotoboothApp" );

    TestPhotoboothControl();
    TestPhotoboothJob();
    TestAnimatedPhoto();
    TestAnimatedMetalPhoto();
    TestPhotoboothMode();
    TestPhotoboothOpenFolder();
    TestPhotoboothConsole();
    TestPhotoboothCommandLine();
    TestPhotoboothLint();
}

/*-------------------------------------------------------------------------*/
