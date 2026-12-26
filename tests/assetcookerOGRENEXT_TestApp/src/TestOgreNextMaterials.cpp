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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreRoot.h"
#include "OgreDataStream.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreHlmsUnlitDatablock.h"
#include "OgreResourceGroupManager.h"
#include "OgreTextureGpu.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#include "assetcookerOGRENEXT_CHlmsMaterialWriter.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CHLMSMATERIALWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#include "assetcookerOGRENEXT_CMaterialPlanTable.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextMaterials.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const EnginePluginGroup = "assetcookerOGRENEXT_TestApp_Engine";
const char* const ReliefPluginGroup = "assetcookerOGRENEXT_TestApp_Relief";
const char* const TextureFolder = "work/material/inter";

/*-------------------------------------------------------------------------*/

/** A scene with the material writer and all it needs, that reports for one asset */
class CMaterialCook
{
    public:

    explicit CMaterialCook( const CAssetScene& scene, const CORE::CString& folder = "work/material/out" )
        : m_scene( scene )
        , m_profile()
        , m_report()
        , m_plans( SelectAsset( scene, m_report ), m_report )
        , m_textures( folder, "pack", TextureFolder, "work/material/src", m_profile, "ogrenext" )
        , m_writer( m_scene, m_plans, m_textures, m_profile, "pack/asset", m_report )
    {GUCEF_TRACE;

    }

    /** Writes every material under its own name and parses the document */
    bool CookAll( void )
    {GUCEF_TRACE;

        for ( size_t m=0; m<m_scene.materials.size(); ++m )
            m_writer.AddMaterial( m_scene.materials[ m ].name, (Int32) m );
        return Parse();
    }

    bool Parse( void )
    {GUCEF_TRACE;

        m_document.Clear();
        return CCanonicalJson::Parse( m_writer.GetText(), m_document );
    }

    /** The node at a path of the document ("pbs", "Plain", "diffuse"); an empty node when there is none */
    const CORE::CDataNode& Get( const char* section, const CORE::CString& name, const char* slot = GUCEF_NULL ) const
    {GUCEF_TRACE;

        const CORE::CDataNode* node = m_document.FindChild( section );
        node = GUCEF_NULL != node ? node->FindChild( name ) : GUCEF_NULL;
        if ( GUCEF_NULL != slot )
            node = GUCEF_NULL != node ? node->FindChild( slot ) : GUCEF_NULL;
        return GUCEF_NULL != node ? *node : m_none;
    }

    CORE::CString GetText( const char* section, const CORE::CString& name, const char* slot, const char* member ) const
    {GUCEF_TRACE;

        return Get( section, name, slot ).GetAttributeValueOrChildValueByName( member ).AsString();
    }

    Float32 GetNumber( const char* section, const CORE::CString& name, const char* slot, const char* member ) const
    {GUCEF_TRACE;

        return Get( section, name, slot ).GetAttributeValueOrChildValueByName( member ).AsFloat32( -1.0f );
    }

    /** A value of a list of a slot; -1 when there is none */
    Float32 GetListValue( const char* section, const CORE::CString& name, const char* slot, const char* member, UInt32 index ) const
    {GUCEF_TRACE;

        CORE::CDataNode::TVariantVector values;
        if ( !Get( section, name, slot ).GetValuesOfChildByName( member, values ) || index >= values.size() )
            return -1.0f;
        return values[ index ].AsFloat32( -1.0f );
    }

    /** A value of the state block that the datablock names: the member of the datablock is 'blockKind', the table in the document 'table' */
    CORE::CString GetBlockValue( const char* section, const CORE::CString& name, const char* blockKind, const char* table, const char* member ) const
    {GUCEF_TRACE;

        return Get( table, GetText( section, name, GUCEF_NULL, blockKind ) ).GetAttributeValueOrChildValueByName( member ).AsString();
    }

    /** The first texel of the texture of a slot */
    bool ReadTexel( const char* section, const CORE::CString& name, const char* slot, UInt8 texel[ 4 ], UInt32& channels ) const
    {GUCEF_TRACE;

        const CORE::CString texture = GetText( section, name, slot, "texture" );
        return !texture.IsNULLOrEmpty() && ReadTestTexel( m_textures.ToVfsPath( texture ), texel, channels );
    }

    CHlmsMaterialWriter& GetWriter( void )
    {GUCEF_TRACE;

        return m_writer;
    }

