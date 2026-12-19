/*
 *  pluginglueOGRE: The 2D texture arrays of the layer pictures of a terrain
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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreImage.h"
#include "OgrePixelFormat.h"
#include "OgreStringConverter.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CGupTerrainLayerArrays.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A picture as RGBA of 8 bits per channel; false when it cannot be read or is compressed */
bool
ReadPicture( const Ogre::String& name, const Ogre::String& group, Ogre::Image& rgba )
{GUCEF_TRACE;

    try
    {
        Ogre::Image picture;
        picture.load( name, group );
        if ( Ogre::PixelUtil::isCompressed( picture.getFormat() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainLayerArrays: The layer picture " << name << " is compressed (" <<
                             Ogre::PixelUtil::getFormatName( picture.getFormat() ) << "), it cannot be resampled into a texture array slice" );
            return false;
        }
        rgba.create( Ogre::PF_BYTE_RGBA, picture.getWidth(), picture.getHeight() );
        Ogre::PixelUtil::bulkPixelConversion( picture.getPixelBox(), rgba.getPixelBox() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainLayerArrays: The layer picture " << name << " cannot be read: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

/** Whether the render system samples the block compressed format. TextureManager::getNativeFormat() keeps formats that it does not have */
bool
HasBlockFormat( Ogre::PixelFormat format )
{GUCEF_TRACE;

    const Ogre::RenderSystemCapabilities* capabilities = Ogre::Root::getSingleton().getRenderSystem()->getCapabilities();
    const Ogre::String name = Ogre::PixelUtil::getFormatName( format );
    if ( !Ogre::PixelUtil::isCompressed( format ) )
        return false;
    if ( Ogre::StringUtil::startsWith( name, "PF_DXT", false ) )
        return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_DXT );
    if ( Ogre::StringUtil::startsWith( name, "PF_BC4", false ) || Ogre::StringUtil::startsWith( name, "PF_BC5", false ) )
        return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_BC4_BC5 );
    if ( Ogre::StringUtil::startsWith( name, "PF_BC6", false ) || Ogre::StringUtil::startsWith( name, "PF_BC7", false ) )
        return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_BC6H_BC7 );
    if ( Ogre::StringUtil::startsWith( name, "PF_ETC2", false ) )
        return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_ETC2 );
    if ( Ogre::StringUtil::startsWith( name, "PF_ASTC", false ) )
        return capabilities->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_ASTC );
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CGupTerrainLayerArrays::IsSupported( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getCapabilities() )
        return false;
    return root->getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_TEXTURE_2D_ARRAY );
}

/*-------------------------------------------------------------------------*/

