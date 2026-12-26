/*
 *  pluginglueOGRE_TestApp: Tests of the terrain surface of the terrain definitions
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

#include <stdexcept>
#include <math.h>

#include "OgreComponents.h"
#include "OgreException.h"
#include "OgreImage.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreTechnique.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreResourceGroupManager.h"
#include "OgreSceneNode.h"
#include "OgreTextureManager.h"
#include "OgreRoot.h"
#include "OgreWorkQueue.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreScriptCompiler.h"
#include "OgreDataStream.h"

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
#include "OgreTerrain.h"
#include "OgreTerrainGroup.h"
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CSTOPWATCH_H
#include "gucefCORE_CStopwatch.h"
#define GUCEF_CORE_CSTOPWATCH_H
#endif /* GUCEF_CORE_CSTOPWATCH_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#include "pluginglueOGRE_CTerrainBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#include "pluginglueOGRE_CGupTerrainMaterialGenerator.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H
#include "pluginglueOGRE_CGupTerrainSurface.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H
#include "pluginglueOGRE_CGupTerrainLayerArrays.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#include "pluginglueOGRE_CSkyRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRE_CRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#include "TestSupport.h"
#include "TestRenderScene.h"
#include "TestTerrainSurface.h"
#include "common/TestTerrainReference.h"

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

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
namespace {

typedef PLUGINGLUE::OGRE::CTerrainDefinition TDefinition;
typedef PLUGINGLUE::OGRE::CTerrainBuilder TBuilder;
typedef PLUGINGLUE::OGRE::CGupTerrainLayerArrays TArrays;
typedef PLUGINGLUE::OGRE::CGupTerrainMaterialGenerator TGenerator;
typedef PLUGINGLUE::OGRE::CSceneLook TLook;
typedef MATERIAL::CSceneLookDefinition TLookDefinition;
typedef MATERIAL::CLookSettings TLookSettings;

/** The directory of the pictures, a resource location of RenderTestGroup while the tests run */
CORE::CString g_pictureDir;

const UInt32 PageQuads = 8;

/** The longest wait for the derived data of a terrain: 10 minutes, a limit for a stuck queue, not a time budget */
const UInt64 DerivedDataWaitLimitMs = 600000;

/** The light of the tests: from above, away from the mirror direction of the camera above the terrain */
const Ogre::Vector3 SunDirection( 0.3f, -1.0f, 0.2f );

/** The VFS archive and mount of the picture directory */
const char* const PictureArchive = "terrain_surface_test";
const char* const PictureMount = "/terrain_surface_test";

/** Writes an RGBA picture of 'width' x 'height' texels, row 0 first, as PNG into the picture directory */
bool
WritePicture( const CORE::CString& name, UInt32 width, UInt32 height, const GUCEF::vector< UInt8 >& rgba )
{GUCEF_TRACE;

    Ogre::Image image;
    image.loadDynamicImage( const_cast< UInt8* >( &rgba[ 0 ] ), width, height, 1, Ogre::PF_BYTE_RGBA );
    Ogre::DataStreamPtr encoded = image.encode( "png" );
    if ( !encoded )
        return false;
    GUCEF::vector< UInt8 > bytes( encoded->size() );
    if ( bytes.empty() || encoded->read( &bytes[ 0 ], bytes.size() ) != bytes.size() )
        return false;
    CORE::CString path = g_pictureDir;
    CORE::AppendToPath( path, name );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.Opened() )
        return false;
    return file.Write( &bytes[ 0 ], (UInt32) bytes.size(), 1 ) == 1;
}

/** A picture of one colour; the alpha of an albedo is its specular (1 - roughness) */
bool
WriteUniform( const CORE::CString& name, UInt32 size, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > rgba( (size_t) size * size * 4 );
    for ( size_t i=0; i<(size_t) size * size; ++i )
    {
        rgba[ i*4 ] = r;
        rgba[ i*4 + 1 ] = g;
        rgba[ i*4 + 2 ] = b;
        rgba[ i*4 + 3 ] = a;
    }
    return WritePicture( name, size, size, rgba );
}

/** 64 x 64 texels (alpha, the specular, 0.5): white where the texture coordinate u < 0.5, black elsewhere */
bool
WriteStripes( const CORE::CString& name )
{GUCEF_TRACE;

    const UInt32 size = 64;
    GUCEF::vector< UInt8 > rgba( (size_t) size * size * 4, 255 );
    for ( size_t i=0; i<(size_t) size * size; ++i )
        rgba[ i*4 + 3 ] = 128;
    for ( UInt32 y=0; y<size; ++y )
        for ( UInt32 x=size/2; x<size; ++x )
            for ( UInt32 c=0; c<3; ++c )
                rgba[ ( (size_t) y * size + x ) * 4 + c ] = 0;
    return WritePicture( name, size, size, rgba );
}

/** A grey picture with the value 'left' for the columns x < 'split' and 'right' for the others */
bool
WriteGreySplit( const CORE::CString& name, UInt32 size, UInt32 split, UInt8 left, UInt8 right )
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > rgba( (size_t) size * size * 4, 255 );
    for ( UInt32 y=0; y<size; ++y )
        for ( UInt32 x=0; x<size; ++x )
            for ( UInt32 c=0; c<3; ++c )
                rgba[ ( (size_t) y * size + x ) * 4 + c ] = x < split ? left : right;
    return WritePicture( name, size, size, rgba );
}

/** A flat terrain of 'pagesX' pages of 'pageQuads' quads of 1 metre along x and one page along z, without layers */
TDefinition
MakeFlatTerrain( UInt32 pagesX, UInt32 pageQuads = PageQuads )
{GUCEF_TRACE;

    TDefinition definition;
    definition.name = "surface_test";
    definition.heightFile = "surface_test.r16";
    definition.pageQuads = pageQuads;
    definition.pagesX = pagesX;
    definition.pagesZ = 1;
    definition.columns = pagesX * pageQuads + 1;
    definition.rows = pageQuads + 1;
    definition.spacing = 1.0f;
    definition.heightScale = 0.01f;
    definition.heightBias = 0.0f;
    for ( UInt32 p=0; p<pagesX; ++p )
    {
        TDefinition::CPage page;
        page.SetX( p );
        page.SetZ( 0 );
        definition.pages.push_back( page );
    }
    return definition;
}

/** A layer with a flat normal map of height 'height' (0..255) */
TDefinition::CLayer
MakeLayer( const CORE::CString& albedo, const CORE::CString& normal, Float32 repeat )
{GUCEF_TRACE;

    TDefinition::CLayer layer;
    layer.SetName( albedo );
    layer.SetAlbedoSpecular( albedo );
    layer.SetNormalHeight( normal );
    layer.SetRepeat( repeat );
    return layer;
}

/** A scene that looks straight down at ( x, height, z ) with a directional light along 'light' */
class CTerrainTestScene
{
    public:

    CLookTestScene scene;
    Ogre::TerrainGroup* group;

    CTerrainTestScene( const char* textureName, const Ogre::Vector3& cameraPosition, const Ogre::Vector3& light )
        : scene( textureName )
        , group( GUCEF_NULL )
    {GUCEF_TRACE;

        scene.cameraNode->setPosition( cameraPosition );
        // camera x along world x, camera y along world -z, looking down -y
        scene.cameraNode->setOrientation( Ogre::Quaternion( Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, Ogre::Vector3::UNIT_Y ) );
        Ogre::Light* sun = scene.sceneManager->createLight( "terrainSun", Ogre::Light::LT_DIRECTIONAL );
        sun->setDiffuseColour( 1.0f, 1.0f, 1.0f );
        sun->setSpecularColour( 1.0f, 1.0f, 1.0f );
        sun->setPowerScale( 3.0f );
        Ogre::SceneNode* node = scene.sceneManager->getRootSceneNode()->createChildSceneNode();
        node->setDirection( light.normalisedCopy(), Ogre::Node::TS_WORLD );
        node->attachObject( sun );
    }

    ~CTerrainTestScene()
    {GUCEF_TRACE;

        TBuilder::Destroy( group );
    }

    bool Build( const TDefinition& definition )
    {GUCEF_TRACE;

        // flat but for a corner sample of 1 metre in every page (z 0, the first column of the first page and the last column
        // of the others): the light map of Ogre casts its rays from a height above the terrain of a thousandth of the height
        // range of the page, on a page without one every ray hits the page itself
        GUCEF::vector< UInt16 > samples( (size_t) definition.columns * definition.rows, 0 );
        samples[ 0 ] = 100;
        for ( UInt32 p=1; p<definition.pagesX; ++p )
            samples[ ( p + 1 ) * definition.pageQuads ] = 100;
        return Build( definition, samples );
    }

    bool Build( const TDefinition& definition, const GUCEF::vector< UInt16 >& samples )
    {GUCEF_TRACE;

        CORE::CString problem;
        if ( !TBuilder::Build( definition, samples, RenderTestGroup, *scene.sceneManager, Ogre::Vector3::ZERO, group, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface tests: the terrain cannot be built: " << problem );
            return false;
        }
        // the normal maps and light maps of the pages are made in the background after the load: their results are taken
        // in here, as the frames of an application take them. The wait ends on the condition; the limit only keeps a
        // terrain that never finishes from blocking the run and is far above the time on a loaded host
        const UInt64 limitMs = DerivedDataWaitLimitMs;
        CORE::CStopwatch waited( true );
        UInt64 rounds = 0;
        while ( group->isDerivedDataUpdateInProgress() && waited.GetElapsedMilliseconds() < limitMs )
        {
            Ogre::Root::getSingleton().getWorkQueue()->processMainThreadTasks();
            MT::ThreadDelay( 2 );
            ++rounds;
        }
        Ogre::Root::getSingleton().getWorkQueue()->processMainThreadTasks();
        if ( group->isDerivedDataUpdateInProgress() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface tests: the derived data (normal, light and composite maps) of the terrain did not finish within " <<
                             limitMs << " ms (" << rounds << " rounds of main thread tasks): the background work queue of Ogre does not run" );
            return false;
        }
        scene.Draw( GUCEF_NULL );
        scene.Draw( GUCEF_NULL );
        return true;
    }

    /** The pixel that shows the terrain at ( x, 0, z ) */
    bool Pixel( Float32 x, Float32 z, UInt32& px, UInt32& py ) const
    {GUCEF_TRACE;

        const Ogre::Vector4 view = scene.camera->getViewMatrix() * Ogre::Vector4( x, 0.0f, z, 1.0f );
        const Ogre::Vector4 clip = scene.camera->getProjectionMatrix() * view;
        if ( clip.w <= 0.0f )
            return false;
        const Float32 sx = ( clip.x / clip.w * 0.5f + 0.5f ) * (Float32) RenderTargetSize;
        const Float32 sy = ( 0.5f - clip.y / clip.w * 0.5f ) * (Float32) RenderTargetSize;
        if ( sx < 0.0f || sy < 0.0f || sx >= (Float32) RenderTargetSize || sy >= (Float32) RenderTargetSize )
            return false;
        px = (UInt32) sx;
        py = (UInt32) sy;
        return true;
    }

    /** The 8 bit colour channel of the terrain at ( x, 0, z ); -1 outside the picture */
    Int32 Channel( Float32 x, Float32 z, UInt32 channel ) const
    {GUCEF_TRACE;

        UInt32 px = 0, py = 0;
        if ( !Pixel( x, z, px, py ) )
            return -1;
        return scene.Byte( px, py, channel );
    }

    Int32 Sum( Float32 x, Float32 z ) const
    {GUCEF_TRACE;

        return Channel( x, z, 0 ) + Channel( x, z, 1 ) + Channel( x, z, 2 );
    }

    private:

    CTerrainTestScene( const CTerrainTestScene& src );
    CTerrainTestScene& operator=( const CTerrainTestScene& src );
};

bool MakeManyLayerTerrain( TDefinition& definition, bool writePictures );

/** The textures of the tests, written once before the directory becomes a resource location */
bool
WriteTextures( void )
{GUCEF_TRACE;

    bool ok = WriteUniform( "ts_white.png", 4, 230, 230, 230, 128 );
    ok = WriteUniform( "ts_grey.png", 4, 160, 160, 160, 255 ) && ok;
    ok = WriteUniform( "ts_red.png", 4, 255, 0, 0, 128 ) && ok;
    ok = WriteUniform( "ts_green.png", 4, 0, 255, 0, 128 ) && ok;
    ok = WriteUniform( "ts_flat_full.png", 4, 128, 128, 255, 255 ) && ok;
    ok = WriteUniform( "ts_flat_low.png", 4, 128, 128, 255, 51 ) && ok;
    ok = WriteUniform( "ts_flat_high.png", 4, 128, 128, 255, 204 ) && ok;
    ok = WriteUniform( "ts_dielectric.png", 4, 0, 204, 255, 255 ) && ok;
    ok = WriteUniform( "ts_metal.png", 4, 255, 204, 255, 255 ) && ok;
    ok = WriteUniform( "ts_half.png", PageQuads + 1, 128, 128, 128, 255 ) && ok;
    ok = WriteGreySplit( "ts_split.png", PageQuads + 1, 4, 0, 255 ) && ok;
    ok = WriteStripes( "ts_stripes.png" ) && ok;
    ok = WriteUniform( "ts_blue.png", 4, 0, 0, 255, 128 ) && ok;

    // a grey picture with 0 in the rows y < 4 and 255 in the others: the blend of a layer on half a page across the split of ts_split.png
    GUCEF::vector< UInt8 > rows( (size_t) ( PageQuads + 1 ) * ( PageQuads + 1 ) * 4, 255 );
    for ( UInt32 y=0; y<4; ++y )
        for ( UInt32 x=0; x<=PageQuads; ++x )
            for ( UInt32 c=0; c<3; ++c )
                rows[ ( (size_t) y * ( PageQuads + 1 ) + x ) * 4 + c ] = 0;
    ok = WritePicture( "ts_split_rows.png", PageQuads + 1, PageQuads + 1, rows ) && ok;

    // the hole picture per quad: the quad x 2, z 5 is a hole
    GUCEF::vector< UInt8 > holes( (size_t) PageQuads * PageQuads * 4, 0 );
    for ( size_t i=0; i<(size_t) PageQuads * PageQuads; ++i )
        holes[ i*4 + 3 ] = 255;
    for ( UInt32 c=0; c<3; ++c )
        holes[ ( 5 * PageQuads + 2 ) * 4 + c ] = 255;
    ok = WritePicture( "ts_holes.png", PageQuads, PageQuads, holes ) && ok;

    // the same quad with a weight of 160 / 255: a hole from the threshold 0.5 on, none at the threshold 0.7
    for ( UInt32 c=0; c<3; ++c )
        holes[ ( 5 * PageQuads + 2 ) * 4 + c ] = 160;
    ok = WritePicture( "ts_holes_weight.png", PageQuads, PageQuads, holes ) && ok;

    // the shadow hole picture: the quads x 2..5, z 2..5 are holes
    GUCEF::vector< UInt8 > shadowHoles( (size_t) PageQuads * PageQuads * 4, 0 );
    for ( UInt32 z=0; z<PageQuads; ++z )
        for ( UInt32 x=0; x<PageQuads; ++x )
        {
            const size_t i = ( (size_t) z * PageQuads + x ) * 4;
            shadowHoles[ i + 3 ] = 255;
            if ( x >= 2 && x < 6 && z >= 2 && z < 6 )
                shadowHoles[ i ] = shadowHoles[ i + 1 ] = shadowHoles[ i + 2 ] = 255;
        }
    ok = WritePicture( "ts_shadow_holes.png", PageQuads, PageQuads, shadowHoles ) && ok;

    // the layer and blend pictures of the test of 7 layers
    TDefinition manyLayers;
    ok = MakeManyLayerTerrain( manyLayers, true ) && ok;
    return ok;
}

