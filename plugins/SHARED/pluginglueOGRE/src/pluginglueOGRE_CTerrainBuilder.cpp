/*
 *  pluginglueOGRE: Builds an Ogre terrain group from a terrain definition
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
#include "OgreSceneManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"
#include "OgreImage.h"
#include "OgreComponents.h"

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
#include "OgreTerrain.h"
#include "OgreTerrainGroup.h"
#include "OgreTerrainLayerBlendMap.h"
#include "OgreTerrainMaterialGeneratorA.h"
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#include "pluginglueOGRE_CGupTerrainMaterialGenerator.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H ? */

#include "pluginglueOGRE_CTerrainBuilder.h"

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

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
namespace {

Ogre::TerrainGlobalOptions* g_options = GUCEF_NULL;
UInt32 g_groupCount = 0;                    /**< the terrain groups that are built and not yet destroyed */

/**
 *  The global options of the Ogre terrain, made on first use, with the material generator of the terrain definitions
 *  (CGupTerrainMaterialGenerator) and the level of detail and shadow casting of 'definition'
 */
void
EnsureGlobalOptions( const CTerrainDefinition& definition )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::TerrainGlobalOptions::getSingletonPtr() )
        g_options = OGRE_NEW Ogre::TerrainGlobalOptions();
    Ogre::TerrainGlobalOptions* options = Ogre::TerrainGlobalOptions::getSingletonPtr();
    if ( GUCEF_NULL == CGupTerrainMaterialGenerator::GetDefault() )
        options->setDefaultMaterialGenerator( Ogre::TerrainMaterialGeneratorPtr( OGRE_NEW CGupTerrainMaterialGenerator() ) );
    options->setMaxPixelError( definition.maxPixelError > 0.0f ? (Ogre::Real) definition.maxPixelError : 8.0f );
    options->setCompositeMapDistance( definition.compositeMapDistance > 0.0f ? (Ogre::Real) definition.compositeMapDistance : 3000.0f );
    options->setCastsDynamicShadows( definition.castShadows );
    options->setLayerBlendMapSize( (Ogre::uint16) definition.pageQuads );
    Ogre::TerrainMaterialGeneratorA::SM2Profile* profile =
        dynamic_cast< Ogre::TerrainMaterialGeneratorA::SM2Profile* >( options->getDefaultMaterialGenerator()->getActiveProfile() );
    if ( GUCEF_NULL != profile )
    {
        profile->setLayerNormalMappingEnabled( true );
        profile->setLayerParallaxMappingEnabled( false );
        profile->setLayerSpecularMappingEnabled( true );
    }
}

