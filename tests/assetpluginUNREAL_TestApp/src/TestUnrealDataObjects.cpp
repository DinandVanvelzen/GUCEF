/*
 *  assetpluginUNREAL_TestApp: Tests of the data objects of the importer: enumerations, structures, data assets, the data export of properties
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#include "assetpluginUNREAL_CUnrealUserTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H
#include "assetpluginUNREAL_CUnrealExportText.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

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

#include "TestUnrealDataObjects.h"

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
CTestType T( const char* name, const CTestType& a, const CTestType& b ) { return CTestType( name, a, b ); }

bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-5;
}

/** The versions the package tests run with: UE 5 with the classic tag layout, UE 5 with the complete type names, UE 4 */
struct SVersion { Int32 legacy; Int32 ue4; Int32 ue5; };
const SVersion Versions[] = { { -8, 522, 1008 }, { -9, 522, 1018 }, { -7, 517, 0 } };

/** The property node of the data form with the name, below an array node */
const CORE::CDataNode*
FindProperty( const CORE::CDataNode& list, const char* name )
{
    for ( const CORE::CDataNode* child = list.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        if ( child->GetAttributeValue( "name" ).AsString() == name )
            return child;
    return GUCEF_NULL;
}

/** A node of the tree that CUnrealPropertyReader makes: the name, the type text and the value */
CORE::CDataNode*
AddSource( CORE::CDataNode& parent, const char* name, const char* type, const CORE::CVariant& value )
{
    CORE::CDataNode* node = parent.AddChild( CORE::CString( name ) );
    node->SetAttribute( "type", CORE::CString( type ) );
    node->SetValue( value );
    return node;
}

/** A package of the versions with a class import and the meshes: /Game/Meshes/SM_Marker is import -2 below the package import -1 */
void
BuildReferencePackage( const SVersion& version, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( version.legacy, version.ue4, version.ue5 );
    writer.packageName = "/Game/Data/Holder";
    writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Meshes/SM_Marker" );
    writer.AddImport( "/Script/Engine", "StaticMesh", -1, "SM_Marker" );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Actor" );
    writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Data/E_Missing" );
    writer.AddImport( "/Script/Engine", "StaticMesh", -5, "SM_Elsewhere" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    p.None();
    writer.AddExport( -4, 0, "Holder", body );
    writer.Build( bytes );
}

/** Opens the reference package; the bytes must outlive the package only until it is opened (a copy is taken) */
bool
OpenReferencePackage( const SVersion& version, CUnrealPackage& package )
{
    GUCEF::vector< UInt8 > bytes;
    BuildReferencePackage( version, bytes );
    return package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "holder" );
}

/** The soft object path in the form of the versions, as TestUnrealProperties writes it */
void
WriteSoftPath( CTestPackageWriter& package, CTestByteWriter& b, const CORE::CString& packageName, const CORE::CString& assetName )
{
    CUnrealSoftObjectPath path;
    path.packageName = packageName;
    path.assetName = assetName;
    if ( package.ue5 >= UE5_ADD_SOFTOBJECTPATH_LIST )
    {
        package.softPaths.push_back( path );
        b.I32( (Int32) package.softPaths.size() - 1 );
    }
    else
    if ( package.ue5 >= UE5_SOFTOBJECTPATH_REMOVE_ASSET_PATH_FNAMES )
    {
        package.names.WriteName( b, path.packageName );
        package.names.WriteName( b, path.assetName );
        b.Str( path.subPath );
    }
    else
    if ( package.ue4 >= UE4_ADDED_SOFT_OBJECT_PATH )
    {
        package.names.WriteName( b, path.packageName + "." + path.assetName );
        b.Str( path.subPath );
    }
    else
        b.Str( path.packageName + "." + path.assetName + ":" );
}

/** A package with the enumeration E_MoveState: three entries and the sentinel in the native part, display names in the properties */
void
BuildEnumPackage( const SVersion& version, bool withEntryList, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( version.legacy, version.ue4, version.ue5 );
    writer.packageName = "/Game/Data/E_MoveState";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 classIndex = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "UserDefinedEnum" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "UniqueNameIndex", T( "UInt32Property" ) );
    body.U32( 3 );
    p.End( o );
    o = p.Begin( "DisplayNameMap", T( "MapProperty", T( "NameProperty" ), T( "TextProperty" ) ) );
    body.I32( 0 );
    body.I32( 3 );
    const char* const entries[ 3 ] = { "NewEnumerator0", "NewEnumerator1", "NewEnumerator2" };
    const char* const displays[ 3 ] = { "Idle", "Walk", "Run" };
    for ( UInt32 i=0; i<3; ++i )
    {
        writer.names.WriteName( body, entries[ i ] );
        body.U32( 2 );
        body.U8( 0 );
        body.Str( "NS" );
        body.Str( CORE::CString( "Key" ) + entries[ i ] );
        body.Str( displays[ i ] );
    }
    p.End( o );
    p.None();
    body.I32( 0 );                   // no GUID
    if ( withEntryList )
    {
        body.I32( 4 );
        for ( UInt32 i=0; i<3; ++i )
        {
            writer.names.WriteName( body, CORE::CString( "E_MoveState::" ) + entries[ i ] );
            body.I64( (Int64) i );
        }
        writer.names.WriteName( body, "E_MoveState::E_MoveState_MAX" );
        body.I64( 3 );
        body.U8( 0 );                // the form of the enumeration
    }
    writer.AddExport( classIndex, 0, "E_MoveState", body );
    writer.Build( bytes );
}

