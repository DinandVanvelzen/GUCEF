/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include "OgreRoot.h"
#include "OgreCodec.h"
#include "OgreImage2.h"
#include "OgreImageCodec2.h"
#include "OgreDataStream.h"
#include "OgreException.h"
#include "OgrePixelFormatGpuUtils.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H
#include "OgreNextCodec_GucefIMAGE_CGucefImageNextConverter.h"
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H
#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H ? */

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H
#include "OgreNextCodec_GucefIMAGE_CGucefImageOgreNextCodec.h"
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H
#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTCODEC_H ? */

#include "TestOgreNextSupport.h"
#include "TestImageCodec2.h"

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

const CORE::CString ImageCodecPluginGroup = "ogrenextimagecodectests";

/** The test image codecs expect this in front of their data */
const char TestMagic[ 4 ] = { 'O', 'G', 'T', '2' };

/** The value of a channel of a pixel in the test images: it differs for every face, level, position and channel */
UInt8
PixelValue( UInt32 face, UInt32 level, UInt32 x, UInt32 y, UInt32 channel )
{
    return (UInt8) ( face * 37 + level * 11 + x * 5 + y * 3 + channel * 7 + 1 );
}

/*-------------------------------------------------------------------------*/

/** A pixel map of 8 bit channels filled with the test values, the channels in the order of the memory */
IMAGE::TPixelMapPtr
MakeBytePixelMap( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format, UInt32 face, UInt32 level )
{GUCEF_TRACE;

    const UInt32 channels = IMAGE::CPixelMap::GetChannelCountForFormat( format );
    GUCEF::vector< UInt8 > data( (size_t) width * height * channels );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
            for ( UInt32 c=0; c<channels; ++c )
                data[ ( (size_t) y * width + x ) * channels + c ] = PixelValue( face, level, x, y, c );
    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &data[ 0 ], width, height, format, DATATYPE_UINT8 ) );
}

/*-------------------------------------------------------------------------*/

/** The 16 bit value of a channel of a pixel of the 16 bit test images */
UInt16
ShortValue( UInt32 x, UInt32 y, UInt32 channel )
{
    return (UInt16) ( 1000 + ( y * 7 + x * 3 + channel ) * 257 );
}

/** The floating point value of a channel of a pixel of the floating point test images */
Float32
FloatValue( UInt32 x, UInt32 y, UInt32 channel )
{
    return 0.25f * (Float32) ( y * 7 + x * 3 + channel );
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
MakeShortPixelMap( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format )
{GUCEF_TRACE;

    const UInt32 channels = IMAGE::CPixelMap::GetChannelCountForFormat( format );
    GUCEF::vector< UInt16 > data( (size_t) width * height * channels );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
            for ( UInt32 c=0; c<channels; ++c )
                data[ ( (size_t) y * width + x ) * channels + c ] = ShortValue( x, y, c );
    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &data[ 0 ], width, height, format, DATATYPE_LE_UINT16 ) );
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
MakeFloatPixelMap( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format )
{GUCEF_TRACE;

    const UInt32 channels = IMAGE::CPixelMap::GetChannelCountForFormat( format );
    GUCEF::vector< Float32 > data( (size_t) width * height * channels );
    for ( UInt32 y=0; y<height; ++y )
        for ( UInt32 x=0; x<width; ++x )
            for ( UInt32 c=0; c<channels; ++c )
                data[ ( (size_t) y * width + x ) * channels + c ] = FloatValue( x, y, c );
    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &data[ 0 ], width, height, format, DATATYPE_LE_FLOAT32 ) );
}

/*-------------------------------------------------------------------------*/

/** A chain of levels, each half the size of the one before */
IMAGE::CImage::TMipMapList
MakeMipChain( UInt32 width, UInt32 height, UInt32 levels, IMAGE::TPixelStorageFormat format, UInt32 face )
{GUCEF_TRACE;

    IMAGE::CImage::TMipMapList chain;
    for ( UInt32 level=0; level<levels; ++level )
    {
        const UInt32 w = ( width >> level ) > 0 ? ( width >> level ) : 1;
        const UInt32 h = ( height >> level ) > 0 ? ( height >> level ) : 1;
        chain.push_back( MakeBytePixelMap( w, h, format, face, level ) );
    }
    return chain;
}

/*-------------------------------------------------------------------------*/

/**
 *  One image of the test codecs: the name of the codec it is registered under, and what it decodes into. A struct
 *  because the rows of the table below are set up with aggregate initialisation
 */
struct STestImage
{
    const char* name;
    IMAGE::TPixelStorageFormat storageFormat;
    UInt32 width;
    UInt32 height;
    Ogre::PixelFormatGpu expectedFormat;
    UInt32 expectedBytesPerPixel;
    UInt32 expectedBytesPerRow;
};

/** The table of the conversion, the rows are 8 bit images */
const STestImage ByteImages[] =
{
    { "ogtrgba",  IMAGE::PSF_RGBA,                          5, 3, Ogre::PFG_RGBA8_UNORM, 4, 20 },
    { "ogtbgra",  IMAGE::PSF_BGRA,                          3, 2, Ogre::PFG_BGRA8_UNORM, 4, 12 },
    { "ogtrgb",   IMAGE::PSF_RGB,                           5, 2, Ogre::PFG_RGBA8_UNORM, 4, 20 },
    { "ogtbgr",   IMAGE::PSF_BGR,                           3, 4, Ogre::PFG_BGRA8_UNORM, 4, 12 },
    { "ogtgray",  IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE,      6, 2, Ogre::PFG_R8_UNORM,    1, 8 },
    { "ogtlum",   IMAGE::PSF_SINGLE_CHANNEL_STD_LUMINANCE,  5, 2, Ogre::PFG_R8_UNORM,    1, 8 },
    { "ogtred",   IMAGE::PSF_SINGLE_CHANNEL_RED,            3, 3, Ogre::PFG_R8_UNORM,    1, 4 },
    { "ogtalpha", IMAGE::PSF_SINGLE_CHANNEL_ALPHA,          5, 2, Ogre::PFG_A8_UNORM,    1, 8 },
    { GUCEF_NULL, IMAGE::PSF_UNKNOWN,                       0, 0, Ogre::PFG_UNKNOWN,     0, 0 }
};

