/*
 *  assetpluginUNREAL_TestApp: Tests of the graph logic report of Blueprints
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealGraphReport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;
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

CTestType T( const char* name ) { return CTestType( name ); }
CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

const Int32 Legacy = -8;
const Int32 Ue4 = 522;
const Int32 Ue5 = 1008;

/*-------------------------------------------------------------------------*/

void
ReferenceProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 reference )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    b.I32( reference );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
NameValueProperty( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const char* name, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "NameProperty" ) );
    package.names.WriteName( b, value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** A member reference of the editor: the class that owns the member (0 for self) and the member name */
void
MemberReferenceProperty( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const char* name, Int32 parent, const char* member )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "MemberReference" ) );
    if ( 0 != parent )
        ReferenceProperty( p, b, "MemberParent", parent );
    NameValueProperty( p, package, b, "MemberName", member );
    p.None();
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** A struct with one name property inside, the way a key of the input system is stored */
void
KeyProperty( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const char* name, const char* keyName )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Key" ) );
    NameValueProperty( p, package, b, "KeyName", keyName );
    p.None();
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
ReferenceArrayProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 exportNumber )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
    b.I32( 1 );
    b.I32( exportNumber );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** Imports the package file below the work folder with the importer unreal, as the pipeline does */
bool
ImportToScene( const CORE::CString& relativePath, const CORE::CString& pack, CAssetScene& scene, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) )
        return false;
    CAssetPackManifest manifest;
    manifest.id = pack;
    manifest.source = WorkVfsPath( pack );
    manifest.importer = "unreal";
    manifest.intermediate = WorkVfsPath( pack + "_intermediate" );
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    importer->IndexPack( context );
    report.SelectAsset( relativePath );
    return importer->Import( context.ToVfsPath( relativePath ), context, scene, report );
}

/*-------------------------------------------------------------------------*/

UInt32
CountItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** The node of a graph: an export of the class with the properties that 'write' puts, in the graph with the given export number */
class CNodeWriter
{
    public:

    CNodeWriter( CTestPackageWriter& writer, Int32 scriptPackage )
        : m_writer( writer ), m_scriptPackage( scriptPackage ), m_count( 0 )
    {
    }

    CTestPackageWriter& GetWriter( void ) { return m_writer; }

    /** Starts the body of a node; the caller writes the properties and ends it with End() */
    void Begin( CTestByteWriter& body )
    {
        body = CTestByteWriter();
        m_writer.BeginBody( body );
    }

    /** Adds the node as export; returns its export number (the first export is 1) */
    Int32 End( const char* className, Int32 graph, CTestByteWriter& body )
    {
        const Int32 classImport = m_writer.AddImport( "/Script/CoreUObject", "Class", m_scriptPackage, className );
        m_writer.AddExport( classImport, graph, CORE::CString( className ) + "_" + CORE::Int32ToString( m_count++ ), body );
        return (Int32) m_writer.exports.size();
    }

    private:

    CTestPackageWriter& m_writer;
    Int32 m_scriptPackage;
    Int32 m_count;
};

/*-------------------------------------------------------------------------*/

/** A node that has no properties of interest */
Int32
AddPlainNode( CNodeWriter& nodes, const char* className, Int32 graph )
{
    CTestByteWriter body;
    nodes.Begin( body );
    CTestPropertyWriter p( body, nodes.GetWriter().names, Ue4, Ue5 );
    p.None();
    return nodes.End( className, graph, body );
}

/*-------------------------------------------------------------------------*/

/**
 *  The Blueprint BP_Hero: a function graph Heal and a macro graph Flash that the Blueprint lists, and the event graph with the nodes
 *  of every class that is read: BeginPlay, a custom event, an enhanced input action, a key, a delegate of a component, two calls of
 *  PrintString of a library, a call of Heal on self, a variable read, and a node of a class that has no properties of interest.
 *  Heal has an entry, a call of PrintString and a variable write.
 */
