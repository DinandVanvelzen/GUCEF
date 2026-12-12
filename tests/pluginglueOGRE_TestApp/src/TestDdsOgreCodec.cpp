/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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

#include "OgreCodec.h"
#include "OgreImage.h"
#include "OgreDataStream.h"
#include "OgreException.h"
#include "OgrePixelFormat.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#include "TestDdsOgreCodec.h"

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

/** Fills every level of every slice with bytes that differ per slice, level and position */
void
FillTexture( IMAGE::CDdsFile& file )
{GUCEF_TRACE;

    UInt32 state = 77;
    for ( UInt32 slice=0; slice<file.GetSliceCount(); ++slice )
    {
        for ( UInt32 level=0; level<file.GetMipCount(); ++level )
        {
            UInt8* data = file.GetLevelData( slice, level );
            for ( UInt64 i=0; i<file.GetLevelSize( level ); ++i )
            {
                state = state * 1664525u + 1013904223u;
                data[ i ] = (UInt8) ( state >> 24 );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The file as an Ogre data stream */
Ogre::DataStreamPtr
MakeStream( const IMAGE::CDdsFile& file )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    CORE::CDynamicBufferAccess access( &buffer, false );
    file.Save( access );
    Ogre::MemoryDataStreamPtr stream = std::make_shared< Ogre::MemoryDataStream >( Ogre::String( "test.dds" ), (size_t) buffer.GetDataSize() );
    memcpy( stream->getPtr(), buffer.GetConstBufferPtr(), buffer.GetDataSize() );
    return stream;
}

/*-------------------------------------------------------------------------*/

/** Whether the face and level of the image hold the bytes of the slice and level of the file, row by row */
bool
HasBytes( const Ogre::Image& image, UInt32 face, UInt32 level, const IMAGE::CDdsFile& file, UInt32 slice )
{GUCEF_TRACE;

    const Ogre::PixelBox box = image.getPixelBox( face, level );
    const size_t pixelSize = Ogre::PixelUtil::getNumElemBytes( box.format );
    const UInt8* expected = file.GetLevelData( slice, level );
    const UInt8* data = static_cast< const UInt8* >( box.data );
    if ( box.getWidth() != file.GetLevelWidth( level ) || box.getHeight() != file.GetLevelHeight( level ) || box.getDepth() != file.GetLevelDepth( level ) )
        return false;
    for ( size_t z=0; z<box.getDepth(); ++z )
        for ( size_t y=0; y<box.getHeight(); ++y )
            if ( 0 != memcmp( data + ( z * box.slicePitch + y * box.rowPitch ) * pixelSize,
                              expected + ( z * box.getHeight() + y ) * box.getWidth() * pixelSize,
                              box.getWidth() * pixelSize ) )
                return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Writes the file, has Ogre read it and checks size, faces, mips, format and every byte */
bool
OgreReads( const IMAGE::CDdsFile& file, Ogre::PixelFormat format )
{GUCEF_TRACE;

    Ogre::Image image;
    image.load( MakeStream( file ), "dds" );
    if ( image.getWidth() != file.GetWidth() || image.getHeight() != file.GetHeight() || image.getDepth() != file.GetDepth() )
        return false;
    if ( image.getFormat() != format || image.getNumFaces() != file.GetFaceCount() )
        return false;
    if ( image.getNumMipmaps() + 1 != file.GetMipCount() )
        return false;
    for ( UInt32 face=0; face<file.GetFaceCount(); ++face )
        for ( UInt32 level=0; level<file.GetMipCount(); ++level )
            if ( !HasBytes( image, face, level, file, face ) )
                return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDdsOgreCodecTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreDdsCodec.CDdsFile" );

    GUCEF_TESTFW_TESTCASE( "OgreDdsCodec: Ogre reads the half float cube, with its faces, mip levels, format and bytes" )
    try
    {
        ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "dds" ) );

        IMAGE::CDdsFile cube;
        ASSERT_TRUE( cube.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 16, 16, 1, 0, 1, true ) );
        FillTexture( cube );
        ASSERT_TRUE( 5 == cube.GetMipCount() );

        // DX10 header
        ASSERT_TRUE( OgreReads( cube, Ogre::PF_FLOAT16_RGBA ) );
        // legacy header
        cube.SetHeaderStyle( IMAGE::CDdsFile::HEADER_LEGACY );
        ASSERT_TRUE( OgreReads( cube, Ogre::PF_FLOAT16_RGBA ) );

        // the cube of the prefilter: six faces of 4 mips down to 1x1
        IMAGE::CDdsFile small;
        ASSERT_TRUE( small.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 8, 8, 1, 4, 1, true ) );
        FillTexture( small );
        ASSERT_TRUE( OgreReads( small, Ogre::PF_FLOAT16_RGBA ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "OgreDdsCodec: Ogre reads 2D textures of the other formats and a volume" )
    try
    {
        IMAGE::CDdsFile packed;
        ASSERT_TRUE( packed.Create( IMAGE::CDdsFile::FORMAT_R11G11B10F, 8, 4, 1, 0, 1, false ) );
        FillTexture( packed );
        ASSERT_TRUE( OgreReads( packed, Ogre::PF_R11G11B10_FLOAT ) );

        IMAGE::CDdsFile bytes;
        ASSERT_TRUE( bytes.Create( IMAGE::CDdsFile::FORMAT_RGBA8, 8, 8, 1, 0, 1, false ) );
        FillTexture( bytes );
        ASSERT_TRUE( 4 == bytes.GetMipCount() );
        ASSERT_TRUE( OgreReads( bytes, Ogre::PF_BYTE_RGBA ) );

        IMAGE::CDdsFile grey;
        ASSERT_TRUE( grey.Create( IMAGE::CDdsFile::FORMAT_G8, 8, 8, 1, 0, 1, false ) );
        FillTexture( grey );
        ASSERT_TRUE( OgreReads( grey, Ogre::PF_R8 ) );

        IMAGE::CDdsFile floats;
        ASSERT_TRUE( floats.Create( IMAGE::CDdsFile::FORMAT_RGBA32F, 4, 4, 1, 0, 1, false ) );
        FillTexture( floats );
        ASSERT_TRUE( OgreReads( floats, Ogre::PF_FLOAT32_RGBA ) );

        IMAGE::CDdsFile volume;
        ASSERT_TRUE( volume.Create( IMAGE::CDdsFile::FORMAT_RGBA16F, 4, 4, 4, 1, 1, false ) );
        FillTexture( volume );
        ASSERT_TRUE( OgreReads( volume, Ogre::PF_FLOAT16_RGBA ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
