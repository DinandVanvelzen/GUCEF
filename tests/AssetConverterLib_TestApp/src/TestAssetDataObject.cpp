/*
 *  AssetConverterLib_TestApp: Tests of the data objects of the intermediate model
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#include "AssetConverterLib_CAssetDataObject.h"
#define ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#endif /* ASSETCONVERTERLIB_CASSETDATAOBJECT_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetDataObject.h"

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

/** A property of the GUCEF data form: { name, type, value } */
CORE::CDataNode*
AddProperty( CORE::CDataNode& parent, const char* name, const char* type )
{
    CORE::CDataNode* property = parent.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    property->SetAttribute( "name", CORE::CString( name ) );
    property->SetAttribute( "type", CORE::CString( type ) );
    return property;
}

/** An enumeration of three entries */
CAssetDataObject
MakeEnum( void )
{
    CAssetDataObject object( "E_MoveState", CAssetDataObject::KindEnum );
    object.m_className = "UserDefinedEnum";
    object.m_sourcePath = "Content/Data/E_MoveState.uasset";
    CORE::CDataNode* entries = object.m_payload.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    const char* const names[ 3 ] = { "Idle", "Walk", "Run" };
    for ( UInt32 i=0; i<3; ++i )
    {
        CORE::CDataNode* entry = entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", CORE::CString( names[ i ] ) );
        entry->SetAttribute( "display", CORE::CString( names[ i ] ) + " state" );
        entry->SetAttribute( "value", (Int64) i );
    }
    return object;
}

/** A structure type with a bool, a float, an int and a vector field */
CAssetDataObject
MakeStruct( void )
{
    CAssetDataObject object( "S_Waypoint", CAssetDataObject::KindStruct );
    object.m_className = "UserDefinedStruct";
    object.m_sourcePath = "Content/Data/S_Waypoint.uasset";
    CORE::CDataNode* fields = object.m_payload.AddChild( "fields", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* wait = AddProperty( *fields, "bWait", "bool" );
    wait->SetAttribute( "default", true );
    CORE::CDataNode* radius = AddProperty( *fields, "Radius", "float" );
    radius->SetAttribute( "default", 2.5f );
    CORE::CDataNode* count = AddProperty( *fields, "Count", "int" );
    count->SetAttribute( "default", (Int32) 3 );
    CORE::CDataNode* offset = AddProperty( *fields, "Offset", "vector3" );
    CORE::CDataNode* def = offset->AddChild( "default", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<3; ++i )
        def->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( (Float32) ( i + 1 ) * 0.5f ) );
    return object;
}

/** An instance of a class: nested arrays of structures and vectors, an enum value, a reference to a model and one to another data object */
CAssetDataObject
MakeObject( void )
{
    CAssetDataObject object( "DA_Patrol", CAssetDataObject::KindObject );
    object.m_className = "BP_Patrol_C";
    object.m_classPath = "Content/Blueprints/BP_Patrol";
    object.m_sourcePath = "Content/Data/DA_Patrol.uasset";
    CORE::CDataNode* properties = object.m_payload.AddChild( "properties", GUCEF_DATATYPE_ARRAY );

    CORE::CDataNode* speed = AddProperty( *properties, "Speed", "float" );
    speed->SetAttribute( "value", 3.25f );
    speed->SetAttribute( "unit", CORE::CString( "m/s" ) );

    CORE::CDataNode* state = AddProperty( *properties, "State", "enum" );
    CORE::CDataNode* stateValue = state->AddChild( "value", GUCEF_DATATYPE_OBJECT );
    stateValue->SetAttribute( "enum", CORE::CString( "E_MoveState" ) );
    stateValue->SetAttribute( "value", CORE::CString( "Walk" ) );
    stateValue->SetAttribute( "display", CORE::CString( "Walk state" ) );

    CORE::CDataNode* points = AddProperty( *properties, "Waypoints", "array" );
    CORE::CDataNode* pointList = points->AddChild( "value", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 p=0; p<2; ++p )
    {
        CORE::CDataNode* point = AddProperty( *pointList, "Waypoint", "struct" );
        CORE::CDataNode* members = point->AddChild( "value", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* position = AddProperty( *members, "Position", "vector3" );
        position->SetAttribute( "space", CORE::CString( "world" ) );
        CORE::CDataNode* coordinates = position->AddChild( "value", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 i=0; i<3; ++i )
            coordinates->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( (Float32) ( p * 10 + i ) ) );
        CORE::CDataNode* wait = AddProperty( *members, "bWait", "bool" );
        wait->SetAttribute( "value", 0 == p );
    }

    CORE::CDataNode* mesh = AddProperty( *properties, "Marker", "ref" );
    CORE::CDataNode* meshRef = mesh->AddChild( "value", GUCEF_DATATYPE_OBJECT );
    meshRef->SetAttribute( "kind", CORE::CString( "model" ) );
    meshRef->SetAttribute( "path", CORE::CString( "Content/Meshes/SM_Marker.uasset" ) );
    CORE::CDataNode* data = AddProperty( *properties, "StateType", "ref" );
    CORE::CDataNode* dataRef = data->AddChild( "value", GUCEF_DATATYPE_OBJECT );
    dataRef->SetAttribute( "kind", CORE::CString( "dataobject" ) );
    dataRef->SetAttribute( "path", CORE::CString( "Content/Data/E_MoveState.uasset" ) );
    dataRef->SetAttribute( "object", CORE::CString( "E_MoveState" ) );

    object.m_references.push_back( CAssetReference( CAssetReference::KindUsesMesh, "/src/Content/Meshes/SM_Marker.uasset", "SM_Marker", false ) );
    object.m_references.push_back( CAssetReference( CAssetReference::KindDependsOn, "/src/Content/Data/E_MoveState.uasset", "E_MoveState", false ) );
    return object;
}