/*-------------------------------------------------------------------------*/

void
TestGeneratorAndDeclaration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the builder installs the generator with the layer declaration albedo, normal, surface" )
        try
        {
            CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_Declaration", Ogre::Vector3( 4.0f, 6.0f, 4.0f ), SunDirection );
            TDefinition definition = MakeFlatTerrain( 1 );
            TDefinition::CLayer layer = MakeLayer( "ts_white.png", "ts_flat_full.png", 2.0f );
            layer.SetSurface( "ts_dielectric.png" );
            definition.layers.push_back( layer );
            definition.pages[ 0 ].GetLayers().push_back( 0 );
            ASSERT_TRUE( test.Build( definition ) );

            TGenerator* generator = TGenerator::GetDefault();
            ASSERT_TRUE( GUCEF_NULL != generator );
            if ( GUCEF_NULL != generator )
            {
                ASSERT_TRUE( 3 == generator->getLayerDeclaration().size() );
                ASSERT_TRUE( "surface" == generator->getLayerDeclaration()[ 2 ].alias );
                ASSERT_TRUE( 1 == generator->GetPageCount() );
            }
            const Ogre::Terrain* terrain = test.group->getTerrain( 0, 0 );
            ASSERT_TRUE( GUCEF_NULL != terrain );
            if ( GUCEF_NULL != terrain )
            {
                ASSERT_TRUE( "ts_dielectric.png" == terrain->getLayerTextureName( 0, 2 ) );
                ASSERT_TRUE( 0 < terrain->getMaterial()->getNumTechniques() );
            }
            ASSERT_TRUE( 100 < test.Sum( 4.0f, 4.0f ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestHoles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: a hole quad of a page shows the clear colour, the quads around it the layer" )
        try
        {
            CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_Holes", Ogre::Vector3( 4.0f, 6.0f, 4.0f ), SunDirection );
            TDefinition definition = MakeFlatTerrain( 1 );
            definition.layers.push_back( MakeLayer( "ts_white.png", "ts_flat_full.png", 2.0f ) );
            definition.pages[ 0 ].GetLayers().push_back( 0 );
            definition.pages[ 0 ].SetHoles( "ts_holes.png" );
            definition.holesPerQuad = true;
            ASSERT_TRUE( test.Build( definition ) );

            const Int32 hole = test.Sum( 2.5f, 5.5f );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface holes: the hole " << hole << ", around it " << test.Sum( 1.5f, 5.5f ) << ", " <<
                       test.Sum( 3.5f, 5.5f ) << ", " << test.Sum( 2.5f, 4.5f ) << ", " << test.Sum( 2.5f, 6.5f ) << ", the mirrored quad " << test.Sum( 2.5f, 2.5f ) );
            ASSERT_TRUE( 0 <= hole && hole < 10 );
            ASSERT_TRUE( 100 < test.Sum( 1.5f, 5.5f ) );
            ASSERT_TRUE( 100 < test.Sum( 3.5f, 5.5f ) );
            ASSERT_TRUE( 100 < test.Sum( 2.5f, 4.5f ) );
            ASSERT_TRUE( 100 < test.Sum( 2.5f, 6.5f ) );
            ASSERT_TRUE( 100 < test.Sum( 2.5f, 2.5f ) );
            ASSERT_TRUE( 100 < test.Sum( 5.5f, 2.5f ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: a hole weight of 160 / 255 is a hole at the threshold 0.5 and none at 0.7" )
        try
        {
            for ( UInt32 t=0; t<2; ++t )
            {
                CTerrainTestScene test( t ? "pluginglueOGRE_TestApp_TerrainSurface_HoleThresholdHigh" : "pluginglueOGRE_TestApp_TerrainSurface_HoleThresholdLow", Ogre::Vector3( 4.0f, 6.0f, 4.0f ), SunDirection );
                TDefinition definition = MakeFlatTerrain( 1 );
                definition.layers.push_back( MakeLayer( "ts_white.png", "ts_flat_full.png", 2.0f ) );
                definition.pages[ 0 ].GetLayers().push_back( 0 );
                definition.pages[ 0 ].SetHoles( "ts_holes_weight.png" );
                definition.holesPerQuad = true;
                definition.holeThreshold = t ? 0.7f : 0.5f;
                ASSERT_TRUE( test.Build( definition ) );
                const Int32 weighted = test.Sum( 2.5f, 5.5f );
                if ( 0 == t )
                    ASSERT_TRUE( 0 <= weighted && weighted < 10 );
                else
                    ASSERT_TRUE( 100 < weighted );
                ASSERT_TRUE( 100 < test.Sum( 1.5f, 5.5f ) );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Red layer of height 0.2 under a green layer of height 0.8 painted at 0.5: red and green at the centre */
void
DrawHeightTransition( Float32 transition, Int32& red, Int32& green )
{GUCEF_TRACE;

    CTerrainTestScene test( transition > 0.5f ? "pluginglueOGRE_TestApp_TerrainSurface_Transition1" : "pluginglueOGRE_TestApp_TerrainSurface_Transition0",
                            Ogre::Vector3( 4.0f, 6.0f, 4.0f ), SunDirection );
    TDefinition definition = MakeFlatTerrain( 1 );
    TDefinition::CLayer low = MakeLayer( "ts_red.png", "ts_flat_low.png", 2.0f );
    low.SetBlend( TDefinition::BlendHeightTransition );
    low.SetHeightTransition( transition );
    TDefinition::CLayer high = MakeLayer( "ts_green.png", "ts_flat_high.png", 2.0f );
    high.SetBlend( TDefinition::BlendHeightTransition );
    high.SetHeightTransition( transition );
    definition.layers.push_back( low );
    definition.layers.push_back( high );
    definition.pages[ 0 ].GetLayers().push_back( 0 );
    definition.pages[ 0 ].GetLayers().push_back( 1 );
    definition.pages[ 0 ].GetBlend().push_back( "ts_half.png" );
    red = green = -1;
    if ( !test.Build( definition ) )
        return;
    red = test.Channel( 4.0f, 4.0f, 0 );
    green = test.Channel( 4.0f, 4.0f, 1 );
}

void
TestHeightTransition( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the height transition blend shows the higher layer with a small transition and mixes with a large one" )
        try
        {
            Int32 red0 = 0, green0 = 0, red1 = 0, green1 = 0;
            DrawHeightTransition( 0.0f, red0, green0 );
            DrawHeightTransition( 1.0f, red1, green1 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface height transition: transition 0 red " << red0 << " green " << green0 <<
                       ", transition 1 red " << red1 << " green " << green1 );
            // the weights by the rule: transition 0 red / green 0.09, transition 1 red / green 0.7
            ASSERT_TRUE( 40 < green0 && red0 * 5 < green0 );
            ASSERT_TRUE( 40 < green1 && red1 * 10 > green1 * 4 && red1 < green1 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The sums at ( 1, 4 ), ( 3, 4 ), ( 4, 1 ) and ( 4, 3 ) of a striped layer of repeat 4 with an offset and a rotation */
void
DrawStripes( const char* name, Float32 offsetX, Float32 rotation, Int32 sums[ 4 ] )
{GUCEF_TRACE;

    CTerrainTestScene test( name, Ogre::Vector3( 4.0f, 6.0f, 4.0f ), SunDirection );
    TDefinition definition = MakeFlatTerrain( 1 );
    TDefinition::CLayer layer = MakeLayer( "ts_stripes.png", "ts_flat_full.png", 4.0f );
    layer.SetOffset( 0, offsetX );
    layer.SetRotation( rotation );
    definition.layers.push_back( layer );
    definition.pages[ 0 ].GetLayers().push_back( 0 );
    sums[ 0 ] = sums[ 1 ] = sums[ 2 ] = sums[ 3 ] = -1;
    if ( !test.Build( definition ) )
        return;
    sums[ 0 ] = test.Sum( 1.0f, 4.0f );
    sums[ 1 ] = test.Sum( 3.0f, 4.0f );
    sums[ 2 ] = test.Sum( 4.0f, 1.0f );
    sums[ 3 ] = test.Sum( 4.0f, 3.0f );
}

/** A white stripe: bright; a black stripe: its specular reflection only (the stripes have a specular of 0.5) */
bool
IsWhite( Int32 sum )
{GUCEF_TRACE;

    return sum > 450;
}

bool
IsBlack( Int32 sum )
{GUCEF_TRACE;

    return 0 <= sum && sum < 150;
}

void
TestOffsetAndRotation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: an offset of half a repeat swaps the stripes of a layer, a rotation of 90 degrees turns them" )
        try
        {
            Int32 plain[ 4 ], shifted[ 4 ], turned[ 4 ];
            DrawStripes( "pluginglueOGRE_TestApp_TerrainSurface_Stripes", 0.0f, 0.0f, plain );
            DrawStripes( "pluginglueOGRE_TestApp_TerrainSurface_Shifted", 2.0f, 0.0f, shifted );
            DrawStripes( "pluginglueOGRE_TestApp_TerrainSurface_Turned", 0.0f, 1.5707963f, turned );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface stripes: plain " << plain[ 0 ] << " " << plain[ 1 ] << " " << plain[ 2 ] << " " << plain[ 3 ] <<
                       ", shifted " << shifted[ 0 ] << " " << shifted[ 1 ] << " " << shifted[ 2 ] << " " << shifted[ 3 ] <<
                       ", turned " << turned[ 0 ] << " " << turned[ 1 ] << " " << turned[ 2 ] << " " << turned[ 3 ] );
            // u = x / 4: white at x 1, black at x 3
            ASSERT_TRUE( IsWhite( plain[ 0 ] ) && IsBlack( plain[ 1 ] ) );
            // u = ( x + 2 ) / 4
            ASSERT_TRUE( IsBlack( shifted[ 0 ] ) && IsWhite( shifted[ 1 ] ) );
            // u = -z / 4: black at z 1, white at z 3; x does not change it
            ASSERT_TRUE( IsBlack( turned[ 2 ] ) && IsWhite( turned[ 3 ] ) );
            ASSERT_TRUE( ( IsWhite( turned[ 0 ] ) && IsWhite( turned[ 1 ] ) ) || ( IsBlack( turned[ 0 ] ) && IsBlack( turned[ 1 ] ) ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPageSeam( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: a layer runs on over the border of two pages in the space of the grid" )
        try
        {
            CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_Seam", Ogre::Vector3( 7.5f, 11.0f, 4.0f ), SunDirection );
            TDefinition definition = MakeFlatTerrain( 2 );
            definition.layers.push_back( MakeLayer( "ts_stripes.png", "ts_flat_full.png", 3.0f ) );
            definition.pages[ 0 ].GetLayers().push_back( 0 );
            definition.pages[ 1 ].GetLayers().push_back( 0 );
            ASSERT_TRUE( test.Build( definition ) );

            // white where x / 3 has a fraction below 0.5: the stripes of 1.5 metres continue over x = 8
            const Int32 a = test.Sum( 3.75f, 4.0f ), b = test.Sum( 5.25f, 4.0f ), c = test.Sum( 9.75f, 4.0f ), d = test.Sum( 11.25f, 4.0f );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface seam: x 3.75 " << a << ", 5.25 " << b << ", 9.75 " << c << ", 11.25 " << d );
            ASSERT_TRUE( IsWhite( a ) && IsBlack( b ) );
            ASSERT_TRUE( IsWhite( c ) && IsBlack( d ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestMetallicSurface( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the surface texture of a layer makes a metallic layer darker than a dielectric one in diffuse light" )
        try
        {
            CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_Metal", Ogre::Vector3( 4.0f, 6.0f, 4.0f ), Ogre::Vector3( 1.0f, -1.0f, 0.0f ) );
            TDefinition definition = MakeFlatTerrain( 1 );
            TDefinition::CLayer dielectric = MakeLayer( "ts_grey.png", "ts_flat_full.png", 2.0f );
            dielectric.SetSurface( "ts_dielectric.png" );
            TDefinition::CLayer metal = MakeLayer( "ts_grey.png", "ts_flat_full.png", 2.0f );
            metal.SetSurface( "ts_metal.png" );
            definition.layers.push_back( dielectric );
            definition.layers.push_back( metal );
            definition.pages[ 0 ].GetLayers().push_back( 0 );
            definition.pages[ 0 ].GetLayers().push_back( 1 );
            definition.pages[ 0 ].GetBlend().push_back( "ts_split.png" );
            ASSERT_TRUE( test.Build( definition ) );

            const Int32 left = test.Sum( 1.5f, 4.0f ), right = test.Sum( 6.5f, 4.0f );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface metal: dielectric " << left << ", metallic " << right );
            ASSERT_TRUE( 60 < left );
            ASSERT_TRUE( 0 <= right && right * 10 < left * 6 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The sum of the 8 bit colour channels at the point ( x, y, z ); -1 outside the picture */
Int32
PointSum( const CTerrainTestScene& test, const Ogre::Vector3& point )
{GUCEF_TRACE;

    const Ogre::Vector4 clip = test.scene.camera->getProjectionMatrix() * ( test.scene.camera->getViewMatrix() * Ogre::Vector4( point.x, point.y, point.z, 1.0f ) );
    if ( clip.w <= 0.0f )
        return -1;
    const Float32 sx = ( clip.x / clip.w * 0.5f + 0.5f ) * (Float32) RenderTargetSize;
    const Float32 sy = ( 0.5f - clip.y / clip.w * 0.5f ) * (Float32) RenderTargetSize;
    if ( sx < 0.0f || sy < 0.0f || sx >= (Float32) RenderTargetSize || sy >= (Float32) RenderTargetSize )
        return -1;
    return test.scene.Byte( (UInt32) sx, (UInt32) sy, 0 ) + test.scene.Byte( (UInt32) sx, (UInt32) sy, 1 ) + test.scene.Byte( (UInt32) sx, (UInt32) sy, 2 );
}

/** A lit material that receives the texture shadows of the scene, made with the sub render states of the shader generator */
bool
MakeShadowReceiverMaterial( const CORE::CString& name, Ogre::SceneManager* sceneManager, Float32 diffuse )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name, RenderTestGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setDiffuse( diffuse, diffuse, diffuse, 1.0f );
    pass->setAmbient( diffuse, diffuse, diffuse );
    pass->setSpecular( Ogre::ColourValue::Black );
    ShaderGenerator& generator = ShaderGenerator::getSingleton();
    // the shadow mapping state reads the shadow textures of the scene manager that the generator renders for
    generator._setActiveSceneManager( sceneManager );
    TargetRenderStatePtr state( new TargetRenderState() );
    state->setLightCount( 1 );
    state->link( { SRS_TRANSFORM, SRS_VERTEX_COLOUR, SRS_PER_PIXEL_LIGHTING }, pass, pass );
    RenderState shadow;
    shadow.addTemplateSubRenderState( generator.createSubRenderState( SRS_SHADOW_MAPPING ) );
    state->link( shadow, pass, pass );
    state->acquirePrograms( pass );
    pass->getUserObjectBindings().setUserAny( TargetRenderState::UserKey, state );
    material->load();
    return material->getNumSupportedTechniques() > 0;
}

/*-------------------------------------------------------------------------*/

void
TestShadowHoles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the shadow caster of a terrain lets the light through its holes onto the ground below, the solid terrain shadows it" )
        const CORE::CString groundMaterial = "pluginglueOGRE_TestApp/TerrainSurface/ShadowGround";
        try
        {
            // the sun along ( 0.6, -1, 0 ): the terrain at y 0 shadows the ground at y -4 2.4 metres further along +x
            CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_ShadowHoles", Ogre::Vector3( 6.0f, 12.0f, 4.0f ), Ogre::Vector3( 0.6f, -1.0f, 0.0f ) );
            Ogre::SceneManager* sceneManager = test.scene.sceneManager;
            sceneManager->setAmbientLight( Ogre::ColourValue( 0.05f, 0.05f, 0.05f ) );
            sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED );
            sceneManager->setShadowTextureSettings( 2048, 1, Ogre::PF_DEPTH16 );
            sceneManager->setShadowFarDistance( 60.0f );

            TDefinition definition = MakeFlatTerrain( 1 );
            definition.layers.push_back( MakeLayer( "ts_white.png", "ts_flat_full.png", 2.0f ) );
            definition.pages[ 0 ].GetLayers().push_back( 0 );
            definition.pages[ 0 ].SetHoles( "ts_shadow_holes.png" );
            definition.holesPerQuad = true;
            definition.castShadows = true;

            ASSERT_TRUE( MakeShadowReceiverMaterial( groundMaterial, sceneManager, 0.25f ) );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            Ogre::SceneNode* ground = test.scene.AddOrientedSquare( groundMaterial, RenderTestGroup, 40.0f, Ogre::Vector3( 6.0f, -4.0f, 4.0f ),
                                                                    Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, white );
            for ( unsigned short i=0; i<ground->numAttachedObjects(); ++i )
                ground->getAttachedObject( i )->setCastShadows( false );
            if ( !test.Build( definition ) )
                throw std::runtime_error( "the terrain cannot be built" );

            // the terrain material has the caster of the generator in both techniques
            Ogre::Terrain* terrain = test.group->getTerrain( 0, 0 );
            ASSERT_TRUE( GUCEF_NULL != terrain );
            Ogre::MaterialPtr material = terrain->getMaterial();
            ASSERT_TRUE( material && material->getNumTechniques() > 0 );
            Ogre::MaterialPtr caster = material->getTechnique( 0 )->getShadowCasterMaterial();
            ASSERT_TRUE( caster && caster->getName() == material->getName() + "/Caster" );
            for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
                ASSERT_TRUE( material->getTechnique( t )->getShadowCasterMaterial() == caster );
            ASSERT_TRUE( caster->getNumSupportedTechniques() > 0 && caster->getTechnique( 0 )->getPass( 0 )->hasFragmentProgram() );
            test.scene.Draw( GUCEF_NULL );

            // ( 5.2, -4, 4 ) is seen through the hole and lit through the hole ( 3.8, 0, 4 ); ( 9.5, -4, 4 ) is seen past the
            // terrain and shadowed by the solid quads at ( 7.1, 0, 4 ); ( 13, -4, 4 ) is lit past the terrain
            const Int32 throughHole = PointSum( test, Ogre::Vector3( 5.2f, -4.0f, 4.0f ) );
            const Int32 shadowed = PointSum( test, Ogre::Vector3( 9.5f, -4.0f, 4.0f ) );
            const Int32 lit = PointSum( test, Ogre::Vector3( 13.0f, -4.0f, 4.0f ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface shadow holes: ground lit through the hole " << throughHole << ", shadowed by the terrain " << shadowed << ", lit " << lit );
            ASSERT_TRUE( 60 < lit && lit < 700 );
            ASSERT_TRUE( 0 <= shadowed && shadowed * 2 < lit );
            ASSERT_TRUE( throughHole >= lit - 24 && throughHole <= lit + 24 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }

        // the sub render states of the ground material go before the shader generator: the target render state lives in
        // the user bindings of the pass, and a removed material puts its passes in the pass graveyard of Ogre that is only
        // emptied by the next frame, so the state is released here
        try
        {
            Ogre::MaterialPtr ground = Ogre::MaterialManager::getSingleton().getByName( groundMaterial, RenderTestGroup );
            if ( ground )
            {
                for ( unsigned short t=0; t<ground->getNumTechniques(); ++t )
                    for ( unsigned short p=0; p<ground->getTechnique( t )->getNumPasses(); ++p )
                        ground->getTechnique( t )->getPass( p )->getUserObjectBindings().eraseUserAny( Ogre::RTShader::TargetRenderState::UserKey );
                Ogre::MaterialManager::getSingleton().remove( ground );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

const char* const LookMeshMaterial = "pluginglueOGRE_TestApp/TerrainSurface/LookMesh";

/** A look of relative units without tonemapping, with the fog 'fog' and the exposure compensation 'compensation' */
TLookDefinition
TerrainLook( const TLookDefinition::SFog& fog, Float32 compensation )
{GUCEF_TRACE;

    TLookDefinition definition;
    definition.lightingUnits = "relative";
    definition.look.overrides = TLookSettings::OVERRIDE_TONEMAP | TLookSettings::OVERRIDE_EXPOSURE;
    definition.look.tonemapper = TLookSettings::TONEMAPPER_NONE;
    definition.look.exposureCompensation = compensation;
    definition.fog = fog;
    return definition;
}

/** The results of DrawTerrainLook at the terrain point ( 4, 0, 4 ) and the mesh point ( 12, 0, 4 ) */
class CTerrainLookPixels
{
    public:

    Float64 terrain;                        /**< the scene value (green) of the terrain */
    Float64 mesh;                           /**< the scene value (green) of the mesh */
    Float64 terrainDistance;                /**< the distance of the camera to the terrain point */
    Float64 meshDistance;
    Float64 terrainTransmittance;           /**< the CPU cloud transmittance of the sun at the terrain point */
    Float64 meshTransmittance;
    bool hasCloudShadowTechnique;           /**< whether a technique of the terrain material outside the default scheme has the cloud shadow unit */

    CTerrainLookPixels( void )
        : terrain( 0.0 ), mesh( 0.0 ), terrainDistance( 0.0 ), meshDistance( 0.0 ), terrainTransmittance( 1.0 ), meshTransmittance( 1.0 ),
          hasCloudShadowTechnique( false )
    {GUCEF_TRACE;
    }
};

/**
 *  A flat grey terrain over x, z 0..8 and a grey metal roughness square of 8 m at x 8..16 beside it, both at y 0, seen
 *  from ( 8, 10, 4 ) under the look 'definition' and lit by the directional light of the terrain scene along 'light'
 *  (the sun node of the look, its sky light off). Gives the scene values of a terrain and a mesh pixel.
 */
bool
DrawTerrainLook( const char* name, TLookDefinition definition, const Ogre::Vector3& light, CTerrainLookPixels& pixels )
{GUCEF_TRACE;

    if ( !Ogre::MaterialManager::getSingleton().resourceExists( LookMeshMaterial, RenderTestGroup ) &&
         !MakePbrMaterial( LookMeshMaterial, RenderTestGroup, 0.5f, 1.0f ) )
        return false;
    CTerrainTestScene test( ( CORE::CString( "pluginglueOGRE_TestApp_TerrainSurface_" ) + name ).C_String(), Ogre::Vector3( 8.0f, 10.0f, 4.0f ), light );
    TDefinition terrainDefinition = MakeFlatTerrain( 1 );
    terrainDefinition.layers.push_back( MakeLayer( "ts_grey.png", "ts_flat_full.png", 2.0f ) );
    terrainDefinition.pages[ 0 ].GetLayers().push_back( 0 );
    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    test.scene.AddOrientedSquare( LookMeshMaterial, RenderTestGroup, 8.0f, Ogre::Vector3( 12.0f, 0.0f, 4.0f ),
                                  Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, white );
    if ( !test.Build( terrainDefinition ) )
        return false;

    Ogre::Light* sunLight = test.scene.sceneManager->getLight( "terrainSun" );
    definition.sunNode = sunLight->getParentSceneNode()->getName();
    const Ogre::Vector3 towardsSun = -light.normalisedCopy();
    const Float32 sun[ 3 ] = { towardsSun.x, towardsSun.y, towardsSun.z };
    TLook look;
    look.Enable( TLook::FEATURE_SKY_LIGHT, false );
    CORE::CString problem;
    if ( !look.Create( test.scene.sceneManager, test.scene.viewport, definition, RenderTestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << problem );
        return false;
    }
    look.SetSunDirection( sun );
    test.scene.Draw( &look );
    test.scene.Draw( &look );

    bool ok = true;
    UInt32 px = 0, py = 0;
    const Ogre::Vector3 camera = test.scene.camera->getDerivedPosition();
    const Ogre::Vector3 terrainPoint( 4.0f, 0.0f, 4.0f ), meshPoint( 12.0f, 0.0f, 4.0f );
    if ( test.Pixel( terrainPoint.x, terrainPoint.z, px, py ) )
        pixels.terrain = test.scene.Hdr( px, py, 1 );
    else
        ok = false;
    if ( test.Pixel( meshPoint.x, meshPoint.z, px, py ) )
        pixels.mesh = test.scene.Hdr( px, py, 1 );
    else
        ok = false;
    pixels.terrainDistance = ( terrainPoint - camera ).length();
    pixels.meshDistance = ( meshPoint - camera ).length();
    const PLUGINGLUE::OGRE::CSkyRenderable* sky = look.GetSky();
    if ( GUCEF_NULL != sky )
    {
        const Float32 terrainPlace[ 3 ] = { terrainPoint.x, terrainPoint.y, terrainPoint.z };
        const Float32 meshPlace[ 3 ] = { meshPoint.x, meshPoint.y, meshPoint.z };
        pixels.terrainTransmittance = sky->GetCloudTransmittance( terrainPlace, sun );
        pixels.meshTransmittance = sky->GetCloudTransmittance( meshPlace, sun );
    }

    // the terrain material has techniques of the look scheme, the main one with the cloud shadow map when it is drawn
    Ogre::Terrain* terrain = test.group->getTerrain( 0, 0 );
    Ogre::MaterialPtr material = GUCEF_NULL != terrain ? terrain->getMaterial() : Ogre::MaterialPtr();
    if ( material )
    {
        for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = material->getTechnique( t );
            if ( technique->getSchemeName() == Ogre::MSN_DEFAULT || 0 == technique->getNumPasses() )
                continue;
            Ogre::Pass* pass = technique->getPass( 0 );
            for ( unsigned short u=0; u<pass->getNumTextureUnitStates(); ++u )
                if ( pass->getTextureUnitState( u )->_getTexturePtr() && look.GetCloudShadowMap().IsCreated() &&
                     pass->getTextureUnitState( u )->_getTexturePtr() == look.GetCloudShadowMap().GetTexture() )
                    pixels.hasCloudShadowTechnique = true;
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface look " << name << ": terrain " << pixels.terrain << " at " << pixels.terrainDistance << " m, mesh "
        << pixels.mesh << " at " << pixels.meshDistance << " m, cloud transmittance terrain " << pixels.terrainTransmittance << " mesh " << pixels.meshTransmittance
        << ", techniques " << ( material ? material->getNumTechniques() : 0 ) );
    look.Destroy();
    return ok;
}

/*-------------------------------------------------------------------------*/

void
TestTerrainLook( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the terrain takes the exposure, the height fog and the cloud shadow of a scene look as a mesh beside it does" )
        try
        {
            const Ogre::Vector3 light( 0.3f, -1.0f, 0.2f );
            const TLookDefinition::SFog noFog;
            CTerrainLookPixels base, exposed, fogged, clear, cloudy;
            ASSERT_TRUE( DrawTerrainLook( "LookBase", TerrainLook( noFog, 0.0f ), light, base ) );
            ASSERT_TRUE( base.terrain > 0.01 && base.mesh > 0.01 );

            // an exposure compensation of -1 EV halves both
            ASSERT_TRUE( DrawTerrainLook( "LookExposure", TerrainLook( noFog, -1.0f ), light, exposed ) );
            const Float64 terrainExposure = exposed.terrain / base.terrain;
            const Float64 meshExposure = exposed.mesh / base.mesh;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface look: exposure -1 EV, terrain x " << terrainExposure << ", mesh x " << meshExposure );
            ASSERT_TRUE( ::fabs( terrainExposure - 0.5 ) < 0.01 );
            ASSERT_TRUE( ::fabs( meshExposure - 0.5 ) < 0.01 );

            // white exponential fog without height falloff: value x T + ( 1 - T ), T = e^( -density x distance )
            TLookDefinition::SFog fog;
            fog.mode = TLookDefinition::FOGMODE_EXP;
            fog.density = 0.05f;
            fog.heightFalloff = 0.0f;
            fog.height = 0.0f;
            fog.maxOpacity = 1.0f;
            fog.colour[ 0 ] = fog.colour[ 1 ] = fog.colour[ 2 ] = 1.0f;
            ASSERT_TRUE( DrawTerrainLook( "LookFog", TerrainLook( fog, 0.0f ), light, fogged ) );
            const Float64 terrainT = ::exp( -(Float64) fog.density * fogged.terrainDistance );
            const Float64 meshT = ::exp( -(Float64) fog.density * fogged.meshDistance );
            const Float64 terrainFog = base.terrain * terrainT + ( 1.0 - terrainT );
            const Float64 meshFog = base.mesh * meshT + ( 1.0 - meshT );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface look: fog, terrain " << fogged.terrain << " (closed form " << terrainFog << "), mesh "
                << fogged.mesh << " (closed form " << meshFog << ")" );
            ASSERT_TRUE( ::fabs( fogged.terrain - terrainFog ) < 0.01 * terrainFog );
            ASSERT_TRUE( ::fabs( fogged.mesh - meshFog ) < 0.01 * meshFog );

            // an overcast volumetric layer: cloudy / clear is the CPU cloud transmittance of the sun, on the terrain and the mesh
            TLookDefinition clearLook = TerrainLook( noFog, 0.0f );
            clearLook.sky.kind = "gradient";
            clearLook.sky.starsBrightness = 0.0f;
            clearLook.sky.sunDiscLuminanceScale = 0.0f;
            clearLook.sky.clouds.kind = TLookDefinition::CLOUDS_VOLUMETRIC;
            clearLook.sky.clouds.coverage = 1.0f;
            clearLook.sky.clouds.bottomAltitude = 1500.0f;
            clearLook.sky.clouds.thickness = 300.0f;
            clearLook.sky.clouds.density = 0.1f;
            clearLook.sky.clouds.shapeScale = 16.0f;
            clearLook.sky.clouds.windSpeed = 0.0f;
            TLookDefinition cloudyLook = clearLook;
            clearLook.sky.clouds.kind = TLookDefinition::CLOUDS_NONE;
            ASSERT_TRUE( DrawTerrainLook( "LookClear", clearLook, light, clear ) );
            ASSERT_TRUE( DrawTerrainLook( "LookCloudy", cloudyLook, light, cloudy ) );
            ASSERT_TRUE( clear.terrain > 0.01 && clear.mesh > 0.01 );
            const Float64 terrainRatio = cloudy.terrain / clear.terrain;
            const Float64 meshRatio = cloudy.mesh / clear.mesh;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface look: clouds, terrain cloudy / clear " << terrainRatio << " (CPU " << cloudy.terrainTransmittance
                << "), mesh " << meshRatio << " (CPU " << cloudy.meshTransmittance << ")" );
            ASSERT_TRUE( cloudy.hasCloudShadowTechnique );
            ASSERT_TRUE( cloudy.terrainTransmittance < 0.9 );
            ASSERT_TRUE( ::fabs( terrainRatio - cloudy.terrainTransmittance ) < 0.02 );
            ASSERT_TRUE( ::fabs( meshRatio - cloudy.meshTransmittance ) < 0.02 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

typedef PLUGINGLUE::OGRE::CGupTerrainSurface TSurface;

/** The test of the layer count: 2 pages of 32 quads, 7 layers */
const UInt32 ManyQuads = 32;
const UInt32 ManyLayers = 7;

/**
 *  The blend values (0..255) of the page layers 1..6 per cell of a page: 4 columns of 8 quads by 2 rows of 16 quads,
 *  cell = column + 4 row. The cells 0..6 show one layer each, cell 7 a mix
 */
const UInt8 g_cellBlend[ 2 ][ 8 ][ 6 ] = {
    { { 0, 0, 0, 0, 0, 0 }, { 255, 0, 0, 0, 0, 0 }, { 0, 255, 0, 0, 0, 0 }, { 0, 0, 255, 0, 0, 0 },
      { 0, 0, 0, 255, 0, 0 }, { 0, 0, 0, 0, 255, 0 }, { 0, 0, 0, 0, 0, 255 }, { 0, 128, 0, 0, 153, 102 } },
    { { 0, 0, 0, 0, 0, 0 }, { 255, 0, 0, 0, 0, 0 }, { 0, 255, 0, 0, 0, 0 }, { 0, 0, 255, 0, 0, 0 },
      { 0, 0, 0, 255, 0, 0 }, { 0, 0, 0, 0, 255, 0 }, { 0, 0, 0, 0, 0, 255 }, { 64, 77, 128, 191, 32, 96 } } };

/** The layers of the definition per page, base first: the second page has them in another order, the alpha layer third */
const UInt32 g_pageLayers[ 2 ][ ManyLayers ] = { { 0, 1, 2, 3, 4, 5, 6 }, { 3, 0, 6, 1, 5, 2, 4 } };

/** The albedo of the layers (alpha 0: roughness 1), the sides of their pictures and the colour channels that dominate them (bit 0 red, 1 green, 2 blue) */
const UInt8 g_layerColour[ ManyLayers ][ 3 ] = { { 200, 40, 40 }, { 40, 200, 40 }, { 40, 40, 200 }, { 200, 200, 40 }, { 200, 40, 200 }, { 40, 200, 200 }, { 230, 230, 230 } };
const UInt32 g_layerSide[ ManyLayers ] = { 4, 8, 16, 4, 32, 8, 2 };
const UInt32 g_layerPattern[ ManyLayers ] = { 1, 2, 4, 3, 5, 6, 7 };

/** The layer heights of the normal pictures (alpha) of layer 4 (height transition) and layer 5 (height); the others are flat of height 255 */
const UInt8 g_layerHeight[ ManyLayers ] = { 255, 255, 255, 255, 102, 204, 255 };

/** The definition of the layer count test and, with 'writePictures', its pictures: layer 4 blends by height transition, 5 by height, 6 by alpha */
bool
MakeManyLayerTerrain( TDefinition& definition, bool writePictures )
{GUCEF_TRACE;

    bool ok = true;
    definition = MakeFlatTerrain( 2, ManyQuads );
    for ( UInt32 d=0; d<ManyLayers; ++d )
    {
        const CORE::CString albedo = "tl_albedo" + CORE::CString( CORE::UInt32ToString( d ) ) + ".png";
        ok = ( !writePictures || WriteUniform( albedo, g_layerSide[ d ], g_layerColour[ d ][ 0 ], g_layerColour[ d ][ 1 ], g_layerColour[ d ][ 2 ], 0 ) ) && ok;
        CORE::CString normal = "ts_flat_full.png";
        if ( 255 != g_layerHeight[ d ] )
        {
            normal = "tl_normal" + CORE::CString( CORE::UInt32ToString( d ) ) + ".png";
            ok = ( !writePictures || WriteUniform( normal, 8, 128, 128, 255, g_layerHeight[ d ] ) ) && ok;
        }
        definition.layers.push_back( MakeLayer( albedo, normal, 4.0f ) );
    }
    definition.layers[ 2 ].SetSurface( "ts_dielectric.png" );
    definition.layers[ 4 ].SetBlend( TDefinition::BlendHeightTransition );
    definition.layers[ 4 ].SetHeightTransition( 0.2f );
    definition.layers[ 5 ].SetBlend( TDefinition::BlendHeight );
    definition.layers[ 6 ].SetBlend( TDefinition::BlendAlpha );

    const UInt32 side = ManyQuads + 1;
    for ( UInt32 p=0; p<2; ++p )
    {
        for ( UInt32 l=0; l<ManyLayers; ++l )
            definition.pages[ p ].GetLayers().push_back( g_pageLayers[ p ][ l ] );
        for ( UInt32 l=1; l<ManyLayers; ++l )
        {
            GUCEF::vector< UInt8 > rgba( (size_t) side * side * 4, 255 );
            for ( UInt32 z=0; z<side; ++z )
                for ( UInt32 x=0; x<side; ++x )
                {
                    const UInt32 cell = std::min( x / 8, (UInt32) 3 ) + 4 * std::min( z / 16, (UInt32) 1 );
                    for ( UInt32 c=0; c<3; ++c )
                        rgba[ ( (size_t) z * side + x ) * 4 + c ] = g_cellBlend[ p ][ cell ][ l - 1 ];
                }
            const CORE::CString name = "tl_blend" + CORE::CString( CORE::UInt32ToString( p ) ) + "_" + CORE::UInt32ToString( l ) + ".png";
            ok = ( !writePictures || WritePicture( name, side, side, rgba ) ) && ok;
            definition.pages[ p ].GetBlend().push_back( name );
        }
    }
    return ok;
}

/** The colour (0..1, the albedo as the composite map holds it) of page 'page' for the blend values 'blend' of its layers (0..1, index 0 not read) */
void
ExpectedLayerColour( const TDefinition& definition, UInt32 page, const Float32 blend[ ManyLayers ], Float32 rgb[ 3 ] )
{GUCEF_TRACE;

    UInt32 modes[ ManyLayers ];
    Float32 heights[ ManyLayers ], transitions[ ManyLayers ], weights[ ManyLayers ];
    for ( UInt32 l=0; l<ManyLayers; ++l )
    {
        const UInt32 d = g_pageLayers[ page ][ l ];
        modes[ l ] = TSurface::GetBlendMode( definition.layers[ d ].GetBlend() );
        heights[ l ] = (Float32) g_layerHeight[ d ] / 255.0f;
        transitions[ l ] = definition.layers[ d ].GetHeightTransition();
    }
    TSurface::GetLayerWeights( ManyLayers, blend, modes, heights, transitions, weights );
    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 0.0f;
    for ( UInt32 l=0; l<ManyLayers; ++l )
        for ( UInt32 c=0; c<3; ++c )
            rgb[ c ] += weights[ l ] * (Float32) g_layerColour[ g_pageLayers[ page ][ l ] ][ c ] / 255.0f;
}

/** The texels of a texture as RGBA bytes, row 0 first */
bool
ReadTexels( const Ogre::TexturePtr& texture, GUCEF::vector< UInt8 >& rgba, UInt32& width, UInt32& height )
{GUCEF_TRACE;

    if ( !texture )
        return false;
    width = texture->getWidth();
    height = texture->getHeight();
    rgba.assign( (size_t) width * height * 4, 0 );
    Ogre::PixelBox box( width, height, 1, Ogre::PF_BYTE_RGBA, &rgba[ 0 ] );
    texture->getBuffer()->blitToMemory( box );
    return true;
}

/** The surface state of the first technique of the material of 'terrain' */
const TSurface*
FindSurfaceState( const Ogre::Terrain* terrain )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = terrain->getMaterial();
    if ( !material || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
        return GUCEF_NULL;
    const Ogre::Any& any = material->getTechnique( 0 )->getPass( 0 )->getUserObjectBindings().getUserAny( Ogre::RTShader::TargetRenderState::UserKey );
    const Ogre::RTShader::TargetRenderStatePtr* state = any.has_value() ? Ogre::any_cast< Ogre::RTShader::TargetRenderStatePtr >( &any ) : GUCEF_NULL;
    if ( GUCEF_NULL == state || !*state )
        return GUCEF_NULL;
    const Ogre::RTShader::SubRenderStateList& states = (*state)->getSubRenderStates();
    for ( size_t i=0; i<states.size(); ++i )
        if ( states[ i ]->getType() == TSurface::GetTypeName() )
            return static_cast< const TSurface* >( states[ i ] );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
TestLayerWeights( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the layer weights of the weight, height and alpha blends and the definition members of the texture arrays" )
        try
        {
            const Float32 tolerance = 1e-6f;
            const Float32 heightsOne[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Float32 transitions[ 3 ] = { 0.1f, 0.1f, 0.1f };
            Float32 w[ 3 ] = { 0.0f, 0.0f, 0.0f };

            // weight blend: layer 2 0.3, layer 1 0.2 of what is left, the base the rest
            const UInt32 weightModes[ 3 ] = { 0, 0, 0 };
            const Float32 weightBlend[ 3 ] = { 0.0f, 0.2f, 0.3f };
            TSurface::GetLayerWeights( 3, weightBlend, weightModes, heightsOne, transitions, w );
            ASSERT_TRUE( fabs( w[ 2 ] - 0.3f ) < tolerance && fabs( w[ 1 ] - 0.14f ) < tolerance && fabs( w[ 0 ] - 0.56f ) < tolerance );

            // height blend of Unreal: painted 0.5 / 0.5, heights 0.9 / 0.1: clamp( lerp( -1, 1, w ) + h ) = 0.9 / 0.1
            const UInt32 heightModes[ 2 ] = { 1, 1 };
            const Float32 heightBlend[ 2 ] = { 0.0f, 0.5f };
            const Float32 heights[ 2 ] = { 0.9f, 0.1f };
            TSurface::GetLayerWeights( 2, heightBlend, heightModes, heights, transitions, w );
            ASSERT_TRUE( fabs( w[ 0 ] - 0.9f ) < tolerance && fabs( w[ 1 ] - 0.1f ) < tolerance );

            // an alpha layer on top: the two layers below share 0.5 / 0.5, then 0.25 of the alpha layer over them
            const UInt32 alphaModes[ 3 ] = { 0, 0, 3 };
            const Float32 alphaBlend[ 3 ] = { 0.0f, 0.5f, 0.25f };
            TSurface::GetLayerWeights( 3, alphaBlend, alphaModes, heightsOne, transitions, w );
            ASSERT_TRUE( fabs( w[ 0 ] - 0.375f ) < tolerance && fabs( w[ 1 ] - 0.375f ) < tolerance && fabs( w[ 2 ] - 0.25f ) < tolerance );

            // an alpha layer below a weight layer: it takes nothing from the sequential blend and goes over all others
            const UInt32 middleModes[ 3 ] = { 0, 3, 0 };
            const Float32 middleBlend[ 3 ] = { 0.0f, 0.4f, 0.5f };
            TSurface::GetLayerWeights( 3, middleBlend, middleModes, heightsOne, transitions, w );
            ASSERT_TRUE( fabs( w[ 0 ] - 0.3f ) < tolerance && fabs( w[ 1 ] - 0.4f ) < tolerance && fabs( w[ 2 ] - 0.3f ) < tolerance );

            // the definition: the alpha blend and the size of the texture array slices survive a round trip
            TDefinition definition = MakeFlatTerrain( 1 );
            definition.layers.push_back( MakeLayer( "ts_red.png", "ts_flat_full.png", 2.0f ) );
            definition.layers.push_back( MakeLayer( "ts_green.png", "ts_flat_full.png", 2.0f ) );
            definition.layers[ 1 ].SetBlend( TDefinition::BlendAlpha );
            definition.textureArraySize = 256;
            definition.pages[ 0 ].GetLayers().push_back( 0 );
            definition.pages[ 0 ].GetLayers().push_back( 1 );
            definition.pages[ 0 ].GetBlend().push_back( "ts_half.png" );
            CORE::CString problem;
            const bool valid = definition.Validate( problem );
            if ( !valid )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface layer weights: the definition is not valid: " << problem );
            ASSERT_TRUE( valid );
            CORE::CDataNode document;
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( definition.Serialize( document, settings ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( 256 == back.textureArraySize );
            ASSERT_TRUE( 2 == back.layers.size() && back.layers[ 1 ].GetBlend() == TDefinition::BlendAlpha );
            ASSERT_TRUE( 3 == TSurface::GetBlendMode( TDefinition::BlendAlpha ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A DDS file of BC1 blocks of one colour, with its mipmaps */
bool
WriteSlice( const CORE::CString& name, UInt32 side, UInt16 colour )
{GUCEF_TRACE;

    IMAGE::CDdsFile dds;
    if ( !dds.Create( IMAGE::CDdsFile::FORMAT_BC1, side, side, 1, TArrays::GetLevelCount( side ), 1, false ) )
        return false;
    for ( UInt32 m=0; m<dds.GetMipCount(); ++m )
    {
        UInt8* blocks = dds.GetLevelData( 0, m );
        for ( size_t b=0; b<dds.GetLevelSize( m ); ++b )
            blocks[ b ] = b % 8 < 4 ? (UInt8) ( 0 == b % 2 ? colour & 0xFF : colour >> 8 ) : 0;
    }
    return dds.Save( CORE::CombinePath( g_pictureDir, name ) );
}

/*-------------------------------------------------------------------------*/

void
TestCompressedSlices( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: compressed slices of the layers go into a texture array as they are; slices that are not alike, or not there for every layer, leave the pictures" )
        const bool isSupported = TArrays::IsSupported() && Ogre::Root::getSingleton().getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_DXT );
        GUCEF_TESTFW_SKIP_IF( !isSupported, "the render system has no 2D texture arrays or no BC1" );
        try
        {
            TArrays::TStringVector names( 2, "slice_red.dds" );
            names[ 1 ] = "slice_blue.dds";
            Ogre::TexturePtr slices = TArrays::GetCompressed( names, RenderTestGroup );
            ASSERT_TRUE( slices && Ogre::TEX_TYPE_2D_ARRAY == slices->getTextureType() && Ogre::PF_DXT1 == slices->getFormat() );
            ASSERT_TRUE( slices && 16 == slices->getWidth() && 2 == slices->getDepth() && 4 == slices->getNumMipmaps() );
            ASSERT_TRUE( slices == TArrays::GetCompressed( names, RenderTestGroup ) );
            names[ 1 ] = "slice_small.dds";
            ASSERT_FALSE( TArrays::GetCompressed( names, RenderTestGroup ) );
            names[ 1 ].clear();
            ASSERT_FALSE( TArrays::GetCompressed( names, RenderTestGroup ) );
            names[ 1 ] = "slice_that_is_not_there.dds";
            ASSERT_FALSE( TArrays::GetCompressed( names, RenderTestGroup ) );

            // a terrain whose slices are blue and whose pictures are not is drawn blue
            CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_Slices", Ogre::Vector3( 32.0f, 60.0f, 16.0f ), SunDirection );
            TDefinition definition;
            ASSERT_TRUE( MakeManyLayerTerrain( definition, false ) );
            for ( size_t l=0; l<definition.layers.size(); ++l )
                definition.layers[ l ].SetAlbedoSpecularSlice( "slice_blue.dds" );
            if ( !test.Build( definition ) )
                throw std::runtime_error( "the terrain cannot be built" );
            const Ogre::TerrainGroup::TerrainSlotMap& slots = test.group->getTerrainSlots();
            UInt32 checked = 0;
            for ( Ogre::TerrainGroup::TerrainSlotMap::const_iterator i=slots.begin(); i!=slots.end(); ++i )
            {
                Ogre::Terrain* terrain = GUCEF_NULL != (*i).second ? (*i).second->instance : GUCEF_NULL;
                if ( GUCEF_NULL == terrain )
                    continue;
                terrain->_dirtyCompositeMapRect( Ogre::Rect( 0, 0, terrain->getSize(), terrain->getSize() ) );
                terrain->updateCompositeMap();
                GUCEF::vector< UInt8 > composite;
                UInt32 width = 0, height = 0;
                ASSERT_TRUE( ReadTexels( terrain->getCompositeMap(), composite, width, height ) );
                const size_t centre = ( (size_t) ( height / 2 ) * width + width / 2 ) * 4;
                ASSERT_TRUE( composite.size() > centre + 2 && composite[ centre + 2 ] > 20 && 0 == composite[ centre ] && 0 == composite[ centre + 1 ] );
                ++checked;
            }
            ASSERT_TRUE( 2 == checked );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSevenLayers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: 7 layers on 2 pages through texture arrays: the composite maps equal the CPU blend, all 7 layers are drawn" )
        GUCEF_TESTFW_SKIP_IF( !PLUGINGLUE::OGRE::CGupTerrainLayerArrays::IsSupported(), "the render system has no 2D texture arrays (RSC_TEXTURE_2D_ARRAY)" );
        try
        {
            CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_SevenLayers", Ogre::Vector3( 32.0f, 60.0f, 16.0f ), SunDirection );
            TDefinition definition;
            ASSERT_TRUE( MakeManyLayerTerrain( definition, false ) );
            bool built = test.Build( definition );
            ASSERT_TRUE( built );
            TGenerator* generator = TGenerator::GetDefault();
            Ogre::TerrainGlobalOptions* options = Ogre::TerrainGlobalOptions::getSingletonPtr();
            built = built && GUCEF_NULL != generator && GUCEF_NULL != options && generator->IsUsingTextureArrays();
            ASSERT_TRUE( built );
            if ( built )
            {
                // the composite maps drawn again to hold the albedo: ambient white, no light
                const Ogre::ColourValue ambient = options->getCompositeMapAmbient();
                const Ogre::ColourValue diffuse = options->getCompositeMapDiffuse();
                options->setCompositeMapAmbient( Ogre::ColourValue::White );
                options->setCompositeMapDiffuse( Ogre::ColourValue::Black );
                const Ogre::TerrainGroup::TerrainSlotMap& drawSlots = test.group->getTerrainSlots();
                for ( Ogre::TerrainGroup::TerrainSlotMap::const_iterator i=drawSlots.begin(); i!=drawSlots.end(); ++i )
                {
                    Ogre::Terrain* terrain = GUCEF_NULL != (*i).second ? (*i).second->instance : GUCEF_NULL;
                    if ( GUCEF_NULL == terrain )
                        continue;
                    terrain->_dirtyCompositeMapRect( Ogre::Rect( 0, 0, terrain->getSize(), terrain->getSize() ) );
                    terrain->updateCompositeMap();
                }
                options->setCompositeMapAmbient( ambient );
                options->setCompositeMapDiffuse( diffuse );

                // per page: the GPU composite map against the CPU blend of the read back blend maps, where the blend maps
                // are the same over 3 x 3 texels (the cells, not their borders)
                UInt32 pagesChecked = 0;
                const Ogre::TerrainGroup::TerrainSlotMap& slots = test.group->getTerrainSlots();
                for ( Ogre::TerrainGroup::TerrainSlotMap::const_iterator i=slots.begin(); built && i!=slots.end(); ++i )
                {
                    const Ogre::Terrain* terrain = GUCEF_NULL != (*i).second ? (*i).second->instance : GUCEF_NULL;
                    TGenerator::TDefinitionPtr found;
                    UInt32 page = 0;
                    ASSERT_TRUE( GUCEF_NULL != terrain && generator->FindPage( terrain, found, page ) && page < 2 );
                    if ( GUCEF_NULL == terrain || !found || page >= 2 )
                        continue;
                    ASSERT_TRUE( ManyLayers == terrain->getLayerCount() );
                    ASSERT_TRUE( ManyLayers <= generator->getMaxLayers( terrain ) );
                    const TSurface* surface = FindSurfaceState( terrain );
                    ASSERT_TRUE( GUCEF_NULL != surface && surface->IsUsingTextureArrays() && ManyLayers == surface->GetLayerCount() );

                    const std::vector< Ogre::TexturePtr >& blendTextures = terrain->getBlendTextures();
                    ASSERT_TRUE( 2 == blendTextures.size() );
                    GUCEF::vector< UInt8 > blendTexels[ 2 ], composite;
                    UInt32 blendSide = 0, blendHeight = 0, compositeSide = 0, compositeHeight = 0;
                    bool read = 2 == blendTextures.size();
                    for ( size_t b=0; b<2 && read; ++b )
                        read = ReadTexels( blendTextures[ b ], blendTexels[ b ], blendSide, blendHeight ) && blendSide == blendHeight;
                    read = read && ReadTexels( terrain->getCompositeMap(), composite, compositeSide, compositeHeight ) && compositeSide == compositeHeight;
                    ASSERT_TRUE( read );
                    if ( !read )
                        continue;

                    Float32 largest = 0.0f;
                    UInt64 checked = 0;
                    GUCEF::set< UInt64 > cells;
                    for ( UInt32 y=0; y<compositeSide; ++y )
                        for ( UInt32 x=0; x<compositeSide; ++x )
                        {
                            const Int32 bx = (Int32) ( ( (Float32) x + 0.5f ) / (Float32) compositeSide * (Float32) blendSide );
                            const Int32 by = (Int32) ( ( (Float32) y + 0.5f ) / (Float32) compositeSide * (Float32) blendSide );
                            if ( bx < 1 || by < 1 || bx + 1 >= (Int32) blendSide || by + 1 >= (Int32) blendSide )
                                continue;
                            const size_t centre = ( (size_t) by * blendSide + bx ) * 4;
                            bool uniform = true;
                            for ( Int32 dy=-1; dy<=1 && uniform; ++dy )
                                for ( Int32 dx=-1; dx<=1 && uniform; ++dx )
                                {
                                    const size_t other = ( (size_t) ( by + dy ) * blendSide + ( bx + dx ) ) * 4;
                                    for ( UInt32 c=0; c<4 && uniform; ++c )
                                        uniform = blendTexels[ 0 ][ other + c ] == blendTexels[ 0 ][ centre + c ] && blendTexels[ 1 ][ other + c ] == blendTexels[ 1 ][ centre + c ];
                                }
                            if ( !uniform )
                                continue;
                            Float32 blend[ ManyLayers ] = { 0.0f };
                            UInt64 key = 0;
                            for ( UInt32 l=1; l<ManyLayers; ++l )
                            {
                                const UInt8 value = blendTexels[ ( l - 1 ) / 4 ][ centre + ( l - 1 ) % 4 ];
                                blend[ l ] = (Float32) value / 255.0f;
                                key = key * 256 + value;
                            }
                            cells.insert( key );
                            Float32 rgb[ 3 ];
                            ExpectedLayerColour( definition, page, blend, rgb );
                            const size_t texel = ( (size_t) y * compositeSide + x ) * 4;
                            for ( UInt32 c=0; c<3; ++c )
                                largest = std::max( largest, (Float32) fabs( (Float32) composite[ texel + c ] - rgb[ c ] * 255.0f ) );
                            ++checked;
                        }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface seven layers: page " << page << ", composite map " << compositeSide << " texels, blend maps " <<
                               blendSide << " texels, " << checked << " texels inside " << cells.size() << " cells, largest error against the CPU blend " <<
                               largest << " of 255" );
                    ASSERT_TRUE( 8 == cells.size() );
                    ASSERT_TRUE( checked * 8 > (UInt64) compositeSide * compositeSide );
                    ASSERT_TRUE( largest <= 1.5f );
                    ++pagesChecked;
                }
                ASSERT_TRUE( 2 == pagesChecked );

                // the view from above: every layer shows its colour in the cells it is painted alone in
                UInt32 patterns = 0;
                for ( UInt32 p=0; p<2 && built; ++p )
                    for ( UInt32 cell=0; cell<8; ++cell )
                    {
                        const Float32 x = (Float32) ( p * ManyQuads + ( cell % 4 ) * 8 + 4 ), z = (Float32) ( ( cell / 4 ) * 16 + 8 );
                        const Int32 r = test.Channel( x, z, 0 ), g = test.Channel( x, z, 1 ), b = test.Channel( x, z, 2 );
                        const Int32 top = std::max( r, std::max( g, b ) );
                        if ( top < 30 )
                            continue;
                        const UInt32 pattern = ( r * 2 > top ? 1 : 0 ) | ( g * 2 > top ? 2 : 0 ) | ( b * 2 > top ? 4 : 0 );
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface seven layers: page " << p << " cell " << cell << " at " << x << ", " << z <<
                                   ": " << r << " " << g << " " << b << " (channels " << pattern << ")" );
                        patterns |= 1u << pattern;
                    }
                for ( UInt32 d=0; d<ManyLayers; ++d )
                    ASSERT_TRUE( 0 != ( patterns & ( 1u << g_layerPattern[ d ] ) ) );

                // without texture arrays every layer picture takes a texture unit: fewer layers fit
                const Ogre::Terrain* first = test.group->getTerrain( 0, 0 );
                if ( GUCEF_NULL != first )
                {
                    const UInt32 withArrays = generator->getMaxLayers( first );
                    generator->SetTextureArraysEnabled( false );
                    const UInt32 withoutArrays = generator->getMaxLayers( first );
                    generator->SetTextureArraysEnabled( true );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface seven layers: the most layers with texture arrays " << withArrays << ", without " << withoutArrays );
                    ASSERT_TRUE( withoutArrays < withArrays );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

typedef PLUGINGLUE::OGRE::CRuntimeVirtualTexture TVirtualTexture;

void
TestVirtualTextureVolume( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture: volume coordinates, clipmap level choice by distance and the world height texels of a terrain" )
        try
        {
            // a volume with its corner at ( 100, 0, 50 ), 200 m wide: the corner maps to ( 0, 0 ), the centre to ( 0.5, 0.5 )
            TVirtualTexture volume( "rvt_volume_test" );
            ASSERT_TRUE( &volume == TVirtualTexture::Find( "rvt_volume_test" ) );
            volume.SetVolume( Ogre::Vector3( 100.0f, 0.0f, 50.0f ), Ogre::Quaternion::IDENTITY, Ogre::Vector3( 200.0f, 40.0f, 200.0f ) );
            const Ogre::Vector3 corner = volume.GetVolumeCoordinates( Ogre::Vector3( 100.0f, 0.0f, 50.0f ) );
            const Ogre::Vector3 centre = volume.GetVolumeCoordinates( Ogre::Vector3( 200.0f, 20.0f, 150.0f ) );
            ASSERT_TRUE( corner.distance( Ogre::Vector3::ZERO ) < 1e-5f );
            ASSERT_TRUE( centre.distance( Ogre::Vector3( 0.5f, 0.5f, 0.5f ) ) < 1e-5f );
            // turned a quarter about y: the local x axis runs along world -z
            volume.SetVolume( Ogre::Vector3( 100.0f, 0.0f, 50.0f ), Ogre::Quaternion( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_Y ), Ogre::Vector3( 200.0f, 40.0f, 200.0f ) );
            const Ogre::Vector3 turned = volume.GetVolumeCoordinates( Ogre::Vector3( 100.0f, 0.0f, -50.0f ) );
            ASSERT_TRUE( turned.distance( Ogre::Vector3( 0.5f, 0.0f, 0.0f ) ) < 1e-5f );

            // 4 levels of 25, 50, 100 and 200 m around a camera at the centre of the 200 m volume, 64 texels each
            const Float32 size = 200.0f;
            const UInt32 levels = 4;
            const Float32 edge = 2.0f / 64.0f;
            const Float32 band = 0.125f;
            Ogre::Vector4 rectangles[ levels ];
            for ( UInt32 l=0; l<levels; ++l )
            {
                const Float32 side = 25.0f * (Float32) ( 1u << l );
                const Float32 start = TVirtualTexture::ComputeLevelStart( 100.0f, side, size, side / 8.0f );
                rectangles[ l ] = Ogre::Vector4( start / size, start / size, size / side, size / side );
            }
            const Float32 distances[ 5 ] = { 5.0f, 20.0f, 40.0f, 90.0f, 99.0f };
            const UInt32 expected[ 5 ] = { 0, 1, 2, 3, 3 };
            for ( UInt32 i=0; i<5; ++i )
            {
                Float32 blend = -1.0f;
                const UInt32 level = TVirtualTexture::SelectLevel( rectangles, levels, ( 100.0f + distances[ i ] ) / size, 0.5f, edge, band, blend );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RuntimeVirtualTexture: " << distances[ i ] << " m from the camera: level " << level << ", blend " << blend );
                ASSERT_TRUE( expected[ i ] == level );
            }
            // 11 m: inside level 0 (half width 12.5 m), in the band toward level 1: ( 0.88 - ( 1 - edge - band ) ) / band
            Float32 blend = 0.0f;
            ASSERT_TRUE( 0 == TVirtualTexture::SelectLevel( rectangles, levels, 111.0f / size, 0.5f, edge, band, blend ) );
            ASSERT_TRUE( fabs( blend - ( 0.88f - ( 1.0f - edge - band ) ) / band ) < 1e-4f );
            // with 3 mipmaps a pixel of 9 texels of the first level is larger than a texel of its smallest one, one of 4 texels is not
            ASSERT_TRUE( 0 == TVirtualTexture::SelectLevel( rectangles, levels, 105.0f / size, 0.5f, edge, band, blend, 4.0f, 2 ) );
            ASSERT_TRUE( 2 == TVirtualTexture::SelectLevel( rectangles, levels, 105.0f / size, 0.5f, edge, band, blend, 9.0f, 2 ) );
            // 11.4 m is 0.912 of level 0 and its border at 4 texels a pixel lies at 0.875; the last level holds what no other reaches
            ASSERT_TRUE( 1 == TVirtualTexture::SelectLevel( rectangles, levels, 111.4f / size, 0.5f, edge, band, blend, 4.0f, 2 ) );
            ASSERT_TRUE( 3 == TVirtualTexture::SelectLevel( rectangles, levels, 105.0f / size, 0.5f, edge, band, blend, 1000.0f, 2 ) );
            // outside the volume no level holds the point
            ASSERT_TRUE( levels == TVirtualTexture::SelectLevel( rectangles, levels, 1.2f, 0.5f, edge, band, blend ) );
            // a camera at 103 m snaps to 103.125 m for a level of 25 m (step 3.125 m); a level as wide as the volume is centred
            ASSERT_TRUE( fabs( TVirtualTexture::ComputeLevelStart( 103.0f, 25.0f, size, 3.125f ) - 90.625f ) < 1e-4f );
            ASSERT_TRUE( fabs( TVirtualTexture::ComputeLevelStart( 3.0f, 25.0f, size, 3.125f ) ) < 1e-6f );
            ASSERT_TRUE( fabs( TVirtualTexture::ComputeLevelStart( 3.0f, 400.0f, size, 50.0f ) + 100.0f ) < 1e-4f );

            // world height: a terrain of 8 x 8 quads of 1 m whose height is x metres, a volume from y -1 that is 10 m high over it
            TDefinition definition = MakeFlatTerrain( 1 );
            GUCEF::vector< UInt16 > samples( (size_t) definition.columns * definition.rows, 0 );
            for ( UInt32 r=0; r<definition.rows; ++r )
                for ( UInt32 c=0; c<definition.columns; ++c )
                    samples[ (size_t) r * definition.columns + c ] = (UInt16) ( c * 100 );
            Float32 height = 0.0f;
            ASSERT_TRUE( TVirtualTexture::SampleTerrainHeight( definition, samples, Ogre::Vector3::ZERO, 2.25f, 3.0f, height ) );
            ASSERT_TRUE( fabs( height - 2.25f ) < 1e-4f );
            ASSERT_FALSE( TVirtualTexture::SampleTerrainHeight( definition, samples, Ogre::Vector3::ZERO, -0.5f, 3.0f, height ) );
            volume.SetVolume( Ogre::Vector3( 0.0f, -1.0f, 0.0f ), Ogre::Quaternion::IDENTITY, Ogre::Vector3( 8.0f, 10.0f, 8.0f ) );
            UInt32 columns = 0, rows = 0;
            GUCEF::vector< UInt16 > texels;
            ASSERT_TRUE( volume.ComputeWorldHeight( definition, samples, Ogre::Vector3::ZERO, columns, rows, texels ) );
            ASSERT_TRUE( 9 == columns && 9 == rows );
            UInt32 wrong = 0;
            for ( UInt32 r=0; r<rows; ++r )
                for ( UInt32 c=0; c<columns; ++c )
                {
                    // the vertex of column c is c metres high: h = ( c + 1 ) / 10
                    const UInt32 reference = (UInt32) ( ( (Float32) c + 1.0f ) / 10.0f * 65535.0f + 0.5f );
                    const Int32 difference = (Int32) texels[ (size_t) r * columns + c ] - (Int32) reference;
                    if ( difference < -1 || difference > 1 )
                        ++wrong;
                }
            ASSERT_TRUE( 0 == wrong );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "RuntimeVirtualTexture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The channel (0 red, 1 green, 2 blue) with the largest value of the terrain at ( x, z ), -1 outside the picture */
Int32
DominantChannel( const CTerrainTestScene& test, Float32 x, Float32 z )
{GUCEF_TRACE;

    Int32 best = -1;
    Int32 value = -1;
    for ( UInt32 c=0; c<3; ++c )
    {
        const Int32 v = test.Channel( x, z, c );
        if ( v > value )
        {
            value = v;
            best = (Int32) c;
        }
    }
    return best;
}

/** The colour of an RGBA picture of 'width' x 'height' texels over the 8 m page at ( x, z ), bilinear between the texel centres; row 0 at z 0 */
void
SamplePage( const GUCEF::vector< UInt8 >& rgba, UInt32 width, UInt32 height, Float32 x, Float32 z, Float32 rgb[ 3 ] )
{GUCEF_TRACE;

    const Float32 cx = std::min( std::max( x / 8.0f * (Float32) width - 0.5f, 0.0f ), (Float32) ( width - 1 ) );
    const Float32 cz = std::min( std::max( z / 8.0f * (Float32) height - 0.5f, 0.0f ), (Float32) ( height - 1 ) );
    const UInt32 x0 = std::min( (UInt32) cx, width - 2 );
    const UInt32 z0 = std::min( (UInt32) cz, height - 2 );
    const Float32 tx = cx - (Float32) x0;
    const Float32 tz = cz - (Float32) z0;
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 c00 = rgba[ ( (size_t) z0 * width + x0 ) * 4 + c ];
        const Float32 c10 = rgba[ ( (size_t) z0 * width + x0 + 1 ) * 4 + c ];
        const Float32 c01 = rgba[ ( (size_t) ( z0 + 1 ) * width + x0 ) * 4 + c ];
        const Float32 c11 = rgba[ ( (size_t) ( z0 + 1 ) * width + x0 + 1 ) * 4 + c ];
        rgb[ c ] = ( c00 * ( 1.0f - tx ) + c10 * tx ) * ( 1.0f - tz ) + ( c01 * ( 1.0f - tx ) + c11 * tx ) * tz;
    }
}

void
TestVirtualTextureSurface( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture: a square with the sample state over a terrain of 3 colours shows the albedo of the terrain beneath it" )
        try
        {
            if ( !TVirtualTexture::IsClipmapSupported() )
            {
                GUCEF_TESTFW_SKIP( "the render system has fewer than 2 multiple render targets" );
            }
            else
            {
                CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_VirtualTexture", Ogre::Vector3( 4.0f, 6.0f, 4.0f ), SunDirection );
                // red, green in the columns x >= 4 of the blend picture, blue in its rows y >= 4 on top
                TDefinition definition = MakeFlatTerrain( 1 );
                definition.layers.push_back( MakeLayer( "ts_red.png", "ts_flat_full.png", 2.0f ) );
                definition.layers.push_back( MakeLayer( "ts_green.png", "ts_flat_full.png", 2.0f ) );
                definition.layers.push_back( MakeLayer( "ts_blue.png", "ts_flat_full.png", 2.0f ) );
                for ( UInt32 l=0; l<3; ++l )
                    definition.pages[ 0 ].GetLayers().push_back( l );
                definition.pages[ 0 ].GetBlend().push_back( "ts_split.png" );
                definition.pages[ 0 ].GetBlend().push_back( "ts_split_rows.png" );
                ASSERT_TRUE( test.Build( definition ) );

                // points in level 0 (4 m around the camera) and in level 1 (the volume), 1.5 m and more from the blend borders
                const Float32 points[ 8 ][ 2 ] = { { 2.5f, 2.5f }, { 5.5f, 2.5f }, { 2.5f, 5.5f }, { 5.5f, 5.5f },
                                                   { 1.0f, 1.0f }, { 7.0f, 1.0f }, { 1.0f, 7.0f }, { 7.0f, 7.0f } };
                Int32 terrainChannel[ 8 ];
                bool colours[ 3 ] = { false, false, false };
                for ( UInt32 p=0; p<8; ++p )
                {
                    terrainChannel[ p ] = DominantChannel( test, points[ p ][ 0 ], points[ p ][ 1 ] );
                    if ( terrainChannel[ p ] >= 0 )
                        colours[ terrainChannel[ p ] ] = true;
                }
                ASSERT_TRUE( colours[ 0 ] && colours[ 1 ] && colours[ 2 ] );

                TVirtualTexture volume( "rvt_surface_test" );
                volume.SetVolume( Ogre::Vector3( 0.0f, -1.0f, 0.0f ), Ogre::Quaternion::IDENTITY, Ogre::Vector3( 8.0f, 4.0f, 8.0f ) );
                CORE::CString problem;
                const bool made = volume.CreateClipmap( *test.scene.sceneManager, 2, 64, 0.0f, RenderTestGroup, problem );
                if ( !made )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RuntimeVirtualTexture tests: the clipmap cannot be made: " << problem );
                }
                ASSERT_TRUE( made );
                ASSERT_TRUE( fabs( volume.GetLevelSide( 0 ) - 4.0f ) < 1e-5f );
                const Ogre::Vector3 camera( 4.0f, 6.0f, 4.0f );
                ASSERT_TRUE( 2 == volume.Update( camera ) );
                ASSERT_TRUE( 0 == volume.Update( camera ) );
                // within an eighth of level 0 (0.5 m) nothing is drawn; 1 m moves level 0 only (level 1 is the volume)
                ASSERT_TRUE( 0 == volume.Update( camera + Ogre::Vector3( 0.2f, 0.0f, 0.0f ) ) );
                ASSERT_TRUE( 1 == volume.Update( camera + Ogre::Vector3( 1.0f, 0.0f, 0.0f ) ) );
                ASSERT_TRUE( 1 == volume.Update( camera ) );
                ASSERT_TRUE( 4 == volume.GetLevelDrawCount() );

                // the square 5 cm above the terrain, facing up, white and unlit, with the sample state
                const Ogre::String script = "material rvt_sample_square\n{\n technique\n {\n  pass\n  {\n   lighting off\n   cull_hardware none\n"
                                            "   rtshader_system\n   {\n    gucef_rvt_sample volume rvt_surface_test\n   }\n  }\n }\n}\n";
                Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
                Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, RenderTestGroup );
                const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
                test.scene.AddOrientedSquare( "rvt_sample_square", RenderTestGroup, 8.0f, Ogre::Vector3( 4.0f, 0.05f, 4.0f ),
                                              Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, white );
                // the square has no technique of the scheme: it draws nothing into the virtual texture
                volume.Invalidate();
                ASSERT_TRUE( 2 == volume.Update( camera ) );
                test.scene.Draw( GUCEF_NULL );
                test.scene.Draw( GUCEF_NULL );
                // the reference: the composite map of the page drawn again with the albedo (ambient white, no light), which
                // the test of 7 layers holds against the CPU blend of the blend maps; texel row 0 at z 0
                Ogre::TerrainGlobalOptions* options = Ogre::TerrainGlobalOptions::getSingletonPtr();
                Ogre::Terrain* page = test.group->getTerrain( 0, 0 );
                ASSERT_TRUE( GUCEF_NULL != options && GUCEF_NULL != page );
                GUCEF::vector< UInt8 > composite;
                UInt32 compositeSide = 0, compositeHeight = 0;
                if ( GUCEF_NULL != options && GUCEF_NULL != page )
                {
                    const Ogre::ColourValue ambient = options->getCompositeMapAmbient();
                    const Ogre::ColourValue diffuse = options->getCompositeMapDiffuse();
                    options->setCompositeMapAmbient( Ogre::ColourValue::White );
                    options->setCompositeMapDiffuse( Ogre::ColourValue::Black );
                    page->_dirtyCompositeMapRect( Ogre::Rect( 0, 0, page->getSize(), page->getSize() ) );
                    page->updateCompositeMap();
                    options->setCompositeMapAmbient( ambient );
                    options->setCompositeMapDiffuse( diffuse );
                    ASSERT_TRUE( ReadTexels( page->getCompositeMap(), composite, compositeSide, compositeHeight ) );
                }
                Float32 largestError = 0.0f;
                for ( UInt32 p=0; p<8 && compositeSide > 1 && compositeHeight > 0; ++p )
                {
                    const Int32 r = test.Channel( points[ p ][ 0 ], points[ p ][ 1 ], 0 );
                    const Int32 g = test.Channel( points[ p ][ 0 ], points[ p ][ 1 ], 1 );
                    const Int32 b = test.Channel( points[ p ][ 0 ], points[ p ][ 1 ], 2 );
                    // the point of the square that the pixel shows: its ray from the camera meets the plane y 0.05
                    UInt32 px = 0, py = 0;
                    ASSERT_TRUE( test.Pixel( points[ p ][ 0 ], points[ p ][ 1 ], px, py ) );
                    const Ogre::Vector3 ray = test.scene.PixelRay( px, py );
                    const Ogre::Real distance = ray.y < 0.0f ? ( 0.05f - camera.y ) / ray.y : 0.0f;
                    const Ogre::Vector3 seen = camera + ray * distance;
                    Float32 reference[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    SamplePage( composite, compositeSide, compositeHeight, (Float32) seen.x, (Float32) seen.z, reference );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RuntimeVirtualTexture: at " << points[ p ][ 0 ] << ", " << points[ p ][ 1 ] << " the terrain channel " <<
                               terrainChannel[ p ] << ", the square " << r << " " << g << " " << b << ", the albedo of the composite map " <<
                               reference[ 0 ] << " " << reference[ 1 ] << " " << reference[ 2 ] << " at the point the pixel shows " << seen.x << ", " << seen.z );
                    const Int32 values[ 3 ] = { r, g, b };
                    Int32 dominant = 0;
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        largestError = std::max( largestError, (Float32) fabs( (Float32) values[ c ] - reference[ c ] ) );
                        if ( reference[ c ] > reference[ dominant ] )
                            dominant = (Int32) c;
                    }
                    // the reference shows the layer the lit terrain shows there
                    ASSERT_TRUE( dominant == terrainChannel[ p ] );
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RuntimeVirtualTexture: the largest difference of the square to the albedo of the terrain beneath " << largestError << "/255" );
                ASSERT_TRUE( compositeSide > 0 && largestError <= 3.0f );

                // every texel of the levels against the composite map at its centre (bilinear): the blend borders included
                GUCEF::vector< UInt8 > atlas;
                UInt32 atlasWidth = 0, atlasHeight = 0;
                ASSERT_TRUE( ReadTexels( volume.GetAlbedoTexture(), atlas, atlasWidth, atlasHeight ) );
                Float32 largestTexelError = 0.0f;
                Float32 sumTexelError = 0.0f;
                UInt32 texelCount = 0;
                for ( UInt32 l=0; l<volume.GetLevelCount() && compositeSide > 1 && !atlas.empty(); ++l )
                {
                    const Ogre::Vector4& rectangle = volume.GetLevelRectangles()[ l ];
                    const Ogre::Vector4& place = volume.GetLevelAtlas()[ l ];
                    const UInt32 resolution = volume.GetResolution();
                    for ( UInt32 j=0; j<resolution; ++j )
                        for ( UInt32 i=0; i<resolution; ++i )
                        {
                            const Float32 x = ( (Float32) rectangle.x + ( (Float32) i + 0.5f ) / (Float32) resolution / (Float32) rectangle.z ) * 8.0f;
                            const Float32 z = ( (Float32) rectangle.y + ( (Float32) j + 0.5f ) / (Float32) resolution / (Float32) rectangle.w ) * 8.0f;
                            const size_t ax = (size_t) ( (Float32) place.x * (Float32) atlasWidth ) + i;
                            const size_t az = (size_t) ( (Float32) place.y * (Float32) atlasHeight ) + j;
                            Float32 reference[ 3 ] = { 0.0f, 0.0f, 0.0f };
                            SamplePage( composite, compositeSide, compositeHeight, x, z, reference );
                            for ( UInt32 c=0; c<3; ++c )
                            {
                                const Float32 error = (Float32) fabs( (Float32) atlas[ ( az * atlasWidth + ax ) * 4 + c ] - reference[ c ] );
                                largestTexelError = std::max( largestTexelError, error );
                                sumTexelError += error;
                                ++texelCount;
                            }
                        }
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RuntimeVirtualTexture: the level texels against the composite map: the largest difference " <<
                           largestTexelError << "/255, the mean " << ( texelCount > 0 ? sumTexelError / (Float32) texelCount : 0.0f ) << "/255 over " << texelCount << " values" );
                ASSERT_TRUE( 0 < texelCount && largestTexelError <= 2.0f );

                // the world height of the flat terrain: a texture of 9 x 9 texels
                ASSERT_TRUE( volume.BuildWorldHeight( definition, GUCEF::vector< UInt16 >( (size_t) definition.columns * definition.rows, 0 ),
                                                      Ogre::Vector3::ZERO, RenderTestGroup, problem ) );
                ASSERT_TRUE( volume.GetHeightTexture() && 9 == volume.GetHeightTexture()->getWidth() );

                // a lit square with Cook Torrance lighting, the normal, roughness and metallic of the volume and its height
                // texture: its programs are made and it shows the layer colour beneath it in the sun
                const Ogre::String litScript = "material rvt_sample_lit_square\n{\n technique\n {\n  pass\n  {\n   lighting on\n   cull_hardware none\n"
                                               "   ambient 0.2 0.2 0.2 1\n   diffuse 1 1 1 1\n   rtshader_system\n   {\n    lighting_stage metal_roughness\n"
                                               "    gucef_rvt_sample volume rvt_surface_test apply_normal true use_pbr true\n   }\n  }\n }\n}\n";
                Ogre::DataStreamPtr litStream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( litScript.c_str() ), litScript.size(), false, true ) );
                Ogre::ScriptCompilerManager::getSingleton().parseScript( litStream, RenderTestGroup );
                test.scene.AddOrientedSquare( "rvt_sample_lit_square", RenderTestGroup, 8.0f, Ogre::Vector3( 4.0f, 0.1f, 4.0f ),
                                              Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, white );
                test.scene.Draw( GUCEF_NULL );
                test.scene.Draw( GUCEF_NULL );
                for ( UInt32 p=4; p<8; ++p )
                {
                    const Int32 lit = DominantChannel( test, points[ p ][ 0 ], points[ p ][ 1 ] );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RuntimeVirtualTexture: lit square at " << points[ p ][ 0 ] << ", " << points[ p ][ 1 ] << ": " <<
                               test.Channel( points[ p ][ 0 ], points[ p ][ 1 ], 0 ) << " " << test.Channel( points[ p ][ 0 ], points[ p ][ 1 ], 1 ) << " " <<
                               test.Channel( points[ p ][ 0 ], points[ p ][ 1 ], 2 ) );
                    ASSERT_TRUE( lit == terrainChannel[ p ] && 30 < test.Channel( points[ p ][ 0 ], points[ p ][ 1 ], (UInt32) lit ) );
                }
                volume.DestroyClipmap();
                ASSERT_FALSE( volume.HasClipmap() );
                // the materials sample this volume only
                const char* const squares[ 2 ] = { "rvt_sample_square", "rvt_sample_lit_square" };
                for ( UInt32 m=0; m<2; ++m )
                {
                    Ogre::MaterialPtr square = Ogre::MaterialManager::getSingleton().getByName( squares[ m ], RenderTestGroup );
                    if ( square )
                    {
                        Ogre::RTShader::ShaderGenerator::getSingleton().removeAllShaderBasedTechniques( *square );
                        Ogre::MaterialManager::getSingleton().remove( square );
                    }
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "RuntimeVirtualTexture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  A clipmap of two levels whose first has stripes of one texel and whose second is blue, seen from above: the stripes have their mean
 *  where a pixel is wider than they are, nothing of the second level is in it, and the second level is there from still further away
 */
void
TestVirtualTextureMipmaps( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture: from far away a level that is finer than the pixels has its mean with mipmaps and flickers without them, and the levels do not mix" )
        try
        {
            if ( !TVirtualTexture::IsClipmapSupported() )
            {
                GUCEF_TESTFW_SKIP( "the render system has fewer than 2 multiple render targets" );
            }
            else
            {
                const UInt32 resolution = 64;
                for ( UInt32 way=0; way<2; ++way )
                {
                    const UInt32 wanted = 0 == way ? 1 : TVirtualTexture::DefaultMipCount;
                    CTerrainTestScene test( 0 == way ? "pluginglueOGRE_TestApp_RvtPlain" : "pluginglueOGRE_TestApp_RvtMipmaps", Ogre::Vector3( 4.0f, 1.0f, 4.0f ), SunDirection );
                    const CORE::CString name = "rvt_mipmap_test" + CORE::UInt32ToString( way );
                    TVirtualTexture volume( name );
                    volume.SetVolume( Ogre::Vector3( 0.0f, -1.0f, 0.0f ), Ogre::Quaternion::IDENTITY, Ogre::Vector3( 8.0f, 4.0f, 8.0f ) );
                    ASSERT_TRUE( (UInt32) TVirtualTexture::DefaultMipCount == volume.GetMipCount() );
                    volume.SetMipCount( wanted );
                    CORE::CString problem;
                    ASSERT_TRUE( volume.CreateClipmap( *test.scene.sceneManager, 2, resolution, 0.0f, RenderTestGroup, problem ) );
                    const bool hasMipmaps = volume.GetMipCount() > 1;
                    ASSERT_TRUE( hasMipmaps == ( way > 0 && TVirtualTexture::AreMipmapsSupported() ) && ( !hasMipmaps || wanted == volume.GetMipCount() ) );
                    // only the finest level may be drawn, so no place is in the other one until the next update
                    const Ogre::Vector3 camera( 4.0f, 1.0f, 4.0f );
                    ASSERT_TRUE( 1 == volume.Update( camera, 1 ) );
                    ASSERT_TRUE( volume.GetLevelRectangles()[ 1 ].x < -1.0f );
                    ASSERT_TRUE( 1 == volume.Update( camera ) && 0 == volume.Update( camera ) );

                    const UInt32 width = volume.GetAlbedoTexture()->getWidth(), height = volume.GetAlbedoTexture()->getHeight();
                    const UInt32 second = (UInt32) ( volume.GetLevelAtlas()[ 1 ].x * width + 0.5f );
                    ASSERT_TRUE( 2 * resolution == width && resolution == height && resolution == second );
                    GUCEF::vector< UInt8 > albedo( (size_t) width * height * 4, 255 ), normal( (size_t) width * height * 4, 128 );
                    for ( UInt32 t=0; t<width*height; ++t )
                    {
                        const UInt32 x = t % width;
                        for ( UInt32 c=0; c<3; ++c )
                            albedo[ t*4 + c ] = x < second ? ( 0 == ( x & 1 ) ? 255 : 0 ) : ( 2 == c ? 255 : 0 );
                    }
                    volume.GetAlbedoTexture()->getBuffer()->blitFromMemory( Ogre::PixelBox( width, height, 1, Ogre::PF_BYTE_RGBA, &albedo[ 0 ] ) );
                    volume.GetNormalTexture()->getBuffer()->blitFromMemory( Ogre::PixelBox( width, height, 1, Ogre::PF_BYTE_RGBA, &normal[ 0 ] ) );
                    if ( hasMipmaps )
                    {
                        // the smallest mipmap has the mean of the stripes up to the border between the levels
                        const UInt32 last = wanted - 1, side = resolution >> last;
                        GUCEF::vector< UInt8 > smallest( (size_t) side * 2 * side * 4, 0 );
                        volume.GetAlbedoTexture()->getBuffer( 0, last )->blitToMemory( Ogre::PixelBox( side * 2, side, 1, Ogre::PF_BYTE_RGBA, &smallest[ 0 ] ) );
                        for ( UInt32 t=0; t<side*2*side; ++t )
                        {
                            const Int32 red = smallest[ t*4 ], blue = smallest[ t*4 + 2 ];
                            ASSERT_TRUE( t % ( side * 2 ) < side ? red >= 126 && red <= 129 && blue == red : 0 == red && 255 == blue );
                        }
                    }

                    const CORE::CString material = "rvt_mipmap_square" + CORE::UInt32ToString( way );
                    const Ogre::String script = Ogre::String( "material " ) + material.C_String() + "\n{\n technique\n {\n  pass\n  {\n   lighting off\n   cull_hardware none\n   rtshader_system\n   {\n    gucef_rvt_sample volume " + name.C_String() + "\n   }\n  }\n }\n}\n";
                    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
                    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, RenderTestGroup );
                    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
                    test.scene.AddOrientedSquare( material, RenderTestGroup, 8.0f, Ogre::Vector3( 4.0f, 0.0f, 4.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, white );

                    // heights from which a pixel in the middle is 3 texels and 11 texels of the first level wide
                    UInt32 px = 0, py = 0;
                    ASSERT_TRUE( test.Pixel( 4.0f, 4.0f, px, py ) );
                    const Ogre::Vector3 ray = test.scene.PixelRay( px, py ), beside = test.scene.PixelRay( px + 1, py );
                    const Ogre::Real pixelAtOneMetre = Ogre::Math::Abs( beside.x / beside.y - ray.x / ray.y );
                    const Ogre::Real texel = volume.GetLevelSide( 0 ) / resolution;
                    for ( UInt32 place=0; place<2; ++place )
                    {
                        test.scene.cameraNode->setPosition( 4.0f, ( 0 == place ? 3.1f : 11.0f ) * texel / pixelAtOneMetre, 4.0f );
                        test.scene.camera->setFarClipDistance( test.scene.cameraNode->getPosition().y * 2.0f );
                        test.scene.Draw( GUCEF_NULL );
                        test.scene.Draw( GUCEF_NULL );
                        Int32 lowest = 255, highest = 0, blueOnly = 0, count = 0;
                        for ( Int32 z=-2; z<=2; ++z )
                            for ( Int32 x=-8; x<=8; ++x )
                            {
                                const Int32 red = test.Channel( 4.0f + 0.1f * x, 4.0f + 0.2f * z, 0 ), blue = test.Channel( 4.0f + 0.1f * x, 4.0f + 0.2f * z, 2 );
                                lowest = std::min( lowest, red );
                                highest = std::max( highest, red );
                                blueOnly += 0 == red && 255 == blue ? 1 : 0;
                                ++count;
                            }
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RuntimeVirtualTexture: mipmaps " << volume.GetMipCount() << ", from " << test.scene.cameraNode->getPosition().y << " m: red from " << lowest << " to " << highest <<
                                   ", " << blueOnly << " of " << count << " places show the second level" );
                        ASSERT_TRUE( hasMipmaps || 1 == place || highest - lowest > 60 );
                        ASSERT_TRUE( !hasMipmaps || ( 0 == place ? lowest >= 124 && highest <= 131 && 0 == blueOnly : count == blueOnly ) );
                    }
                    volume.DestroyClipmap();
                    Ogre::MaterialPtr square = Ogre::MaterialManager::getSingleton().getByName( material, RenderTestGroup );
                    if ( square )
                    {
                        Ogre::RTShader::ShaderGenerator::getSingleton().removeAllShaderBasedTechniques( *square );
                        Ogre::MaterialManager::getSingleton().remove( square );
                    }
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "RuntimeVirtualTexture tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

typedef MATERIAL::CMaterialGraph TGraph;
typedef PLUGINGLUE::OGRE::CMaterialGraphCompiler TCompiler;

/** A node of 'op' on the nodes 'a' (and 'b'), its width by the rules of the graph; 'attribute' = 'value' when given */
Int32
GraphOp( TGraph& graph, const char* op, Int32 a, Int32 b = -1, const char* attribute = GUCEF_NULL, const CORE::CVariant& value = CORE::CVariant() )
{GUCEF_TRACE;

    GUCEF::vector< Int32 > in;
    GUCEF::vector< UInt32 > widths;
    if ( a >= 0 ) { in.push_back( a ); widths.push_back( graph.nodes[ a ].width ); }
    if ( b >= 0 ) { in.push_back( b ); widths.push_back( graph.nodes[ b ].width ); }
    CORE::CDataNode attributes;
    if ( GUCEF_NULL != attribute )
        attributes.SetAttribute( attribute, value );
    const UInt32 width = TGraph::WidthOf( op, widths, attributes );
    return 0 == width ? -1 : graph.AddNode( op, in, width, &attributes );
}

/**
 *  The graph of the layer of the test: baseColor = ( world x / 8, local z / 8 x green of the texture "Detail" at texCoord 0,
 *  frac( texCoord 0 x ) ), metallic = the parameter "Metal" (0.75), roughness = 0.125, layerHeight = local z / 8
 */
TGraph
MakeLayerGraph( void )
{GUCEF_TRACE;

    TGraph graph;
    graph.name = "ts_layer_graph";
    graph.shadingModel = "defaultLit";
    const Float32 metal = 0.75f;
    graph.AddParameter( "Metal", "float", &metal, 1 );
    graph.AddTexture( "Detail", "2d", false );
    CORE::CDataNode* texture = graph.textures.GetLastChild();
    if ( GUCEF_NULL != texture )
        texture->SetAttribute( "default", "ts_green.png" );
    const Float32 eighth = 0.125f;
    const Int32 scale = graph.AddConstant( &eighth, 1 );
    const Int32 x = GraphOp( graph, "mul", GraphOp( graph, "swizzle", GraphOp( graph, "worldPosition", -1 ), -1, "mask", "x" ), scale );
    const Int32 local = GraphOp( graph, "texCoord", -1, -1, "set", 1 );
    const Int32 z = GraphOp( graph, "mul", GraphOp( graph, "swizzle", local, -1, "mask", "y" ), scale );
    const Int32 uv = GraphOp( graph, "texCoord", -1, -1, "set", 0 );
    const Int32 detail = GraphOp( graph, "swizzle", GraphOp( graph, "sample2d", graph.AddTextureNode( "Detail" ), uv ), -1, "mask", "y" );
    const Int32 u = GraphOp( graph, "frac", GraphOp( graph, "swizzle", uv, -1, "mask", "x" ) );
    GUCEF::vector< Int32 > parts;
    parts.push_back( x );
    parts.push_back( GraphOp( graph, "mul", z, detail ) );
    parts.push_back( u );
    graph.outputs[ "baseColor" ] = graph.AddNode( "append", parts, 3 );
    graph.outputs[ "metallic" ] = graph.AddParameterNode( "Metal" );
    graph.outputs[ "roughness" ] = scale;
    graph.outputs[ "layerHeight" ] = z;
    return graph;
}

/** The texels of the synthetic textures of the layer graph: "Detail" is ts_green.png */
class CLayerGraphSampler : public MATERIAL::CMaterialGraphEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString& texture, const Float32* /*uvw*/, UInt32 /*dims*/, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( "Detail" != texture )
            return false;
        rgba[ 0 ] = 0.0f; rgba[ 1 ] = 1.0f; rgba[ 2 ] = 0.0f; rgba[ 3 ] = 128.0f / 255.0f;
        return true;
    }
};

void
TestLayerGraph( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: a layer with a material graph: the refusals by name and the definition member" )
        try
        {
            CORE::CString::StringSet textures;
            UInt32 needs = 0;
            CORE::CString problem;
            const TGraph graph = MakeLayerGraph();
            ASSERT_TRUE( graph.Validate( problem ) );
            ASSERT_TRUE( TCompiler::GetTerrainLayerNeeds( graph, needs, textures, problem ) );
            ASSERT_TRUE( 1 == textures.size() && 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_WORLD_POSITION ) ) );
            // the outputs and inputs a terrain does not have are refused by name
            const char* const refusedOutputs[ 3 ] = { "specular", "emissive", "opacityMask" };
            for ( UInt32 r=0; r<3; ++r )
            {
                TGraph refused = MakeLayerGraph();
                const Float32 half[ 3 ] = { 0.5f, 0.5f, 0.5f };
                refused.outputs[ refusedOutputs[ r ] ] = refused.AddConstant( half, "emissive" == CORE::CString( refusedOutputs[ r ] ) ? 3 : 1 );
                problem.Clear();
                ASSERT_FALSE( TCompiler::GetTerrainLayerNeeds( refused, needs, textures, problem ) );
                ASSERT_TRUE( 0 <= problem.HasSubstr( refusedOutputs[ r ], true ) );
            }
            TGraph coloured = MakeLayerGraph();
            coloured.outputs[ "baseColor" ] = GraphOp( coloured, "swizzle", GraphOp( coloured, "vertexColor", -1 ), -1, "mask", "xyz" );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetTerrainLayerNeeds( coloured, needs, textures, problem ) );
            ASSERT_TRUE( 0 <= problem.HasSubstr( "vertexColor", true ) );
            TGraph farSet = MakeLayerGraph();
            const Int32 set5 = GraphOp( farSet, "texCoord", -1, -1, "set", 5 );
            farSet.outputs[ "roughness" ] = GraphOp( farSet, "swizzle", set5, -1, "mask", "x" );
            problem.Clear();
            ASSERT_FALSE( TCompiler::GetTerrainLayerNeeds( farSet, needs, textures, problem ) );
            ASSERT_TRUE( 0 <= problem.HasSubstr( "texCoord 5", true ) );
            TGraph cloth = MakeLayerGraph();
            cloth.shadingModel = "cloth";
            ASSERT_FALSE( TCompiler::GetTerrainLayerNeeds( cloth, needs, textures, problem ) );

            // the definition keeps the graph of a layer
            TDefinition definition = MakeFlatTerrain( 1 );
            definition.layers.push_back( MakeLayer( "ts_red.png", "ts_flat_full.png", 2.0f ) );
            definition.layers[ 0 ].SetMaterialGraph( "ts_layer.gupmatgraph.json" );
            definition.pages[ 0 ].GetLayers().push_back( 0 );
            CORE::CDataNode document;
            ASSERT_TRUE( definition.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
            TDefinition read;
            ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 1 == read.layers.size() && "ts_layer.gupmatgraph.json" == read.layers[ 0 ].GetMaterialGraph() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: a layer with a material graph of world position, local position, texture, parameter and layer height: the virtual texture texels equal the CPU evaluator blended by the CPU weights" )
        try
        {
            if ( !TVirtualTexture::IsClipmapSupported() )
            {
                GUCEF_TESTFW_SKIP( "the render system has fewer than 2 multiple render targets" );
            }
            else
            {
                CORE::CString problem;
                const TGraph graph = MakeLayerGraph();
                const bool added = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary().Add( "ts_layer.gupmatgraph.json", graph, problem );
                ASSERT_TRUE( added );

                CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_LayerGraph", Ogre::Vector3( 4.0f, 6.0f, 4.0f ), SunDirection );
                // the red base; the graph layer over it at a blend of 128/255 by the height rule of Unreal with the height of the graph
                TDefinition definition = MakeFlatTerrain( 1 );
                definition.layers.push_back( MakeLayer( "ts_red.png", "ts_flat_full.png", 2.0f ) );
                definition.layers.push_back( MakeLayer( "ts_white.png", "ts_flat_full.png", 2.0f ) );
                definition.layers[ 1 ].SetMaterialGraph( "ts_layer.gupmatgraph.json" );
                definition.layers[ 1 ].SetBlend( TDefinition::BlendHeight );
                definition.pages[ 0 ].GetLayers().push_back( 0 );
                definition.pages[ 0 ].GetLayers().push_back( 1 );
                definition.pages[ 0 ].GetBlend().push_back( "ts_half.png" );
                if ( !test.Build( definition ) )
                    throw std::runtime_error( "the terrain cannot be built" );
                test.scene.Draw( GUCEF_NULL );
                Ogre::Terrain* page = test.group->getTerrain( 0, 0 );
                ASSERT_TRUE( GUCEF_NULL != page );
                const TSurface* state = GUCEF_NULL != page ? FindSurfaceState( page ) : GUCEF_NULL;
                ASSERT_TRUE( GUCEF_NULL != state && 1 == state->GetGraphLayerCount() );

                TVirtualTexture volume( "rvt_layer_graph_test" );
                volume.SetVolume( Ogre::Vector3( 0.0f, -1.0f, 0.0f ), Ogre::Quaternion::IDENTITY, Ogre::Vector3( 8.0f, 4.0f, 8.0f ) );
                ASSERT_TRUE( volume.CreateClipmap( *test.scene.sceneManager, 2, 64, 0.0f, RenderTestGroup, problem ) );
                ASSERT_TRUE( 2 == volume.Update( Ogre::Vector3( 4.0f, 6.0f, 4.0f ) ) );
                test.scene.Draw( GUCEF_NULL );
                GUCEF::vector< UInt8 > albedo, surface;
                UInt32 width = 0, height = 0, normalWidth = 0, normalHeight = 0;
                ASSERT_TRUE( ReadTexels( volume.GetAlbedoTexture(), albedo, width, height ) );
                ASSERT_TRUE( ReadTexels( volume.GetNormalTexture(), surface, normalWidth, normalHeight ) );
                ASSERT_TRUE( width == normalWidth && height == normalHeight );

                CLayerGraphSampler sampler;
                MATERIAL::CMaterialGraphEvaluator evaluator( graph, sampler );
                const UInt32 modes[ 2 ] = { 0, 1 };
                const Float32 transitions[ 2 ] = { 0.1f, 0.1f };
                Float32 largestColour = 0.0f, largestSurface = 0.0f, largestLayerShare = 0.0f;
                UInt32 count = 0;
                for ( UInt32 l=0; l<volume.GetLevelCount() && !albedo.empty() && !surface.empty(); ++l )
                {
                    const Ogre::Vector4& rectangle = volume.GetLevelRectangles()[ l ];
                    const Ogre::Vector4& place = volume.GetLevelAtlas()[ l ];
                    const UInt32 resolution = volume.GetResolution();
                    for ( UInt32 j=0; j<resolution; ++j )
                        for ( UInt32 i=0; i<resolution; ++i )
                        {
                            const Float32 x = ( (Float32) rectangle.x + ( (Float32) i + 0.5f ) / (Float32) resolution / (Float32) rectangle.z ) * 8.0f;
                            const Float32 z = ( (Float32) rectangle.y + ( (Float32) j + 0.5f ) / (Float32) resolution / (Float32) rectangle.w ) * 8.0f;
                            MATERIAL::CMaterialGraphEvaluator::SContext context;
                            context.worldPosition[ 0 ] = x; context.worldPosition[ 1 ] = 0.0f; context.worldPosition[ 2 ] = z;
                            context.uv[ 0 ][ 0 ] = x / 2.0f; context.uv[ 0 ][ 1 ] = z / 2.0f;
                            context.uv[ 1 ][ 0 ] = x; context.uv[ 1 ][ 1 ] = z;
                            Float32 colour[ 4 ], metallic[ 4 ], roughness[ 4 ], layerHeight[ 4 ];
                            UInt32 w = 0;
                            ASSERT_TRUE( evaluator.Evaluate( "baseColor", context, colour, w ) && 3 == w );
                            ASSERT_TRUE( evaluator.Evaluate( "metallic", context, metallic, w ) );
                            ASSERT_TRUE( evaluator.Evaluate( "roughness", context, roughness, w ) );
                            ASSERT_TRUE( evaluator.Evaluate( "layerHeight", context, layerHeight, w ) );
                            const Float32 blend[ 2 ] = { 0.0f, 128.0f / 255.0f };
                            const Float32 heights[ 2 ] = { 1.0f, layerHeight[ 0 ] };
                            Float32 weights[ 2 ] = { 0.0f, 0.0f };
                            TSurface::GetLayerWeights( 2, blend, modes, heights, transitions, weights );
                            // the program has no linear colours: the graph colour goes to gamma space as the pictures are
                            const Float32 red[ 3 ] = { 1.0f, 0.0f, 0.0f };
                            const size_t ax = (size_t) ( (Float32) place.x * (Float32) width ) + i;
                            const size_t az = (size_t) ( (Float32) place.y * (Float32) height ) + j;
                            const size_t texel = ( az * width + ax ) * 4;
                            for ( UInt32 c=0; c<3; ++c )
                            {
                                const Float32 expected = 255.0f * ( weights[ 0 ] * red[ c ] + weights[ 1 ] * (Float32) pow( (Float64) std::max( colour[ c ], 0.0f ), 1.0 / 2.2 ) );
                                largestColour = std::max( largestColour, (Float32) fabs( (Float32) albedo[ texel + c ] - expected ) );
                            }
                            // the roughness and the metallic: the red picture has roughness 1 - its alpha 128/255, metallic 0
                            const Float32 expectedRoughness = 255.0f * ( weights[ 0 ] * ( 1.0f - 128.0f / 255.0f ) + weights[ 1 ] * roughness[ 0 ] );
                            const Float32 expectedMetallic = 255.0f * weights[ 1 ] * metallic[ 0 ];
                            const Float32 surfaceError = std::max( (Float32) fabs( (Float32) surface[ texel + 2 ] - expectedRoughness ),
                                                                   (Float32) fabs( (Float32) surface[ texel + 3 ] - expectedMetallic ) );
                            if ( surfaceError > largestSurface )
                            {
                                largestSurface = surfaceError;
                                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface layer graph: at " << x << ", " << z << " roughness, metallic " << (UInt32) surface[ texel + 2 ] <<
                                           " " << (UInt32) surface[ texel + 3 ] << " expected " << expectedRoughness << " " << expectedMetallic );
                            }
                            // the picture height (1) would give the graph layer the share 1 / ( 1 + w0 ) everywhere
                            largestLayerShare = std::max( largestLayerShare, (Float32) fabs( weights[ 1 ] - 1.0f / ( 1.0f + weights[ 0 ] ) ) );
                            ++count;
                        }
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface layer graph: over " << count << " texels the largest difference of the albedo to the CPU evaluator " <<
                           largestColour << "/255, of the roughness and metallic " << largestSurface << "/255; the layer share differs from that of the picture height by up to " << largestLayerShare );
                ASSERT_TRUE( count > 0 && largestColour <= 1.0f && largestSurface <= 1.0f );
                ASSERT_TRUE( largestLayerShare > 0.1f );
                volume.DestroyClipmap();
                PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary().Remove( "ts_layer.gupmatgraph.json" );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface layer graph tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

/*-------------------------------------------------------------------------*/

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
namespace {

/** The picture that the terrain of the other line is compared with */
void
TestReferencePicture( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the terrain that both Ogre lines draw has the picture that the tests of both compare with" )
        try
        {
            typedef OgreLineTest::CTerrainReference TReference;
            CTerrainTestScene test( "pluginglueOGRE_TestApp_TerrainSurface_Reference", Ogre::Vector3( TReference::Eye[ 0 ], TReference::Eye[ 1 ], TReference::Eye[ 2 ] ), SunDirection );
            test.scene.camera->setFOVy( Ogre::Degree( 45.0f ) );
            test.scene.cameraNode->lookAt( Ogre::Vector3( TReference::Target[ 0 ], TReference::Target[ 1 ], TReference::Target[ 2 ] ), Ogre::Node::TS_WORLD );
            test.scene.sceneManager->getLight( "terrainSun" )->setVisible( false );
            test.scene.sceneManager->setAmbientLight( Ogre::ColourValue::White );
            TDefinition definition;
            TReference::GetDefinition( definition );
            GUCEF::vector< UInt16 > samples;
            CORE::CString problem;
            const bool isBuilt = TBuilder::ReadHeights( definition, RenderTestGroup, samples, problem ) && test.Build( definition, samples );
            ASSERT_TRUE( isBuilt );
            if ( isBuilt )
            {
                CORE::CString kinds;
                for ( UInt32 y=0; y<TReference::PictureSize; ++y )
                    for ( UInt32 x=0; x<TReference::PictureSize; ++x )
                    {
                        const Int32 colour[ 3 ] = { test.scene.Byte( x, y, 0 ), test.scene.Byte( x, y, 1 ), test.scene.Byte( x, y, 2 ) };
                        kinds += TReference::GetKind( colour );
                    }
                Float32 mixed = 0.0f;
                const Float32 different = TReference::Compare( kinds, mixed );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface tests: the share " << different << " of the reference picture is different, " << mixed << " is mixed:" << TReference::GetRows( kinds ) );
                ASSERT_TRUE( TReference::PictureSize == RenderTargetSize && different < 0.01f && mixed < 0.35f );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTerrainSurfaceRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.TerrainSurfaceRender" );

    #ifdef OGRE_BUILD_COMPONENT_TERRAIN

    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the pictures of the layers in a resource location" )
        try
        {
            g_pictureDir = MakeCleanTestDir( "terrain_surface" );
            ready = WriteTextures() && OgreLineTest::CTerrainReference::WriteFiles( g_pictureDir ) && WriteSlice( "slice_red.dds", 16, 0xF800 ) && WriteSlice( "slice_blue.dds", 16, 0x001F ) && WriteSlice( "slice_small.dds", 8, 0x001F );
            ASSERT_TRUE( ready );
            // the files reach Ogre through the VFS
            ready = ready && VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( g_pictureDir, PictureArchive, false, false, PictureMount );
            ASSERT_TRUE( ready );
            if ( ready )
                Ogre::ResourceGroupManager::getSingleton().addResourceLocation( PictureMount, "GucefVFS", RenderTestGroup );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "TerrainSurface tests: " << e.getFullDescription() );
            ready = false;
            ERRORHERE;
        }
        catch ( ... )
        {
            ready = false;
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !ready )
        return;

    TestGeneratorAndDeclaration();
    TestHoles();
    TestHeightTransition();
    TestOffsetAndRotation();
    TestPageSeam();
    TestMetallicSurface();
    TestShadowHoles();
    TestTerrainLook();
    TestLayerWeights();
    TestSevenLayers();
    TestCompressedSlices();
    TestVirtualTextureVolume();
    TestVirtualTextureSurface();
    TestVirtualTextureMipmaps();
    TestLayerGraph();
    TestReferencePicture();

    try
    {
        Ogre::ResourceGroupManager::getSingleton().removeResourceLocation( PictureMount, RenderTestGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TerrainSurface tests: " << e.getFullDescription() );
    }
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( PictureArchive );

    #else

    GUCEF_TESTFW_TESTCASE( "TerrainSurface: the Ogre terrain component" )
        GUCEF_TESTFW_SKIP( "this platform has no Ogre terrain" );
    GUCEF_TESTFW_TESTCASE_END

    #endif
}

/*-------------------------------------------------------------------------*/
