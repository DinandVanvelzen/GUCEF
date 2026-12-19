/*
 *  assetpluginUNREAL_TestApp: Tests of the behavior tree, blackboard and environment query assets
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#include "gucefBEHAVETREE_CBlackboardDefinition.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#include "gucefBEHAVETREE_CEnvQueryDefinition.h"
#define GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEINSTANCE_H
#include "gucefBEHAVETREE_CBehaviorTreeInstance.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEINSTANCE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEINSTANCE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H
#include "gucefBEHAVETREE_CBehaveTaskRegistry.h"
#define GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H
#endif /* GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARD_H
#include "gucefBEHAVETREE_CBlackboard.h"
#define GUCEF_BEHAVETREE_CBLACKBOARD_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARD_H ? */

#ifndef GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#include "gucefBEHAVETREE_CIBehaveAgent.h"
#define GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#endif /* GUCEF_BEHAVETREE_CIBEHAVEAGENT_H ? */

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

#include "TestUnrealBehave.h"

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

bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-4;
}

/** The versions the package tests run with: UE 5 with the classic tag layout, UE 5 with the complete type names, UE 4 */
struct SVersion { Int32 legacy; Int32 ue4; Int32 ue5; };
const SVersion Versions[] = { { -8, 522, 1008 }, { -9, 522, 1018 }, { -7, 517, 0 } };

/*-------------------------------------------------------------------------*/

void
WriteReal( CTestPackageWriter& package, CTestByteWriter& b, double value )
{
    if ( package.ue5 >= UE5_LARGE_WORLD_COORDINATES )
        b.F64( value );
    else
        b.F32( (Float32) value );
}

/*-------------------------------------------------------------------------*/

void
BoolProperty( CTestPropertyWriter& p, const char* name, bool value )
{
    p.End( p.Begin( name, T( "BoolProperty" ), value ) );
}

/*-------------------------------------------------------------------------*/

void
FloatProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Float32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "FloatProperty" ) );
    b.F32( value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
IntProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ) );
    b.I32( value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
EnumProperty( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const char* name, const char* enumName, const char* text )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ByteProperty", T( enumName ) ) );
    package.names.WriteName( b, text );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
VectorProperty( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const char* name, double x, double y, double z )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    WriteReal( package, b, x );
    WriteReal( package, b, y );
    WriteReal( package, b, z );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
ReferenceProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 reference )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    b.I32( reference );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** An array of references to the sub objects that have the given export numbers (the first export is 0) */
void
SubObjectList( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const Int32* exports, UInt32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
    b.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        b.I32( exports[ i ] + 1 );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** A property of the text type with the given source text, as the editor stores one */
void
TextProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* text )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "TextProperty" ) );
    b.U32( 2 );
    b.U8( 0 );
    b.Str( "NS" );
    b.Str( CORE::CString( "Key" ) + name );
    b.Str( text );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** The sub object of an export with the properties that 'content' writes */
class CSubObjectWriter
{
    public:

    CSubObjectWriter( CTestPackageWriter& package, Int32 scriptPackage, Int32 outerExport ) : m_package( package ), m_script( scriptPackage ), m_outer( outerExport ) {}

    Int32 ClassOf( const char* className )
    {
        for ( size_t i=0; i<m_classNames.size(); ++i )
            if ( m_classNames[ i ] == className )
                return m_classes[ i ];
        m_classNames.push_back( className );
        m_classes.push_back( m_package.AddImport( "/Script/CoreUObject", "Class", m_script, className ) );
        return m_classes.back();
    }

    /** Starts the body of a sub object */
    void Begin( CTestByteWriter& body ) { m_package.BeginBody( body ); }

    /** Adds the sub object as an export */
    void End( const char* className, const char* objectName, const CTestByteWriter& body ) { m_package.AddExport( ClassOf( className ), m_outer, objectName, body ); }

    private:

    CTestPackageWriter& m_package;
    Int32 m_script;
    Int32 m_outer;
    GUCEF::vector< CORE::CString > m_classNames;
    GUCEF::vector< Int32 > m_classes;
};

/*-------------------------------------------------------------------------*/