    CConversionReport& GetReport( void )
    {GUCEF_TRACE;

        return m_report;
    }

    private:

    static const CAssetScene& SelectAsset( const CAssetScene& scene, CConversionReport& report )
    {GUCEF_TRACE;

        report.SelectAsset( "asset" );
        return scene;
    }

    CMaterialCook( const CMaterialCook& src );              /**< not implemented */
    CMaterialCook& operator=( const CMaterialCook& src );   /**< not implemented */

    private:

    CAssetScene m_scene;
    CCookProfile m_profile;
    CConversionReport m_report;
    CMaterialPlanTable m_plans;
    CTextureCooker m_textures;
    CHlmsMaterialWriter m_writer;
    CORE::CDataNode m_document;
    CORE::CDataNode m_none;
};

/*-------------------------------------------------------------------------*/

/** The pictures of the shared scene of materials */
bool
WriteTexturesOfMaterials( void )
{GUCEF_TRACE;

    const CORE::CString folder = CORE::CString( TextureFolder ) + "/";
    return WriteTestPicture( folder + "albedo.png", 200, 100, 50, 128 ) &&
           WriteTestPicture( folder + "orm.png", 255, 128, 64, 255, 32 ) &&
           WriteTestPicture( folder + "even.png", 255, 128, 64, 255 ) &&
           WriteTestPicture( folder + "normal.png", 128, 128, 255, 255 ) &&
           WriteTestPicture( folder + "emissive.png", 10, 20, 30, 255 ) &&
           WriteTestPicture( folder + "occlusion.png", 77, 77, 77, 255, 32 );
}

/*-------------------------------------------------------------------------*/