/*-------------------------------------------------------------------------*/

/**
 *  A codec in the image codec registry of gucefIMAGE, in the form an image plugin has: it decodes by the name it is
 *  registered under into one of the test images. The data must begin with the magic that the stream is checked with
 */
class CTestImageCodec : public IMAGE::CIImageCodec
{
    public:

    explicit CTestImageCodec( const CORE::CString& type ) : IMAGE::CIImageCodec(), m_type( type ) {}
    virtual ~CTestImageCodec() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Encode( const IMAGE::CImage& inputImage, CORE::CIOAccess& encodedOutput ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput, CORE::CValueList& metaData ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Encode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Decode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual UInt32 GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_CODEC_CAPABILITY_DECODE; }
    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_type; }
    virtual CORE::CString GetFamilyName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "ImageCodec"; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CTestImageCodec( m_type ); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRENEXT::TEST::CTestImageCodec";
        return classTypeName;
    }

    virtual bool Decode( CORE::CIOAccess& encodedInput, IMAGE::CImage& outputImage ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // the data is read from where it is: the adapter has to hand it over at the start
        char magic[ 4 ];
        if ( 4 != encodedInput.Read( magic, 1, 4 ) || 0 != memcmp( magic, TestMagic, 4 ) )
            return false;

        if ( "ogtfail" == m_type )
            return false;

        for ( int i=0; GUCEF_NULL != ByteImages[ i ].name; ++i )
        {
            if ( m_type == ByteImages[ i ].name )
            {
                outputImage.Assign( MakeBytePixelMap( ByteImages[ i ].width, ByteImages[ i ].height, ByteImages[ i ].storageFormat, 0, 0 ) );
                return true;
            }
        }

        if ( "ogtmips" == m_type )
            outputImage.Assign( MakeMipChain( 8, 4, 4, IMAGE::PSF_RGBA, 0 ) );
        else
        if ( "ogtmipsrgb" == m_type )
            outputImage.Assign( MakeMipChain( 6, 3, 3, IMAGE::PSF_RGB, 0 ) );
        else
        if ( "ogtbadmips" == m_type )
        {
            // the third level is not half of the second
            IMAGE::CImage::TMipMapList chain = MakeMipChain( 8, 8, 2, IMAGE::PSF_RGBA, 0 );
            chain.push_back( MakeBytePixelMap( 3, 3, IMAGE::PSF_RGBA, 0, 2 ) );
            outputImage.Assign( chain );
        }
        else
        if ( "ogtcube" == m_type )
        {
            IMAGE::CImage::TFrameList faces;
            for ( UInt32 face=0; face<6; ++face )
                faces.push_back( MakeMipChain( 4, 4, 3, IMAGE::PSF_RGBA, face ) );
            outputImage.Assign( faces );
        }
        else
        if ( "ogtcubergb" == m_type )
        {
            IMAGE::CImage::TFrameList faces;
            for ( UInt32 face=0; face<6; ++face )
                faces.push_back( MakeMipChain( 3, 3, 2, IMAGE::PSF_RGB, face ) );
            outputImage.Assign( faces );
        }
        else
        if ( "ogtthree" == m_type || "ogtanim" == m_type )
        {
            IMAGE::CImage::TFrameList frames;
            const UInt32 count = "ogtanim" == m_type ? 6 : 3;
            for ( UInt32 frame=0; frame<count; ++frame )
                frames.push_back( MakeMipChain( 4, 4, 1, IMAGE::PSF_RGBA, frame ) );
            outputImage.Assign( frames );
            if ( "ogtanim" == m_type )
            {
                for ( UInt32 frame=0; frame<count; ++frame )
                    outputImage.SetFrameDurationInMs( frame, 40 );
            }
        }
        else
        if ( "ogtmixed" == m_type )
        {
            // the format of the first level is the one for all
            IMAGE::CImage::TMipMapList chain;
            chain.push_back( MakeBytePixelMap( 4, 4, IMAGE::PSF_RGB, 0, 0 ) );
            chain.push_back( MakeBytePixelMap( 2, 2, IMAGE::PSF_RGBA, 0, 1 ) );
            outputImage.Assign( chain );
        }
        else
        if ( "ogtrgb16" == m_type )
            outputImage.Assign( MakeShortPixelMap( 3, 2, IMAGE::PSF_RGB ) );
        else
        if ( "ogtrgba16" == m_type )
            outputImage.Assign( MakeShortPixelMap( 3, 2, IMAGE::PSF_RGBA ) );
        else
        if ( "ogtgray16" == m_type )
            outputImage.Assign( MakeShortPixelMap( 3, 2, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE ) );
        else
        if ( "ogtrgbf" == m_type )
            outputImage.Assign( MakeFloatPixelMap( 3, 2, IMAGE::PSF_RGB ) );
        else
        if ( "ogtrgbaf" == m_type )
            outputImage.Assign( MakeFloatPixelMap( 3, 2, IMAGE::PSF_RGBA ) );
        else
        if ( "ogtredf" == m_type )
            outputImage.Assign( MakeFloatPixelMap( 3, 2, IMAGE::PSF_SINGLE_CHANNEL_RED ) );
        else
        if ( "ogtpal" == m_type )
            outputImage.Assign( MakeBytePixelMap( 4, 4, IMAGE::PSF_PALETTE_INDICES, 0, 0 ) );
        else
        if ( "ogtgreen" == m_type )
            outputImage.Assign( MakeBytePixelMap( 4, 2, IMAGE::PSF_SINGLE_CHANNEL_GREEN, 0, 0 ) );
        else
            return false;
        return true;
    }

    private:

    CORE::CString m_type;
};

typedef CORE::CTSharedPtr< CTestImageCodec, MT::CMutex > TTestImageCodecPtr;

/*-------------------------------------------------------------------------*/