/** A sub object without properties */
void
AddEmptySub( CSubObjectWriter& subs, CTestPackageWriter& writer, const char* className, const char* objectName )
{
    CTestByteWriter body;
    subs.Begin( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    p.None();
    subs.End( className, objectName, body );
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


/*-------------------------------------------------------------------------*/

/** A struct property with one name property inside, the way the selector of a blackboard key is stored */
void
BlackboardKeyProperty( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const char* name, const char* keyName )
{
    CTestPropertyWriter::SOpen key = p.Begin( name, StructType( "BlackboardKeySelector" ) );
    CTestPropertyWriter::SOpen selected = p.Begin( "SelectedKeyName", T( "NameProperty" ) );
    package.names.WriteName( b, keyName );
    p.End( selected );
    p.None();
    p.End( key );
}

/*-------------------------------------------------------------------------*/

/** A number of the engine that a query parameter can replace: DefaultValue and the data binding (0 for none) */
void
ProviderProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* structName, bool isInteger, double value, Int32 binding )
{
    CTestPropertyWriter::SOpen provider = p.Begin( name, StructType( structName ) );
    if ( isInteger )
        IntProperty( p, b, "DefaultValue", (Int32) value );
    else
        FloatProperty( p, b, "DefaultValue", (Float32) value );
    if ( 0 != binding )
        ReferenceProperty( p, b, "DataBinding", binding );
    p.None();
    p.End( provider );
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

/** An element of the Children of a composite: the target, the decorators of the link and optionally the operation "test decorator 0" */
void
WriteLink( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, bool isComposite, Int32 target, const Int32* decorators, UInt32 decoratorCount, bool withTestOperation )
{
    ReferenceProperty( p, b, isComposite ? "ChildComposite" : "ChildTask", target );
    SubObjectList( p, b, "Decorators", decorators, decoratorCount );
    if ( withTestOperation )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "DecoratorOps", T( "ArrayProperty", StructType( "BTDecoratorLogic" ) ) );
        b.I32( 1 );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "DecoratorOps", "BTDecoratorLogic" );
        EnumProperty( p, package, b, "Operation", "EBTDecoratorLogic", "EBTDecoratorLogic::Test" );
        IntProperty( p, b, "Number", 0 );
        p.None();
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );
    }
    p.None();
}

/*-------------------------------------------------------------------------*/

struct SLinkSpec
{
    bool isComposite;
    Int32 target;               /**< the reference value: the export number plus one */
    Int32 decorators[ 2 ];      /**< export numbers */
    UInt32 decoratorCount;
    bool withTestOperation;
};

void
WriteChildren( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const SLinkSpec* links, UInt32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( "Children", T( "ArrayProperty", StructType( "BTCompositeChild" ) ) );
    b.I32( (Int32) count );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "Children", "BTCompositeChild" );
    for ( UInt32 i=0; i<count; ++i )
        WriteLink( p, package, b, links[ i ].isComposite, links[ i ].target, links[ i ].decorators, links[ i ].decoratorCount, links[ i ].withTestOperation );
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** The blackboard of the tests: five keys of the types of the engine and one key of a type that is not converted */
void
BuildBlackboardPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( Versions[ 0 ].legacy, Versions[ 0 ].ue4, Versions[ 0 ].ue5 );
    writer.packageName = "/Game/AI/BB_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/AIModule" );
    const Int32 blackboardClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BlackboardData" );
    const Int32 wolfPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Characters/BP_Wolf" );
    const Int32 wolfClass = writer.AddImport( "/Script/Engine", "BlueprintGeneratedClass", wolfPackage, "BP_Wolf_C" );
    const Int32 enumPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Enums/E_MoveState" );
    const Int32 enumType = writer.AddImport( "/Script/Engine", "UserDefinedEnum", enumPackage, "E_MoveState" );

    // the key type objects are the exports 1 to 6
    const char* const keyNames[ 6 ] = { "Target", "Goal", "Alert", "Count", "State", "Odd" };
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Keys", T( "ArrayProperty", StructType( "BlackboardEntry" ) ) );
    body.I32( 6 );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "Keys", "BlackboardEntry" );
    for ( UInt32 k=0; k<6; ++k )
    {
        NameValueProperty( p, writer, body, "EntryName", keyNames[ k ] );
        ReferenceProperty( p, body, "KeyType", (Int32) k + 2 );
        BoolProperty( p, "bInstanceSynced", 0 == k );
        p.None();
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
    p.None();
    writer.AddExport( blackboardClass, 0, "BB_Test", body );

    CSubObjectWriter subs( writer, scriptPackage, 1 );
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        ReferenceProperty( q, b, "BaseClass", wolfClass );
        q.None();
        subs.End( "BlackboardKeyType_Object", "BlackboardKeyType_Object_0", b );
    }
    AddEmptySub( subs, writer, "BlackboardKeyType_Vector", "BlackboardKeyType_Vector_0" );
    AddEmptySub( subs, writer, "BlackboardKeyType_Bool", "BlackboardKeyType_Bool_0" );
    AddEmptySub( subs, writer, "BlackboardKeyType_Int", "BlackboardKeyType_Int_0" );
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        ReferenceProperty( q, b, "EnumType", enumType );
        q.None();
        subs.End( "BlackboardKeyType_Enum", "BlackboardKeyType_Enum_0", b );
    }
    AddEmptySub( subs, writer, "BlackboardKeyType_Custom", "BlackboardKeyType_Custom_0" );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A tree of the nodes that the census of the real packs holds, an external task, a native class without runtime and a service */