/** A package with a structure ST_Waypoint: its editor data is a sub object that holds the member descriptions */
void
BuildStructPackage( const SVersion& version, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( version.legacy, version.ue4, version.ue5 );
    writer.packageName = "/Game/Data/ST_Waypoint";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 structClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "UserDefinedStruct" );
    const Int32 editorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "UserDefinedStructEditorData" );
    const Int32 vectorStruct = writer.AddImport( "/Script/CoreUObject", "ScriptStruct", scriptPackage, "Vector" );

    CTestByteWriter structBody;
    writer.BeginBody( structBody );
    {
        CTestPropertyWriter p( structBody, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "EditorData", T( "ObjectProperty" ) );
        structBody.I32( 2 );
        p.End( o );
        p.None();
        structBody.I32( 0 );
    }
    writer.AddExport( structClass, 0, "ST_Waypoint", structBody );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "UniqueNameId", T( "UInt32Property" ) );
    body.U32( 8 );
    p.End( o );
    o = p.Begin( "VariablesDescriptions", T( "ArrayProperty", StructType( "StructVariableDescription" ) ) );
    body.I32( 6 );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "VariablesDescriptions", "StructVariableDescription" );
    struct SMember { const char* varName; const char* friendly; const char* category; const char* subCategory; Int32 object; const char* container; const char* defaultValue; };
    const char* const guid = "0123456789ABCDEF0123456789ABCDEF";
    const CORE::CString waitName = CORE::CString( "bWait_3_" ) + guid;
    const CORE::CString radiusName = CORE::CString( "Radius_5_" ) + guid;
    const CORE::CString countName = CORE::CString( "Count_7_" ) + guid;
    const CORE::CString offsetName = CORE::CString( "Offset_9_" ) + guid;
    const CORE::CString pointsName = CORE::CString( "Points_11_" ) + guid;
    const SMember members[ 5 ] =
    {
        { waitName.C_String(), "bWait", "bool", "", 0, "EPinContainerType::None", "True" },
        { radiusName.C_String(), "Radius", "real", "float", 0, "EPinContainerType::None", "2.500000" },
        { countName.C_String(), "Count", "int", "", 0, "EPinContainerType::None", "3" },
        { offsetName.C_String(), "Offset", "struct", "", vectorStruct, "EPinContainerType::None", "(X=1.000000,Y=2.000000,Z=3.000000)" },
        { pointsName.C_String(), "Points", "int", "", 0, "EPinContainerType::Array", "(1,2,3)" }
    };
    for ( UInt32 m=0; m<5; ++m )
    {
        CTestPropertyWriter::SOpen a = p.Begin( "VarName", T( "NameProperty" ) );
        writer.names.WriteName( body, members[ m ].varName );
        p.End( a );
        a = p.Begin( "FriendlyName", T( "StrProperty" ) );
        body.Str( members[ m ].friendly );
        p.End( a );
        a = p.Begin( "DefaultValue", T( "StrProperty" ) );
        body.Str( members[ m ].defaultValue );
        p.End( a );
        a = p.Begin( "Category", T( "NameProperty" ) );
        writer.names.WriteName( body, members[ m ].category );
        p.End( a );
        a = p.Begin( "SubCategory", T( "NameProperty" ) );
        writer.names.WriteName( body, 0 == strlen( members[ m ].subCategory ) ? "None" : members[ m ].subCategory );
        p.End( a );
        if ( 0 != members[ m ].object )
        {
            a = p.Begin( "SubCategoryObject", T( "ObjectProperty" ) );
            body.I32( members[ m ].object );
            p.End( a );
        }
        a = p.Begin( "ContainerType", T( "EnumProperty", T( "EPinContainerType" ), T( "ByteProperty" ) ) );
        writer.names.WriteName( body, members[ m ].container );
        p.End( a );
        p.None();
    }
    // the sixth description: a byte with the enumeration E_MoveState named by a soft path
    {
        CTestPropertyWriter::SOpen a = p.Begin( "VarName", T( "NameProperty" ) );
        writer.names.WriteName( body, CORE::CString( "State_13_" ) + guid );
        p.End( a );
        a = p.Begin( "FriendlyName", T( "StrProperty" ) );
        body.Str( "State" );
        p.End( a );
        a = p.Begin( "DefaultValue", T( "StrProperty" ) );
        body.Str( "NewEnumerator1" );
        p.End( a );
        a = p.Begin( "Category", T( "NameProperty" ) );
        writer.names.WriteName( body, "byte" );
        p.End( a );
        a = p.Begin( "SubCategoryObject", T( "SoftObjectProperty" ) );
        WriteSoftPath( writer, body, "/Game/Data/E_MoveState", "E_MoveState" );
        p.End( a );
        p.None();
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
    p.None();
    writer.AddExport( editorClass, 1, "UserDefinedStructEditorData_0", body );
    writer.Build( bytes );
}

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