const char* const TestCodecNames[] = { "ogtrgba", "ogtbgra", "ogtrgb", "ogtbgr", "ogtgray", "ogtlum", "ogtred", "ogtalpha",
                                       "ogtmips", "ogtmipsrgb", "ogtbadmips", "ogtcube", "ogtcubergb", "ogtthree", "ogtanim", "ogtmixed",
                                       "ogtrgb16", "ogtrgba16", "ogtgray16", "ogtrgbf", "ogtrgbaf", "ogtredf",
                                       "ogtpal", "ogtgreen", "ogtfail", GUCEF_NULL };

/** Puts the codecs of the test in the image codec registry of gucefIMAGE, as an image plugin would */
void
RegisterTestCodecs( void )
{GUCEF_TRACE;

    IMAGE::CImageCodecRegistry& registry = IMAGE::CImageGlobal::Instance()->GetImageCodecRegistry();
    for ( int i=0; GUCEF_NULL != TestCodecNames[ i ]; ++i )
    {
        TTestImageCodecPtr codec( GUCEF_NEW CTestImageCodec( TestCodecNames[ i ] ) );
        registry.TryRegister( TestCodecNames[ i ], codec );
    }
}

/*-------------------------------------------------------------------------*/

void
UnregisterTestCodecs( void )
{GUCEF_TRACE;

    IMAGE::CImageCodecRegistry& registry = IMAGE::CImageGlobal::Instance()->GetImageCodecRegistry();
    for ( int i=0; GUCEF_NULL != TestCodecNames[ i ]; ++i )
    {
        if ( registry.IsRegistered( TestCodecNames[ i ] ) )
            registry.Unregister( TestCodecNames[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

/** A stream of the test data, which is not at its start when it is handed over: the codec has to go to the start */
Ogre::DataStreamPtr
MakeTestStream( const char* extension )
{GUCEF_TRACE;

    Ogre::MemoryDataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( Ogre::String( "test." ) + extension, (size_t) 64 ) );
    memset( stream->getPtr(), 0, 64 );
    memcpy( stream->getPtr(), TestMagic, 4 );
    stream->seek( 17 );
    return stream;
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether the slice and level of the image hold the test pixels of the 8 bit test image of the source slice and level:
 *  'sourceChannels' channels with the test values, then the channels that the format adds (alpha, 255), 'channels' in all
 */
bool
HasTestPixels( const Ogre::Image2& image, UInt32 slice, UInt32 level, UInt32 sourceChannels, UInt32 channels, UInt32 sourceFace, UInt32 sourceLevel )
{GUCEF_TRACE;

    const Ogre::TextureBox box = image.getData( (Ogre::uint8) level );
    if ( box.bytesPerPixel != channels )
        return false;
    for ( UInt32 y=0; y<box.height; ++y )
    {
        for ( UInt32 x=0; x<box.width; ++x )
        {
            const UInt8* pixel = static_cast< const UInt8* >( box.at( x, y, slice ) );
            for ( UInt32 c=0; c<channels; ++c )
            {
                const UInt8 expected = c < sourceChannels ? PixelValue( sourceFace, sourceLevel, x, y, c ) : (UInt8) 255;
                if ( pixel[ c ] != expected )
                    return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Throws( const char* extension )
{GUCEF_TRACE;

    try
    {
        Ogre::Image2 image;
        Ogre::DataStreamPtr stream = MakeTestStream( extension );
        image.load( stream, extension );
    }
    catch ( const Ogre::Exception& )
    {
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Loads the test stream of the extension into the image */
void
LoadTestImage( Ogre::Image2& image, const char* extension )
{GUCEF_TRACE;

    Ogre::DataStreamPtr stream = MakeTestStream( extension );
    image.load( stream, extension );
}

/*-------------------------------------------------------------------------*/

/** Loads the codec plugin through the bootstrap configuration, as an application does */
bool
LoadCodecPlugin( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", ImageCodecPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextCodec_GucefIMAGE", "OgreNextPlugin", false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

void
UnloadCodecPlugin( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( ImageCodecPluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( ImageCodecPluginGroup );
    PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

/** Has the codec plugin loaded and the test codecs registered for the life of the scope, also when a test case throws */
class CCodecPluginScope
{
    public:

    /** Loads the plugin, and registers the test codecs in gucefIMAGE when asked to */
    explicit CCodecPluginScope( bool registerTestCodecs )
        : m_isLoaded( LoadCodecPlugin() )
    {
        if ( registerTestCodecs )
            RegisterTestCodecs();
    }

    ~CCodecPluginScope()
    {GUCEF_TRACE;

        Unload();
        UnregisterTestCodecs();
    }

    bool IsLoaded( void ) const { return m_isLoaded; }

    /** Takes the plugin out, with the support library */
    void Unload( void )
    {GUCEF_TRACE;

        if ( m_isLoaded )
            UnloadCodecPlugin();
        m_isLoaded = false;
    }

    private:

    CCodecPluginScope( const CCodecPluginScope& src );              /**< not implemented */
    CCodecPluginScope& operator=( const CCodecPluginScope& src );   /**< not implemented */

    bool m_isLoaded;
};

} // anonymous namespace

/*-------------------------------------------------------------------------*/

static void
TestRegistration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Image codec plugin: OgreNext has a codec for every extension of gucefIMAGE while the plugin is loaded, follows gucefIMAGE, and keeps its own codecs for the formats that go to the GPU" )
        try
        {
            ASSERT_FALSE( Ogre::Codec::isCodecRegistered( "ogtrgba" ) );
            CCodecPluginScope plugin( false );
            ASSERT_TRUE( plugin.IsLoaded() );
            ASSERT_TRUE( 1 == Ogre::Root::getSingleton().getInstalledPlugins().size() );

            // the codecs of an image plugin that registers later
            RegisterTestCodecs();
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "ogtrgba" ) );
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "ogtcube" ) );
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "ogtfail" ) );
            Ogre::Codec* codec = Ogre::Codec::getCodec( "ogtrgba" );
            ASSERT_TRUE( GUCEF_NULL != codec && "ogtrgba" == codec->getType() && "ImageCodec2" == codec->getDataType() );

            // the formats that are uploaded to the GPU as they are stay with OgreNext
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "dds" ) );
            const char* ownFormats[] = { "dds", "pkm", "ktx", "ktx2", "astc", "pvr", GUCEF_NULL };
            for ( int i=0; GUCEF_NULL != ownFormats[ i ]; ++i )
            {
                if ( Ogre::Codec::isCodecRegistered( ownFormats[ i ] ) )
                {
                    const Ogre::Codec* ownCodec = Ogre::Codec::getCodec( ownFormats[ i ] );
                    ASSERT_TRUE( GUCEF_NULL == dynamic_cast< const PLUGINGLUE::OGRENEXT::CGucefImageOgreNextCodec* >( ownCodec ) );
                }
            }

            // and they go when the codec of gucefIMAGE does
            UnregisterTestCodecs();
            ASSERT_FALSE( Ogre::Codec::isCodecRegistered( "ogtrgba" ) );
            ASSERT_FALSE( Ogre::Codec::isCodecRegistered( "ogtcube" ) );
            RegisterTestCodecs();
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "ogtrgba" ) );

            // the plugin out takes its codecs out, the ones of gucefIMAGE stay in gucefIMAGE
            plugin.Unload();
            ASSERT_FALSE( Ogre::Codec::isCodecRegistered( "ogtrgba" ) );
            ASSERT_FALSE( Ogre::Codec::isCodecRegistered( "ogtcube" ) );
            ASSERT_TRUE( IMAGE::CImageGlobal::Instance()->GetImageCodecRegistry().IsRegistered( "ogtrgba" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestFormatTable( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Image codec converter: every row of the table maps to its pixel format of the GPU, with the expansion of three channel data marked, and the formats that can be encoded map back" )
        try
        {
            typedef PLUGINGLUE::OGRENEXT::CGucefImageNextConverter TConverter;

            // this is a table set up with aggregate initialisation; the last column is whether the row expands to four channels
            struct SRow
            {
                IMAGE::TPixelStorageFormat storage;
                TBuildinDataType dataType;
                Ogre::PixelFormatGpu expected;
                bool expands;
            };
            const SRow rows[] =
            {
                { IMAGE::PSF_RGBA,                         DATATYPE_UINT8,       Ogre::PFG_RGBA8_UNORM,   false },
                { IMAGE::PSF_BGRA,                         DATATYPE_UINT8,       Ogre::PFG_BGRA8_UNORM,   false },
                { IMAGE::PSF_RGB,                          DATATYPE_UINT8,       Ogre::PFG_RGBA8_UNORM,   true },
                { IMAGE::PSF_BGR,                          DATATYPE_UINT8,       Ogre::PFG_BGRA8_UNORM,   true },
                { IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE,     DATATYPE_UINT8,       Ogre::PFG_R8_UNORM,      false },
                { IMAGE::PSF_SINGLE_CHANNEL_STD_LUMINANCE, DATATYPE_UINT8,       Ogre::PFG_R8_UNORM,      false },
                { IMAGE::PSF_SINGLE_CHANNEL_RED,           DATATYPE_UINT8,       Ogre::PFG_R8_UNORM,      false },
                { IMAGE::PSF_SINGLE_CHANNEL_ALPHA,         DATATYPE_UINT8,       Ogre::PFG_A8_UNORM,      false },
                { IMAGE::PSF_LUMINANCE_ALPHA,              DATATYPE_UINT8,       Ogre::PFG_RG8_UNORM,     false },
                { IMAGE::PSF_RGB,                          DATATYPE_LE_UINT16,   Ogre::PFG_RGBA16_UNORM,  true },
                { IMAGE::PSF_RGBA,                         DATATYPE_LE_UINT16,   Ogre::PFG_RGBA16_UNORM,  false },
                { IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE,     DATATYPE_LE_UINT16,   Ogre::PFG_R16_UNORM,     false },
                { IMAGE::PSF_SINGLE_CHANNEL_STD_LUMINANCE, DATATYPE_LE_UINT16,   Ogre::PFG_R16_UNORM,     false },
                { IMAGE::PSF_RGB,                          DATATYPE_LE_FLOAT32,  Ogre::PFG_RGBA32_FLOAT,  true },
                { IMAGE::PSF_RGBA,                         DATATYPE_LE_FLOAT32,  Ogre::PFG_RGBA32_FLOAT,  false },
                { IMAGE::PSF_SINGLE_CHANNEL_RED,           DATATYPE_LE_FLOAT32,  Ogre::PFG_R32_FLOAT,     false },
                { IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE,     DATATYPE_LE_FLOAT32,  Ogre::PFG_R32_FLOAT,     false },
                { IMAGE::PSF_SINGLE_CHANNEL_STD_LUMINANCE, DATATYPE_LE_FLOAT32,  Ogre::PFG_R32_FLOAT,     false },
                // no pixel format of the GPU: the converter makes 8 bit RGBA of these first
                { IMAGE::PSF_PALETTE_INDICES,              DATATYPE_UINT8,       Ogre::PFG_UNKNOWN,       false },
                { IMAGE::PSF_SINGLE_CHANNEL_GREEN,         DATATYPE_UINT8,       Ogre::PFG_UNKNOWN,       false },
                { IMAGE::PSF_RGBA,                         DATATYPE_INT8,        Ogre::PFG_UNKNOWN,       false },
                { IMAGE::PSF_LUMINANCE_ALPHA,              DATATYPE_LE_FLOAT32,  Ogre::PFG_UNKNOWN,       false }
            };
            for ( size_t i=0; i<sizeof( rows ) / sizeof( rows[ 0 ] ); ++i )
            {
                bool isExpanded = !rows[ i ].expands;
                ASSERT_TRUE( rows[ i ].expected == TConverter::ToPixelFormatGpu( rows[ i ].storage, rows[ i ].dataType, isExpanded ) );
                ASSERT_TRUE( rows[ i ].expands == isExpanded );
            }

            // the way back: the byte formats, and the sRGB variants as their linear data
            IMAGE::TPixelStorageFormat storage = IMAGE::PSF_UNKNOWN;
            TBuildinDataType dataType = DATATYPE_INT8;
            ASSERT_TRUE( TConverter::FromPixelFormatGpu( Ogre::PFG_RGBA8_UNORM, storage, dataType ) && IMAGE::PSF_RGBA == storage && DATATYPE_UINT8 == dataType );
            ASSERT_TRUE( TConverter::FromPixelFormatGpu( Ogre::PFG_BGRA8_UNORM_SRGB, storage, dataType ) && IMAGE::PSF_BGRA == storage );
            ASSERT_TRUE( TConverter::FromPixelFormatGpu( Ogre::PFG_R8_UNORM, storage, dataType ) && IMAGE::PSF_SINGLE_CHANNEL_RED == storage );
            ASSERT_TRUE( TConverter::FromPixelFormatGpu( Ogre::PFG_A8_UNORM, storage, dataType ) && IMAGE::PSF_SINGLE_CHANNEL_ALPHA == storage );
            ASSERT_TRUE( TConverter::FromPixelFormatGpu( Ogre::PFG_RG8_UNORM, storage, dataType ) && IMAGE::PSF_LUMINANCE_ALPHA == storage );
            ASSERT_FALSE( TConverter::FromPixelFormatGpu( Ogre::PFG_RGBA32_FLOAT, storage, dataType ) );
            ASSERT_FALSE( TConverter::FromPixelFormatGpu( Ogre::PFG_BC1_UNORM, storage, dataType ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestByteFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Image codec plugin: 8 bit images decode into the pixel format of the GPU of the conversion table, with three channels expanded to four with alpha 255, rows aligned to four bytes and every pixel where it belongs" )
        try
        {
            CCodecPluginScope plugin( true );
            ASSERT_TRUE( plugin.IsLoaded() );

            for ( int i=0; GUCEF_NULL != ByteImages[ i ].name; ++i )
            {
                const STestImage& row = ByteImages[ i ];
                Ogre::Image2 image;
                LoadTestImage( image, row.name );
                ASSERT_TRUE( row.width == image.getWidth() && row.height == image.getHeight() && 1 == image.getDepthOrSlices() );
                ASSERT_TRUE( row.expectedFormat == image.getPixelFormat() );
                ASSERT_TRUE( Ogre::TextureTypes::Type2D == image.getTextureType() && 1 == image.getNumMipmaps() );

                const Ogre::TextureBox box = image.getData( 0 );
                ASSERT_TRUE( row.expectedBytesPerPixel == box.bytesPerPixel );
                ASSERT_TRUE( row.expectedBytesPerRow == box.bytesPerRow );
                ASSERT_TRUE( (size_t) row.expectedBytesPerRow * row.height == box.bytesPerImage );
                // the buffer is the pixels with the rows aligned, not more
                ASSERT_TRUE( (size_t) row.expectedBytesPerRow * row.height == image.getSizeBytes() );

                const UInt32 sourceChannels = IMAGE::CPixelMap::GetChannelCountForFormat( row.storageFormat );
                ASSERT_TRUE( HasTestPixels( image, 0, 0, sourceChannels, row.expectedBytesPerPixel, 0, 0 ) );
            }

            // the case of the extension does not matter
            Ogre::Image2 image;
            Ogre::DataStreamPtr stream = MakeTestStream( "ogtrgba" );
            image.load( stream, "OgtRgba" );
            ASSERT_TRUE( 5 == image.getWidth() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestWideFormats( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Image codec plugin: 16 bit and floating point images keep their type, three channels are expanded to four with the maximum alpha" )
        try
        {
            CCodecPluginScope plugin( true );
            ASSERT_TRUE( plugin.IsLoaded() );

            // 16 bit: RGB expanded to RGBA, RGBA kept, one channel as R16
            {
                Ogre::Image2 image;
                LoadTestImage( image, "ogtrgb16" );
                ASSERT_TRUE( Ogre::PFG_RGBA16_UNORM == image.getPixelFormat() && 3 == image.getWidth() && 2 == image.getHeight() );
                const Ogre::TextureBox box = image.getData( 0 );
                ASSERT_TRUE( 8 == box.bytesPerPixel && 24 == box.bytesPerRow );
                for ( UInt32 y=0; y<2; ++y )
                {
                    for ( UInt32 x=0; x<3; ++x )
                    {
                        const UInt16* pixel = static_cast< const UInt16* >( box.at( x, y, 0 ) );
                        ASSERT_TRUE( ShortValue( x, y, 0 ) == pixel[ 0 ] && ShortValue( x, y, 1 ) == pixel[ 1 ] && ShortValue( x, y, 2 ) == pixel[ 2 ] );
                        ASSERT_TRUE( 0xFFFF == pixel[ 3 ] );
                    }
                }
            }
            {
                Ogre::Image2 image;
                LoadTestImage( image, "ogtrgba16" );
                ASSERT_TRUE( Ogre::PFG_RGBA16_UNORM == image.getPixelFormat() );
                const Ogre::TextureBox box = image.getData( 0 );
                const UInt16* pixel = static_cast< const UInt16* >( box.at( 2, 1, 0 ) );
                ASSERT_TRUE( ShortValue( 2, 1, 0 ) == pixel[ 0 ] && ShortValue( 2, 1, 3 ) == pixel[ 3 ] );
            }
            {
                Ogre::Image2 image;
                LoadTestImage( image, "ogtgray16" );
                ASSERT_TRUE( Ogre::PFG_R16_UNORM == image.getPixelFormat() );
                const Ogre::TextureBox box = image.getData( 0 );
                ASSERT_TRUE( 2 == box.bytesPerPixel && 8 == box.bytesPerRow );
                ASSERT_TRUE( ShortValue( 1, 1, 0 ) == *static_cast< const UInt16* >( box.at( 1, 1, 0 ) ) );
            }

            // floating point: RGB expanded to RGBA with alpha 1.0
            {
                Ogre::Image2 image;
                LoadTestImage( image, "ogtrgbf" );
                ASSERT_TRUE( Ogre::PFG_RGBA32_FLOAT == image.getPixelFormat() );
                const Ogre::TextureBox box = image.getData( 0 );
                ASSERT_TRUE( 16 == box.bytesPerPixel );
                for ( UInt32 y=0; y<2; ++y )
                {
                    for ( UInt32 x=0; x<3; ++x )
                    {
                        const Float32* pixel = static_cast< const Float32* >( box.at( x, y, 0 ) );
                        ASSERT_TRUE( FloatValue( x, y, 0 ) == pixel[ 0 ] && FloatValue( x, y, 1 ) == pixel[ 1 ] && FloatValue( x, y, 2 ) == pixel[ 2 ] );
                        ASSERT_TRUE( 1.0f == pixel[ 3 ] );
                    }
                }
            }
            {
                Ogre::Image2 image;
                LoadTestImage( image, "ogtrgbaf" );
                ASSERT_TRUE( Ogre::PFG_RGBA32_FLOAT == image.getPixelFormat() );
                const Float32* pixel = static_cast< const Float32* >( image.getData( 0 ).at( 2, 1, 0 ) );
                ASSERT_TRUE( FloatValue( 2, 1, 3 ) == pixel[ 3 ] );
            }
            {
                Ogre::Image2 image;
                LoadTestImage( image, "ogtredf" );
                ASSERT_TRUE( Ogre::PFG_R32_FLOAT == image.getPixelFormat() );
                const Ogre::TextureBox box = image.getData( 0 );
                ASSERT_TRUE( 4 == box.bytesPerPixel && 12 == box.bytesPerRow );
                ASSERT_TRUE( FloatValue( 2, 1, 0 ) == *static_cast< const Float32* >( box.at( 2, 1, 0 ) ) );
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
TestMipmapsAndCubeFaces( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Image codec plugin: mipmap levels and cube faces land in the layout of OgreNext: the levels one after the other, each with its slices, nothing overwritten" )
        try
        {
            CCodecPluginScope plugin( true );
            ASSERT_TRUE( plugin.IsLoaded() );

            Ogre::Image2 image;
            LoadTestImage( image, "ogtmips" );
            ASSERT_TRUE( 8 == image.getWidth() && 4 == image.getHeight() );
            ASSERT_TRUE( 4 == image.getNumMipmaps() && Ogre::TextureTypes::Type2D == image.getTextureType() );
            // 8x4 + 4x2 + 2x1 + 1x1 pixels of 4 bytes
            ASSERT_TRUE( ( 32 + 8 + 2 + 1 ) * 4 == image.getSizeBytes() );
            for ( UInt32 level=0; level<4; ++level )
            {
                ASSERT_TRUE( HasTestPixels( image, 0, level, 4, 4, 0, level ) );
            }
            ASSERT_TRUE( 4 == image.getData( 1 ).width && 2 == image.getData( 1 ).height );
            ASSERT_TRUE( 1 == image.getData( 3 ).width && 1 == image.getData( 3 ).height );

            // levels of three channel data are expanded, and the rows of the small levels are aligned too
            LoadTestImage( image, "ogtmipsrgb" );
            ASSERT_TRUE( Ogre::PFG_RGBA8_UNORM == image.getPixelFormat() && 3 == image.getNumMipmaps() );
            ASSERT_TRUE( ( 18 + 3 + 1 ) * 4 == image.getSizeBytes() );
            for ( UInt32 level=0; level<3; ++level )
            {
                ASSERT_TRUE( HasTestPixels( image, 0, level, 3, 4, 0, level ) );
            }

            // a cube map: six slices of three levels
            LoadTestImage( image, "ogtcube" );
            ASSERT_TRUE( 4 == image.getWidth() && 4 == image.getHeight() );
            ASSERT_TRUE( 6 == image.getDepthOrSlices() && 3 == image.getNumMipmaps() );
            ASSERT_TRUE( Ogre::TextureTypes::TypeCube == image.getTextureType() );
            ASSERT_TRUE( 6 * ( 16 + 4 + 1 ) * 4 == image.getSizeBytes() );
            for ( UInt32 face=0; face<6; ++face )
            {
                for ( UInt32 level=0; level<3; ++level )
                {
                    ASSERT_TRUE( HasTestPixels( image, face, level, 4, 4, face, level ) );
                }
            }
            LoadTestImage( image, "ogtcubergb" );
            ASSERT_TRUE( Ogre::TextureTypes::TypeCube == image.getTextureType() && 2 == image.getNumMipmaps() );
            for ( UInt32 face=0; face<6; ++face )
            {
                for ( UInt32 level=0; level<2; ++level )
                {
                    ASSERT_TRUE( HasTestPixels( image, face, level, 3, 4, face, level ) );
                }
            }

            // a chain whose level does not follow its predecessor stops there
            LoadTestImage( image, "ogtbadmips" );
            ASSERT_TRUE( 8 == image.getWidth() && 2 == image.getNumMipmaps() );
            ASSERT_TRUE( HasTestPixels( image, 0, 0, 4, 4, 0, 0 ) && HasTestPixels( image, 0, 1, 4, 4, 0, 1 ) );

            // more than one frame is not a cube map, and a cube of six is not a cube when it is an animation
            LoadTestImage( image, "ogtthree" );
            ASSERT_TRUE( 1 == image.getDepthOrSlices() && Ogre::TextureTypes::Type2D == image.getTextureType() );
            ASSERT_TRUE( HasTestPixels( image, 0, 0, 4, 4, 0, 0 ) );
            LoadTestImage( image, "ogtanim" );
            ASSERT_TRUE( 1 == image.getDepthOrSlices() && Ogre::TextureTypes::Type2D == image.getTextureType() );
            ASSERT_TRUE( HasTestPixels( image, 0, 0, 4, 4, 0, 0 ) );

            // levels in another format than the first level are converted to it, and expanded with it
            LoadTestImage( image, "ogtmixed" );
            ASSERT_TRUE( Ogre::PFG_RGBA8_UNORM == image.getPixelFormat() && 2 == image.getNumMipmaps() );
            ASSERT_TRUE( HasTestPixels( image, 0, 0, 3, 4, 0, 0 ) );
            {
                // the second level was RGBA: its alpha is not kept by the first format, which is RGB, and is the opaque alpha again
                const Ogre::TextureBox box = image.getData( 1 );
                ASSERT_TRUE( 2 == box.width );
                const UInt8* pixel = static_cast< const UInt8* >( box.at( 1, 1, 0 ) );
                ASSERT_TRUE( PixelValue( 0, 1, 1, 1, 0 ) == pixel[ 0 ] && PixelValue( 0, 1, 1, 1, 2 ) == pixel[ 2 ] && 255 == pixel[ 3 ] );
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
TestFailures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Image codec plugin: images that cannot be decoded or used give an OgreNext exception, palette indices are refused, formats without a pixel format of the GPU become 8 bit RGBA" )
        try
        {
            CCodecPluginScope plugin( true );
            ASSERT_TRUE( plugin.IsLoaded() );

            // the decoder of gucefIMAGE refuses the data
            ASSERT_TRUE( Throws( "ogtfail" ) );

            // palette indices without a palette, with the reason
            {
                bool refused = false;
                try
                {
                    Ogre::Image2 image;
                    LoadTestImage( image, "ogtpal" );
                }
                catch ( const Ogre::Exception& e )
                {
                    refused = true;
                    ASSERT_TRUE( Ogre::String( e.getFullDescription() ).find( "holds palette indices" ) != Ogre::String::npos );
                }
                ASSERT_TRUE( refused );
            }

            // the data has not the magic: the decoder sees what is at the start, a stream that is positioned elsewhere is not the reason
            Ogre::MemoryDataStreamPtr wrong( OGRE_NEW Ogre::MemoryDataStream( "wrong.ogtrgba", (size_t) 64 ) );
            memset( wrong->getPtr(), 0, 64 );
            bool refused = false;
            try
            {
                Ogre::Image2 image;
                Ogre::DataStreamPtr stream = wrong;
                image.load( stream, "ogtrgba" );
            }
            catch ( const Ogre::Exception& )
            {
                refused = true;
            }
            ASSERT_TRUE( refused );

            // a format that has no pixel format of the GPU is converted, when gucefIMAGE can
            IMAGE::TPixelMapPtr green = MakeBytePixelMap( 4, 2, IMAGE::PSF_SINGLE_CHANNEL_GREEN, 0, 0 );
            IMAGE::TPixelMapPtr asRgba;
            if ( green->ConvertFormatTo( IMAGE::PSF_RGBA, DATATYPE_UINT8, asRgba ) && !asRgba.IsNULL() )
            {
                Ogre::Image2 image;
                LoadTestImage( image, "ogtgreen" );
                ASSERT_TRUE( Ogre::PFG_RGBA8_UNORM == image.getPixelFormat() && 4 == image.getWidth() && 2 == image.getHeight() );
                ASSERT_TRUE( 4 * 2 * 4 == image.getSizeBytes() );
                ASSERT_TRUE( 0 == memcmp( image.getData( 0 ).data, asRgba->GetDataPtr(), 4 * 2 * 4 ) );
            }
            else
            {
                ASSERT_TRUE( Throws( "ogtgreen" ) );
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
TestColourSpace( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Image codec plugin: the data is reported linear for every row of the table, the texture picks the sRGB equivalent of the format" )
        try
        {
            CCodecPluginScope plugin( true );
            ASSERT_TRUE( plugin.IsLoaded() );

            const char* const all[] = { "ogtrgba", "ogtbgra", "ogtrgb", "ogtbgr", "ogtgray", "ogtlum", "ogtred", "ogtalpha",
                                        "ogtrgb16", "ogtrgba16", "ogtgray16", "ogtrgbf", "ogtrgbaf", "ogtredf", GUCEF_NULL };
            for ( int i=0; GUCEF_NULL != all[ i ]; ++i )
            {
                Ogre::Image2 image;
                LoadTestImage( image, all[ i ] );
                const Ogre::PixelFormatGpu format = image.getPixelFormat();
                ASSERT_FALSE( Ogre::PixelFormatGpuUtils::isSRgb( format ) );
                // the formats of the codec are the ones that a texture converts to sRGB when it prefers it
                if ( Ogre::PixelFormatGpuUtils::hasSRGBEquivalent( format ) )
                {
                    const Ogre::PixelFormatGpu asSRgb = Ogre::PixelFormatGpuUtils::getEquivalentSRGB( format );
                    ASSERT_TRUE( Ogre::PixelFormatGpuUtils::isSRgb( asSRgb ) );
                    ASSERT_TRUE( format == Ogre::PixelFormatGpuUtils::getEquivalentLinear( asSRgb ) );
                }
            }

            // the formats of the colour images do have an sRGB equivalent, so the choice is the texture's
            ASSERT_TRUE( Ogre::PixelFormatGpuUtils::hasSRGBEquivalent( Ogre::PFG_RGBA8_UNORM ) );
            ASSERT_TRUE( Ogre::PixelFormatGpuUtils::hasSRGBEquivalent( Ogre::PFG_BGRA8_UNORM ) );
            ASSERT_TRUE( Ogre::PFG_RGBA8_UNORM_SRGB == Ogre::PixelFormatGpuUtils::getEquivalentSRGB( Ogre::PFG_RGBA8_UNORM ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Image data of an RGBA test image of 5x3 pixels in memory that the caller owns */
static Ogre::Codec::CodecDataPtr
MakeImageData( GUCEF::vector< UInt8 >& memory, Ogre::PixelFormatGpu format )
{GUCEF_TRACE;

    const Ogre::uint32 bytesPerPixel = Ogre::PixelFormatGpuUtils::getBytesPerPixel( format );
    const Ogre::uint32 bytesPerRow = ( 5 * bytesPerPixel + 3 ) & ~3u;
    memory.assign( (size_t) bytesPerRow * 3, 0 );
    for ( UInt32 y=0; y<3; ++y )
        for ( UInt32 x=0; x<5; ++x )
            for ( UInt32 c=0; c<bytesPerPixel; ++c )
                memory[ (size_t) y * bytesPerRow + x * bytesPerPixel + c ] = PixelValue( 0, 0, x, y, c );

    Ogre::ImageCodec2::ImageData2* data = OGRE_NEW Ogre::ImageCodec2::ImageData2();
    data->box = Ogre::TextureBox( 5, 3, 1, 1, bytesPerPixel, bytesPerRow, (size_t) bytesPerRow * 3 );
    data->box.data = &memory[ 0 ];
    data->textureType = Ogre::TextureTypes::Type2D;
    data->format = format;
    data->numMipmaps = 1;
    data->freeOnDestruction = false;
    return Ogre::Codec::CodecDataPtr( data );
}

/*-------------------------------------------------------------------------*/

static void
TestEncode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Image codec plugin: OgreNext image data encodes to PNG in memory through the encoder of gucefIMAGE, files are not written" )
        try
        {
            // a codec for an extension that OgreNext has its own codec for, used directly
            PLUGINGLUE::OGRENEXT::CGucefImageOgreNextCodec pngCodec( "png" );
            ASSERT_TRUE( "png" == pngCodec.getType() && "ImageCodec2" == pngCodec.getDataType() );

            GUCEF::vector< UInt8 > memory;
            GUCEF::vector< UInt8 > bgraMemory;
            GUCEF::vector< UInt8 > floatMemory;
            Ogre::Codec::CodecDataPtr data = MakeImageData( memory, Ogre::PFG_RGBA8_UNORM );
            Ogre::MemoryDataStreamPtr noInput;
            Ogre::DataStreamPtr png = pngCodec.encode( noInput, data );
            ASSERT_TRUE( (bool) png );
            if ( png )
            {
                ASSERT_TRUE( png->size() > 8 + 25 + 12 );
                UInt8 header[ 29 ];
                ASSERT_TRUE( 29 == png->read( header, 29 ) );
                static const UInt8 signature[ 8 ] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
                ASSERT_TRUE( 0 == memcmp( header, signature, 8 ) );
                ASSERT_TRUE( 0 == memcmp( header + 12, "IHDR", 4 ) );
                // width 5, height 3, 8 bit, colour type 6 (RGBA)
                ASSERT_TRUE( 0 == header[ 16 ] && 0 == header[ 17 ] && 0 == header[ 18 ] && 5 == header[ 19 ] );
                ASSERT_TRUE( 0 == header[ 20 ] && 0 == header[ 21 ] && 0 == header[ 22 ] && 3 == header[ 23 ] );
                ASSERT_TRUE( 8 == header[ 24 ] && 6 == header[ 25 ] );
            }

            // BGRA data is written as it is
            Ogre::Codec::CodecDataPtr bgraData = MakeImageData( bgraMemory, Ogre::PFG_BGRA8_UNORM );
            ASSERT_TRUE( (bool) pngCodec.encode( noInput, bgraData ) );

            // formats of the GPU that gucefIMAGE has no pixel storage format for are not for encoding
            Ogre::Codec::CodecDataPtr floatData = MakeImageData( floatMemory, Ogre::PFG_RGBA32_FLOAT );
            bool refused = false;
            try { pngCodec.encode( noInput, floatData ); } catch ( const Ogre::Exception& ) { refused = true; }
            ASSERT_TRUE( refused );

            // images in the compressed formats of the GPU are not for encoding
            Ogre::ImageCodec2::ImageData2* compressed = OGRE_NEW Ogre::ImageCodec2::ImageData2();
            compressed->box = Ogre::TextureBox( 8, 8, 1, 1, 0, 0, 0 );
            compressed->box.data = &memory[ 0 ];
            compressed->box.setCompressedPixelFormat( Ogre::PFG_BC1_UNORM );
            compressed->format = Ogre::PFG_BC1_UNORM;
            compressed->freeOnDestruction = false;
            Ogre::Codec::CodecDataPtr compressedData( compressed );
            refused = false;
            try { pngCodec.encode( noInput, compressedData ); } catch ( const Ogre::Exception& ) { refused = true; }
            ASSERT_TRUE( refused );

            // data that is not image data is refused
            Ogre::Codec::CodecDataPtr noData;
            refused = false;
            try { pngCodec.encode( noInput, noData ); } catch ( const Ogre::Exception& ) { refused = true; }
            ASSERT_TRUE( refused );

            // there is no encoder for a format that gucefIMAGE can only read
            CCodecPluginScope plugin( true );
            ASSERT_TRUE( plugin.IsLoaded() );
            refused = false;
            {
                Ogre::Codec* readOnly = Ogre::Codec::getCodec( "ogtrgba" );
                ASSERT_TRUE( GUCEF_NULL != readOnly );
                try { if ( GUCEF_NULL != readOnly ) readOnly->encode( noInput, data ); } catch ( const Ogre::Exception& ) { refused = true; }
            }
            ASSERT_TRUE( refused );

            // OgreNext does not write files: saving is not supported and leaves no file
            const CORE::CString dir = MakeCleanTestDir( "image_save" );
            const CORE::CString path = dir + "/saved.png";
            refused = false;
            try { pngCodec.encodeToFile( noInput, path.C_String(), data ); } catch ( const Ogre::Exception& ) { refused = true; }
            ASSERT_TRUE( refused );
            ASSERT_FALSE( CORE::FileExists( path ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformImageCodec2Tests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreNextCodec_GucefIMAGE" );

    TestRegistration();
    TestFormatTable();
    TestByteFormats();
    TestWideFormats();
    TestMipmapsAndCubeFaces();
    TestFailures();
    TestColourSpace();
    TestEncode();

    UnregisterTestCodecs();
}

/*-------------------------------------------------------------------------*/
