/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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
#include "OgreImage2.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreRoot.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainMaps.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

// from this side on the normals have 8 bits for each value
const UInt32 WideNormalLimit = 4097;

Ogre::TextureGpuManager*
GetManager( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    return GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() ? root->getRenderSystem()->getTextureGpuManager() : GUCEF_NULL;
}

bool
IsSupported( Ogre::PixelFormatGpu format )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* manager = GetManager();
    return GUCEF_NULL != manager && manager->checkSupport( format, Ogre::TextureTypes::Type2DArray, 0 );
}

}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextTerrainMaps::GetMaxSize( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getCapabilities() )
        return 0;
    return (UInt32) root->getRenderSystem()->getCapabilities()->getMaximumResolution2D();
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextTerrainMaps::CreateArray( const CORE::CString& name, Ogre::Image2& image, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* manager = GetManager();
    if ( GUCEF_NULL == manager )
    {
        problem = "there is no render system";
        return GUCEF_NULL;
    }
    const UInt32 limit = GetMaxSize();
    if ( image.getWidth() > limit || image.getHeight() > limit )
    {
        problem = "the picture " + name + " has more than the " + CORE::ToString( limit ) + " texels a side that the render system can have";
        return GUCEF_NULL;
    }
    Ogre::TextureGpu* texture = GUCEF_NULL;
    try
    {
        texture = manager->createTexture( name.C_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
        texture->setResolution( image.getWidth(), image.getHeight(), image.getNumSlices() );
        texture->setNumMipmaps( image.getNumMipmaps() );
        texture->setPixelFormat( image.getPixelFormat() );
        texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
        for ( UInt8 m=0; m<image.getNumMipmaps(); ++m )
            image.uploadTo( texture, m, m );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the texture " + name + " cannot be made: " + CORE::CString( e.getFullDescription().c_str() );
        Destroy( texture );
    }
    return texture;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainMaps::Destroy( Ogre::TextureGpu*& texture )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* manager = GetManager();
    if ( GUCEF_NULL != texture && GUCEF_NULL != manager )
        manager->destroyTexture( texture );
    texture = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextTerrainMaps::CreateHeights( const CORE::CString& name, const CTerrainHeightField& field, CORE::CString& problem )
{GUCEF_TRACE;

    const bool isShort = IsSupported( Ogre::PFG_R16_UNORM );
    Ogre::Image2 image;
    image.createEmptyImage( field.GetColumns(), field.GetRows(), 1, Ogre::TextureTypes::Type2DArray, isShort ? Ogre::PFG_R16_UNORM : Ogre::PFG_R32_FLOAT );
    const Ogre::TextureBox box = image.getData( 0 );
    for ( UInt32 z=0; z<field.GetRows(); ++z )
    {
        const UInt16* from = field.GetHeights() + (size_t) z * field.GetColumns();
        if ( isShort )
        {
            memcpy( box.at( 0, z, 0 ), from, field.GetColumns() * sizeof( UInt16 ) );
            continue;
        }
        Float32* to = static_cast< Float32* >( box.at( 0, z, 0 ) );
        for ( UInt32 x=0; x<field.GetColumns(); ++x )
            to[ x ] = (Float32) from[ x ] / 65535.0f;
    }
    return CreateArray( name, image, problem );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextTerrainMaps::CreateNormals( const CORE::CString& name, const CTerrainHeightField& field, CORE::CString& problem )
{GUCEF_TRACE;

    const UInt32 columns = field.GetColumns(), rows = field.GetRows();
    const UInt32 size = columns > rows ? columns : rows;
    // the 16 bits are without a sign, with 0 at 32768: a flat ground has the exact value
    const bool isWide = size <= WideNormalLimit && IsSupported( Ogre::PFG_RG16_UNORM );
    const Float32 scale = isWide ? 32767.0f : 127.0f;
    Ogre::Image2 image;
    image.createEmptyImage( columns, rows, 1, Ogre::TextureTypes::Type2DArray, isWide ? Ogre::PFG_RG16_UNORM : Ogre::PFG_RG8_SNORM,
                            Ogre::PixelFormatGpuUtils::getMaxMipmapCount( columns, rows ) );
    typedef GUCEF::vector< Float32 > TFloatVector;
    TFloatVector values( (size_t) columns * rows * 2 );
    for ( UInt32 z=0; z<rows; ++z )
        for ( UInt32 x=0; x<columns; ++x )
        {
            Float32 normal[ 3 ];
            field.GetNormal( (Int32) x, (Int32) z, normal );
            values[ ( (size_t) z * columns + x ) * 2 ] = normal[ 0 ];
            values[ ( (size_t) z * columns + x ) * 2 + 1 ] = normal[ 2 ];
        }
    UInt32 width = columns, height = rows;
    for ( UInt32 m=0; m<image.getNumMipmaps(); ++m )
    {
        if ( m > 0 )
        {
            // the finer values are read ahead of where the smaller picture is written
            const UInt32 nextWidth = width > 1 ? width / 2 : 1, nextHeight = height > 1 ? height / 2 : 1;
            for ( UInt32 z=0; z<nextHeight; ++z )
                for ( UInt32 x=0; x<nextWidth; ++x )
                {
                    const size_t left = x * 2, right = left + 1 < width ? left + 1 : left;
                    const size_t top = (size_t) ( z * 2 ) * width, bottom = z * 2 + 1 < height ? top + width : top;
                    for ( size_t c=0; c<2; ++c )
                    {
                        const Float32 sum = values[ ( top + left ) * 2 + c ] + values[ ( top + right ) * 2 + c ] + values[ ( bottom + left ) * 2 + c ] + values[ ( bottom + right ) * 2 + c ];
                        values[ ( (size_t) z * nextWidth + x ) * 2 + c ] = sum * 0.25f;
                    }
                }
            width = nextWidth;
            height = nextHeight;
        }
        const Ogre::TextureBox box = image.getData( (Ogre::uint8) m );
        for ( UInt32 z=0; z<height; ++z )
        {
            const Float32* from = &values[ (size_t) z * width * 2 ];
            UInt16* wide = static_cast< UInt16* >( box.at( 0, z, 0 ) );
            Int8* narrow = static_cast< Int8* >( box.at( 0, z, 0 ) );
            for ( UInt32 v=0; v<width*2; ++v )
            {
                const Float32 value = from[ v ] * scale + ( from[ v ] < 0.0f ? -0.5f : 0.5f );
                if ( isWide )
                    wide[ v ] = (UInt16) ( (Int32) value + 32768 );
                else
                    narrow[ v ] = (Int8) value;
            }
        }
    }
    return CreateArray( name, image, problem );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextTerrainMaps::CreateHoles( const CORE::CString& name, const UInt8* values, UInt32 columns, UInt32 rows, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::Image2 image;
    image.createEmptyImage( columns, rows, 1, Ogre::TextureTypes::Type2DArray, Ogre::PFG_R8_UNORM );
    const Ogre::TextureBox box = image.getData( 0 );
    for ( UInt32 z=0; z<rows; ++z )
        memcpy( box.at( 0, z, 0 ), values + (size_t) z * columns, columns );
    return CreateArray( name, image, problem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
