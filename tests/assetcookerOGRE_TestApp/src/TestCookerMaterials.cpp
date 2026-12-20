/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker of the asset converter (assetcookerOGRE)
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

#include "Ogre.h"
#include "OgreRTShaderSystem.h"
#include "OgreShaderCookTorranceLighting.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookerScenes.h"
#include "TestCookerMaterials.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const Ogre::String MaterialGroup = "CookerMaterials";
/** The script names of the materials: the path where they are defined (the asset Materials/Board.*) and their name, as identifiers */
const CORE::CString Prefix = "materials_board_";

Ogre::Pass*
GetPass( const CORE::CString& material )
{
    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( ( Prefix + material.Lowercase() ).STL_String(), MaterialGroup );
    if ( !found || 0 == found->getNumTechniques() || 0 == found->getTechnique( 0 )->getNumPasses() )
        return GUCEF_NULL;
    return found->getTechnique( 0 )->getPass( 0 );
}

/** The sub render state of the type that the RTSS script gave the first pass of the material, NULL when there is none */
Ogre::RTShader::SubRenderState*
GetSubRenderState( const CORE::CString& material, const Ogre::String& type )
{
    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( ( Prefix + material.Lowercase() ).STL_String(), MaterialGroup );
    if ( !found )
        return GUCEF_NULL;
    Ogre::RTShader::RenderState* state = Ogre::RTShader::ShaderGenerator::getSingleton().getRenderState( Ogre::MSN_SHADERGEN, *found, 0 );
    if ( GUCEF_NULL == state )
        return GUCEF_NULL;
    const Ogre::RTShader::SubRenderStateList& list = state->getSubRenderStates();
    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ]->getType() == type )
            return list[ i ];
    return GUCEF_NULL;
}

/** The metal-roughness texture of the CookTorrance stage of the material; 'present' whether the stage is there */
Ogre::String
GetMetalRoughnessTexture( const CORE::CString& material, bool& present, bool& occlusion )
{
    Ogre::RTShader::SubRenderState* state = GetSubRenderState( material, Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING );
    present = GUCEF_NULL != state;
    occlusion = false;
    if ( !present )
        return Ogre::BLANKSTRING;
    const Ogre::RTShader::CookTorranceLighting* lighting = static_cast< const Ogre::RTShader::CookTorranceLighting* >( state );
    occlusion = lighting->getTextureOcclusion();
    return lighting->getMetalRoughnessMapName();
}

