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

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#include "TestMipLevelFileSet.h"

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

/*-------------------------------------------------------------------------*/

/** A picture of which every byte differs from its neighbours and from the same byte of other levels */
IMAGE::TPixelMapPtr
MakePicture( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format, UInt32 seed )
{
    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, format, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    UInt32 state = 12345 + seed * 7919;
    for ( UInt32 i=0; i<pixels->GetTotalSizeInBytes(); ++i )
    {
        state = state * 1664525u + 1013904223u;
        data[ i ] = (UInt8) ( state >> 24 );
    }
    return pixels;
}

/*-------------------------------------------------------------------------*/

/** The levels of a full chain, each with its own content */
IMAGE::CImage::TMipMapList
MakeChain( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format )
{
    IMAGE::CImage::TMipMapList levels;
    const UInt32 count = IMAGE::CMipChainGenerator::GetLevelCount( width, height, 1 );
    for ( UInt32 level=0; level<count; ++level )
    {
        const UInt32 levelWidth = ( width >> level ) > 0 ? ( width >> level ) : 1;
        const UInt32 levelHeight = ( height >> level ) > 0 ? ( height >> level ) : 1;
        levels.push_back( MakePicture( levelWidth, levelHeight, format, level ) );
    }
    return levels;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetText( const CORE::CValueList& values, const char* key )
{
    return values.GetValueAlways( key ).AsString();
}

/*-------------------------------------------------------------------------*/

/** The plugin group of the tests, so unloading it touches nothing else */
const char* MipSetTestPluginGroup = "miplevelfilesettests";

/*-------------------------------------------------------------------------*/

/** The files of a set in memory */
class CMemoryFileProvider : public IMAGE::CIMipLevelFileProvider
{
    public:

    IMAGE::CMipLevelFileSet::TNamedBufferVector files;

    virtual bool GetFile( const CORE::CString& fileName, CORE::CDynamicBuffer& bytes ) GUCEF_VIRTUAL_OVERRIDE
    {
        for ( size_t i=0; i<files.size(); ++i )
        {
            if ( files[ i ].name == fileName )
            {
                bytes = files[ i ].data;
                return true;
            }
        }
        return false;
    }
};

/*-------------------------------------------------------------------------*/

/** Whether the buffer starts as a PNG of this size */
bool
IsPngOfSize( const CORE::CDynamicBuffer& png, UInt32 width, UInt32 height )
{
    static const UInt8 signature[ 8 ] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
    const UInt8* data = static_cast< const UInt8* >( png.GetConstBufferPtr() );
    return png.GetDataSize() > 24 && 0 == memcmp( data, signature, 8 ) &&
           width == ( ( (UInt32) data[ 18 ] << 8 ) | data[ 19 ] ) && height == ( ( (UInt32) data[ 22 ] << 8 ) | data[ 23 ] );
}

/*-------------------------------------------------------------------------*/

/** Whether the decoded RGBA 8 bit picture holds the written one, whatever the order of red and blue the decoder gives */
bool
IsSameColours( const IMAGE::CPixelMap& written, const IMAGE::CPixelMap& decoded )
{
    if ( written.GetWidthInPixels() != decoded.GetWidthInPixels() || written.GetHeightInPixels() != decoded.GetHeightInPixels() ||
         4 != decoded.GetNumberOfChannelsPerPixel() || GUCEF::DATATYPE_UINT8 != decoded.GetPixelComponentDataType() )
        return false;
    const bool swapped = IMAGE::PSF_BGRA == decoded.GetPixelStorageFormat();
    const UInt8* in = static_cast< const UInt8* >( written.GetDataPtr() );
    const UInt8* out = static_cast< const UInt8* >( decoded.GetDataPtr() );
    for ( UInt32 p=0; p<written.GetPixelCount(); ++p, in+=4, out+=4 )
    {
        if ( in[ 0 ] != out[ swapped ? 2 : 0 ] || in[ 1 ] != out[ 1 ] || in[ 2 ] != out[ swapped ? 0 : 2 ] || in[ 3 ] != out[ 3 ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
LoadPngDecoderPlugin( void )
{
    CORE::CPluginMetaData pluginMetaData;
    pluginMetaData.SetPluginType( "GucefImageCodecPlugin" );
    pluginMetaData.SetFullModulePath( "$MODULEDIR$" );
    pluginMetaData.SetModuleFilename( "imgpluginFreeImage" );
    pluginMetaData.SetAltModuleFilename( "imgpluginFreeImage_d" );
    pluginMetaData.SetAllLinkBackModules( "gucefCORE,gucefIMAGE" );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginMetaData( pluginMetaData, MipSetTestPluginGroup, true, true );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestMipSetEncode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mip level file set: the names and content of the files and of the index" )
        try
        {
            IMAGE::CImage::TMipMapList levels = MakeChain( 8, 4, IMAGE::PSF_RGBA );
            ASSERT_TRUE( 4 == levels.size() );
            IMAGE::CImage image( levels );

            IMAGE::CMipLevelFileSet::TNamedBufferVector files;
            CORE::CDataNode index;
            ASSERT_TRUE( IMAGE::CMipLevelFileSet::Encode( image, "x_0007", files, index ) );
            ASSERT_TRUE( "x_0007.png" == IMAGE::CMipLevelFileSet::GetLevelFileName( "x_0007", 0 ) );
            ASSERT_TRUE( "x_0007.mips.json" == IMAGE::CMipLevelFileSet::GetIndexFileName( "x_0007" ) );
            ASSERT_TRUE( 3 == files.size() );
            const char* const names[ 4 ] = { "x_0007.png", "x_0007_mip1.png", "x_0007_mip2.png", "x_0007_mip3.png" };
            const UInt32 widths[ 4 ] = { 8, 4, 2, 1 };
            const UInt32 heights[ 4 ] = { 4, 2, 1, 1 };
            for ( UInt32 i=0; i<3 && i<files.size(); ++i )
            {
                ASSERT_TRUE( names[ i + 1 ] == files[ i ].name );
                ASSERT_TRUE( IsPngOfSize( files[ i ].data, widths[ i + 1 ], heights[ i + 1 ] ) );
            }

            ASSERT_TRUE( 3 == index.GetAttributeValueOrChildValueByName( "mipLevels" ).AsUInt32( 0, true ) );
            ASSERT_TRUE( "srgb" == index.GetAttributeValueOrChildValueByName( "colourSpace" ).AsString() );
            ASSERT_TRUE( "straight" == index.GetAttributeValueOrChildValueByName( "alphaMode" ).AsString() );
            const CORE::CDataNode* list = index.FindChild( "levels" );
            ASSERT_TRUE( GUCEF_NULL != list && GUCEF_DATATYPE_ARRAY == list->GetNodeType() && 4 == list->GetNrOfDirectChildNodes() );
            if ( GUCEF_NULL != list )
            {
                UInt32 level = 0;
                CORE::CDataNode::const_iterator i = list->ConstBegin();
                while ( i != list->ConstEnd() && level < 4 )
                {
                    ASSERT_TRUE( level == (*i)->GetAttributeValueOrChildValueByName( "level" ).AsUInt32( 99, true ) );
                    ASSERT_TRUE( names[ level ] == (*i)->GetAttributeValueOrChildValueByName( "file" ).AsString() );
                    ASSERT_TRUE( widths[ level ] == (*i)->GetAttributeValueOrChildValueByName( "width" ).AsUInt32( 0, true ) );
                    ASSERT_TRUE( heights[ level ] == (*i)->GetAttributeValueOrChildValueByName( "height" ).AsUInt32( 0, true ) );
                    ++level;
                    ++i;
                }
                ASSERT_TRUE( 4 == level );
            }

            // the meta-data of the image, and a single level
            IMAGE::CImage single( levels[ 0 ] );
            single.GetMetaData().Set( "colourSpace", CORE::CVariant( "linear" ) );
            single.GetMetaData().Set( "alphaMode", CORE::CVariant( "premultiplied" ) );
            ASSERT_TRUE( IMAGE::CMipLevelFileSet::Encode( single, "y", files, index ) );
            ASSERT_TRUE( files.empty() );
            ASSERT_TRUE( 0 == index.GetAttributeValueOrChildValueByName( "mipLevels" ).AsUInt32( 99, true ) );
            ASSERT_TRUE( "linear" == index.GetAttributeValueOrChildValueByName( "colourSpace" ).AsString() );
            ASSERT_TRUE( "premultiplied" == index.GetAttributeValueOrChildValueByName( "alphaMode" ).AsString() );
            IMAGE::CImage rgb( MakePicture( 2, 2, IMAGE::PSF_RGB, 1 ) );
            ASSERT_TRUE( IMAGE::CMipLevelFileSet::Encode( rgb, "z", files, index ) );
            ASSERT_TRUE( "opaque" == index.GetAttributeValueOrChildValueByName( "alphaMode" ).AsString() );

            // refused: nothing is produced
            ASSERT_FALSE( IMAGE::CMipLevelFileSet::Encode( image, "some/where", files, index ) );
            ASSERT_FALSE( IMAGE::CMipLevelFileSet::Encode( image, "", files, index ) );
            IMAGE::CImage hsv( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 2, IMAGE::PSF_HSV, GUCEF::DATATYPE_UINT8 ) ) );
            ASSERT_FALSE( IMAGE::CMipLevelFileSet::Encode( hsv, "w", files, index ) );
            ASSERT_TRUE( files.empty() && GUCEF_NULL == index.FindChild( "levels" ) );
            IMAGE::CImage empty;
            ASSERT_FALSE( IMAGE::CMipLevelFileSet::Encode( empty, "w", files, index ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMipSetRoundTrip( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mip level file set: read back through a PNG decoder, without one the set is refused" )
        try
        {
            IMAGE::CImage::TMipMapList levels = MakeChain( 8, 4, IMAGE::PSF_RGBA );
            IMAGE::CImage image( levels );
            image.GetMetaData().Set( "colourSpace", CORE::CVariant( "linear" ) );

            CMemoryFileProvider provider;
            CORE::CDataNode index;
            ASSERT_TRUE( IMAGE::CMipLevelFileSet::Encode( image, "x", provider.files, index ) );
            // level 0 is the main picture, which the caller writes
            IMAGE::CMipLevelFileSet::SNamedBuffer main;
            main.name = IMAGE::CMipLevelFileSet::GetLevelFileName( "x", 0 );
            CORE::CString problem;
            ASSERT_TRUE( IMAGE::CPngImageCodec::EncodePixelMap( *levels[ 0 ], main.data, problem ) );
            provider.files.push_back( main );

            IMAGE::CImageCodecCapabilities::SImageCodecInfo png;
            ASSERT_TRUE( IMAGE::CImageCodecCapabilities::TryGetCodec( "png", png ) && !png.canDecode );
            IMAGE::CImage decoded;
            ASSERT_FALSE( IMAGE::CMipLevelFileSet::Decode( index, provider, decoded ) );
            ASSERT_FALSE( decoded.HasFrames() );

            if ( !LoadPngDecoderPlugin() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "TestMipLevelFileSet: The round trip is skipped: imgpluginFreeImage, the PNG decoder, cannot be loaded" );
            }
            else
            {
                ASSERT_TRUE( IMAGE::CMipLevelFileSet::Decode( index, provider, decoded ) );
                ASSERT_TRUE( decoded.HasFrames() && 4 == decoded.GetMipmapLevels( 0 ) );
                for ( UInt32 l=0; decoded.HasFrames() && l<decoded.GetMipmapLevels( 0 ) && l<levels.size(); ++l )
                    ASSERT_TRUE( IsSameColours( *levels[ l ], *decoded.GetPixelMap( 0, l ) ) );
                ASSERT_TRUE( "linear" == GetText( decoded.GetMetaData(), "colourSpace" ) );
                ASSERT_TRUE( "straight" == GetText( decoded.GetMetaData(), "alphaMode" ) );

                // an index that does not add up, and a file that is not there
                CORE::CDataNode wrong;
                wrong.Copy( index );
                wrong.SetAttribute( "mipLevels", (UInt32) 7 );
                IMAGE::CImage untouched;
                ASSERT_FALSE( IMAGE::CMipLevelFileSet::Decode( wrong, provider, untouched ) );
                CORE::CDataNode noLevels;
                ASSERT_FALSE( IMAGE::CMipLevelFileSet::Decode( noLevels, provider, untouched ) );
                CORE::CDataNode outside;
                outside.Copy( index );
                CORE::CDataNode* list = outside.FindChild( "levels" );
                ASSERT_TRUE( GUCEF_NULL != list && list->HasChildren() );
                if ( GUCEF_NULL != list && list->HasChildren() )
                {
                    (*list->Begin())->SetAttribute( "file", CORE::CString( "../x.png" ) );
                    ASSERT_FALSE( IMAGE::CMipLevelFileSet::Decode( outside, provider, untouched ) );
                }
                provider.files.erase( provider.files.begin() );
                ASSERT_FALSE( IMAGE::CMipLevelFileSet::Decode( index, provider, untouched ) );
                ASSERT_FALSE( untouched.HasFrames() );

                ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( MipSetTestPluginGroup ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformMipLevelFileSetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.MipLevelFileSet" );

    TestMipSetEncode();
    TestMipSetRoundTrip();
}

/*-------------------------------------------------------------------------*/
