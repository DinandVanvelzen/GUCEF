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

#include "OgreCamera.h"
#include "OgreException.h"
#include "OgreImage2.h"
#include "OgreLight.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H
#include "pluginglueOGRENEXT_COgreNextHlmsListener.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainMaps.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMAPS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H
#include "OgreNextPlugin_GucefTerrain_COgreNextDefinedTerrain.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H ? */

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

const UInt32 ComponentCount = 4;
const UInt32 MaxHoleValue = 255;

/** The light that comes first in the scene of those without a place, NULL without one */
const Ogre::Light*
FindDirectionalLight( Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator lights = sceneManager.getMovableObjectIterator( Ogre::LightFactory::FACTORY_TYPE_NAME );
    while ( lights.hasMoreElements() )
    {
        const Ogre::Light* const light = static_cast< const Ogre::Light* >( lights.getNext() );
        if ( Ogre::Light::LT_DIRECTIONAL == light->getType() && light->getVisible() && GUCEF_NULL != light->getParentNode() )
            return light;
    }
    return GUCEF_NULL;
}

bool
HasAny( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( size_t i=0; i<names.size(); ++i )
        if ( !names[ i ].IsNULLOrEmpty() )
            return true;
    return false;
}

CTerrainLayer::EBlending
GetBlending( const CORE::CString& name )
{GUCEF_TRACE;

    if ( CTerrainDefinition::BlendHeight == name )
        return CTerrainLayer::BLENDING_HEIGHT;
    if ( CTerrainDefinition::BlendHeightTransition == name )
        return CTerrainLayer::BLENDING_HEIGHT_TRANSITION;
    return CTerrainDefinition::BlendAlpha == name ? CTerrainLayer::BLENDING_OPACITY : CTerrainLayer::BLENDING_WEIGHT;
}

}

/*-------------------------------------------------------------------------*/

