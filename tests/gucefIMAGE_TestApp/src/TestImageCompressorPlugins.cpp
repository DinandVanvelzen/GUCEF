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
#include <math.h>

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

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "TestImageCompressorPlugins.h"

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

/** Channels to compare, combined with | */
const UInt32 ChannelR = 1;
const UInt32 ChannelG = 2;
const UInt32 ChannelB = 4;
const UInt32 ChannelA = 8;
const UInt32 ChannelsRGB = ChannelR | ChannelG | ChannelB;
const UInt32 ChannelsRGBA = ChannelsRGB | ChannelA;

/** A size of a picture, table set up with aggregate initialisation */
struct SPictureSize
{
    UInt32 width;
    UInt32 height;
};

/** Multiples of the block sizes, sizes that are not, and pictures smaller than a block */
const SPictureSize PictureSizes[] = { { 64, 48 }, { 61, 47 }, { 33, 7 }, { 5, 9 }, { 4, 4 }, { 3, 2 }, { 1, 1 }, { 1, 13 } };
const UInt32 PictureSizeCount = sizeof( PictureSizes ) / sizeof( PictureSizes[ 0 ] );

/** What is expected of a block format, table set up with aggregate initialisation */
struct SFormatTest
{
    const char* format;
    IMAGE::CBlockCompression::TFormat blockFormat;
    UInt32 channels;            /**< the channels the format holds */
    Float64 maxError;           /**< the largest root mean square error at quality 0 */
    Float64 maxErrorBest;       /**< the same at quality 1 */
    Float64 maxErrorSmooth;     /**< the same for a picture with gradients only, at all qualities */
};

/*-------------------------------------------------------------------------*/

/** Loads an image compressor plugin, the debug or release build of it; NULL when its compressor is not registered */
IMAGE::CImageCompressor*
LoadCompressorPlugin( const CORE::CString& pluginName, const CORE::CString& compressorName )
{
    IMAGE::CImageCompressorRegistry& registry = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry();
    if ( GUCEF_NULL == registry.Get( compressorName ) )
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/" + pluginName + "_d", "imgcompressplugin", true ) )
            pluginControl.AddPluginFromDir( "$MODULEDIR$/" + pluginName, "imgcompressplugin", true );
    }
    return registry.Get( compressorName );
}

/*-------------------------------------------------------------------------*/

UInt8
ToByte( Float64 value )
{
    return value <= 0.0 ? 0 : ( value >= 255.0 ? 255 : (UInt8) ( value + 0.5 ) );
}

/*-------------------------------------------------------------------------*/

/** An RGBA picture with gradients, waves and a hard edge, its alpha a gradient of its own unless it is opaque */
IMAGE::TPixelMapPtr
MakePicture( UInt32 width, UInt32 height, bool opaque )
{
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
        {
            UInt8* pixel = data + ( (size_t) y * width + x ) * 4;
            const bool inside = x >= 21 && x < 38 && y >= 13 && y < 30;
            const Float64 light = 1.0 + 0.2 * sin( x * 0.21 ) * cos( y * 0.17 );
            pixel[ 0 ] = ToByte( ( inside ? 210.0 : 40.0 + x * 1.7 ) * light );
            pixel[ 1 ] = ToByte( ( inside ? 180.0 : 70.0 + y * 1.9 ) * light );
            pixel[ 2 ] = ToByte( ( inside ? 60.0 : 150.0 - x * 0.8 ) * light );
            pixel[ 3 ] = opaque ? 255 : ToByte( 30.0 + x * 2.1 + y * 1.3 );
        }
    return picture;
}

/*-------------------------------------------------------------------------*/

/** An RGBA picture with gradients only: a block format that is used right comes close to it */
IMAGE::TPixelMapPtr
MakeSmoothPicture( UInt32 width, UInt32 height, bool opaque )
{
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
        {
            UInt8* pixel = data + ( (size_t) y * width + x ) * 4;
            pixel[ 0 ] = ToByte( 40.0 + x * 1.5 );
            pixel[ 1 ] = ToByte( 70.0 + y * 1.7 );
            pixel[ 2 ] = ToByte( 200.0 - x * 0.9 - y * 0.5 );
            pixel[ 3 ] = opaque ? 255 : ToByte( 30.0 + x * 1.1 + y * 1.3 );
        }
    return picture;
}

/*-------------------------------------------------------------------------*/