const CAssetDataObject*
FindObject( const CAssetScene& scene, const CORE::CString& name )
{
    for ( size_t i=0; i<scene.dataObjects.size(); ++i )
        if ( scene.dataObjects[ i ].name == name )
            return &scene.dataObjects[ i ];
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealDataObjectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.DataObjects" );

    GUCEF_TESTFW_TESTCASE( "DataExport: scalars, names, texts and enumerations become typed properties with friendly names" )
    try
    {
        CUnrealPackage package;
        ASSERT_TRUE( OpenReferencePackage( Versions[ 0 ], package ) );
        CUnrealObjectPathResolver resolver;
        CUnrealDataExporter exporter( package, resolver );

        CORE::CDataNode source( "root" );
        AddSource( source, "bFlag", "BoolProperty", CORE::CVariant( true ) );
        AddSource( source, "Count", "IntProperty", CORE::CVariant( (Int32) 7 ) );
        AddSource( source, "Big", "UInt32Property", CORE::CVariant( (UInt32) 4000000000U ) );
        AddSource( source, "Wide", "Int64Property", CORE::CVariant( (Int64) -5000000000LL ) );
        AddSource( source, "Ratio", "FloatProperty", CORE::CVariant( 0.5f ) );
        AddSource( source, "Precise", "DoubleProperty", CORE::CVariant( 0.25 ) );
        AddSource( source, "Label", "StrProperty", CORE::CVariant( CORE::CString( "hi" ) ) );
        AddSource( source, "Nothing", "NameProperty", CORE::CVariant( CORE::CString( "None" ) ) );
        AddSource( source, "Socket", "NameProperty", CORE::CVariant( CORE::CString( "hand_r" ) ) );
        CORE::CDataNode* caption = AddSource( source, "Caption", "TextProperty", CORE::CVariant( CORE::CString( "Hello" ) ) );
        caption->SetAttribute( "key", CORE::CString( "K1" ) );
        caption->SetAttribute( "namespace", CORE::CString( "NS" ) );
        AddSource( source, "State", "ByteProperty(E_MoveState)", CORE::CVariant( CORE::CString( "E_MoveState::NewEnumerator2" ) ) );
        AddSource( source, "Mode", "EnumProperty(EFoo(/Script/Foo),ByteProperty)", CORE::CVariant( CORE::CString( "EFoo::Second" ) ) );
        AddSource( source, "Raw", "ByteProperty", CORE::CVariant( (UInt8) 200 ) );
        AddSource( source, "Speed_12_0123456789ABCDEF0123456789ABCDEF", "IntProperty", CORE::CVariant( (Int32) 9 ) );
        CORE::CDataNode* broken = AddSource( source, "Broken", "IntProperty", CORE::CVariant( (Int32) 1 ) );
        broken->SetAttribute( "unread", true );

        CORE::CDataNode out( "properties", GUCEF_DATATYPE_ARRAY );
        ASSERT_FALSE( exporter.ExportProperties( source, out ) );     // the unread property is the one that is left out
        ASSERT_TRUE( GUCEF_NULL == FindProperty( out, "Broken" ) );
        ASSERT_TRUE( 1 == exporter.GetNotes().size() && exporter.GetNotes()[ 0 ].HasSubstr( "Broken" ) >= 0 );

        const CORE::CDataNode* node = FindProperty( out, "bFlag" );
        ASSERT_TRUE( GUCEF_NULL != node && "bool" == node->GetAttributeValue( "type" ).AsString() && node->GetAttributeValue( "value" ).AsBool( false ) );
        node = FindProperty( out, "Count" );
        ASSERT_TRUE( GUCEF_NULL != node && "int" == node->GetAttributeValue( "type" ).AsString() && 7 == node->GetAttributeValue( "value" ).AsInt32() );
        node = FindProperty( out, "Big" );
        ASSERT_TRUE( GUCEF_NULL != node && "int64" == node->GetAttributeValue( "type" ).AsString() && 4000000000LL == node->GetAttributeValue( "value" ).AsInt64() );
        node = FindProperty( out, "Wide" );
        ASSERT_TRUE( GUCEF_NULL != node && "int64" == node->GetAttributeValue( "type" ).AsString() && -5000000000LL == node->GetAttributeValue( "value" ).AsInt64() );
        node = FindProperty( out, "Ratio" );
        ASSERT_TRUE( GUCEF_NULL != node && "float" == node->GetAttributeValue( "type" ).AsString() && Near( 0.5, node->GetAttributeValue( "value" ).AsFloat64() ) );
        node = FindProperty( out, "Precise" );
        ASSERT_TRUE( GUCEF_NULL != node && "double" == node->GetAttributeValue( "type" ).AsString() && Near( 0.25, node->GetAttributeValue( "value" ).AsFloat64() ) );
        node = FindProperty( out, "Label" );
        ASSERT_TRUE( GUCEF_NULL != node && "string" == node->GetAttributeValue( "type" ).AsString() && "hi" == node->GetAttributeValue( "value" ).AsString() );
        node = FindProperty( out, "Nothing" );
        ASSERT_TRUE( GUCEF_NULL != node && "name" == node->GetAttributeValue( "type" ).AsString() && node->GetAttributeValue( "value" ).AsString().IsNULLOrEmpty() );
        node = FindProperty( out, "Socket" );
        ASSERT_TRUE( GUCEF_NULL != node && "hand_r" == node->GetAttributeValue( "value" ).AsString() );
        node = FindProperty( out, "Caption" );
        ASSERT_TRUE( GUCEF_NULL != node && "text" == node->GetAttributeValue( "type" ).AsString() && "Hello" == node->GetAttributeValue( "value" ).AsString() && !node->IsAttribute( "key" ) && !node->IsAttribute( "namespace" ) );
        node = FindProperty( out, "State" );
        ASSERT_TRUE( GUCEF_NULL != node && "enum" == node->GetAttributeValue( "type" ).AsString() );
        const CORE::CDataNode* enumValue = node->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != enumValue && "E_MoveState" == enumValue->GetAttributeValue( "enum" ).AsString() && "NewEnumerator2" == enumValue->GetAttributeValue( "value" ).AsString() );
        node = FindProperty( out, "Mode" );
        ASSERT_TRUE( GUCEF_NULL != node && "enum" == node->GetAttributeValue( "type" ).AsString() && "EFoo" == node->FindChild( "value" )->GetAttributeValue( "enum" ).AsString() && "Second" == node->FindChild( "value" )->GetAttributeValue( "value" ).AsString() );
        node = FindProperty( out, "Raw" );
        ASSERT_TRUE( GUCEF_NULL != node && "int" == node->GetAttributeValue( "type" ).AsString() && 200 == node->GetAttributeValue( "value" ).AsInt32() );
        node = FindProperty( out, "Speed" );
        ASSERT_TRUE( GUCEF_NULL != node && 9 == node->GetAttributeValue( "value" ).AsInt32() );
        ASSERT_TRUE( "Speed" == CUnrealDataExporter::GetFriendlyName( "Speed_12_0123456789ABCDEF0123456789ABCDEF" ) );
        ASSERT_TRUE( "Speed_12_NOTHEX" == CUnrealDataExporter::GetFriendlyName( "Speed_12_NOTHEX" ) );
        ASSERT_TRUE( "Plain_Name" == CUnrealDataExporter::GetFriendlyName( "Plain_Name" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataExport: vectors, rotators, colours, transforms, structs, arrays, sets and maps keep their values and name their types" )
    try
    {
        CUnrealPackage package;
        ASSERT_TRUE( OpenReferencePackage( Versions[ 0 ], package ) );
        CUnrealObjectPathResolver resolver;
        CUnrealDataExporter exporter( package, resolver );

        CORE::CDataNode source( "root" );
        CORE::CDataNode* node = AddSource( source, "Loc", "StructProperty(Vector(/Script/CoreUObject))", CORE::CVariant() );
        node->SetAttribute( CORE::CString( "x" ), CORE::CVariant( 1.5 ) ); node->SetAttribute( CORE::CString( "y" ), CORE::CVariant( -2.5 ) ); node->SetAttribute( CORE::CString( "z" ), CORE::CVariant( 3.5 ) );
        node = AddSource( source, "Rot", "StructProperty(Rotator)", CORE::CVariant() );
        node->SetAttribute( CORE::CString( "pitch" ), CORE::CVariant( 10.0 ) ); node->SetAttribute( CORE::CString( "yaw" ), CORE::CVariant( 20.0 ) ); node->SetAttribute( CORE::CString( "roll" ), CORE::CVariant( 30.0 ) );
        node = AddSource( source, "Tint", "StructProperty(LinearColor)", CORE::CVariant() );
        node->SetAttribute( CORE::CString( "r" ), CORE::CVariant( 0.25f ) ); node->SetAttribute( CORE::CString( "g" ), CORE::CVariant( 0.5f ) ); node->SetAttribute( CORE::CString( "b" ), CORE::CVariant( 0.75f ) ); node->SetAttribute( CORE::CString( "a" ), CORE::CVariant( 1.0f ) );
        node = AddSource( source, "Col", "StructProperty(Color)", CORE::CVariant() );
        node->SetAttribute( CORE::CString( "r" ), CORE::CVariant( 255.0f ) ); node->SetAttribute( CORE::CString( "g" ), CORE::CVariant( 0.0f ) ); node->SetAttribute( CORE::CString( "b" ), CORE::CVariant( 51.0f ) ); node->SetAttribute( CORE::CString( "a" ), CORE::CVariant( 255.0f ) );
        node = AddSource( source, "Id", "StructProperty(Guid)", CORE::CVariant( CORE::CString( "AABBCCDD-1122-3344-5566-778899AABBCC" ) ) );
        node = AddSource( source, "Xf", "StructProperty(Transform)", CORE::CVariant() );
        CORE::CDataNode* part = node->AddChild( "rotation" ); part->SetAttribute( CORE::CString( "x" ), CORE::CVariant( 0.0 ) ); part->SetAttribute( CORE::CString( "y" ), CORE::CVariant( 0.0 ) ); part->SetAttribute( CORE::CString( "z" ), CORE::CVariant( 0.5 ) ); part->SetAttribute( CORE::CString( "w" ), CORE::CVariant( 1.0 ) );
        part = node->AddChild( "translation" ); part->SetAttribute( CORE::CString( "x" ), CORE::CVariant( 100.0 ) ); part->SetAttribute( CORE::CString( "y" ), CORE::CVariant( 200.0 ) ); part->SetAttribute( CORE::CString( "z" ), CORE::CVariant( 300.0 ) );
        part = node->AddChild( "scale3D" ); part->SetAttribute( CORE::CString( "x" ), CORE::CVariant( 1.0 ) ); part->SetAttribute( CORE::CString( "y" ), CORE::CVariant( 2.0 ) ); part->SetAttribute( CORE::CString( "z" ), CORE::CVariant( 3.0 ) );

        // a structure of tagged properties, with a member whose name has the suffix of the designer
        node = AddSource( source, "Info", "StructProperty(ST_Info)", CORE::CVariant() );
        node->SetAttribute( "struct", CORE::CString( "ST_Info" ) );
        AddSource( *node, "Hp_3_0123456789ABCDEF0123456789ABCDEF", "IntProperty", CORE::CVariant( (Int32) 5 ) );
        AddSource( *node, "bAlive_4_0123456789ABCDEF0123456789ABCDEF", "BoolProperty", CORE::CVariant( true ) );

        // arrays: of numbers, of structs and one without elements
        node = AddSource( source, "Numbers", "ArrayProperty(IntProperty)", CORE::CVariant() );
        for ( Int32 i=0; i<3; ++i )
            node->AddChild( CORE::Int32ToString( i ) )->SetValue( CORE::CVariant( (Int32) ( i * 10 ) ) );
        node = AddSource( source, "Points", "ArrayProperty(StructProperty(Vector))", CORE::CVariant() );
        for ( Int32 i=0; i<2; ++i )
        {
            CORE::CDataNode* element = node->AddChild( CORE::Int32ToString( i ) );
            element->SetAttribute( "struct", CORE::CString( "Vector" ) );
            element->SetAttribute( CORE::CString( "x" ), CORE::CVariant( (Float64) i ) ); element->SetAttribute( CORE::CString( "y" ), CORE::CVariant( 0.0 ) ); element->SetAttribute( CORE::CString( "z" ), CORE::CVariant( 0.0 ) );
        }
        AddSource( source, "Nobody", "ArrayProperty(NameProperty)", CORE::CVariant() );
        node = AddSource( source, "Tags", "SetProperty(NameProperty)", CORE::CVariant() );
        node->AddChild( "0" )->SetValue( CORE::CVariant( CORE::CString( "A" ) ) );
        node->AddChild( "1" )->SetValue( CORE::CVariant( CORE::CString( "B" ) ) );
        node = AddSource( source, "Weights", "MapProperty(NameProperty,FloatProperty)", CORE::CVariant() );
        for ( UInt32 i=0; i<2; ++i )
        {
            CORE::CDataNode* entry = node->AddChild( CORE::UInt32ToString( i ) );
            entry->AddChild( "key" )->SetValue( CORE::CVariant( CORE::CString( i == 0 ? "Light" : "Heavy" ) ) );
            entry->AddChild( "value" )->SetValue( CORE::CVariant( 0.5f * (Float32) ( i + 1 ) ) );
        }
        // an array of floats that is held as one block of bytes
        node = AddSource( source, "Packed", "ArrayProperty(FloatProperty)", CORE::CVariant() );
        {
            Float32 block[ 3 ] = { 1.0f, 2.0f, 4.0f };
            node->SetValue( CORE::CVariant( block, (UInt32) sizeof( block ), GUCEF_DATATYPE_BINARY_BLOB ) );
            node->SetAttribute( "packed", true );
            node->SetAttribute( "count", (UInt32) 3 );
            node->SetAttribute( "elementBytes", (UInt32) 4 );
        }

        CORE::CDataNode out( "properties", GUCEF_DATATYPE_ARRAY );
        ASSERT_TRUE( exporter.ExportProperties( source, out ) );

        const CORE::CDataNode* property = FindProperty( out, "Loc" );
        ASSERT_TRUE( GUCEF_NULL != property && "vector3" == property->GetAttributeValue( "type" ).AsString() && "Vector" == property->GetAttributeValue( "struct" ).AsString() && "source" == property->GetAttributeValue( "space" ).AsString() );
        const CORE::CDataNode* value = property->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != value && 3 == value->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( Near( 1.5, value->GetFirstChild()->GetValue().AsFloat64() ) && Near( -2.5, value->GetFirstChild()->GetNext()->GetValue().AsFloat64() ) && Near( 3.5, value->GetFirstChild()->GetNext()->GetNext()->GetValue().AsFloat64() ) );
        property = FindProperty( out, "Rot" );
        ASSERT_TRUE( GUCEF_NULL != property && "rotator" == property->GetAttributeValue( "type" ).AsString() && Near( 20.0, property->FindChild( "value" )->GetFirstChild()->GetNext()->GetValue().AsFloat64() ) );
        property = FindProperty( out, "Tint" );
        ASSERT_TRUE( GUCEF_NULL != property && "colour" == property->GetAttributeValue( "type" ).AsString() && 4 == property->FindChild( "value" )->GetNrOfDirectChildNodes() && Near( 0.5, property->FindChild( "value" )->GetFirstChild()->GetNext()->GetValue().AsFloat64() ) );
        property = FindProperty( out, "Col" );
        ASSERT_TRUE( GUCEF_NULL != property && "colour" == property->GetAttributeValue( "type" ).AsString() && Near( 1.0, property->FindChild( "value" )->GetFirstChild()->GetValue().AsFloat64() ) && Near( 0.2, property->FindChild( "value" )->GetFirstChild()->GetNext()->GetNext()->GetValue().AsFloat64() ) );
        property = FindProperty( out, "Id" );
        ASSERT_TRUE( GUCEF_NULL != property && "guid" == property->GetAttributeValue( "type" ).AsString() && "AABBCCDD-1122-3344-5566-778899AABBCC" == property->GetAttributeValue( "value" ).AsString() );
        property = FindProperty( out, "Xf" );
        ASSERT_TRUE( GUCEF_NULL != property && "transform" == property->GetAttributeValue( "type" ).AsString() );
        value = property->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != value && 4 == value->FindChild( "rotation" )->GetNrOfDirectChildNodes() && 3 == value->FindChild( "translation" )->GetNrOfDirectChildNodes() && Near( 3.0, value->FindChild( "scale3D" )->GetFirstChild()->GetNext()->GetNext()->GetValue().AsFloat64() ) );

        property = FindProperty( out, "Info" );
        ASSERT_TRUE( GUCEF_NULL != property && "struct" == property->GetAttributeValue( "type" ).AsString() && "ST_Info" == property->GetAttributeValue( "struct" ).AsString() );
        value = property->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != value && 2 == value->GetNrOfDirectChildNodes() && GUCEF_NULL != FindProperty( *value, "Hp" ) && 5 == FindProperty( *value, "Hp" )->GetAttributeValue( "value" ).AsInt32() && GUCEF_NULL != FindProperty( *value, "bAlive" ) );

        property = FindProperty( out, "Numbers" );
        ASSERT_TRUE( GUCEF_NULL != property && "array" == property->GetAttributeValue( "type" ).AsString() && "int" == property->GetAttributeValue( "elementType" ).AsString() && 3 == property->FindChild( "value" )->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( 20 == property->FindChild( "value" )->GetFirstChild()->GetNext()->GetNext()->GetAttributeValue( "value" ).AsInt32() );
        property = FindProperty( out, "Points" );
        ASSERT_TRUE( GUCEF_NULL != property && "vector3" == property->GetAttributeValue( "elementType" ).AsString() && 2 == property->FindChild( "value" )->GetNrOfDirectChildNodes() );
        property = FindProperty( out, "Nobody" );
        ASSERT_TRUE( GUCEF_NULL != property && "name" == property->GetAttributeValue( "elementType" ).AsString() && 0 == property->FindChild( "value" )->GetNrOfDirectChildNodes() );
        property = FindProperty( out, "Tags" );
        ASSERT_TRUE( GUCEF_NULL != property && "set" == property->GetAttributeValue( "type" ).AsString() && 2 == property->FindChild( "value" )->GetNrOfDirectChildNodes() );
        property = FindProperty( out, "Weights" );
        ASSERT_TRUE( GUCEF_NULL != property && "map" == property->GetAttributeValue( "type" ).AsString() && "name" == property->GetAttributeValue( "keyType" ).AsString() && "float" == property->GetAttributeValue( "valueType" ).AsString() );
        value = property->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != value && 2 == value->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( "Heavy" == FindProperty( *value->GetFirstChild()->GetNext(), "key" )->GetAttributeValue( "value" ).AsString() && Near( 1.0, FindProperty( *value->GetFirstChild()->GetNext(), "value" )->GetAttributeValue( "value" ).AsFloat64() ) );
        property = FindProperty( out, "Packed" );
        ASSERT_TRUE( GUCEF_NULL != property && "float" == property->GetAttributeValue( "elementType" ).AsString() && 3 == property->FindChild( "value" )->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( Near( 4.0, property->FindChild( "value" )->GetFirstChild()->GetNext()->GetNext()->GetAttributeValue( "value" ).AsFloat64() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataExport: references name the kind and the file of the pack, engine content and what is not in the pack are marked" )
    try
    {
        CUnrealPackage package;
        ASSERT_TRUE( OpenReferencePackage( Versions[ 0 ], package ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Meshes/SM_Marker", "/src/Content/Meshes/SM_Marker.uasset" );
        CUnrealDataExporter exporter( package, resolver );

        CORE::CDataNode source( "root" );
        CORE::CDataNode* node = AddSource( source, "Marker", "ObjectProperty", CORE::CVariant( (Int32) -2 ) );
        node->SetAttribute( "path", CORE::CString( "/Game/Meshes/SM_Marker.SM_Marker" ) );
        node = AddSource( source, "Owner", "ClassProperty", CORE::CVariant( (Int32) -4 ) );
        node->SetAttribute( "path", CORE::CString( "/Script/Engine.Actor" ) );
        node = AddSource( source, "Gone", "ObjectProperty", CORE::CVariant( (Int32) -6 ) );
        node->SetAttribute( "path", CORE::CString( "/Game/Data/E_Missing.SM_Elsewhere" ) );
        AddSource( source, "Empty", "ObjectProperty", CORE::CVariant( (Int32) 0 ) );
        AddSource( source, "Later", "SoftObjectProperty", CORE::CVariant( CORE::CString( "/Game/Meshes/SM_Marker.SM_Marker" ) ) );
        AddSource( source, "NoSoft", "SoftObjectProperty", CORE::CVariant( CORE::CString( "None" ) ) );

        CORE::CDataNode out( "properties", GUCEF_DATATYPE_ARRAY );
        ASSERT_TRUE( exporter.ExportProperties( source, out ) );

        const CORE::CDataNode* property = FindProperty( out, "Marker" );
        ASSERT_TRUE( GUCEF_NULL != property && "ref" == property->GetAttributeValue( "type" ).AsString() );
        const CORE::CDataNode* reference = property->FindChild( "value" );
        ASSERT_TRUE( GUCEF_NULL != reference && "model" == reference->GetAttributeValue( "kind" ).AsString() && "/src/Content/Meshes/SM_Marker.uasset" == reference->GetAttributeValue( "path" ).AsString() );
        property = FindProperty( out, "Owner" );
        ASSERT_TRUE( GUCEF_NULL != property && true == property->GetAttributeValue( "class" ).AsBool( false ) && "/Script/Engine.Actor" == property->FindChild( "value" )->GetAttributeValue( "engine" ).AsString() );
        property = FindProperty( out, "Gone" );
        ASSERT_TRUE( GUCEF_NULL != property && !property->FindChild( "value" )->IsAttribute( "kind" ) && property->FindChild( "value" )->IsAttribute( "unresolved" ) );
        property = FindProperty( out, "Empty" );
        ASSERT_TRUE( GUCEF_NULL != property && "ref" == property->GetAttributeValue( "type" ).AsString() && GUCEF_NULL == property->FindChild( "value" ) );
        property = FindProperty( out, "Later" );
        ASSERT_TRUE( GUCEF_NULL != property && "softRef" == property->GetAttributeValue( "type" ).AsString() && "/src/Content/Meshes/SM_Marker.uasset" == property->FindChild( "value" )->GetAttributeValue( "path" ).AsString() );
        property = FindProperty( out, "NoSoft" );
        ASSERT_TRUE( GUCEF_NULL != property && GUCEF_NULL == property->FindChild( "value" ) );
        // the typed reference gives the mesh relation, the soft path without a class the general one; both name the file
        ASSERT_TRUE( 2 == exporter.GetReferences().size() && "/src/Content/Meshes/SM_Marker.uasset" == exporter.GetReferences()[ 0 ].target && CAssetReference::KindUsesMesh == exporter.GetReferences()[ 0 ].kind );
        ASSERT_TRUE( "/src/Content/Meshes/SM_Marker.uasset" == exporter.GetReferences()[ 1 ].target && CAssetReference::KindDependsOn == exporter.GetReferences()[ 1 ].kind );
        ASSERT_TRUE( 1 == exporter.GetNotes().size() && exporter.GetNotes()[ 0 ].HasSubstr( "E_Missing" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataExport: export text defaults are typed by the type of the variable, text that cannot be typed is kept" )
    try
    {
        CUnrealPackage package;
        ASSERT_TRUE( OpenReferencePackage( Versions[ 0 ], package ) );
        CUnrealObjectPathResolver resolver;
        CUnrealDataExporter exporter( package, resolver );

        CORE::CDataNode list( "fields", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* property = CUnrealDataExporter::AddPropertyNode( list, "bOn", "bool" );
        exporter.ExportDefaultText( "True", *property );
        ASSERT_TRUE( property->GetAttributeValue( "default" ).AsBool( false ) );
        property = CUnrealDataExporter::AddPropertyNode( list, "Count", "int" );
        exporter.ExportDefaultText( "-3", *property );
        ASSERT_TRUE( -3 == property->GetAttributeValue( "default" ).AsInt32() );
        property = CUnrealDataExporter::AddPropertyNode( list, "Radius", "float" );
        exporter.ExportDefaultText( "2.500000", *property );
        ASSERT_TRUE( Near( 2.5, property->GetAttributeValue( "default" ).AsFloat64() ) );
        property = CUnrealDataExporter::AddPropertyNode( list, "Label", "string" );
        exporter.ExportDefaultText( "text", *property );
        ASSERT_TRUE( "text" == property->GetAttributeValue( "default" ).AsString() );
        property = CUnrealDataExporter::AddPropertyNode( list, "Offset", "vector3" );
        property->SetAttribute( "struct", CORE::CString( "Vector" ) );
        exporter.ExportDefaultText( "(X=1.000000,Y=2.000000,Z=3.000000)", *property );
        ASSERT_TRUE( 3 == property->FindChild( "default" )->GetNrOfDirectChildNodes() && Near( 2.0, property->FindChild( "default" )->GetFirstChild()->GetNext()->GetValue().AsFloat64() ) );
        property = CUnrealDataExporter::AddPropertyNode( list, "Tint", "colour" );
        property->SetAttribute( "struct", CORE::CString( "LinearColor" ) );
        exporter.ExportDefaultText( "(R=0.500000,G=0.250000,B=0.000000,A=1.000000)", *property );
        ASSERT_TRUE( 4 == property->FindChild( "default" )->GetNrOfDirectChildNodes() && Near( 0.25, property->FindChild( "default" )->GetFirstChild()->GetNext()->GetValue().AsFloat64() ) );
        property = CUnrealDataExporter::AddPropertyNode( list, "State", "enum" );
        property->SetAttribute( "enum", CORE::CString( "E_MoveState" ) );
        exporter.ExportDefaultText( "NewEnumerator1", *property );
        ASSERT_TRUE( "E_MoveState" == property->FindChild( "default" )->GetAttributeValue( "enum" ).AsString() && "NewEnumerator1" == property->FindChild( "default" )->GetAttributeValue( "value" ).AsString() );
        property = CUnrealDataExporter::AddPropertyNode( list, "Points", "array" );
        property->SetAttribute( "elementType", CORE::CString( "int" ) );
        exporter.ExportDefaultText( "(1,2,3)", *property );
        ASSERT_TRUE( 3 == property->FindChild( "default" )->GetNrOfDirectChildNodes() && 3 == property->FindChild( "default" )->GetFirstChild()->GetNext()->GetNext()->GetAttributeValue( "value" ).AsInt32() );
        property = CUnrealDataExporter::AddPropertyNode( list, "Info", "struct" );
        property->SetAttribute( "struct", CORE::CString( "ST_Info" ) );
        exporter.ExportDefaultText( "(Hp_3_0123456789ABCDEF0123456789ABCDEF=5,Name=\"x y\",bAlive=True)", *property );
        const CORE::CDataNode* members = property->FindChild( "default" );
        ASSERT_TRUE( GUCEF_NULL != members && 3 == members->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( GUCEF_NULL != FindProperty( *members, "Hp" ) && "int" == FindProperty( *members, "Hp" )->GetAttributeValue( "type" ).AsString() && 5 == FindProperty( *members, "Hp" )->GetAttributeValue( "value" ).AsInt32() );
        ASSERT_TRUE( GUCEF_NULL != FindProperty( *members, "Name" ) && "x y" == FindProperty( *members, "Name" )->GetAttributeValue( "value" ).AsString() && "string" == FindProperty( *members, "Name" )->GetAttributeValue( "type" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL != FindProperty( *members, "bAlive" ) && "bool" == FindProperty( *members, "bAlive" )->GetAttributeValue( "type" ).AsString() );
        property = CUnrealDataExporter::AddPropertyNode( list, "Odd", "map" );
        exporter.ExportDefaultText( "((A,1),(B,2))", *property );
        ASSERT_TRUE( "((A,1),(B,2))" == property->GetAttributeValue( "defaultText" ).AsString() && GUCEF_NULL == property->FindChild( "default" ) );
        property = CUnrealDataExporter::AddPropertyNode( list, "Nothing", "object" );
        exporter.ExportDefaultText( "None", *property );
        ASSERT_TRUE( !property->IsAttribute( "default" ) && GUCEF_NULL == property->FindChild( "default" ) );

        CORE::CDataNode parsed( "value" );
        ASSERT_TRUE( CUnrealExportText::Parse( "(A=1,B=\"two, (three)\",C=(D=4),5)", parsed ) );
        ASSERT_TRUE( parsed.IsAttribute( "list" ) && 4 == parsed.GetNrOfDirectChildNodes() && "two, (three)" == parsed.FindChild( "B" )->GetValue().AsString() && "4" == parsed.FindChild( "C" )->FindChild( "D" )->GetValue().AsString() );
        ASSERT_FALSE( CUnrealExportText::Parse( "(A=1", parsed ) );
        ASSERT_FALSE( CUnrealExportText::Parse( "(A=1)x", parsed ) );
        ASSERT_TRUE( "/Game/A.B" == CUnrealExportText::StripObjectPrefix( "StaticMesh'/Game/A.B'" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Enumeration: a UserDefinedEnum gives its entries from the native part and its display names, in every layout" )
    try
    {
        for ( UInt32 v=0; v<sizeof( Versions ) / sizeof( Versions[ 0 ] ); ++v )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildEnumPackage( Versions[ v ], true, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "enum" ) );
            CUnrealObjectPathResolver resolver;
            CUnrealDataExporter exporter( package, resolver );
            CUnrealUserTypeReader reader( package, exporter );
            CAssetDataObject object;
            ASSERT_TRUE( reader.ReadEnum( 0, object ) );
            ASSERT_TRUE( "E_MoveState" == object.name && CAssetDataObject::KindEnum == object.kind && "UserDefinedEnum" == object.className && reader.GetNotes().empty() );
            const CORE::CDataNode* entries = object.payload.FindChild( "entries" );
            ASSERT_TRUE( GUCEF_NULL != entries && 3 == entries->GetNrOfDirectChildNodes() );
            const CORE::CDataNode* second = entries->GetFirstChild()->GetNext();
            ASSERT_TRUE( "NewEnumerator1" == second->GetAttributeValue( "name" ).AsString() && "Walk" == second->GetAttributeValue( "display" ).AsString() && 1 == second->GetAttributeValue( "value" ).AsInt64() );
            ASSERT_TRUE( "Run" == entries->GetFirstChild()->GetNext()->GetNext()->GetAttributeValue( "display" ).AsString() && 2 == entries->GetFirstChild()->GetNext()->GetNext()->GetAttributeValue( "value" ).AsInt64() );
        }

        // without the list of entries the display names give them, and the note says so
        GUCEF::vector< UInt8 > bytes;
        BuildEnumPackage( Versions[ 0 ], false, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "enum" ) );
        CUnrealObjectPathResolver resolver;
        CUnrealDataExporter exporter( package, resolver );
        CUnrealUserTypeReader reader( package, exporter );
        CAssetDataObject object;
        ASSERT_TRUE( reader.ReadEnum( 0, object ) );
        ASSERT_TRUE( 3 == object.payload.FindChild( "entries" )->GetNrOfDirectChildNodes() && 1 == reader.GetNotes().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Structure: a UserDefinedStruct gives its members from the editor data: friendly names, types and typed defaults, in every layout" )
    try
    {
        for ( UInt32 v=0; v<sizeof( Versions ) / sizeof( Versions[ 0 ] ); ++v )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildStructPackage( Versions[ v ], bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "struct" ) );
            CUnrealObjectPathResolver resolver;
            CUnrealDataExporter exporter( package, resolver );
            CUnrealUserTypeReader reader( package, exporter );
            CAssetDataObject object;
            if ( !reader.ReadStruct( 0, object ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ReadStruct: " << reader.GetError() );
            ASSERT_TRUE( "ST_Waypoint" == object.name && CAssetDataObject::KindStruct == object.kind );
            const CORE::CDataNode* fields = object.payload.FindChild( "fields" );
            ASSERT_TRUE( GUCEF_NULL != fields && 6 == fields->GetNrOfDirectChildNodes() );
            const CORE::CDataNode* field = FindProperty( *fields, "bWait" );
            ASSERT_TRUE( GUCEF_NULL != field && "bool" == field->GetAttributeValue( "type" ).AsString() && field->GetAttributeValue( "default" ).AsBool( false ) );
            field = FindProperty( *fields, "Radius" );
            ASSERT_TRUE( GUCEF_NULL != field && "float" == field->GetAttributeValue( "type" ).AsString() && Near( 2.5, field->GetAttributeValue( "default" ).AsFloat64() ) );
            field = FindProperty( *fields, "Count" );
            ASSERT_TRUE( GUCEF_NULL != field && "int" == field->GetAttributeValue( "type" ).AsString() && 3 == field->GetAttributeValue( "default" ).AsInt32() );
            field = FindProperty( *fields, "Offset" );
            ASSERT_TRUE( GUCEF_NULL != field && "vector3" == field->GetAttributeValue( "type" ).AsString() && "Vector" == field->GetAttributeValue( "struct" ).AsString() );
            ASSERT_TRUE( GUCEF_NULL != field->FindChild( "default" ) && 3 == field->FindChild( "default" )->GetNrOfDirectChildNodes() && Near( 3.0, field->FindChild( "default" )->GetFirstChild()->GetNext()->GetNext()->GetValue().AsFloat64() ) );
            field = FindProperty( *fields, "Points" );
            ASSERT_TRUE( GUCEF_NULL != field && "array" == field->GetAttributeValue( "type" ).AsString() && "int" == field->GetAttributeValue( "elementType" ).AsString() && 3 == field->FindChild( "default" )->GetNrOfDirectChildNodes() );
            field = FindProperty( *fields, "State" );
            ASSERT_TRUE( GUCEF_NULL != field && "enum" == field->GetAttributeValue( "type" ).AsString() && "E_MoveState" == field->GetAttributeValue( "enum" ).AsString() );
            ASSERT_TRUE( GUCEF_NULL != field->FindChild( "default" ) && "NewEnumerator1" == field->FindChild( "default" )->GetAttributeValue( "value" ).AsString() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Variables: the pin types of Blueprint and structure variables give the types, containers, structures, enumerations and classes" )
    try
    {
        CUnrealPackage package;
        ASSERT_TRUE( OpenReferencePackage( Versions[ 0 ], package ) );
        CUnrealObjectPathResolver resolver;
        CUnrealDataExporter exporter( package, resolver );
        CUnrealUserTypeReader reader( package, exporter );

        // the Blueprint form: the type is the struct VarType
        CORE::CDataNode variables( "NewVariables" );
        {
            CORE::CDataNode* variable = variables.AddChild( "0" );
            AddSource( *variable, "VarName", "NameProperty", CORE::CVariant( CORE::CString( "Health_3_0123456789ABCDEF0123456789ABCDEF" ) ) );
            AddSource( *variable, "FriendlyName", "StrProperty", CORE::CVariant( CORE::CString( "Health" ) ) );
            AddSource( *variable, "DefaultValue", "StrProperty", CORE::CVariant( CORE::CString( "100.000000" ) ) );
            CORE::CDataNode* pin = variable->AddChild( "VarType" );
            pin->SetAttribute( "type", CORE::CString( "StructProperty(EdGraphPinType)" ) );
            AddSource( *pin, "PinCategory", "NameProperty", CORE::CVariant( CORE::CString( "real" ) ) );
            AddSource( *pin, "PinSubCategory", "NameProperty", CORE::CVariant( CORE::CString( "double" ) ) );
            AddSource( *pin, "ContainerType", "EnumProperty(EPinContainerType)", CORE::CVariant( CORE::CString( "EPinContainerType::None" ) ) );

            variable = variables.AddChild( "1" );
            AddSource( *variable, "FriendlyName", "StrProperty", CORE::CVariant( CORE::CString( "Targets" ) ) );
            pin = variable->AddChild( "VarType" );
            pin->SetAttribute( "type", CORE::CString( "StructProperty(EdGraphPinType)" ) );
            AddSource( *pin, "PinCategory", "NameProperty", CORE::CVariant( CORE::CString( "object" ) ) );
            CORE::CDataNode* object = AddSource( *pin, "PinSubCategoryObject", "ObjectProperty", CORE::CVariant( (Int32) -4 ) );
            object->SetAttribute( "path", CORE::CString( "/Script/Engine.Actor" ) );
            AddSource( *pin, "ContainerType", "EnumProperty(EPinContainerType)", CORE::CVariant( CORE::CString( "EPinContainerType::Array" ) ) );

            variable = variables.AddChild( "2" );
            AddSource( *variable, "FriendlyName", "StrProperty", CORE::CVariant( CORE::CString( "Costs" ) ) );
            pin = variable->AddChild( "VarType" );
            pin->SetAttribute( "type", CORE::CString( "StructProperty(EdGraphPinType)" ) );
            AddSource( *pin, "PinCategory", "NameProperty", CORE::CVariant( CORE::CString( "name" ) ) );
            AddSource( *pin, "ContainerType", "EnumProperty(EPinContainerType)", CORE::CVariant( CORE::CString( "EPinContainerType::Map" ) ) );
            CORE::CDataNode* terminal = pin->AddChild( "PinValueType" );
            AddSource( *terminal, "TerminalCategory", "NameProperty", CORE::CVariant( CORE::CString( "struct" ) ) );
            object = AddSource( *terminal, "TerminalSubCategoryObject", "ObjectProperty", CORE::CVariant( (Int32) -4 ) );
            object->SetAttribute( "path", CORE::CString( "/Game/Data/ST_Cost.ST_Cost" ) );

            variable = variables.AddChild( "3" );
            AddSource( *variable, "FriendlyName", "StrProperty", CORE::CVariant( CORE::CString( "Broken" ) ) );
            CORE::CDataNode* unread = variable->AddChild( "VarType" );
            unread->SetAttribute( "type", CORE::CString( "StructProperty(EdGraphPinType)" ) );
            unread->SetAttribute( "unread", true );
        }
        CORE::CDataNode out( "variables", GUCEF_DATATYPE_ARRAY );
        reader.ReadVariables( variables, true, out );
        ASSERT_TRUE( 4 == out.GetNrOfDirectChildNodes() );
        const CORE::CDataNode* variable = FindProperty( out, "Health" );
        ASSERT_TRUE( GUCEF_NULL != variable && "double" == variable->GetAttributeValue( "type" ).AsString() && Near( 100.0, variable->GetAttributeValue( "default" ).AsFloat64() ) );
        variable = FindProperty( out, "Targets" );
        ASSERT_TRUE( GUCEF_NULL != variable && "array" == variable->GetAttributeValue( "type" ).AsString() && "ref" == variable->GetAttributeValue( "elementType" ).AsString() && "Actor" == variable->GetAttributeValue( "baseClass" ).AsString() );
        variable = FindProperty( out, "Costs" );
        ASSERT_TRUE( GUCEF_NULL != variable && "map" == variable->GetAttributeValue( "type" ).AsString() && "name" == variable->GetAttributeValue( "keyType" ).AsString() && "struct" == variable->GetAttributeValue( "valueType" ).AsString() && "ST_Cost" == variable->GetAttributeValue( "valueStruct" ).AsString() );
        variable = FindProperty( out, "Broken" );
        ASSERT_TRUE( GUCEF_NULL != variable && "unsupported" == variable->GetAttributeValue( "type" ).AsString() && 1 == reader.GetNotes().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Enumeration: values in any payload get the display text of their enumeration, native enumerations keep their name" )
    try
    {
        CAssetDataObject::TDataObjectVector objects;
        CAssetDataObject enumeration( "E_MoveState", CAssetDataObject::KindEnum );
        CORE::CDataNode* entries = enumeration.payload.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* entry = entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", CORE::CString( "NewEnumerator1" ) );
        entry->SetAttribute( "display", CORE::CString( "Walk" ) );
        entry->SetAttribute( "value", (Int64) 1 );
        objects.push_back( enumeration );

        CAssetDataObject asset( "DA_Test", CAssetDataObject::KindObject );
        CORE::CDataNode* properties = asset.payload.AddChild( "properties", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* state = CUnrealDataExporter::AddPropertyNode( *properties, "State", "enum" );
        CORE::CDataNode* value = state->AddChild( "value", GUCEF_DATATYPE_OBJECT );
        value->SetAttribute( "enum", CORE::CString( "E_MoveState" ) );
        value->SetAttribute( "value", CORE::CString( "NewEnumerator1" ) );
        CORE::CDataNode* native = CUnrealDataExporter::AddPropertyNode( *properties, "Mode", "enum" );
        value = native->AddChild( "value", GUCEF_DATATYPE_OBJECT );
        value->SetAttribute( "enum", CORE::CString( "EMovementMode" ) );
        value->SetAttribute( "value", CORE::CString( "MOVE_Walking" ) );
        objects.push_back( asset );

        ASSERT_TRUE( 1 == CUnrealDataExporter::ResolveEnumDisplays( objects ) );
        const CORE::CDataNode* resolved = objects[ 1 ].payload.FindChild( "properties" )->GetFirstChild()->FindChild( "value" );
        ASSERT_TRUE( "Walk" == resolved->GetAttributeValue( "display" ).AsString() );
        ASSERT_TRUE( !objects[ 1 ].payload.FindChild( "properties" )->GetFirstChild()->GetNext()->FindChild( "value" )->IsAttribute( "display" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: an instance of a Blueprint class is a data asset, the class default object stays part of its Blueprint, an enumeration and a structure become data objects" )
    try
    {
        // the data asset: a top level export of the class BP_Patrol_C that is no default object
        {
            CTestPackageWriter writer( -8, 522, 1008 );
            writer.packageName = "/Game/Data/DA_Patrol";
            writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Blueprints/BP_Patrol" );
            const Int32 patrolClass = writer.AddImport( "/Script/Engine", "BP_Patrol_C", -1, "BP_Patrol_C" );
            const Int32 markerPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Meshes/SM_Marker" );
            const Int32 markerMesh = writer.AddImport( "/Script/Engine", "StaticMesh", markerPackage, "SM_Marker" );
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "Speed", T( "FloatProperty" ) );
            body.F32( 3.25f );
            p.End( o );
            o = p.Begin( "State", T( "ByteProperty", T( "E_MoveState" ) ) );
            writer.names.WriteName( body, "E_MoveState::NewEnumerator1" );
            p.End( o );
            o = p.Begin( "Marker", T( "ObjectProperty" ) );
            body.I32( markerMesh );
            p.End( o );
            o = p.Begin( "Names", T( "ArrayProperty", T( "NameProperty" ) ) );
            body.I32( 2 );
            writer.names.WriteName( body, "Alpha" );
            writer.names.WriteName( body, "Beta" );
            p.End( o );
            p.None();
            writer.AddExport( patrolClass, 0, "DA_Patrol", body );
            CTestByteWriter defaultBody;
            writer.BeginBody( defaultBody );
            CTestPropertyWriter d( defaultBody, writer.names, writer.ue4, writer.ue5 );
            d.None();
            writer.AddExport( patrolClass, 0, "Default__BP_Patrol_C", defaultBody );
            GUCEF::vector< UInt8 > bytes;
            writer.Build( bytes );
            ASSERT_TRUE( WriteWorkFile( "dataobjects/Content/Data/DA_Patrol.uasset", bytes ) );

            // the mesh the data asset names is a package of the pack
            CTestPackageWriter mesh( -8, 522, 1008 );
            mesh.packageName = "/Game/Meshes/SM_Marker";
            const Int32 scriptPackage = mesh.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
            const Int32 meshClass = mesh.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMesh" );
            CTestByteWriter meshBody;
            mesh.BeginBody( meshBody );
            CTestPropertyWriter m( meshBody, mesh.names, mesh.ue4, mesh.ue5 );
            m.None();
            mesh.AddExport( meshClass, 0, "SM_Marker", meshBody );
            GUCEF::vector< UInt8 > meshBytes;
            mesh.Build( meshBytes );
            ASSERT_TRUE( WriteWorkFile( "dataobjects/Content/Meshes/SM_Marker.uasset", meshBytes ) );
        }
        {
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportToScene( "Content/Data/DA_Patrol.uasset", "dataobjects", scene, report ) );
            ASSERT_TRUE( 1 == scene.dataObjects.size() );
            const CAssetDataObject& object = scene.dataObjects[ 0 ];
            ASSERT_TRUE( "DA_Patrol" == object.name && CAssetDataObject::KindObject == object.kind && "BP_Patrol_C" == object.className );
            const CORE::CDataNode* properties = object.payload.FindChild( "properties" );
            ASSERT_TRUE( GUCEF_NULL != properties && 4 == properties->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( Near( 3.25, FindProperty( *properties, "Speed" )->GetAttributeValue( "value" ).AsFloat64() ) );
            ASSERT_TRUE( "NewEnumerator1" == FindProperty( *properties, "State" )->FindChild( "value" )->GetAttributeValue( "value" ).AsString() );
            const CORE::CDataNode* marker = FindProperty( *properties, "Marker" )->FindChild( "value" );
            ASSERT_TRUE( GUCEF_NULL != marker && "model" == marker->GetAttributeValue( "kind" ).AsString() && marker->GetAttributeValue( "path" ).AsString().HasSubstr( "Meshes/SM_Marker.uasset" ) >= 0 );
            ASSERT_TRUE( 2 == FindProperty( *properties, "Names" )->FindChild( "value" )->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Data asset of the class BP_Patrol_C" ) && 0 == CountItems( report, REPORTITEM_ERROR, "" ) && 0 == CountItems( report, REPORTITEM_SKIPPED, "" ) );
        }

        // an enumeration and a structure as packages of their own
        {
            GUCEF::vector< UInt8 > bytes;
            BuildEnumPackage( Versions[ 0 ], true, bytes );
            ASSERT_TRUE( WriteWorkFile( "dataobjects/Content/Data/E_MoveState.uasset", bytes ) );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportToScene( "Content/Data/E_MoveState.uasset", "dataobjects", scene, report ) );
            ASSERT_TRUE( 1 == scene.dataObjects.size() && CAssetDataObject::KindEnum == scene.dataObjects[ 0 ].kind && scene.dataObjects[ 0 ].sourcePath.HasSubstr( "Data/E_MoveState.uasset" ) >= 0 );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Enumeration with 3 entries" ) );
        }
        {
            GUCEF::vector< UInt8 > bytes;
            BuildStructPackage( Versions[ 0 ], bytes );
            ASSERT_TRUE( WriteWorkFile( "dataobjects/Content/Data/ST_Waypoint.uasset", bytes ) );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportToScene( "Content/Data/ST_Waypoint.uasset", "dataobjects", scene, report ) );
            ASSERT_TRUE( 1 == scene.dataObjects.size() && CAssetDataObject::KindStruct == scene.dataObjects[ 0 ].kind );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Structure with 6 members" ) && 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        }

        // the default object of a Blueprint class alone is no asset: nothing is reported for it
        {
            CTestPackageWriter writer( -8, 522, 1008 );
            writer.packageName = "/Game/Data/BP_Lone";
            writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Blueprints/BP_Lone" );
            const Int32 loneClass = writer.AddImport( "/Script/Engine", "BP_Lone_C", -1, "BP_Lone_C" );
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            p.None();
            writer.AddExport( loneClass, 0, "Default__BP_Lone_C", body );
            GUCEF::vector< UInt8 > bytes;
            writer.Build( bytes );
            ASSERT_TRUE( WriteWorkFile( "dataobjects/Content/Data/BP_Lone.uasset", bytes ) );
            CAssetScene scene;
            CConversionReport report;
            ImportToScene( "Content/Data/BP_Lone.uasset", "dataobjects", scene, report );
            ASSERT_TRUE( scene.dataObjects.empty() && 0 == CountItems( report, REPORTITEM_SKIPPED, "" ) && 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
