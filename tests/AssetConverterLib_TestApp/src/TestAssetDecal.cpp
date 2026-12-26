/*
 *  AssetConverterLib_TestApp: Tests of the decals and decal materials of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETDECAL_H
#include "AssetConverterLib_CAssetDecal.h"
#define ASSETCONVERTERLIB_CASSETDECAL_H
#endif /* ASSETCONVERTERLIB_CASSETDECAL_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetDecal.h"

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

/** The system of the static meshes of Unreal packs: +X right, +Z up, -Y forward, centimetres */
MATH::CCoordinateSystem
MakeStaticMeshSystem( void )
{
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
}

CAssetDecal
MakeDecal( void )
{
    CAssetDecal decal;
    decal.name = "Stain";
    decal.material = 1;
    decal.size[ 0 ] = 2.56f; decal.size[ 1 ] = 5.12f; decal.size[ 2 ] = 5.12f;
    decal.offset[ 2 ] = 1.28f;
    decal.uvScale[ 0 ] = 2.0f; decal.uvScale[ 1 ] = 0.5f;
    decal.uvOffset[ 0 ] = 0.25f; decal.uvOffset[ 1 ] = 0.75f;
    decal.sortOrder = -3;
    decal.opacity = 0.8f;
    decal.fadeScreenSize = 0.01f;
    decal.fadeStartDelay = 1.5f;
    decal.fadeDuration = 4.0f;
    decal.drawDistance = 1000.0f;
    decal.fadeScale = 0.75f;
    decal.startAngleFade = 30.0f;
    decal.endAngleFade = 60.0f;
    decal.affects = CAssetDecal::AFFECTS_BASECOLOUR | CAssetDecal::AFFECTS_NORMAL | CAssetDecal::AFFECTS_ROUGHNESS;
    decal.affectsTransparency = true;
    decal.layerMask = 5;
    return decal;
}

bool
HasDecalValues( const CAssetDecal& decal )
{
    return "Stain" == decal.name && 1 == decal.material &&
           Near( 2.56f, decal.size[ 0 ] ) && Near( 5.12f, decal.size[ 1 ] ) && Near( 5.12f, decal.size[ 2 ] ) &&
           Near( 0.0f, decal.offset[ 0 ] ) && Near( 0.0f, decal.offset[ 1 ] ) && Near( 1.28f, decal.offset[ 2 ] ) &&
           Near( 2.0f, decal.uvScale[ 0 ] ) && Near( 0.5f, decal.uvScale[ 1 ] ) && Near( 0.25f, decal.uvOffset[ 0 ] ) && Near( 0.75f, decal.uvOffset[ 1 ] ) &&
           -3 == decal.sortOrder && Near( 0.8f, decal.opacity ) && Near( 0.01f, decal.fadeScreenSize ) && Near( 1.5f, decal.fadeStartDelay ) &&
           Near( 4.0f, decal.fadeDuration ) && Near( 1000.0f, decal.drawDistance ) && Near( 0.75f, decal.fadeScale ) &&
           Near( 30.0f, decal.startAngleFade ) && Near( 60.0f, decal.endAngleFade ) && 7 == decal.affects && decal.affectsTransparency && 5 == decal.layerMask;
}

