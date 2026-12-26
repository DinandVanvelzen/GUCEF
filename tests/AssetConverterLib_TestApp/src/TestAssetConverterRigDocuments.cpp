/*
 *  AssetConverterLib_TestApp: Tests of the rig documents of the intermediate model (WS17g) and of the sync markers (WS17n1)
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

#include <math.h>

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetRigDocument.h"
#include "AssetConverterLib_CAssetRigDocumentExporter.h"
#include "AssetConverterLib_CAssetSyncMarker.h"
#include "AssetConverterLib_CAssetNormaliser.h"
#include "AssetConverterLib_CAssetKindRegistry.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CConversionSidecar.h"
#include "AssetConverterLib_CDataFileCodec.h"

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterRigDocuments.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The items of the report of the given kind whose message holds the text; an empty text matches every item */
static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{GUCEF_TRACE;

    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && ( text.IsNULLOrEmpty() || entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 ) )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** An IK rig of 3 bones in centimetres with Z up: root, pelvis at 100, foot at 50; a chain, a goal and a full body IK solver with a limited axis */
static bool
SerializeTestRig( CORE::CDataNode& out )
{GUCEF_TRACE;

    ANIMATION::CIkRigDefinition rig;
    ANIMATION::CIkRigDefinition::SBone root;
    root.name = "root";
    root.parent = -1;
    rig.bones.push_back( root );
    ANIMATION::CIkRigDefinition::SBone pelvis;
    pelvis.name = "pelvis";
    pelvis.parent = 0;
    pelvis.refGlobal.position = MATH::TFloat32Vector3D( 0.0f, 0.0f, 100.0f );
    rig.bones.push_back( pelvis );
    ANIMATION::CIkRigDefinition::SBone foot;
    foot.name = "foot";
    foot.parent = 1;
    foot.refGlobal.position = MATH::TFloat32Vector3D( 0.0f, 0.0f, 50.0f );
    rig.bones.push_back( foot );
    rig.retargetRoot = "pelvis";
    ANIMATION::CIkRigDefinition::SChain chain;
    chain.name = "Leg";
    chain.start = "pelvis";
    chain.end = "foot";
    chain.goal = "foot_goal";
    rig.chains.push_back( chain );
    ANIMATION::CIkRigDefinition::SGoal goal;
    goal.name = "foot_goal";
    goal.bone = "foot";
    rig.goals.push_back( goal );

    CORE::CDataNode solver( "solver", GUCEF_DATATYPE_OBJECT );
    solver.SetAttribute( "type", "fullBodyIK" );
    solver.SetAttribute( "enabled", true );
    solver.SetAttribute( "rootBone", "pelvis" );
    CORE::CDataNode* goals = solver.AddChild( "goals", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* goalNode = goals->AddChild( "goal", GUCEF_DATATYPE_OBJECT );
    goalNode->SetAttribute( "goal", "foot_goal" );
    goalNode->SetAttribute( "bone", "foot" );
    CORE::CDataNode* bones = solver.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* bone = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
    bone->SetAttribute( "bone", "foot" );
    bone->SetAttribute( "z", "limited" );
    bone->SetAttribute( "minZ", 10.0f );
    bone->SetAttribute( "maxZ", 50.0f );
    bone->SetAttribute( "usePreferredAngles", true );
    CORE::CDataNode* preferred = bone->AddChild( "preferredAngles", GUCEF_DATATYPE_ARRAY );
    preferred->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( 0.0f ) );
    preferred->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( 0.0f ) );
    preferred->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( 90.0f ) );
    rig.solvers.push_back( solver );
    return rig.Serialize( out, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

static void
AddVector( CORE::CDataNode& node, const char* name, Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( x ) );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( y ) );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( z ) );
}

/*-------------------------------------------------------------------------*/