bool
CGupTerrainLayerArrays::HasAny( const TStringVector& names )
{GUCEF_TRACE;

    for ( size_t i=0; i<names.size(); ++i )
        if ( !names[ i ].empty() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupTerrainLayerArrays::RoundUpToPowerOfTwo( UInt32 value )
{GUCEF_TRACE;

    UInt32 result = 1;
    while ( result < value && result < 0x80000000u )
        result <<= 1;
    return result;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupTerrainLayerArrays::GetLevelCount( UInt32 size )
{GUCEF_TRACE;

    UInt32 levels = 1;
    while ( size > 1 )
    {
        size >>= 1;
        ++levels;
    }
    return levels;
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
CGupTerrainLayerArrays::Get( const TStringVector& names, const Ogre::String& group, UInt32 size, const UInt8 fill[ 4 ] )
{GUCEF_TRACE;

    if ( names.empty() || !IsSupported() )
        return Ogre::TexturePtr();

    // the name of the array: the pictures, the requested size and the fill colour
    Ogre::uint32 hash = 0;
    for ( size_t i=0; i<names.size(); ++i )
    {
        hash = Ogre::FastHash( names[ i ].data(), names[ i ].size(), hash );
        hash = Ogre::FastHash( "|", 1, hash );
    }
    hash = Ogre::FastHash( (const char*) fill, 4, hash );
    const Ogre::String arrayName = "GupTerrainLayers_" + Ogre::StringConverter::toString( hash ) + "_" + Ogre::StringConverter::toString( (UInt32) names.size() ) +
                                   "_" + Ogre::StringConverter::toString( size );
    Ogre::TextureManager& manager = Ogre::TextureManager::getSingleton();
    Ogre::TexturePtr existing = manager.getByName( arrayName, group );
    if ( existing )
        return existing;

    // the pictures and the size of the slices
    GUCEF::vector< Ogre::Image > pictures( names.size() );
    GUCEF::vector< bool > usable( names.size(), false );
    UInt32 largest = 1;
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( names[ i ].empty() )
            continue;
        usable[ i ] = ReadPicture( names[ i ], group, pictures[ i ] );
        if ( usable[ i ] )
            largest = std::max( largest, (UInt32) std::max( pictures[ i ].getWidth(), pictures[ i ].getHeight() ) );
    }
    const UInt32 side = size > 0 ? size : RoundUpToPowerOfTwo( largest );
    const UInt32 levels = GetLevelCount( side );

    try
    {
        Ogre::TexturePtr texture = manager.createManual( arrayName, group, Ogre::TEX_TYPE_2D_ARRAY, side, side, (Ogre::uint) names.size(),
                                                         (int) levels - 1, Ogre::PF_BYTE_RGBA, Ogre::TU_STATIC_WRITE_ONLY );
        Ogre::Image fillLevel;
        for ( size_t slice=0; slice<names.size(); ++slice )
        {
            // level 0: the picture resampled to the side, or the fill colour
            Ogre::Image level( Ogre::PF_BYTE_RGBA, side, side );
            if ( usable[ slice ] )
            {
                Ogre::Image::scale( pictures[ slice ].getPixelBox(), level.getPixelBox(), Ogre::Image::FILTER_BILINEAR );
            }
            else
            {
                UInt8* texels = level.getData();
                for ( size_t t=0; t<(size_t) side * side; ++t )
                    for ( UInt32 c=0; c<4; ++c )
                        texels[ t*4 + c ] = fill[ c ];
            }

            // the mipmaps: every level from the one above it, within the slice
            UInt32 levelSide = side;
            for ( UInt32 m=0; m<levels; ++m )
            {
                if ( m > 0 )
                {
                    levelSide = std::max( (UInt32) 1, levelSide >> 1 );
                    Ogre::Image smaller( Ogre::PF_BYTE_RGBA, levelSide, levelSide );
                    Ogre::Image::scale( level.getPixelBox(), smaller.getPixelBox(), Ogre::Image::FILTER_BILINEAR );
                    level = smaller;
                }
                const Ogre::Box box( 0, 0, (Ogre::uint32) slice, levelSide, levelSide, (Ogre::uint32) slice + 1 );
                texture->getBuffer( 0, (size_t) m )->blitFromMemory( level.getPixelBox(), box );
            }
        }
        return texture;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainLayerArrays: The texture array of " << names.size() << " layer pictures of " << side <<
                         " texels cannot be made: " << e.getDescription() );
        if ( manager.resourceExists( arrayName, group ) )
            manager.remove( arrayName, group );
        return Ogre::TexturePtr();
    }
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
CGupTerrainLayerArrays::GetCompressed( const TStringVector& names, const Ogre::String& group )
{GUCEF_TRACE;

    if ( names.empty() || !IsSupported() )
        return Ogre::TexturePtr();
    Ogre::uint32 hash = 0;
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( names[ i ].empty() )
            return Ogre::TexturePtr();
        hash = Ogre::FastHash( names[ i ].data(), names[ i ].size(), hash );
        hash = Ogre::FastHash( "|", 1, hash );
    }
    const Ogre::String arrayName = "GupTerrainSlices_" + Ogre::StringConverter::toString( hash ) + "_" + Ogre::StringConverter::toString( (UInt32) names.size() );
    Ogre::TextureManager& manager = Ogre::TextureManager::getSingleton();
    Ogre::TexturePtr texture = manager.getByName( arrayName, group );
    if ( texture )
        return texture;
    try
    {
        // one picture in memory at a time
        for ( size_t slice=0; slice<names.size(); ++slice )
        {
            Ogre::Image picture;
            picture.load( names[ slice ], group );
            const Ogre::PixelFormat format = picture.getFormat();
            const UInt32 mipmaps = (UInt32) picture.getNumMipmaps();
            if ( 0 == slice )
            {
                if ( !HasBlockFormat( format ) || format != manager.getNativeFormat( Ogre::TEX_TYPE_2D_ARRAY, format, Ogre::TU_STATIC_WRITE_ONLY ) )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainLayerArrays: The slice " << names[ slice ] << " is " << Ogre::PixelUtil::getFormatName( format ) <<
                                                      ", which the render system does not take as blocks: the pictures of the layers are used" );
                    return Ogre::TexturePtr();
                }
                texture = manager.createManual( arrayName, group, Ogre::TEX_TYPE_2D_ARRAY, picture.getWidth(), picture.getHeight(), (Ogre::uint) names.size(),
                                                (int) mipmaps, format, Ogre::TU_STATIC_WRITE_ONLY );
            }
            if ( format != texture->getFormat() || picture.getWidth() != texture->getWidth() || picture.getHeight() != texture->getHeight() || mipmaps != texture->getNumMipmaps() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainLayerArrays: The slices " << names[ 0 ] << " and " << names[ slice ] <<
                                   " are not alike in format, size and mipmaps: the pictures of the layers are used" );
                manager.remove( arrayName, group );
                return Ogre::TexturePtr();
            }
            for ( UInt32 m=0; m<=mipmaps; ++m )
            {
                const Ogre::PixelBox blocks = picture.getPixelBox( 0, m );
                const Ogre::Box box( 0, 0, (Ogre::uint32) slice, blocks.getWidth(), blocks.getHeight(), (Ogre::uint32) slice + 1 );
                texture->getBuffer( 0, (size_t) m )->blitFromMemory( blocks, box );
            }
        }
        return texture;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGupTerrainLayerArrays: The texture array of " << names.size() << " compressed slices cannot be made, the pictures of the layers are used: " <<
                           e.getDescription() );
        if ( manager.resourceExists( arrayName, group ) )
            manager.remove( arrayName, group );
        return Ogre::TexturePtr();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
