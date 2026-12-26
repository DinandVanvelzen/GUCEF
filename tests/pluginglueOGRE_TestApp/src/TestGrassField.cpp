/*
 *  pluginglueOGRE_TestApp: Tests of the grass of a terrain: the height sampler, the placement job, the sources and the paging field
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

#include <stdlib.h>
#include <math.h>
#include <exception>

#include "OgreRoot.h"
#include "OgreRenderWindow.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreException.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_H
#include "pluginglueOGRE.h"
#define GUCEF_PLUGINGLUE_OGRE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#include "pluginglueOGRE_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRE_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H
#include "pluginglueOGRE_CGrassScatter.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#include "pluginglueOGRE_CSceneLoaderHooks.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H
#include "pluginglueOGRE_CGrassField.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestGrassField.h"

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef PLUGINGLUE::OGRE::CGrassField           TField;
typedef PLUGINGLUE::OGRE::CGrassCellJob         TJob;
typedef PLUGINGLUE::OGRE::CTerrainDefinition    TDefinition;
typedef SFX::CFoliageDefinition    TFoliage;
typedef PLUGINGLUE::OGRE::CTerrainHeightSampler TSampler;

const char* const OgrePluginGroup = "ogregrasstests";
const char* const TestGroup = "pluginglueOGRE_TestApp.GrassTests";
const char* const QuadMaterial = "pluginglueOGRE_TestApp/GrassQuad";
const char* const QuadMesh = "pluginglueOGRE_TestApp/GrassQuad.mesh";

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1e-4f )
{
    return fabsf( a - b ) <= tolerance;
}

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/** A terrain of pagesX x 1 pages of 8 quads of 4 metres (32 metres a page), flat at height 0, one layer, a grass map of the grass type "Meadow" with the pictures "w0.png", "w1.png" */
TDefinition
MakeTerrain( UInt32 pagesX )
{GUCEF_TRACE;

    TDefinition d;
    d.name = "GrassHill";
    d.heightFile = "grass.r16";
    d.columns = pagesX * 8 + 1;
    d.rows = 9;
    d.heightScale = 1.0f;
    d.heightBias = 0.0f;
    d.spacing = 4.0f;
    d.pageQuads = 8;
    d.pagesX = pagesX;
    d.pagesZ = 1;
    TDefinition::CLayer layer;
    layer.SetName( "Soil" );
    layer.SetAlbedoSpecular( "soil_as.png" );
    layer.SetNormalHeight( "soil_nh.png" );
    layer.SetRepeat( 4.0f );
    d.layers.push_back( layer );
    TDefinition::CGrassMap map;
    map.GetGrass().SetFoliage( "meadow.gupfoliage" );
    map.GetGrass().SetGrassType( "Meadow" );
    map.SetMode( TDefinition::GrassModeWeight );
    for ( UInt32 x=0; x<pagesX; ++x )
    {
        TDefinition::CPage page;
        page.SetX( x );
        page.SetZ( 0 );
        page.GetLayers().push_back( 0 );
        d.pages.push_back( page );
        map.GetPages().push_back( 0 == x ? "w0.png" : "w1.png" );
    }
    d.grassMaps.push_back( map );
    return d;
}

/** A meadow of one variety with a mesh, a grid of 0.25 plants per square metre, 0.5 m plants, visible to 'visibleTo' */
TFoliage
MakeMeadow( Float32 visibleTo, const char* mesh )
{GUCEF_TRACE;

    TFoliage foliage;
    TFoliage::SGrassType grass;
    grass.name = "Meadow";
    TFoliage::SType variety;
    variety.name = "Blade";
    variety.mesh = mesh;
    variety.densityPerSquareMetre = 0.25f;
    variety.useGrid = true;
    variety.placementJitter = 0.0f;
    variety.randomYaw = false;
    variety.visibleTo = visibleTo;
    variety.scaleMin[ 0 ] = variety.scaleMin[ 1 ] = variety.scaleMin[ 2 ] = 0.5f;
    variety.scaleMax[ 0 ] = variety.scaleMax[ 1 ] = variety.scaleMax[ 2 ] = 0.5f;
    grass.varieties.push_back( variety );
    foliage.grassTypes.push_back( grass );
    return foliage;
}

/** The weight pictures: "w0.png" full, "w1.png" none, "half.png" full on the first column half */
bool
ReadWeights( void* user, const CORE::CString& name, const CORE::CString& group, GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem )
{GUCEF_TRACE;

    if ( "counts.png" == name )
    {
        // a detail picture of 4 by 4 count cells of 16 metres: 8 instances in the cell (1,0), 4 in the cell (2,1)
        size = 4;
        bytes.assign( 16, 0 );
        bytes[ 0 * 4 + 1 ] = 8;
        bytes[ 1 * 4 + 2 ] = 4;
        return true;
    }
    size = 9;
    bytes.assign( 81, 0 );
    if ( "w0.png" == name )
        bytes.assign( 81, 255 );
    else if ( "half.png" == name )
    {
        for ( UInt32 j=0; j<9; ++j )
            for ( UInt32 i=0; i<=4; ++i )
                bytes[ j * 9 + i ] = 255;
    }
    else if ( "w1.png" != name )
    {
        problem = "no such picture " + name;
        return false;
    }
    return true;
}

bool
FindMeadow( void* user, const CORE::CString& name, TFoliage& out, CORE::CString& problem )
{GUCEF_TRACE;

    out = MakeMeadow( 50.0f, QuadMesh );
    return true;
}

Float32
CountOf( void* user, UInt32 i, UInt32 j )
{
    return static_cast< const Float32* >( user )[ j * 2 + i ];
}