bool
NearColour( const Ogre::ColourValue& colour, float r, float g, float b, float a )
{
    return Near( colour.r, r ) && Near( colour.g, g ) && Near( colour.b, b ) && Near( colour.a, a );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookerMaterialsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Materials" );

    CConversionReport report;
    CORE::CString script;
    bool parsed = false;

    GUCEF_TESTFW_TESTCASE( "Materials: the script of every material parses with Ogre's script compiler, the RTSS sections included" )
    try
    {
        MakeWorkFolder( "materials" );
        ASSERT_TRUE( WriteTestPng( "work/materials/src/tex/albedo.png", 4, 4, 250, 200, 150, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/materials/src/tex/orm.png", 4, 4, 10, 200, 100, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/materials/src/tex/normal.png", 4, 4, 128, 128, 255, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/materials/src/tex/emissive.png", 4, 4, 100, 200, 50, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/materials/src/tex/occlusion.png", 4, 4, 50, 50, 50, 255 ) );
        CAssetScene scene;
        BuildMaterialScene( scene, "work/materials/src/tex" );
        for ( size_t m=0; m<scene.materials.size(); ++m )
        {
            if ( "Coat" != scene.materials[ m ].name && "Plain" != scene.materials[ m ].name )
                continue;
            scene.materials[ m ].extensions.AddChild( "KHR_materials_iridescence", GUCEF_DATATYPE_OBJECT )->SetAttribute( "iridescenceFactor", 1.0f );
            CORE::CDataNode* coat = scene.materials[ m ].extensions.FindChild( "KHR_materials_clearcoat" );
            if ( GUCEF_NULL != coat )
                coat->AddChild( "clearcoatNormalTexture", GUCEF_DATATYPE_OBJECT )->SetAttribute( "index", scene.materials[ 0 ].baseColorTexture.textureIndex );
        }
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "materials", "Materials/Board.fbx", asset ) );
        settings.assets.push_back( asset );
        ASSERT_TRUE( CookIntermediate( "materials", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString scriptPath = GetProfileDir( "materials" ) + "/pack/Materials/Board/Board.material";
        ASSERT_TRUE( VfsFileExists( scriptPath ) );
        script = ReadVfsText( scriptPath );
        ASSERT_TRUE( UseOgreGroup( MaterialGroup, GetProfileDir( "materials" ) ) );
        const char* const names[ 10 ] = { "Plain", "Metal", "Factored", "Bumpy", "Glow", "Hot", "Leaf", "Glass", "Coat", "Dim" };
        parsed = true;
        for ( UInt32 m=0; m<10; ++m )
        {
            const bool found = GUCEF_NULL != GetPass( names[ m ] );
            ASSERT_TRUE( found );
            parsed = parsed && found;
        }
        // the submeshes name the materials of the script
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Materials/Board/BoardMesh.mesh", MaterialGroup );
        ASSERT_TRUE( mesh && 10 == mesh->getNumSubMeshes() );
        if ( mesh && 10 == mesh->getNumSubMeshes() )
            for ( unsigned short s=0; s<10; ++s )
                ASSERT_TRUE( ( Prefix + CORE::CString( names[ s ] ).Lowercase() ).STL_String() == mesh->getSubMesh( s )->getMaterialName() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Materials: base colour factor and texture (sRGB, UV set, transform), metal-roughness factors as parameters; the pass colours of a lit material give the linear factors in the programs of the metal_roughness stage" )
    try
    {
        ASSERT_TRUE( parsed );
        Ogre::Pass* pass = GetPass( "Plain" );
        if ( GUCEF_NULL != pass )
        {
            // what the programs of the stage compute from a pass colour (gammaToLinear) is the linear factor of the material
            ASSERT_TRUE( NearColour( pass->getDiffuse().gammaToLinear(), 0.8f, 0.7f, 0.6f, 1.0f ) );
            // roughness in red, metalness in green, as the metal_roughness stage reads them without texture
            ASSERT_TRUE( Near( pass->getSpecular().gammaToLinear().r, 0.75f ) && Near( pass->getSpecular().gammaToLinear().g, 0.25f ) );
            ASSERT_TRUE( 1 == pass->getNumTextureUnitStates() );
            if ( 1 == pass->getNumTextureUnitStates() )
            {
                Ogre::TextureUnitState* unit = pass->getTextureUnitState( 0 );
                ASSERT_TRUE( "BaseColour" == unit->getName() );
                ASSERT_TRUE( "pack/tex/albedo.png" == unit->getTextureName() );
                ASSERT_TRUE( unit->isHardwareGammaEnabled() );
                ASSERT_TRUE( 1 == unit->getTextureCoordSet() );
                // tiling 2 x 4 with offset 0.25, 0.5
                ASSERT_TRUE( Near( unit->getTextureUScale(), 0.5f ) && Near( unit->getTextureVScale(), 0.25f ) );
                ASSERT_TRUE( Near( unit->getTextureUScroll(), 0.75f ) && Near( unit->getTextureVScroll(), 2.0f ) );
            }
            bool present = false, occlusion = false;
            ASSERT_TRUE( GetMetalRoughnessTexture( "Plain", present, occlusion ).empty() );
            ASSERT_TRUE( present );
        }
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "materials" ) + "/pack/tex/albedo.png" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Materials: the metal-roughness texture for the metal_roughness lighting stage, as it is or derived with occlusion and factors" )
    try
    {
        ASSERT_TRUE( parsed );
        bool present = false, occlusion = false;
        ASSERT_TRUE( "pack/tex/orm.png" == GetMetalRoughnessTexture( "Metal", present, occlusion ) );
        ASSERT_TRUE( present && occlusion );
        ASSERT_TRUE( script.HasSubstr( "lighting_stage metal_roughness texture \"pack/tex/orm.png\" occlusion" ) >= 0 );

        const CORE::CString derived = GetMetalRoughnessTexture( "Factored", present, occlusion );
        ASSERT_TRUE( present && occlusion );
        ASSERT_TRUE( derived.StartsWith( "pack/textures/derived/" ) );
        UInt32 width = 0, height = 0;
        UInt8 texel[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "materials" ) + "/" + derived, width, height, texel ) );
        // occlusion from its own texture in R, roughness 200 * 0.25 in G, metalness 100 * 0.5 in B
        ASSERT_TRUE( 4 == width && 4 == height );
        ASSERT_TRUE( 50 == texel[ 0 ] && 50 == texel[ 1 ] && 50 == texel[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Materials: the normal map is a texture unit with the RTSS normal map sub render state" )
    try
    {
        ASSERT_TRUE( parsed );
        Ogre::Pass* pass = GetPass( "Bumpy" );
        if ( GUCEF_NULL != pass )
        {
            ASSERT_TRUE( 1 == pass->getNumTextureUnitStates() );
            if ( 1 == pass->getNumTextureUnitStates() )
            {
                ASSERT_TRUE( "NormalMap" == pass->getTextureUnitState( 0 )->getName() );
                ASSERT_TRUE( "pack/tex/normal.png" == pass->getTextureUnitState( 0 )->getTextureName() );
                ASSERT_FALSE( pass->getTextureUnitState( 0 )->isHardwareGammaEnabled() );
            }
        }
        ASSERT_TRUE( GUCEF_NULL != GetSubRenderState( "Bumpy", Ogre::RTShader::SRS_NORMALMAP ) );
        ASSERT_TRUE( script.HasSubstr( "normal_map tangent_space" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Materials: emission as a colour, as a texture added after the lighting, and as a texture times a factor" )
    try
    {
        ASSERT_TRUE( parsed );
        Ogre::Pass* hot = GetPass( "Hot" );
        if ( GUCEF_NULL != hot )
            ASSERT_TRUE( Near( hot->getSelfIllumination().gammaToLinear().r, 0.4f ) && Near( hot->getSelfIllumination().gammaToLinear().g, 0.8f ) &&
                         Near( hot->getSelfIllumination().gammaToLinear().b, 1.2f ) );
        Ogre::Pass* glow = GetPass( "Glow" );
        if ( GUCEF_NULL != glow )
        {
            ASSERT_TRUE( 1 == glow->getNumTextureUnitStates() );
            if ( 1 == glow->getNumTextureUnitStates() )
            {
                Ogre::TextureUnitState* unit = glow->getTextureUnitState( 0 );
                ASSERT_TRUE( "Emissive" == unit->getName() && "pack/tex/emissive.png" == unit->getTextureName() && unit->isHardwareGammaEnabled() );
                ASSERT_TRUE( Ogre::LBX_ADD == unit->getColourBlendMode().operation );
            }
        }
        ASSERT_TRUE( script.HasSubstr( "texturing_stage late_add_blend" ) >= 0 );
        Ogre::Pass* dim = GetPass( "Dim" );
        if ( GUCEF_NULL != dim && 1 == dim->getNumTextureUnitStates() )
        {
            // the factor is the emissive colour of the pass, which the state multiplies the texels with
            ASSERT_TRUE( "pack/tex/emissive.png" == dim->getTextureUnitState( 0 )->getTextureName() );
            ASSERT_TRUE( Near( dim->getSelfIllumination().gammaToLinear().r, 0.5f ) && script.HasSubstr( "gucef_surface_factor emissive Emissive" ) >= 0 );
        }
        else
        {
            ERRORHERE;
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Materials: alpha MASK, alpha BLEND and double sided" )
    try
    {
        ASSERT_TRUE( parsed );
        Ogre::Pass* leaf = GetPass( "Leaf" );
        if ( GUCEF_NULL != leaf )
        {
            ASSERT_TRUE( Ogre::CMPF_GREATER_EQUAL == leaf->getAlphaRejectFunction() && 89 == leaf->getAlphaRejectValue() );
            ASSERT_TRUE( Ogre::CULL_NONE == leaf->getCullingMode() );
            ASSERT_TRUE( leaf->getDepthWriteEnabled() );
        }
        Ogre::Pass* glass = GetPass( "Glass" );
        if ( GUCEF_NULL != glass )
        {
            ASSERT_TRUE( Ogre::SBF_SOURCE_ALPHA == glass->getSourceBlendFactor() && Ogre::SBF_ONE_MINUS_SOURCE_ALPHA == glass->getDestBlendFactor() );
            ASSERT_FALSE( glass->getDepthWriteEnabled() );
            ASSERT_TRUE( Near( glass->getDiffuse().a, 0.5f ) );
            ASSERT_TRUE( Ogre::CULL_CLOCKWISE == glass->getCullingMode() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Materials: an extension without counterpart is reported, the material is still written" )
    try
    {
        ASSERT_TRUE( parsed );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "the extension KHR_materials_iridescence has no counterpart in the RTSS material script" ) );
        ASSERT_TRUE( GUCEF_NULL != GetPass( "Coat" ) );

        // the clear coat is in a graph that is made of the values, but for the normal of its own that the runtime does not have
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "the extension KHR_materials_iridescence has no counterpart in the material graph" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "KHR_materials_clearcoat/clearcoatNormalTexture is left out" ) );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_APPROXIMATION, "KHR_materials_clearcoat has no counterpart" ) );
        const Int32 graphLine = script.HasSubstr( "gucef_material_graph" );
        ASSERT_TRUE( 0 < graphLine && graphLine == script.HasSubstr( "gucef_material_graph", false ) && 0 < script.HasSubstr( "gucef_lighting clearCoat" ) );
        DropOgreGroup( MaterialGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cube textures: a material of a cube texture gets its six faces as files with the Ogre suffixes, one unit with a cubic texture and a reflection map, and the stages that cannot read a cube leave it out" )
    try
    {
        MakeWorkFolder( "cube" );
        // the faces are told apart by their red channel: right 10, left 20, up 30, down 40, forward 50, backward 60
        for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
            ASSERT_TRUE( WriteTestPng( "work/cube/src/sky/face" + CORE::UInt32ToString( f ) + ".png", 8, 8, (UInt8) ( 10 * ( f + 1 ) ), 100, 200, 255 ) );
        CAssetScene scene;
        CAssetTexture cube;
        cube.name = "Sky";
        cube.shape = TEXTURESHAPE_CUBE;
        cube.faceSize = 8;
        cube.width = cube.height = 8;
        cube.usage = TEXTUREUSAGE_COLOUR;
        for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
            cube.faceFiles.push_back( "work/cube/src/sky/face" + CORE::UInt32ToString( f ) + ".png" );
        scene.textures.push_back( cube );
        CAssetMaterial mirror;
        mirror.name = "Mirror";
        mirror.baseColorTexture = CAssetTextureReference( 0 );
        scene.materials.push_back( mirror );
        CAssetMaterial bumpy;
        bumpy.name = "Bumpy";
        bumpy.normalTexture = CAssetTextureReference( 0 );
        scene.materials.push_back( bumpy );
        scene.AddNode( "Holder" );

        CConversionReport cubeReport;
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "cube", "Materials/Sky.fbx", asset ) );
        settings.assets.push_back( asset );
        ASSERT_TRUE( CookIntermediate( "cube", settings, cubeReport ) );
        ASSERT_FALSE( cubeReport.HasFailures() );

        // faces: right, left, up, down, forward, backward as _rt, _lf, _up, _dn, _fr, _bk, the colour of each face kept
        const char* const suffixes[ 6 ] = { "_rt", "_lf", "_up", "_dn", "_fr", "_bk" };
        const CORE::CString profileDir = GetProfileDir( "cube" );
        for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
        {
            const CORE::CString face = profileDir + "/pack/sky/Sky" + suffixes[ f ] + ".png";
            ASSERT_TRUE( VfsFileExists( face ) );
            UInt32 width = 0, height = 0;
            UInt8 texel[ 4 ] = { 0, 0, 0, 0 };
            ASSERT_TRUE( ReadTestPicture( face, width, height, texel ) );
            ASSERT_TRUE( 8 == width && 8 == height && 10 * ( f + 1 ) == texel[ 0 ] && 100 == texel[ 1 ] && 200 == texel[ 2 ] );
            ASSERT_TRUE( ReportHasFile( cubeReport, face ) );
        }
        // the base name is not a file: Ogre finds the faces by it
        ASSERT_FALSE( VfsFileExists( profileDir + "/pack/sky/Sky.png" ) );
        const CORE::CString cubeScript = ReadVfsText( profileDir + "/pack/Materials/Sky/Sky.material" );
        ASSERT_TRUE( cubeScript.HasSubstr( "texture \"pack/sky/Sky.png\" cubic" ) >= 0 );
        ASSERT_TRUE( cubeScript.HasSubstr( "env_map cubic_reflection" ) >= 0 );
        ASSERT_TRUE( ReportHas( cubeReport, REPORTITEM_APPROXIMATION, "the normal map is a cube texture" ) );

        // Ogre reads the script: the unit has a cube texture and the reflection map, the normal map is not there
        ASSERT_TRUE( UseOgreGroup( "CookerCube", profileDir ) );
        Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( "materials_sky_mirror", "CookerCube" );
        ASSERT_TRUE( found && found->getNumTechniques() > 0 && found->getTechnique( 0 )->getNumPasses() > 0 );
        if ( found && found->getNumTechniques() > 0 && found->getTechnique( 0 )->getNumPasses() > 0 )
        {
            Ogre::Pass* pass = found->getTechnique( 0 )->getPass( 0 );
            ASSERT_TRUE( 1 == pass->getNumTextureUnitStates() );
            if ( 1 == pass->getNumTextureUnitStates() )
            {
                Ogre::TextureUnitState* unit = pass->getTextureUnitState( 0 );
                ASSERT_TRUE( Ogre::TEX_TYPE_CUBE_MAP == unit->getTextureType() );
                ASSERT_TRUE( unit->isHardwareGammaEnabled() );
                ASSERT_TRUE( unit->getEffects().size() == 1 && Ogre::TextureUnitState::ET_ENVIRONMENT_MAP == unit->getEffects().begin()->second.type );
            }
        }
        DropOgreGroup( "CookerCube" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cube textures: faces that are not squares of one size are an error and the material is cooked without the cube, a cube no material uses is not written" )
    try
    {
        MakeWorkFolder( "cubebad" );
        ASSERT_TRUE( WriteTestPng( "work/cubebad/src/sky/face0.png", 8, 8, 10, 10, 10, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/cubebad/src/sky/face1.png", 8, 8, 10, 10, 10, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/cubebad/src/sky/face2.png", 8, 8, 10, 10, 10, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/cubebad/src/sky/face3.png", 8, 8, 10, 10, 10, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/cubebad/src/sky/face4.png", 8, 8, 10, 10, 10, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/cubebad/src/sky/face5.png", 8, 4, 10, 10, 10, 255 ) );
        ASSERT_TRUE( WriteTestPng( "work/cubebad/src/sky/unused.png", 4, 4, 10, 10, 10, 255 ) );
        CAssetScene scene;
        for ( UInt32 c=0; c<2; ++c )
        {
            CAssetTexture cube;
            cube.name = 0 == c ? "Bad" : "Unused";
            cube.shape = TEXTURESHAPE_CUBE;
            cube.faceSize = 8;
            for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
                cube.faceFiles.push_back( 0 == c ? "work/cubebad/src/sky/face" + CORE::UInt32ToString( f ) + ".png" : CORE::CString( "work/cubebad/src/sky/unused.png" ) );
            scene.textures.push_back( cube );
        }
        CAssetMaterial mirror;
        mirror.name = "Mirror";
        mirror.baseColorTexture = CAssetTextureReference( 0 );
        scene.materials.push_back( mirror );
        scene.AddNode( "Holder" );

        CConversionReport badReport;
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "cubebad", "Materials/Sky.fbx", asset ) );
        settings.assets.push_back( asset );
        CookIntermediate( "cubebad", settings, badReport );
        ASSERT_TRUE( ReportHas( badReport, REPORTITEM_ERROR, "the faces of the cube texture are not squares of one size" ) );
        const CORE::CString profileDir = GetProfileDir( "cubebad" );
        ASSERT_FALSE( VfsFileExists( profileDir + "/pack/sky/Unused_rt.png" ) );
        const CORE::CString badScript = ReadVfsText( profileDir + "/pack/Materials/Sky/Sky.material" );
        ASSERT_TRUE( badScript.HasSubstr( "cubic" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pass-through: an effect definition and a socket set are copied as they are, the effect id is a script name of the pack, a second definition of an id is reported" )
    try
    {
        MakeWorkFolder( "passthrough" );
        const CORE::CString vfx = "{ \"format\": \"gupvfx\", \"id\": \"fx.glow\" }";
        const CORE::CString sockets = "{ \"format\": \"gucsockets\", \"sockets\": [] }";
        ASSERT_TRUE( WriteWorkText( "passthrough/inter/fx/glow.gupvfx", vfx ) && WriteWorkText( "passthrough/inter/fx/glow2.gupvfx", vfx ) && WriteWorkText( "passthrough/inter/fx/hero.sockets.json", sockets ) );
        CCookSettings settings;
        const char* const paths[ 3 ] = { "fx/glow.gupvfx", "fx/glow2.gupvfx", "fx/hero.sockets.json" };
        for ( UInt32 i=0; i<3; ++i )
        {
            CCookSettings::SAsset asset;
            asset.assetPath = paths[ i ];
            asset.files.push_back( CORE::CString( "work/passthrough/inter/" ) + paths[ i ] );
            settings.assets.push_back( asset );
        }
        CConversionReport passReport;
        ASSERT_TRUE( CookIntermediate( "passthrough", settings, passReport ) );
        ASSERT_FALSE( passReport.HasFailures() );
        const CORE::CString out = GetProfileDir( "passthrough" ) + "/pack/fx";
        ASSERT_TRUE( vfx == ReadVfsText( out + "/glow/glow.gupvfx" ) && sockets == ReadVfsText( out + "/hero/hero.sockets.json" ) );
        const CORE::CString names = ReadVfsText( GetProfileDir( "passthrough" ) + "/pack/material-names.json" );
        ASSERT_TRUE( names.HasSubstr( "fx.glow" ) >= 0 );
        ASSERT_TRUE( ReportHas( passReport, REPORTITEM_WARNING, "the effect id fx.glow is defined by another asset" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