/** The root mean square difference of the channels of two RGBA pictures with 8 bits per channel, 1000 when their sizes differ */
Float64
GetError( const IMAGE::CPixelMap& a, const IMAGE::CPixelMap& b, UInt32 channels )
{
    if ( a.GetWidthInPixels() != b.GetWidthInPixels() || a.GetHeightInPixels() != b.GetHeightInPixels() )
        return 1000.0;
    const UInt8* pixelsA = static_cast< const UInt8* >( a.GetDataPtr() );
    const UInt8* pixelsB = static_cast< const UInt8* >( b.GetDataPtr() );
    Float64 sum = 0.0;
    UInt32 count = 0;
    for ( UInt32 i=0; i<a.GetPixelCount(); ++i )
        for ( UInt32 c=0; c<4; ++c )
            if ( 0 != ( channels & ( 1u << c ) ) )
            {
                const Float64 difference = (Float64) pixelsA[ i * 4 + c ] - (Float64) pixelsB[ i * 4 + c ];
                sum += difference * difference;
                ++count;
            }
    return sqrt( sum / count );
}

/*-------------------------------------------------------------------------*/

/** Records the progress it is told; stops the work at 'stopAt' */
class CProgressRecorder : public IMAGE::CIUpscaleProgress
{
    public:

    GUCEF::vector< Float32 > fractions;
    Float32 stopAt;

    CProgressRecorder( Float32 stop ) : fractions(), stopAt( stop ) {}

    virtual bool OnUpscaleProgress( Float32 fraction ) GUCEF_VIRTUAL_OVERRIDE
    {
        fractions.push_back( fraction );
        return fraction < stopAt;
    }
};

/*-------------------------------------------------------------------------*/

/** Compresses a picture at one quality for both colour spaces and compares what CBlockCompression decodes with it */
void
TestPicture( IMAGE::CImageCompressor& compressor, const SFormatTest& test, const IMAGE::CPixelMap& picture, const char* pictureName, Float32 quality, Float64 maxError, bool logError )
{
    const UInt32 width = picture.GetWidthInPixels(), height = picture.GetHeightInPixels();
    for ( UInt32 c=0; c<2; ++c )
    {
        const IMAGE::TColourSpace colourSpace = 0 == c ? IMAGE::COLOURSPACE_LINEAR : IMAGE::COLOURSPACE_SRGB;
        CORE::CDynamicBuffer blocks;
        ASSERT_TRUE( compressor.Compress( picture, test.format, quality, colourSpace, blocks, GUCEF_NULL ) );
        ASSERT_TRUE( blocks.GetDataSize() == IMAGE::CBlockCompression::GetLevelSize( test.blockFormat, width, height ) );

        IMAGE::TPixelMapPtr decoded;
        CORE::CString problem;
        ASSERT_TRUE( IMAGE::CBlockCompression::DecodeLevel( test.blockFormat, blocks.GetConstBufferPtr(), blocks.GetDataSize(), width, height, decoded, problem ) );
        if ( decoded.IsNULL() )
            continue;
        const Float64 error = GetError( picture, *decoded, test.channels );
        if ( logError || error > maxError )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, compressor.GetName() << " " << test.format << " " << pictureName << " " << width << "x" << height << " " << IMAGE::ToString( colourSpace ) <<
                                              " quality " << quality << ": error " << error );
        }
        ASSERT_TRUE( error <= maxError );
    }
}

/*-------------------------------------------------------------------------*/