CAssetDataObject::TDataObjectVector
MakeObjects( void )
{
    CAssetDataObject::TDataObjectVector objects;
    objects.push_back( MakeEnum() );
    objects.push_back( MakeStruct() );
    objects.push_back( MakeObject() );
    return objects;
}

/** The system of the static meshes of Unreal packs: +X right, +Z up, -Y forward, centimetres */
MATH::CCoordinateSystem
MakeStaticMeshSystem( void )
{
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
}

/** The text of an object as the sidecar writes it */
CORE::CString
TextOf( const CAssetDataObject& object )
{
    CORE::CDataNode node( "entry", GUCEF_DATATYPE_OBJECT );
    object.Serialize( node );
    return CCanonicalJson::ToJson( node );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetDataObjectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.DataObjects" );

    GUCEF_TESTFW_TESTCASE( "DataObject: an enum, a struct and an object with nested arrays and references survive Serialize, JSON and Deserialize, and the bytes are stable" )
    try
    {
        const CAssetDataObject::TDataObjectVector objects = MakeObjects();
        for ( size_t i=0; i<objects.size(); ++i )
        {
            CORE::CDataNode node( "entry", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( objects[ i ].Serialize( node ) );
            const CORE::CString first = CCanonicalJson::ToJson( node );
            ASSERT_TRUE( first == CCanonicalJson::ToJson( node ) );

            CORE::CDataNode parsed;
            ASSERT_TRUE( CCanonicalJson::Parse( first, parsed ) );
            CAssetDataObject read;
            ASSERT_TRUE( read.Deserialize( parsed ) );
            ASSERT_TRUE( read.m_name == objects[ i ].m_name && read.m_kind == objects[ i ].m_kind && read.m_className == objects[ i ].m_className );
            ASSERT_TRUE( read.m_classPath == objects[ i ].m_classPath && read.m_sourcePath == objects[ i ].m_sourcePath );
            ASSERT_TRUE( read.m_references.size() == objects[ i ].m_references.size() );
            ASSERT_TRUE( first == TextOf( read ) );
        }

        // the nested values come back
        CORE::CDataNode node( "entry", GUCEF_DATATYPE_OBJECT );
        objects[ 2 ].Serialize( node );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetDataObject read;
        ASSERT_TRUE( read.Deserialize( parsed ) );
        const CORE::CDataNode* properties = read.m_payload.FindChild( "properties" );
        ASSERT_TRUE( GUCEF_NULL != properties && 5 == properties->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* waypoints = properties->GetChildAtIndex( 2 );
        ASSERT_TRUE( GUCEF_NULL != waypoints && "Waypoints" == waypoints->GetAttributeValue( "name" ).AsString() );
        const CORE::CDataNode* list = waypoints->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != list && 2 == list->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* second = list->GetChildAtIndex( 1 );
        ASSERT_TRUE( GUCEF_NULL != second && "struct" == second->GetAttributeValue( "type" ).AsString() );
        const CORE::CDataNode* members = second->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != members && 2 == members->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( "world" == members->GetChildAtIndex( 0 )->GetAttributeValue( "space" ).AsString() );
        const CORE::CDataNode* state = properties->GetChildAtIndex( 1 )->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != state && "E_MoveState" == state->GetAttributeValue( "enum" ).AsString() && "Walk" == state->GetAttributeValue( "value" ).AsString() );

        // a node without a name or a kind is no object, and leaves the object alone
        CORE::CDataNode bad( "entry", GUCEF_DATATYPE_OBJECT );
        bad.SetAttribute( "name", CORE::CString( "X" ) );
        CAssetDataObject keep = MakeEnum();
        ASSERT_FALSE( keep.Deserialize( bad ) );
        ASSERT_TRUE( "E_MoveState" == keep.m_name );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObject: the sidecar lists the objects of the scene in order with the references as paths in the pack, and reads them back" )
    try
    {
        CAssetScene scene;
        scene.m_name = "Data";
        scene.m_dataObjects = MakeObjects();

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        ASSERT_TRUE( GUCEF_NULL != sidecar.FindChild( "dataObjects" ) );
        const CORE::CString text = CCanonicalJson::ToJson( sidecar );
        ASSERT_TRUE( text == CCanonicalJson::ToJson( sidecar ) );

        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( text, parsed ) );
        CAssetDataObject::TDataObjectVector objects;
        ASSERT_TRUE( CConversionSidecar::ReadDataObjects( parsed, objects ) );
        ASSERT_TRUE( 3 == objects.size() );
        ASSERT_TRUE( "E_MoveState" == objects[ 0 ].m_name && "S_Waypoint" == objects[ 1 ].m_name && "DA_Patrol" == objects[ 2 ].m_name );
        ASSERT_TRUE( CAssetDataObject::KindEnum == objects[ 0 ].m_kind && CAssetDataObject::KindStruct == objects[ 1 ].m_kind && CAssetDataObject::KindObject == objects[ 2 ].m_kind );
        ASSERT_TRUE( 2 == objects[ 2 ].m_references.size() );

        // what is written again from what is read is the same text
        CAssetScene again;
        again.m_name = "Data";
        again.m_dataObjects = objects;
        CORE::CDataNode sidecarAgain;
        CConversionSidecar::Build( again, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecarAgain );
        ASSERT_TRUE( text == CCanonicalJson::ToJson( sidecarAgain ) );

        // the files the objects name are relations of the asset, the summary counts the objects per kind
        const CORE::CDataNode* summary = parsed.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 3 == summary->GetAttributeValueOrChildValueByName( "dataObjects" ).AsUInt32( 0 ) );
        const CORE::CDataNode* kinds = summary->FindChild( "dataObjectKinds" );
        ASSERT_TRUE( GUCEF_NULL != kinds && 1 == kinds->GetAttributeValue( "enum" ).AsUInt32( 0 ) && 1 == kinds->GetAttributeValue( "struct" ).AsUInt32( 0 ) && 1 == kinds->GetAttributeValue( "object" ).AsUInt32( 0 ) );

        // a scene without data objects writes no list and no counts
        CAssetScene plain;
        plain.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "dataObjects" ) );
        ASSERT_TRUE( CConversionSidecar::ReadDataObjects( plainSidecar, objects ) && objects.empty() );
        const CORE::CDataNode* plainSummary = plainSidecar.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != plainSummary && !plainSummary->IsAttribute( "dataObjects" ) && GUCEF_NULL == plainSummary->FindChild( "dataObjectKinds" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObject: the references of the objects are relations of the asset, those outside the pack and the asset itself are left out" )
    try
    {
        MakeWorkFolder( "dataobjectrelations" );
        CAssetPackManifest manifest;
        manifest.m_id = "pack";
        manifest.m_source = "/work/dataobjectrelations";
        manifest.m_intermediate = "/work/dataobjectrelations/inter";
        CAssetPackContext context;
        ASSERT_TRUE( context.Open( manifest ) );

        CAssetScene scene;
        CAssetDataObject object( "DA_Rel", CAssetDataObject::KindObject );
        object.m_references.push_back( CAssetReference( CAssetReference::KindUsesMesh, "/work/dataobjectrelations/Content/Meshes/SM_Rock.uasset", "SM_Rock", false ) );
        object.m_references.push_back( CAssetReference( CAssetReference::KindDependsOn, "/work/dataobjectrelations/Content/Data/DA_Rel.uasset", "self", false ) );
        object.m_references.push_back( CAssetReference( CAssetReference::KindDependsOn, "/elsewhere/Other.uasset", "other", false ) );
        object.m_references.push_back( CAssetReference( CAssetReference::KindUsesTexture, CORE::CString::Empty, "/Engine/Tex", true ) );
        scene.m_dataObjects.push_back( object );

        CAssetReference::TReferenceVector relations;
        CConversionSidecar::BuildRelations( scene, context, "Content/Data/DA_Rel.uasset", relations );
        bool rock = false, self = false, other = false, unresolved = false;
        for ( size_t r=0; r<relations.size(); ++r )
        {
            rock = rock || ( relations[ r ].IsResolved() && "Content/Meshes/SM_Rock.uasset" == relations[ r ].target );
            self = self || ( relations[ r ].IsResolved() && "Content/Data/DA_Rel.uasset" == relations[ r ].target );
            other = other || ( relations[ r ].IsResolved() && relations[ r ].target.HasSubstr( "Other" ) >= 0 );
            unresolved = unresolved || ( !relations[ r ].IsResolved() && "/Engine/Tex" == relations[ r ].via );
        }
        ASSERT_TRUE( rock && !self && !other && unresolved );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObject: the summary counts the objects per kind and writes them only when present" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        CAssetSceneSummary empty;
        empty.Compute( scene );
        CORE::CDataNode emptyNode( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( empty.Serialize( emptyNode ) );
        ASSERT_FALSE( emptyNode.IsAttribute( "dataObjects" ) || GUCEF_NULL != emptyNode.FindChild( "dataObjectKinds" ) );

        scene.m_dataObjects = MakeObjects();
        scene.m_dataObjects.push_back( MakeEnum() );
        CAssetSceneSummary summary;
        summary.Compute( scene );
        ASSERT_TRUE( 4 == summary.dataObjectCount && 2 == summary.dataObjectKinds[ "enum" ] && 1 == summary.dataObjectKinds[ "struct" ] && 1 == summary.dataObjectKinds[ "object" ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObject: the normaliser leaves the payloads alone, and a scene of data objects only is valid" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MakeStaticMeshSystem();
        scene.m_dataObjects = MakeObjects();
        const CORE::CString before = TextOf( scene.m_dataObjects[ 2 ] );
        CConversionReport report;
        report.SelectAsset( "data.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( 3 == scene.m_dataObjects.size() && 0 == scene.m_nodes.size() && 0 == scene.m_meshes.size() );
        ASSERT_TRUE( before == TextOf( scene.m_dataObjects[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataObject: the generic document has the format, version, kind, name, class, source and payload, and reads back" )
    try
    {
        const CAssetDataObject object = MakeObject();
        CORE::CDataNode document;
        object.BuildDocument( document );
        ASSERT_TRUE( "gupassetdata" == document.GetAttributeValue( "format" ).AsString() && 1 == document.GetAttributeValue( "version" ).AsUInt32( 0 ) );
        ASSERT_TRUE( "object" == document.GetAttributeValue( "kind" ).AsString() && "DA_Patrol" == document.GetAttributeValue( "name" ).AsString() );
        ASSERT_TRUE( "BP_Patrol_C" == document.GetAttributeValue( "className" ).AsString() && "Content/Data/DA_Patrol.uasset" == document.GetAttributeValue( "source" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL != document.FindChild( "payload" ) );

        CAssetDataObject read;
        ASSERT_TRUE( read.ParseDocument( document ) );
        ASSERT_TRUE( read.m_name == object.m_name && read.m_kind == object.m_kind && read.m_className == object.m_className && read.m_sourcePath == object.m_sourcePath );
        ASSERT_TRUE( CCanonicalJson::ToJson( read.m_payload ) == CCanonicalJson::ToJson( object.m_payload ) );

        // another format or version is not read
        CORE::CDataNode other( document );
        other.SetAttribute( "format", CORE::CString( "gupdata" ) );
        ASSERT_FALSE( read.ParseDocument( other ) );
        CORE::CDataNode newer( document );
        newer.SetAttribute( "version", (UInt32) 2 );
        ASSERT_FALSE( read.ParseDocument( newer ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Kinds: the first extension of <name>.<kind>.<codec> names the kind whatever the codec, and the other extensions stay as they are" )
    try
    {
        CAssetKindRegistry kinds;
        ASSERT_TRUE( ASSETKIND_DATA_OBJECT == kinds.GetKindOfPath( "Data/E_State.gupassetdata.json" ) );
        ASSERT_TRUE( ASSETKIND_DATA_OBJECT == kinds.GetKindOfPath( "Data/E_State.gupassetdata.dnc" ) && ASSETKIND_DATA_OBJECT == kinds.GetKindOfPath( "a.b.GUPASSETDATA.YAML" ) );
        ASSERT_TRUE( ASSETKIND_DATA_OBJECT == kinds.GetKindOfPath( "Data/E_State.gupassetdata" ) && ASSETKIND_DATA_OBJECT == kinds.GetKindOfExtension( "gupassetdata" ) );
        const EAssetKind treeKind = kinds.GetKindOfPath( "Behavior/BT_Guard.gupbt.json" );
        ASSERT_TRUE( treeKind == kinds.GetKindOfPath( "Behavior/BT_Guard.gupbtview.json" ) && treeKind == kinds.GetKindOfPath( "Behavior/BT_Guard.gupbtypes.json" ) );
        ASSERT_TRUE( CAssetDataObject::IsKnownKind( CAssetDataObject::KindBehaviorTreeView ) && CAssetDataObject::IsKnownKind( CAssetDataObject::KindBehaviorTypes ) );
        ASSERT_TRUE( CAssetDataObject::IsEditorOnlyKind( CAssetDataObject::KindBehaviorTreeView ) && CAssetDataObject::IsEditorOnlyKind( CAssetDataObject::KindBehaviorTypes ) );
        ASSERT_FALSE( CAssetDataObject::IsEditorOnlyKind( CAssetDataObject::KindBehaviorTree ) || CAssetDataObject::IsEditorOnlyKind( CAssetDataObject::KindBlackboard ) );
        ASSERT_TRUE( ASSETKIND_INPUT_BINDINGS == kinds.GetKindOfPath( "Pawn.gupinput.json" ) && ASSETKIND_INPUT_BINDINGS == kinds.GetKindOfPath( "Pawn.gupinput.dnc" ) );
        ASSERT_TRUE( ASSETKIND_BEHAVIOR_TREE == kinds.GetKindOfPath( "Wolf.gupbt.json" ) && ASSETKIND_BEHAVIOR_TREE == kinds.GetKindOfPath( "Wolf.gupbb.dnc" ) && ASSETKIND_BEHAVIOR_TREE == kinds.GetKindOfPath( "Wolf.gupeqs.json" ) );
        ASSERT_TRUE( ASSETKIND_UI_LAYOUT == kinds.GetKindOfPath( "Hud.guilayout.json" ) && ASSETKIND_UI_LAYOUT == kinds.GetKindOfPath( "Hud.guilayout.dnc" ) );

        // a plain data file, a name that is the kind, and an extension after the codec are not of the kind
        ASSERT_TRUE( ASSETKIND_DATA == kinds.GetKindOfPath( "a.json" ) && ASSETKIND_DATA == kinds.GetKindOfPath( "gupassetdata.json" ) );
        ASSERT_TRUE( ASSETKIND_DATA != kinds.GetKindOfPath( "a.gupassetdata.json.bak" ) && ASSETKIND_OTHER == kinds.GetKindOfPath( "a.gupassetdata.json.bak" ) );
        ASSERT_TRUE( ASSETKIND_SOCKETS == kinds.GetKindOfPath( "a.sockets.json" ) && ASSETKIND_DATA == kinds.GetKindOfPath( "a.sockets.xml.json" ) );
        ASSERT_TRUE( ASSETKIND_METADATA == kinds.GetKindOfPath( "a.png.meta" ) );

        ASSERT_TRUE( "dataobject" == CAssetKindRegistry::GetKindId( ASSETKIND_DATA_OBJECT ) && "inputbindings" == CAssetKindRegistry::GetKindId( ASSETKIND_INPUT_BINDINGS ) );
        ASSERT_TRUE( "behaviortree" == CAssetKindRegistry::GetKindId( ASSETKIND_BEHAVIOR_TREE ) && "uilayout" == CAssetKindRegistry::GetKindId( ASSETKIND_UI_LAYOUT ) );
        EAssetKind parsed = ASSETKIND_OTHER;
        ASSERT_TRUE( CAssetKindRegistry::TryParseKindId( "dataobject", parsed ) && ASSETKIND_DATA_OBJECT == parsed );

        // a plugin can declare its own kind of the form too
        TAssetFileKindVector declared;
        CAssetFileKind own( "gupzzz", ASSETKIND_DATA_OBJECT );
        own.isFollowedByCodec = true;
        declared.push_back( own );
        ASSERT_TRUE( 1 == kinds.RegisterFileKinds( declared, "test" ) );
        ASSERT_TRUE( ASSETKIND_DATA_OBJECT == kinds.GetKindOfPath( "x.gupzzz.json" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataFileCodec: the codec is the last extension, a tree gives stable bytes and reads back with json and the binary data node codec" )
    try
    {
        ASSERT_TRUE( "json" == CDataFileCodec::GetCodecName( "dir.d/a.gupassetdata.JSON" ) && "dnc" == CDataFileCodec::GetCodecName( "a.gupassetdata.dnc" ) );
        ASSERT_TRUE( CDataFileCodec::GetCodecName( "noextension" ).IsNULLOrEmpty() && CDataFileCodec::GetCodecName( "dir.d/noextension" ).IsNULLOrEmpty() );
        ASSERT_TRUE( "a.gupassetdata.dnc" == CDataFileCodec::MakeFileName( "a", "gupassetdata", "dnc" ) );
        ASSERT_TRUE( CDataFileCodec::IsCodecAvailable( "a.gupassetdata.json" ) && CDataFileCodec::IsCodecAvailable( "a.gupassetdata.dnc" ) );
        ASSERT_FALSE( CDataFileCodec::IsCodecAvailable( "a.gupassetdata.nosuchcodec" ) || CDataFileCodec::IsCodecAvailable( "noextension" ) );

        const CAssetDataObject object = MakeObject();
        CORE::CDataNode document;
        object.BuildDocument( document );
        const char* const files[ 2 ] = { "a.gupassetdata.json", "a.gupassetdata.dnc" };
        for ( UInt32 f=0; f<2; ++f )
        {
            CORE::CDynamicBuffer first;
            ASSERT_TRUE( CDataFileCodec::ToBuffer( document, files[ f ], first ) && first.GetDataSize() > 0 );
            CORE::CDynamicBuffer again;
            ASSERT_TRUE( CDataFileCodec::ToBuffer( document, files[ f ], again ) && again.GetDataSize() == first.GetDataSize() );
            ASSERT_TRUE( 0 == memcmp( first.GetConstBufferPtr(), again.GetConstBufferPtr(), first.GetDataSize() ) );

            CORE::CDataNode loaded;
            ASSERT_TRUE( CDataFileCodec::FromBuffer( first, files[ f ], loaded ) );
            CAssetDataObject read;
            ASSERT_TRUE( read.ParseDocument( loaded ) );
            ASSERT_TRUE( read.m_name == object.m_name && read.m_kind == object.m_kind );
            ASSERT_TRUE( CCanonicalJson::ToJson( read.m_payload ) == CCanonicalJson::ToJson( object.m_payload ) );

            // the bytes of the tree that was read are those of the tree that was written
            CORE::CDynamicBuffer second;
            ASSERT_TRUE( CDataFileCodec::ToBuffer( loaded, files[ f ], second ) );
            ASSERT_TRUE( second.GetDataSize() == first.GetDataSize() && 0 == memcmp( first.GetConstBufferPtr(), second.GetConstBufferPtr(), first.GetDataSize() ) );
        }

        // no codec for the extension: nothing is written
        CORE::CDynamicBuffer none;
        ASSERT_FALSE( CDataFileCodec::ToBuffer( document, "a.gupassetdata.nosuchcodec", none ) );
        ASSERT_FALSE( CDataFileCodec::FromBuffer( none, "a.gupassetdata.nosuchcodec", document ) );

        // files of the VFS
        MakeWorkFolder( "datafilecodec" );
        ASSERT_TRUE( CDataFileCodec::Store( "work/datafilecodec/sub/o.gupassetdata.dnc", document ) );
        ASSERT_TRUE( CDataFileCodec::Store( "work/datafilecodec/sub/o.gupassetdata.json", document ) );
        CORE::CDataNode fromBinary, fromText;
        ASSERT_TRUE( CDataFileCodec::Load( "work/datafilecodec/sub/o.gupassetdata.dnc", fromBinary ) );
        ASSERT_TRUE( CDataFileCodec::Load( "work/datafilecodec/sub/o.gupassetdata.json", fromText ) );
        CAssetDataObject binaryObject, textObject;
        ASSERT_TRUE( binaryObject.ParseDocument( fromBinary ) && textObject.ParseDocument( fromText ) );
        ASSERT_TRUE( CCanonicalJson::ToJson( binaryObject.m_payload ) == CCanonicalJson::ToJson( textObject.m_payload ) );
        ASSERT_FALSE( CDataFileCodec::Load( "work/datafilecodec/sub/missing.gupassetdata.json", fromText ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