COgreNextDefinedTerrain::COgreNextDefinedTerrain( void )
    : CIOgreNextTerrain()
    , m_sceneManager( GUCEF_NULL )
    , m_terrain()
    , m_graphs()
    , m_shadow()
    , m_name()
    , m_resourceName()
    , m_problems()
    , m_holes()
    , m_holeColumns( 0 )
    , m_isHolePerQuad( true )
    , m_holeThreshold( 0.5f )
    , m_hasShadow( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextDefinedTerrain::~COgreNextDefinedTerrain()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
COgreNextDefinedTerrain::AddProblem( const CORE::CString& problem )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextDefinedTerrain: " << m_name << ": " << problem );
    m_problems.push_back( problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDefinedTerrain::ReadHeights( const CTerrainDefinition& definition, const CORE::CString& resourceGroup, const Ogre::Vector3& origin, CTerrainHeightField& field, CORE::CString& problem )
{GUCEF_TRACE;

    const UInt32 columns = definition.pagesX * definition.pageQuads + 1, rows = definition.pagesZ * definition.pageQuads + 1;
    CTerrainHeightField::THeightVector heights( (size_t) columns * rows );
    // the values of a terrain with a negative scale are turned around, so that the largest one is the highest place
    const bool isTurned = definition.heightScale < 0.0f;
    try
    {
        const Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( definition.heightFile.C_String(), resourceGroup.C_String() );
        const size_t rowSize = (size_t) definition.columns * 2;
        bool isComplete = stream->size() == rowSize * definition.rows;
        TByteVector bytes( rowSize );
        for ( UInt32 z=0; z<rows && isComplete; ++z )
        {
            isComplete = stream->read( &bytes[ 0 ], rowSize ) == rowSize;
            for ( UInt32 x=0; x<columns; ++x )
            {
                const UInt16 value = (UInt16) ( bytes[ (size_t) x * 2 ] | ( bytes[ (size_t) x * 2 + 1 ] << 8 ) );
                heights[ (size_t) z * columns + x ] = isTurned ? (UInt16) ( 65535 - value ) : value;
            }
        }
        if ( !isComplete )
        {
            problem = "the heights file " + definition.heightFile + " is not " + CORE::ToString( definition.columns ) + " x " + CORE::ToString( definition.rows ) + " samples of 16 bits";
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the heights file " + definition.heightFile + " cannot be read: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
    const Float32 range = definition.heightScale * 65535.0f;
    if ( !field.Set( columns, rows, heights ) )
    {
        problem = "the heights file " + definition.heightFile + " does not fit";
        return false;
    }
    field.SetPlace( (Float32) origin.x, (Float32) origin.y + definition.heightBias + ( isTurned ? range : 0.0f ), (Float32) origin.z, isTurned ? -range : range, definition.spacing );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDefinedTerrain::ReadBytes( const CORE::CString& name, const CORE::CString& resourceGroup, TByteVector& bytes, UInt32& width, UInt32& height, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        Ogre::Image2 image;
        image.load( name.C_String(), resourceGroup.C_String() );
        width = image.getWidth();
        height = image.getHeight();
        const Ogre::PixelFormatGpu format = image.getPixelFormat();
        const UInt32 step = Ogre::PixelFormatGpuUtils::isCompressed( format ) ? 0 : Ogre::PixelFormatGpuUtils::getBytesPerPixel( format );
        if ( 0 == step || step != Ogre::PixelFormatGpuUtils::getNumberOfComponents( format ) )
        {
            problem = "the picture " + name + " has not 8 bits for each component";
            return false;
        }
        const Ogre::PixelFormatGpu family = Ogre::PixelFormatGpuUtils::getFamily( format );
        const UInt32 red = Ogre::PixelFormatGpuUtils::getFamily( Ogre::PFG_BGRA8_UNORM ) == family || Ogre::PixelFormatGpuUtils::getFamily( Ogre::PFG_BGRX8_UNORM ) == family ? 2 : 0;
        bytes.resize( (size_t) width * height );
        const Ogre::TextureBox box = image.getData( 0 );
        for ( UInt32 y=0; y<height; ++y )
        {
            const UInt8* from = static_cast< const UInt8* >( box.at( 0, y, 0 ) ) + red;
            for ( UInt32 x=0; x<width; ++x, from+=step )
                bytes[ (size_t) y * width + x ] = *from;
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the picture " + name + " cannot be read: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDefinedTerrain::Create( Ogre::SceneManager& sceneManager, const CTerrainDefinition& definition, const CORE::CString& resourceGroup, const Ogre::Vector3& origin, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( !definition.Validate( problem ) )
        return false;
    CTerrainHeightField field;
    if ( !ReadHeights( definition, resourceGroup, origin, field, problem ) )
        return false;
    static UInt32 counter = 0;
    m_name = definition.name;
    m_resourceName = "GucefTerrain" + CORE::ToString( ++counter ) + "/" + definition.name;
    m_sceneManager = &sceneManager;
    COgreNextHlmsPbs* const hlms = COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    if ( !m_terrain.Create( sceneManager, m_resourceName, field, definition.pageQuads, (UInt32) definition.layers.size(), problem ) )
    {
        Destroy();
        return false;
    }
    try
    {
        MakeWeights( definition, resourceGroup );
        MakeHoles( definition, resourceGroup );
        MakeLayers( definition, resourceGroup );
        m_terrain.GetMaterial().Apply();
        if ( definition.castShadows )
        {
            CORE::CString reason;
            m_hasShadow = m_shadow.Create( sceneManager, m_terrain.GetHeights(), hlms->getRenderSystem()->getTextureGpuManager()->findTextureNoThrow( ( m_resourceName + "/heights" ).C_String() ),
                                           COgreNextTerrainShadow::DefaultMaxSize, reason );
            if ( m_hasShadow )
                hlms->GetListener().AddFeature( m_shadow );
            else
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextDefinedTerrain: " << m_name << " is in the shadow maps, because " << reason );
                m_terrain.SetCastShadows( true );
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the terrain " + definition.name + " cannot be made: " + CORE::CString( e.getFullDescription().c_str() );
        Destroy();
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextDefinedTerrain: made the terrain " << m_name << ": " << (UInt32) definition.pages.size() << " pages, " << (UInt32) definition.layers.size() << " layers, " << m_graphs.GetCount() << " graphs" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDefinedTerrain::MakeWeights( const CTerrainDefinition& definition, const CORE::CString& resourceGroup )
{GUCEF_TRACE;

    const UInt32 perSlice = COgreNextTerrainMaterial::WeightsPerSlice, maxLayers = COgreNextTerrainMaterial::MaxPageLayers;
    typedef GUCEF::vector< TByteVector > TPictureVector;
    COgreNextTerrainMaterial& material = m_terrain.GetMaterial();
    TPictureVector pictures;            // the weights of the pages one after the other
    GUCEF::vector< UInt32 > sizes;
    GUCEF::vector< UInt32 > places;     // four times the slice and the component, for each picture
    UInt32 size = 0, slices = 0;
    for ( size_t p=0; p<definition.pages.size(); ++p )
    {
        const CTerrainDefinition::CPage& page = definition.pages[ p ];
        UInt32 count = (UInt32) page.GetLayers().size();
        if ( count > maxLayers )
        {
            AddProblem( "the page " + CORE::ToString( page.GetX() ) + ", " + CORE::ToString( page.GetZ() ) + " is drawn with the first " + CORE::ToString( maxLayers ) + " of its " + CORE::ToString( count ) + " layers" );
            count = maxLayers;
        }
        material.SetPage( page.GetZ() * definition.pagesX + page.GetX(), &page.GetLayers()[ 0 ], count, slices );
        for ( UInt32 l=1; l<count; ++l )
        {
            TByteVector bytes;
            UInt32 width = 0, height = 0;
            CORE::CString problem;
            if ( !ReadBytes( page.GetBlend()[ l-1 ], resourceGroup, bytes, width, height, problem ) )
            {
                AddProblem( problem );
                continue;
            }
            if ( width != height )
            {
                AddProblem( "the weights " + page.GetBlend()[ l-1 ] + " are not square" );
                continue;
            }
            pictures.push_back( TByteVector() );
            pictures.back().swap( bytes );
            sizes.push_back( width );
            places.push_back( ( slices + ( l-1 ) / perSlice ) * perSlice + ( l-1 ) % perSlice );
            size = width > size ? width : size;
        }
        slices += ( count + perSlice - 2 ) / perSlice;
    }
    if ( 0 == slices )
        return;
    if ( size < 2 )
        size = 2;
    Ogre::Image2 image;
    image.createEmptyImage( size, size, slices, Ogre::TextureTypes::Type2DArray, Ogre::PFG_RGBA8_UNORM );
    const Ogre::TextureBox box = image.getData( 0 );
    for ( UInt32 s=0; s<slices; ++s )
        for ( UInt32 y=0; y<size; ++y )
            memset( box.at( 0, y, s ), 0, size * ComponentCount );
    for ( size_t i=0; i<pictures.size(); ++i )
    {
        // the corners of a smaller picture stay on the corners of the page
        const UInt32 from = sizes[ i ];
        const TByteVector& bytes = pictures[ i ];
        const Float32 step = (Float32) ( from - 1 ) / (Float32) ( size - 1 );
        for ( UInt32 y=0; y<size; ++y )
        {
            UInt8* to = static_cast< UInt8* >( box.at( 0, y, places[ i ] / perSlice ) ) + places[ i ] % perSlice;
            if ( from == size )
            {
                for ( UInt32 x=0; x<size; ++x, to+=ComponentCount )
                    *to = bytes[ (size_t) y * size + x ];
                continue;
            }
            const Float32 placeY = (Float32) y * step;
            const UInt32 top = (UInt32) placeY, bottom = top + 1 < from ? top + 1 : top;
            const Float32 shareY = placeY - (Float32) top;
            for ( UInt32 x=0; x<size; ++x, to+=ComponentCount )
            {
                const Float32 placeX = (Float32) x * step;
                const UInt32 left = (UInt32) placeX < from ? (UInt32) placeX : from - 1, right = left + 1 < from ? left + 1 : left;
                const Float32 shareX = placeX - (Float32) left;
                const Float32 upper = (Float32) bytes[ (size_t) top * from + left ] * ( 1.0f - shareX ) + (Float32) bytes[ (size_t) top * from + right ] * shareX;
                const Float32 lower = (Float32) bytes[ (size_t) bottom * from + left ] * ( 1.0f - shareX ) + (Float32) bytes[ (size_t) bottom * from + right ] * shareX;
                *to = (UInt8) ( upper * ( 1.0f - shareY ) + lower * shareY + 0.5f );
            }
        }
    }
    CORE::CString problem;
    Ogre::TextureGpu* const weights = COgreNextTerrainMaps::CreateArray( m_resourceName + "/weights", image, problem );
    if ( GUCEF_NULL == weights )
    {
        AddProblem( problem );
        return;
    }
    m_terrain.OwnTexture( weights );
    material.SetWeights( weights );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDefinedTerrain::MakeHoles( const CTerrainDefinition& definition, const CORE::CString& resourceGroup )
{GUCEF_TRACE;

    bool hasHoles = false;
    for ( size_t p=0; p<definition.pages.size(); ++p )
        hasHoles = hasHoles || !definition.pages[ p ].GetHoles().IsNULLOrEmpty();
    if ( !hasHoles )
        return;
    const UInt32 quads = definition.pageQuads, side = definition.holesPerQuad ? quads : quads + 1, extra = side - quads;
    const UInt32 columns = definition.pagesX * quads + extra, rows = definition.pagesZ * quads + extra;
    m_isHolePerQuad = definition.holesPerQuad;
    m_holeThreshold = (Float32) definition.GetHoleMinimum() / (Float32) MaxHoleValue;
    m_holeColumns = columns;
    m_holes.assign( (size_t) columns * rows, 0 );
    for ( size_t p=0; p<definition.pages.size(); ++p )
    {
        const CTerrainDefinition::CPage& page = definition.pages[ p ];
        if ( page.GetHoles().IsNULLOrEmpty() )
            continue;
        TByteVector bytes;
        UInt32 width = 0, height = 0;
        CORE::CString problem;
        if ( !ReadBytes( page.GetHoles(), resourceGroup, bytes, width, height, problem ) || width != side || height != side )
        {
            AddProblem( problem.IsNULLOrEmpty() ? "the holes " + page.GetHoles() + " are not " + CORE::ToString( side ) + " texels square" : problem );
            continue;
        }
        for ( UInt32 z=0; z<side; ++z )
            for ( UInt32 x=0; x<side; ++x )
            {
                // the vertices on the border of two pages are in the pictures of both
                UInt8& hole = m_holes[ (size_t) ( page.GetZ() * quads + z ) * columns + page.GetX() * quads + x ];
                const UInt8 value = bytes[ (size_t) z * side + x ];
                hole = value > hole ? value : hole;
            }
    }
    CORE::CString problem;
    Ogre::TextureGpu* const holes = COgreNextTerrainMaps::CreateHoles( m_resourceName + "/holes", &m_holes[ 0 ], columns, rows, problem );
    if ( GUCEF_NULL == holes )
    {
        AddProblem( problem );
        m_holes.clear();
        return;
    }
    m_terrain.OwnTexture( holes );
    // half a step below the lowest value of a hole, so that it is one with any rounding
    m_terrain.GetMaterial().SetHoles( holes, m_isHolePerQuad, m_holeThreshold - ( m_isHolePerQuad ? 0.5f / (Float32) MaxHoleValue : 0.0f ) );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextDefinedTerrain::MakeCompressedPictures( const CORE::CString& name, const TNameVector& pictures, const CORE::CString& resourceGroup, bool isColour )
{GUCEF_TRACE;

    for ( size_t i=0; i<pictures.size(); ++i )
        if ( pictures[ i ].IsNULLOrEmpty() )
            return GUCEF_NULL;
    Ogre::TextureGpuManager* const manager = m_sceneManager->getDestinationRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* texture = GUCEF_NULL;
    try
    {
        for ( size_t i=0; i<pictures.size(); ++i )
        {
            Ogre::Image2 image;
            image.load( pictures[ i ].C_String(), resourceGroup.C_String() );
            const Ogre::PixelFormatGpu format = isColour ? Ogre::PixelFormatGpuUtils::getEquivalentSRGB( image.getPixelFormat() ) : Ogre::PixelFormatGpuUtils::getEquivalentLinear( image.getPixelFormat() );
            if ( GUCEF_NULL == texture )
            {
                if ( !manager->checkSupport( format, Ogre::TextureTypes::Type2DArray, 0 ) )
                    return GUCEF_NULL;
                texture = manager->createTexture( name.C_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
                texture->setResolution( image.getWidth(), image.getHeight(), (Ogre::uint32) pictures.size() );
                texture->setNumMipmaps( image.getNumMipmaps() );
                texture->setPixelFormat( format );
                texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
                texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
            }
            if ( image.getWidth() != texture->getWidth() || image.getHeight() != texture->getHeight() || image.getNumMipmaps() != texture->getNumMipmaps() || format != texture->getPixelFormat() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextDefinedTerrain: " << m_name << ": the compressed picture " << pictures[ i ] << " is not like that of the first layer, the others are used" );
                COgreNextTerrainMaps::Destroy( texture );
                return GUCEF_NULL;
            }
            for ( UInt8 m=0; m<image.getNumMipmaps(); ++m )
                image.uploadTo( texture, m, m, (Ogre::uint32) i, 1 );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextDefinedTerrain: " << m_name << ": the compressed pictures cannot be used, the others are: " << e.getFullDescription() );
        COgreNextTerrainMaps::Destroy( texture );
    }
    return texture;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextDefinedTerrain::MakePictures( const CORE::CString& name, const TNameVector& pictures, const TNameVector& compressedPictures, const CORE::CString& resourceGroup, UInt32 size, const UInt8 fill[ 4 ], bool isColour )
{GUCEF_TRACE;

    if ( !HasAny( pictures ) && !HasAny( compressedPictures ) )
        return GUCEF_NULL;
    Ogre::TextureGpu* texture = MakeCompressedPictures( name, compressedPictures, resourceGroup, isColour );
    if ( GUCEF_NULL != texture )
    {
        m_terrain.OwnTexture( texture );
        return texture;
    }

    GUCEF::vector< Ogre::Image2* > images( pictures.size(), (Ogre::Image2*) GUCEF_NULL );
    UInt32 largest = 1;
    for ( size_t i=0; i<pictures.size(); ++i )
    {
        if ( pictures[ i ].IsNULLOrEmpty() )
            continue;
        images[ i ] = OGRE_NEW Ogre::Image2();
        CORE::CString problem;
        try
        {
            images[ i ]->load( pictures[ i ].C_String(), resourceGroup.C_String() );
            if ( Ogre::PixelFormatGpuUtils::isCompressed( images[ i ]->getPixelFormat() ) )
                problem = "it is compressed";
        }
        catch ( const Ogre::Exception& e )
        {
            problem = CORE::CString( e.getDescription().c_str() );
        }
        if ( !problem.IsNULLOrEmpty() )
        {
            AddProblem( "the picture " + pictures[ i ] + " cannot be used: " + problem );
            OGRE_DELETE images[ i ];
            images[ i ] = GUCEF_NULL;
            continue;
        }
        const UInt32 side = images[ i ]->getWidth() > images[ i ]->getHeight() ? images[ i ]->getWidth() : images[ i ]->getHeight();
        while ( largest < side )
            largest *= 2;
    }
    if ( size > 0 )
        largest = size;
    const UInt32 limit = COgreNextTerrainMaps::GetMaxSize();
    largest = limit > 0 && largest > limit ? limit : largest;

    try
    {
        texture = m_sceneManager->getDestinationRenderSystem()->getTextureGpuManager()->createTexture( name.C_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
        texture->setResolution( largest, largest, (Ogre::uint32) pictures.size() );
        texture->setNumMipmaps( Ogre::PixelFormatGpuUtils::getMaxMipmapCount( largest, largest ) );
        texture->setPixelFormat( isColour ? Ogre::PFG_RGBA8_UNORM_SRGB : Ogre::PFG_RGBA8_UNORM );
        texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );
        for ( size_t i=0; i<pictures.size(); ++i )
        {
            Ogre::Image2 slice;
            slice.createEmptyImage( GUCEF_NULL != images[ i ] ? images[ i ]->getWidth() : largest, GUCEF_NULL != images[ i ] ? images[ i ]->getHeight() : largest, 1, Ogre::TextureTypes::Type2D, Ogre::PFG_RGBA8_UNORM );
            Ogre::TextureBox box = slice.getData( 0 );
            if ( GUCEF_NULL != images[ i ] )
            {
                Ogre::PixelFormatGpuUtils::bulkPixelConversion( images[ i ]->getData( 0 ), Ogre::PixelFormatGpuUtils::getEquivalentLinear( images[ i ]->getPixelFormat() ), box, Ogre::PFG_RGBA8_UNORM );
                OGRE_DELETE images[ i ];
                images[ i ] = GUCEF_NULL;
                if ( slice.getWidth() != largest || slice.getHeight() != largest )
                    slice.resize( largest, largest, Ogre::Image2::FILTER_BILINEAR );
            }
            else
            {
                for ( UInt32 y=0; y<largest; ++y )
                    for ( UInt32 x=0; x<largest; ++x )
                        memcpy( box.at( x, y, 0 ), fill, ComponentCount );
            }
            slice.generateMipmaps( isColour, Ogre::Image2::FILTER_BILINEAR );
            for ( UInt8 m=0; m<slice.getNumMipmaps() && m<texture->getNumMipmaps(); ++m )
                slice.uploadTo( texture, m, m, (Ogre::uint32) i, 1 );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        AddProblem( "the pictures of the layers cannot be used: " + CORE::CString( e.getFullDescription().c_str() ) );
        COgreNextTerrainMaps::Destroy( texture );
    }
    for ( size_t i=0; i<images.size(); ++i )
        OGRE_DELETE images[ i ];
    m_terrain.OwnTexture( texture );
    return texture;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDefinedTerrain::MakeLayers( const CTerrainDefinition& definition, const CORE::CString& resourceGroup )
{GUCEF_TRACE;

    static const UInt8 colourFill[ ComponentCount ] = { 255, 255, 255, 0 };
    static const UInt8 normalFill[ ComponentCount ] = { 128, 128, 255, 255 };   // flat, the largest height
    static const UInt8 surfaceFill[ ComponentCount ] = { 0, 255, 255, 255 };
    COgreNextTerrainMaterial& material = m_terrain.GetMaterial();
    TNameVector pictures[ 3 ], compressedPictures[ 3 ];
    for ( size_t l=0; l<definition.layers.size(); ++l )
    {
        const CTerrainDefinition::CLayer& layer = definition.layers[ l ];
        pictures[ 0 ].push_back( layer.GetAlbedoSpecular() );
        pictures[ 1 ].push_back( layer.GetNormalHeight() );
        pictures[ 2 ].push_back( layer.GetSurface() );
        compressedPictures[ 0 ].push_back( layer.GetAlbedoSpecularSlice() );
        compressedPictures[ 1 ].push_back( layer.GetNormalHeightSlice() );
        compressedPictures[ 2 ].push_back( layer.GetSurfaceSlice() );
    }
    Ogre::TextureGpu* const colours = MakePictures( m_resourceName + "/colours", pictures[ 0 ], compressedPictures[ 0 ], resourceGroup, definition.textureArraySize, colourFill, true );
    Ogre::TextureGpu* const surfaces = MakePictures( m_resourceName + "/surfaces", pictures[ 2 ], compressedPictures[ 2 ], resourceGroup, definition.textureArraySize, surfaceFill, false );
    Ogre::TextureGpu* normals = MakePictures( m_resourceName + "/pictureNormals", pictures[ 1 ], compressedPictures[ 1 ], resourceGroup, definition.textureArraySize, normalFill, false );
    if ( GUCEF_NULL != colours && GUCEF_NULL == normals )
    {
        // the pictures of colour come with normals: flat ones
        Ogre::Image2 image;
        image.createEmptyImage( 1, 1, (Ogre::uint32) definition.layers.size(), Ogre::TextureTypes::Type2DArray, Ogre::PFG_RGBA8_UNORM );
        for ( size_t l=0; l<definition.layers.size(); ++l )
            memcpy( image.getData( 0 ).at( 0, 0, l ), normalFill, ComponentCount );
        CORE::CString problem;
        normals = COgreNextTerrainMaps::CreateArray( m_resourceName + "/flatNormals", image, problem );
        m_terrain.OwnTexture( normals );
    }
    if ( GUCEF_NULL != colours && GUCEF_NULL != normals )
        material.SetPictures( colours, normals, surfaces );

    COgreNextHlmsPbs* const hlms = COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    COgreNextTerrainGraphs::TSlotVector freeSlots;
    material.GetFreeSlots( freeSlots );
    m_graphs.Create( *hlms, freeSlots );
    for ( UInt32 l=0; l<definition.layers.size(); ++l )
    {
        const CTerrainDefinition::CLayer& source = definition.layers[ l ];
        CTerrainLayer layer;
        layer.SetRepeat( source.GetRepeat(), source.GetRepeatZ() > 0.0f ? source.GetRepeatZ() : source.GetRepeat() );
        layer.SetOffset( source.GetOffset( 0 ), source.GetOffset( 1 ) );
        layer.SetRotation( source.GetRotation() );
        layer.SetBlending( GetBlending( source.GetBlend() ), source.GetHeightTransition() );
        layer.SetSlice( l );
        layer.SetHasSurface( GUCEF_NULL != surfaces && !source.GetSurface().IsNULLOrEmpty() );
        if ( !source.GetMaterialGraph().IsNULLOrEmpty() )
        {
            CORE::CString problem;
            const UInt32 number = m_graphs.GetCount();
            if ( m_graphs.Add( source.GetMaterialGraph(), resourceGroup, l, problem ) )
                layer.SetGraph( (Int32) number );
            else
                AddProblem( "the layer " + source.GetName() + " is drawn with its pictures instead of its material graph: " + problem );
        }
        material.SetLayer( l, layer );
    }
    material.SetGraphs( m_graphs.GetCount() > 0 ? &m_graphs : GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDefinedTerrain::Destroy( void )
{GUCEF_TRACE;

    if ( m_hasShadow )
    {
        COgreNextHlmsPbs* const hlms = COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
        if ( GUCEF_NULL != hlms )
            hlms->GetListener().RemoveFeature( m_shadow );
    }
    m_hasShadow = false;
    m_shadow.Destroy();
    m_terrain.Destroy();
    m_graphs.Clear();
    m_holes.clear();
    m_problems.clear();
    m_name.Clear();
    m_resourceName.Clear();
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreNextTerrain&
COgreNextDefinedTerrain::GetTerrain( void )
{GUCEF_TRACE;

    return m_terrain;
}

/*-------------------------------------------------------------------------*/

COgreNextTerrainShadow&
COgreNextDefinedTerrain::GetShadow( void )
{GUCEF_TRACE;

    return m_shadow;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDefinedTerrain::GetGraphCount( void ) const
{GUCEF_TRACE;

    return m_graphs.GetCount();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextDefinedTerrain::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDefinedTerrain::Update( const Ogre::Camera& camera )
{GUCEF_TRACE;

    if ( !m_terrain.IsCreated() )
        return;
    m_terrain.Update( camera );
    m_graphs.Update();
    if ( !m_hasShadow || !m_shadow.IsEnabled() )
        return;
    CORE::CString problem;
    if ( !m_shadow.Update( FindDirectionalLight( *m_sceneManager ), problem ) )
    {
        // one that fails is not tried at every frame
        m_shadow.SetActive( false );
        m_terrain.SetCastShadows( true );
        AddProblem( problem );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextDefinedTerrain::SetVisible( bool isVisible )
{GUCEF_TRACE;

    m_terrain.SetVisible( isVisible );
    if ( m_hasShadow )
        m_shadow.SetActive( isVisible );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDefinedTerrain::IsHole( Float32 column, Float32 row ) const
{GUCEF_TRACE;

    if ( m_holes.empty() )
        return false;
    const Int32 lastColumn = (Int32) m_holeColumns - 1, lastRow = (Int32) ( m_holes.size() / m_holeColumns ) - 1;
    const Int32 left = (Int32) column < lastColumn ? (Int32) column : lastColumn, top = (Int32) row < lastRow ? (Int32) row : lastRow;
    const Float32 first = m_holes[ (size_t) top * m_holeColumns + left ];
    if ( m_isHolePerQuad )
        return first >= m_holeThreshold * (Float32) MaxHoleValue - 0.5f;
    const Int32 right = left < lastColumn ? left + 1 : left, bottom = top < lastRow ? top + 1 : top;
    const Float32 shareX = column - (Float32) left, shareZ = row - (Float32) top;
    const Float32 upper = first * ( 1.0f - shareX ) + (Float32) m_holes[ (size_t) top * m_holeColumns + right ] * shareX;
    const Float32 lower = (Float32) m_holes[ (size_t) bottom * m_holeColumns + left ] * ( 1.0f - shareX ) + (Float32) m_holes[ (size_t) bottom * m_holeColumns + right ] * shareX;
    return upper * ( 1.0f - shareZ ) + lower * shareZ >= m_holeThreshold * (Float32) MaxHoleValue;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDefinedTerrain::GetHeight( Float32 worldX, Float32 worldZ, Float32& height ) const
{GUCEF_TRACE;

    const CTerrainHeightField& field = m_terrain.GetHeights();
    if ( !field.IsInside( worldX, worldZ ) || IsHole( ( worldX - field.GetX() ) / field.GetSpacing(), ( worldZ - field.GetZ() ) / field.GetSpacing() ) )
        return false;
    height = field.GetHeightAt( worldX, worldZ );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDefinedTerrain::GetBounds( Ogre::Vector3& lowest, Ogre::Vector3& highest ) const
{GUCEF_TRACE;

    const CTerrainHeightField& field = m_terrain.GetHeights();
    lowest = highest = Ogre::Vector3::ZERO;
    if ( field.IsEmpty() )
        return;
    Float32 low = 0.0f, high = 0.0f;
    field.GetBounds( low, high );
    lowest = Ogre::Vector3( field.GetX(), low, field.GetZ() );
    highest = Ogre::Vector3( field.GetX() + (Float32) ( field.GetColumns() - 1 ) * field.GetSpacing(), high, field.GetZ() + (Float32) ( field.GetRows() - 1 ) * field.GetSpacing() );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextDefinedTerrain::GetProblems( void ) const
{GUCEF_TRACE;

    return m_problems;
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