void
BuildHeroPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( Legacy, Ue4, Ue5 );
    writer.packageName = "/Game/Characters/BP_Hero";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 blueprintClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Blueprint" );
    const Int32 generatedClassClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BlueprintGeneratedClass" );
    const Int32 graphClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "EdGraph" );
    const Int32 actorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Actor" );
    const Int32 libraryClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "KismetSystemLibrary" );
    const Int32 inputPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/EnhancedInput" );
    const Int32 actionPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Input/Actions/IA_Jump" );
    const Int32 jumpAction = writer.AddImport( "/Script/EnhancedInput", "InputAction", actionPackage, "IA_Jump" );
    (void) inputPackage;

    // 1: the Blueprint, 2: its class, 3: the event graph, 4: the function graph Heal, 5: the macro graph Flash
    CTestByteWriter body;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, Ue4, Ue5 );
        ReferenceProperty( p, body, "ParentClass", actorClass );
        ReferenceProperty( p, body, "GeneratedClass", 2 );
        ReferenceArrayProperty( p, body, "FunctionGraphs", 4 );
        ReferenceArrayProperty( p, body, "MacroGraphs", 5 );
        p.None();
    }
    writer.AddExport( blueprintClass, 0, "BP_Hero", body );
    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, Ue4, Ue5 ); p.None(); }
    writer.AddExport( generatedClassClass, 0, "BP_Hero_C", body );
    const char* graphNames[] = { "EventGraph", "Heal", "Flash" };
    for ( UInt32 g=0; g<3; ++g )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        { CTestPropertyWriter p( body, writer.names, Ue4, Ue5 ); p.None(); }
        writer.AddExport( graphClass, 1, graphNames[ g ], body );
    }

    CNodeWriter nodes( writer, scriptPackage );
    CTestByteWriter b;

    // the event graph (export 3)
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); MemberReferenceProperty( p, writer, b, "EventReference", actorClass, "ReceiveBeginPlay" ); p.None(); }
    nodes.End( "K2Node_Event", 3, b );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); NameValueProperty( p, writer, b, "CustomFunctionName", "OnHit" ); p.None(); }
    nodes.End( "K2Node_CustomEvent", 3, b );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); ReferenceProperty( p, b, "InputAction", jumpAction ); p.None(); }
    nodes.End( "K2Node_EnhancedInputAction", 3, b );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); KeyProperty( p, writer, b, "InputKey", "SpaceBar" ); p.None(); }
    nodes.End( "K2Node_InputKey", 3, b );
    nodes.Begin( b );
    {
        CTestPropertyWriter p( b, writer.names, Ue4, Ue5 );
        NameValueProperty( p, writer, b, "DelegatePropertyName", "OnComponentBeginOverlap" );
        NameValueProperty( p, writer, b, "ComponentPropertyName", "Trigger" );
        p.None();
    }
    nodes.End( "K2Node_ComponentBoundEvent", 3, b );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); MemberReferenceProperty( p, writer, b, "FunctionReference", libraryClass, "PrintString" ); p.None(); }
    nodes.End( "K2Node_CallFunction", 3, b );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); MemberReferenceProperty( p, writer, b, "FunctionReference", 0, "Heal" ); p.None(); }
    nodes.End( "K2Node_CallFunction", 3, b );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); MemberReferenceProperty( p, writer, b, "VariableReference", 0, "Health" ); p.None(); }
    nodes.End( "K2Node_VariableGet", 3, b );
    AddPlainNode( nodes, "K2Node_Knot", 3 );

    // the function graph Heal (export 4)
    AddPlainNode( nodes, "K2Node_FunctionEntry", 4 );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); MemberReferenceProperty( p, writer, b, "FunctionReference", libraryClass, "PrintString" ); p.None(); }
    nodes.End( "K2Node_CallFunction", 4, b );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); MemberReferenceProperty( p, writer, b, "VariableReference", 0, "Health" ); p.None(); }
    nodes.End( "K2Node_VariableSet", 4, b );

    // the macro graph Flash (export 5)
    AddPlainNode( nodes, "K2Node_Tunnel", 5 );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A widget Blueprint with a call of SetVisibility and a read of a variable in its event graph, and a Blueprint without nodes */
void
BuildWidgetPackage( bool withNodes, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( Legacy, Ue4, Ue5 );
    writer.packageName = withNodes ? "/Game/UI/WBP_Menu" : "/Game/UI/WBP_Empty";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/UMGEditor" );
    const Int32 widgetClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "WidgetBlueprint" );
    const Int32 graphClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "EdGraph" );
    const Int32 widgetBase = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Widget" );
    CTestByteWriter body;
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, Ue4, Ue5 ); p.None(); }
    writer.AddExport( widgetClass, 0, withNodes ? "WBP_Menu" : "WBP_Empty", body );
    if ( !withNodes )
    {
        writer.Build( bytes );
        return;
    }
    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, Ue4, Ue5 ); p.None(); }
    writer.AddExport( graphClass, 1, "EventGraph", body );
    CNodeWriter nodes( writer, scriptPackage );
    CTestByteWriter b;
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); MemberReferenceProperty( p, writer, b, "FunctionReference", widgetBase, "SetVisibility" ); p.None(); }
    nodes.End( "K2Node_CallFunction", 2, b );
    nodes.Begin( b );
    { CTestPropertyWriter p( b, writer.names, Ue4, Ue5 ); MemberReferenceProperty( p, writer, b, "VariableReference", 0, "IsOpen" ); p.None(); }
    nodes.End( "K2Node_VariableGet", 2, b );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** An input action without stored properties, the way the editor stores a Boolean action with the defaults */
