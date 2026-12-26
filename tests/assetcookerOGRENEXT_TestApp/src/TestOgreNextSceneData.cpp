/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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
#include <stdlib.h>

#include "OgreAnimation.h"
#include "OgreAnimationState.h"
#include "OgreDecal.h"
#include "OgreImage2.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneFormatImporter.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_SFX_CFOLIAGEDEFINITION_H
#include "gucefSFX_CFoliageDefinition.h"
#define GUCEF_SFX_CFOLIAGEDEFINITION_H
#endif /* GUCEF_SFX_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#include "AssetConverterLib_CMaterialGraphExporter.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H ? */

#ifndef GUCEF_IMAGE_CBCBLOCKDECODER_H
#include "gucefIMAGE_CBcBlockDecoder.h"
#define GUCEF_IMAGE_CBCBLOCKDECODER_H
#endif /* GUCEF_IMAGE_CBCBLOCKDECODER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H
#include "assetcookerOGRENEXT_CLinearLightmapCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLINEARLIGHTMAPCOOK_H ? */

#include "pluginglueOGRENEXT_COgreNextDecals.h"
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"

#include "TestOgreNextCookSupport.h"
#include "TestOgreNextSceneData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ASSETCOOKER::OGRENEXT::CLinearLightmapCook TPageCook;
typedef GUCEF::vector< Int32 > TIds;

const char* const DataCookerGroup = "assetcookerOGRENEXT_TestApp_DataCooker";
const char* const DataEngineGroup = "assetcookerOGRENEXT_TestApp_DataEngine";
const char* const DataImportGroup = "SceneFormatImporter";
const char* const LevelAsset = "levels/level.fbx";

/*-------------------------------------------------------------------------*/

