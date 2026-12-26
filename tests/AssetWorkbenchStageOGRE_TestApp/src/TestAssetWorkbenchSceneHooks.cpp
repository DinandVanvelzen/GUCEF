/*
 *  AssetWorkbenchStageOGRE_TestApp: The hooks that run when the scene view loads a cooked scene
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

#include <math.h>

#include <Ogre.h>

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#include "pluginglueOGRE_CSceneLoaderHooks.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#include "pluginglueOGRE_CTerrainBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#include "pluginglueOGRE_CLightProfileBinder.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_SFX_CFOLIAGEDEFINITION_H
#include "gucefSFX_CFoliageDefinition.h"
#define GUCEF_SFX_CFOLIAGEDEFINITION_H
#endif /* GUCEF_SFX_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRE_CRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H ? */

#include "AssetWorkbenchLib.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchSceneHooks.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CSceneLoaderHooks     THooks;
typedef PLUGINGLUE::OGRE::CTerrainDefinition    TTerrain;
typedef SFX::CLevelSequenceDefinition TSequence;
typedef SFX::CFoliageDefinition    TFoliage;

const UInt32 TileSize = 128;
const char* const BladeMesh = "TestBlade.mesh";
const char* const BladeMaterial = "TestBlade/Material";

bool
HaveWindow( void )
{
    return !GetMainTestWindow().IsNULL();
}

bool
Near( Float32 a, Float32 b, Float32 tolerance )
{
    return a - b <= tolerance && b - a <= tolerance;
}