/** A retargeter in centimetres: a target pose offset, a pelvis motion, speed planting and stride warping operation; the rigs are named as the importer names them */
static bool
SerializeTestRetargeter( CORE::CDataNode& out )
{GUCEF_TRACE;

    ANIMATION::CRetargeterDefinition retargeter;
    retargeter.targetPose.name = "Default Pose";
    retargeter.targetPose.rootTranslationOffset = MATH::TFloat32Vector3D( 0.0f, 0.0f, 20.0f );
    retargeter.sourcePose.name = "Default Pose";
    ANIMATION::CRetargeterDefinition::SChainPair pair;
    pair.source = "Leg";
    pair.target = "Leg";
    retargeter.chainMap.push_back( pair );

    ANIMATION::CRetargeterDefinition::SOp pelvis;
    pelvis.type = ANIMATION::CRetargeterDefinition::TypePelvisMotion;
    pelvis.name = "Pelvis";
    AddVector( pelvis.settings, "translationOffset", 0.0f, 0.0f, 10.0f );
    retargeter.ops.push_back( pelvis );
    ANIMATION::CRetargeterDefinition::SOp speed;
    speed.type = ANIMATION::CRetargeterDefinition::TypeSpeedPlanting;
    speed.name = "Planting";
    speed.settings.SetAttribute( "speedThreshold", 15.0f );
    retargeter.ops.push_back( speed );
    ANIMATION::CRetargeterDefinition::SOp stride;
    stride.type = ANIMATION::CRetargeterDefinition::TypeStrideWarping;
    stride.name = "Stride";
    stride.settings.SetAttribute( "forwardDirection", "y" );
    retargeter.ops.push_back( stride );

    if ( !retargeter.Serialize( out, CORE::CDataNodeSerializableSettings() ) )
        return false;
    out.SetAttribute( "sourceIkRig", "Content/Rigs/IK_A.uasset" );
    out.SetAttribute( "sourceIkRigObject", "IK_A" );
    return true;
}


