/*
 *  assetpluginUNREAL_TestApp: Tests of the Blueprint reader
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#include "assetpluginUNREAL_CUnrealBlueprintReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealBlueprint.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

static CTestType
T( const char* name )
{
    return CTestType( name );
}

static CTestType
T( const char* name, const CTestType& a )
{
    return CTestType( name, a );
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) <= 1e-4;
}

/*-------------------------------------------------------------------------*/

/** The variants of the test Blueprint */
struct SBlueprintVariant
{
    bool noVariableNames;       /**< the SCS nodes carry no variable name: the name comes from the template */
    bool nativeParent;          /**< the root attaches to the component Mesh of the parent class, at the socket head */
    bool cycle;                 /**< the node Base lists the root as its child */
    bool extraGraphs;           /**< a function graph with a call node, a macro instance, an add component node and a timeline */
    bool noScs;                 /**< no construction script */
    const char* blueprintClass;

    SBlueprintVariant( void ) : noVariableNames( false ), nativeParent( false ), cycle( false ), extraGraphs( false ), noScs( false ), blueprintClass( "Blueprint" ) {}
};

/*-------------------------------------------------------------------------*/

static void
WriteVectorProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double x, double y, double z )
{
    const bool wide = package.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    if ( wide ) { b.F64( x ); b.F64( y ); b.F64( z ); }
    else { b.F32( (Float32) x ); b.F32( (Float32) y ); b.F32( (Float32) z ); }
    p.End( o );
}

/*-------------------------------------------------------------------------*/

static void
WriteReferenceArray( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 first, Int32 second )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
    const Int32 count = 0 == first ? 0 : ( 0 == second ? 1 : 2 );
    b.I32( count );
    if ( count > 0 ) b.I32( first );
    if ( count > 1 ) b.I32( second );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of the lamp Blueprint: BP_Lamp with the generated class BP_Lamp_C and a construction script with
 *  DefaultSceneRoot (SceneComponent) -> Base (StaticMeshComponent) -> Light (PointLightComponent), two events and a function.
 *  The export indices are fixed: 1 Blueprint, 2 class, 3 script, 4-6 script nodes, 7-9 templates, 10-11 events, 12 function entry,
 *  13 class default object, then with extraGraphs: 14 function graph, 15 call node, 16 macro instance, 17 add component node, 18 timeline.
 */