void
BuildTreePackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( Versions[ 0 ].legacy, Versions[ 0 ].ue4, Versions[ 0 ].ue5 );
    writer.packageName = "/Game/AI/BT_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/AIModule" );
    const Int32 treeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BehaviorTree" );
    const Int32 blackboardPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/AI/BB_Test" );
    const Int32 blackboard = writer.AddImport( "/Script/AIModule", "BlackboardData", blackboardPackage, "BB_Test" );

    // 0 tree, 1 selector, 2 sequence, 3 decorator Alert, 4 move to, 5 wait, 6 Blueprint task, 7 decorator Count, 8 move directly toward,
    // 9 play sound, 10 service
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    ReferenceProperty( p, body, "BlackboardAsset", blackboard );
    ReferenceProperty( p, body, "RootNode", 2 );
    p.None();
    writer.AddExport( treeClass, 0, "BT_Test", body );

    CSubObjectWriter subs( writer, scriptPackage, 1 );
    {
        const SLinkSpec links[ 4 ] =
        {
            { true, 3, { 3, 0 }, 1, true },
            { false, 7, { 7, 0 }, 1, false },
            { false, 9, { 0, 0 }, 0, false },
            { false, 10, { 0, 0 }, 0, false }
        };
        const Int32 services[ 1 ] = { 10 };
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        WriteChildren( q, writer, b, links, 4 );
        SubObjectList( q, b, "Services", services, 1 );
        q.None();
        subs.End( "BTComposite_Selector", "BTComposite_Selector_0", b );
    }
    {
        const SLinkSpec links[ 2 ] =
        {
            { false, 5, { 0, 0 }, 0, false },
            { false, 6, { 0, 0 }, 0, false }
        };
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        NameValueProperty( q, writer, b, "NodeName", "Attack" );
        WriteChildren( q, writer, b, links, 2 );
        q.None();
        subs.End( "BTComposite_Sequence", "BTComposite_Sequence_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        BlackboardKeyProperty( q, writer, b, "BlackboardKey", "Alert" );
        EnumProperty( q, writer, b, "FlowAbortMode", "EBTFlowAbortMode", "EBTFlowAbortMode::Self" );
        q.None();
        subs.End( "BTDecorator_Blackboard", "BTDecorator_Blackboard_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        BlackboardKeyProperty( q, writer, b, "BlackboardKey", "Target" );
        FloatProperty( q, b, "AcceptableRadius", 50.0f );
        q.None();
        subs.End( "BTTask_MoveTo", "BTTask_MoveTo_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "WaitTime", 2.0f );
        FloatProperty( q, b, "RandomDeviation", 0.5f );
        q.None();
        subs.End( "BTTask_Wait", "BTTask_Wait_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        EnumProperty( q, writer, b, "State", "E_MoveState", "E_MoveState::NewEnumerator3" );
        FloatProperty( q, b, "Range", 1200.0f );
        BoolProperty( q, "TargetPlayer", true );
        q.None();
        subs.End( "BTT_UpdateMovement_C", "BTT_UpdateMovement_C_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        BlackboardKeyProperty( q, writer, b, "BlackboardKey", "Count" );
        EnumProperty( q, writer, b, "ArithmeticOperation", "EArithmeticKeyOperation", "EArithmeticKeyOperation::Greater" );
        IntProperty( q, b, "IntValue", 3 );
        q.None();
        subs.End( "BTDecorator_Blackboard", "BTDecorator_Blackboard_1", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        BlackboardKeyProperty( q, writer, b, "BlackboardKey", "Goal" );
        q.None();
        subs.End( "BTTask_MoveDirectlyToward", "BTTask_MoveDirectlyToward_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "Volume", 0.5f );
        q.None();
        subs.End( "BTTask_PlaySound", "BTTask_PlaySound_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "Interval", 0.25f );
        BlackboardKeyProperty( q, writer, b, "BlackboardKey", "Target" );
        q.None();
        subs.End( "BTService_DefaultFocus", "BTService_DefaultFocus_0", b );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A query of two options: a donut with a query parameter and two tests, and a generator that the definition cannot hold */
void
BuildQueryPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( Versions[ 0 ].legacy, Versions[ 0 ].ue4, Versions[ 0 ].ue5 );
    writer.packageName = "/Game/AI/EQ_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/AIModule" );
    const Int32 queryClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "EnvQuery" );

    // 0 query, 1 option, 2 donut, 3 distance, 4 trace, 5 dot, 6 query parameter, 7 option, 8 composite generator
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    const Int32 options[ 2 ] = { 1, 7 };
    SubObjectList( p, body, "Options", options, 2 );
    p.None();
    writer.AddExport( queryClass, 0, "EQ_Test", body );

    CSubObjectWriter subs( writer, scriptPackage, 1 );
    {
        const Int32 tests[ 3 ] = { 3, 4, 5 };
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        ReferenceProperty( q, b, "Generator", 3 );
        SubObjectList( q, b, "Tests", tests, 3 );
        q.None();
        subs.End( "EnvQueryOption", "EnvQueryOption_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        ProviderProperty( q, b, "InnerRadius", "AIDataProviderFloatValue", false, 200.0, 7 );
        ProviderProperty( q, b, "NumberOfRings", "AIDataProviderIntValue", true, 2, 0 );
        BoolProperty( q, "bUseSpiralPattern", true );
        q.None();
        subs.End( "EnvQueryGenerator_Donut", "EnvQueryGenerator_Donut_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        EnumProperty( q, writer, b, "TestPurpose", "EEnvTestPurpose", "EEnvTestPurpose::Score" );
        EnumProperty( q, writer, b, "ScoringEquation", "EEnvTestScoreEquation", "EEnvTestScoreEquation::InverseLinear" );
        EnumProperty( q, writer, b, "DistanceMode", "EEnvTestDistance", "EEnvTestDistance::Distance2D" );
        q.None();
        subs.End( "EnvQueryTest_Distance", "EnvQueryTest_Distance_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        EnumProperty( q, writer, b, "TestPurpose", "EEnvTestPurpose", "EEnvTestPurpose::Filter" );
        ProviderProperty( q, b, "ItemHeightOffset", "AIDataProviderFloatValue", false, 40.0, 0 );
        ProviderProperty( q, b, "ContextHeightOffset", "AIDataProviderFloatValue", false, 40.0, 0 );
        q.None();
        subs.End( "EnvQueryTest_Trace", "EnvQueryTest_Trace_0", b );
    }
    AddEmptySub( subs, writer, "EnvQueryTest_Dot", "EnvQueryTest_Dot_0" );
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        NameValueProperty( q, writer, b, "ParamName", "Inner" );
        FloatProperty( q, b, "FloatValue", 250.0f );
        q.None();
        subs.End( "AIDataProvider_QueryParams", "AIDataProvider_QueryParams_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        ReferenceProperty( q, b, "Generator", 9 );
        q.None();
        subs.End( "EnvQueryOption", "EnvQueryOption_1", b );
    }
    AddEmptySub( subs, writer, "EnvQueryGenerator_Composite", "EnvQueryGenerator_Composite_0" );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A game object without a world: it records the movement that the tree asks for */
class CRecordingAgent : public BEHAVETREE::CIBehaveAgent
{
    public:

    BEHAVETREE::CBehaveMoveRequest lastRequest;
    UInt32 moveCount;
    BEHAVETREE::TBehaveMoveStatus status;

    CRecordingAgent( void ) : BEHAVETREE::CIBehaveAgent(), lastRequest(), moveCount( 0 ), status( BEHAVETREE::BEHAVEMOVESTATUS_IN_PROGRESS ) {}

    virtual bool MoveTo( const BEHAVETREE::CBehaveMoveRequest& request, BEHAVETREE::CBehaveMoveHandle& handle ) GUCEF_VIRTUAL_OVERRIDE
    {
        lastRequest = request;
        ++moveCount;
        handle.SetId( moveCount );
        return true;
    }
    virtual BEHAVETREE::TBehaveMoveStatus GetMoveStatus( const BEHAVETREE::CBehaveMoveHandle& /* handle */ ) const GUCEF_VIRTUAL_OVERRIDE { return status; }
    virtual void AbortMove( const BEHAVETREE::CBehaveMoveHandle& /* handle */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual bool GetLocation( MATH::TFloat32Vector3D& location ) const GUCEF_VIRTUAL_OVERRIDE { location = MATH::TFloat32Vector3D(); return true; }
    virtual bool GetLocationOf( const UInt64 /* objectId */, MATH::TFloat32Vector3D& /* location */ ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
};

/** The game's implementation of the Blueprint task: it succeeds at once and remembers what it was given */
class CCountingTask : public BEHAVETREE::CIExternalTaskHandler
{
    public:

    UInt32 startCount;
    Float32 range;
    CORE::CString state;

    CCountingTask( void ) : BEHAVETREE::CIExternalTaskHandler(), startCount( 0 ), range( 0.0f ), state() {}

    virtual BEHAVETREE::TBehaveNodeStatus Start( const CORE::CString& /* className */, const CORE::CDataNode& parameters, BEHAVETREE::CBlackboard& /* blackboard */, BEHAVETREE::CIBehaveAgent& /* agent */, const UInt32 /* nodeId */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++startCount;
        range = BEHAVETREE::CBehaveConfigSupport::ReadFloat( parameters, "Range", 0.0f );
        state = BEHAVETREE::CBehaveConfigSupport::ReadString( parameters, "State" );
        return BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
    }
    virtual BEHAVETREE::TBehaveNodeStatus Tick( const CORE::CString& /* className */, const CORE::CDataNode& /* parameters */, BEHAVETREE::CBlackboard& /* blackboard */, BEHAVETREE::CIBehaveAgent& /* agent */, const UInt32 /* nodeId */, const Float32 /* deltaSeconds */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        return BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED;
    }
    virtual void Abort( const CORE::CString& /* className */, const CORE::CDataNode& /* parameters */, BEHAVETREE::CBlackboard& /* blackboard */, BEHAVETREE::CIBehaveAgent& /* agent */, const UInt32 /* nodeId */ ) GUCEF_VIRTUAL_OVERRIDE
    {
    }
};

/*-------------------------------------------------------------------------*/

/** Imports the three packages of the tests; the objects are the data objects of the import of the asset named by 'relativePath' */
bool
ImportAsset( const char* relativePath, CAssetScene& scene, CConversionReport& report )
{
    return ImportToScene( relativePath, "behave", scene, report );
}

/*-------------------------------------------------------------------------*/

bool
WritePackages( void )
{
    GUCEF::vector< UInt8 > bytes;
    BuildBlackboardPackage( bytes );
    if ( !WriteWorkFile( "behave/Content/AI/BB_Test.uasset", bytes ) )
        return false;
    BuildTreePackage( bytes );
    if ( !WriteWorkFile( "behave/Content/AI/BT_Test.uasset", bytes ) )
        return false;
    BuildQueryPackage( bytes );
    return WriteWorkFile( "behave/Content/AI/EQ_Test.uasset", bytes );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealBehaveTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Behave" );

    GUCEF_TESTFW_TESTCASE( "Blackboard: the keys with their types, base class, enumeration and synchronisation; a key type that is not converted is counted by class" )
    try
    {
        ASSERT_TRUE( WritePackages() );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( "Content/AI/BB_Test.uasset", scene, report ) );
        ASSERT_TRUE( 1 == scene.dataObjects.size() );
        const CAssetDataObject& object = scene.dataObjects[ 0 ];
        ASSERT_TRUE( "BB_Test" == object.name && CAssetDataObject::KindBlackboard == object.kind && "BlackboardData" == object.className );

        BEHAVETREE::CBlackboardDefinition definition;
        ASSERT_TRUE( definition.LoadConfig( object.payload ) );
        CORE::CString problem;
        ASSERT_TRUE( definition.Validate( problem ) );
        ASSERT_TRUE( 5 == definition.GetKeys().size() );
        const BEHAVETREE::CBlackboardKeyDefinition* target = definition.FindKey( "Target" );
        ASSERT_TRUE( GUCEF_NULL != target && BEHAVETREE::BLACKBOARDKEYTYPE_OBJECT == target->GetKeyType() && "BP_Wolf_C" == target->GetBaseClass() && target->IsInstanceSynced() );
        ASSERT_TRUE( GUCEF_NULL != definition.FindKey( "Goal" ) && BEHAVETREE::BLACKBOARDKEYTYPE_VECTOR == definition.FindKey( "Goal" )->GetKeyType() && !definition.FindKey( "Goal" )->IsInstanceSynced() );
        ASSERT_TRUE( GUCEF_NULL != definition.FindKey( "Alert" ) && BEHAVETREE::BLACKBOARDKEYTYPE_BOOL == definition.FindKey( "Alert" )->GetKeyType() );
        ASSERT_TRUE( GUCEF_NULL != definition.FindKey( "Count" ) && BEHAVETREE::BLACKBOARDKEYTYPE_INT == definition.FindKey( "Count" )->GetKeyType() );
        const BEHAVETREE::CBlackboardKeyDefinition* state = definition.FindKey( "State" );
        ASSERT_TRUE( GUCEF_NULL != state && BEHAVETREE::BLACKBOARDKEYTYPE_ENUM == state->GetKeyType() && "E_MoveState" == state->GetEnumName() );
        ASSERT_TRUE( GUCEF_NULL == definition.FindKey( "Odd" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class BlackboardKeyType_Custom: 1 objects" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Blackboard with 5 keys" ) );
        // the key types and the sub objects are no assets of their own
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_SKIPPED, "BlackboardKeyType" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaviorTree: composites, tasks, decorators with operations and services of the census, the Blueprint task and the native class without runtime as external nodes counted by class" )
    try
    {
        ASSERT_TRUE( WritePackages() );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( "Content/AI/BT_Test.uasset", scene, report ) );
        ASSERT_TRUE( 1 == scene.dataObjects.size() );
        const CAssetDataObject& object = scene.dataObjects[ 0 ];
        ASSERT_TRUE( "BT_Test" == object.name && CAssetDataObject::KindBehaviorTree == object.kind && "BehaviorTree" == object.className );
        ASSERT_TRUE( 1 == object.references.size() );

        BEHAVETREE::CBehaviorTreeDefinition tree;
        ASSERT_TRUE( tree.LoadConfig( object.payload ) );
        CORE::CString problem;
        ASSERT_TRUE( tree.Validate( problem ) );
        ASSERT_TRUE( "BB_Test" == tree.GetBlackboardName() );
        const BEHAVETREE::CBehaviorTreeNodeDefinition& root = *tree.GetRoot();
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_SELECTOR == root.GetNodeType() && 4 == root.GetChildren().size() && root.GetDecorators().empty() );
        ASSERT_TRUE( 1 == root.GetServices().size() && "BTService_DefaultFocus" == root.GetServices()[ 0 ].GetClassName() );
        ASSERT_TRUE( Near( 0.25, root.GetServices()[ 0 ].GetInterval() ) && Near( 0.1, root.GetServices()[ 0 ].GetRandomDeviation() ) );
        ASSERT_TRUE( GUCEF_NULL != root.GetServices()[ 0 ].GetParameters().FindChild( "BlackboardKey" ) );

        const BEHAVETREE::CBehaviorTreeNodeDefinition& sequence = *root.GetChildren()[ 0 ];
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_SEQUENCE == sequence.GetNodeType() && "Attack" == sequence.GetName() && 2 == sequence.GetChildren().size() );
        ASSERT_TRUE( 1 == sequence.GetDecorators().size() && BEHAVETREE::BTDECORATORTYPE_BLACKBOARD == sequence.GetDecorators()[ 0 ].GetDecoratorType() );
        const BEHAVETREE::CBlackboardCondition& alert = sequence.GetDecorators()[ 0 ].GetCondition();
        ASSERT_TRUE( "Alert" == alert.GetKeyName() && BEHAVETREE::BLACKBOARDOPERATION_SET == alert.GetOperation() );
        ASSERT_TRUE( BEHAVETREE::BTFLOWABORT_SELF == sequence.GetDecorators()[ 0 ].GetFlowAbortMode() && !sequence.GetDecorators()[ 0 ].IsConditionInverted() );
        ASSERT_TRUE( BEHAVETREE::BTOBSERVERNOTIFY_ON_RESULT_CHANGE == sequence.GetDecorators()[ 0 ].GetObserverNotify() );
        ASSERT_TRUE( 1 == sequence.GetDecoratorOps().size() && BEHAVETREE::BTDECORATORLOGIC_TEST == sequence.GetDecoratorOps()[ 0 ].GetOperation() && 0 == sequence.GetDecoratorOps()[ 0 ].GetNumber() );

        const BEHAVETREE::CBehaviorTreeNodeDefinition& moveTo = *sequence.GetChildren()[ 0 ];
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_MOVE_TO == moveTo.GetNodeType() && "Target" == BEHAVETREE::CBehaveConfigSupport::ReadString( moveTo.GetParameters(), "key" ) );
        ASSERT_TRUE( Near( 50.0, BEHAVETREE::CBehaveConfigSupport::ReadFloat( moveTo.GetParameters(), "acceptableRadius", 0.0f ) ) );
        ASSERT_TRUE( BEHAVETREE::CBehaveConfigSupport::ReadBool( moveTo.GetParameters(), "usePathfinding", false ) );
        const BEHAVETREE::CBehaviorTreeNodeDefinition& wait = *sequence.GetChildren()[ 1 ];
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_WAIT == wait.GetNodeType() );
        ASSERT_TRUE( Near( 2.0, BEHAVETREE::CBehaveConfigSupport::ReadFloat( wait.GetParameters(), "waitTime", 0.0f ) ) && Near( 0.5, BEHAVETREE::CBehaveConfigSupport::ReadFloat( wait.GetParameters(), "randomDeviation", 0.0f ) ) );

        // the Blueprint task: an external task with its instance values, the enumeration by its entry and its name; the decorator of an integer key compares
        const BEHAVETREE::CBehaviorTreeNodeDefinition& update = *root.GetChildren()[ 1 ];
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_EXTERNAL == update.GetNodeType() && "BTT_UpdateMovement_C" == update.GetClassName() );
        ASSERT_TRUE( Near( 1200.0, BEHAVETREE::CBehaveConfigSupport::ReadFloat( update.GetParameters(), "Range", 0.0f ) ) );
        ASSERT_TRUE( "NewEnumerator3" == BEHAVETREE::CBehaveConfigSupport::ReadString( update.GetParameters(), "State" ) && "E_MoveState" == BEHAVETREE::CBehaveConfigSupport::ReadString( update.GetParameters(), "StateEnum" ) );
        ASSERT_TRUE( BEHAVETREE::CBehaveConfigSupport::ReadBool( update.GetParameters(), "TargetPlayer", false ) );
        ASSERT_TRUE( 1 == update.GetDecorators().size() );
        const BEHAVETREE::CBlackboardCondition& count = update.GetDecorators()[ 0 ].GetCondition();
        ASSERT_TRUE( "Count" == count.GetKeyName() && BEHAVETREE::BLACKBOARDOPERATION_GREATER == count.GetOperation() && 3 == count.GetIntValue() );

        const BEHAVETREE::CBehaviorTreeNodeDefinition& direct = *root.GetChildren()[ 2 ];
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_MOVE_DIRECTLY_TOWARD == direct.GetNodeType() && "Goal" == BEHAVETREE::CBehaveConfigSupport::ReadString( direct.GetParameters(), "key" ) );
        ASSERT_TRUE( !BEHAVETREE::CBehaveConfigSupport::ReadBool( direct.GetParameters(), "usePathfinding", true ) );
        const BEHAVETREE::CBehaviorTreeNodeDefinition& sound = *root.GetChildren()[ 3 ];
        ASSERT_TRUE( BEHAVETREE::BTNODETYPE_EXTERNAL == sound.GetNodeType() && "BTTask_PlaySound" == sound.GetClassName() );

        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class BTT_UpdateMovement_C: 1 objects" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class BTTask_PlaySound: 1 objects" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class BTService_DefaultFocus: 1 objects" ) );
        ASSERT_TRUE( 3 == CountItems( report, REPORTITEM_WARNING, "kept as external" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Behavior tree with 7 nodes, 2 decorators and 1 services" ) );
        // the nodes are no assets of their own: the Blueprint task is no data asset of a generated class
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_INFO, "Data asset of the class" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BehaviorTree: the converted documents run in the runtime: the decorator of the integer key lets the Blueprint task run, the movement task asks the agent" )
    try
    {
        ASSERT_TRUE( WritePackages() );
        CAssetScene blackboardScene;
        CConversionReport blackboardReport;
        ASSERT_TRUE( ImportAsset( "Content/AI/BB_Test.uasset", blackboardScene, blackboardReport ) );
        CAssetScene treeScene;
        CConversionReport treeReport;
        ASSERT_TRUE( ImportAsset( "Content/AI/BT_Test.uasset", treeScene, treeReport ) );
        ASSERT_TRUE( 1 == blackboardScene.dataObjects.size() && 1 == treeScene.dataObjects.size() );

        BEHAVETREE::CBlackboardDefinition definition;
        ASSERT_TRUE( definition.LoadConfig( blackboardScene.dataObjects[ 0 ].payload ) );
        BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition() );
        ASSERT_TRUE( tree->LoadConfig( treeScene.dataObjects[ 0 ].payload ) );

        // Count above 3 and no alert: the sequence is skipped, the Blueprint task runs and succeeds
        {
            BEHAVETREE::CBlackboard blackboard( definition );
            CRecordingAgent agent;
            BEHAVETREE::CBehaveTaskRegistry tasks;
            CCountingTask task;
            ASSERT_TRUE( tasks.RegisterTask( "BTT_UpdateMovement_C", &task ) );
            ASSERT_TRUE( blackboard.SetInt( "Count", 5 ) );
            BEHAVETREE::CBehaviorTreeInstance instance( tree, blackboard, agent, tasks, GUCEF_NULL, 1 );
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
            ASSERT_TRUE( 1 == task.startCount && Near( 1200.0, task.range ) && "NewEnumerator3" == task.state );
            ASSERT_TRUE( 0 == agent.moveCount );
        }
        // Count of 0: the task is skipped and the selector moves directly toward the goal, without pathfinding, until the agent arrives
        {
            BEHAVETREE::CBlackboard blackboard( definition );
            CRecordingAgent agent;
            BEHAVETREE::CBehaveTaskRegistry tasks;
            CCountingTask task;
            ASSERT_TRUE( tasks.RegisterTask( "BTT_UpdateMovement_C", &task ) );
            MATH::TFloat32Vector3D goal;
            goal.SetComponent( 0, 1.0f ); goal.SetComponent( 1, 2.0f ); goal.SetComponent( 2, 3.0f );
            ASSERT_TRUE( blackboard.SetVector( "Goal", goal ) );
            BEHAVETREE::CBehaviorTreeInstance instance( tree, blackboard, agent, tasks, GUCEF_NULL, 1 );
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
            ASSERT_TRUE( 0 == task.startCount && 1 == agent.moveCount );
            ASSERT_TRUE( Near( 2.0, agent.lastRequest.GetGoalLocation().GetComponent( 1 ) ) && !agent.lastRequest.IsPathfindingUsed() );
            agent.status = BEHAVETREE::BEHAVEMOVESTATUS_SUCCEEDED;
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.1f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "EnvQuery: the donut with a query parameter and its tests, a test and a generator without a counterpart are counted by class" )
    try
    {
        ASSERT_TRUE( WritePackages() );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( "Content/AI/EQ_Test.uasset", scene, report ) );
        ASSERT_TRUE( 1 == scene.dataObjects.size() );
        const CAssetDataObject& object = scene.dataObjects[ 0 ];
        ASSERT_TRUE( "EQ_Test" == object.name && CAssetDataObject::KindEnvQuery == object.kind && "EnvQuery" == object.className );

        BEHAVETREE::CEnvQueryDefinition query;
        ASSERT_TRUE( query.LoadConfig( object.payload ) );
        CORE::CString problem;
        ASSERT_TRUE( query.Validate( problem ) );
        ASSERT_TRUE( 1 == query.GetOptions().size() );
        const BEHAVETREE::CEnvQueryGeneratorDefinition& generator = query.GetOptions()[ 0 ].GetGenerator();
        ASSERT_TRUE( BEHAVETREE::ENVQUERYGENERATOR_DONUT == generator.GetGeneratorType() );
        ASSERT_TRUE( Near( 250.0, generator.GetInnerRadius().GetValue() ) && "Inner" == generator.GetInnerRadius().GetParameterName() );
        ASSERT_TRUE( Near( 1000.0, generator.GetOuterRadius().GetValue() ) && 2 == generator.GetRingCount() && 8 == generator.GetPointsPerRing() && generator.IsSpiralPatternUsed() );
        const BEHAVETREE::CEnvQueryOptionDefinition::TTestVector& tests = query.GetOptions()[ 0 ].GetTests();
        ASSERT_TRUE( 2 == tests.size() );
        ASSERT_TRUE( BEHAVETREE::ENVQUERYTEST_DISTANCE == tests[ 0 ].GetTestType() && BEHAVETREE::ENVQUERYPURPOSE_SCORE == tests[ 0 ].GetPurpose() );
        ASSERT_TRUE( BEHAVETREE::ENVQUERYSCORING_INVERSE_LINEAR == tests[ 0 ].GetScoringEquation() && BEHAVETREE::ENVQUERYDISTANCE_2D == tests[ 0 ].GetDistanceMode() );
        ASSERT_TRUE( BEHAVETREE::ENVQUERYTEST_TRACE == tests[ 1 ].GetTestType() && BEHAVETREE::ENVQUERYPURPOSE_FILTER == tests[ 1 ].GetPurpose() );
        ASSERT_TRUE( BEHAVETREE::ENVQUERYFILTER_MATCH == tests[ 1 ].GetFilterType() && tests[ 1 ].IsMatchValue() && Near( 40.0, tests[ 1 ].GetHeightOffset() ) );

        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class EnvQueryTest_Dot: 1 objects" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class EnvQueryGenerator_Composite: 1 objects" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Environment query with 1 options" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