void
PerformAssetConverterRigDocumentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.RigDocuments" );

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17g): a rig document starts empty, the three kinds are known and a scene starts without rig documents" )
    try
    {
        CAssetRigDocument document;
        ASSERT_TRUE( document.kind.IsNULLOrEmpty() && document.name.IsNULLOrEmpty() && document.references.empty() );
        ASSERT_TRUE( CAssetRigDocument::IsKnownKind( "ikrig" ) && CAssetRigDocument::IsKnownKind( "retargeter" ) && CAssetRigDocument::IsKnownKind( "rigprogram" ) );
        ASSERT_FALSE( CAssetRigDocument::IsKnownKind( "animgraph" ) );
        CAssetScene scene;
        ASSERT_TRUE( scene.m_rigDocuments.empty() );
        ASSERT_FALSE( CAssetRigDocumentExporter::AppliesTo( scene ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17g): an IK rig of an Unreal skeleton (cm, Z up) is normalised to metres and Y up, with the limits of its solver on the new axes" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_NEGATIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, 100.0 );
        CAssetRigDocument document;
        document.kind = CAssetRigDocument::KindIkRig;
        document.name = "IK_Test";
        ASSERT_TRUE( SerializeTestRig( document.document ) );
        scene.m_rigDocuments.push_back( document );
        CConversionReport report;
        report.SelectAsset( "Content/IK_Test.uasset" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );

        ANIMATION::CIkRigDefinition rig;
        ASSERT_TRUE( rig.Deserialize( scene.m_rigDocuments[ 0 ].document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 3 == rig.bones.size() );
        // 100 cm up (Z) is 1 m up (Y)
        ASSERT_TRUE( fabsf( rig.bones[ 1 ].refGlobal.position.y - 1.0f ) < 1.0e-5f && fabsf( rig.bones[ 1 ].refGlobal.position.x ) < 1.0e-5f && fabsf( rig.bones[ 1 ].refGlobal.position.z ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( rig.bones[ 2 ].refGlobal.position.y - 0.5f ) < 1.0e-5f );

        // the limit about the old Z axis (the up axis of the bone) is a limit about the new Y axis; the other axes stay free
        ASSERT_TRUE( 1 == rig.solvers.size() );
        const CORE::CDataNode* bones = rig.solvers[ 0 ].FindChild( "bones" );
        ASSERT_TRUE( GUCEF_NULL != bones && GUCEF_NULL != bones->GetFirstChild() );
        if ( GUCEF_NULL != bones && GUCEF_NULL != bones->GetFirstChild() )
        {
            const CORE::CDataNode& bone = *bones->GetFirstChild();
            ASSERT_TRUE( "limited" == ANIMATION::CProceduralSetup::ReadText( bone, "y" ) );
            ASSERT_TRUE( "limited" != ANIMATION::CProceduralSetup::ReadText( bone, "z" ) && "limited" != ANIMATION::CProceduralSetup::ReadText( bone, "x" ) );
            Float32 minimum = 0.0f, maximum = 0.0f;
            ANIMATION::CProceduralSetup::ReadNumber( bone, "minY", 0.0f, minimum );
            ANIMATION::CProceduralSetup::ReadNumber( bone, "maxY", 0.0f, maximum );
            ASSERT_TRUE( ( fabsf( minimum - 10.0f ) < 1.0e-4f && fabsf( maximum - 50.0f ) < 1.0e-4f ) || ( fabsf( minimum + 50.0f ) < 1.0e-4f && fabsf( maximum + 10.0f ) < 1.0e-4f ) );
            MATH::TFloat32Vector3D preferred;
            ASSERT_TRUE( ANIMATION::CProceduralSetup::ReadVector3( bone, "preferredAngles", MATH::TFloat32Vector3D(), preferred ) );
            ASSERT_TRUE( fabsf( preferred.x ) < 1.0e-4f && fabsf( preferred.z ) < 1.0e-4f && fabsf( fabsf( preferred.y ) - 90.0f ) < 1.0e-4f );
        }
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "rig document" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17h): the poses of the retarget sources of the rig facts are normalised to metres and Y up like a local node transform" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_NEGATIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, 100.0 );
        CORE::CDataNode* container = scene.m_rig.AddChild( "retargetSources", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* list = container->AddChild( "SrcA", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "bone", "pelvis" );
        static const Float32 translation[ 3 ] = { 0.0f, 0.0f, 100.0f };
        static const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        CORE::CDataNode* t = entry->AddChild( "translation", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 c=0; c<3; ++c )
            t->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( translation[ c ] ) );
        CORE::CDataNode* r = entry->AddChild( "rotation", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 c=0; c<4; ++c )
            r->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( rotation[ c ] ) );
        // an entry without a rotation is left as it is
        CORE::CDataNode* incomplete = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        incomplete->SetAttribute( "bone", "spine" );
        CORE::CDataNode* it = incomplete->AddChild( "translation", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 c=0; c<3; ++c )
            it->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( translation[ c ] ) );

        CConversionReport report;
        report.SelectAsset( "Content/SK_Test.uasset" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );

        const CORE::CDataNode* pelvis = scene.m_rig.FindChild( "retargetSources" )->FindChild( "SrcA" )->GetFirstChild();
        const CORE::CDataNode* moved = pelvis->FindChild( "translation" );
        ASSERT_TRUE( 3 == moved->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* x = moved->GetFirstChild();
        const CORE::CDataNode* y = x->GetNext();
        const CORE::CDataNode* z = y->GetNext();
        // 100 cm up (Z) is 1 m up (Y)
        ASSERT_TRUE( fabsf( x->GetValue().AsFloat32() ) < 1.0e-5f && fabsf( y->GetValue().AsFloat32() - 1.0f ) < 1.0e-5f && fabsf( z->GetValue().AsFloat32() ) < 1.0e-5f );
        const CORE::CDataNode* turned = pelvis->FindChild( "rotation" );
        ASSERT_TRUE( 4 == turned->GetNrOfDirectChildNodes() );
        // a rotation of the frame, not of the bone: the identity stays the identity, whatever the axes
        const CORE::CDataNode* w = turned->GetFirstChild()->GetNext()->GetNext()->GetNext();
        ASSERT_TRUE( fabsf( fabsf( w->GetValue().AsFloat32() ) - 1.0f ) < 1.0e-5f );
        const CORE::CDataNode* untouched = pelvis->GetNext()->FindChild( "translation" );
        ASSERT_TRUE( fabsf( untouched->GetFirstChild()->GetNext()->GetNext()->GetValue().AsFloat32() - 100.0f ) < 1.0e-5f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17g): a retargeter is normalised: root offsets, operation offsets, the speed threshold and the forward direction" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MATH::CCoordinateSystem( MATH::SIGNEDAXIS_NEGATIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, 100.0 );
        CAssetRigDocument document;
        document.kind = CAssetRigDocument::KindRetargeter;
        document.name = "RTG_Test";
        ASSERT_TRUE( SerializeTestRetargeter( document.document ) );
        scene.m_rigDocuments.push_back( document );
        CConversionReport report;
        report.SelectAsset( "Content/RTG_Test.uasset" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );

        ANIMATION::CRetargeterDefinition retargeter;
        ASSERT_TRUE( retargeter.Deserialize( scene.m_rigDocuments[ 0 ].document, CORE::CDataNodeSerializableSettings() ) );
        // the members the importer sets that the typed form does not hold stay
        ASSERT_TRUE( "Content/Rigs/IK_A.uasset" == scene.m_rigDocuments[ 0 ].document.GetAttributeValue( "sourceIkRig" ).AsString() );
        ASSERT_TRUE( "IK_A" == scene.m_rigDocuments[ 0 ].document.GetAttributeValue( "sourceIkRigObject" ).AsString() );
        // 20 cm up the root is 0.2 m up in Y
        ASSERT_TRUE( fabsf( retargeter.targetPose.rootTranslationOffset.y - 0.2f ) < 1.0e-5f && fabsf( retargeter.targetPose.rootTranslationOffset.x ) < 1.0e-5f );
        ASSERT_TRUE( 3 == retargeter.ops.size() );
        MATH::TFloat32Vector3D offset;
        ASSERT_TRUE( ANIMATION::CProceduralSetup::ReadVector3( retargeter.ops[ 0 ].settings, "translationOffset", MATH::TFloat32Vector3D(), offset ) );
        ASSERT_TRUE( fabsf( offset.y - 0.1f ) < 1.0e-5f && fabsf( offset.x ) < 1.0e-5f && fabsf( offset.z ) < 1.0e-5f );
        Float32 threshold = 0.0f;
        ANIMATION::CProceduralSetup::ReadNumber( retargeter.ops[ 1 ].settings, "speedThreshold", 0.0f, threshold );
        ASSERT_TRUE( fabsf( threshold - 0.15f ) < 1.0e-6f );
        // the forward direction: the old +Y (forward of the skeletal mesh system) is the new forward axis of the default system
        const CORE::CString direction = ANIMATION::CProceduralSetup::ReadText( retargeter.ops[ 2 ].settings, "forwardDirection" );
        ASSERT_TRUE( "z" == direction || "-z" == direction );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "rig document" ) );

        // a document that is no retargeter is left as it is and reported
        CAssetScene broken;
        broken.m_coordinateSystem = scene.m_rigDocuments.empty() ? MATH::CCoordinateSystem() : MATH::CCoordinateSystem( MATH::SIGNEDAXIS_NEGATIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, 100.0 );
        CAssetRigDocument bad;
        bad.kind = CAssetRigDocument::KindIkRig;
        bad.name = "Bad";
        bad.document.SetAttribute( "format", "ikrig" );
        bad.document.SetAttribute( "version", 1 );
        CORE::CDataNode* skeleton = bad.document.AddChild( "skeleton", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* bones = skeleton->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT )->SetAttribute( "name", "" );
        broken.m_rigDocuments.push_back( bad );
        CConversionReport brokenReport;
        brokenReport.SelectAsset( "Content/Bad.uasset" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( broken, brokenReport ) );
        ASSERT_TRUE( 1 == CountReportItems( brokenReport, REPORTITEM_WARNING, "rig document ikrig \"Bad\" was not converted" ) );
        ASSERT_TRUE( GUCEF_NULL == broken.m_rigDocuments[ 0 ].document.GetAttribute( "spaceConversionIncomplete" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17g): the exporter writes the documents next to the asset, validates them and gives a retargeter the paths of the IK rig files" )
    try
    {
        MakeWorkFolder( "rigdocexport" );
        CAssetScene scene;
        CAssetRigDocument rig;
        rig.kind = CAssetRigDocument::KindIkRig;
        rig.name = "IK_Test";
        ASSERT_TRUE( SerializeTestRig( rig.document ) );
        scene.m_rigDocuments.push_back( rig );
        CAssetRigDocument retargeter;
        retargeter.kind = CAssetRigDocument::KindRetargeter;
        retargeter.name = "RTG_Test";
        ASSERT_TRUE( SerializeTestRetargeter( retargeter.document ) );
        retargeter.document.SetAttribute( "targetIkRig", "Content/Rigs/IK_B.uasset" );
        retargeter.document.SetAttribute( "targetIkRigObject", "IK_B" );
        scene.m_rigDocuments.push_back( retargeter );

        CConversionReport report;
        report.SelectAsset( "Content/Rigs/RTG_Test.uasset" );
        ASSERT_TRUE( CAssetRigDocumentExporter::Export( scene, "work/rigdocexport", "Content/Rigs/RTG_Test.uasset", report ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );

        const CORE::CString rigPath = "work/rigdocexport/Content/Rigs/RTG_Test.rigdocs/IK_Test.ikrig.json";
        const CORE::CString retargeterPath = "work/rigdocexport/Content/Rigs/RTG_Test.rigdocs/RTG_Test.retargeter.json";
        ASSERT_TRUE( rigPath == CAssetRigDocumentExporter::PredictDocumentPath( "work/rigdocexport", "Content/Rigs/RTG_Test.uasset", "ikrig", "IK_Test", "json" ) );
        ASSERT_TRUE( rigPath == scene.m_rigDocuments[ 0 ].exportedPath && retargeterPath == scene.m_rigDocuments[ 1 ].exportedPath );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( rigPath ) && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( retargeterPath ) );

        CORE::CDataNode loaded;
        ASSERT_TRUE( CDataFileCodec::Load( rigPath, loaded ) );
        ANIMATION::CIkRigDefinition rigDefinition;
        CORE::CString problem;
        ASSERT_TRUE( rigDefinition.Deserialize( loaded, CORE::CDataNodeSerializableSettings() ) && rigDefinition.Validate( problem ) );
        ASSERT_TRUE( 3 == rigDefinition.bones.size() && 1 == rigDefinition.chains.size() && 1 == rigDefinition.solvers.size() );

        CORE::CDataNode loadedRetargeter;
        ASSERT_TRUE( CDataFileCodec::Load( retargeterPath, loadedRetargeter ) );
        ANIMATION::CRetargeterDefinition retargeterDefinition;
        ASSERT_TRUE( retargeterDefinition.Deserialize( loadedRetargeter, CORE::CDataNodeSerializableSettings() ) && retargeterDefinition.Validate( problem ) );
        // the references name the files of the IK rigs that the conversion of their assets writes
        ASSERT_TRUE( "work/rigdocexport/Content/Rigs/IK_A.rigdocs/IK_A.ikrig.json" == retargeterDefinition.sourceIkRig );
        ASSERT_TRUE( "work/rigdocexport/Content/Rigs/IK_B.rigdocs/IK_B.ikrig.json" == retargeterDefinition.targetIkRig );
        ASSERT_TRUE( GUCEF_NULL == loadedRetargeter.GetAttribute( "sourceIkRigObject" ) );
        ASSERT_TRUE( 2 == scene.m_rigDocuments[ 1 ].references.size() && "work/rigdocexport/Content/Rigs/IK_A.rigdocs/IK_A.ikrig.json" == scene.m_rigDocuments[ 1 ].references[ 0 ] );
        ASSERT_TRUE( 3 == retargeterDefinition.ops.size() && 1 == retargeterDefinition.chainMap.size() );

        // an unknown kind and a document the class does not accept are errors, and nothing is written for them
        CAssetScene bad;
        CAssetRigDocument unknown;
        unknown.kind = "animgraph";
        unknown.name = "X";
        bad.m_rigDocuments.push_back( unknown );
        CAssetRigDocument invalid;
        invalid.kind = CAssetRigDocument::KindIkRig;
        invalid.name = "Invalid";
        invalid.document.SetAttribute( "format", "ikrig" );
        invalid.document.SetAttribute( "version", 1 );
        CORE::CDataNode* skeleton = invalid.document.AddChild( "skeleton", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* bones = skeleton->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT )->SetAttribute( "name", "" );
        bad.m_rigDocuments.push_back( invalid );
        CConversionReport badReport;
        badReport.SelectAsset( "Content/Rigs/Bad.uasset" );
        ASSERT_FALSE( CAssetRigDocumentExporter::Export( bad, "work/rigdocexport", "Content/Rigs/Bad.uasset", badReport ) );
        ASSERT_TRUE( 2 == CountReportItems( badReport, REPORTITEM_ERROR, "" ) );
        ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( "work/rigdocexport/Content/Rigs/Bad.rigdocs/Invalid.ikrig.json" ) );
        ASSERT_TRUE( bad.m_rigDocuments[ 0 ].exportedPath.IsNULLOrEmpty() && bad.m_rigDocuments[ 1 ].exportedPath.IsNULLOrEmpty() );
        ASSERT_TRUE( CAssetRigDocumentExporter::PredictDocumentPath( "w", "a.uasset", "animgraph", "X", "json" ).IsNULLOrEmpty() );

        CAssetScene empty;
        ASSERT_TRUE( CAssetRigDocumentExporter::Export( empty, "work/rigdocexport", "Content/Nothing.uasset", report ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17g): the sidecar lists the rig documents with their facts and the kinds of the files are registered" )
    try
    {
        CAssetScene scene;
        scene.m_name = "rigs";
        CAssetRigDocument rig;
        rig.kind = CAssetRigDocument::KindIkRig;
        rig.name = "IK_Test";
        rig.exportedPath = "intermediate/IK_Test.ikrig.json";
        ASSERT_TRUE( SerializeTestRig( rig.document ) );
        scene.m_rigDocuments.push_back( rig );
        CAssetRigDocument retargeter;
        retargeter.kind = CAssetRigDocument::KindRetargeter;
        retargeter.name = "RTG_Test";
        retargeter.references.push_back( "intermediate/IK_A.ikrig.json" );
        ASSERT_TRUE( SerializeTestRetargeter( retargeter.document ) );
        scene.m_rigDocuments.push_back( retargeter );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        const CORE::CDataNode* documents = parsed.FindChild( "rigDocuments" );
        ASSERT_TRUE( GUCEF_NULL != documents && 2 == documents->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != documents && 2 == documents->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* first = documents->GetFirstChild();
            ASSERT_TRUE( "ikrig" == first->GetAttributeValueOrChildValueByName( "kind" ).AsString() );
            ASSERT_TRUE( "IK_Test" == first->GetAttributeValueOrChildValueByName( "name" ).AsString() );
            ASSERT_TRUE( "intermediate/IK_Test.ikrig.json" == first->GetAttributeValueOrChildValueByName( "file" ).AsString() );
            ASSERT_TRUE( 3 == first->GetAttributeValueOrChildValueByName( "bones" ).AsUInt32() && 1 == first->GetAttributeValueOrChildValueByName( "chains" ).AsUInt32() );
            const CORE::CDataNode* second = documents->GetLastChild();
            ASSERT_TRUE( "retargeter" == second->GetAttributeValueOrChildValueByName( "kind" ).AsString() );
            ASSERT_TRUE( 3 == second->GetAttributeValueOrChildValueByName( "ops" ).AsUInt32() );
            const CORE::CDataNode* references = second->FindChild( "references" );
            ASSERT_TRUE( GUCEF_NULL != references && 1 == references->GetNrOfDirectChildNodes() );
        }

        CAssetKindRegistry kinds;
        ASSERT_TRUE( ASSETKIND_IK_RIG == kinds.GetKindOfPath( "IK_A.ikrig.json" ) && ASSETKIND_RETARGETER == kinds.GetKindOfPath( "x/RTG.retargeter.json" ) );
        ASSERT_TRUE( ASSETKIND_RIG_PROGRAM == kinds.GetKindOfPath( "CR.rigprogram.dnc" ) && ASSETKIND_DATA == kinds.GetKindOfPath( "plain.json" ) );
        ASSERT_TRUE( "ik-rig" == CAssetKindRegistry::GetKindId( ASSETKIND_IK_RIG ) && "retargeter" == CAssetKindRegistry::GetKindId( ASSETKIND_RETARGETER ) && "rig-program" == CAssetKindRegistry::GetKindId( ASSETKIND_RIG_PROGRAM ) );
        EAssetKind parsedKind = ASSETKIND_OTHER;
        ASSERT_TRUE( CAssetKindRegistry::TryParseKindId( "rig-program", parsedKind ) && ASSETKIND_RIG_PROGRAM == parsedKind );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigDocuments (WS17n1): a sync marker carries its name and time" )
    try
    {
        CAssetSyncMarker none;
        ASSERT_TRUE( none.name.IsNULLOrEmpty() && 0.0f == none.time );
        CAssetSyncMarker::TSyncMarkerVector markers;
        markers.push_back( CAssetSyncMarker( "LeftFootDown", 0.25f ) );
        ASSERT_TRUE( 1 == markers.size() && "LeftFootDown" == markers[ 0 ].name && 0.25f == markers[ 0 ].time );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