static void
BuildBlueprintPackage( Int32 legacy, Int32 ue4, Int32 ue5, const SBlueprintVariant& variant, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/Props/BP_Lamp";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 blueprintClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, variant.blueprintClass );
    const Int32 generatedClassClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BlueprintGeneratedClass" );
    const Int32 scsClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SimpleConstructionScript" );
    const Int32 scsNodeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SCS_Node" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SceneComponent" );
    const Int32 meshClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMeshComponent" );
    const Int32 lightClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PointLightComponent" );
    const Int32 eventClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "K2Node_Event" );
    const Int32 entryClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "K2Node_FunctionEntry" );
    const Int32 actorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Actor" );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Props/SM_Base" );
    const Int32 meshObject = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, "SM_Base" );

    CTestByteWriter body;
    CTestPropertyWriter::SOpen o;

    // 1: the Blueprint
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ParentClass", T( "ObjectProperty" ) ); body.I32( actorClass ); p.End( o );
        if ( !variant.noScs )
        {
            o = p.Begin( "SimpleConstructionScript", T( "ObjectProperty" ) ); body.I32( 3 ); p.End( o );
        }
        o = p.Begin( "GeneratedClass", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        if ( variant.extraGraphs )
            WriteReferenceArray( p, body, "FunctionGraphs", 14, 0 );
        p.None();
    }
    writer.AddExport( blueprintClass, 0, "BP_Lamp", body );

    // 2: the generated class
    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( generatedClassClass, 0, "BP_Lamp_C", body );

    // 3: the construction script
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReferenceArray( p, body, "RootNodes", 4, 0 );
        WriteReferenceArray( p, body, "AllNodes", 4, 5 );
        p.None();
    }
    writer.AddExport( scsClass, 2, "SimpleConstructionScript_0", body );

    // 4-6: the script nodes
    const char* variableNames[] = { "DefaultSceneRoot", "Base", "Light" };
    const Int32 componentClasses[] = { sceneClass, meshClass, lightClass };
    for ( Int32 n=0; n<3; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ComponentClass", T( "ObjectProperty" ) ); body.I32( componentClasses[ n ] ); p.End( o );
        o = p.Begin( "ComponentTemplate", T( "ObjectProperty" ) ); body.I32( 7 + n ); p.End( o );
        if ( n < 2 )
        {
            // the root lists Base, Base lists Light; with the cycle Base lists the root as well
            if ( 1 == n && variant.cycle )
                WriteReferenceArray( p, body, "ChildNodes", 6, 4 );
            else
                WriteReferenceArray( p, body, "ChildNodes", 5 + n, 0 );
        }
        if ( !variant.noVariableNames )
        {
            o = p.Begin( "InternalVariableName", T( "NameProperty" ) ); writer.names.WriteName( body, variableNames[ n ] ); p.End( o );
        }
        if ( 0 == n && variant.nativeParent )
        {
            o = p.Begin( "ParentComponentOrVariableName", T( "NameProperty" ) ); writer.names.WriteName( body, "Mesh" ); p.End( o );
            o = p.Begin( "AttachToName", T( "NameProperty" ) ); writer.names.WriteName( body, "head" ); p.End( o );
        }
        p.None();
        writer.AddExport( scsNodeClass, 3, "SCS_Node_" + CORE::Int32ToString( n ), body );
    }

    // 7-9: the templates
    for ( Int32 n=0; n<3; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( 1 == n )
        {
            o = p.Begin( "StaticMesh", T( "ObjectProperty" ) ); body.I32( meshObject ); p.End( o );
            WriteVectorProperty( writer, p, body, "RelativeLocation", 0, 0, 10 );
        }
        if ( 2 == n )
        {
            o = p.Begin( "Intensity", T( "FloatProperty" ) ); body.F32( 8.0f ); p.End( o );
            o = p.Begin( "LightColor", StructType( "Color" ), false, 0, p.IsNewLayout() ); body.U8( 100 ); body.U8( 200 ); body.U8( 255 ); body.U8( 255 ); p.End( o );
        }
        p.None();
        writer.AddExport( componentClasses[ n ], 2, CORE::CString( variableNames[ n ] ) + "_GEN_VARIABLE", body );
    }

    // 10-12: two events and a function entry, in the event graph of the Blueprint
    for ( Int32 n=0; n<3; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
        writer.AddExport( n < 2 ? eventClass : entryClass, 1, ( n < 2 ? "K2Node_Event_" : "K2Node_FunctionEntry_" ) + CORE::Int32ToString( n < 2 ? n : 0 ), body );
    }

    // 13: the class default object
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "bLit", T( "BoolProperty" ), true ); p.End( o );
        p.None();
    }
    writer.AddExport( 2, 0, "Default__BP_Lamp_C", body );

    if ( variant.extraGraphs )
    {
        const Int32 graphClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "EdGraph" );
        const Int32 callClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "K2Node_CallFunction" );
        const Int32 macroClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "K2Node_MacroInstance" );
        const Int32 addClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "K2Node_AddComponent" );
        const Int32 timelineClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "TimelineTemplate" );
        const Int32 classes[] = { graphClass, callClass, macroClass, addClass, timelineClass };
        const char* names[] = { "EdGraph_0", "K2Node_CallFunction_0", "K2Node_MacroInstance_0", "K2Node_AddComponent_0", "TimelineTemplate_0" };
        const Int32 outers[] = { 1, 14, 1, 1, 1 };
        for ( Int32 n=0; n<5; ++n )
        {
            body = CTestByteWriter();
            writer.BeginBody( body );
            { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
            writer.AddExport( classes[ n ], outers[ n ], names[ n ], body );
        }
    }

    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static bool