bool
HasProblem( const THooks& hooks, const char* text )
{
    for ( size_t i=0; i<hooks.GetProblems().size(); ++i )
        if ( hooks.GetProblems()[ i ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/** A value of the registry; false when it has none */
bool
GetRegistryValue( const CORE::CString& collection, const CORE::CString& parameter, Float32 value[ 4 ] )
{
    return PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry().GetValue( collection, parameter, value );
}

/** A definition in the data store codec of 'codecFileName', written to 'path' */
bool
WriteDefinition( const CORE::CIDataNodeSerializable& definition, const char* rootName, const CORE::CString& codecFileName, const CORE::CString& path )
{
    CORE::CDataNode tree( rootName, GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNodeSerializableSettings settings;
    CORE::CDynamicBuffer bytes( 4096, true );
    if ( !definition.Serialize( tree, settings ) || !ASSETCONVERTER::CDataFileCodec::ToBuffer( tree, codecFileName, bytes ) )
        return false;
    CORE::CreatePathDirectories( path.SubstrToChar( '/', false ) );
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && 1 == file.Write( bytes.GetConstBufferPtr(), bytes.GetDataSize(), 1 );
}

/** The heights of the test terrain: 9 x 9 samples, row 0 first, little endian; 'slope' 500 * column + 100 * row, else 1000 everywhere */
bool
WriteHeights( const CORE::CString& path, bool slope )
{
    CORE::CreatePathDirectories( path.SubstrToChar( '/', false ) );
    UInt8 bytes[ 9 * 9 * 2 ];
    for ( UInt32 r=0; r<9; ++r )
        for ( UInt32 c=0; c<9; ++c )
        {
            const UInt16 value = slope ? (UInt16) ( 500 * c + 100 * r ) : (UInt16) 1000;
            bytes[ ( r * 9 + c ) * 2 ] = (UInt8) ( value & 0xFF );
            bytes[ ( r * 9 + c ) * 2 + 1 ] = (UInt8) ( value >> 8 );
        }
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && 1 == file.Write( bytes, sizeof( bytes ), 1 );
}

/** One page of 8 quads of 2 metres, two layers, the second one blended in by a 9 x 9 image; heights scale 0.01; 'extra' is added to the first layer and to the page */
CORE::CString
BuildTerrainDefinition( const CORE::CString& layerExtra, const CORE::CString& pageExtra, const CORE::CString& topExtra )
{
    return "{ \"format\": \"gupterrain\", \"version\": 2, \"name\": \"HooksHill\", \"spacing\": 2.0, \"pageQuads\": 8, \"pagesX\": 1, \"pagesZ\": 1,\n" + topExtra +
           "  \"heights\": { \"file\": \"level/hill.r16\", \"columns\": 9, \"rows\": 9, \"scale\": 0.01, \"bias\": 0.0 },\n"
           "  \"layers\": [ { \"name\": \"Grass\", \"albedoSpecular\": \"level/grass_as.png\", \"normalHeight\": \"level/grass_nh.png\", \"repeat\": 8.0" + layerExtra + " },\n"
           "                { \"name\": \"Rock\", \"albedoSpecular\": \"level/rock_as.png\", \"normalHeight\": \"level/rock_nh.png\", \"repeat\": 4.0 } ],\n"
           "  \"pages\": [ { \"x\": 0, \"z\": 0, \"layers\": [ 0, 1 ], \"blend\": [ \"level/blend.png\" ]" + pageExtra + " } ] }\n";
}

/** A picture of 8 x 8 pixels of one colour */
bool
WriteFlatPng( const CORE::CString& path, UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha )
{
    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 8, 8, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( UInt32 i=0; i<64; ++i, data += 4 )
    {
        data[ 0 ] = red;
        data[ 1 ] = green;
        data[ 2 ] = blue;
        data[ 3 ] = alpha;
    }
    CORE::CreatePathDirectories( path.SubstrToChar( '/', false ) );
    CORE::CString problem;
    return IMAGE::CPngImageCodec::WritePixelMapToFile( *pixels, path, problem );
}

/** The share in percent of the middle half of a picture that is brighter than 'threshold' of 255 */
UInt32
PercentBrighterThan( const IMAGE::TPixelMapPtr& picture, UInt32 threshold )
{
    const UInt32 width = picture->GetWidthInPixels(), height = picture->GetHeightInPixels();
    const UInt32 size = picture->GetNumberOfChannelsPerPixel();     // 8 bits per channel
    const UInt8* data = static_cast< const UInt8* >( picture->GetDataPtr() );
    UInt32 bright = 0, all = 0;
    for ( UInt32 y=height/4; y<height*3/4; ++y )
    {
        for ( UInt32 x=width/4; x<width*3/4; ++x, ++all )
        {
            const UInt8* pixel = data + ( (size_t) y * width + x ) * size;
            if ( ( (UInt32) pixel[ 0 ] + pixel[ 1 ] + pixel[ 2 ] ) / 3 > threshold )
                ++bright;
        }
    }
    return all > 0 ? bright * 100 / all : 0;
}

bool
WriteTerrainPictures( const CORE::CString& dir )
{
    return WriteFlatPng( dir + "/level/grass_as.png", 170, 190, 160, 40 )    &&
           WriteFlatPng( dir + "/level/grass_nh.png", 128, 128, 255, 128 )   &&
           WriteFlatPng( dir + "/level/rock_as.png", 180, 170, 160, 40 )     &&
           WriteFlatPng( dir + "/level/rock_nh.png", 128, 128, 255, 128 )    &&
           WriteTestPng( dir + "/level/blend.png", 9, 9 )      &&
           WriteTestPng( dir + "/level/holes.png", 8, 8 );
}

/** A scene with a terrain node at (10, 5, 20) and 'extraNodes' */
CORE::CString
BuildTerrainScene( const CORE::CString& definition, const CORE::CString& extraNodes )
{
    return "<scene formatVersion=\"1.1\">\n"
           "    <nodes>\n"
           "        <node name=\"Ground\">\n"
           "            <position x=\"10\" y=\"5\" z=\"20\" />\n"
           "            <userData><property type=\"str\" name=\"terrain\" data=\"" + definition + "\" /></userData>\n"
           "        </node>\n" + extraNodes +
           "    </nodes>\n"
           "</scene>\n";
}

CORE::CString
Property( const char* name, const CORE::CString& value )
{
    return CORE::CString( "<property type=\"str\" name=\"" ) + name + "\" data=\"" + value + "\" />";
}

/** The parameter collections, wind sources and lights with profiles of the scene of the first hook test */
bool
WriteDataFolder( const CORE::CString& dir )
{
    const char* const cone = "{\"format\":\"gupies\",\"version\":1,\"name\":\"cone\",\"source\":\"ies\",\"maxCandela\":1000,\"lumens\":0,\"multiplier\":1,"
                             "\"verticalAngles\":[0,30,31,180],\"candela\":[1,1,0,0]}";
    const CORE::CString scene =
        "<scene formatVersion=\"1.1\">\n"
        "    <nodes>\n"
        "        <node name=\"Wind\">\n"
        "            <rotation qw=\"0.70710678\" qx=\"0\" qy=\"0.70710678\" qz=\"0\" />\n"
        "            <userData>" + Property( "wind", "2 3 0.5 1.5 0 0" ) + "</userData>\n"
        "        </node>\n"
        "        <node name=\"PointWind\"><userData>" + Property( "wind", "1 1 0 0 500 1" ) + "</userData></node>\n"
        "        <node name=\"Wind2\"><userData>" + Property( "wind", "4 4 0 0 0 0" ) + "</userData></node>\n"
        "        <node name=\"BrokenWind\"><userData>" + Property( "wind", "1 2 3" ) + "</userData></node>\n"
        "        <node name=\"LampNode\"><position x=\"0\" y=\"3\" z=\"0\" />\n"
        "            <light name=\"Lamp\" type=\"point\"><colourDiffuse r=\"1\" g=\"1\" b=\"1\" />\n"
        "                <userData>" + Property( "lightProfile", "level/Cone.gupies.json" ) + "</userData></light>\n"
        "        </node>\n"
        "        <node name=\"LostNode\">\n"
        "            <light name=\"Lost\" type=\"point\"><colourDiffuse r=\"1\" g=\"1\" b=\"1\" />\n"
        "                <userData>" + Property( "lightProfile", "level/Missing.gupies.json" ) + "</userData></light>\n"
        "        </node>\n"
        "    </nodes>\n"
        "</scene>\n";
    return WriteTestFile( dir + "/level/level.scene", scene )                                                                                                                      &&
           WriteTestFile( dir + "/level/Cone.gupies.json", cone )                                                                                                                  &&
           WriteTestFile( dir + "/level/weather.gupmpc.json", "{\"format\":\"gupmpc\",\"version\":1,\"name\":\"Weather\",\"scalars\":{\"gust\":2.5,\"rain\":0.25},\"vectors\":{\"tint\":[1,0.5,0.25,1]}}" ) &&
           WriteTestFile( dir + "/level/zone.gupmpc.json", "{\"format\":\"gupmpc\",\"version\":1,\"name\":\"Zone\",\"scalars\":{\"fog\":0.5},\"vectors\":{}}" )                   &&
           WriteTestFile( dir + "/level/broken.gupmpc.json", "{\"format\":\"gupmpc\",\"version\":1" )                                                                              &&
           WriteTestFile( dir + "/elsewhere/skip.gupmpc.json", "{\"format\":\"gupmpc\",\"version\":1,\"name\":\"Skip\",\"scalars\":{\"never\":1},\"vectors\":{}}" );
}

const char* const ChunkScene =
    "<scene formatVersion=\"1.1\">\n"
    "    <nodes>\n"
    "        <node name=\"cell_0_0\"><position x=\"1\" y=\"0\" z=\"1\" />\n"
    "            <node name=\"hooks/0\"><position x=\"0.5\" y=\"0\" z=\"0\" /></node>\n"
    "            <node name=\"hooks/1\"><position x=\"0\" y=\"0\" z=\"0.5\" /></node>\n"
    "        </node>\n"
    "    </nodes>\n"
    "</scene>\n";

CORE::CString
BuildManifest( const char* output, const char* chunkFile )
{
    return CORE::CString( "{ \"format\": \"gupexp\", \"version\": 1, \"output\": \"" ) + output + "\", \"method\": \"entities\",\n"
           "  \"chunks\": [ { \"file\": \"" + chunkFile + "\", \"parentNode\": \"Batch\", \"instances\": 2 } ],\n"
           "  \"staticGeometry\": [], \"instanceManagers\": [] }\n";
}

CORE::CString
BuildExpansionScene( const CORE::CString& manifest )
{
    return "<scene formatVersion=\"1.1\">\n"
           "    <nodes><node name=\"Batch\"><position x=\"5\" y=\"0\" z=\"0\" /></node></nodes>\n"
           "    <userData>" + Property( "instanceExpansion", manifest ) + "</userData>\n"
           "</scene>\n";
}

bool
WriteExpansionFolder( const CORE::CString& dir )
{
    return WriteTestFile( dir + "/exp/level.scene", BuildExpansionScene( "exp/level.gupexp.json" ) )          &&
           WriteTestFile( dir + "/exp/level.gupexp.json", BuildManifest( "expanded", "exp/level.inst0_0.scene" ) ) &&
           WriteTestFile( dir + "/exp/level.inst0_0.scene", ChunkScene )                                      &&
           WriteTestFile( dir + "/exp/both.scene", BuildExpansionScene( "exp/both.gupexp.json" ) )            &&
           WriteTestFile( dir + "/exp/both.gupexp.json", BuildManifest( "both", "exp/level.inst0_0.scene" ) ) &&
           WriteTestFile( dir + "/exp/nochunk.scene", BuildExpansionScene( "exp/nochunk.gupexp.json" ) )      &&
           WriteTestFile( dir + "/exp/nochunk.gupexp.json", BuildManifest( "expanded", "exp/missing.scene" ) );
}

TSequence::SKey
MakeKey( Float32 time, Float32 value )
{
    TSequence::SKey key;
    key.time = time;
    key.value = value;
    key.interpolation = 0;
    return key;
}

bool
WriteSequenceFolder( const CORE::CString& dir )
{
    const CORE::CString scene =
        "<scene formatVersion=\"1.1\">\n"
        "    <nodes>\n"
        "        <node name=\"Mover\">\n"
        "            <light name=\"Bulb\" type=\"point\"><colourDiffuse r=\"1\" g=\"1\" b=\"1\" /></light>\n"
        "        </node>\n"
        "    </nodes>\n"
        "    <userData>" + Property( "sequences", "seq/level.main.gupseq.json" ) + "</userData>\n"
        "</scene>\n";
    TSequence main;
    main.m_name = "Main";
    main.m_start = 0.0f;
    main.m_end = 2.0f;
    main.m_autoPlay = true;
    main.m_loopCount = 0;
    TSequence::SPropertyTrack visible;
    visible.node = "Mover";
    visible.property = "visible";
    visible.keys.push_back( MakeKey( 0.0f, 1.0f ) );
    visible.keys.push_back( MakeKey( 0.5f, 0.0f ) );
    visible.keys.push_back( MakeKey( 1.0f, 1.0f ) );
    main.m_properties.push_back( visible );
    TSequence::SCameraCut cut;
    cut.time = 0.0f;
    cut.camera = "CamNotInTheScene";
    main.m_cameraCuts.push_back( cut );
    TSequence::SSubSequence sub;
    sub.start = 0.0f;
    sub.end = 1.0f;
    sub.offset = 0.0f;
    sub.timeScale = 1.0f;
    sub.file = "seq/level.sub.gupseq.json";
    main.m_subSequences.push_back( sub );
    TSequence child;
    child.m_name = "Sub";
    child.m_start = 0.0f;
    child.m_end = 1.0f;
    child.m_autoPlay = false;
    TSequence::SPropertyTrack power;
    power.node = "Mover";
    power.property = "lightIntensity";
    power.keys.push_back( MakeKey( 0.0f, 1.0f ) );
    child.m_properties.push_back( power );
    return WriteTestFile( dir + "/seq/level.scene", scene )                                                                                       &&
           WriteDefinition( main, "gupseq", "level.main.gupseq.json", dir + "/seq/level.main.gupseq.json" )                                       &&
           WriteDefinition( child, "gupseq", "level.sub.gupseq.json", dir + "/seq/level.sub.gupseq.json" );
}

/** A quad mesh of the resource group for the grass */
void
MakeBladeMesh( Ogre::SceneManager& sceneManager, const CORE::CString& group )
{
    // the instanced material is made from a material of the same resource group as the mesh
    if ( !Ogre::MaterialManager::getSingleton().resourceExists( BladeMaterial, group.STL_String() ) )
    {
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( BladeMaterial, group.STL_String() );
        Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
        pass->setLightingEnabled( false );
        pass->setCullingMode( Ogre::CULL_NONE );
    }
    Ogre::ManualObject* quad = sceneManager.createManualObject();
    quad->begin( BladeMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, group.STL_String() );
    quad->position( -0.5f, 0.0f, 0.0f ); quad->normal( 0.0f, 0.0f, 1.0f ); quad->textureCoord( 0.0f, 1.0f );
    quad->position( 0.5f, 0.0f, 0.0f ); quad->normal( 0.0f, 0.0f, 1.0f ); quad->textureCoord( 1.0f, 1.0f );
    quad->position( 0.5f, 1.0f, 0.0f ); quad->normal( 0.0f, 0.0f, 1.0f ); quad->textureCoord( 1.0f, 0.0f );
    quad->position( -0.5f, 1.0f, 0.0f ); quad->normal( 0.0f, 0.0f, 1.0f ); quad->textureCoord( 0.0f, 0.0f );
    quad->triangle( 0, 1, 2 );
    quad->triangle( 0, 2, 3 );
    quad->end();
    quad->convertToMesh( BladeMesh, group.STL_String() );
    sceneManager.destroyManualObject( quad );
}

bool
WriteGrassFolder( const CORE::CString& dir )
{
    TFoliage foliage;
    TFoliage::SGrassType grass;
    grass.name = "Meadow";
    TFoliage::SType variety;
    variety.name = "Blade";
    variety.mesh = BladeMesh;
    variety.densityPerSquareMetre = 0.25f;
    variety.useGrid = true;
    variety.placementJitter = 0.0f;
    variety.randomYaw = false;
    variety.visibleTo = 100.0f;
    variety.scaleMin[ 0 ] = variety.scaleMin[ 1 ] = variety.scaleMin[ 2 ] = 0.5f;
    variety.scaleMax[ 0 ] = variety.scaleMax[ 1 ] = variety.scaleMax[ 2 ] = 0.5f;
    grass.varieties.push_back( variety );
    foliage.grassTypes.push_back( grass );
    const CORE::CString layerGrass = ", \"grass\": [ { \"foliage\": \"level/meadow.gupfoliage\", \"grassType\": \"Meadow\" } ]";
    return WriteHeights( dir + "/level/hill.r16", false )                                                                                                  &&
           WriteTerrainPictures( dir )                                                                                                                      &&
           WriteDefinition( foliage, "gupfoliage", "meadow.json", dir + "/level/meadow.gupfoliage" )                                                       &&
           WriteTestFile( dir + "/level/hill.gupterrain", BuildTerrainDefinition( layerGrass, CORE::CString::Empty, CORE::CString::Empty ) )               &&
           WriteTestFile( dir + "/level/hill.scene", BuildTerrainScene( "level/hill.gupterrain", CORE::CString::Empty ) );
}

}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchSceneHooksTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.SceneHooks" );

    GUCEF_TESTFW_TESTCASE( "SceneHooks: the rvt user data is a name and key=value words, and what is not that is refused with the reason" )
    try
    {
        THooks::SVolumeSpec spec;
        CORE::CString problem;
        ASSERT_TRUE( THooks::ParseVolumeSpec( "Vol size=10,20,30 terrain=Ground type=worldHeight+surface levels=3 resolution=256 firstLevelSide=12.5 mips=2", spec, problem ) );
        ASSERT_TRUE( "Vol" == spec.name && Near( 10.0f, spec.size[ 0 ], 1e-5f ) && Near( 20.0f, spec.size[ 1 ], 1e-5f ) && Near( 30.0f, spec.size[ 2 ], 1e-5f ) );
        ASSERT_TRUE( "Ground" == spec.terrainNode && spec.hasWorldHeight && spec.hasSurface && 3 == spec.levels && 256 == spec.resolution && 2 == spec.mips && Near( 12.5f, spec.firstLevelSide, 1e-5f ) );
        // the defaults: a world height volume, the clipmap of the settings
        ASSERT_TRUE( THooks::ParseVolumeSpec( "Vol size=1,2.5,3", spec, problem ) );
        ASSERT_TRUE( spec.hasWorldHeight && !spec.hasSurface && 0 == spec.levels && 0 == spec.resolution && 0 == spec.mips && spec.terrainNode.IsNULLOrEmpty() );
        ASSERT_TRUE( THooks::ParseVolumeSpec( "Vol size=1,1,1 type=surface", spec, problem ) );
        ASSERT_TRUE( !spec.hasWorldHeight && spec.hasSurface );

        const char* const refused[] = { "", "size=1,1,1", "Vol", "Vol size=1,0,1", "Vol size=1,2", "Vol size=1,x,3", "Vol size=1,1,1 bogus=3", "Vol size=1,1,1 type=foo",
                                        "Vol size=1,1,1 type=", "Vol size=1,1,1 levels=0", "Vol size=1,1,1 levels=x", "Vol size=1,1,1 mips=0", "Vol size=1,1,1 stray", "Vol size=1,1,1 firstLevelSide=-2" };
        for ( UInt32 i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
        {
            problem.Clear();
            ASSERT_FALSE( THooks::ParseVolumeSpec( refused[ i ], spec, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneHooks: the terrain path is the mesh path when the Ogre terrain is not supported, when the setting says mesh, or for a terrain with hole pictures when holes go to the mesh; the setting ogre keeps the Ogre path" )
    try
    {
        TTerrain plain;
        TTerrain holes;
        TTerrain::CPage page;
        page.SetHoles( "level/holes.png" );
        holes.pages.push_back( page );
        THooks::SSettings settings;
        ASSERT_TRUE( THooks::BUILTPATH_OGRE == THooks::ChooseTerrainPath( settings, plain, true ) );
        ASSERT_TRUE( THooks::BUILTPATH_OGRE == THooks::ChooseTerrainPath( settings, holes, true ) );
        ASSERT_TRUE( THooks::BUILTPATH_MESH == THooks::ChooseTerrainPath( settings, plain, false ) );
        ASSERT_TRUE( THooks::BUILTPATH_MESH == THooks::ChooseTerrainPath( settings, holes, false ) );
        settings.holePath = THooks::HOLEPATH_MESH;
        ASSERT_TRUE( THooks::BUILTPATH_OGRE == THooks::ChooseTerrainPath( settings, plain, true ) );
        ASSERT_TRUE( THooks::BUILTPATH_MESH == THooks::ChooseTerrainPath( settings, holes, true ) );
        settings.terrainPath = THooks::TERRAINPATH_OGRE;
        ASSERT_TRUE( THooks::BUILTPATH_OGRE == THooks::ChooseTerrainPath( settings, holes, true ) );
        ASSERT_TRUE( THooks::BUILTPATH_MESH == THooks::ChooseTerrainPath( settings, holes, false ) );
        settings.terrainPath = THooks::TERRAINPATH_MESH;
        settings.holePath = THooks::HOLEPATH_SURFACE;
        ASSERT_TRUE( THooks::BUILTPATH_MESH == THooks::ChooseTerrainPath( settings, plain, true ) );
        // the hooks of a scene view choose by the settings and what this build supports
        THooks hooks;
        ASSERT_TRUE( ( PLUGINGLUE::OGRE::CTerrainBuilder::IsSupported() ? THooks::BUILTPATH_OGRE : THooks::BUILTPATH_MESH ) == hooks.ChooseTerrainPath( plain ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneHooks: a scene with parameter collections, wind sources and lights with profiles: the collections of its folder load, the first directional wind sets gucef:wind along the forward axis of its node, lights get their profile, and what cannot be done is listed by name" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "hooks_data" );
        ASSERT_TRUE( WriteDataFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avhooksdata", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avhooksdata/level/level.scene", relative );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        const THooks& hooks = OgreSceneOf( scene ).GetHooks();

        // the collections of the folder of the scene, under their resource names; the file that is not valid is listed, the one of another folder is not read
        ASSERT_TRUE( 2 == hooks.GetParameterCollectionCount() );
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        ASSERT_TRUE( GetRegistryValue( "level/weather.gupmpc.json", "gust", value ) && Near( 2.5f, value[ 0 ], 1e-5f ) );
        ASSERT_TRUE( GetRegistryValue( "level/weather.gupmpc.json", "tint", value ) && Near( 0.5f, value[ 1 ], 1e-5f ) && Near( 0.25f, value[ 2 ], 1e-5f ) );
        ASSERT_TRUE( GetRegistryValue( "level/zone.gupmpc.json", "fog", value ) && Near( 0.5f, value[ 0 ], 1e-5f ) );
        ASSERT_FALSE( GetRegistryValue( "elsewhere/skip.gupmpc.json", "never", value ) );
        ASSERT_TRUE( HasProblem( hooks, "level/broken.gupmpc.json" ) );

        // the wind: the node Wind turned a quarter about +Y, so that its forward axis (-Z) is -X
        ASSERT_TRUE( hooks.HasWind() && "Wind" == hooks.GetWindNode() );
        const CORE::CString wind = PLUGINGLUE::OGRE::CMaterialParameterCollectionRegistry::WindCollectionName;
        ASSERT_TRUE( GetRegistryValue( wind, "direction", value ) );
        ASSERT_TRUE( Near( -1.0f, value[ 0 ], 1e-4f ) && Near( 0.0f, value[ 1 ], 1e-4f ) && Near( 0.0f, value[ 2 ], 1e-4f ) );
        ASSERT_TRUE( GetRegistryValue( wind, "strength", value ) && Near( 2.0f, value[ 0 ], 1e-5f ) );
        ASSERT_TRUE( GetRegistryValue( wind, "speed", value ) && Near( 3.0f, value[ 0 ], 1e-5f ) );
        ASSERT_TRUE( GetRegistryValue( wind, "minGust", value ) && Near( 0.5f, value[ 0 ], 1e-5f ) );
        ASSERT_TRUE( GetRegistryValue( wind, "maxGust", value ) && Near( 1.5f, value[ 0 ], 1e-5f ) );
        ASSERT_TRUE( HasProblem( hooks, "PointWind" ) && HasProblem( hooks, "point wind" ) );
        ASSERT_TRUE( HasProblem( hooks, "Wind2" ) && HasProblem( hooks, "BrokenWind" ) );

        // the lights: the profile is bound, the one that is not there is listed
        ASSERT_TRUE( 1 == hooks.GetBoundLightCount() );
        Ogre::SceneManager* sceneManager = OgreStageOf( capture ).GetSceneManager();
        ASSERT_TRUE( sceneManager->hasLight( "Lamp" ) && sceneManager->hasLight( "Lost" ) );
        CORE::CString profile;
        ASSERT_TRUE( PLUGINGLUE::OGRE::CLightProfileBinder::GetBoundProfile( *sceneManager->getLight( "Lamp" ), profile ) && "level/Cone.gupies.json" == profile );
        ASSERT_FALSE( PLUGINGLUE::OGRE::CLightProfileBinder::GetBoundProfile( *sceneManager->getLight( "Lost" ), profile ) );
        ASSERT_TRUE( HasProblem( hooks, "Missing.gupies.json" ) );

        // unloading takes the wind of the scene away
        scene.Unload();
        ASSERT_FALSE( OgreSceneOf( scene ).GetHooks().HasWind() );
        ASSERT_TRUE( GetRegistryValue( wind, "strength", value ) && Near( 0.0f, value[ 0 ], 1e-5f ) );
        ASSERT_TRUE( GetRegistryValue( wind, "direction", value ) && Near( 1.0f, value[ 0 ], 1e-4f ) );
        ASSERT_TRUE( OgreSceneOf( scene ).GetHooks().GetProblems().empty() && 0 == OgreSceneOf( scene ).GetHooks().GetParameterCollectionCount() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stage scene: a scene file loaded through the stage gives its tree with ids and parents, the bounds, the highlight and the inspector data of nodes and objects; the scene view lists the same as a file system and selects by path" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "stage_scene" );
        ASSERT_TRUE( WriteDataFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avstagescene", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avstagescene/level/level.scene", relative );

        CIStageScene* stageScene = OgreStageOf( capture ).CreateScene();
        ASSERT_TRUE( GUCEF_NULL != stageScene && !stageScene->IsLoaded() );
        CStageSceneTree tree;
        ASSERT_FALSE( stageScene->GetTree( tree ) );
        CORE::CString problem;
        ASSERT_FALSE( stageScene->Load( group, "level/nothing.scene", problem ) || problem.IsNULLOrEmpty() );
        ASSERT_TRUE( stageScene->Load( group, relative, problem ) && stageScene->IsLoaded() );
        ASSERT_TRUE( stageScene->GetTree( tree ) );

        // the node the scene hangs on and the six nodes of the file, two of them with a light
        ASSERT_TRUE( 7 == tree.GetNodeCount() && 2 == tree.GetObjectCount() );
        ASSERT_TRUE( GUCEF_NULL != tree.FindNode( 0 ) && CStageSceneNodeInfo::NoNodeId == tree.FindNode( 0 )->GetParentId() );
        CStageSceneTree::TIdVector children;
        tree.GetChildIds( 0, children );
        ASSERT_TRUE( 6 == children.size() );
        UInt32 lampNode = CStageSceneNodeInfo::NoNodeId;
        for ( size_t i=0; i<children.size(); ++i )
        {
            const CStageSceneNodeInfo* node = tree.FindNode( children[ i ] );
            ASSERT_TRUE( GUCEF_NULL != node && 0 == node->GetParentId() );
            if ( "LampNode" == node->GetName() )
                lampNode = node->GetId();
        }
        ASSERT_TRUE( CStageSceneNodeInfo::NoNodeId != lampNode );
        const CStageSceneNodeInfo* lamp = tree.FindNode( lampNode );
        ASSERT_TRUE( 1 == lamp->GetObjects().size() && CStageSceneObjectInfo::KIND_LIGHT == lamp->GetObjects()[ 0 ].GetKind() && "Lamp" == lamp->GetObjects()[ 0 ].GetName() );
        ASSERT_TRUE( Near( 3.0f, lamp->GetLocalTransform().position.y, 1e-5f ) );

        GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
        ASSERT_TRUE( stageScene->GetNodeBounds( 0, bounds ) && stageScene->GetNodeBounds( lampNode, bounds ) );
        ASSERT_FALSE( stageScene->GetNodeBounds( 1000, bounds ) );

        // the highlight takes a node or an object that is there
        stageScene->SetHighlightedNode( lampNode );
        ASSERT_TRUE( stageScene->SetHighlightedObject( lampNode, 0 ) );
        ASSERT_FALSE( stageScene->SetHighlightedObject( lampNode, 5 ) );
        stageScene->SetHighlightedNode( CStageSceneNodeInfo::NoNodeId );

        CORE::CDataNode nodeData;
        stageScene->WriteInspectorData( lampNode, -1, nodeData );
        const CORE::CDataNode* nodeProperties = nodeData.FindChild( "Node" );
        ASSERT_TRUE( GUCEF_NULL != nodeProperties && "LampNode" == nodeProperties->GetAttributeValue( "Name" ).AsString() && "0, 3, 0" == nodeProperties->GetAttributeValue( "Position" ).AsString() );
        CORE::CDataNode objectData;
        stageScene->WriteInspectorData( lampNode, 0, objectData );
        const CORE::CDataNode* objectProperties = objectData.FindChild( "Object" );
        ASSERT_TRUE( GUCEF_NULL != objectProperties && "light" == objectProperties->GetAttributeValue( "Kind" ).AsString() && "point" == objectProperties->GetAttributeValue( "LightType" ).AsString() );

        stageScene->Unload();
        ASSERT_FALSE( stageScene->IsLoaded() || stageScene->GetTree( tree ) );
        OgreStageOf( capture ).DestroyObject( stageScene );

        // the view of the scene: the tree for the content browser, the selection by path
        CSceneView view( OgreStageOf( capture ) );
        ASSERT_TRUE( view.Load( group, relative ) && 6 == view.GetNodeCount() && 2 == view.GetObjectCount() );
        CORE::TFileSystemIteratorPtr iterator;
        ASSERT_TRUE( CORE::FILESYSTEMACCESS_SUCCESS == view.GetFileSystem()->TryGetFileSystemIterator( "/LampNode", iterator ) );
        CORE::CFileSystemEntryListIterator::TEntryVector entries;
        ASSERT_TRUE( CORE::CFileSystemEntryListIterator::TryReadAll( *iterator, "/LampNode", entries ) );
        ASSERT_TRUE( 1 == entries.size() && "/LampNode/Lamp.light" == entries[ 0 ].path );
        ASSERT_TRUE( view.Select( "/LampNode" ) && "/LampNode" == view.GetSelectedPath() );
        ASSERT_TRUE( view.Select( "/LampNode/Lamp.light" ) && "/LampNode/Lamp.light" == view.GetSelectedPath() );
        ASSERT_FALSE( view.Select( "/Nothing" ) || view.Select( "/LampNode/Lamp.entity" ) );
        ASSERT_TRUE( "/LampNode/Lamp.light" == view.GetSelectedPath() );
        CORE::CDataNode viewData;
        view.WriteInspectorData( viewData );
        const CORE::CDataNode* viewObject = viewData.FindChild( "Object" );
        ASSERT_TRUE( GUCEF_NULL != viewObject && "light" == viewObject->GetAttributeValue( "Kind" ).AsString() );
        view.Unload();
        ASSERT_TRUE( !view.IsLoaded() && 0 == view.GetNodeCount() && "/" == view.GetSelectedPath() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneHooks: the instance expansion next to a scene is prepared before the decode and its chunks load below their nodes after it; the output both leaves the instances to the batches; a chunk that is not there is listed" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "hooks_expansion" );
        ASSERT_TRUE( WriteExpansionFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avhooksexp", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avhooksexp/exp/level.scene", relative );
        ASSERT_TRUE( "exp/level.scene" == relative );
        ASSERT_TRUE( "exp/level.gupexp.json" == THooks::FindExpansionManifest( group, relative ) );

        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        const THooks& hooks = OgreSceneOf( scene ).GetHooks();
        ASSERT_TRUE( "exp/level.gupexp.json" == hooks.GetExpansionManifest() && hooks.GetProblems().empty() );
        ASSERT_TRUE( hooks.GetExpansion().IsPrepared() && hooks.GetExpansion().IsFinished() );
        ASSERT_TRUE( 1 == hooks.GetExpansion().GetChunkCount() && 2 == hooks.GetExpansion().GetInstanceCount() );
        Ogre::SceneManager* sceneManager = OgreStageOf( capture ).GetSceneManager();
        ASSERT_TRUE( sceneManager->hasSceneNode( "cell_0_0" ) && sceneManager->hasSceneNode( "hooks/1" ) );
        Ogre::SceneNode* cell = sceneManager->getSceneNode( "cell_0_0" );
        ASSERT_TRUE( cell->getParentSceneNode() == sceneManager->getSceneNode( "Batch" ) );
        // the cell lies at its place relative to the node of the batch (5, 0, 0)
        ASSERT_TRUE( Near( 6.0f, cell->_getDerivedPosition().x, 1e-4f ) && Near( 1.0f, cell->_getDerivedPosition().z, 1e-4f ) );
        // the cells are not nodes of the browser tree
        ASSERT_TRUE( 1 == scene.GetNodeCount() );

        // the same scene again after the unload, and the nodes of the chunks are gone in between
        scene.Unload();
        ASSERT_FALSE( sceneManager->hasSceneNode( "cell_0_0" ) );
        ASSERT_TRUE( scene.Load( group, relative ) && 1 == OgreSceneOf( scene ).GetHooks().GetExpansion().GetChunkCount() );
        scene.Unload();

        // the output both: the batches draw, the expansion is not loaded
        ASSERT_TRUE( scene.Load( group, "exp/both.scene" ) );
        ASSERT_TRUE( OgreSceneOf( scene ).GetHooks().GetExpansionManifest().IsNULLOrEmpty() && !OgreSceneOf( scene ).GetHooks().GetExpansion().IsPrepared() );
        ASSERT_TRUE( HasProblem( OgreSceneOf( scene ).GetHooks(), "\"both\"" ) );
        ASSERT_FALSE( sceneManager->hasSceneNode( "cell_0_0" ) );
        scene.Unload();

        // a chunk that is not there
        ASSERT_TRUE( scene.Load( group, "exp/nochunk.scene" ) && scene.IsLoaded() );
        ASSERT_TRUE( HasProblem( OgreSceneOf( scene ).GetHooks(), "exp/nochunk.gupexp.json" ) );
        scene.Unload();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneHooks: the level sequences of a scene are read with their sub sequences, bound to the scene, played when they auto play and stepped by Update(); what the scene does not have is listed" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "hooks_sequence" );
        ASSERT_TRUE( WriteSequenceFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avhooksseq", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avhooksseq/seq/level.scene", relative );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        const THooks& hooks = OgreSceneOf( scene ).GetHooks();
        ASSERT_TRUE( 1 == hooks.GetSequenceCount() );
        PLUGINGLUE::OGRE::CLevelSequencePlayer* player = hooks.GetSequencePlayer( 0 );
        ASSERT_TRUE( GUCEF_NULL != player && player->IsBound() && player->IsPlaying() && GUCEF_NULL == hooks.GetSequencePlayer( 1 ) );
        ASSERT_TRUE( "Main" == player->GetDefinition().m_name && 1 == player->GetSubSequencePlayerCount() );
        ASSERT_TRUE( HasProblem( hooks, "CamNotInTheScene" ) );

        // the light of the node is on until 0.5 s, off until 1 s and on again
        Ogre::Light* bulb = OgreStageOf( capture ).GetSceneManager()->getLight( "Bulb" );
        Ogre::Camera* camera = OgreStageOf( capture ).GetCamera();
        ASSERT_TRUE( GUCEF_NULL != camera && bulb->getVisible() );
        OgreSceneOf( scene ).Update( *camera, 0.75f );
        ASSERT_TRUE( Near( 0.75f, player->GetTime(), 1e-4f ) && !bulb->getVisible() );
        OgreSceneOf( scene ).Update( *camera, 0.5f );
        ASSERT_TRUE( Near( 1.25f, player->GetTime(), 1e-4f ) && bulb->getVisible() );

        // Update() by the clock and without a loaded scene change nothing that breaks
        scene.Update();
        scene.Unload();
        ASSERT_TRUE( 0 == OgreSceneOf( scene ).GetHooks().GetSequenceCount() );
        OgreSceneOf( scene ).Update( *camera, 1.0f );
        scene.Update();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneHooks: the scene properties sceneLook and sceneBakedLighting reach the hooks of the scene view: a look without a viewport and baked lighting that is not in the resource group are listed by name" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "hooks_cooked_look" );
        const CORE::CString scene =
            "<scene formatVersion=\"1.1\">\n"
            "    <nodes><node name=\"Plain\" /></nodes>\n"
            "    <userData>" + Property( "sceneLook", "level/level.guplook.json" ) + Property( "sceneBakedLighting", "level/level.gupbake.json" ) + "</userData>\n"
            "</scene>\n";
        ASSERT_TRUE( WriteTestFile( dir + "/level/level.scene", scene ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avhookscooked", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView sceneView( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avhookscooked/level/level.scene", relative );
        ASSERT_TRUE( sceneView.Load( group, relative ) && sceneView.IsLoaded() );
        const THooks& hooks = OgreSceneOf( sceneView ).GetHooks();
        ASSERT_TRUE( GUCEF_NULL == hooks.GetLook() && HasProblem( hooks, "level/level.guplook.json" ) );
        ASSERT_TRUE( GUCEF_NULL == hooks.GetBakedLighting() && HasProblem( hooks, "level/level.gupbake.json" ) );
        sceneView.Unload();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneHooks: with the setting mesh a terrain is built by CTerrainMeshBuilder below a node at the corner of its grid, has no Ogre terrain group, covers the same box as the Ogre path and goes with the scene" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "hooks_mesh_terrain" );
        ASSERT_TRUE( WriteHeights( dir + "/level/hill.r16", true ) && WriteTerrainPictures( dir ) );
        ASSERT_TRUE( WriteTestFile( dir + "/level/hill.gupterrain", BuildTerrainDefinition( CORE::CString::Empty, CORE::CString::Empty, CORE::CString::Empty ) ) );
        ASSERT_TRUE( WriteTestFile( dir + "/level/hill.scene", BuildTerrainScene( "level/hill.gupterrain", CORE::CString::Empty ) ) );
        // holes as a picture of a quad each: the hole path setting decides
        ASSERT_TRUE( WriteTestFile( dir + "/level/holey.gupterrain", BuildTerrainDefinition( CORE::CString::Empty, ", \"holes\": \"level/holes.png\"", "  \"holesPerQuad\": true,\n" ) ) );
        ASSERT_TRUE( WriteTestFile( dir + "/level/holey.scene", BuildTerrainScene( "level/holey.gupterrain", CORE::CString::Empty ) ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avhooksmesh", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avhooksmesh/level/hill.scene", relative );

        THooks::SSettings settings;
        settings.terrainPath = THooks::TERRAINPATH_MESH;
        OgreSceneOf( scene ).GetHooks().SetSettings( settings );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        ASSERT_TRUE( 1 == scene.GetTerrainCount() && scene.GetTerrainProblems().empty() && scene.IsTerrainOnMeshPath( 0 ) && GUCEF_NULL == OgreSceneOf( scene ).GetTerrainGroup( 0 ) );
        THooks::EBuiltPath path = THooks::BUILTPATH_OGRE;
        ASSERT_TRUE( 1 == OgreSceneOf( scene ).GetHooks().GetTerrainCount() && OgreSceneOf( scene ).GetHooks().GetTerrainPath( 0, path ) && THooks::BUILTPATH_MESH == path );
        const PLUGINGLUE::OGRE::CTerrainMeshBuilder* mesh = OgreSceneOf( scene ).GetHooks().GetMeshTerrain( 0 );
        ASSERT_TRUE( GUCEF_NULL != mesh && 1 == mesh->GetPageCount() && mesh->GetTileCount() > 0 );

        // the box is the one of the Ogre path (see the terrain tests): the grid starts at the node and the heights are on top of its height
        COrbitController::SVector3 low, high;
        ASSERT_TRUE( scene.GetBoundingBox( low, high ) );
        ASSERT_TRUE( Near( 10.0f, low.x, 0.01f ) && Near( 26.0f, high.x, 0.01f ) && Near( 20.0f, low.z, 0.01f ) && Near( 36.0f, high.z, 0.01f ) );
        ASSERT_TRUE( Near( 5.0f, low.y, 0.01f ) && Near( 53.0f, high.y, 0.01f ) );
        // the tiles are in the world: the sample (8, 8) is 500 * 8 + 100 * 8 = 4800 -> 48 metres above the node at (26, 5 + 48, 36)
        Ogre::AxisAlignedBox tiles;
        for ( UInt32 t=0; t<mesh->GetTileCount(); ++t )
            tiles.merge( mesh->GetTileEntity( t )->getWorldBoundingBox( true ) );
        ASSERT_TRUE( Near( 10.0f, tiles.getMinimum().x, 0.05f ) && Near( 26.0f, tiles.getMaximum().x, 0.05f ) && Near( 53.0f, tiles.getMaximum().y, 0.05f ) );

        ASSERT_TRUE( scene.Select( "/Ground" ) );
        CORE::CDataNode data;
        scene.WriteInspectorData( data );
        const CORE::CDataNode* info = data.FindChild( "Terrain" );
        ASSERT_TRUE( GUCEF_NULL != info && "mesh" == info->GetAttributeValue( "Path" ).AsString() );

        // drawn, with the levels of detail chosen for the camera
        COrbitController center;
        COrbitController::SVector3 middle;
        Float32 radius = 0.0f;
        scene.GetBoundingSphere( middle, radius );
        center.SetBounds( middle, radius );
        // the slope rises along +x and +z: seen from its low corner
        center.SetAngles( center.GetYaw() + 3.14159265f, center.GetPitch() );
        OgreStageOf( capture ).ApplyController( center );
        scene.Update( 0.016f );
        // lit from the camera
        const CStageLightRig before = OgreStageOf( capture ).GetLightRig();
        CStageLightRig front = before;
        front.lights.resize( 1 );
        front.lights[ 0 ] = SStageLight();
        front.lights[ 0 ].type = SStageLight::LIGHTTYPE_DIRECTIONAL;
        front.lights[ 0 ].space = SStageLight::LIGHTSPACE_CAMERA;
        front.lights[ 0 ].enabled = true;
        OgreStageOf( capture ).SetLightRig( front );
        IMAGE::TPixelMapPtr picture;
        ASSERT_TRUE( capture.RenderStage( picture ) );
        DumpPicture( picture, "hooks_mesh_terrain_" + CORE::CString( GetTestRenderer() ) );
        const UInt32 terrainShare = PercentBrighterThan( picture, 90 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SceneHooks: the lit terrain on the mesh path covers " << terrainShare << " percent of the middle of the picture" );
        ASSERT_TRUE( terrainShare > 40 );
        OgreStageOf( capture ).SetLightRig( before );

        scene.Unload();
        ASSERT_TRUE( 0 == scene.GetTerrainCount() && 0 == OgreSceneOf( scene ).GetHooks().GetTerrainCount() );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsTerrainOnMeshPath( 0 ) );
        scene.Unload();

        // the hole path setting: a terrain with hole pictures goes to the mesh and leaves the quads that are holes out, one without stays on the Ogre path
        settings = THooks::SSettings();
        settings.holePath = THooks::HOLEPATH_MESH;
        OgreSceneOf( scene ).GetHooks().SetSettings( settings );
        ASSERT_TRUE( scene.Load( group, "level/holey.scene" ) );
        ASSERT_TRUE( 1 == scene.GetTerrainCount() && scene.GetTerrainProblems().empty() );
        ASSERT_TRUE( scene.IsTerrainOnMeshPath( 0 ) );
        scene.Unload();
        ASSERT_TRUE( scene.Load( group, relative ) && 1 == scene.GetTerrainCount() );
        ASSERT_TRUE( PLUGINGLUE::OGRE::CTerrainBuilder::IsSupported() ? !scene.IsTerrainOnMeshPath( 0 ) : scene.IsTerrainOnMeshPath( 0 ) );
        scene.Unload();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneHooks: a terrain whose layer links a grass type gets a CGrassField that pages instances around the camera in Update() and detaches with the scene, on the Ogre path and on the mesh path" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "hooks_grass" );
        ASSERT_TRUE( WriteGrassFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avhooksgrass", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avhooksgrass/level/hill.scene", relative );
        MakeBladeMesh( *OgreStageOf( capture ).GetSceneManager(), group );
        Ogre::Camera* camera = OgreStageOf( capture ).GetCamera();
        ASSERT_TRUE( GUCEF_NULL != camera );

        for ( UInt32 pass=0; pass<2; ++pass )
        {
            // the pass 0 takes the path of this build, the pass 1 the mesh path
            THooks::SSettings settings;
            settings.grass.useTaskSystem = false;
            settings.terrainPath = 0 == pass ? THooks::TERRAINPATH_AUTO : THooks::TERRAINPATH_MESH;
            OgreSceneOf( scene ).GetHooks().SetSettings( settings );
            ASSERT_TRUE( scene.Load( group, relative ) && 1 == scene.GetTerrainCount() && scene.GetTerrainProblems().empty() );
            const PLUGINGLUE::OGRE::CGrassField* field = OgreSceneOf( scene ).GetHooks().GetGrassField( 0 );
            ASSERT_TRUE( GUCEF_NULL != field && field->IsAttached() && 1 == field->GetSourceCount() );
            ASSERT_TRUE( field->GetRefusals().empty() && 0 == field->GetInstanceCount() );
            // the cells are made as the camera asks; the loop only bounds the waiting, nothing is asserted about the time
            for ( UInt32 i=0; i<400 && ( 0 == field->GetInstanceCount() || !field->IsIdle() ); ++i )
                OgreSceneOf( scene ).Update( *camera, 0.016f );
            ASSERT_TRUE( field->GetInstanceCount() > 0 && 0 == field->GetFailedCellCount() );
            // the plants stand on the terrain: the batches hang below the node of the grid at (10, 5, 20)
            ASSERT_TRUE( field->GetBuilder().GetBuiltBatchCount() > 0 );
            scene.Unload();
            ASSERT_TRUE( GUCEF_NULL == OgreSceneOf( scene ).GetHooks().GetGrassField( 0 ) );
        }
        Ogre::MeshManager::getSingleton().remove( BladeMesh, group.STL_String() );
        Ogre::MaterialManager::getSingleton().remove( BladeMaterial, group.STL_String() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneHooks: a node with the user data rvt makes a runtime virtual texture volume at its place with the world height of the terrain it names; what is wrong with a volume is listed and the others stay; the volumes go with the scene" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "hooks_rvt" );
        ASSERT_TRUE( WriteHeights( dir + "/level/hill.r16", true ) && WriteTerrainPictures( dir ) );
        ASSERT_TRUE( WriteTestFile( dir + "/level/hill.gupterrain", BuildTerrainDefinition( CORE::CString::Empty, CORE::CString::Empty, CORE::CString::Empty ) ) );
        const CORE::CString volumes =
            "        <node name=\"VolumeNode\"><position x=\"10\" y=\"5\" z=\"20\" />\n"
            "            <userData>" + Property( "rvt", "HooksVolume size=16,60,16 terrain=Ground" ) + "</userData></node>\n"
            "        <node name=\"SurfaceNode\"><position x=\"0\" y=\"0\" z=\"0\" />\n"
            "            <userData>" + Property( "rvt", "HooksSurface size=64,10,64 type=surface levels=2 resolution=64" ) + "</userData></node>\n"
            "        <node name=\"NoTerrainNode\">\n"
            "            <userData>" + Property( "rvt", "HooksNoTerrain size=8,8,8 terrain=Nowhere" ) + "</userData></node>\n"
            "        <node name=\"NoSizeNode\">\n"
            "            <userData>" + Property( "rvt", "HooksNoSize terrain=Ground" ) + "</userData></node>\n";
        ASSERT_TRUE( WriteTestFile( dir + "/level/volumes.scene", BuildTerrainScene( "level/hill.gupterrain", volumes ) ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avhooksrvt", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avhooksrvt/level/volumes.scene", relative );
        ASSERT_TRUE( scene.Load( group, relative ) && 1 == scene.GetTerrainCount() );
        const THooks& hooks = OgreSceneOf( scene ).GetHooks();

        // the world height volume: its corner is the node, its coordinates are the position over the size
        PLUGINGLUE::OGRE::CRuntimeVirtualTexture* height = PLUGINGLUE::OGRE::CRuntimeVirtualTexture::Find( "HooksVolume" );
        ASSERT_TRUE( GUCEF_NULL != height && !height->GetHeightTexture().isNull() );
        ASSERT_TRUE( Near( 10.0f, height->GetCorner().x, 1e-4f ) && Near( 5.0f, height->GetCorner().y, 1e-4f ) && Near( 20.0f, height->GetCorner().z, 1e-4f ) );
        ASSERT_TRUE( Near( 16.0f, height->GetSize().x, 1e-4f ) && Near( 60.0f, height->GetSize().y, 1e-4f ) );
        const Ogre::Vector3 coordinates = height->GetVolumeCoordinates( Ogre::Vector3( 18.0f, 35.0f, 28.0f ) );
        ASSERT_TRUE( Near( 0.5f, coordinates.x, 1e-4f ) && Near( 0.5f, coordinates.y, 1e-4f ) && Near( 0.5f, coordinates.z, 1e-4f ) );
        ASSERT_FALSE( height->HasClipmap() );

        // the surface volume: a clipmap, or the reason the render system gives
        PLUGINGLUE::OGRE::CRuntimeVirtualTexture* surface = PLUGINGLUE::OGRE::CRuntimeVirtualTexture::Find( "HooksSurface" );
        if ( PLUGINGLUE::OGRE::CRuntimeVirtualTexture::IsClipmapSupported() )
        {
            ASSERT_TRUE( GUCEF_NULL != surface && surface->HasClipmap() && 2 == surface->GetLevelCount() && 64 == surface->GetResolution() );
            ASSERT_TRUE( 2 == hooks.GetVolumeCount() );
        }
        else
        {
            ASSERT_TRUE( GUCEF_NULL == surface && 1 == hooks.GetVolumeCount() );
            ASSERT_TRUE( HasProblem( hooks, "multiple render targets" ) );
        }
        ASSERT_TRUE( HasProblem( hooks, "HooksNoTerrain" ) && HasProblem( hooks, "Nowhere" ) && HasProblem( hooks, "NoSizeNode" ) );
        ASSERT_TRUE( GUCEF_NULL == PLUGINGLUE::OGRE::CRuntimeVirtualTexture::Find( "HooksNoTerrain" ) && GUCEF_NULL == PLUGINGLUE::OGRE::CRuntimeVirtualTexture::Find( "HooksNoSize" ) );

        // the clipmap follows the camera in Update()
        if ( GUCEF_NULL != surface )
        {
            Ogre::Camera* camera = OgreStageOf( capture ).GetCamera();
            ASSERT_TRUE( GUCEF_NULL != camera );
            const UInt32 before = surface->GetLevelDrawCount();
            OgreSceneOf( scene ).Update( *camera, 0.016f );
            ASSERT_TRUE( surface->GetLevelDrawCount() > before );
        }

        scene.Unload();
        ASSERT_TRUE( GUCEF_NULL == PLUGINGLUE::OGRE::CRuntimeVirtualTexture::Find( "HooksVolume" ) && GUCEF_NULL == PLUGINGLUE::OGRE::CRuntimeVirtualTexture::Find( "HooksSurface" ) );
        ASSERT_TRUE( 0 == OgreSceneOf( scene ).GetHooks().GetVolumeCount() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