/** Compresses the test pictures of all sizes to a format at all qualities */
void
TestFormat( IMAGE::CImageCompressor& compressor, const SFormatTest& test )
{
    const bool opaque = 0 == ( test.channels & ChannelA );
    for ( UInt32 s=0; s<PictureSizeCount; ++s )
    {
        const UInt32 width = PictureSizes[ s ].width, height = PictureSizes[ s ].height;
        IMAGE::TPixelMapPtr picture = MakePicture( width, height, opaque );
        IMAGE::TPixelMapPtr smoothPicture = MakeSmoothPicture( width, height, opaque );
        for ( UInt32 q=0; q<=4; ++q )
        {
            TestPicture( compressor, test, *picture, "edges", q / 4.0f, 4 == q ? test.maxErrorBest : test.maxError, 0 == s );
            TestPicture( compressor, test, *smoothPicture, "smooth", q / 4.0f, test.maxErrorSmooth, 0 == s );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
TestFormats( IMAGE::CImageCompressor& compressor, const SFormatTest* tests, UInt32 testCount )
{
    // the formats that are tested are the formats there are
    const IMAGE::CImageCompressor::TFormatVector formats = compressor.GetFormats();
    ASSERT_TRUE( formats.size() == testCount );
    for ( UInt32 i=0; i<testCount; ++i )
    {
        bool found = false;
        for ( UInt32 n=0; n<(UInt32)formats.size(); ++n )
            found = found || formats[ n ] == tests[ i ].format;
        ASSERT_TRUE( found );
        ASSERT_TRUE( &compressor == IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( tests[ i ].format ) );
        TestFormat( compressor, tests[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

/** Blocks of one colour: all levels of each channel, with other levels in the other channels */
void
TestFlatColours( IMAGE::CImageCompressor& compressor, const char* format, IMAGE::CBlockCompression::TFormat blockFormat, Int32 maxDifference )
{
    IMAGE::CPixelMap picture( GUCEF_NULL, 256 * 4, 3 * 4, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
    UInt8* data = static_cast< UInt8* >( picture.GetDataPtr() );
    for ( UInt32 y=0; y<picture.GetHeightInPixels(); ++y )
        for ( UInt32 x=0; x<picture.GetWidthInPixels(); ++x, data+=4 )
        {
            const UInt32 level = x / 4;
            for ( UInt32 c=0; c<3; ++c )
                data[ c ] = (UInt8) ( c == y / 4 ? level : ( level * 73 + c * 101 ) & 255 );
            data[ 3 ] = 255;
        }
    CORE::CDynamicBuffer blocks;
    IMAGE::TPixelMapPtr decoded;
    CORE::CString problem;
    ASSERT_TRUE( compressor.Compress( picture, format, 0.0f, IMAGE::COLOURSPACE_LINEAR, blocks, GUCEF_NULL ) );
    ASSERT_TRUE( IMAGE::CBlockCompression::DecodeLevel( blockFormat, blocks.GetConstBufferPtr(), blocks.GetDataSize(), picture.GetWidthInPixels(), picture.GetHeightInPixels(), decoded, problem ) );
    if ( decoded.IsNULL() )
        return;
    Int32 largest = 0;
    const UInt8* a = static_cast< const UInt8* >( picture.GetDataPtr() );
    const UInt8* b = static_cast< const UInt8* >( decoded->GetDataPtr() );
    for ( UInt32 i=0; i<picture.GetPixelCount() * 4; ++i )
    {
        const Int32 difference = a[ i ] > b[ i ] ? a[ i ] - b[ i ] : b[ i ] - a[ i ];
        largest = difference > largest ? difference : largest;
    }
    ASSERT_TRUE( largest <= maxDifference );
}

/*-------------------------------------------------------------------------*/

/** Compresses a picture with values from 0.01 to 60000 and compares what comes back: 'maxError' is the root mean square of the relative errors */
void
TestHdrFormat( IMAGE::CImageCompressor& compressor, const CORE::CString& format, UInt32 width, UInt32 height, Float32 quality, Float64 maxError, bool isOwnDecoder )
{
    IMAGE::CPixelMap picture( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, (GUCEF::TBuildinDataType) GUCEF_DATATYPE_FLOAT32 );
    Float32* data = static_cast< Float32* >( picture.GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
        {
            // a sky from dark to bright with a lamp of up to 60000 in it
            Float32* pixel = data + ( (size_t) y * width + x ) * 4;
            const Float64 dx = x - 30.0, dy = y - 20.0;
            const Float64 light = 0.01 * pow( 2.0, ( x + y ) * 0.1 ) + 60000.0 * exp( -( dx * dx + dy * dy ) / 90.0 );
            pixel[ 0 ] = (Float32) light;
            pixel[ 1 ] = (Float32) ( light * ( 0.7 + 0.1 * sin( x * 0.2 ) ) );
            pixel[ 2 ] = (Float32) ( light * ( 0.5 + 0.1 * cos( y * 0.2 ) ) );
            pixel[ 3 ] = 1.0f;
        }
    CORE::CDynamicBuffer blocks;
    ASSERT_TRUE( compressor.Compress( picture, format, quality, IMAGE::COLOURSPACE_LINEAR, blocks, GUCEF_NULL ) );
    IMAGE::TPixelMapPtr decoded;
    CORE::CString problem;
    if ( isOwnDecoder )
    {
        ASSERT_TRUE( compressor.Decompress( format, IMAGE::COLOURSPACE_LINEAR, blocks.GetConstBufferPtr(), blocks.GetDataSize(), width, height, decoded ) );
    }
    else
    {
        ASSERT_TRUE( IMAGE::CBlockCompression::DecodeLevel( IMAGE::CBlockCompression::FORMAT_BC6H_UFLOAT, blocks.GetConstBufferPtr(), blocks.GetDataSize(), width, height, decoded, problem ) );
    }
    ASSERT_FALSE( decoded.IsNULL() );
    if ( decoded.IsNULL() )
        return;
    ASSERT_TRUE( GUCEF_DATATYPE_FLOAT32 == decoded->GetPixelComponentDataType() && IMAGE::PSF_RGBA == decoded->GetPixelStorageFormat() );
    const Float32* result = static_cast< const Float32* >( decoded->GetDataPtr() );
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<width*height; ++i )
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float64 difference = ( (Float64) result[ i * 4 + c ] - data[ i * 4 + c ] ) / data[ i * 4 + c ];
            sum += difference * difference;
        }
    const Float64 error = sqrt( sum / ( width * height * 3.0 ) );
    if ( ( 64 == width && 48 == height ) || error > maxError )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, compressor.GetName() << " " << format << " " << width << "x" << height << " quality " << quality << ": relative error " << error );
    }
    ASSERT_TRUE( error <= maxError );
}

/*-------------------------------------------------------------------------*/

/** What a compressor does whatever its format: progress, stopping, refusing, converting */
void
TestCompressorBehaviour( IMAGE::CImageCompressor& compressor, const CORE::CString& format )
{
    IMAGE::TPixelMapPtr picture = MakePicture( 61, 47, true );
    CORE::CDynamicBuffer blocks, other;

    // the progress rises to 1 and has no influence on the result
    CProgressRecorder progress( 2.0f );
    ASSERT_TRUE( compressor.Compress( *picture, format, 0.5f, IMAGE::COLOURSPACE_SRGB, blocks, &progress ) );
    ASSERT_TRUE( progress.fractions.size() > 2 && 1.0f == progress.fractions.back() );
    for ( UInt32 i=1; i<(UInt32)progress.fractions.size(); ++i )
        ASSERT_TRUE( progress.fractions[ i ] > progress.fractions[ i-1 ] );
    ASSERT_TRUE( compressor.Compress( *picture, format, 0.5f, IMAGE::COLOURSPACE_SRGB, other, GUCEF_NULL ) );
    ASSERT_TRUE( blocks == other );

    // stopped halfway there is no result and no more work is done
    CProgressRecorder stopper( 0.5f );
    ASSERT_FALSE( compressor.Compress( *picture, format, 0.5f, IMAGE::COLOURSPACE_SRGB, other, &stopper ) );
    ASSERT_TRUE( 0 == other.GetDataSize() && stopper.fractions.back() >= 0.5f && stopper.fractions.back() < 1.0f );

    // formats it does not have
    ASSERT_FALSE( compressor.Compress( *picture, "BC2", 0.5f, IMAGE::COLOURSPACE_SRGB, other, GUCEF_NULL ) );
    ASSERT_FALSE( compressor.Compress( *picture, "", 0.5f, IMAGE::COLOURSPACE_SRGB, other, GUCEF_NULL ) );
    ASSERT_TRUE( 0 == other.GetDataSize() );

    // a quality beyond the range is the nearest one in it
    ASSERT_TRUE( compressor.Compress( *picture, format, 0.0f, IMAGE::COLOURSPACE_SRGB, blocks, GUCEF_NULL ) );
    ASSERT_TRUE( compressor.Compress( *picture, format, -3.0f, IMAGE::COLOURSPACE_SRGB, other, GUCEF_NULL ) );
    ASSERT_TRUE( blocks == other );

    // other pixel formats give the blocks of the RGBA picture, and the picture of the caller stays as it is
    IMAGE::CPixelMap bgr( *picture );
    ASSERT_TRUE( bgr.ConvertFormatTo( IMAGE::PSF_BGR, GUCEF::DATATYPE_UINT8 ) );
    ASSERT_TRUE( compressor.Compress( bgr, format, 0.0f, IMAGE::COLOURSPACE_SRGB, other, GUCEF_NULL ) );
    ASSERT_TRUE( blocks == other && IMAGE::PSF_BGR == bgr.GetPixelStorageFormat() );
    IMAGE::CPixelMap floats( *picture );
    ASSERT_TRUE( floats.ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_FLOAT32 ) );
    ASSERT_TRUE( compressor.Compress( floats, format, 0.0f, IMAGE::COLOURSPACE_SRGB, other, GUCEF_NULL ) );
    ASSERT_TRUE( blocks == other && GUCEF::DATATYPE_LE_FLOAT32 == floats.GetPixelComponentDataType() );
}

/*-------------------------------------------------------------------------*/

/** Compresses one picture to one format on a thread of a pool */
class CCompressTask : public CORE::CTaskConsumer
{
    public:

    CCompressTask( IMAGE::CImageCompressor& compressor, const CORE::CString& format, const IMAGE::CPixelMap& picture, CORE::CDynamicBuffer& blocks )
        : CORE::CTaskConsumer()
        , m_compressor( compressor )
        , m_format( format )
        , m_picture( picture )
        , m_blocks( blocks )
    {
    }

    virtual ~CCompressTask() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "gucefIMAGE_TestApp.CompressTask"; }

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_compressor.Compress( m_picture, m_format, 0.5f, IMAGE::COLOURSPACE_SRGB, m_blocks, GUCEF_NULL );
        return true;
    }

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE {}

    private:

    CCompressTask( const CCompressTask& src );
    CCompressTask& operator=( const CCompressTask& src );

    private:

    IMAGE::CImageCompressor& m_compressor;
    CORE::CString m_format;
    const IMAGE::CPixelMap& m_picture;
    CORE::CDynamicBuffer& m_blocks;
};

typedef CORE::CTSharedPtr< CCompressTask, MT::CMutex > TCompressTaskPtr;

/*-------------------------------------------------------------------------*/

/** Compresses on four threads at the same time: every result is that of the compressor working alone */
void
TestConcurrentCompression( IMAGE::CImageCompressor& compressor, const CORE::CString& format )
{
    const UInt32 taskCount = 8;
    const CORE::CString poolName = "gucefIMAGE_TestApp.Compressors";
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( poolName );
    ASSERT_TRUE( !pool.IsNULL() );
    if ( pool.IsNULL() )
        return;
    pool->SetDesiredMinNrOfWorkerThreads( 4 );

    IMAGE::TPixelMapPtr pictures[ taskCount ];
    CORE::CDynamicBuffer alone[ taskCount ], together[ taskCount ];
    for ( UInt32 i=0; i<taskCount; ++i )
    {
        pictures[ i ] = MakePicture( 160 + i, 120, 0 == i % 2 );
        ASSERT_TRUE( compressor.Compress( *pictures[ i ], format, 0.5f, IMAGE::COLOURSPACE_SRGB, alone[ i ], GUCEF_NULL ) );
    }
    GUCEF::vector< CORE::CFutureResult > futures;
    for ( UInt32 i=0; i<taskCount; ++i )
        futures.push_back( pool->StartTaskWithConsumer( TCompressTaskPtr( GUCEF_NEW CCompressTask( compressor, format, *pictures[ i ], together[ i ] ) ) ) );
    for ( UInt32 i=0; i<taskCount; ++i )
    {
        futures[ i ].Await( 120000 );
        ASSERT_TRUE( futures[ i ].IsReady() );
    }
    // the tasks write to the buffers of this function
    ASSERT_TRUE( pool->WaitForAllTasksToFinish( 120000 ) );
    for ( UInt32 i=0; i<taskCount; ++i )
        ASSERT_TRUE( 0 != alone[ i ].GetDataSize() && alone[ i ] == together[ i ] );
    CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterThreadPool( poolName );
}

/*-------------------------------------------------------------------------*/

typedef CORE::Int32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TAstcDecompressLevel )( const char* format, CORE::Int32 isSrgb, const void* blocks, CORE::UInt32 blocksSize,
                                                                            CORE::UInt32 width, CORE::UInt32 height, CORE::UInt8* pixels ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/** The decoder function of the ASTC plugin; 'module' has to be unloaded after its use */
TAstcDecompressLevel
GetAstcDecoder( void*& module )
{
    const CORE::CString path = CORE::RelativePath( "$MODULEDIR$/imgcompresspluginASTCENC" );
    module = CORE::LoadModuleDynamicly( path + "_d" );
    if ( GUCEF_NULL == module )
        module = CORE::LoadModuleDynamicly( path );
    if ( GUCEF_NULL == module )
        return GUCEF_NULL;
    return (TAstcDecompressLevel) CORE::GetFunctionAddress( module, "imgcompresspluginASTCENC_DecompressLevel", 5 * sizeof( CORE::UInt32 ) + 2 * sizeof( void* ) ).funcPtr;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformImageCompressorPluginTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.ImageCompressorPlugins" );

    GUCEF_TESTFW_LONG_TESTCASE( "CompressorPlugins: squish encodes BC1, BC3, BC4 and BC5 that decode to the picture" )
    IMAGE::CImageCompressor* squish = LoadCompressorPlugin( "imgcompresspluginSQUISH", "squish" );
    if ( GUCEF_NULL == squish )
        GUCEF_TESTFW_SKIP( "the squish compressor plugin is not there" );
    try
    {
        const SFormatTest tests[] =
        {
            { "BC1", IMAGE::CBlockCompression::FORMAT_BC1, ChannelsRGB, 5.2, 3.5, 3.0 } ,
            { "BC3", IMAGE::CBlockCompression::FORMAT_BC3, ChannelsRGBA, 4.5, 3.1, 3.0 } ,
            { "BC4", IMAGE::CBlockCompression::FORMAT_BC4_UNORM, ChannelR, 2.2, 2.2, 1.0 } ,
            { "BC5", IMAGE::CBlockCompression::FORMAT_BC5_UNORM, ChannelR | ChannelG, 1.9, 1.9, 1.0 }
        };
        TestFormats( *squish, tests, sizeof( tests ) / sizeof( tests[ 0 ] ) );
        TestCompressorBehaviour( *squish, "BC1" );
        TestConcurrentCompression( *squish, "BC3" );

        // BC1 has one bit of alpha: below 128 a pixel is transparent, the others stay opaque and keep their colour
        IMAGE::TPixelMapPtr picture = MakePicture( 32, 32, true ), decoded;
        UInt8* pixels = static_cast< UInt8* >( picture->GetDataPtr() );
        for ( UInt32 i=0; i<32*32; ++i )
            pixels[ i * 4 + 3 ] = i % 32 + i / 32 < 30 ? 90 : 200;
        CORE::CDynamicBuffer blocks;
        CORE::CString problem;
        ASSERT_TRUE( squish->Compress( *picture, "BC1", 1.0f, IMAGE::COLOURSPACE_LINEAR, blocks, GUCEF_NULL ) );
        ASSERT_TRUE( IMAGE::CBlockCompression::DecodeLevel( IMAGE::CBlockCompression::FORMAT_BC1, blocks.GetConstBufferPtr(), blocks.GetDataSize(), 32, 32, decoded, problem ) );
        if ( !decoded.IsNULL() )
        {
            const UInt8* result = static_cast< const UInt8* >( decoded->GetDataPtr() );
            UInt32 wrongAlpha = 0, wrongColour = 0;
            for ( UInt32 i=0; i<32*32; ++i )
            {
                const bool isOpaque = pixels[ i * 4 + 3 ] >= 128;
                if ( result[ i * 4 + 3 ] != ( isOpaque ? 255 : 0 ) )
                    ++wrongAlpha;
                for ( UInt32 c=0; c<3 && isOpaque; ++c )
                    if ( fabs( (Float64) result[ i * 4 + c ] - pixels[ i * 4 + c ] ) > 40.0 )
                        ++wrongColour;
            }
            ASSERT_TRUE( 0 == wrongAlpha && 0 == wrongColour );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CompressorPlugins: bc7enc encodes BC7 that decodes to the picture, with and without alpha" )
    IMAGE::CImageCompressor* bc7enc = LoadCompressorPlugin( "imgcompresspluginBC7ENC", "bc7enc" );
    if ( GUCEF_NULL == bc7enc )
        GUCEF_TESTFW_SKIP( "the bc7enc compressor plugin is not there" );
    try
    {
        const IMAGE::CImageCompressor::TFormatVector formats = bc7enc->GetFormats();
        ASSERT_TRUE( 2 == formats.size() && "BC7" == formats[ 0 ] && "BC6H" == formats[ 1 ] );
        ASSERT_TRUE( bc7enc == IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( "BC7" ) );
        const SFormatTest withAlpha = { "BC7", IMAGE::CBlockCompression::FORMAT_BC7, ChannelsRGBA, 2.5, 2.4, 2.0 };
        TestFormat( *bc7enc, withAlpha );
        const SFormatTest withoutAlpha = { "BC7", IMAGE::CBlockCompression::FORMAT_BC7, ChannelsRGB, 2.5, 2.4, 2.0 };
        TestFormat( *bc7enc, withoutAlpha );
        TestCompressorBehaviour( *bc7enc, "BC7" );
        TestConcurrentCompression( *bc7enc, "BC7" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CompressorPlugins: bc7enc encodes BC6H that keeps the high dynamic range" )
    IMAGE::CImageCompressor* bc7enc = LoadCompressorPlugin( "imgcompresspluginBC7ENC", "bc7enc" );
    if ( GUCEF_NULL == bc7enc )
        GUCEF_TESTFW_SKIP( "the bc7enc compressor plugin is not there" );
    try
    {
        ASSERT_TRUE( bc7enc == IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( "BC6H" ) );
        const Float32 qualities[ 3 ] = { 0.0f, 0.6f, 1.0f };
        const Float64 maxErrors[ 3 ] = { 0.040, 0.040, 0.040 };
        for ( UInt32 q=0; q<3; ++q )
            for ( UInt32 s=0; s<PictureSizeCount; ++s )
                TestHdrFormat( *bc7enc, "BC6H", PictureSizes[ s ].width, PictureSizes[ s ].height, qualities[ q ], maxErrors[ q ], false );
        TestCompressorBehaviour( *bc7enc, "BC6H" );
        TestConcurrentCompression( *bc7enc, "BC6H" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CompressorPlugins: etcpak encodes ETC2 and EAC that decode to the picture" )
    IMAGE::CImageCompressor* etcpak = LoadCompressorPlugin( "imgcompresspluginETCPAK", "etcpak" );
    if ( GUCEF_NULL == etcpak )
        GUCEF_TESTFW_SKIP( "the etcpak compressor plugin is not there" );
    try
    {
        const SFormatTest tests[] =
        {
            { "ETC2_RGB", IMAGE::CBlockCompression::FORMAT_ETC2_RGB8, ChannelsRGB, 9.0, 8.2, 3.0 } ,
            { "ETC2_RGBA", IMAGE::CBlockCompression::FORMAT_ETC2_RGBA8, ChannelsRGBA, 7.8, 7.0, 3.0 } ,
            { "EAC_R11", IMAGE::CBlockCompression::FORMAT_EAC_R11_UNORM, ChannelR, 1.6, 1.6, 1.0 } ,
            { "EAC_RG11", IMAGE::CBlockCompression::FORMAT_EAC_RG11_UNORM, ChannelR | ChannelG, 1.5, 1.5, 1.0 }
        };
        TestFormats( *etcpak, tests, sizeof( tests ) / sizeof( tests[ 0 ] ) );
        TestCompressorBehaviour( *etcpak, "ETC2_RGB" );
        TestFlatColours( *etcpak, "ETC2_RGB", IMAGE::CBlockCompression::FORMAT_ETC2_RGB8, 2 );
        TestFlatColours( *etcpak, "ETC2_RGBA", IMAGE::CBlockCompression::FORMAT_ETC2_RGBA8, 2 );
        TestConcurrentCompression( *etcpak, "ETC2_RGBA" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "CompressorPlugins: astcenc encodes all 2D ASTC block sizes that its decoder turns back into the picture" )
    IMAGE::CImageCompressor* astcenc = LoadCompressorPlugin( "imgcompresspluginASTCENC", "astcenc" );
    if ( GUCEF_NULL == astcenc )
        GUCEF_TESTFW_SKIP( "the astcenc compressor plugin is not there" );
    try
    {
        void* module = GUCEF_NULL;
        TAstcDecompressLevel decompress = GetAstcDecoder( module );
        ASSERT_TRUE( GUCEF_NULL != decompress );

        const IMAGE::CImageCompressor::TFormatVector formats = astcenc->GetFormats();
        ASSERT_TRUE( 28 == formats.size() );
        for ( UInt32 f=14; f<(UInt32)formats.size(); ++f )
        {
            ASSERT_TRUE( formats[ f ] == formats[ f - 14 ] + "_HDR" );
            const CORE::CString blockSize = formats[ f ].CutChars( 5, true );
            const UInt32 blockArea = CORE::StringToUInt32( blockSize.SubstrToChar( 'x', true ) ) * CORE::StringToUInt32( blockSize.SubstrToChar( 'x', false ).SubstrToChar( '_', true ) );
            TestHdrFormat( *astcenc, formats[ f ], 64, 48, 0.6f, 0.02 + 0.0012 * blockArea, true );
            TestHdrFormat( *astcenc, formats[ f ], 5, 9, 0.1f, 0.05 + 0.0012 * blockArea, true );
        }
        for ( UInt32 f=0; f<14 && f<(UInt32)formats.size() && GUCEF_NULL != decompress; ++f )
        {
            // the name tells the size of the block
            const CORE::CString blockSize = formats[ f ].CutChars( 5, true );
            const UInt32 blockWidth = CORE::StringToUInt32( blockSize.SubstrToChar( 'x', true ) );
            const UInt32 blockHeight = CORE::StringToUInt32( blockSize.SubstrToChar( 'x', false ) );
            ASSERT_TRUE( 0 == formats[ f ].HasSubstr( "ASTC_" ) && blockWidth >= 4 && blockWidth <= 12 && blockHeight >= 4 && blockHeight <= 12 );
            ASSERT_TRUE( astcenc == IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( formats[ f ] ) );
            if ( 0 == blockWidth || 0 == blockHeight )
                continue;

            for ( UInt32 s=0; s<PictureSizeCount; ++s )
            {
                const UInt32 width = PictureSizes[ s ].width, height = PictureSizes[ s ].height;
                for ( UInt32 v=0; v<4; ++v )
                {
                    const bool opaque = 0 != ( v & 1 ), isSrgb = 0 != ( v & 2 );
                    const Float32 quality = 0 == s ? 0.6f : 0.1f;
                    IMAGE::TPixelMapPtr picture = MakePicture( width, height, opaque );
                    CORE::CDynamicBuffer blocks;
                    ASSERT_TRUE( astcenc->Compress( *picture, formats[ f ], quality, isSrgb ? IMAGE::COLOURSPACE_SRGB : IMAGE::COLOURSPACE_LINEAR, blocks, GUCEF_NULL ) );
                    const UInt32 levelSize = ( ( width + blockWidth - 1 ) / blockWidth ) * ( ( height + blockHeight - 1 ) / blockHeight ) * 16;
                    ASSERT_TRUE( levelSize == blocks.GetDataSize() );

                    IMAGE::CPixelMap decoded( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
                    ASSERT_TRUE( 0 != decompress( formats[ f ].C_String(), isSrgb ? 1 : 0, blocks.GetConstBufferPtr(), blocks.GetDataSize(), width, height, static_cast< UInt8* >( decoded.GetDataPtr() ) ) );
                    const Float64 error = GetError( *picture, decoded, ChannelsRGBA );
                    // from 8 bits per pixel for 4x4 to 0.89 for 12x12
                    const Float64 maxError = 1.6 + 0.045 * blockWidth * blockHeight;
                    if ( 0 == s || error > maxError )
                    {
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "astcenc " << formats[ f ] << " " << width << "x" << height << ( isSrgb ? " srgb" : " linear" ) << ( opaque ? " opaque" : " alpha" ) <<
                                                          " quality " << quality << ": error " << error );
                    }
                    ASSERT_TRUE( error <= maxError );
                }
            }
        }

        // the decoder refuses what it cannot decode
        if ( GUCEF_NULL != decompress )
        {
            UInt8 block[ 16 ], pixels[ 5 * 4 * 4 ];
            memset( block, 0, sizeof( block ) );
            ASSERT_TRUE( 0 == decompress( "ASTC_4x4", 0, block, 16, 5, 4, pixels ) );
            ASSERT_TRUE( 0 == decompress( "BC7", 0, block, 16, 4, 4, pixels ) );
            ASSERT_TRUE( 0 == decompress( "ASTC_4x4_HDR", 0, block, 16, 4, 4, pixels ) );
            ASSERT_TRUE( 0 == decompress( "ASTC_4x4", 0, block, 16, 0, 4, pixels ) );
        }
        CORE::UnloadModuleDynamicly( module );

        TestCompressorBehaviour( *astcenc, "ASTC_6x6" );
        TestConcurrentCompression( *astcenc, "ASTC_6x6" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_PERF_TESTCASE( "CompressorPlugins: The speed of the encoders on one thread" )
    try
    {
        const char* const formats[] = { "BC1", "BC3", "BC5", "BC7", "BC6H", "ETC2_RGB", "ETC2_RGBA", "EAC_RG11", "ASTC_4x4", "ASTC_6x6", "ASTC_8x8", "ASTC_6x6_HDR" };
        IMAGE::TPixelMapPtr picture = MakePicture( 512, 512, false );
        for ( UInt32 f=0; f<sizeof( formats ) / sizeof( formats[ 0 ] ); ++f )
        {
            IMAGE::CImageCompressor* compressor = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( formats[ f ] );
            if ( GUCEF_NULL == compressor )
                continue;
            const Float32 qualities[] = { 0.1f, 0.6f, 0.98f };
            for ( UInt32 q=0; q<3; ++q )
            {
                CORE::CDynamicBuffer blocks;
                const UInt64 start = MT::PrecisionTickCount();
                ASSERT_TRUE( compressor->Compress( *picture, formats[ f ], qualities[ q ], IMAGE::COLOURSPACE_SRGB, blocks, GUCEF_NULL ) );
                const Float64 milliseconds = (Float64) ( MT::PrecisionTickCount() - start ) * 1000.0 / (Float64) MT::PrecisionTimerResolution();
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Compressor speed: " << formats[ f ] << " quality " << qualities[ q ] << ": " << milliseconds << " ms for 512 x 512 pixels" );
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