HasNote( const CORE::CString::StringVector& notes, const CORE::CString& text )
{
    for ( size_t n=0; n<notes.size(); ++n )
        if ( notes[ n ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The checks of the lamp that hold for every layout */
static bool
CheckLamp( const CUnrealBlueprint& lamp )
{
    if ( "BP_Lamp" != lamp.name || CUnrealBlueprint::KIND_BLUEPRINT != lamp.kind || "/Script/Engine.Actor" != lamp.parentClassPath || "BP_Lamp_C" != lamp.generatedClassName )
        return false;
    if ( 3 != lamp.components.size() )
        return false;
    if ( -1 != lamp.components[ 0 ].parentIndex || 0 != lamp.components[ 1 ].parentIndex || 1 != lamp.components[ 2 ].parentIndex )
        return false;
    if ( "SceneComponent" != lamp.components[ 0 ].className || "StaticMeshComponent" != lamp.components[ 1 ].className || "PointLightComponent" != lamp.components[ 2 ].className )
        return false;
    if ( lamp.components[ 0 ].templateExport != 6 || lamp.components[ 1 ].templateExport != 7 || lamp.components[ 2 ].templateExport != 8 )
        return false;

    CUnrealObjectProperties mesh( lamp.components[ 1 ].properties );
    if ( "/Game/Props/SM_Base.SM_Base" != mesh.GetString( "StaticMesh" ) || !Near( mesh.GetComponent( "RelativeLocation", "z" ), 10.0 ) || !Near( mesh.GetComponent( "RelativeLocation", "x" ), 0.0 ) )
        return false;
    CUnrealObjectProperties light( lamp.components[ 2 ].properties );
    if ( !Near( light.GetDouble( "Intensity" ), 8.0 ) || !Near( light.GetComponent( "LightColor", "r" ), 255.0 ) || !Near( light.GetComponent( "LightColor", "g" ), 200.0 ) || !Near( light.GetComponent( "LightColor", "b" ), 100.0 ) || !Near( light.GetComponent( "LightColor", "a" ), 255.0 ) )
        return false;

    if ( 2 != lamp.eventGraphNodes || 1 != lamp.functions || 0 != lamp.macros || 0 != lamp.timelines || 0 != lamp.addComponentNodes )
        return false;
    CUnrealObjectProperties defaults( lamp.defaults );
    return defaults.Has( "bLit" ) && defaults.GetBool( "bLit" );
}

/*-------------------------------------------------------------------------*/

static bool
ReadLamp( Int32 legacy, Int32 ue4, Int32 ue5, const SBlueprintVariant& variant, CUnrealBlueprint& lamp, CORE::CString::StringVector& notes )
{
    GUCEF::vector< UInt8 > bytes;
    BuildBlueprintPackage( legacy, ue4, ue5, variant, bytes );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "blueprint" ) )
        return false;
    CUnrealBlueprintReader reader;
    const bool ok = reader.Read( package, 0, lamp );
    notes = reader.GetNotes();
    return ok;
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealBlueprintTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Blueprint" );

    GUCEF_TESTFW_TESTCASE( "Blueprint: a UE 5 Blueprint gives its components parent first, their template properties, the graph counts and the defaults" )
    try
    {
        CUnrealBlueprint lamp;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadLamp( -9, 522, 1012, SBlueprintVariant(), lamp, notes ) );
        ASSERT_TRUE( CheckLamp( lamp ) );
        ASSERT_TRUE( 0 == notes.size() );
        ASSERT_TRUE( "DefaultSceneRoot" == lamp.components[ 0 ].name && "Base" == lamp.components[ 1 ].name && "Light" == lamp.components[ 2 ].name );
        ASSERT_TRUE( lamp.components[ 0 ].parentNativeName.IsNULLOrEmpty() && lamp.components[ 0 ].attachSocket.IsNULLOrEmpty() );
        ASSERT_TRUE( 3 == lamp.GetLogicCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blueprint: the UE 4 layout of the same Blueprint reads the same" )
    try
    {
        CUnrealBlueprint lamp;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadLamp( -7, 517, 0, SBlueprintVariant(), lamp, notes ) );
        ASSERT_TRUE( CheckLamp( lamp ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blueprint: without variable names the template name without _GEN_VARIABLE names the component; a root on a native component keeps that name and its socket" )
    try
    {
        SBlueprintVariant variant;
        variant.noVariableNames = true;
        variant.nativeParent = true;
        CUnrealBlueprint lamp;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadLamp( -9, 522, 1012, variant, lamp, notes ) );
        ASSERT_TRUE( 3 == lamp.components.size() );
        ASSERT_TRUE( "DefaultSceneRoot" == lamp.components[ 0 ].name && "Base" == lamp.components[ 1 ].name && "Light" == lamp.components[ 2 ].name );
        ASSERT_TRUE( "Mesh" == lamp.components[ 0 ].parentNativeName && "head" == lamp.components[ 0 ].attachSocket );
        ASSERT_TRUE( lamp.components[ 1 ].parentNativeName.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blueprint: a script node that lists an ancestor as its child ends the walk with a note, each node is read once" )
    try
    {
        SBlueprintVariant variant;
        variant.cycle = true;
        CUnrealBlueprint lamp;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadLamp( -9, 522, 1012, variant, lamp, notes ) );
        ASSERT_TRUE( 3 == lamp.components.size() );
        ASSERT_TRUE( -1 == lamp.components[ 0 ].parentIndex && 0 == lamp.components[ 1 ].parentIndex && 1 == lamp.components[ 2 ].parentIndex );
        ASSERT_TRUE( HasNote( notes, "reached twice" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blueprint: functions, macros, timelines and added components are counted, nodes inside a function graph are not event graph nodes" )
    try
    {
        SBlueprintVariant variant;
        variant.extraGraphs = true;
        CUnrealBlueprint lamp;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadLamp( -9, 522, 1012, variant, lamp, notes ) );
        ASSERT_TRUE( 2 == lamp.eventGraphNodes && 1 == lamp.functions && 1 == lamp.macros && 1 == lamp.timelines && 1 == lamp.addComponentNodes );
        ASSERT_TRUE( 6 == lamp.GetLogicCount() );
        ASSERT_TRUE( 3 == lamp.components.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blueprint: the kind follows the class of the export, a Blueprint without construction script has no components" )
    try
    {
        SBlueprintVariant variant;
        variant.blueprintClass = "AnimBlueprint";
        variant.noScs = true;
        CUnrealBlueprint anim;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadLamp( -9, 522, 1012, variant, anim, notes ) );
        ASSERT_TRUE( CUnrealBlueprint::KIND_ANIMBLUEPRINT == anim.kind );
        ASSERT_TRUE( 0 == anim.components.size() );
        ASSERT_TRUE( CUnrealBlueprint::KIND_WIDGETBLUEPRINT == CUnrealBlueprint::KindOfClass( "WidgetBlueprint" ) );
        ASSERT_TRUE( CUnrealBlueprint::KIND_OTHER == CUnrealBlueprint::KindOfClass( "Material" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Blueprint: an index outside the package fails with an error and leaves an empty Blueprint" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildBlueprintPackage( -9, 522, 1012, SBlueprintVariant(), bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "blueprint" ) );
        CUnrealBlueprintReader reader;
        CUnrealBlueprint out;
        ASSERT_FALSE( reader.Read( package, 999, out ) );
        ASSERT_FALSE( reader.GetError().IsNULLOrEmpty() );
        ASSERT_TRUE( 0 == out.components.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