CAssetMaterial
MakeDecalMaterial( const char* name )
{
    CAssetMaterial material;
    material.m_name = name;
    material.m_domain = CAssetMaterial::DOMAIN_DECAL;
    material.m_decalBlend = CAssetMaterial::DECALBLEND_STAIN;
    material.m_decalAffects = CAssetDecal::AFFECTS_BASECOLOUR | CAssetDecal::AFFECTS_NORMAL | CAssetDecal::AFFECTS_ROUGHNESS;
    material.m_alphaMode = ALPHAMODE_BLEND;
    material.m_emissiveExposureWeight = 0.5f;
    return material;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetDecalTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Decal: every field survives Serialize and Deserialize, also through the JSON text" )
    try
    {
        const CAssetDecal decal = MakeDecal();
        CORE::CDataNode node( "decal", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( decal.Serialize( node ) );
        CAssetDecal back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( HasDecalValues( back ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetDecal fromText;
        ASSERT_TRUE( fromText.Deserialize( parsed ) );
        ASSERT_TRUE( HasDecalValues( fromText ) );

        // the defaults write only the name and the material
        CAssetDecal plain;
        CORE::CDataNode plainNode( "decal", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plain.Serialize( plainNode ) );
        ASSERT_TRUE( 2 == plainNode.GetAttCount() && !plainNode.HasChildren() );
        CAssetDecal plainBack;
        ASSERT_TRUE( plainBack.Deserialize( plainNode ) );
        ASSERT_TRUE( -1 == plainBack.material && Near( 1.0f, plainBack.size[ 2 ] ) && 0xFFFFFFFFu == plainBack.layerMask && CAssetDecal::AffectsDefault == plainBack.affects );
        ASSERT_TRUE( Near( 180.0f, plainBack.startAngleFade ) && Near( 1.0f, plainBack.opacity ) && Near( 1.0f, plainBack.uvScale[ 0 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal: a decal material keeps its domain, blend, affects and exposure weight, a surface material writes none of them" )
    try
    {
        const CAssetMaterial material = MakeDecalMaterial( "Dirt" );
        CORE::CDataNode node( "material", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( material.Serialize( node ) );
        ASSERT_TRUE( "decal" == node.GetAttributeValueOrChildValueByName( "domain" ).AsString() && "stain" == node.GetAttributeValueOrChildValueByName( "decalBlend" ).AsString() );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetMaterial back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( CAssetMaterial::DOMAIN_DECAL == back.m_domain && CAssetMaterial::DECALBLEND_STAIN == back.m_decalBlend && 7 == back.m_decalAffects );
        ASSERT_TRUE( Near( 0.5f, back.m_emissiveExposureWeight ) && ALPHAMODE_BLEND == back.m_alphaMode );
        ASSERT_FALSE( material.HasSameAppearance( CAssetMaterial() ) );
        CAssetMaterial other = material;
        ASSERT_TRUE( material.HasSameAppearance( other ) );
        other.m_decalBlend = CAssetMaterial::DECALBLEND_EMISSIVE;
        ASSERT_FALSE( material.HasSameAppearance( other ) );
        other = material;
        other.m_emissiveExposureWeight = 1.0f;
        ASSERT_FALSE( material.HasSameAppearance( other ) );

        CAssetMaterial surface;
        CORE::CDataNode surfaceNode( "material", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( surface.Serialize( surfaceNode ) );
        ASSERT_FALSE( surfaceNode.IsAttribute( "domain" ) || surfaceNode.IsAttribute( "decalBlend" ) || surfaceNode.IsAttribute( "decalAffects" ) || surfaceNode.IsAttribute( "emissiveExposureWeight" ) );

        CAssetMaterial::EDecalBlend blend = CAssetMaterial::DECALBLEND_TRANSLUCENT;
        ASSERT_TRUE( CAssetMaterial::FindDecalBlend( "alphaComposite", blend ) && CAssetMaterial::DECALBLEND_ALPHACOMPOSITE == blend );
        ASSERT_FALSE( CAssetMaterial::FindDecalBlend( "other", blend ) );
        ASSERT_TRUE( CAssetMaterial::DECALBLEND_ALPHACOMPOSITE == blend && "emissive" == CORE::CString( CAssetMaterial::GetDecalBlendName( CAssetMaterial::DECALBLEND_EMISSIVE ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal: the sidecar lists the decals with their material names and the summary counts them" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 child = scene.AddNode( "Wall.decal", 0 );
        scene.m_materials.push_back( CAssetMaterial() );
        scene.m_materials.push_back( MakeDecalMaterial( "Dirt" ) );
        scene.m_decals.push_back( MakeDecal() );
        scene.m_nodes[ child ].decal = 0;

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        const CORE::CDataNode* list = parsed.FindChild( "decals" );
        ASSERT_TRUE( GUCEF_NULL != list && "Dirt" == list->GetFirstChild()->GetAttributeValueOrChildValueByName( "materialName" ).AsString() );
        CAssetDecal::TDecalVector decals;
        ASSERT_TRUE( CConversionSidecar::ReadDecals( parsed, decals ) && 1 == decals.size() && HasDecalValues( decals[ 0 ] ) );
        const CORE::CDataNode* summary = parsed.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 1 == summary->GetAttributeValueOrChildValueByName( "decals" ).AsUInt32( 0 ) );
        CAssetSceneSummary counts;
        counts.Compute( scene );
        ASSERT_TRUE( 1 == counts.decalCount && 0 == counts.lookVolumeCount );

        // the materials of the sidecar carry the decal facts
        const CORE::CDataNode* materials = parsed.FindChild( "materials" );
        ASSERT_TRUE( GUCEF_NULL != materials );
        CAssetMaterial material;
        ASSERT_TRUE( material.Deserialize( *materials->GetFirstChild()->GetNext() ) );
        ASSERT_TRUE( CAssetMaterial::DOMAIN_DECAL == material.m_domain && 7 == material.m_decalAffects );

        // a scene without decals writes no list
        CAssetScene plain;
        plain.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "decals" ) );
        CAssetDecal::TDecalVector none;
        ASSERT_TRUE( CConversionSidecar::ReadDecals( plainSidecar, none ) && none.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal: the normaliser scales the size, the offset and the draw distance from centimetres to metres" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MakeStaticMeshSystem();
        scene.AddNode( "Root" );
        CAssetDecal decal;
        decal.size[ 0 ] = 512.0f; decal.size[ 1 ] = 256.0f; decal.size[ 2 ] = 128.0f;
        decal.offset[ 2 ] = 64.0f;
        decal.drawDistance = 100000.0f;
        decal.opacity = 0.5f;
        decal.uvScale[ 0 ] = 3.0f;
        scene.m_decals.push_back( decal );
        CConversionReport report;
        report.SelectAsset( "decal.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( Near( 5.12f, scene.m_decals[ 0 ].size[ 0 ] ) && Near( 2.56f, scene.m_decals[ 0 ].size[ 1 ] ) && Near( 1.28f, scene.m_decals[ 0 ].size[ 2 ] ) );
        ASSERT_TRUE( Near( 0.64f, scene.m_decals[ 0 ].offset[ 2 ] ) && Near( 1000.0f, scene.m_decals[ 0 ].drawDistance ) );
        ASSERT_TRUE( Near( 0.5f, scene.m_decals[ 0 ].opacity ) && Near( 3.0f, scene.m_decals[ 0 ].uvScale[ 0 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal: cloning a node with a decal shares the decal index, removing materials follows the decal material" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 holder = scene.AddNode( "Holder", 0 );
        const UInt32 decalNode = scene.AddNode( "Holder.decal", holder );
        scene.m_materials.push_back( CAssetMaterial() );
        scene.m_materials.push_back( MakeDecalMaterial( "Dirt" ) );
        scene.m_materials.push_back( CAssetMaterial() );
        CAssetDecal decal;
        decal.material = 1;
        scene.m_decals.push_back( decal );
        scene.m_nodes[ decalNode ].decal = 0;

        UInt32 copy = 0;
        ASSERT_TRUE( scene.CloneSubtree( holder, 0, copy ) );
        const Int32 copiedDecalNode = scene.FindNode( "Holder.decal" );
        ASSERT_TRUE( copiedDecalNode >= 0 );
        UInt32 decalNodes = 0;
        for ( size_t n=0; n<scene.m_nodes.size(); ++n )
            if ( 0 == scene.m_nodes[ n ].decal )
                ++decalNodes;
        ASSERT_TRUE( 2 == decalNodes && 1 == scene.m_decals.size() );

        // unused materials: the surface materials go, the decal material stays and its index follows
        ASSERT_TRUE( 2 == scene.RemoveUnusedMaterials() );
        ASSERT_TRUE( 1 == scene.m_materials.size() && CAssetMaterial::DOMAIN_DECAL == scene.m_materials[ 0 ].m_domain && 0 == scene.m_decals[ 0 ].material );

        // a replaced material is followed too
        scene.m_materials.push_back( MakeDecalMaterial( "Other" ) );
        scene.ReplaceMaterial( 0, 1 );
        ASSERT_TRUE( 1 == scene.m_decals[ 0 ].material );
        CAssetScene::TUInt32Set removeFirst;
        removeFirst.insert( 0 );
        ASSERT_TRUE( 1 == scene.RemoveMaterials( removeFirst ) && 0 == scene.m_decals[ 0 ].material );
        CAssetScene::TUInt32Set removeLast;
        removeLast.insert( 0 );
        ASSERT_TRUE( 1 == scene.RemoveMaterials( removeLast ) && -1 == scene.m_decals[ 0 ].material );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal: a decal node that is removed leaves the node indices of the other decal nodes right" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 first = scene.AddNode( "A.decal", 0 );
        const UInt32 second = scene.AddNode( "B.decal", 0 );
        scene.m_decals.push_back( CAssetDecal() );
        scene.m_decals.push_back( CAssetDecal() );
        scene.m_nodes[ first ].decal = 0;
        scene.m_nodes[ second ].decal = 1;
        CAssetScene::TUInt32Set remove;
        remove.insert( first );
        ASSERT_TRUE( 1 == scene.RemoveNodes( remove ) );
        ASSERT_TRUE( 2 == scene.m_nodes.size() && "B.decal" == scene.m_nodes[ 1 ].name && 1 == scene.m_nodes[ 1 ].decal );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