Float32
MaskNone( void* user, Float32 x, Float32 z )
{
    return 0.0f;
}

GUCEF::vector< UInt16 >
FlatSamples( const TDefinition& d )
{
    return GUCEF::vector< UInt16 >( (size_t) d.columns * d.rows, 0 );
}

/*-------------------------------------------------------------------------*/

void
TestHeightSampler( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainHeightSampler: the bilinear patch of the samples gives the height and the unit normal, outside of the grid there is no surface" )
        try
        {
            // 3 x 3 samples of 2 metres: height = sample, a plane that rises 1 per column: 0 1 2 / 0 1 2 / 0 1 2
            const UInt16 samples[ 9 ] = { 0, 1, 2, 0, 1, 2, 0, 1, 2 };
            const TSampler sampler( samples, 3, 3, 1.0f, 10.0f, 2.0f );
            Float32 height = 0.0f;
            Float32 normal[ 3 ] = { 0, 0, 0 };
            ASSERT_TRUE( sampler.GetSurface( 1.0f, 1.0f, height, normal ) );
            ASSERT_TRUE( Near( height, 10.5f ) );
            // slope 0.5 per metre along x: n = (-0.5, 1, 0) / |..|
            const Float32 length = sqrtf( 0.25f + 1.0f );
            ASSERT_TRUE( Near( normal[ 0 ], -0.5f / length ) && Near( normal[ 1 ], 1.0f / length ) && Near( normal[ 2 ], 0.0f ) );
            ASSERT_TRUE( sampler.GetHeight( 4.0f, 4.0f, height ) && Near( height, 12.0f ) );
            ASSERT_FALSE( sampler.GetHeight( -0.1f, 1.0f, height ) );
            ASSERT_FALSE( sampler.GetHeight( 1.0f, 4.1f, height ) );
            ASSERT_TRUE( Near( sampler.GetSampleHeight( 99, -4 ), 12.0f - 0.0f + 0.0f ) );
            ASSERT_FALSE( TSampler().IsInside( 0.0f, 0.0f ) );
            ASSERT_TRUE( TSampler::GetSurfaceOf( const_cast< TSampler* >( &sampler ), 2.0f, 2.0f, height, normal ) && Near( height, 11.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestCellSelection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GrassField: the cells within the range of the camera inside the terrain, nearest first; a camera away from the terrain selects none" )
        try
        {
            GUCEF::vector< Int32 > xs, zs;
            TField::SelectCells( 16.0f, 16.0f, 10.0f, 32.0f, 128.0f, 64.0f, xs, zs );
            ASSERT_TRUE( 1 == xs.size() && 0 == xs[ 0 ] && 0 == zs[ 0 ] );
            // 20 metres from the camera: the cell 0 (distance 0) first, then the neighbours at 16 metres
            TField::SelectCells( 16.0f, 16.0f, 20.0f, 32.0f, 128.0f, 64.0f, xs, zs );
            ASSERT_TRUE( 3 == xs.size() && 0 == xs[ 0 ] && 0 == zs[ 0 ] );
            // inside the extent only
            TField::SelectCells( 16.0f, 16.0f, 1000.0f, 32.0f, 128.0f, 64.0f, xs, zs );
            ASSERT_TRUE( 8 == xs.size() );
            TField::SelectCells( 500.0f, 500.0f, 10.0f, 32.0f, 128.0f, 64.0f, xs, zs );
            ASSERT_TRUE( xs.empty() );
            TField::SelectCells( 16.0f, 16.0f, -1.0f, 32.0f, 128.0f, 64.0f, xs, zs );
            ASSERT_TRUE( xs.empty() );
            ASSERT_TRUE( Near( TField::GetCellDistance( 40.0f, 5.0f, 0, 0, 32.0f ), 8.0f ) );
            ASSERT_TRUE( Near( TField::GetCellDistance( 40.0f, 40.0f, 0, 0, 32.0f ), sqrtf( 128.0f ) ) );
            ASSERT_TRUE( Near( TField::GetCellDistance( 10.0f, 10.0f, 0, 0, 32.0f ), 0.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSources( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GrassField: sources of grass maps and of layer links, seed names of a grass type of two sources, and what is refused by name" )
        try
        {
            TDefinition d = MakeTerrain( 2 );
            // a layer link that no map covers, a second map of the same grass type that takes the weight of a layer
            d.layers[ 0 ].GetGrass().push_back( TDefinition::CGrassLink() );
            d.layers[ 0 ].GetGrass()[ 0 ].SetFoliage( "meadow.gupfoliage" );
            d.layers[ 0 ].GetGrass()[ 0 ].SetGrassType( "Meadow" );
            TDefinition::CLayer second;
            second.SetName( "Rock" );
            second.SetAlbedoSpecular( "rock_as.png" );
            second.SetNormalHeight( "rock_nh.png" );
            second.SetRepeat( 4.0f );
            second.SetBlend( TDefinition::BlendHeight );
            second.GetGrass().push_back( d.layers[ 0 ].GetGrass()[ 0 ] );
            d.layers.push_back( second );
            TField::TSourceVector sources;
            CORE::CString::StringVector refusals;
            TField::BuildSources( d, &FindMeadow, GUCEF_NULL, sources, refusals );
            // the map, the link of the soil layer; the link of the height blended rock layer is refused
            ASSERT_TRUE( 2 == sources.size() );
            if ( 2 != sources.size() )
                throw std::exception();
            ASSERT_TRUE( "Meadow" == sources[ 0 ].seedName && "Meadow#1" == sources[ 1 ].seedName );
            ASSERT_TRUE( "w0.png" == sources[ 0 ].pageWeights[ 0 ] && "w1.png" == sources[ 0 ].pageWeights[ 1 ] );
            ASSERT_TRUE( "layer:0" == sources[ 1 ].pageWeights[ 0 ] && "layer:0" == sources[ 1 ].pageWeights[ 1 ] );
            ASSERT_TRUE( 1 == sources[ 0 ].varieties.size() );
            ASSERT_TRUE( 1 == refusals.size() && refusals[ 0 ].HasSubstr( "Rock" ) >= 0 && refusals[ 0 ].HasSubstr( "heights" ) >= 0 );

            // a map that names the layer takes the place of the link of that layer
            d.grassMaps[ 0 ].GetPages()[ 0 ] = "layer:0";
            TField::BuildSources( d, &FindMeadow, GUCEF_NULL, sources, refusals );
            ASSERT_TRUE( 1 == sources.size() && "layer:0" == sources[ 0 ].pageWeights[ 0 ] );

            // refused by name: a mode that is not known, a grass type that does not exist, a weight of a layer that blends by height
            TDefinition e = MakeTerrain( 2 );
            e.grassMaps[ 0 ].SetMode( "density" );
            TField::BuildSources( e, &FindMeadow, GUCEF_NULL, sources, refusals );
            ASSERT_TRUE( sources.empty() && 1 == refusals.size() && refusals[ 0 ].HasSubstr( "density" ) >= 0 );
            e = MakeTerrain( 2 );
            e.grassMaps[ 0 ].GetGrass().SetGrassType( "Reeds" );
            TField::BuildSources( e, &FindMeadow, GUCEF_NULL, sources, refusals );
            ASSERT_TRUE( sources.empty() && 1 == refusals.size() && refusals[ 0 ].HasSubstr( "Reeds" ) >= 0 );
            e = MakeTerrain( 2 );
            e.layers[ 0 ].SetBlend( TDefinition::BlendHeightTransition );
            e.grassMaps[ 0 ].GetPages()[ 1 ] = "layer:0";
            TField::BuildSources( e, &FindMeadow, GUCEF_NULL, sources, refusals );
            ASSERT_TRUE( sources.empty() && 1 == refusals.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestCellJob( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "GrassCellJob: the instances of a cell follow the weight page, are the same on every run, skip holes, respect the limit and lie beside the origin of the batch" )
        try
        {
            const TDefinition d = MakeTerrain( 2 );
            const GUCEF::vector< UInt16 > samples = FlatSamples( d );
            GUCEF::vector< UInt8 > half;
            UInt32 size = 0;
            CORE::CString problem;
            ASSERT_TRUE( ReadWeights( GUCEF_NULL, "half.png", "", half, size, problem ) );
            GUCEF::vector< UInt8 > holes( 81, 0 );
            const TFoliage foliage = MakeMeadow( 50.0f, QuadMesh );

            TJob job;
            job.seedTerrain = d.name;
            job.seedGrassType = "Meadow";
            job.variety = foliage.grassTypes[ 0 ].varieties[ 0 ];
            job.cellSize = 8.0f;
            job.sampler = TSampler( d, samples );
            job.spacing = d.spacing;
            job.pageQuads = d.pageQuads;
            job.pagesX = d.pagesX;
            job.pagesZ = d.pagesZ;
            job.maxInstances = 0;
            TJob::SPage page;
            page.x = 0; page.z = 0; page.weights = &half;
            job.pages.push_back( page );

            // the cell (1,1) covers x 8..16 of a page whose weight is 1 up to the vertex 4 (x = 16): the whole cell, 2 plants a metre (8 x 8 x 0.25 = 16)
            job.cellX = 1; job.cellZ = 1;
            job.Run();
            ASSERT_TRUE( job.isDone && 16 == job.instanceCount );
            const GUCEF::vector< Float32 > first = job.batch.transforms;
            job.Run();
            ASSERT_TRUE( first == job.batch.transforms );

            // positions relative to the origin: 1 metre of margin, the instances are inside
            ASSERT_TRUE( Near( (Float32) job.batch.origin[ 0 ], 8.0f - TJob::OriginMargin ) && Near( (Float32) job.batch.origin[ 2 ], 8.0f - TJob::OriginMargin ) );
            for ( UInt32 i=0; i<job.instanceCount; ++i )
            {
                const Float32* t = &job.batch.transforms[ i * SFX::CInstanceBatchFile::FloatsPerInstance ];
                ASSERT_TRUE( t[ 0 ] >= TJob::OriginMargin - 1e-4f && t[ 0 ] <= 8.0f + TJob::OriginMargin && t[ 1 ] >= TJob::OriginMargin - 1e-4f && t[ 2 ] >= TJob::OriginMargin - 1e-4f );
            }

            // the cell (2,1) is over the half: x 16..24, the weight is 1 at the vertex 4 (x = 16) and 0 from the vertex 5 on: the instances at x of 17 and 19... get thinned out
            job.cellX = 2;
            job.Run();
            ASSERT_TRUE( job.instanceCount < 16 );

            // holes at all vertices: nothing grows; a limit keeps the first instances
            job.cellX = 1;
            TJob::SPage holed = page;
            holed.holes = &holes;
            holes.assign( 81, 255 );
            job.pages.clear();
            job.pages.push_back( holed );
            job.Run();
            ASSERT_TRUE( 0 == job.instanceCount );
            job.pages.clear();
            job.pages.push_back( page );
            job.maxInstances = 5;
            job.Run();
            ASSERT_TRUE( 5 == job.instanceCount && 5 * SFX::CInstanceBatchFile::FloatsPerInstance == job.batch.transforms.size() );

            // a page that is not listed has no weight
            job.pages.clear();
            job.maxInstances = 0;
            job.Run();
            ASSERT_TRUE( 0 == job.instanceCount );
            ASSERT_TRUE( Near( job.GetWeight( 1.0f, 1.0f ), 0.0f ) );
            job.pages.push_back( page );
            ASSERT_TRUE( Near( job.GetWeight( 1.0f, 1.0f ), 1.0f ) && Near( job.GetWeight( 20.0f, 1.0f ), 0.0f ) && Near( job.GetWeight( 18.0f, 1.0f ), 0.5f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GrassScatter: a count map gives its counts to the instances of a grass cell by the overlap, inside the cell, the same on every run, and nothing in masked places" )
        try
        {
            // 2 x 2 count cells of 8 metres: the counts 4 0 / 8 2; flat ground
            const GUCEF::vector< UInt16 > samples( 81, 0 );
            const TDefinition d = MakeTerrain( 1 );
            const TSampler sampler( d, samples );
            const TFoliage foliage = MakeMeadow( 50.0f, QuadMesh );
            const TFoliage::SType& variety = foliage.grassTypes[ 0 ].varieties[ 0 ];
            const Float32 counts[ 4 ] = { 4.0f, 0.0f, 8.0f, 2.0f };
            SFX::CInstanceBatchFile::SBatch whole, part, again, other, masked;
            const UInt32 seed = PLUGINGLUE::OGRE::CGrassScatter::CellSeed( "T", "Meadow", 0, 0, 0 );
            // the grass cell of 16 metres holds every count
            ASSERT_TRUE( 14 == PLUGINGLUE::OGRE::CGrassScatter::ScatterCountCell( variety, seed, 0.0f, 0.0f, 16.0f, 8.0f, 8.0f, 2, 2, &CountOf, (void*) counts, GUCEF_NULL, GUCEF_NULL,
                                                                                &TSampler::GetSurfaceOf, (void*) &sampler, whole ) );
            // a grass cell of 4 x 4 metres in the count cell (0,1) of 8 x 8 metres with the count 8: a quarter of it
            ASSERT_TRUE( 2 == PLUGINGLUE::OGRE::CGrassScatter::ScatterCountCell( variety, seed, 0.0f, 8.0f, 4.0f, 8.0f, 8.0f, 2, 2, &CountOf, (void*) counts, GUCEF_NULL, GUCEF_NULL,
                                                                                &TSampler::GetSurfaceOf, (void*) &sampler, part ) );
            for ( size_t i=0; i<part.transforms.size(); i+=SFX::CInstanceBatchFile::FloatsPerInstance )
                ASSERT_TRUE( part.transforms[ i ] >= 0.0f && part.transforms[ i ] <= 4.0f && part.transforms[ i + 2 ] >= 8.0f && part.transforms[ i + 2 ] <= 12.0f );
            // the same seed gives the same instances, another seed other ones
            PLUGINGLUE::OGRE::CGrassScatter::ScatterCountCell( variety, seed, 0.0f, 8.0f, 4.0f, 8.0f, 8.0f, 2, 2, &CountOf, (void*) counts, GUCEF_NULL, GUCEF_NULL, &TSampler::GetSurfaceOf, (void*) &sampler, again );
            ASSERT_TRUE( part.transforms == again.transforms );
            PLUGINGLUE::OGRE::CGrassScatter::ScatterCountCell( variety, seed + 1, 0.0f, 8.0f, 4.0f, 8.0f, 8.0f, 2, 2, &CountOf, (void*) counts, GUCEF_NULL, GUCEF_NULL, &TSampler::GetSurfaceOf, (void*) &sampler, other );
            ASSERT_TRUE( part.transforms != other.transforms );
            // a mask that is 0 everywhere, a cell beyond the count map, an empty count map
            ASSERT_TRUE( 0 == PLUGINGLUE::OGRE::CGrassScatter::ScatterCountCell( variety, seed, 0.0f, 0.0f, 16.0f, 8.0f, 8.0f, 2, 2, &CountOf, (void*) counts, &MaskNone, GUCEF_NULL, &TSampler::GetSurfaceOf, (void*) &sampler, masked ) );
            ASSERT_TRUE( 0 == PLUGINGLUE::OGRE::CGrassScatter::ScatterCountCell( variety, seed, 16.0f, 0.0f, 16.0f, 8.0f, 8.0f, 2, 2, &CountOf, (void*) counts, GUCEF_NULL, GUCEF_NULL, &TSampler::GetSurfaceOf, (void*) &sampler, masked ) );
            ASSERT_TRUE( 0 == PLUGINGLUE::OGRE::CGrassScatter::ScatterCountCell( variety, seed, 0.0f, 0.0f, 16.0f, 8.0f, 8.0f, 0, 0, &CountOf, (void*) counts, GUCEF_NULL, GUCEF_NULL, &TSampler::GetSurfaceOf, (void*) &sampler, masked ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GrassCellJob: a detail layer of counts gives the counts of its cells scaled, a detail layer of shares gives the density of the variety by the texel, holes follow the hole threshold of the terrain" )
        try
        {
            const TDefinition d = MakeTerrain( 2 );
            const GUCEF::vector< UInt16 > samples = FlatSamples( d );
            const TFoliage foliage = MakeMeadow( 50.0f, QuadMesh );
            // 2 x 2 texels over 64 x 32 metres: 32 x 16 metres each; the texel (0,0) is 4, the texel (1,0) 255
            GUCEF::vector< UInt8 > picture( 4, 0 );
            picture[ 0 ] = 4;
            picture[ 1 ] = 255;
            TJob job;
            job.seedTerrain = d.name;
            job.seedGrassType = "Meadow";
            job.variety = foliage.grassTypes[ 0 ].varieties[ 0 ];
            job.cellSize = 16.0f;
            job.sampler = TSampler( d, samples );
            job.spacing = d.spacing;
            job.pageQuads = d.pageQuads;
            job.pagesX = d.pagesX;
            job.pagesZ = d.pagesZ;
            job.detail = &picture;
            job.detailResolution = 2;
            job.detailExtent[ 0 ] = 64.0f;
            job.detailExtent[ 1 ] = 32.0f;
            job.detailAsCount = true;
            job.detailScale = 1.0f;
            // the cell (0,0) of 16 metres is half of the texel (0,0): 2 of the 4
            job.cellX = 0; job.cellZ = 0;
            job.Run();
            ASSERT_TRUE( job.isDone && 2 == job.instanceCount );
            // the cell (0,1) lies in the texel (0,1) that is 0; the cell (2,0) is half of the texel (1,0): half of 255 (127.5)
            job.cellZ = 1;
            job.Run();
            ASSERT_TRUE( 0 == job.instanceCount );
            job.cellX = 2; job.cellZ = 0;
            job.Run();
            ASSERT_TRUE( 127 == job.instanceCount || 128 == job.instanceCount );
            // the scale multiplies the counts
            job.detailScale = 0.5f;
            job.Run();
            ASSERT_TRUE( 63 == job.instanceCount || 64 == job.instanceCount );
            job.detailScale = 1.0f;

            // the shares: a texel of 255 gives the grid of the variety (16 x 16 metres at 0.25 a square metre = 64), a texel of 0 nothing
            job.detailAsCount = false;
            job.Run();
            ASSERT_TRUE( 64 == job.instanceCount );
            job.cellX = 0; job.cellZ = 1;
            job.Run();
            ASSERT_TRUE( 0 == job.instanceCount );
            job.cellX = 2; job.cellZ = 0;

            // a hole picture of the value 200 is a hole at the default threshold 0.5 and none at 0.9
            GUCEF::vector< UInt8 > holes( 81, 200 );
            TJob::SPage page;
            page.x = 1; page.z = 0; page.holes = &holes;
            job.pages.push_back( page );
            job.holeMinimum = TDefinition::GetHoleMinimum( 0.5f );
            job.Run();
            ASSERT_TRUE( 0 == job.instanceCount );
            job.holeMinimum = TDefinition::GetHoleMinimum( 0.9f );
            job.Run();
            ASSERT_TRUE( 64 == job.instanceCount );
            job.detailAsCount = true;
            job.Run();
            ASSERT_TRUE( 127 == job.instanceCount || 128 == job.instanceCount );
            job.holeMinimum = TDefinition::GetHoleMinimum( 0.5f );
            job.Run();
            ASSERT_TRUE( 0 == job.instanceCount );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GrassField: the detail layers of a terrain are sources with their picture, extent, mode and cull distance; a detail layer of an unknown grass type is refused by name" )
        try
        {
            TDefinition d = MakeTerrain( 2 );
            d.grassMaps.clear();
            d.foliageFile = "meadow.gupfoliage";
            TDefinition::CDetail detail;
            detail.SetName( "Meadow" );
            detail.SetGrassType( "Meadow" );
            detail.SetDensity( "counts.png" );
            detail.SetResolution( 4 );
            detail.SetMode( TDefinition::DensityInstanceCount );
            detail.SetDensityScale( 0.5f );
            detail.SetExtent( 0, 64.0f );
            detail.SetExtent( 1, 32.0f );
            detail.SetVisibleTo( 20.0f );
            d.details.push_back( detail );
            detail.SetName( "Reeds" );
            detail.SetGrassType( "Reeds" );
            d.details.push_back( detail );
            TField::TSourceVector sources;
            CORE::CString::StringVector refusals;
            TField::BuildSources( d, &FindMeadow, GUCEF_NULL, sources, refusals );
            ASSERT_TRUE( 1 == sources.size() && 1 == refusals.size() && refusals[ 0 ].HasSubstr( "Reeds" ) >= 0 );
            if ( 1 != sources.size() )
                throw std::exception();
            ASSERT_TRUE( 0 == sources[ 0 ].detail && "counts.png" == sources[ 0 ].detailDensity && 4 == sources[ 0 ].detailResolution && sources[ 0 ].detailAsCount );
            ASSERT_TRUE( Near( 0.5f, sources[ 0 ].detailScale ) && Near( 64.0f, sources[ 0 ].detailExtent[ 0 ] ) && Near( 20.0f, sources[ 0 ].detailVisibleTo ) && 1 == sources[ 0 ].varieties.size() );
            d.details.pop_back();
            d.details[ 0 ].SetMode( TDefinition::DensityCoverage );
            TField::BuildSources( d, &FindMeadow, GUCEF_NULL, sources, refusals );
            ASSERT_TRUE( 1 == sources.size() && refusals.empty() && !sources[ 0 ].detailAsCount );

            // a terrain gets grass from grass maps, from layer links and from detail layers, and from nothing else
            TDefinition bare = MakeTerrain( 1 );
            bare.grassMaps.clear();
            ASSERT_FALSE( PLUGINGLUE::OGRE::CSceneLoaderHooks::HasGrass( bare ) );
            ASSERT_TRUE( PLUGINGLUE::OGRE::CSceneLoaderHooks::HasGrass( MakeTerrain( 1 ) ) );
            bare.details.push_back( d.details[ 0 ] );
            ASSERT_TRUE( PLUGINGLUE::OGRE::CSceneLoaderHooks::HasGrass( bare ) );
            bare.details.clear();
            TDefinition::CGrassLink link;
            link.SetFoliage( "meadow.gupfoliage" );
            link.SetGrassType( "Meadow" );
            bare.layers[ 0 ].GetGrass().push_back( link );
            ASSERT_TRUE( PLUGINGLUE::OGRE::CSceneLoaderHooks::HasGrass( bare ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_Grass", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;

    Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );
    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( QuadMaterial, TestGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
    pass->setCullingMode( Ogre::CULL_NONE );

    // a red quad of 2 by 2 metres standing in the xy plane
    Ogre::ManualObject quad( "grassquad" );
    quad.begin( QuadMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, TestGroup );
    const float corners[ 4 ][ 2 ] = { { -1, 0 }, { 1, 0 }, { 1, 2 }, { -1, 2 } };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad.position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
        quad.colour( 1.0f, 0.0f, 0.0f, 1.0f );
    }
    quad.triangle( 0, 1, 2 );
    quad.triangle( 0, 2, 3 );
    quad.end();
    quad.convertToMesh( QuadMesh, TestGroup );
    return true;
}

void
TearDownOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() && Ogre::MeshManager::getSingleton().resourceExists( QuadMesh, TestGroup ) )
        Ogre::MeshManager::getSingleton().remove( QuadMesh, TestGroup );
    if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() && Ogre::MaterialManager::getSingleton().resourceExists( QuadMaterial, TestGroup ) )
        Ogre::MaterialManager::getSingleton().remove( QuadMaterial, TestGroup );
    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( TestGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( TestGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/** A scene with a camera at (32, 3, 50) looking down -z into a texture, and a node for the terrain */
class CGrassScene
{
    public:

    Ogre::SceneManager* sceneManager;
    Ogre::SceneNode* terrainNode;
    UInt32 width;
    UInt32 height;
    GUCEF::vector< UInt8 > pixels;

    CGrassScene( void )
        : sceneManager( GUCEF_NULL ), terrainNode( GUCEF_NULL ), width( 320 ), height( 240 ), pixels( (size_t) 320 * 240 * 4 ), m_texture(), m_target( GUCEF_NULL )
    {
        sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Camera* camera = sceneManager->createCamera( "camera" );
        camera->setNearClipDistance( 0.5f );
        camera->setFarClipDistance( 400.0f );
        camera->setFOVy( Ogre::Radian( 0.78539816339f ) );
        camera->setAspectRatio( (Ogre::Real) width / (Ogre::Real) height );
        Ogre::SceneNode* cameraNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        cameraNode->setPosition( 32, 3, 50 );
        cameraNode->attachObject( camera );
        terrainNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        m_texture = Ogre::TextureManager::getSingleton().createManual( "pluginglueOGRE_TestApp/GrassView", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, width, height, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        Ogre::Viewport* viewport = m_target->addViewport( camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    }

    ~CGrassScene()
    {
        m_target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( m_texture );
        m_texture.reset();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }

    void Draw( void )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        m_target->update();
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, width, height ), Ogre::PixelBox( width, height, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    }

    UInt32 CountRed( void ) const
    {
        UInt32 count = 0;
        for ( size_t i=0; i<(size_t) width * height; ++i )
        {
            const UInt8* p = &pixels[ i * 4 ];
            if ( p[ 0 ] > 200 && p[ 1 ] < 40 && p[ 2 ] < 40 )
                ++count;
        }
        return count;
    }

    private:

    CGrassScene( const CGrassScene& src );
    CGrassScene& operator=( const CGrassScene& src );

    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
};

/** Updates until the field has nothing pending; the loop only bounds the waiting, nothing is asserted about the time */
bool
Settle( TField& field, Float32 x, Float32 z )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<20000; ++i )
    {
        field.Update( x, z );
        if ( field.IsIdle() )
        {
            field.Update( x, z );
            if ( field.IsIdle() )
                return true;
        }
        MT::PrecisionDelay( 1 );
    }
    return false;
}

TField::SSettings
MakeSettings( bool tasks )
{
    TField::SSettings settings;
    settings.cellSize = 16.0f;
    settings.releaseMargin = 0.0f;
    settings.maxCellsPerUpdate = 64;
    settings.maxJobsInFlight = 16;
    settings.imageReader = &ReadWeights;
    settings.useTaskSystem = tasks;
    return settings;
}

}

/*-------------------------------------------------------------------------*/

void
PerformGrassFieldDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.GrassField" );

    TestHeightSampler();
    TestCellSelection();
    TestSources();
    TestCellJob();
}

/*-------------------------------------------------------------------------*/

void
PerformGrassFieldRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.GrassFieldRender" );

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "GrassField: the Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "GrassField tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() || !ready )
        return;

    GUCEF_TESTFW_TESTCASE( "GrassField: the cells around the camera are made on the task system, hold the instances of the weight page only, and are the same after a new attach" )
        try
        {
            CGrassScene scene;
            const TDefinition d = MakeTerrain( 2 );
            const GUCEF::vector< UInt16 > samples = FlatSamples( d );
            TField field;
            field.SetSettings( MakeSettings( true ) );
            field.AddFoliage( "meadow.gupfoliage", MakeMeadow( 50.0f, QuadMesh ) );
            CORE::CString problem;
            ASSERT_TRUE( field.Attach( *scene.sceneManager, *scene.terrainNode, d, samples, TestGroup, problem ) );
            ASSERT_FALSE( field.Attach( *scene.sceneManager, *scene.terrainNode, d, samples, TestGroup, problem ) );
            ASSERT_TRUE( 1 == field.GetSourceCount() && field.GetRefusals().empty() );
            ASSERT_TRUE( Settle( field, 8.0f, 8.0f ) );

            // the terrain is 64 x 32 metres, the cells 16: x 0..3 and z 0..1 are within 50 metres of (8, 8); the weight page covers x 0..32
            ASSERT_TRUE( 8 == field.GetLiveCellCount() && 0 == field.GetPendingCellCount() && 0 == field.GetFailedCellCount() );
            ASSERT_TRUE( 0 == field.GetSynchronousJobCount() );
            ASSERT_TRUE( 8 == field.GetGeneratedCellCount() );

            // a cell of 16 x 16 metres at 0.25 plants a square metre: a grid of 8 x 8 plants, in the 4 cells of the weight page
            ASSERT_TRUE( 4 * 64 == field.GetInstanceCount() );
            scene.Draw();
            ASSERT_TRUE( scene.CountRed() > 0 );
            GUCEF::vector< Float32 > before;
            for ( UInt32 b=0; b<field.GetBuilder().GetBuiltBatchCount(); ++b )
            {
                Ogre::SceneNode* parent = GUCEF_NULL;
                const SFX::CInstanceBatchFile::SBatch* batch = GUCEF_NULL;
                if ( field.GetBuilder().GetBuiltBatch( b, parent, batch ) && batch->GetInstanceCount() > 0 )
                    before.push_back( batch->transforms[ 0 ] + batch->transforms[ 2 ] );
            }
            std::sort( before.begin(), before.end() );

            field.Detach();
            ASSERT_FALSE( field.IsAttached() );
            scene.Draw();
            ASSERT_TRUE( 0 == scene.CountRed() );
            ASSERT_TRUE( field.Attach( *scene.sceneManager, *scene.terrainNode, d, samples, TestGroup, problem ) );
            ASSERT_TRUE( Settle( field, 8.0f, 8.0f ) );
            GUCEF::vector< Float32 > after;
            for ( UInt32 b=0; b<field.GetBuilder().GetBuiltBatchCount(); ++b )
            {
                Ogre::SceneNode* parent = GUCEF_NULL;
                const SFX::CInstanceBatchFile::SBatch* batch = GUCEF_NULL;
                if ( field.GetBuilder().GetBuiltBatch( b, parent, batch ) && batch->GetInstanceCount() > 0 )
                    after.push_back( batch->transforms[ 0 ] + batch->transforms[ 2 ] );
            }
            std::sort( after.begin(), after.end() );
            ASSERT_TRUE( before == after && 4 * 64 == field.GetInstanceCount() );
            field.Detach();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "GrassField tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GrassField: a terrain with a detail layer of counts and no grass maps attaches and plants the counts of its cells, in the cells of the picture only" )
        try
        {
            CGrassScene scene;
            TDefinition d = MakeTerrain( 2 );
            d.grassMaps.clear();
            d.foliageFile = "meadow.gupfoliage";
            TDefinition::CDetail detail;
            detail.SetName( "Meadow counts" );
            detail.SetGrassType( "Meadow" );
            detail.SetDensity( "counts.png" );
            detail.SetResolution( 4 );
            detail.SetMode( TDefinition::DensityInstanceCount );
            detail.SetExtent( 0, 64.0f );
            detail.SetExtent( 1, 64.0f );
            d.details.push_back( detail );
            CORE::CString problem;
            ASSERT_TRUE( d.Validate( problem ) );
            const GUCEF::vector< UInt16 > samples = FlatSamples( d );
            TField field;
            field.SetSettings( MakeSettings( false ) );
            field.AddFoliage( "meadow.gupfoliage", MakeMeadow( 50.0f, QuadMesh ) );
            ASSERT_TRUE( field.Attach( *scene.sceneManager, *scene.terrainNode, d, samples, TestGroup, problem ) );
            ASSERT_TRUE( 1 == field.GetSourceCount() && field.GetRefusals().empty() );
            ASSERT_TRUE( Settle( field, 8.0f, 8.0f ) );
            ASSERT_TRUE( 12 == field.GetInstanceCount() && 0 == field.GetFailedCellCount() );
            scene.Draw();
            ASSERT_TRUE( scene.CountRed() > 0 );
            field.Detach();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "GrassField tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GrassField: the camera moving 200 metres drops the old cells and pools them, the build budget of an update holds, the weight of a layer, a missing mesh and a variety without a mesh behave" )
        try
        {
            CGrassScene scene;
            const TDefinition d = MakeTerrain( 8 );
            const GUCEF::vector< UInt16 > samples = FlatSamples( d );
            TDefinition grassy = d;
            for ( size_t p=0; p<grassy.grassMaps[ 0 ].GetPages().size(); ++p )
                grassy.grassMaps[ 0 ].GetPages()[ p ] = "w0.png";
            TField field;
            TField::SSettings settings = MakeSettings( false );
            settings.maxCellsPerUpdate = 2;
            settings.maxJobsInFlight = 8;
            field.SetSettings( settings );
            field.AddFoliage( "meadow.gupfoliage", MakeMeadow( 30.0f, QuadMesh ) );
            CORE::CString problem;
            ASSERT_TRUE( field.Attach( *scene.sceneManager, *scene.terrainNode, grassy, FlatSamples( grassy ), TestGroup, problem ) );

            // the budget: never more than 2 cells per update
            UInt32 updates = 0;
            UInt32 mostBuilt = 0;
            while ( !( updates > 3 && field.IsIdle() ) && updates < 500 )
            {
                field.Update( 20.0f, 16.0f );
                mostBuilt = field.GetCellsBuiltByLastUpdate() > mostBuilt ? field.GetCellsBuiltByLastUpdate() : mostBuilt;
                ++updates;
            }
            ASSERT_TRUE( mostBuilt <= 2 && mostBuilt >= 1 );
            ASSERT_TRUE( field.GetSynchronousJobCount() > 0 );
            const UInt32 liveNear = field.GetLiveCellCount();
            ASSERT_TRUE( liveNear >= 4 );
            const UInt32 allocatedNear = field.GetAllocatedCellCount();
            ASSERT_TRUE( 0 == field.GetReleasedCellCount() );

            // 200 metres on: the cells of the first place are gone and their objects with them
            ASSERT_TRUE( Settle( field, 220.0f, 16.0f ) );
            ASSERT_TRUE( field.GetReleasedCellCount() >= liveNear );
            ASSERT_TRUE( field.GetLiveCellCount() >= 4 );
            ASSERT_TRUE( field.GetBuilder().GetBatchCount() <= field.GetLiveCellCount() );
            ASSERT_TRUE( field.GetAllocatedCellCount() <= allocatedNear + 2 * settings.maxJobsInFlight );
            ASSERT_TRUE( field.GetPooledCellCount() > 0 || field.GetAllocatedCellCount() == field.GetLiveCellCount() );

            // back: the pool serves the cells, the allocation does not grow
            const UInt32 allocatedAway = field.GetAllocatedCellCount();
            ASSERT_TRUE( Settle( field, 20.0f, 16.0f ) );
            ASSERT_TRUE( field.GetAllocatedCellCount() <= allocatedAway + 0 || field.GetAllocatedCellCount() <= allocatedNear + settings.maxJobsInFlight );
            ASSERT_TRUE( field.GetLiveCellCount() == liveNear );
            ASSERT_TRUE( 0 == field.GetFailedCellCount() );
            field.Detach();

            // the weight of a layer: the base layer of the page has what the blend image of the second layer leaves
            {
                TDefinition layered = MakeTerrain( 1 );
                layered.grassMaps.clear();
                TDefinition::CLayer top = layered.layers[ 0 ];
                top.SetName( "Moss" );
                layered.layers.push_back( top );
                layered.layers[ 0 ].GetGrass().push_back( TDefinition::CGrassLink() );
                layered.layers[ 0 ].GetGrass()[ 0 ].SetFoliage( "meadow.gupfoliage" );
                layered.layers[ 0 ].GetGrass()[ 0 ].SetGrassType( "Meadow" );
                layered.pages[ 0 ].GetLayers().push_back( 1 );
                layered.pages[ 0 ].GetBlend().push_back( "half.png" );
                TField onLayer;
                onLayer.SetSettings( MakeSettings( false ) );
                onLayer.AddFoliage( "meadow.gupfoliage", MakeMeadow( 50.0f, QuadMesh ) );
                ASSERT_TRUE( onLayer.Attach( *scene.sceneManager, *scene.terrainNode, layered, FlatSamples( layered ), TestGroup, problem ) );
                ASSERT_TRUE( 1 == onLayer.GetSourceCount() && "layer:0" == onLayer.GetSource( 0 )->pageWeights[ 0 ] );
                ASSERT_TRUE( Settle( onLayer, 8.0f, 8.0f ) );
                // the blend is 1 up to the vertex 4 (x = 16): the base has 0 there; from the vertex 5 (x = 20) it has 1: the cell x = 0 stays empty,
                // the cell x = 1 has the 6 columns of plants from x = 21 on and some of the 2 columns on the ramp, in both rows of cells
                ASSERT_TRUE( onLayer.GetInstanceCount() >= 2 * 48 && onLayer.GetInstanceCount() <= 2 * 64 );
                ASSERT_TRUE( 0 == onLayer.GetFailedCellCount() && onLayer.GetRefusals().empty() );
                onLayer.Detach();
            }

            // a variety without a mesh makes nothing and is refused by name
            TField bare;
            bare.SetSettings( MakeSettings( false ) );
            bare.AddFoliage( "meadow.gupfoliage", MakeMeadow( 50.0f, "" ) );
            ASSERT_TRUE( bare.Attach( *scene.sceneManager, *scene.terrainNode, d, samples, TestGroup, problem ) );
            ASSERT_TRUE( 1 == bare.GetRefusals().size() && bare.GetRefusals()[ 0 ].HasSubstr( "no mesh" ) >= 0 );
            ASSERT_TRUE( Settle( bare, 8.0f, 8.0f ) && 0 == bare.GetLiveCellCount() );
            bare.Detach();

            // a mesh that does not exist: the cell fails, says why, and the field goes on
            TField missing;
            missing.SetSettings( MakeSettings( false ) );
            missing.AddFoliage( "meadow.gupfoliage", MakeMeadow( 50.0f, "no/such/Mesh.mesh" ) );
            ASSERT_TRUE( missing.Attach( *scene.sceneManager, *scene.terrainNode, d, samples, TestGroup, problem ) );
            ASSERT_TRUE( Settle( missing, 8.0f, 8.0f ) );
            ASSERT_TRUE( missing.GetFailedCellCount() > 0 && !missing.GetLastProblem().IsNULLOrEmpty() && 0 == missing.GetInstanceCount() );
            missing.Detach();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "GrassField tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    TearDownOgre();
}