void
BuildActionPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( Legacy, Ue4, Ue5 );
    writer.packageName = "/Game/Input/Actions/IA_Jump";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/EnhancedInput" );
    const Int32 actionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "InputAction" );
    CTestByteWriter body;
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, Ue4, Ue5 ); p.None(); }
    writer.AddExport( actionClass, 0, "IA_Jump", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

bool
WritePackages( void )
{
    GUCEF::vector< UInt8 > bytes;
    BuildHeroPackage( bytes );
    if ( !WriteWorkFile( "graph/Content/Characters/BP_Hero.uasset", bytes ) )
        return false;
    BuildWidgetPackage( true, bytes );
    if ( !WriteWorkFile( "graph/Content/UI/WBP_Menu.uasset", bytes ) )
        return false;
    BuildWidgetPackage( false, bytes );
    if ( !WriteWorkFile( "graph/Content/UI/WBP_Empty.uasset", bytes ) )
        return false;
    BuildActionPackage( bytes );
    return WriteWorkFile( "graph/Content/Input/Actions/IA_Jump.uasset", bytes );
}

/*-------------------------------------------------------------------------*/

const CAssetDataObject*
FindReport( const CAssetScene& scene, const CORE::CString& name )
{
    for ( size_t o=0; o<scene.dataObjects.size(); ++o )
        if ( CAssetDataObject::KindGraphReport == scene.dataObjects[ o ].kind && name == scene.dataObjects[ o ].name )
            return &scene.dataObjects[ o ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The count of the entry of an array of objects that has the attribute 'key' with the given value, -1 when there is none */
Int32
CountOf( const CORE::CDataNode& payload, const char* list, const char* key, const CORE::CString& value )
{
    const CORE::CDataNode* array = payload.FindChild( list );
    if ( GUCEF_NULL == array )
        return -1;
    for ( const CORE::CDataNode* entry = array->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        if ( value == entry->GetAttributeValue( key ).AsString() )
            return entry->GetAttributeValue( "count" ).AsInt32( -1 );
    return -1;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
EntryAt( const CORE::CDataNode& payload, const char* list, UInt32 index )
{
    const CORE::CDataNode* array = payload.FindChild( list );
    if ( GUCEF_NULL == array )
        return GUCEF_NULL;
    const CORE::CDataNode* entry = array->GetFirstChild();
    for ( UInt32 i=0; i<index && GUCEF_NULL != entry; ++i )
        entry = entry->GetNext();
    return entry;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealGraphReportTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.GraphReport" );

    GUCEF_TESTFW_TESTCASE( "GraphReport: events, input, functions and macros with their node classes, called functions and variables of a Blueprint" )
    try
    {
        ASSERT_TRUE( WritePackages() );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportToScene( "Content/Characters/BP_Hero.uasset", "graph", scene, report ) );
        const CAssetDataObject* object = FindReport( scene, "BP_Hero_graphReport" );
        ASSERT_TRUE( GUCEF_NULL != object && "Blueprint" == object->className );
        const CORE::CDataNode& payload = object->payload;
        ASSERT_TRUE( "BP_Hero" == payload.GetAttributeValue( "blueprint" ).AsString() );
        ASSERT_TRUE( 13 == payload.GetAttributeValue( "nodeCount" ).AsInt32( -1 ) && 0 == payload.GetAttributeValue( "unreadNodes" ).AsInt32( -1 ) );

        // the events in the order of the package
        const CORE::CDataNode* events = payload.FindChild( "events" );
        ASSERT_TRUE( GUCEF_NULL != events && 5 == events->GetNrOfDirectChildNodes() );
        const char* kinds[] = { "event", "customEvent", "enhancedInputAction", "inputKey", "componentBoundEvent" };
        const char* names[] = { "BeginPlay", "OnHit", "IA_Jump", "SpaceBar", "OnComponentBeginOverlap" };
        for ( UInt32 e=0; e<5; ++e )
        {
            const CORE::CDataNode* entry = EntryAt( payload, "events", e );
            ASSERT_TRUE( GUCEF_NULL != entry && kinds[ e ] == entry->GetAttributeValue( "kind" ).AsString() && names[ e ] == entry->GetAttributeValue( "name" ).AsString() );
        }
        ASSERT_TRUE( "Trigger" == EntryAt( payload, "events", 4 )->GetAttributeValue( "owner" ).AsString() );

        // the input action is the object that the input converter makes of the action
        const CORE::CDataNode* action = EntryAt( payload, "events", 2 )->FindChild( "action" );
        ASSERT_TRUE( GUCEF_NULL != action && "ref" == action->GetAttributeValue( "type" ).AsString() );
        const CORE::CDataNode* value = action->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != value && "IA_Jump" == value->GetAttributeValue( "object" ).AsString() && !value->GetAttributeValue( "path" ).AsString().IsNULLOrEmpty() );
        CAssetScene actionScene;
        CConversionReport actionReport;
        ASSERT_TRUE( ImportToScene( "Content/Input/Actions/IA_Jump.uasset", "graph", actionScene, actionReport ) );
        ASSERT_TRUE( 1 == actionScene.dataObjects.size() && CAssetDataObject::KindInputActions == actionScene.dataObjects[ 0 ].kind && value->GetAttributeValue( "object" ).AsString() == actionScene.dataObjects[ 0 ].name );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Graph logic reported as data, not converted: 13 nodes, 5 events" ) && 1 == CountItems( report, REPORTITEM_INFO, "input IA_Jump, SpaceBar" ) );
        bool referencesAction = false;
        for ( size_t r=0; r<object->references.size(); ++r )
            if ( object->references[ r ].via.HasSubstr( "IA_Jump" ) >= 0 )
                referencesAction = true;
        ASSERT_TRUE( referencesAction );

        // the functions and macros of the Blueprint
        ASSERT_TRUE( 2 == payload.FindChild( "functions" )->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* heal = EntryAt( payload, "functions", 0 );
        ASSERT_TRUE( GUCEF_NULL != heal && "Heal" == heal->GetAttributeValue( "name" ).AsString() && !heal->GetAttributeValue( "macro" ).AsBool( true ) && 3 == heal->GetAttributeValue( "nodeCount" ).AsInt32( -1 ) );
        ASSERT_TRUE( 1 == CountOf( *heal, "nodes", "class", "K2Node_FunctionEntry" ) && 1 == CountOf( *heal, "nodes", "class", "K2Node_CallFunction" ) && 1 == CountOf( *heal, "nodes", "class", "K2Node_VariableSet" ) );
        const CORE::CDataNode* flash = EntryAt( payload, "functions", 1 );
        ASSERT_TRUE( GUCEF_NULL != flash && "Flash" == flash->GetAttributeValue( "name" ).AsString() && flash->GetAttributeValue( "macro" ).AsBool( false ) && 1 == CountOf( *flash, "nodes", "class", "K2Node_Tunnel" ) );

        // the event graph
        ASSERT_TRUE( 2 == CountOf( payload, "eventGraph", "class", "K2Node_CallFunction" ) && 1 == CountOf( payload, "eventGraph", "class", "K2Node_Knot" ) && 1 == CountOf( payload, "eventGraph", "class", "K2Node_Event" ) );
        ASSERT_TRUE( -1 == CountOf( payload, "eventGraph", "class", "K2Node_FunctionEntry" ) );

        // what the nodes call, read and write
        ASSERT_TRUE( 2 == CountOf( payload, "calledFunctions", "name", "KismetSystemLibrary::PrintString" ) && 1 == CountOf( payload, "calledFunctions", "name", "Heal" ) );
        ASSERT_TRUE( 1 == CountOf( payload, "variablesRead", "name", "Health" ) && 1 == CountOf( payload, "variablesWritten", "name", "Health" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GraphReport: the event graph of a widget Blueprint is reported, a Blueprint without nodes has no report" )
    try
    {
        ASSERT_TRUE( WritePackages() );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportToScene( "Content/UI/WBP_Menu.uasset", "graph", scene, report ) );
        const CAssetDataObject* object = FindReport( scene, "WBP_Menu_graphReport" );
        ASSERT_TRUE( GUCEF_NULL != object && "WidgetBlueprint" == object->className );
        ASSERT_TRUE( 2 == object->payload.GetAttributeValue( "nodeCount" ).AsInt32( -1 ) && 0 == object->payload.FindChild( "events" )->GetNrOfDirectChildNodes() && 0 == object->payload.FindChild( "functions" )->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( 1 == CountOf( object->payload, "calledFunctions", "name", "Widget::SetVisibility" ) && 1 == CountOf( object->payload, "variablesRead", "name", "IsOpen" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_SKIPPED, "Class WidgetBlueprint" ) );

        CAssetScene emptyScene;
        CConversionReport emptyReport;
        ImportToScene( "Content/UI/WBP_Empty.uasset", "graph", emptyScene, emptyReport );     // nothing is converted: the import has no result
        ASSERT_TRUE( GUCEF_NULL == FindReport( emptyScene, "WBP_Empty_graphReport" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