/** Writes the intermediate of the scene and cooks it; the files are in work/<folder>/out */
bool
CookLevel( const CAssetScene& scene, const CORE::CString& folder, CCookSettings settings, CConversionReport& report )
{GUCEF_TRACE;

    return WriteCookTestAsset( scene, folder, LevelAsset, settings ) && CookTestAssets( "ogrenext", folder, "out", settings, report );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CookedPath( const CConversionReport& report, const CORE::CString& folder, const CORE::CString& suffix )
{GUCEF_TRACE;

    const CORE::CString root = "work/" + folder + "/out";
    const CORE::CString name = FindCookedFile( report, root, suffix );
    return name.IsNULLOrEmpty() ? CORE::CString::Empty : root + "/" + name;
}

/*-------------------------------------------------------------------------*/

bool
LoadExtras( const CConversionReport& report, const CORE::CString& folder, CORE::CDataNode& extras )
{GUCEF_TRACE;

    const CORE::CString path = CookedPath( report, folder, "level.scene.gucef.json" );
    return !path.IsNULLOrEmpty() && CCanonicalJson::Load( path, extras );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetSceneProperty( const CORE::CDataNode& extras, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CDataNode* userData = extras.FindChild( "userData" );
    return GUCEF_NULL != userData ? userData->GetAttributeValueOrChildValueByName( name ).AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
StoreBytes( const CORE::CString& vfsPath, const GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CORE::StripFilename( vfsPath ) );
    return vfs.StoreAsFile( vfsPath, buffer, 0, true );
}

/*-------------------------------------------------------------------------*/

/** A Radiance picture of grey texels; the values are powers of two, which the format keeps as they are */
bool
WriteGreyHdr( const CORE::CString& vfsPath, UInt32 width, UInt32 height, const Float32* values )
{GUCEF_TRACE;

    const CORE::CString header = "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y " + CORE::UInt32ToString( height ) + " +X " + CORE::UInt32ToString( width ) + "\n";
    GUCEF::vector< UInt8 > bytes( header.C_String(), header.C_String() + header.ByteSize() - 1 );
    for ( UInt32 t=0; t<width * height; ++t )
    {
        int exponent = 0;
        const Float32 mantissa = frexpf( values[ t ], &exponent );
        const UInt8 texel[ 4 ] = { (UInt8) ( mantissa * 256.0f ), (UInt8) ( mantissa * 256.0f ), (UInt8) ( mantissa * 256.0f ), (UInt8) ( exponent + 128 ) };
        bytes.insert( bytes.end(), texel, texel + 4 );
    }
    return StoreBytes( vfsPath, bytes );
}

/*-------------------------------------------------------------------------*/

/** A picture whose left half is red and whose right half is blue */
bool
WriteHalvesPicture( const CORE::CString& vfsPath, UInt32 size )
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > texels( size * size * 4 );
    for ( UInt32 t=0; t<size * size; ++t )
    {
        const bool isLeft = t % size < size / 2;
        texels[ t * 4 ] = isLeft ? 255 : 0;
        texels[ t * 4 + 1 ] = 0;
        texels[ t * 4 + 2 ] = isLeft ? 0 : 255;
        texels[ t * 4 + 3 ] = 255;
    }
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( CORE::StripFilename( vfsPath ) );
    return CTextureBaker::SavePng( vfsPath, IMAGE::CPixelMap( &texels[ 0 ], size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
}

/*-------------------------------------------------------------------------*/

Int32
AddSceneTexture( CAssetScene& scene, const CORE::CString& path, TTextureUsage usage )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.name = CORE::ExtractFilename( path );
    texture.sources.push_back( path );
    texture.usage = usage;
    scene.textures.push_back( texture );
    return (Int32) scene.textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
AddOp( CAssetMaterialGraph& graph, const char* op, const TIds& in, const char* attribute = GUCEF_NULL, const CORE::CVariant& value = CORE::CVariant() )
{GUCEF_TRACE;

    CORE::CDataNode attributes;
    if ( GUCEF_NULL != attribute )
        attributes.SetAttribute( attribute, value );
    GUCEF::vector< UInt32 > widths;
    for ( size_t i=0; i<in.size(); ++i )
        widths.push_back( graph.nodes[ in[ i ] ].width );
    const UInt32 width = CAssetMaterialGraph::WidthOf( op, widths, attributes );
    return 0 == width ? -1 : graph.AddNode( op, in, width, &attributes );
}

/*-------------------------------------------------------------------------*/

/** The base colour is the texture "albedo" at the UV set, the roughness the parameter "rough" */
CAssetMaterialGraph
MakeSurfaceGraph( const char* name, Int32 uvSet )
{GUCEF_TRACE;

    CAssetMaterialGraph graph;
    graph.name = name;
    graph.source = "unreal";
    graph.AddTexture( "albedo", "2d", true );
    const Float32 rough = 0.4f;
    graph.AddParameter( "rough", "float", &rough, 1 );
    TIds sampled;
    sampled.push_back( graph.AddTextureNode( "albedo" ) );
    sampled.push_back( AddOp( graph, "texCoord", TIds(), "set", uvSet ) );
    graph.outputs[ "baseColor" ] = AddOp( graph, "swizzle", TIds( 1, AddOp( graph, "sample2d", sampled ) ), "mask", "xyz" );
    graph.outputs[ "roughness" ] = graph.AddParameterNode( "rough" );
    return graph;
}

/*-------------------------------------------------------------------------*/

/** A material with a quad of its own on the mesh of the scene. The texture is that of the graph, -1 for none */
UInt32
AddGraphMaterial( CAssetScene& scene, const char* name, const CAssetMaterialGraph& graph, Int32 texture )
{GUCEF_TRACE;

    CAssetMaterial material;
    material.name = name;
    scene.materials.push_back( material );
    const UInt32 index = (UInt32) scene.materials.size() - 1;
    if ( scene.meshes.empty() )
    {
        CAssetMesh mesh;
        mesh.name = "Quad";
        scene.meshes.push_back( mesh );
        scene.nodes[ scene.AddNode( "Prop" ) ].mesh = 0;
    }
    CAssetSubMesh subMesh;
    const Float32 corners[ 4 ][ 2 ] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
    for ( UInt32 v=0; v<4; ++v )
    {
        subMesh.positions.push_back( corners[ v ][ 0 ] + (Float32) index ); subMesh.positions.push_back( corners[ v ][ 1 ] ); subMesh.positions.push_back( 0.0f );
        subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 1.0f );
        for ( UInt32 s=0; s<2; ++s )
        {
            subMesh.uvSets[ s ].push_back( corners[ v ][ 0 ] );
            subMesh.uvSets[ s ].push_back( corners[ v ][ 1 ] );
        }
    }
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    subMesh.indices.assign( indices, indices + 6 );
    subMesh.materialIndex = (Int32) index;
    scene.meshes[ 0 ].subMeshes.push_back( subMesh );
    scene.SetMaterialGraph( index, graph );
    if ( texture >= 0 )
    {
        CORE::CDataNode* list = scene.materials[ index ].extensions.FindChild( "GUCEF_material_graph" )->AddChild( "textureBindings", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", "albedo" );
        entry->SetAttribute( "texture", texture );
    }
    return index;
}

/*-------------------------------------------------------------------------*/

void
AddMove( CAssetScene& scene, const char* clipName, UInt32 node, Float32 length, Float32 height )
{GUCEF_TRACE;

    CAssetAnimation clip;
    clip.name = clipName;
    CAssetAnimationChannel move;
    move.targetNode = node;
    move.path = ANIMATIONPATH_TRANSLATION;
    const Float32 times[ 2 ] = { 0.0f, length };
    const MATH::TFloat32Vector3D& rest = scene.nodes[ node ].transform.position;
    const Float32 values[ 6 ] = { rest.x, rest.y, rest.z, rest.x, rest.y + height, rest.z };
    move.times.assign( times, times + 2 );
    move.values.assign( values, values + 6 );
    clip.channels.push_back( move );
    scene.animations.push_back( clip );
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
FindNodeBelow( Ogre::SceneNode* parent, const Ogre::String& name )
{GUCEF_TRACE;

    for ( size_t c=0; c<parent->numChildren(); ++c )
    {
        Ogre::SceneNode* child = static_cast< Ogre::SceneNode* >( parent->getChild( c ) );
        Ogre::SceneNode* found = child->getName() == name ? child : FindNodeBelow( child, name );
        if ( GUCEF_NULL != found )
            return found;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** A texel of a level and slice of an array file as OgreNext reads it */
Ogre::ColourValue
ReadArrayTexel( Ogre::Image2& image, UInt32 x, UInt32 y, UInt32 slice, UInt8 level )
{GUCEF_TRACE;

    return image.getData( level ).getColourAt( x, y, slice, image.getPixelFormat() );
}

/*-------------------------------------------------------------------------*/

/**
 *  The level: the node "Prop" at (1, 2, 3) that a clip of a sequence and a clip without one move, a volume for a virtual texture, a
 *  physical environment, and four decals: "Sign" with every kind, "Mark" that shows the right half of a texture, "Dent" with a
 *  normal alone and "Glow" that adds light. "Stain" multiplies, which OgreNext cannot
 */
void
BuildLevel( CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CString source = "work/level/src/";
    WriteTestPicture( source + "sign.png", 200, 100, 50, 128 );
    WriteTestPicture( source + "bump.png", 191, 128, 255, 255 );
    WriteHalvesPicture( source + "halves.png", 8 );
    const Int32 sign = AddSceneTexture( scene, source + "sign.png", TEXTUREUSAGE_COLOUR );
    const Int32 bump = AddSceneTexture( scene, source + "bump.png", TEXTUREUSAGE_NORMAL );
    const Int32 halves = AddSceneTexture( scene, source + "halves.png", TEXTUREUSAGE_COLOUR );

    const UInt32 root = scene.AddNode( "Level" );
    const UInt32 prop = scene.AddNode( "Prop", (Int32) root );
    scene.nodes[ prop ].transform.position = MATH::TFloat32Vector3D( 1.0f, 2.0f, 3.0f );
    AddMove( scene, "Rise", prop, 2.0f, 4.0f );
    AddMove( scene, "Idle", prop, 1.0f, 1.0f );
    CAssetSequence intro;
    intro.name = "Intro";
    intro.node = (Int32) root;
    intro.animation = 0;
    intro.end = 2.0f;
    scene.sequences.push_back( intro );

    const UInt32 volumeNode = scene.AddNode( "Ground", (Int32) root );
    CAssetRuntimeVirtualTextureVolume volume;
    volume.name = "Surface";
    volume.node = (Int32) volumeNode;
    volume.size[ 0 ] = 50.0f; volume.size[ 1 ] = 10.0f; volume.size[ 2 ] = 25.0f;
    volume.kind = CAssetRuntimeVirtualTextureVolume::KIND_SURFACE;
    volume.resolution = 1024;
    volume.mipCount = 3;
    volume.isCompressed = false;
    scene.runtimeVirtualTextureVolumes.push_back( volume );
    scene.environment.lightingUnits = "physical";
    scene.environment.hasAmbient = true;
    scene.environment.ambientColour[ 0 ] = 0.5f; scene.environment.ambientColour[ 1 ] = 0.25f; scene.environment.ambientColour[ 2 ] = 0.125f;

    static const char* const names[ 5 ] = { "Sign", "Mark", "Dent", "Glow", "Stain" };
    for ( UInt32 d=0; d<5; ++d )
    {
        CAssetMaterial material;
        material.name = names[ d ];
        material.domain = CAssetMaterial::DOMAIN_DECAL;
        material.alphaMode = ALPHAMODE_BLEND;
        material.metallicFactor = 0.0f;
        material.roughnessFactor = 0.25f;
        CAssetDecal decal;
        decal.name = names[ d ];
        decal.material = (Int32) d;
        decal.sortOrder = (Int32) d * 10;
        if ( 0 == d || 4 == d )
            material.baseColorTexture = CAssetTextureReference( sign );
        if ( 1 == d )
        {
            material.baseColorTexture = CAssetTextureReference( halves );
            decal.uvScale[ 0 ] = decal.uvOffset[ 0 ] = 0.5f;
        }
        if ( 0 == d || 2 == d )
            material.normalTexture = CAssetTextureReference( bump );
        if ( 0 == d )
        {
            decal.size[ 0 ] = 2.0f; decal.size[ 1 ] = 1.0f; decal.size[ 2 ] = 3.0f;
            decal.offset[ 0 ] = 0.5f; decal.offset[ 2 ] = 1.0f;
            decal.opacity = 0.5f;
            decal.drawDistance = 40.0f;
            decal.startAngleFade = 60.0f;
            decal.endAngleFade = 90.0f;
        }
        if ( 2 == d )
        {
            decal.affects = CAssetDecal::AFFECTS_NORMAL;
            decal.opacity = 0.5f;
        }
        if ( 3 == d )
        {
            material.decalBlend = CAssetMaterial::DECALBLEND_EMISSIVE;
            material.emissiveFactor[ 0 ] = 1.0f;
            material.emissiveStrength = 8.0f;
        }
        if ( 4 == d )
            material.decalBlend = CAssetMaterial::DECALBLEND_STAIN;
        scene.materials.push_back( material );
        scene.decals.push_back( decal );
        scene.nodes[ scene.AddNode( names[ d ], (Int32) root ) ].decal = (Int32) d;
    }
}

/*-------------------------------------------------------------------------*/

/** The arrays of the decals, as OgreNext reads them */
void
CheckDecalArrays( const CConversionReport& report )
{GUCEF_TRACE;

    Ogre::Image2 colours, normals, emission;
    colours.load( FindCookedFile( report, "work/level/out", "decalcolours.oitd" ).STL_String(), DataImportGroup );
    normals.load( FindCookedFile( report, "work/level/out", "decalnormals.oitd" ).STL_String(), DataImportGroup );
    emission.load( FindCookedFile( report, "work/level/out", "decalemission.oitd" ).STL_String(), DataImportGroup );
    ASSERT_TRUE( Ogre::TextureTypes::Type2DArray == colours.getTextureType() && Ogre::PFG_RGBA8_UNORM_SRGB == colours.getPixelFormat() && 8 == colours.getWidth() && 8 == colours.getHeight() && 4 == colours.getNumMipmaps() );
    // the dent and the glow share the slice without a colour, the sign and the glow that without a normal or emission of their own
    ASSERT_TRUE( 4 == colours.getNumSlices() && 3 == normals.getNumSlices() && 2 == emission.getNumSlices() );
    ASSERT_TRUE( Ogre::PFG_RG8_SNORM == normals.getPixelFormat() && Ogre::TextureTypes::Type2DArray == normals.getTextureType() );
    ASSERT_TRUE( Ogre::PFG_RGBA16_FLOAT == emission.getPixelFormat() || Ogre::PFG_R11G11B10_FLOAT == emission.getPixelFormat() );

    // the decals are in the order of the scene: sign, mark, dent, glow. The alpha is that of the texture times the opacity, on every level
    for ( UInt8 level=0; level<4; ++level )
    {
        const Ogre::ColourValue colour = ReadArrayTexel( colours, 0, 0, 0, level );
        ASSERT_TRUE( IsNearValue( colour.a, 64.0f / 255.0f, 0.006f ) );
    }
    const Ogre::uint8* texel = reinterpret_cast< const Ogre::uint8* >( colours.getData( 0 ).at( 3, 3, 0 ) );
    ASSERT_TRUE( 200 == texel[ 0 ] && 100 == texel[ 1 ] && 50 == texel[ 2 ] );
    // the texels at the edge take part of the texel beside the part that is shown
    for ( UInt32 x=1; x<7; ++x )
    {
        texel = reinterpret_cast< const Ogre::uint8* >( colours.getData( 0 ).at( x, 5, 1 ) );
        ASSERT_TRUE( 0 == texel[ 0 ] && 255 == texel[ 2 ] && 255 == texel[ 3 ] );
    }
    texel = reinterpret_cast< const Ogre::uint8* >( colours.getData( 0 ).at( 0, 0, 2 ) );
    ASSERT_TRUE( 0 == texel[ 3 ] );

    // the normal of the sign as the texture has it, that of the dent with its opacity in it
    const Ogre::int8* normal = reinterpret_cast< const Ogre::int8* >( normals.getData( 0 ).at( 0, 0, 0 ) );
    const Int32 strong = normal[ 0 ];
    ASSERT_TRUE( strong >= 62 && strong <= 65 && normal[ 1 ] >= -1 && normal[ 1 ] <= 1 );
    normal = reinterpret_cast< const Ogre::int8* >( normals.getData( 0 ).at( 0, 0, 2 ) );
    ASSERT_TRUE( normal[ 0 ] >= 31 && normal[ 0 ] <= 33 );
    normal = reinterpret_cast< const Ogre::int8* >( normals.getData( 0 ).at( 0, 0, 1 ) );
    ASSERT_TRUE( 0 == normal[ 0 ] && 0 == normal[ 1 ] );

    const Ogre::ColourValue glow = ReadArrayTexel( emission, 0, 0, 1, 0 );
    ASSERT_TRUE( IsNearValue( glow.r, 8.0f, 0.01f ) && 0.0f == glow.g && 0.0f == ReadArrayTexel( emission, 0, 0, 0, 0 ).r );
}

/*-------------------------------------------------------------------------*/

void
CheckDecal( Ogre::SceneNode* root, const char* name, UInt32 order, UInt32 colour, UInt32 normal, UInt32 emission, bool ignoresAlpha )
{GUCEF_TRACE;

    Ogre::SceneNode* node = FindNodeBelow( root, Ogre::String( name ) + ".decal" );
    Ogre::Decal* decal = GUCEF_NULL != node && 1 == node->numAttachedObjects() ? dynamic_cast< Ogre::Decal* >( node->getAttachedObject( 0 ) ) : GUCEF_NULL;
    ASSERT_TRUE( GUCEF_NULL != decal );
    if ( GUCEF_NULL == decal )
        return;
    ASSERT_TRUE( order == decal->getRenderQueueGroup() && colour == decal->mDiffuseIdx && normal == decal->mNormalMapIdx && emission == decal->mEmissiveIdx );
    ASSERT_TRUE( ignoresAlpha == ( 0 != ( decal->mIgnoreDiffuseAlpha & 1 ) ) && IsNearValue( decal->getRoughness(), 0.25f ) && 0.0f == decal->getMetalness() );
    ASSERT_TRUE( GUCEF_NULL != decal->getDiffuseTexture() && GUCEF_NULL != decal->getNormalTexture() && GUCEF_NULL != decal->getEmissiveTexture() );
}

/*-------------------------------------------------------------------------*/

/** The scene with its document: the decals, the node clips, and all of it gone after Clear() */
void
CheckLevel( const CConversionReport& report )
{GUCEF_TRACE;

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( "work/level/out", "GucefVFS", DataImportGroup, true );
    groups.initialiseResourceGroup( DataImportGroup, false );
    CheckDecalArrays( report );

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
    Ogre::SceneNode* root = sceneManager->getRootSceneNode();
    const CORE::CString sceneName = FindCookedFile( report, "work/level/out", "level.scene.json" );
    const CORE::CString text = ReadTestText( "work/level/out/" + sceneName );
    Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), sceneManager, Ogre::BLANKSTRING );
    importer.importScene( sceneName.STL_String(), text.C_String(), (Ogre::uint32) ( Ogre::SceneFlags::SceneNodes | Ogre::SceneFlags::Items | Ogre::SceneFlags::Lights | Ogre::SceneFlags::Decals ) );
    ASSERT_TRUE( GUCEF_NULL != sceneManager->getDecalsDiffuse() && GUCEF_NULL != sceneManager->getDecalsNormals() && GUCEF_NULL != sceneManager->getDecalsEmissive() );
    if ( GUCEF_NULL != sceneManager->getDecalsDiffuse() )
    {
        sceneManager->getDecalsDiffuse()->waitForData();
        ASSERT_TRUE( 4 == sceneManager->getDecalsDiffuse()->getNumSlices() && Ogre::TextureTypes::Type2DArray == sceneManager->getDecalsDiffuse()->getTextureType() );
    }

    // the PBS divides an ambient light of one colour by pi
    const Ogre::ColourValue ambient = sceneManager->getAmbientLightUpperHemisphere() / Ogre::Math::PI;
    ASSERT_TRUE( sceneManager->getAmbientLightUpperHemisphere() == sceneManager->getAmbientLightLowerHemisphere() );
    ASSERT_TRUE( IsNearValue( ambient.r, 0.5f ) && IsNearValue( ambient.g, 0.25f ) && IsNearValue( ambient.b, 0.125f ) );

    PLUGINGLUE::OGRENEXT::COgreNextSceneExtras extras;
    ASSERT_TRUE( extras.Load( sceneName, DataImportGroup, DataImportGroup ) );
    extras.Apply( *sceneManager, *root, GUCEF_NULL, GUCEF_NULL );
    ASSERT_TRUE( extras.GetProblems().empty() );
    CheckDecal( root, "Sign", 0, 0, 0, 0, false );
    CheckDecal( root, "Mark", 1, 1, 1, 0, false );
    CheckDecal( root, "Dent", 2, 2, 2, 0, true );
    CheckDecal( root, "Glow", 3, 2, 1, 1, true );
    CheckDecal( root, "Stain", 4, 3, 1, 0, false );

    // the settings that the runtime has for them
    const char* const names[ 5 ] = { "Sign", "Mark", "Dent", "Glow", "Stain" };
    const UInt32 changes[ 5 ] = { 15, 13, 2, 32, 1 };
    PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs* hlms = PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    ASSERT_TRUE( GUCEF_NULL != hlms && 5 == hlms->GetDecals().GetCount() );
    for ( UInt32 d=0; GUCEF_NULL != hlms && d<5; ++d )
    {
        Ogre::SceneNode* node = FindNodeBelow( root, Ogre::String( names[ d ] ) + ".decal" );
        const PLUGINGLUE::OGRENEXT::COgreNextDecals::CSettings* settings = GUCEF_NULL != node ? hlms->GetDecals().Get( *static_cast< Ogre::Decal* >( node->getAttachedObject( 0 ) ) ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != settings );
        if ( GUCEF_NULL == settings )
            continue;
        ASSERT_TRUE( (Int32) d * 10 == settings->sortOrder && changes[ d ] == settings->affects && ( 4 == d ) == settings->multiplies && !settings->affectsTransparent && 1.0f == settings->opacity );
        ASSERT_TRUE( 0 == d ? 60.0f == settings->startAngle && 90.0f == settings->endAngle && 40.0f == settings->drawDistance && IsNearValue( settings->fadeScale, 0.9f ) : 180.0f == settings->startAngle );
    }

    // the box of the sign: it shines down the -Z axis of its node, the texture runs along X and down Y
    Ogre::SceneNode* sign = FindNodeBelow( root, "Sign.decal" );
    ASSERT_TRUE( GUCEF_NULL != sign );
    if ( GUCEF_NULL != sign )
    {
        ASSERT_TRUE( sign->getPosition().positionEquals( Ogre::Vector3( 0.5f, 0.0f, -1.0f ), 1.0e-4f ) && sign->getScale().positionEquals( Ogre::Vector3( 2.0f, 3.0f, 1.0f ), 1.0e-4f ) );
        ASSERT_TRUE( ( sign->getOrientation() * Ogre::Vector3::UNIT_Y ).positionEquals( Ogre::Vector3::UNIT_Z, 1.0e-4f ) );
        ASSERT_TRUE( ( sign->getOrientation() * Ogre::Vector3::UNIT_X ).positionEquals( Ogre::Vector3::UNIT_X, 1.0e-4f ) );
        ASSERT_TRUE( ( sign->getOrientation() * Ogre::Vector3::UNIT_Z ).positionEquals( Ogre::Vector3::NEGATIVE_UNIT_Y, 1.0e-4f ) );
        ASSERT_TRUE( 40.0f == sign->getAttachedObject( 0 )->getRenderingDistance() );
    }

    // the clips: the sequence names the state that the loader made, which moves the node from its place at rest
    SFX::CLevelSequenceDefinition sequence;
    CORE::CString problem;
    ASSERT_TRUE( SFX::CLevelSequenceDefinition::Load( CookedPath( report, "level", ".Intro.gupseq.json" ), sequence, problem ) );
    ASSERT_TRUE( 1 == sequence.animations.size() && "level/Rise/Prop" == sequence.animations[ 0 ] );
    ASSERT_TRUE( 2 == extras.GetAnimationNames().size() && sceneManager->hasAnimationState( "level/Rise/Prop" ) && sceneManager->hasAnimationState( "Idle/Prop" ) );
    Ogre::SceneNode* prop = FindNodeBelow( root, "Prop" );
    ASSERT_TRUE( GUCEF_NULL != prop );
    if ( GUCEF_NULL != prop && sceneManager->hasAnimationState( "level/Rise/Prop" ) )
    {
        Ogre::v1::AnimationState* state = sceneManager->getAnimationState( "level/Rise/Prop" );
        ASSERT_TRUE( !state->getEnabled() && IsNearValue( state->getLength(), 2.0f ) );
        state->setEnabled( true );
        state->setTimePosition( 1.0f );
        sceneManager->_applySceneAnimations();
        ASSERT_TRUE( prop->getPosition().positionEquals( Ogre::Vector3( 1.0f, 4.0f, 3.0f ), 1.0e-3f ) );
        state->setTimePosition( 1.5f );
        sceneManager->_applySceneAnimations();
        ASSERT_TRUE( prop->getPosition().positionEquals( Ogre::Vector3( 1.0f, 5.0f, 3.0f ), 1.0e-3f ) );
    }
    extras.Clear();
    ASSERT_TRUE( GUCEF_NULL != hlms && 0 == hlms->GetDecals().GetCount() );
    ASSERT_TRUE( !sceneManager->hasAnimation( "level/Rise/Prop" ) && !sceneManager->hasAnimationState( "Idle/Prop" ) && extras.GetAnimationNames().empty() );
    sceneManager->clearScene( true );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    groups.destroyResourceGroup( DataImportGroup );
}

/*-------------------------------------------------------------------------*/

/** Adds a material with the graph and a decal of it on a node of its own */
UInt32
AddGraphDecal( CAssetScene& scene, const char* name, const CAssetMaterialGraph& graph )
{GUCEF_TRACE;

    CAssetMaterial material;
    material.name = name;
    material.domain = CAssetMaterial::DOMAIN_DECAL;
    material.alphaMode = ALPHAMODE_BLEND;
    material.baseColorFactor[ 0 ] = 1.0f;
    material.baseColorFactor[ 1 ] = material.baseColorFactor[ 2 ] = 0.0f;
    material.metallicFactor = 0.0f;
    material.roughnessFactor = 0.25f;
    scene.materials.push_back( material );
    const UInt32 index = (UInt32) scene.materials.size() - 1;
    scene.SetMaterialGraph( index, graph );
    CAssetDecal decal;
    decal.name = name;
    decal.material = (Int32) index;
    decal.sortOrder = (Int32) scene.decals.size();
    scene.decals.push_back( decal );
    const UInt32 node = scene.AddNode( name, 0 );
    scene.nodes[ node ].decal = (Int32) scene.decals.size() - 1;
    return node;
}

/*-------------------------------------------------------------------------*/

Int32
AddVector( CAssetMaterialGraph& graph, Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    const Float32 values[ 3 ] = { x, y, z };
    return graph.AddConstant( values, 3 );
}

/*-------------------------------------------------------------------------*/

/** The byte of a value of linear light in a picture with the sRGB curve */
Int32
SrgbOf( Float32 linear )
{GUCEF_TRACE;

    return (Int32) ( ( linear <= 0.0031308f ? linear * 12.92f : 1.055f * powf( linear, 1.0f / 2.4f ) - 0.055f ) * 255.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

bool
HasColour( const Ogre::Image2& colours, UInt32 x, UInt32 y, UInt32 slice, Float32 r, Float32 g, Float32 b, Float32 opacity )
{GUCEF_TRACE;

    const Ogre::uint8* texel = reinterpret_cast< const Ogre::uint8* >( colours.getData( 0 ).at( x, y, slice ) );
    const Int32 expected[ 4 ] = { SrgbOf( r ), SrgbOf( g ), SrgbOf( b ), (Int32) ( opacity * 255.0f + 0.5f ) };
    bool isSame = true;
    for ( UInt32 c=0; c<4; ++c )
        isSame = isSame && abs( (Int32) texel[ c ] - expected[ c ] ) <= 1;
    if ( !isSame )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Decal graphs: slice " << slice << " at " << x << ", " << y << " is " << (UInt32) texel[ 0 ] << " " << (UInt32) texel[ 1 ] << " " << (UInt32) texel[ 2 ] << " " <<
                         (UInt32) texel[ 3 ] << " and not " << expected[ 0 ] << " " << expected[ 1 ] << " " << expected[ 2 ] << " " << expected[ 3 ] );
    return isSame;
}

/*-------------------------------------------------------------------------*/

/**
 *  "Paint" has a colour of its UV coordinates and a parameter, a normal, light, a roughness and an opacity; "Here" shows its place and is on two nodes, which have a slice each; "Lost" has code
 *  that is no graph. The mesh has a material of the decal domain with a graph too
 */
void
BuildDecalGraphs( CAssetScene& scene )
{GUCEF_TRACE;

    scene.AddNode( "Level" );
    CAssetMaterialGraph paint;
    paint.name = "Paint";
    paint.domain = "decal";
    paint.blend = "translucent";
    const Float32 tint[ 3 ] = { 1.0f, 1.0f, 1.0f };
    paint.AddParameter( "tint", "float3", tint, 3 );
    const Int32 uv = AddOp( paint, "texCoord", TIds() );
    TIds in( 1, AddOp( paint, "swizzle", TIds( 1, uv ), "mask", "xy" ) );
    const Float32 one = 1.0f, half = 0.5f;
    in.push_back( paint.AddConstant( &one, 1 ) );
    const Int32 square = AddOp( paint, "append", in );
    in[ 0 ] = square;
    in[ 1 ] = paint.AddParameterNode( "tint" );
    paint.outputs[ "baseColor" ] = AddOp( paint, "mul", in );
    paint.outputs[ "opacity" ] = paint.AddConstant( &half, 1 );
    paint.outputs[ "roughness" ] = AddOp( paint, "swizzle", TIds( 1, uv ), "mask", "x" );
    paint.outputs[ "metallic" ] = paint.AddConstant( &one, 1 );
    paint.outputs[ "normal" ] = AddVector( paint, 0.6f, 0.0f, 0.8f );
    paint.outputs[ "emissive" ] = AddVector( paint, 4.0f, 2.0f, 0.0f );
    AddGraphDecal( scene, "Paint", paint );
    CORE::CDataNode* parameters = scene.materials[ 0 ].extensions.FindChild( "GUCEF_material_graph" )->AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode::TVariantVector given( 3, CORE::CVariant( 0.5f ) );
    given[ 2 ] = CORE::CVariant( 0.25f );
    parameters->SetValuesOfChildByName( "tint", given );
    scene.decals[ 0 ].uvScale[ 0 ] = scene.decals[ 0 ].uvOffset[ 0 ] = 0.5f;
    scene.decals[ 0 ].affects |= CAssetDecal::AFFECTS_EMISSIVE;

    CAssetMaterialGraph here;
    here.name = "Here";
    here.domain = "decal";
    here.outputs[ "baseColor" ] = AddOp( here, "decalPosition", TIds() );
    scene.nodes[ AddGraphDecal( scene, "Here", here ) ].transform.position = MATH::TFloat32Vector3D( 0.25f, 0.5f, 0.75f );
    const UInt32 again = scene.AddNode( "HereToo", 0 );
    scene.nodes[ again ].decal = 1;
    scene.nodes[ again ].transform.position = MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.5f );

    CAssetMaterialGraph lost;
    lost.name = "Lost";
    lost.domain = "decal";
    CORE::CDataNode code;
    code.SetAttribute( "code", CORE::CString( "for ( int i=0; i<4; ++i ) {} return 1;" ) );
    code.SetAttribute( "outputWidth", (UInt32) 3 );
    lost.outputs[ "baseColor" ] = lost.AddNode( "custom", TIds(), 3, &code );
    AddGraphDecal( scene, "Lost", lost );

    // on a mesh it is a surface
    CAssetMaterialGraph sticker;
    sticker.name = "Sticker";
    sticker.domain = "decal";
    sticker.blend = "translucent";
    sticker.outputs[ "baseColor" ] = AddVector( sticker, 0.5f, 0.25f, 1.0f );
    scene.materials[ AddGraphMaterial( scene, "Sticker", sticker, -1 ) ].domain = CAssetMaterial::DOMAIN_DECAL;
}

/*-------------------------------------------------------------------------*/

void
CheckDecalGraphs( const CConversionReport& report )
{GUCEF_TRACE;

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( "work/decalgraphs/out", "GucefVFS", DataImportGroup, true );
    groups.initialiseResourceGroup( DataImportGroup, false );
    Ogre::Image2 colours, normals, emission;
    colours.load( FindCookedFile( report, "work/decalgraphs/out", "decalcolours.oitd" ).STL_String(), DataImportGroup );
    normals.load( FindCookedFile( report, "work/decalgraphs/out", "decalnormals.oitd" ).STL_String(), DataImportGroup );
    emission.load( FindCookedFile( report, "work/decalgraphs/out", "decalemission.oitd" ).STL_String(), DataImportGroup );
    const UInt32 size = colours.getWidth();
    ASSERT_TRUE( 256 == size && 4 == colours.getNumSlices() );
    // the coordinates of the paint run from 0.5 to 1, and v runs down
    const UInt32 places[ 3 ][ 2 ] = { { 0, 0 }, { 200, 30 }, { 100, 255 } };
    for ( UInt32 p=0; p<3 && 256 == size; ++p )
    {
        const Float32 u = 0.5f + 0.5f * ( places[ p ][ 0 ] + 0.5f ) / size, v = ( places[ p ][ 1 ] + 0.5f ) / size;
        ASSERT_TRUE( HasColour( colours, places[ p ][ 0 ], places[ p ][ 1 ], 0, 0.5f * u, 0.5f * v, 0.25f, 0.5f ) );
        ASSERT_TRUE( HasColour( colours, places[ p ][ 0 ], places[ p ][ 1 ], 1, 0.25f, 0.5f, 0.75f, 1.0f ) );
        ASSERT_TRUE( HasColour( colours, places[ p ][ 0 ], places[ p ][ 1 ], 2, 0.0f, 1.0f, 0.5f, 1.0f ) );
        ASSERT_TRUE( HasColour( colours, places[ p ][ 0 ], places[ p ][ 1 ], 3, 1.0f, 0.0f, 0.0f, 1.0f ) );
    }
    const Ogre::int8* normal = reinterpret_cast< const Ogre::int8* >( normals.getData( 0 ).at( 9, 9, 0 ) );
    ASSERT_TRUE( normal[ 0 ] >= 75 && normal[ 0 ] <= 77 && 0 == normal[ 1 ] );
    const Ogre::ColourValue light = ReadArrayTexel( emission, 9, 9, 0, 0 );
    ASSERT_TRUE( IsNearValue( light.r, 4.0f, 0.01f ) && IsNearValue( light.g, 2.0f, 0.01f ) && 0.0f == light.b );
    groups.destroyResourceGroup( DataImportGroup );
}

/*-------------------------------------------------------------------------*/

Float32
HalfOf( const IMAGE::CDdsFile& dds, UInt32 x, UInt32 y )
{GUCEF_TRACE;

    const UInt16* texels = static_cast< const UInt16* >( static_cast< const void* >( dds.GetLevelData( 0, 0 ) ) );
    return GUCEF_NULL == texels ? -1.0f : MATH::CFloat16::FromBits( texels[ ( y * dds.GetWidth() + x ) * 4 ] ).ToFloat32();
}

/*-------------------------------------------------------------------------*/

bool
LoadDds( const CORE::CString& vfsPath, IMAGE::CDdsFile& dds )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return false;
    CORE::CDynamicBufferAccess access( &bytes, false );
    return dds.Load( access );
}

/*-------------------------------------------------------------------------*/

/** Two pages of linear light of different sizes with a binding each, and the distance fields of the shadows of a lamp */
void
BuildBakedLevel( CAssetScene& scene )
{GUCEF_TRACE;

    const Float32 first[ 8 ] = { 1.0f, 2.0f, 4.0f, 8.0f, 0.5f, 0.25f, 16.0f, 32.0f };
    const Float32 second[ 4 ] = { 2.0f, 4.0f, 8.0f, 16.0f };
    WriteGreyHdr( "work/baked/src/light0.hdr", 4, 2, first );
    WriteGreyHdr( "work/baked/src/light1.hdr", 2, 2, second );
    WriteTestPicture( "work/baked/src/shadow.png", 153, 0, 255, 128 );
    WriteTestPicture( "work/baked/src/sky.png", 50, 100, 200, 150 );
    WriteTestPicture( "work/baked/src/occlusion.png", 90, 255, 255, 255 );
    const UInt32 root = scene.AddNode( "Level" );
    scene.AddNode( "Wall", (Int32) root );
    scene.AddNode( "Floor", (Int32) root );
    const UInt32 lamp = scene.AddNode( "Lamp", (Int32) root );
    CAssetLight light;
    light.name = "Lamp";
    light.type = LIGHTTYPE_POINT;
    light.range = 10.0f;
    light.bakeMode = CAssetLight::BAKEMODE_MIXED;
    light.shadowChannel = 0;
    scene.lights.push_back( light );
    scene.nodes[ lamp ].light = 0;

    CAssetBakedLighting& baked = scene.bakedLighting;
    baked.source = "unity";
    static const char* const files[ 3 ] = { "work/baked/src/light0.hdr", "work/baked/src/light1.hdr", "work/baked/src/shadow.png" };
    for ( UInt32 p=0; p<3; ++p )
    {
        CAssetLightmapPage page;
        page.encoding = p < 2 ? CAssetLightmapPage::ENCODING_LINEAR : CAssetLightmapPage::ENCODING_SHADOW_DISTANCE_FIELD;
        page.file = files[ p ];
        if ( 1 == p )
        {
            page.skyOcclusionFile = "work/baked/src/sky.png";
            page.aoMaskFile = "work/baked/src/occlusion.png";
        }
        baked.pages.push_back( page );
    }
    for ( UInt32 b=0; b<2; ++b )
    {
        CAssetLightmapBinding binding;
        binding.node = (Int32) b + 1;
        binding.page = (Int32) b;
        binding.uvSet = 1;
        binding.scaleBias[ 0 ] = 0.5f; binding.scaleBias[ 1 ] = 1.0f; binding.scaleBias[ 2 ] = 0.5f; binding.scaleBias[ 3 ] = 0.0f;
        if ( 0 == b )
        {
            binding.shadowPage = 2;
            binding.shadowScaleBias[ 0 ] = binding.shadowScaleBias[ 1 ] = 1.0f;
            binding.shadowChannelLight[ 0 ] = 0;
            for ( UInt32 c=0; c<4; ++c )
                binding.invPenumbraSize[ c ] = 2.0f;
        }
        baked.bindings.push_back( binding );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextSceneDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.SceneData" );

    GUCEF_TESTFW_TESTCASE( "Lightmaps: the coefficients of both qualities of Unreal become the light and its direction" )
    try
    {
        MATERIAL::CBakedLightingDefinition::CBinding binding;
        for ( UInt32 s=0; s<4; ++s )
            for ( UInt32 c=0; c<4; ++c )
            {
                binding.coefficientScale[ s ][ c ] = 1.0f;
                binding.coefficientAdd[ s ][ c ] = 0.0f;
            }
        // the harmonics are y, z, x and the constant: here 0, 1, 0 and 1
        const Float32 add[ 4 ] = { -1.0f, -1.0f, -1.0f, 0.0f };
        for ( UInt32 c=0; c<4; ++c )
        {
            binding.coefficientScale[ 1 ][ c ] = binding.coefficientScale[ 3 ][ c ] = 2.0f;
            binding.coefficientAdd[ 1 ][ c ] = binding.coefficientAdd[ 3 ][ c ] = add[ c ];
            binding.coefficientScale[ 2 ][ c ] = 8.0f;
            binding.coefficientAdd[ 2 ][ c ] = -4.0f;
        }
        const Float32 first[ 4 ] = { 1.0f, 0.5f, 0.0f, 0.5f };
        const Float32 second[ 4 ] = { 0.5f, 1.0f, 0.5f, 0.5f };
        Float32 light[ 3 ], direction[ 3 ];
        TPageCook::DecodeUnreal( binding, true, first, second, light, direction );
        const Float32 luminance = 1.4142136f - 0.01858136f;
        ASSERT_TRUE( IsNearValue( light[ 0 ], 2.0f * luminance, 1.0e-3f ) && IsNearValue( light[ 1 ], 0.5f * luminance, 1.0e-3f ) && 0.0f == light[ 2 ] );
        ASSERT_TRUE( IsNearValue( direction[ 0 ], 0.0f ) && IsNearValue( direction[ 1 ], 0.0f ) && IsNearValue( direction[ 2 ], 0.5f ) );
        TPageCook::DecodeUnreal( binding, false, first, second, light, direction );
        ASSERT_TRUE( IsNearValue( light[ 0 ], 2.0f * ( 16.0f - 0.00390625f ), 1.0e-3f ) && IsNearValue( light[ 1 ], 2.0f * ( 1.0f - 0.00390625f ), 1.0e-3f ) && IsNearValue( light[ 2 ], 2.0f * ( 0.0625f - 0.00390625f ), 1.0e-3f ) );
        ASSERT_TRUE( IsNearValue( direction[ 2 ], 0.5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Set up: the cooker of the scene data tests" )
    ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRENEXT", DataCookerGroup ) );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Lightmaps: the pages of a scene are linear light of one size, the bindings follow, and distance fields are masks" )
    try
    {
        CAssetScene scene;
        BuildBakedLevel( scene );
        CConversionReport report;
        ASSERT_TRUE( CookLevel( scene, "baked", CCookSettings(), report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        CORE::CDataNode extras;
        ASSERT_TRUE( LoadExtras( report, "baked", extras ) );
        const CORE::CString file = FindCookedFile( report, "work/baked/out", ".gupbake.json" );
        ASSERT_TRUE( !file.IsNULLOrEmpty() && file == GetSceneProperty( extras, "sceneBakedLighting" ) );
        MATERIAL::CBakedLightingDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( MATERIAL::CBakedLightingDefinition::Load( "work/baked/out/" + file, definition, problem ) );
        ASSERT_TRUE( 3 == definition.pages.size() && 2 == definition.bindings.size() );
        if ( 3 == definition.pages.size() && 2 == definition.bindings.size() )
        {
            IMAGE::CDdsFile pages[ 3 ];
            for ( UInt32 p=0; p<3; ++p )
                ASSERT_TRUE( LoadDds( "work/baked/out/" + definition.pages[ p ].texture, pages[ p ] ) );
            ASSERT_TRUE( MATERIAL::CBakedLightingDefinition::LIGHTMAPENCODING_LINEAR == definition.pages[ 0 ].encoding && MATERIAL::CBakedLightingDefinition::LIGHTMAPENCODING_SHADOWMASK == definition.pages[ 2 ].encoding );
            for ( UInt32 p=0; p<2; ++p )
                ASSERT_TRUE( 4 == pages[ p ].GetWidth() && 2 == pages[ p ].GetHeight() && pages[ p ].GetFormat() == pages[ 0 ].GetFormat() && 4 == definition.pages[ p ].width );
            if ( IMAGE::CDdsFile::FORMAT_RGBA16F == pages[ 0 ].GetFormat() )
            {
                // the smaller page keeps its texels, the rest repeats its edge
                ASSERT_TRUE( 1.0f == HalfOf( pages[ 0 ], 0, 0 ) && 32.0f == HalfOf( pages[ 0 ], 3, 1 ) );
                ASSERT_TRUE( 2.0f == HalfOf( pages[ 1 ], 0, 0 ) && 16.0f == HalfOf( pages[ 1 ], 1, 1 ) && 16.0f == HalfOf( pages[ 1 ], 3, 1 ) );
            }
            ASSERT_TRUE( 0.5f == definition.bindings[ 0 ].scaleBias[ 0 ] && 0.5f == definition.bindings[ 0 ].scaleBias[ 2 ] );
            ASSERT_TRUE( 0.25f == definition.bindings[ 1 ].scaleBias[ 0 ] && 0.25f == definition.bindings[ 1 ].scaleBias[ 2 ] && 1.0f == definition.bindings[ 1 ].scaleBias[ 1 ] );
            // ( 153 / 255 - 0.5 ) * 2 + 0.5
            const UInt8* mask = static_cast< const UInt8* >( static_cast< const void* >( pages[ 2 ].GetLevelData( 0, 0 ) ) );
            ASSERT_TRUE( GUCEF_NULL != mask && mask[ 0 ] >= 177 && mask[ 0 ] <= 180 && 0 == mask[ 1 ] && 255 == mask[ 2 ] );
            ASSERT_TRUE( "Lamp" == definition.bindings[ 0 ].channelLights[ 0 ] );
            // the maps beside the light have its size and keep their values
            ASSERT_TRUE( definition.pages[ 0 ].skyOcclusion.IsNULLOrEmpty() && definition.pages[ 0 ].aoMask.IsNULLOrEmpty() );
            const CORE::CString maps[ 2 ] = { definition.pages[ 1 ].skyOcclusion, definition.pages[ 1 ].aoMask };
            const UInt8 values[ 2 ][ 4 ] = { { 50, 100, 200, 150 }, { 90, 255, 255, 255 } };
            for ( UInt32 m=0; m<2; ++m )
            {
                IMAGE::CDdsFile map;
                ASSERT_TRUE( !maps[ m ].IsNULLOrEmpty() && LoadDds( "work/baked/out/" + maps[ m ], map ) );
                ASSERT_TRUE( IMAGE::CDdsFile::FORMAT_RGBA8 == map.GetFormat() && 4 == map.GetWidth() && 2 == map.GetHeight() );
                const UInt8* texels = static_cast< const UInt8* >( static_cast< const void* >( map.GetLevelData( 0, 0 ) ) );
                for ( UInt32 t=0; GUCEF_NULL != texels && t<8; ++t )
                    for ( UInt32 c=0; c<4; ++c )
                        ASSERT_TRUE( values[ m ][ c ] == texels[ t * 4 + c ] );
            }
            ASSERT_TRUE( !ReportHasItem( report, REPORTITEM_SKIPPED, "occlusion" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Lightmaps: with the compressor of BC6H the pages are blocks, whole ones, and the bindings keep to the texels" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "imgcompresspluginBC7ENC", "assetcookerOGRENEXT_TestApp_LightBlocks" ) );
        CAssetScene scene;
        BuildBakedLevel( scene );
        CConversionReport report;
        ASSERT_TRUE( CookLevel( scene, "baked", CCookSettings(), report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        MATERIAL::CBakedLightingDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( MATERIAL::CBakedLightingDefinition::Load( "work/baked/out/" + FindCookedFile( report, "work/baked/out", ".gupbake.json" ), definition, problem ) );
        ASSERT_TRUE( 3 == definition.pages.size() && 2 == definition.bindings.size() );
        const Float32 expected[ 2 ][ 8 ] = { { 1.0f, 2.0f, 4.0f, 8.0f, 0.5f, 0.25f, 16.0f, 32.0f }, { 2.0f, 4.0f, 4.0f, 4.0f, 8.0f, 16.0f, 16.0f, 16.0f } };
        for ( UInt32 p=0; p<2 && 3 == definition.pages.size(); ++p )
        {
            IMAGE::CDdsFile page;
            ASSERT_TRUE( LoadDds( "work/baked/out/" + definition.pages[ p ].texture, page ) );
            ASSERT_TRUE( IMAGE::CDdsFile::FORMAT_BC6H == page.GetFormat() && 4 == page.GetWidth() && 4 == page.GetHeight() );
            if ( IMAGE::CDdsFile::FORMAT_BC6H != page.GetFormat() )
                continue;
            Float32 texels[ 64 ];
            IMAGE::CBcBlockDecoder::DecodeBc6h( page.GetLevelData( 0, 0 ), false, texels );
            for ( UInt32 t=0; t<8; ++t )
                ASSERT_TRUE( IsNearValue( texels[ t * 4 ] / expected[ p ][ t ], 1.0f, 0.2f ) );
        }
        // both pages have 2 rows of light in 4
        ASSERT_TRUE( 0.5f == definition.bindings[ 0 ].scaleBias[ 0 ] && 0.5f == definition.bindings[ 0 ].scaleBias[ 1 ] && 0.5f == definition.bindings[ 0 ].scaleBias[ 2 ] );
        ASSERT_TRUE( 0.25f == definition.bindings[ 1 ].scaleBias[ 0 ] && 0.5f == definition.bindings[ 1 ].scaleBias[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    UnloadCookTestPlugins( "assetcookerOGRENEXT_TestApp_LightBlocks" );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graphs: a datablock names its graph and parameters, a graph without its texture and one that only moves vertices leave the plain material" )
    try
    {
        CAssetScene scene;
        WriteTestPicture( "work/graphs/src/albedo.png", 200, 120, 60, 255 );
        const Int32 texture = AddSceneTexture( scene, "work/graphs/src/albedo.png", TEXTUREUSAGE_COLOUR );
        const UInt32 lit = AddGraphMaterial( scene, "Lit", MakeSurfaceGraph( "Lit", 1 ), texture );
        CORE::CDataNode* parameters = scene.materials[ lit ].extensions.FindChild( "GUCEF_material_graph" )->AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode::TVariantVector rough( 1, CORE::CVariant( 0.75f ) );
        parameters->SetValuesOfChildByName( "rough", rough );
        AddGraphMaterial( scene, "Lost", MakeSurfaceGraph( "Lost", 0 ), -1 );
        CAssetMaterialGraph sway;
        sway.name = "Sway";
        sway.source = "unreal";
        const Float32 amplitude[ 3 ] = { 0.0f, 1.0f, 0.0f };
        sway.AddParameter( "amplitude", "float3", amplitude, 3 );
        sway.outputs[ "worldPositionOffset" ] = sway.AddParameterNode( "amplitude" );
        const UInt32 swaying = AddGraphMaterial( scene, "Sway", sway, -1 );

        // a sequence moves the roughness; the material without a graph in this line has no parameters
        CAssetSequence sequence;
        sequence.name = "Intro";
        sequence.end = 1.0f;
        CAssetSequence::SMaterialTrack track;
        track.material = (Int32) lit;
        track.parameter = "rough";
        track.keys.resize( 1 );
        track.keys[ 0 ].value = 0.5f;
        sequence.materials.push_back( track );
        track.material = (Int32) swaying;
        track.parameter = "amplitude";
        sequence.materials.push_back( track );
        // the factors of a material without a graph
        const char* const factors[ 4 ] = { "baseColorFactor", "emissiveFactor", "metallicFactor", "roughnessFactor" };
        scene.materials[ swaying ].emissiveStrength = 3.0f;
        for ( UInt32 f=0; f<4; ++f )
        {
            track.parameter = factors[ f ];
            sequence.materials.push_back( track );
        }
        scene.sequences.push_back( sequence );

        CConversionReport exportReport;
        exportReport.SelectAsset( LevelAsset );
        ASSERT_TRUE( CMaterialGraphExporter::Export( scene, "work/graphs/inter", LevelAsset, exportReport ) );
        CConversionReport report;
        ASSERT_TRUE( CookLevel( scene, "graphs", CCookSettings(), report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        CORE::CDataNode materials;
        ASSERT_TRUE( CCanonicalJson::Load( CookedPath( report, "graphs", ".material.json" ), materials ) );
        const CORE::CDataNode* pbs = materials.FindChild( "pbs" );
        ASSERT_TRUE( GUCEF_NULL != pbs );
        UInt32 withGraph = 0;
        for ( const CORE::CDataNode* block = GUCEF_NULL != pbs ? pbs->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != block; block = block->GetNext() )
        {
            const CORE::CDataNode* own = block->FindChild( "gucef" );
            const CORE::CString graphName = GUCEF_NULL != own ? own->GetAttributeValueOrChildValueByName( "graph" ).AsString() : CORE::CString::Empty;
            if ( graphName.IsNULLOrEmpty() )
                continue;
            ++withGraph;
            ASSERT_TRUE( block->GetName().HasSubstr( "lit" ) >= 0 );
            const CORE::CDataNode* values = own->FindChild( "parameters" );
            GUCEF::vector< CORE::CVariant > value;
            if ( GUCEF_NULL != values )
                values->GetValuesOfChildByName( "rough", value );
            ASSERT_TRUE( 1 == value.size() && 0.75f == value[ 0 ].AsFloat32() );
            CORE::CDataNode document;
            MATERIAL::CMaterialGraph graph;
            ASSERT_TRUE( CDataFileCodec::Load( "work/graphs/out/" + graphName, document ) && graph.Deserialize( document ) );
            ASSERT_TRUE( graph.outputs.end() != graph.outputs.find( "baseColor" ) && graph.outputs.end() != graph.outputs.find( "roughness" ) );
        }
        ASSERT_TRUE( 1 == withGraph );

        SFX::CLevelSequenceDefinition cooked;
        CORE::CString problem;
        ASSERT_TRUE( SFX::CLevelSequenceDefinition::Load( CookedPath( report, "graphs", ".Intro.gupseq.json" ), cooked, problem ) );
        ASSERT_TRUE( 5 == cooked.m_materials.size() && "rough" == cooked.m_materials[ 0 ].parameter && 1 == cooked.m_materials[ 0 ].keys.size() );
        for ( size_t m=1; m<5 && 5 == cooked.m_materials.size(); ++m )
        {
            ASSERT_TRUE( factors[ m - 1 ] == cooked.m_materials[ m ].parameter && GUCEF_NULL != pbs && GUCEF_NULL != pbs->FindChild( cooked.m_materials[ m ].material ) );
            ASSERT_TRUE( IsNearValue( cooked.m_materials[ m ].keys[ 0 ].value, 2 == m ? 1.5f : 0.5f, 0.0001f ) );
        }
        ASSERT_TRUE( 5 == cooked.m_materials.size() && GUCEF_NULL != pbs && GUCEF_NULL != pbs->FindChild( cooked.m_materials[ 0 ].material ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_WARNING, "names a material without a cooked material graph" ) );
        ASSERT_TRUE( !FindCookedFile( report, "work/graphs/out", "albedo.dds" ).IsNULLOrEmpty() || !FindCookedFile( report, "work/graphs/out", "albedo.png" ).IsNULLOrEmpty() );
        ASSERT_TRUE( !ReportHasItem( report, REPORTITEM_SKIPPED, "graphs: not cooked" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Graphs: a material with values that a datablock has no place for is drawn by a graph of its values, whose parameters its factor tracks move" )
    try
    {
        CAssetScene scene;
        WriteTestPicture( "work/valuegraphs/src/mask.png", 128, 64, 255, 255 );
        const Int32 texture = AddSceneTexture( scene, "work/valuegraphs/src/mask.png", TEXTUREUSAGE_MASK );
        // 0: a textured clear coat, 1: a clear coat of factors, 2: a sheen, 3: as the first with an extension that nothing has, 4: a transmission under a textured coat
        static const char* const names[ 5 ] = { "Lacquer", "Varnish", "Velvet", "Pearl", "Pane" };
        for ( UInt32 m=0; m<5; ++m )
        {
            CAssetMaterialGraph none;
            const UInt32 index = AddGraphMaterial( scene, names[ m ], none, -1 );
            CORE::CDataNode& extensions = scene.materials[ index ].extensions;
            extensions.Clear();
            if ( 2 != m )
            {
                CORE::CDataNode* coat = extensions.AddChild( "KHR_materials_clearcoat", GUCEF_DATATYPE_OBJECT );
                coat->SetAttribute( "clearcoatFactor", 0.5f );
                if ( 1 != m )
                    coat->AddChild( "clearcoatTexture", GUCEF_DATATYPE_OBJECT )->SetAttribute( "index", texture );
            }
            else
            {
                CORE::CDataNode* colour = extensions.AddChild( "KHR_materials_sheen", GUCEF_DATATYPE_OBJECT )->AddChild( "sheenColorFactor", GUCEF_DATATYPE_ARRAY );
                for ( UInt32 c=0; c<3; ++c )
                    colour->AddValueAsChild( CORE::CVariant( 0.25f ) );
            }
            if ( 3 == m )
                extensions.AddChild( "KHR_materials_iridescence", GUCEF_DATATYPE_OBJECT )->SetAttribute( "iridescenceFactor", 1.0f );
            if ( 4 == m )
                extensions.AddChild( "KHR_materials_transmission", GUCEF_DATATYPE_OBJECT )->SetAttribute( "transmissionFactor", 0.5f );
        }
        scene.materialGraphs.clear();
        scene.materials[ 0 ].emissiveFactor[ 1 ] = 1.0f;
        scene.materials[ 0 ].emissiveStrength = 3.0f;
        CAssetSequence sequence;
        sequence.name = "Intro";
        sequence.end = 1.0f;
        CAssetSequence::SMaterialTrack track;
        track.material = 0;
        track.keys.resize( 1 );
        track.keys[ 0 ].value = 0.5f;
        const char* const factors[ 4 ] = { "baseColorFactor", "emissiveFactor", "metallicFactor", "roughnessFactor" };
        const char* const parameters[ 4 ] = { "BaseColorFactor", "EmissiveFactor", "MetallicFactor", "RoughnessFactor" };
        for ( UInt32 f=0; f<4; ++f )
        {
            track.parameter = factors[ f ];
            sequence.materials.push_back( track );
        }
        scene.sequences.push_back( sequence );

        CConversionReport report;
        ASSERT_TRUE( CookLevel( scene, "valuegraphs", CCookSettings(), report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        CORE::CDataNode materials;
        ASSERT_TRUE( CCanonicalJson::Load( CookedPath( report, "valuegraphs", ".material.json" ), materials ) );
        const CORE::CDataNode* pbs = materials.FindChild( "pbs" );
        ASSERT_TRUE( GUCEF_NULL != pbs );
        CORE::CString lacquer;
        MATERIAL::CMaterialGraph lacquerGraph;
        for ( UInt32 m=0; m<5 && GUCEF_NULL != pbs; ++m )
        {
            const CORE::CDataNode* found = GUCEF_NULL;
            for ( const CORE::CDataNode* block = pbs->GetFirstChild(); GUCEF_NULL != block; block = block->GetNext() )
                if ( block->GetName().Lowercase().HasSubstr( CORE::CString( names[ m ] ).Lowercase() ) >= 0 )
                    found = block;
            ASSERT_TRUE( GUCEF_NULL != found );
            if ( GUCEF_NULL == found )
                continue;
            const CORE::CDataNode* own = found->FindChild( "gucef" );
            const CORE::CString graphName = GUCEF_NULL != own ? own->GetAttributeValueOrChildValueByName( "graph" ).AsString() : CORE::CString::Empty;
            ASSERT_TRUE( ( 1 == m || 4 == m ) == graphName.IsNULLOrEmpty() );
            if ( graphName.IsNULLOrEmpty() )
                continue;
            CORE::CDataNode document;
            MATERIAL::CMaterialGraph graph;
            ASSERT_TRUE( CDataFileCodec::Load( "work/valuegraphs/out/" + graphName, document ) && graph.Deserialize( document ) );
            ASSERT_TRUE( ( 2 == m ? "cloth" : "clearCoat" ) == graph.shadingModel );
            if ( 0 == m )
            {
                lacquer = found->GetName();
                lacquerGraph = graph;
            }
        }
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_APPROXIMATION, "the extension KHR_materials_iridescence has no counterpart" ) );

        SFX::CLevelSequenceDefinition cooked;
        CORE::CString problem;
        ASSERT_TRUE( SFX::CLevelSequenceDefinition::Load( CookedPath( report, "valuegraphs", ".Intro.gupseq.json" ), cooked, problem ) );
        ASSERT_TRUE( 4 == cooked.m_materials.size() );
        for ( size_t m=0; m<4 && 4 == cooked.m_materials.size(); ++m )
        {
            ASSERT_TRUE( lacquer == cooked.m_materials[ m ].material && parameters[ m ] == cooked.m_materials[ m ].parameter && 0.5f == cooked.m_materials[ m ].keys[ 0 ].value );
            ASSERT_TRUE( 0 < lacquerGraph.GetParameterWidth( cooked.m_materials[ m ].parameter ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the types and the instance batches have files that name the meshes and scenes of this cooker" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Level" );
        CAssetFoliageType type;
        type.name = "Pine";
        type.mesh = "models/pine.fbx";
        type.density = 0.25f;
        scene.foliageTypes.push_back( type );
        CAssetInstanceBatch batch;
        batch.name = "Pines";
        batch.node = scene.AddNode( "Pines", (Int32) root );
        batch.source = "models/pine.fbx";
        batch.foliageType = 0;
        const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        const Float32 scale[ 3 ] = { 1.0f, 1.0f, 1.0f };
        for ( UInt32 i=0; i<3; ++i )
        {
            const Float32 position[ 3 ] = { 10.0f * (Float32) i, 0.0f, 5.0f };
            batch.AddInstance( position, rotation, scale );
        }
        scene.instanceBatches.push_back( batch );
        static const char* const outputs[ 3 ] = { "expanded", "batches", "both" };
        for ( UInt32 o=0; o<3; ++o )
        {
            const CORE::CString folder = CORE::CString( "foliage" ) + outputs[ o ];
            CCookSettings settings;
            settings.settings.SetAttribute( "instanceBatchOutput", CORE::CString( outputs[ o ] ) );
            CConversionReport report;
            ASSERT_TRUE( CookLevel( scene, folder, settings, report ) );
            ASSERT_TRUE( 0 == CountReportedErrors( report ) );
            SFX::CFoliageDefinition definition;
            CORE::CString problem;
            ASSERT_TRUE( SFX::CFoliageDefinition::Load( CookedPath( report, folder, ".gupfoliage.json" ), definition, problem ) );
            ASSERT_TRUE( 1 == definition.types.size() && "Pine" == definition.types[ 0 ].name && definition.types[ 0 ].mesh.EndsWith( "pine.scene.json" ) );
            const CORE::CString batchFile = CookedPath( report, folder, ".gupinst" );
            const bool hasNodes = ReadTestText( CookedPath( report, folder, "level.scene.json" ) ).HasSubstr( "level/0/2" ) >= 0;
            ASSERT_TRUE( ( 0 == o ) == batchFile.IsNULLOrEmpty() && ( 1 != o ) == hasNodes );
            if ( batchFile.IsNULLOrEmpty() )
                continue;
            SFX::CInstanceBatchFile batches;
            ASSERT_TRUE( batches.LoadFile( batchFile, problem ) );
            ASSERT_TRUE( 1 == batches.batches.size() && 3 == batches.batches[ 0 ].GetInstanceCount() && "Pines" == batches.batches[ 0 ].name && !batches.batches[ 0 ].mesh.EndsWith( ".scene" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Level: the look, the sequence, the virtual texture volume, the node clips and the decals are there for OgreNext" )
    try
    {
        CAssetScene scene;
        BuildLevel( scene );
        CConversionReport report;
        ASSERT_TRUE( CookLevel( scene, "level", CCookSettings(), report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        CORE::CDataNode extras;
        ASSERT_TRUE( LoadExtras( report, "level", extras ) );

        MATERIAL::CSceneLookDefinition look;
        CORE::CString problem;
        const CORE::CString lookFile = GetSceneProperty( extras, "sceneLook" );
        ASSERT_TRUE( !lookFile.IsNULLOrEmpty() && MATERIAL::CSceneLookDefinition::Load( "work/level/out/" + lookFile, look, problem ) && look.IsPhysical() );
        ASSERT_TRUE( GetSceneProperty( extras, "sequences" ).EndsWith( "level.Intro.gupseq.json" ) );
        const CORE::CDataNode* volumes = extras.FindChild( "runtimeVirtualTextureVolumes" );
        ASSERT_TRUE( GUCEF_NULL != volumes && 1 == volumes->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != volumes && volumes->HasChildren() )
        {
            const CORE::CDataNode* volume = volumes->GetFirstChild();
            ASSERT_TRUE( "Surface" == volume->GetAttributeValueOrChildValueByName( "name" ).AsString() && "Ground" == volume->GetAttributeValueOrChildValueByName( "node" ).AsString() );
            ASSERT_TRUE( 1024 == volume->GetAttributeValueOrChildValueByName( "resolution" ).AsUInt32() );
            ASSERT_TRUE( 3 == volume->GetAttributeValueOrChildValueByName( "mips" ).AsUInt32() && !volume->GetAttributeValueOrChildValueByName( "compressed" ).AsBool( true ) );
        }

        const bool ready = StartTestOgreNext( DataEngineGroup );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                CheckLevel( report );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not read the cooked files: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( DataEngineGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decals: the graphs of the materials are in the slices, one that cannot be run leaves the plain values, and a mesh has the graph of a decal as its surface" )
    try
    {
        CAssetScene scene;
        BuildDecalGraphs( scene );
        CConversionReport exportReport;
        exportReport.SelectAsset( LevelAsset );
        ASSERT_TRUE( CMaterialGraphExporter::Export( scene, "work/decalgraphs/inter", LevelAsset, exportReport ) );
        CConversionReport report;
        ASSERT_TRUE( CookLevel( scene, "decalgraphs", CCookSettings(), report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        const CORE::CString level = ReadTestText( CookedPath( report, "decalgraphs", "level.scene.json" ) );
        for ( UInt32 slice=0; slice<4; ++slice )
            ASSERT_TRUE( level.HasSubstr( "decalcolours.oitd\", " + CORE::ToString( slice ) + "]" ) >= 0 );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_APPROXIMATION, "the graph of the material is not run for the decal" ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_APPROXIMATION, "'for' is not known" ) );
        ASSERT_TRUE( !ReportHasItem( report, REPORTITEM_APPROXIMATION, "is not a surface" ) );

        // one roughness and metalness per decal: the means of the graph
        const CORE::CString extras = ReadTestText( CookedPath( report, "decalgraphs", "level.scene.gucef.json" ) );
        ASSERT_TRUE( extras.HasSubstr( "\"roughness\": 0.75" ) >= 0 && extras.HasSubstr( "\"metalness\": 1" ) >= 0 && extras.HasSubstr( "\"roughness\": 0.25" ) >= 0 );

        // the graph of the mesh is a file, those of the decals are in the pictures
        CORE::CDataNode materials;
        ASSERT_TRUE( CCanonicalJson::Load( CookedPath( report, "decalgraphs", ".material.json" ), materials ) );
        const CORE::CDataNode* pbs = materials.FindChild( "pbs" );
        UInt32 withGraph = 0;
        for ( const CORE::CDataNode* block = GUCEF_NULL != pbs ? pbs->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != block; block = block->GetNext() )
        {
            const CORE::CDataNode* own = block->FindChild( "gucef" );
            if ( GUCEF_NULL == own || own->GetAttributeValueOrChildValueByName( "graph" ).AsString().IsNULLOrEmpty() )
                continue;
            ++withGraph;
            ASSERT_TRUE( block->GetName().HasSubstr( "sticker" ) >= 0 );
        }
        ASSERT_TRUE( 1 == withGraph );

        const bool ready = StartTestOgreNext( DataEngineGroup );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                CheckDecalGraphs( report );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not read the arrays of the decals: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( DataEngineGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    UnloadCookTestPlugins( DataCookerGroup );
}

/*-------------------------------------------------------------------------*/