/** The grey image as bytes, row 0 first; false when it is not a square of 'size' pixels */
bool
ReadBlendImage( const CORE::CString& name, const CORE::CString& group, GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        Ogre::Image image;
        image.load( name.STL_String(), group.STL_String() );
        if ( image.getWidth() != image.getHeight() || 0 == image.getWidth() )
        {
            problem = "the blend image " + name + " is not a square";
            return false;
        }
        size = (UInt32) image.getWidth();
        bytes.resize( (size_t) size * size );
        for ( UInt32 y=0; y<size; ++y )
            for ( UInt32 x=0; x<size; ++x )
            {
                const Ogre::Real v = image.getColourAt( x, y, 0 ).r;
                bytes[ (size_t) y * size + x ] = (UInt8) ( v <= 0.0f ? 0 : ( v >= 1.0f ? 255 : (int) ( v * 255.0f + 0.5f ) ) );
            }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the blend image " + name + " cannot be read: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
}

}
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CTerrainBuilder::IsSupported( void )
{GUCEF_TRACE;

    #ifdef OGRE_BUILD_COMPONENT_TERRAIN
    return true;
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

bool
CTerrainBuilder::ReadHeights( const CTerrainDefinition& definition   ,
                              const CORE::CString& resourceGroup     ,
                              GUCEF::vector< UInt16 >& samples       ,
                              CORE::CString& problem                 )
{GUCEF_TRACE;

    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( definition.heightFile.STL_String(), resourceGroup.STL_String() );
        const size_t count = (size_t) definition.columns * definition.rows;
        GUCEF::vector< UInt8 > bytes( count * 2 );
        if ( stream->size() != bytes.size() || ( !bytes.empty() && stream->read( &bytes[ 0 ], bytes.size() ) != bytes.size() ) )
        {
            problem = "the heights file " + definition.heightFile + " is not " + CORE::CString( CORE::UInt32ToString( definition.columns ) ) + " x " +
                      CORE::UInt32ToString( definition.rows ) + " samples of 16 bits";
            return false;
        }
        samples.resize( count );
        for ( size_t i=0; i<count; ++i )
            samples[ i ] = (UInt16) ( (UInt16) bytes[ i*2 ] | ( (UInt16) bytes[ i*2 + 1 ] << 8 ) );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the heights file " + definition.heightFile + " cannot be read: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CTerrainBuilder::ComputePageHeights( const CTerrainDefinition& definition        ,
                                     const GUCEF::vector< UInt16 >& samples      ,
                                     UInt32 pageX                                ,
                                     UInt32 pageZ                                ,
                                     GUCEF::vector< Float32 >& out               )
{GUCEF_TRACE;

    const UInt32 q = definition.pageQuads;
    const UInt32 side = q + 1;
    out.assign( (size_t) side * side, definition.heightBias );
    for ( UInt32 y=0; y<side; ++y )
    {
        const UInt32 row = pageZ * q + q - y;
        for ( UInt32 x=0; x<side; ++x )
        {
            const UInt32 column = pageX * q + x;
            const size_t index = (size_t) row * definition.columns + column;
            if ( column < definition.columns && row < definition.rows && index < samples.size() )
                out[ (size_t) y * side + x ] = definition.heightBias + definition.heightScale * (Float32) samples[ index ];
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTerrainBuilder::GetBounds( const CTerrainDefinition& definition        ,
                            const GUCEF::vector< UInt16 >& samples      ,
                            const Ogre::Vector3& origin                 ,
                            Ogre::Vector3& minimum                      ,
                            Ogre::Vector3& maximum                      )
{GUCEF_TRACE;

    const UInt32 lastColumn = definition.pagesX * definition.pageQuads;
    const UInt32 lastRow = definition.pagesZ * definition.pageQuads;
    UInt16 low = 65535, high = 0;
    for ( UInt32 r=0; r<=lastRow && r<definition.rows; ++r )
        for ( UInt32 c=0; c<=lastColumn && c<definition.columns; ++c )
        {
            const size_t index = (size_t) r * definition.columns + c;
            if ( index >= samples.size() )
                continue;
            if ( samples[ index ] < low )
                low = samples[ index ];
            if ( samples[ index ] > high )
                high = samples[ index ];
        }
    if ( low > high )
        low = high = 0;
    const Float32 a = definition.heightBias + definition.heightScale * (Float32) low;
    const Float32 b = definition.heightBias + definition.heightScale * (Float32) high;
    minimum = Ogre::Vector3( origin.x, origin.y + ( a < b ? a : b ), origin.z );
    maximum = Ogre::Vector3( origin.x + (Float32) lastColumn * definition.spacing, origin.y + ( a < b ? b : a ), origin.z + (Float32) lastRow * definition.spacing );
}

/*-------------------------------------------------------------------------*/

void
CTerrainBuilder::GetPageSlot( UInt32 pageX, UInt32 pageZ, long& slotX, long& slotY )
{GUCEF_TRACE;

    slotX = (long) pageX;
    slotY = -(long) pageZ;
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CTerrainBuilder::GetGroupOrigin( const Ogre::Vector3& nodeOrigin, UInt32 pageQuads, Float32 spacing )
{GUCEF_TRACE;

    const Ogre::Real half = (Ogre::Real) pageQuads * spacing * 0.5f;
    return Ogre::Vector3( nodeOrigin.x + half, nodeOrigin.y, nodeOrigin.z + half );
}

/*-------------------------------------------------------------------------*/

void
CTerrainBuilder::ResampleBlend( const GUCEF::vector< UInt8 >& source, UInt32 sourceSize, UInt32 targetSize, GUCEF::vector< Float32 >& out )
{GUCEF_TRACE;

    out.assign( (size_t) targetSize * targetSize, 0.0f );
    if ( 0 == sourceSize || 0 == targetSize || source.size() < (size_t) sourceSize * sourceSize )
        return;
    const Float32 step = targetSize > 1 ? (Float32) ( sourceSize - 1 ) / (Float32) ( targetSize - 1 ) : 0.0f;
    for ( UInt32 y=0; y<targetSize; ++y )
    {
        const Float32 fy = (Float32) y * step;
        UInt32 y0 = (UInt32) fy;
        if ( y0 > sourceSize - 1 )
            y0 = sourceSize - 1;
        const UInt32 y1 = y0 + 1 < sourceSize ? y0 + 1 : y0;
        const Float32 ty = fy - (Float32) y0;
        for ( UInt32 x=0; x<targetSize; ++x )
        {
            const Float32 fx = (Float32) x * step;
            UInt32 x0 = (UInt32) fx;
            if ( x0 > sourceSize - 1 )
                x0 = sourceSize - 1;
            const UInt32 x1 = x0 + 1 < sourceSize ? x0 + 1 : x0;
            const Float32 tx = fx - (Float32) x0;
            const Float32 a = (Float32) source[ (size_t) y0 * sourceSize + x0 ] * ( 1.0f - tx ) + (Float32) source[ (size_t) y0 * sourceSize + x1 ] * tx;
            const Float32 b = (Float32) source[ (size_t) y1 * sourceSize + x0 ] * ( 1.0f - tx ) + (Float32) source[ (size_t) y1 * sourceSize + x1 ] * tx;
            out[ (size_t) y * targetSize + x ] = ( a * ( 1.0f - ty ) + b * ty ) / 255.0f;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CTerrainBuilder::Build( const CTerrainDefinition& definition   ,
                        const CORE::CString& resourceGroup     ,
                        Ogre::SceneManager& sceneManager       ,
                        const Ogre::Vector3& origin            ,
                        Ogre::TerrainGroup*& group             ,
                        CORE::CString& problem                 )
{GUCEF_TRACE;

    group = GUCEF_NULL;
    if ( !definition.Validate( problem ) )
        return false;
    GUCEF::vector< UInt16 > samples;
    if ( !ReadHeights( definition, resourceGroup, samples, problem ) )
        return false;
    return Build( definition, samples, resourceGroup, sceneManager, origin, group, problem );
}

/*-------------------------------------------------------------------------*/

bool
CTerrainBuilder::Build( const CTerrainDefinition& definition   ,
                        const GUCEF::vector< UInt16 >& samples ,
                        const CORE::CString& resourceGroup     ,
                        Ogre::SceneManager& sceneManager       ,
                        const Ogre::Vector3& origin            ,
                        Ogre::TerrainGroup*& group             ,
                        CORE::CString& problem                 )
{GUCEF_TRACE;

    group = GUCEF_NULL;
    #ifdef OGRE_BUILD_COMPONENT_TERRAIN

    if ( !definition.Validate( problem ) )
        return false;
    if ( samples.size() < (size_t) definition.columns * definition.rows )
    {
        problem = "the heights of the terrain " + definition.name + " are fewer than its grid";
        return false;
    }

    const UInt32 q = definition.pageQuads;
    Ogre::TerrainGroup* made = GUCEF_NULL;
    try
    {
        EnsureGlobalOptions( definition );
        made = OGRE_NEW Ogre::TerrainGroup( &sceneManager, Ogre::Terrain::ALIGN_X_Z, (Ogre::uint16) ( q + 1 ), (Ogre::Real) q * definition.spacing );
        ++g_groupCount;
        made->setResourceGroup( resourceGroup.STL_String() );
        made->setOrigin( GetGroupOrigin( origin, q, definition.spacing ) );
        Ogre::Terrain::ImportData& defaults = made->getDefaultImportSettings();
        defaults.maxBatchSize = (Ogre::uint16) ( q + 1 < 65 ? q + 1 : 65 );
        defaults.minBatchSize = (Ogre::uint16) ( q + 1 < 33 ? q + 1 : 33 );

        for ( size_t p=0; p<definition.pages.size(); ++p )
        {
            const CTerrainDefinition::CPage& page = definition.pages[ p ];
            GUCEF::vector< Float32 > heights;
            ComputePageHeights( definition, samples, page.GetX(), page.GetZ(), heights );
            Ogre::Terrain::LayerInstanceList layers;
            for ( size_t l=0; l<page.GetLayers().size(); ++l )
            {
                const CTerrainDefinition::CLayer& layer = definition.layers[ page.GetLayers()[ l ] ];
                Ogre::Terrain::LayerInstance instance;
                instance.worldSize = layer.GetRepeat();
                instance.textureNames.push_back( layer.GetAlbedoSpecular().STL_String() );
                instance.textureNames.push_back( layer.GetNormalHeight().STL_String() );
                instance.textureNames.push_back( layer.GetSurface().STL_String() );
                layers.push_back( instance );
            }
            long slotX = 0, slotY = 0;
            GetPageSlot( page.GetX(), page.GetZ(), slotX, slotY );
            made->defineTerrain( slotX, slotY, &heights[ 0 ], &layers );
        }
        made->loadAllTerrains( true );

        // the pages for the material generator: layer placement, blend modes and holes
        CGupTerrainMaterialGenerator* generator = CGupTerrainMaterialGenerator::GetDefault();
        CGupTerrainMaterialGenerator::TDefinitionPtr shared( new CTerrainDefinition( definition ) );
        for ( size_t p=0; p<definition.pages.size() && GUCEF_NULL != generator; ++p )
        {
            long slotX = 0, slotY = 0;
            GetPageSlot( definition.pages[ p ].GetX(), definition.pages[ p ].GetZ(), slotX, slotY );
            Ogre::Terrain* terrain = made->getTerrain( slotX, slotY );
            if ( GUCEF_NULL != terrain )
                generator->SetPage( terrain, shared, (UInt32) p );
        }

        // the blend maps of the layers after the base of every page
        for ( size_t p=0; p<definition.pages.size(); ++p )
        {
            const CTerrainDefinition::CPage& page = definition.pages[ p ];
            long slotX = 0, slotY = 0;
            GetPageSlot( page.GetX(), page.GetZ(), slotX, slotY );
            Ogre::Terrain* terrain = made->getTerrain( slotX, slotY );
            if ( GUCEF_NULL == terrain )
            {
                problem = "the terrain of page " + CORE::CString( CORE::UInt32ToString( page.GetX() ) ) + ", " + CORE::UInt32ToString( page.GetZ() ) + " did not load";
                Destroy( made );
                return false;
            }
            const UInt32 mapSize = terrain->getLayerBlendMapSize();
            for ( size_t l=1; l<page.GetLayers().size() && l<=page.GetBlend().size(); ++l )
            {
                GUCEF::vector< UInt8 > bytes;
                UInt32 imageSize = 0;
                if ( !ReadBlendImage( page.GetBlend()[ l-1 ], resourceGroup, bytes, imageSize, problem ) )
                {
                    Destroy( made );
                    return false;
                }
                GUCEF::vector< Float32 > values;
                ResampleBlend( bytes, imageSize, mapSize, values );
                Ogre::TerrainLayerBlendMap* map = terrain->getLayerBlendMap( (Ogre::uint8) l );
                Ogre::Real* target = map->getBlendPointer();
                for ( size_t i=0; i<values.size(); ++i )
                    target[ i ] = values[ i ];
                map->dirty();
                map->update();
            }
            // the composite map that the load drew without the page and its blend maps is drawn again with them, now
            // instead of after the update delay of the blend maps
            terrain->_dirtyCompositeMapRect( Ogre::Rect( 0, 0, terrain->getSize(), terrain->getSize() ) );
            terrain->updateCompositeMap();
        }
        made->freeTemporaryResources();
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the terrain " + definition.name + " cannot be built: " + CORE::CString( e.getDescription().c_str() );
        Destroy( made );
        return false;
    }
    group = made;
    return true;

    #else

    problem = "this platform has no Ogre terrain";
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

void
CTerrainBuilder::Destroy( Ogre::TerrainGroup* group )
{GUCEF_TRACE;

    #ifdef OGRE_BUILD_COMPONENT_TERRAIN
    if ( GUCEF_NULL != group )
    {
        CGupTerrainMaterialGenerator* generator = CGupTerrainMaterialGenerator::GetDefault();
        if ( GUCEF_NULL != generator )
        {
            const Ogre::TerrainGroup::TerrainSlotMap& slots = group->getTerrainSlots();
            for ( Ogre::TerrainGroup::TerrainSlotMap::const_iterator i=slots.begin(); i!=slots.end(); ++i )
                if ( GUCEF_NULL != (*i).second )
                    generator->RemovePage( (*i).second->instance );
        }
        OGRE_DELETE group;
        // the composite map texture of the material generator lives in the resource group of the first terrain:
        // the generator goes with the last terrain, while that group is still there
        if ( g_groupCount > 0 )
            --g_groupCount;
        if ( 0 == g_groupCount )
            Shutdown();
    }
    #endif
}

/*-------------------------------------------------------------------------*/

void
CTerrainBuilder::Shutdown( void )
{GUCEF_TRACE;

    #ifdef OGRE_BUILD_COMPONENT_TERRAIN
    if ( GUCEF_NULL != g_options )
    {
        OGRE_DELETE g_options;
        g_options = GUCEF_NULL;
    }
    #endif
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