/** The shared scene with materials for what it does not have, on the material indices from 10 */
void
BuildMoreMaterials( CAssetScene& scene )
{GUCEF_TRACE;

    BuildMaterialScene( scene, TextureFolder );

    CAssetMaterial sign;                    // 10: unlit, with a transform
    sign.name = "Sign";
    sign.unlit = true;
    sign.doubleSided = true;
    sign.baseColorTexture = scene.materials[ 0 ].baseColorTexture;
    scene.materials.push_back( sign );

    CAssetMaterial water;                   // 11: a dielectric with another reflectance
    water.name = "Water";
    water.metallicFactor = 0.0f;
    water.roughnessFactor = 0.0f;
    water.extensions.AddChild( "KHR_materials_ior", GUCEF_DATATYPE_OBJECT )->SetAttribute( "ior", 1.33f );
    scene.materials.push_back( water );

    CAssetMaterial window;                  // 12: transmission
    window.name = "Window";
    window.metallicFactor = 0.0f;
    window.extensions.AddChild( "KHR_materials_transmission", GUCEF_DATATYPE_OBJECT )->SetAttribute( "transmissionFactor", 0.75f );
    scene.materials.push_back( window );

    CAssetMaterial woven;                   // 13: detail maps with a weight in the alpha of a texture
    woven.name = "Woven";
    CORE::CDataNode* detail = woven.extensions.AddChild( "GUCEF_materials_detail", GUCEF_DATATYPE_OBJECT );
    detail->AddChild( "albedoTexture", GUCEF_DATATYPE_OBJECT )->SetAttribute( "index", (Int32) 3 );
    detail->AddChild( "normalTexture", GUCEF_DATATYPE_OBJECT )->SetAttribute( "index", (Int32) 2 );
    detail->AddChild( "maskTexture", GUCEF_DATATYPE_OBJECT )->SetAttribute( "index", (Int32) 0 );
    detail->SetAttribute( "normalScale", 0.5f );
    CORE::CDataNode* tiling = detail->AddChild( "tiling", GUCEF_DATATYPE_ARRAY );
    tiling->AddValueAsChild( CORE::CVariant( 8.0f ) );
    tiling->AddValueAsChild( CORE::CVariant( 6.0f ) );
    scene.materials.push_back( woven );

    CAssetMaterial spark;                   // 14: additive and unlit
    spark.name = "Spark";
    spark.unlit = true;
    spark.extensions.AddChild( "GUCEF_materials_blend", GUCEF_DATATYPE_OBJECT )->SetAttribute( "mode", CORE::CString( "additive" ) );
    scene.materials.push_back( spark );

    CAssetMaterial stain;                   // 15: a decal that multiplies what it is on
    stain.name = "Stain";
    stain.domain = CAssetMaterial::DOMAIN_DECAL;
    stain.decalBlend = CAssetMaterial::DECALBLEND_STAIN;
    stain.baseColorTexture = CAssetTextureReference( 0 );
    scene.materials.push_back( stain );
}

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestPbsValues( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Materials: the factors, textures and states of lit materials are in PBS datablocks" )
    try
    {
        CAssetScene scene;
        BuildMoreMaterials( scene );
        CMaterialCook cook( scene );
        ASSERT_TRUE( cook.CookAll() );
        ASSERT_TRUE( 16 == cook.GetWriter().GetMaterialCount() );

        // the base colour, its texture and the UV set that has its transform
        ASSERT_TRUE( "metallic" == cook.GetText( "pbs", "Plain", GUCEF_NULL, "workflow" ) );
        ASSERT_TRUE( IsNearValue( cook.GetListValue( "pbs", "Plain", "diffuse", "value", 0 ), 0.8f ) && IsNearValue( cook.GetListValue( "pbs", "Plain", "diffuse", "value", 2 ), 0.6f ) );
        ASSERT_TRUE( IsNearValue( cook.GetNumber( "pbs", "Plain", "roughness", "value" ), 0.75f ) && IsNearValue( cook.GetNumber( "pbs", "Plain", "metalness", "value" ), 0.25f ) );
        ASSERT_TRUE( IsNearValue( cook.GetNumber( "pbs", "Plain", "diffuse", "uv" ), 1.0f ) );
        ASSERT_TRUE( cook.GetText( "pbs", "Plain", "diffuse", "texture" ).HasSubstr( "albedo" ) >= 0 );
        const CORE::CString sampler = cook.GetText( "pbs", "Plain", "diffuse", "sampler" );
        ASSERT_TRUE( sampler.HasSubstr( "pack/asset/sampler" ) == 0 && "anisotropic" == cook.Get( "samplers", sampler ).GetAttributeValueOrChildValueByName( "min" ).AsString() );
        ASSERT_TRUE( "wrap" == cook.Get( "samplers", sampler ).GetAttributeValueOrChildValueByName( "u" ).AsString() );

        // the channels of the metal-roughness texture as textures of their own
        UInt8 texel[ 4 ] = { 0, 0, 0, 0 };
        UInt32 channels = 0;
        ASSERT_TRUE( cook.ReadTexel( "pbs", "Metal", "roughness", texel, channels ) && 128 == texel[ 0 ] );
        ASSERT_TRUE( cook.ReadTexel( "pbs", "Metal", "metalness", texel, channels ) && 64 == texel[ 0 ] );
        ASSERT_TRUE( IsNearValue( cook.GetNumber( "pbs", "Factored", "roughness", "value" ), 0.25f ) && IsNearValue( cook.GetNumber( "pbs", "Factored", "metalness", "value" ), 0.5f ) );
        ASSERT_TRUE( cook.GetText( "pbs", "Factored", "roughness", "texture" ) == cook.GetText( "pbs", "Metal", "roughness", "texture" ) );

        // the occlusion texture is in the slot by which COgreNextHlmsPbs knows it
        ASSERT_FALSE( ReportHasItem( cook.GetReport(), REPORTITEM_WARNING, "occlusion" ) );
        ASSERT_TRUE( cook.ReadTexel( "pbs", "Metal", "detail_diffuse3", texel, channels ) && 255 == texel[ 0 ] );
        ASSERT_TRUE( cook.ReadTexel( "pbs", "Factored", "detail_diffuse3", texel, channels ) && 77 == texel[ 0 ] );
        ASSERT_TRUE( IsNearValue( cook.GetNumber( "pbs", "Factored", "detail_diffuse3", "value" ), 0.0f ) );
        ASSERT_TRUE( IsNearValue( cook.GetListValue( "pbs", "Factored", "detail_diffuse3", "offset", 0 ), 1.0f ) && IsNearValue( cook.GetListValue( "pbs", "Factored", "detail_diffuse3", "offset", 1 ), 0.0f ) );
        ASSERT_TRUE( IsNearValue( cook.GetListValue( "pbs", "Factored", "detail_diffuse3", "scale", 0 ), 0.0f ) && IsNearValue( cook.GetListValue( "pbs", "Factored", "detail_diffuse3", "scale", 1 ), 0.0f ) );
        ASSERT_TRUE( cook.GetText( "pbs", "Plain", "detail_diffuse3", "texture" ).IsNULLOrEmpty() );

        // normal map and emission
        ASSERT_TRUE( cook.GetText( "pbs", "Bumpy", "normal", "texture" ).HasSubstr( "normal" ) >= 0 && IsNearValue( cook.GetNumber( "pbs", "Bumpy", "normal", "value" ), 1.0f ) );
        ASSERT_TRUE( cook.GetText( "pbs", "Glow", "emissive", "texture" ).HasSubstr( "emissive" ) >= 0 );
        ASSERT_TRUE( IsNearValue( cook.GetListValue( "pbs", "Dim", "emissive", "value", 1 ), 0.5f ) && cook.GetText( "pbs", "Dim", "emissive", "texture" ) == cook.GetText( "pbs", "Glow", "emissive", "texture" ) );
        ASSERT_TRUE( IsNearValue( cook.GetListValue( "pbs", "Hot", "emissive", "value", 2 ), 1.2f ) && cook.GetText( "pbs", "Hot", "emissive", "texture" ).IsNULLOrEmpty() );
        ASSERT_TRUE( cook.GetText( "pbs", "Plain", "emissive", "texture" ).IsNULLOrEmpty() );

        // alpha test, two sides, blending
        CORE::CDataNode::TVariantVector alphaTest;
        ASSERT_TRUE( cook.Get( "pbs", "Leaf" ).GetValuesOfChildByName( "alpha_test", alphaTest ) && alphaTest.size() == 3 );
        if ( 3 == alphaTest.size() )
            ASSERT_TRUE( "greater" == alphaTest[ 0 ].AsString() && IsNearValue( alphaTest[ 1 ].AsFloat32(), 0.35f ) );
        ASSERT_TRUE( cook.Get( "pbs", "Leaf" ).GetAttributeValueOrChildValueByName( "two_sided" ).AsBool( false ) );
        ASSERT_TRUE( "true" == cook.GetBlockValue( "pbs", "Leaf", "blendblock", "blendblocks", "alpha_to_coverage" ) );
        ASSERT_TRUE( cook.GetText( "pbs", "Plain", GUCEF_NULL, "blendblock" ).IsNULLOrEmpty() );
        ASSERT_TRUE( "Fade" == cook.GetText( "pbs", "Glass", "transparency", "mode" ) && IsNearValue( cook.GetNumber( "pbs", "Glass", "transparency", "value" ), 0.5f ) );
        ASSERT_TRUE( "false" == cook.GetBlockValue( "pbs", "Glass", "macroblock", "macroblocks", "depth_write" ) );
        ASSERT_TRUE( IsNearValue( cook.GetNumber( "pbs", "Coat", "clear_coat", "value" ), 0.5f ) );

        // reflectance and transmission
        ASSERT_TRUE( "specular_ogre" == cook.GetText( "pbs", "Water", GUCEF_NULL, "workflow" ) && "coeff" == cook.GetText( "pbs", "Water", "fresnel", "mode" ) );
        ASSERT_TRUE( IsNearValue( cook.GetNumber( "pbs", "Water", "fresnel", "value" ), 0.0200593f ) && IsNearValue( cook.GetNumber( "pbs", "Water", "roughness", "value" ), CHlmsMaterialWriter::MinimumRoughness ) );
        ASSERT_TRUE( "Transparent" == cook.GetText( "pbs", "Window", "transparency", "mode" ) && IsNearValue( cook.GetNumber( "pbs", "Window", "transparency", "value" ), 0.25f ) );

        // detail maps
        ASSERT_TRUE( "Multiply2x" == cook.GetText( "pbs", "Woven", "detail_diffuse0", "mode" ) && IsNearValue( cook.GetListValue( "pbs", "Woven", "detail_diffuse0", "scale", 0 ), 8.0f ) );
        ASSERT_TRUE( IsNearValue( cook.GetNumber( "pbs", "Woven", "detail_normal0", "value" ), 0.5f ) && IsNearValue( cook.GetListValue( "pbs", "Woven", "detail_normal0", "scale", 1 ), 6.0f ) );
        ASSERT_TRUE( cook.ReadTexel( "pbs", "Woven", "detail_weight", texel, channels ) && 128 == texel[ 0 ] );

        // every texture is a file that is there, named once
        const CORE::CString::StringVector& references = cook.GetWriter().GetReferences();
        ASSERT_FALSE( references.empty() );
        for ( size_t r=0; r<references.size(); ++r )
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( references[ r ] ) );
        ASSERT_TRUE( 0 == CountReportedErrors( cook.GetReport() ) );

        // maps with one value become the values of the material
        CAssetScene evenScene;
        BuildMoreMaterials( evenScene );
        evenScene.textures[ 1 ].sources[ 0 ] = CORE::CString( TextureFolder ) + "/even.png";
        CMaterialCook even( evenScene );
        ASSERT_TRUE( even.CookAll() );
        ASSERT_TRUE( even.GetText( "pbs", "Metal", "roughness", "texture" ).IsNULLOrEmpty() && even.GetText( "pbs", "Metal", "metalness", "texture" ).IsNULLOrEmpty() );
        ASSERT_TRUE( even.GetText( "pbs", "Metal", "detail_diffuse3", "texture" ).IsNULLOrEmpty() );
        ASSERT_TRUE( IsNearValue( even.GetNumber( "pbs", "Metal", "roughness", "value" ), 128.0f / 255.0f ) && IsNearValue( even.GetNumber( "pbs", "Metal", "metalness", "value" ), 64.0f / 255.0f ) );
        ASSERT_TRUE( IsNearValue( even.GetNumber( "pbs", "Factored", "metalness", "value" ), 32.0f / 255.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Two materials with one metal-roughness texture and a normal map each, and two without that texture */
static void
TestReliefInRoughness( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Materials: the roughness of a material with a normal map has the relief of that map, with the factor in the texels" )
    try
    {
        CAssetScene scene;
        const CORE::CString folder = CORE::CString( TextureFolder ) + "/";
        const char* const files[ 3 ] = { "orm.png", "relief0.png", "relief1.png" };
        for ( UInt32 t=0; t<3; ++t )
        {
            CAssetTexture texture;
            texture.name = files[ t ];
            texture.usage = 0 == t ? TEXTUREUSAGE_MASK : TEXTUREUSAGE_NORMAL;
            texture.sources.push_back( folder + files[ t ] );
            scene.textures.push_back( texture );
            if ( 0 == t )
                continue;
            // the normals lean to one side and the other from texel to texel
            IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 16, 16, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
            UInt8* texels = static_cast< UInt8* >( picture->GetDataPtr() );
            const UInt8 lean = (UInt8) ( 40 * t );
            for ( UInt32 i=0; i<16*16; ++i )
            {
                texels[ i * 4 ] = (UInt8) ( 0 == i % 2 ? 128 + lean : 128 - lean );
                texels[ i * 4 + 1 ] = 128;
                texels[ i * 4 + 2 ] = (UInt8) ( 128.0f + sqrtf( 127.0f * 127.0f - (Float32) lean * lean ) );
                texels[ i * 4 + 3 ] = 255;
            }
            ASSERT_TRUE( CTextureBaker::SavePng( folder + files[ t ], *picture ) );
        }
        const char* const names[ 5 ] = { "PairA", "PairB", "Even", "Rough", "Apart" };
        for ( UInt32 m=0; m<5; ++m )
        {
            CAssetMaterial material;
            material.name = names[ m ];
            material.metallicFactor = 0.0f;
            material.roughnessFactor = 3 == m ? 1.0f : 0.5f;
            material.normalTexture = CAssetTextureReference( 0 == m ? 1 : 2 );
            if ( m < 2 || 4 == m )
                material.metallicRoughnessTexture = CAssetTextureReference( 0, 4 == m ? 1u : 0u );
            scene.materials.push_back( material );
        }
        // the mipmaps have the relief, and block compressed textures have mipmaps
        const char* const plugins[ 2 ] = { "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC" };
        for ( UInt32 p=0; p<2; ++p )
            ASSERT_TRUE( LoadCookTestPlugin( plugins[ p ], ReliefPluginGroup ) );
        CMaterialCook cook( scene, "work/material/relief" );
        ASSERT_TRUE( cook.CookAll() && 0 == CountReportedErrors( cook.GetReport() ) );
        CORE::CString textures[ 5 ];
        for ( UInt32 m=0; m<5; ++m )
            textures[ m ] = cook.GetText( "pbs", names[ m ], "roughness", "texture" );
        for ( UInt32 m=0; m<3; ++m )
        {
            ASSERT_TRUE( textures[ m ].HasSubstr( ".roughness.dds" ) > 0 && IsNearValue( cook.GetNumber( "pbs", names[ m ], "roughness", "value" ), 1.0f ) );
            ASSERT_TRUE( textures[ m ] != textures[ ( m + 1 ) % 3 ] );
        }
        ASSERT_TRUE( textures[ 3 ].IsNULLOrEmpty() && IsNearValue( cook.GetNumber( "pbs", "Rough", "roughness", "value" ), 1.0f ) );
        // a factor of the scene that is in the texels is no part of the value of the datablock
        const ASSETCOOKER::OGRECOMMON::CMaterialFactors::TTargetVector* targets = cook.GetWriter().GetFactors().Find( 2, SFX::CLevelSequenceDefinition::RoughnessFactor, 0 );
        ASSERT_TRUE( GUCEF_NULL != targets && !targets->empty() );
        if ( GUCEF_NULL != targets && !targets->empty() )
            ASSERT_TRUE( IsNearValue( (*targets)[ 0 ].GetScale(), 2.0f ) );
        ASSERT_TRUE( !textures[ 4 ].IsNULLOrEmpty() && IsNearValue( cook.GetNumber( "pbs", "Apart", "roughness", "value" ), 0.5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( ReliefPluginGroup );
}

/*-------------------------------------------------------------------------*/

static void
TestUnlitValues( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Materials: unlit materials and decals that blend are Unlit datablocks, on a skinned mesh PBS datablocks that only emit" )
    try
    {
        CAssetScene scene;
        BuildMoreMaterials( scene );
        CMaterialCook cook( scene );
        ASSERT_TRUE( cook.CookAll() );
        ASSERT_TRUE( cook.GetText( "unlit", "Sign", "diffuse_map0", "texture" ).HasSubstr( "albedo" ) >= 0 && IsNearValue( cook.GetNumber( "unlit", "Sign", "diffuse_map0", "uv" ), 1.0f ) );
        ASSERT_TRUE( "none" == cook.GetBlockValue( "unlit", "Sign", "macroblock", "macroblocks", "cull_mode" ) );
        ASSERT_TRUE( GUCEF_NULL != cook.Get( "unlit", "Sign", "diffuse_map0" ).FindChild( "animate" ) );
        ASSERT_TRUE( "src_alpha" == cook.GetBlockValue( "unlit", "Spark", "blendblock", "blendblocks", "src_blend_factor" ) && "one" == cook.GetBlockValue( "unlit", "Spark", "blendblock", "blendblocks", "dst_blend_factor" ) );
        ASSERT_TRUE( "dst_colour" == cook.GetBlockValue( "unlit", "Stain", "blendblock", "blendblocks", "src_blend_factor" ) );
        // the colours of a stain have its alpha in them: 200 at an alpha of 128 / 255 in linear light
        UInt8 texel[ 4 ] = { 0, 0, 0, 0 };
        UInt32 channels = 0;
        ASSERT_TRUE( cook.ReadTexel( "unlit", "Stain", "diffuse_map0", texel, channels ) && 128 == texel[ 3 ] && texel[ 0 ] > 140 && texel[ 0 ] < 152 );

        // on a skinned mesh
        CAssetScene character;
        BuildCharacterScene( character, TextureFolder );
        ASSERT_TRUE( WriteTestPicture( CORE::CString( TextureFolder ) + "/skin.png", 50, 60, 70, 255 ) );
        character.materials[ 0 ].unlit = true;
        CMaterialCook skinned( character, "work/material/skinned" );
        ASSERT_TRUE( skinned.CookAll() );
        ASSERT_TRUE( skinned.GetText( "pbs", "Skin", "emissive", "texture" ).HasSubstr( "skin" ) >= 0 && IsNearValue( skinned.GetListValue( "pbs", "Skin", "diffuse", "value", 0 ), 0.0f ) );
        ASSERT_TRUE( IsNearValue( skinned.GetNumber( "pbs", "Skin", "fresnel", "value" ), 0.0f ) );
        ASSERT_FALSE( skinned.Get( "unlit", "Skin" ).HasChildren() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDocument( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Materials: the document is the same for the same materials, shares its state blocks, and has the material that draws nothing" )
    try
    {
        CAssetScene scene;
        BuildMoreMaterials( scene );
        CMaterialCook first( scene );
        CMaterialCook second( scene );
        ASSERT_TRUE( first.CookAll() && second.CookAll() );
        ASSERT_TRUE( first.GetWriter().GetText().ByteSize() > 1000 && first.GetWriter().GetText() == second.GetWriter().GetText() );
        ASSERT_TRUE( first.GetText( "pbs", "Glass", GUCEF_NULL, "macroblock" ) == first.GetText( "pbs", "Window", GUCEF_NULL, "macroblock" ) );
        ASSERT_TRUE( first.GetText( "pbs", "Bumpy", "normal", "sampler" ) == first.GetText( "pbs", "Glow", "emissive", "sampler" ) );

        first.GetWriter().AddHiddenMaterial( "hidden" );
        first.GetWriter().AddMaterial( "default", -1 );
        ASSERT_TRUE( first.Parse() && 18 == first.GetWriter().GetMaterialCount() );
        ASSERT_TRUE( "force_disabled" == first.GetBlockValue( "pbs", "hidden", "blendblock", "blendblocks", "blendmask" ) );
        ASSERT_TRUE( "false" == first.GetBlockValue( "pbs", "hidden", "macroblock", "macroblocks", "depth_write" ) );
        ASSERT_TRUE( IsNearValue( first.GetListValue( "pbs", "default", "diffuse", "value", 0 ), 1.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Reads the document of all materials into the HLMS of OgreNext and compares the datablocks */
static void
CheckDatablocks( const CORE::CString& text )
{GUCEF_TRACE;

    Ogre::HlmsManager* manager = Ogre::Root::getSingleton().getHlmsManager();
    const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
    Ogre::String copy = text.STL_String();
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( "asset.material.json", &copy[ 0 ], copy.size(), false, true ) );
    manager->parseScript( stream, group );

    const char* const pbsNames[] = { "Plain", "Metal", "Factored", "Bumpy", "Glow", "Hot", "Leaf", "Glass", "Coat", "Dim", "Water", "Window", "Woven", "hidden" };
    for ( UInt32 n=0; n<14; ++n )
        ASSERT_TRUE( GUCEF_NULL != dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( pbsNames[ n ] ) ) );
    const char* const unlitNames[] = { "Sign", "Spark", "Stain" };
    for ( UInt32 n=0; n<3; ++n )
        ASSERT_TRUE( GUCEF_NULL != dynamic_cast< Ogre::HlmsUnlitDatablock* >( manager->getDatablockNoDefault( unlitNames[ n ] ) ) );

    const Ogre::HlmsPbsDatablock* plain = dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( "Plain" ) );
    if ( GUCEF_NULL != plain )
    {
        ASSERT_TRUE( plain->getDiffuse().positionEquals( Ogre::Vector3( 0.8f, 0.7f, 0.6f ), 1.0e-3f ) );
        ASSERT_TRUE( IsNearValue( plain->getRoughness(), 0.75f ) && IsNearValue( plain->getMetalness(), 0.25f ) );
        ASSERT_TRUE( Ogre::HlmsPbsDatablock::MetallicWorkflow == plain->getWorkflow() );
        ASSERT_TRUE( GUCEF_NULL != plain->getTexture( Ogre::PBSM_DIFFUSE ) && 1 == plain->getTextureUvSource( Ogre::PBSM_DIFFUSE ) );
        ASSERT_TRUE( GUCEF_NULL == plain->getTexture( Ogre::PBSM_NORMAL ) );
    }
    const Ogre::HlmsPbsDatablock* metal = dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( "Metal" ) );
    if ( GUCEF_NULL != metal )
        ASSERT_TRUE( GUCEF_NULL != metal->getTexture( Ogre::PBSM_ROUGHNESS ) && GUCEF_NULL != metal->getTexture( Ogre::PBSM_METALLIC ) );
    const Ogre::HlmsPbsDatablock* leaf = dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( "Leaf" ) );
    if ( GUCEF_NULL != leaf )
        ASSERT_TRUE( Ogre::CMPF_GREATER == leaf->getAlphaTest() && IsNearValue( leaf->getAlphaTestThreshold(), 0.35f ) && leaf->getTwoSidedLighting() );
    const Ogre::HlmsPbsDatablock* glass = dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( "Glass" ) );
    if ( GUCEF_NULL != glass )
        ASSERT_TRUE( Ogre::HlmsPbsDatablock::Fade == glass->getTransparencyMode() && IsNearValue( glass->getTransparency(), 0.5f ) && glass->getBlendblock()->isAutoTransparent() && !glass->getMacroblock()->mDepthWrite );
    const Ogre::HlmsPbsDatablock* hot = dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( "Hot" ) );
    if ( GUCEF_NULL != hot )
        ASSERT_TRUE( hot->getEmissive().positionEquals( Ogre::Vector3( 0.4f, 0.8f, 1.2f ), 1.0e-3f ) );
    const Ogre::HlmsPbsDatablock* coat = dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( "Coat" ) );
    if ( GUCEF_NULL != coat )
        ASSERT_TRUE( IsNearValue( coat->getClearCoat(), 0.5f ) );
    const Ogre::HlmsPbsDatablock* water = dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( "Water" ) );
    if ( GUCEF_NULL != water )
        ASSERT_TRUE( Ogre::HlmsPbsDatablock::SpecularWorkflow == water->getWorkflow() && IsNearValue( water->getFresnel().x, 0.0200593f ) );
    const Ogre::HlmsPbsDatablock* woven = dynamic_cast< Ogre::HlmsPbsDatablock* >( manager->getDatablockNoDefault( "Woven" ) );
    if ( GUCEF_NULL != woven )
        ASSERT_TRUE( GUCEF_NULL != woven->getTexture( Ogre::PBSM_DETAIL0_NM ) && GUCEF_NULL != woven->getTexture( Ogre::PBSM_DETAIL_WEIGHT ) && IsNearValue( woven->getDetailMapOffsetScale( 0 ).z, 8.0f ) );
    const Ogre::HlmsUnlitDatablock* sign = dynamic_cast< Ogre::HlmsUnlitDatablock* >( manager->getDatablockNoDefault( "Sign" ) );
    if ( GUCEF_NULL != sign )
    {
        const Ogre::Vector4 corner = sign->getAnimationMatrix( 0 ) * Ogre::Vector4( 1.0f, 1.0f, 0.0f, 1.0f );
        ASSERT_TRUE( IsNearValue( corner.x, 2.25f ) && IsNearValue( corner.y, 4.5f ) && 1 == sign->getTextureUvSource( 0 ) );
        ASSERT_TRUE( Ogre::CULL_NONE == sign->getMacroblock()->mCullMode );
    }
}

/*-------------------------------------------------------------------------*/

static void
TestDatablocks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Materials: OgreNext reads the document into datablocks with the values of the materials" )
    try
    {
        CAssetScene scene;
        BuildMoreMaterials( scene );
        CMaterialCook cook( scene );
        ASSERT_TRUE( cook.CookAll() );
        cook.GetWriter().AddHiddenMaterial( "hidden" );

        ASSERT_TRUE( GUCEF_NULL != PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() );
        CORE::CDataNode config;
        CORE::CDataNode* group = config.AddChild( "PluginGroup" );
        group->SetAttribute( "GroupName", CORE::CString( EnginePluginGroup ) );
        group->SetAttribute( "LoadImmediately", true );
        const char* const plugins[] = { "OgreNextRenderSystem_NULL", "OgreNextPlugin_GucefVFS" };
        for ( UInt32 p=0; p<2; ++p )
        {
            const CORE::CString name( plugins[ p ] );
            CORE::CDataNode* entry = group->AddChild( "PluginMetaData" );
            entry->SetAttribute( "Description", name );
            entry->SetAttribute( "Path", CORE::CString( "$MODULEDIR$" ) );
            entry->SetAttribute( "Filename", name );
            entry->SetAttribute( "AltFilename", name + "_d" );
            entry->SetAttribute( "Type", CORE::CString( "OgreNextPlugin" ) );
            entry->SetAttribute( "LoadFailAllowed", false );
        }
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        ASSERT_TRUE( pluginControl.LoadConfig( config ) );
        PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
        bool ready = rootSetup.InitialiseRoot( "Null" ) && GUCEF_NULL != Ogre::Root::getSingletonPtr();
        ready = ready && GUCEF_NULL != Ogre::Root::getSingleton().createRenderWindow( "MaterialTestWindow", 64, 64, false ) && rootSetup.RegisterHlms();
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                CheckDatablocks( cook.GetWriter().GetText() );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not read the document: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        pluginControl.UnloadPluginGroup( EnginePluginGroup );
        pluginControl.ClearMetaDataFromGroup( EnginePluginGroup );
        PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextMaterialTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Materials" );
    GUCEF_TESTFW_TESTCASE( "Materials: the pictures of the tests are written" )
    try
    {
        ASSERT_TRUE( WriteTexturesOfMaterials() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    TestPbsValues();
    TestReliefInRoughness();
    TestUnlitValues();
    TestDocument();
    TestDatablocks();
}

/*-------------------------------------------------------------------------*/
