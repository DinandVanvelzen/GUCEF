/*
 *  assetpluginUNREAL_TestApp: Tests of the Blueprint converter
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

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H
#include "assetpluginUNREAL_CUnrealLegacyBulkData.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#include "assetpluginUNREAL_CUnrealBlueprintReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#include "assetpluginUNREAL_CUnrealBlueprintConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#include "assetpluginUNREAL_CUnrealSplineMeshParams.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealBlueprintConverter.h"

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
    return fabs( a - b ) <= 1e-3;
}

/*-------------------------------------------------------------------------*/

static UInt32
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

/** The first node below the parent with the name, -1 when there is none */
static Int32
ChildNamed( const CAssetScene& scene, UInt32 parent, const char* name )
{
    for ( size_t c=0; c<scene.nodes[ parent ].children.size(); ++c )
        if ( scene.nodes[ scene.nodes[ parent ].children[ c ] ].name == name )
            return (Int32) scene.nodes[ parent ].children[ c ];
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The first node of the mesh of the subtree below the node, -1 when there is none */
static Int32
MeshBelow( const CAssetScene& scene, UInt32 node )
{
    if ( scene.nodes[ node ].mesh >= 0 )
        return scene.nodes[ node ].mesh;
    for ( size_t c=0; c<scene.nodes[ node ].children.size(); ++c )
    {
        const Int32 mesh = MeshBelow( scene, scene.nodes[ node ].children[ c ] );
        if ( mesh >= 0 )
            return mesh;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode*
Prop( CUnrealBlueprint::SComponent& component, const char* name )
{
    return component.properties.AddChild( name );
}

static void
SetVector( CUnrealBlueprint::SComponent& component, const char* name, Float32 x, Float32 y, Float32 z )
{
    CORE::CDataNode* node = Prop( component, name );
    node->SetAttribute( "x", x ); node->SetAttribute( "y", y ); node->SetAttribute( "z", z );
}

static void
SetFloat( CUnrealBlueprint::SComponent& component, const char* name, Float64 value )
{
    Prop( component, name )->SetValue( CORE::CVariant( value ) );
}

static void
SetText( CUnrealBlueprint::SComponent& component, const char* name, const char* value )
{
    Prop( component, name )->SetValue( CORE::CVariant( CORE::CString( value ) ) );
}

static void
SetReference( CORE::CDataNode* node, const char* path )
{
    node->SetValue( CORE::CVariant( (Int32) -1 ) );
    node->SetAttribute( CORE::CString( "path" ), CORE::CVariant( CORE::CString( path ) ) );
}

static void
SetObject( CUnrealBlueprint::SComponent& component, const char* name, const char* path )
{
    SetReference( Prop( component, name ), path );
}

static CUnrealBlueprint::SComponent
MakeComponent( const char* name, const char* className, Int32 parentIndex )
{
    CUnrealBlueprint::SComponent component;
    component.name = name;
    component.className = className;
    component.parentIndex = parentIndex;
    return component;
}

/** The lamp of the Blueprint reader tests built by hand: DefaultSceneRoot -> Base (a mesh at (0,0,10)) -> Light (a point light, 8 candela) */
static CUnrealBlueprint
MakeLamp( void )
{
    CUnrealBlueprint lamp;
    lamp.name = "BP_Lamp";
    lamp.generatedClassName = "BP_Lamp_C";
    lamp.parentClassPath = "/Script/Engine.Actor";
    lamp.components.push_back( MakeComponent( "DefaultSceneRoot", "SceneComponent", -1 ) );
    CUnrealBlueprint::SComponent base = MakeComponent( "Base", "StaticMeshComponent", 0 );
    SetObject( base, "StaticMesh", "/Game/Props/SM_Base.SM_Base" );
    SetVector( base, "RelativeLocation", 0, 0, 10 );
    lamp.components.push_back( base );
    CUnrealBlueprint::SComponent light = MakeComponent( "Light", "PointLightComponent", 1 );
    SetFloat( light, "Intensity", 8.0 );
    SetText( light, "IntensityUnits", "ELightUnits::Candelas" );
    CORE::CDataNode* colour = Prop( light, "LightColor" );
    colour->SetAttribute( "r", (Int32) 255 ); colour->SetAttribute( "g", (Int32) 200 ); colour->SetAttribute( "b", (Int32) 100 ); colour->SetAttribute( "a", (Int32) 255 );
    lamp.components.push_back( light );
    lamp.eventGraphNodes = 2;
    lamp.functions = 1;
    lamp.defaults.AddChild( "bLit" )->SetValue( CORE::CVariant( true ) );
    return lamp;
}

/*-------------------------------------------------------------------------*/

static void
Ue4Str( CTestByteWriter& w, const char* text )
{
    w.U32( (UInt32) strlen( text ) + 1 );
    w.Raw( text, strlen( text ) + 1 );
}

static void
AllBits( CTestByteWriter& w, UInt32 count )
{
    w.U32( count );
    for ( UInt32 word=0; word<( count + 31 ) / 32; ++word )
    {
        const UInt32 left = count - word * 32;
        w.U32( left >= 32 ? 0xFFFFFFFF : ( ( 1U << left ) - 1 ) );
    }
}

static void
PushFloats( GUCEF::vector< UInt8 >& out, const Float32* values, UInt32 count )
{
    const UInt8* p = reinterpret_cast< const UInt8* >( values );
    out.insert( out.end(), p, p + count * 4 );
}

static void
Ue4Attribute( CTestByteWriter& w, const char* name, UInt32 type, UInt32 count, UInt32 valueBytes, const GUCEF::vector< UInt8 >& values, UInt32 defaultBytes )
{
    Ue4Str( w, name );
    w.U32( type ); w.U32( count ); w.U32( 1 );
    w.U32( valueBytes ); w.U32( count );
    w.Raw( values.empty() ? GUCEF_NULL : &values[ 0 ], values.size() );
    w.Zero( defaultBytes );
    w.U32( 1 );
}

/**
 *  A quad of 100 units in the mesh description layout of UE 4.25 to 4.27 with two polygon groups (the slots Mat_A and Mat_B).
 *  'slanted' moves the third corner to (50,100,0): the corners then lie at 0, 100, 50 and 0 along X.
 */
static void
BuildQuadDescription( GUCEF::vector< UInt8 >& bytes, bool slanted )
{
    CTestByteWriter w;
    AllBits( w, 4 );
    AllBits( w, 6 );
    const Int32 instanceVertex[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    for ( UInt32 i=0; i<6; ++i ) w.I32( instanceVertex[ i ] );
    AllBits( w, 5 );
    const Int32 edges[ 10 ] = { 0, 1, 1, 2, 2, 0, 2, 3, 3, 0 };
    for ( UInt32 i=0; i<10; ++i ) w.I32( edges[ i ] );
    AllBits( w, 2 );
    w.U32( 0 ); w.U32( 0 );
    w.U32( 0 ); w.U32( 1 );
    AllBits( w, 2 );
    w.U32( 4 ); w.U32( 2 );
    { GUCEF::vector< UInt8 > v; const Float32 p[ 12 ] = { 0,0,0, 100,0,0, 100,100,0, 0,100,0 }; const Float32 slant[ 12 ] = { 0,0,0, 100,0,0, 50,100,0, 0,100,0 }; PushFloats( v, slanted ? slant : p, 12 ); Ue4Attribute( w, "Position ", 1, 4, 12, v, 12 ); }
    { GUCEF::vector< UInt8 > v( 16, 0 ); Ue4Attribute( w, "CornerSharpness", 3, 4, 4, v, 4 ); }
    w.U32( 6 ); w.U32( 5 );
    { GUCEF::vector< UInt8 > v; const Float32 uv[ 12 ] = { 0,0, 1,0, 1,1, 0,0, 1,1, 0,1 }; PushFloats( v, uv, 12 ); Ue4Attribute( w, "TextureCoordinate", 2, 6, 8, v, 8 ); }
    { GUCEF::vector< UInt8 > v; for ( UInt32 i=0; i<6; ++i ) { const Float32 n[ 3 ] = { 0, 0, 1 }; PushFloats( v, n, 3 ); } Ue4Attribute( w, "Normal", 1, 6, 12, v, 12 ); }
    { GUCEF::vector< UInt8 > v; for ( UInt32 i=0; i<6; ++i ) { const Float32 n[ 3 ] = { 1, 0, 0 }; PushFloats( v, n, 3 ); } Ue4Attribute( w, "Tangent", 1, 6, 12, v, 12 ); }
    { GUCEF::vector< UInt8 > v; for ( UInt32 i=0; i<6; ++i ) { const Float32 s = -1.0f; PushFloats( v, &s, 1 ); } Ue4Attribute( w, "BinormalSign", 3, 6, 4, v, 4 ); }
    { GUCEF::vector< UInt8 > v; for ( UInt32 i=0; i<6; ++i ) { const Float32 c[ 4 ] = { 1, 0.5f, 0.25f, 1 }; PushFloats( v, c, 4 ); } Ue4Attribute( w, "Color", 0, 6, 16, v, 16 ); }
    w.U32( 5 ); w.U32( 1 );
    { GUCEF::vector< UInt8 > v( 5, 0 ); v[ 1 ] = 1; Ue4Attribute( w, "IsHard", 5, 5, 1, v, 4 ); }
    w.U32( 2 ); w.U32( 0 );
    w.U32( 2 ); w.U32( 1 );
    Ue4Str( w, "ImportedMaterialSlotName" ); w.U32( 6 ); w.U32( 2 ); w.U32( 1 );
    w.U32( 2 ); Ue4Str( w, "Mat_A" ); Ue4Str( w, "Mat_B" );
    Ue4Str( w, "None" ); w.U32( 0 );
    AllBits( w, 2 );
    w.I32( 0 ); w.I32( 1 ); w.I32( 2 ); w.I32( 0 );
    w.I32( 3 ); w.I32( 4 ); w.I32( 5 ); w.I32( 1 );
    w.U32( 2 ); w.U32( 0 );
    bytes = w.bytes;
}

/** The property of a Vector struct: double precision from the large world coordinates versions, else single precision */
static void
WriteVector( const CTestPackageWriter& writer, CTestPropertyWriter& p, CTestByteWriter& body, const char* name, Float64 x, Float64 y, Float64 z )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    if ( writer.ue5 >= UE5_LARGE_WORLD_COORDINATES )
    {
        body.F64( x ); body.F64( y ); body.F64( z );
    }
    else
    {
        body.F32( (Float32) x ); body.F32( (Float32) y ); body.F32( (Float32) z );
    }
    p.End( o );
}

/**
 *  A package of UE 4.27 with one StaticMesh of two material slots whose mesh description is inline legacy bulk data.
 *  'bounded' makes the geometry the bent quad and stores ExtendedBounds with the origin (50,50,0) and the box extent (50,50,0), the box of the corners.
 */
static void
BuildMeshPackage( const char* packageName, const char* meshName, GUCEF::vector< UInt8 >& bytes, bool bounded = false )
{
    GUCEF::vector< UInt8 > description;
    BuildQuadDescription( description, bounded );

    CTestPackageWriter writer( -7, 522, 0 );
    writer.packageName = packageName;
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::EditorObjectVersion(), 40 ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMesh" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "StaticMaterials", T( "ArrayProperty", StructType( "StaticMaterial" ) ) );
    body.I32( 2 );
    CTestPropertyWriter::SOpen inner = p.BeginInnerStructTag( "StaticMaterials", "StaticMaterial" );
    for ( UInt32 s=0; s<2; ++s )
    {
        CTestPropertyWriter::SOpen a = p.Begin( "MaterialSlotName", T( "NameProperty" ) ); writer.names.WriteName( body, 0 == s ? "Slot_A" : "Slot_B" ); p.End( a );
        a = p.Begin( "ImportedMaterialSlotName", T( "NameProperty" ) ); writer.names.WriteName( body, 0 == s ? "Mat_A" : "Mat_B" ); p.End( a );
        p.None();
    }
    p.End( inner );
    p.End( o );
    if ( bounded )
    {
        CTestPropertyWriter::SOpen bounds = p.Begin( "ExtendedBounds", StructType( "BoxSphereBounds" ) );
        WriteVector( writer, p, body, "Origin", 50, 50, 0 );
        WriteVector( writer, p, body, "BoxExtent", 50, 50, 0 );
        p.None();
        p.End( bounds );
    }
    o = p.Begin( "SourceModels", T( "ArrayProperty", StructType( "StaticMeshSourceModel" ) ) );
    body.I32( 1 );
    inner = p.BeginInnerStructTag( "SourceModels", "StaticMeshSourceModel" );
    p.None();
    p.End( inner );
    p.End( o );
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();

    body.Bool32( false );
    body.U8( 0 ); body.U8( 0 );
    body.U32( 0 );
    body.I32( 0 ); body.I32( 0 );
    body.U32( 0xF1A240E5 ); body.U32( 0 );
    body.Guid( CUnrealGuid( 0x11, 0x22, 0x33, 0x44 ) );
    body.I32( 0 );
    body.U32( 1 );
    body.U32( CUnrealLegacyBulkData::FLAG_FORCE_INLINE_PAYLOAD );
    body.I32( (Int32) description.size() );
    body.I32( (Int32) description.size() );
    body.I64( 0 );
    body.Raw( &description[ 0 ], description.size() );
    body.Guid( CUnrealGuid( 5, 6, 7, 8 ) );
    body.U32( 1 );
    body.I32( 0 );
    writer.AddExport( -2, 0, meshName, body, scriptEnd );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

void
BuildSyntheticStaticMeshPackage( const char* packageName, const char* meshName, GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    BuildMeshPackage( packageName, meshName, bytes );
}

/*-------------------------------------------------------------------------*/

void
BuildSyntheticSplineMeshPackage( const char* packageName, const char* meshName, GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    BuildMeshPackage( packageName, meshName, bytes, true );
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

/**
 *  The package of a Blueprint BP_Base (a Blueprint with the parent class Actor, or with itself as parent when 'selfParent'): a construction script
 *  with Root (SceneComponent) -> Lamp (PointLightComponent, Intensity 2000, no units) and the class default object with bParent = true.
 *  The export indices (1 based): 1 Blueprint, 2 class, 3 script, 4-5 script nodes, 6-7 templates, 8 class default object.
 */
static void
BuildBaseBlueprintPackage( bool selfParent, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    writer.packageName = "/Game/Props/BP_Base";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 blueprintClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Blueprint" );
    const Int32 generatedClassClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BlueprintGeneratedClass" );
    const Int32 scsClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SimpleConstructionScript" );
    const Int32 scsNodeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SCS_Node" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SceneComponent" );
    const Int32 lightClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PointLightComponent" );
    const Int32 actorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Actor" );

    CTestByteWriter body;
    CTestPropertyWriter::SOpen o;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ParentClass", T( "ObjectProperty" ) ); body.I32( selfParent ? 2 : actorClass ); p.End( o );
        o = p.Begin( "SimpleConstructionScript", T( "ObjectProperty" ) ); body.I32( 3 ); p.End( o );
        o = p.Begin( "GeneratedClass", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        p.None();
    }
    writer.AddExport( blueprintClass, 0, "BP_Base", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( generatedClassClass, 0, "BP_Base_C", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReferenceArray( p, body, "RootNodes", 4, 0 );
        WriteReferenceArray( p, body, "AllNodes", 4, 5 );
        p.None();
    }
    writer.AddExport( scsClass, 2, "SimpleConstructionScript_0", body );

    const char* variableNames[] = { "Root", "Lamp" };
    const Int32 componentClasses[] = { sceneClass, lightClass };
    for ( Int32 n=0; n<2; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ComponentClass", T( "ObjectProperty" ) ); body.I32( componentClasses[ n ] ); p.End( o );
        o = p.Begin( "ComponentTemplate", T( "ObjectProperty" ) ); body.I32( 6 + n ); p.End( o );
        if ( 0 == n )
            WriteReferenceArray( p, body, "ChildNodes", 5, 0 );
        o = p.Begin( "InternalVariableName", T( "NameProperty" ) ); writer.names.WriteName( body, variableNames[ n ] ); p.End( o );
        p.None();
        writer.AddExport( scsNodeClass, 3, "SCS_Node_" + CORE::Int32ToString( n ), body );
    }
    for ( Int32 n=0; n<2; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( 1 == n )
        {
            o = p.Begin( "Intensity", T( "FloatProperty" ) ); body.F32( 2000.0f ); p.End( o );
        }
        p.None();
        writer.AddExport( componentClasses[ n ], 2, CORE::CString( variableNames[ n ] ) + "_GEN_VARIABLE", body );
    }

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "bParent", T( "BoolProperty" ), true ); p.End( o );
        p.None();
    }
    writer.AddExport( 2, 0, "Default__BP_Base_C", body );
    writer.Build( bytes );
}

/** The SplineParams of the spline tests: from (0,0,0) with tangent (100,0,0) to (100,100,0) with tangent (0,100,0), a quarter bend in the XY plane */
static void
WriteQuarterBendParams( const CTestPackageWriter& writer, CTestPropertyWriter& p, CTestByteWriter& body )
{
    CTestPropertyWriter::SOpen params = p.Begin( "SplineParams", StructType( "SplineMeshParams" ) );
    WriteVector( writer, p, body, "StartPos", 0, 0, 0 );
    WriteVector( writer, p, body, "StartTangent", 100, 0, 0 );
    WriteVector( writer, p, body, "EndPos", 100, 100, 0 );
    WriteVector( writer, p, body, "EndTangent", 0, 100, 0 );
    p.None();
    p.End( params );
}

/**
 *  The package of a Blueprint BP_Pipe: a construction script with Root (SceneComponent) -> Pipe (SplineMeshComponent of the mesh SM_Pipe, a quarter bend).
 *  The export indices (1 based): 1 Blueprint, 2 class, 3 script, 4-5 script nodes, 6-7 templates, 8 class default object.
 */
static void
BuildPipeBlueprintPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    writer.packageName = "/Game/Props/BP_Pipe";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 blueprintClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Blueprint" );
    const Int32 generatedClassClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BlueprintGeneratedClass" );
    const Int32 scsClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SimpleConstructionScript" );
    const Int32 scsNodeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SCS_Node" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SceneComponent" );
    const Int32 splineClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SplineMeshComponent" );
    const Int32 actorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Actor" );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Props/SM_Pipe" );
    const Int32 meshObject = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, "SM_Pipe" );

    CTestByteWriter body;
    CTestPropertyWriter::SOpen o;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ParentClass", T( "ObjectProperty" ) ); body.I32( actorClass ); p.End( o );
        o = p.Begin( "SimpleConstructionScript", T( "ObjectProperty" ) ); body.I32( 3 ); p.End( o );
        o = p.Begin( "GeneratedClass", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        p.None();
    }
    writer.AddExport( blueprintClass, 0, "BP_Pipe", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( generatedClassClass, 0, "BP_Pipe_C", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReferenceArray( p, body, "RootNodes", 4, 0 );
        WriteReferenceArray( p, body, "AllNodes", 4, 5 );
        p.None();
    }
    writer.AddExport( scsClass, 2, "SimpleConstructionScript_0", body );

    const char* variableNames[] = { "Root", "Pipe" };
    const Int32 componentClasses[] = { sceneClass, splineClass };
    for ( Int32 n=0; n<2; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ComponentClass", T( "ObjectProperty" ) ); body.I32( componentClasses[ n ] ); p.End( o );
        o = p.Begin( "ComponentTemplate", T( "ObjectProperty" ) ); body.I32( 6 + n ); p.End( o );
        if ( 0 == n )
            WriteReferenceArray( p, body, "ChildNodes", 5, 0 );
        o = p.Begin( "InternalVariableName", T( "NameProperty" ) ); writer.names.WriteName( body, variableNames[ n ] ); p.End( o );
        p.None();
        writer.AddExport( scsNodeClass, 3, "SCS_Node_" + CORE::Int32ToString( n ), body );
    }
    for ( Int32 n=0; n<2; ++n )
    {
        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( 1 == n )
        {
            o = p.Begin( "StaticMesh", T( "ObjectProperty" ) ); body.I32( meshObject ); p.End( o );
            WriteQuarterBendParams( writer, p, body );
        }
        p.None();
        writer.AddExport( componentClasses[ n ], 2, CORE::CString( variableNames[ n ] ) + "_GEN_VARIABLE", body );
    }

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( 2, 0, "Default__BP_Pipe_C", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

void
BuildSyntheticPipeBlueprintPackage( GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    BuildPipeBlueprintPackage( bytes );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of BP_Child, a Blueprint of the parent BP_Base: one script node Extra (a StaticMeshComponent of SM_Base) and an
 *  InheritableComponentHandler with one record that overrides the Intensity of the component Lamp of BP_Base with 12500.
 *  The export indices (1 based): 1 Blueprint, 2 class, 3 script, 4 script node, 5 handler, 6 template of Extra, 7 template of the override.
 */
static void
BuildChildBlueprintPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    writer.packageName = "/Game/Props/BP_Child";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 blueprintClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Blueprint" );
    const Int32 generatedClassClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BlueprintGeneratedClass" );
    const Int32 scsClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SimpleConstructionScript" );
    const Int32 scsNodeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SCS_Node" );
    const Int32 handlerClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "InheritableComponentHandler" );
    const Int32 meshClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMeshComponent" );
    const Int32 lightClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PointLightComponent" );
    const Int32 basePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Props/BP_Base" );
    const Int32 baseClass = writer.AddImport( "/Script/Engine", "BlueprintGeneratedClass", basePackage, "BP_Base_C" );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Props/SM_Base" );
    const Int32 meshObject = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, "SM_Base" );

    CTestByteWriter body;
    CTestPropertyWriter::SOpen o;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ParentClass", T( "ObjectProperty" ) ); body.I32( baseClass ); p.End( o );
        o = p.Begin( "SimpleConstructionScript", T( "ObjectProperty" ) ); body.I32( 3 ); p.End( o );
        o = p.Begin( "InheritableComponentHandler", T( "ObjectProperty" ) ); body.I32( 5 ); p.End( o );
        o = p.Begin( "GeneratedClass", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        p.None();
    }
    writer.AddExport( blueprintClass, 0, "BP_Child", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
    writer.AddExport( generatedClassClass, 0, "BP_Child_C", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteReferenceArray( p, body, "RootNodes", 4, 0 );
        WriteReferenceArray( p, body, "AllNodes", 4, 0 );
        p.None();
    }
    writer.AddExport( scsClass, 2, "SimpleConstructionScript_0", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "ComponentClass", T( "ObjectProperty" ) ); body.I32( meshClass ); p.End( o );
        o = p.Begin( "ComponentTemplate", T( "ObjectProperty" ) ); body.I32( 6 ); p.End( o );
        o = p.Begin( "InternalVariableName", T( "NameProperty" ) ); writer.names.WriteName( body, "Extra" ); p.End( o );
        p.None();
    }
    writer.AddExport( scsNodeClass, 3, "SCS_Node_0", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "Records", T( "ArrayProperty", StructType( "ComponentOverrideRecord" ) ) );
        body.I32( 1 );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "Records", "ComponentOverrideRecord" );
        {
            CTestPropertyWriter::SOpen a = p.Begin( "ComponentClass", T( "ObjectProperty" ) ); body.I32( lightClass ); p.End( a );
            a = p.Begin( "ComponentTemplate", T( "ObjectProperty" ) ); body.I32( 7 ); p.End( a );
            a = p.Begin( "ComponentKey", StructType( "ComponentKey" ) );
            {
                CTestPropertyWriter::SOpen k = p.Begin( "OwnerClass", T( "ObjectProperty" ) ); body.I32( baseClass ); p.End( k );
                k = p.Begin( "SCSVariableName", T( "NameProperty" ) ); writer.names.WriteName( body, "Lamp" ); p.End( k );
                p.None();
            }
            p.End( a );
            p.None();
        }
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );
        p.None();
    }
    writer.AddExport( handlerClass, 1, "InheritableComponentHandler_0", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "StaticMesh", T( "ObjectProperty" ) ); body.I32( meshObject ); p.End( o );
        p.None();
    }
    writer.AddExport( meshClass, 2, "Extra_GEN_VARIABLE", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "Intensity", T( "FloatProperty" ) ); body.F32( 12500.0f ); p.End( o );
        p.None();
    }
    writer.AddExport( lightClass, 5, "Lamp_GEN_VARIABLE", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        o = p.Begin( "bChild", T( "BoolProperty" ), true ); p.End( o );
        o = p.Begin( "bLit", T( "BoolProperty" ), false ); p.End( o );
        p.None();
    }
    writer.AddExport( 2, 0, "Default__BP_Child_C", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static void
CollectMeshPositions( const CAssetScene& scene, UInt32 node, GUCEF::vector< Float64 >& positions, UInt32 depth )
{
    if ( depth > 32 )
        return;
    if ( scene.nodes[ node ].mesh >= 0 && (size_t) scene.nodes[ node ].mesh < scene.meshes.size() )
    {
        const CAssetMesh& mesh = scene.meshes[ (size_t) scene.nodes[ node ].mesh ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            for ( size_t i=0; i<mesh.subMeshes[ s ].positions.size(); ++i )
                positions.push_back( mesh.subMeshes[ s ].positions[ i ] );
    }
    for ( size_t c=0; c<scene.nodes[ node ].children.size(); ++c )
        CollectMeshPositions( scene, scene.nodes[ node ].children[ c ], positions, depth + 1 );
}

bool
CheckBentQuadBake( const CAssetScene& scene, UInt32 node, Float64 cornerX, Float64 cornerY, UInt32& vertexCount )
{GUCEF_TRACE;

    GUCEF::vector< Float64 > positions;
    CollectMeshPositions( scene, node, positions, 0 );
    vertexCount = (UInt32) ( positions.size() / 3 );

    // the corners of the mesh at 0, 1, 0.5 and 0 along the spline, and where the spline puts them
    const Float64 expected[ 4 ][ 3 ] = { { 0, 0, 0 }, { 100, 100, 0 }, { cornerX, cornerY, 0 }, { 0, 100, 0 } };
    bool found[ 4 ] = { false, false, false, false };
    for ( size_t v=0; v+2<positions.size(); v+=3 )
    {
        bool known = false;
        for ( UInt32 e=0; e<4; ++e )
            if ( fabs( positions[ v ] - expected[ e ][ 0 ] ) < 1e-2 && fabs( positions[ v + 1 ] - expected[ e ][ 1 ] ) < 1e-2 && fabs( positions[ v + 2 ] - expected[ e ][ 2 ] ) < 1e-2 )
            {
                found[ e ] = true;
                known = true;
            }
        if ( !known )
            return false;       // a vertex that is not one of the four deformed corners
    }
    return vertexCount > 0 && found[ 0 ] && found[ 1 ] && found[ 2 ] && found[ 3 ];
}

/*-------------------------------------------------------------------------*/

/** Records what the converter asks of a mesh placer and puts a node that refers to the mesh by its path */
class CRecordingPlacer : public CUnrealBlueprintConverter::IMeshPlacer
{
    public:

    CORE::CString::StringVector paths;
    GUCEF::vector< CORE::CString::StringVector > overrides;

    virtual bool PlaceStaticMesh( const CORE::CString& meshObjectPath, const CORE::CString::StringVector& overrideMaterialPaths, UInt32 parentNode, CAssetScene& scene, CConversionReport& report )
    {
        paths.push_back( meshObjectPath );
        overrides.push_back( overrideMaterialPaths );
        const UInt32 node = scene.AddNode( "reference", (Int32) parentNode );
        scene.nodes[ node ].prefabInstance = meshObjectPath;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** A recording placer that also takes spline mesh components: it keeps what it was asked and puts a node 'splineReference' below the component */
class CSplineRecordingPlacer : public CRecordingPlacer
{
    public:

    CORE::CString::StringVector splinePaths;
    GUCEF::vector< UInt32 > splineNodes;
    GUCEF::vector< CUnrealSplineMeshParams > splineParams;

    virtual bool PlaceSplineMesh( const CORE::CString& meshObjectPath, const CORE::CDataNode& componentProperties, const CORE::CString::StringVector& overrideMaterialPaths, UInt32 node, CAssetScene& scene, CConversionReport& report )
    {
        splinePaths.push_back( meshObjectPath );
        splineNodes.push_back( node );
        CUnrealSplineMeshParams params;
        params.Read( CUnrealObjectProperties( componentProperties ), 522 );
        splineParams.push_back( params );
        scene.AddNode( "splineReference", (Int32) node );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

void
PerformUnrealBlueprintConverterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.BlueprintConverter" );

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: the lamp gives a root, the component tree, the mesh of the package under Base, a point light and the defaults in the prefab root" )
    try
    {
        GUCEF::vector< UInt8 > meshBytes;
        BuildMeshPackage( "/Game/Props/SM_Base", "SM_Base", meshBytes );
        ASSERT_TRUE( WriteWorkFile( "blueprintconv/SM_Base.uasset", meshBytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Props/SM_Base", WorkVfsPath( "blueprintconv/SM_Base.uasset" ) );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( MakeLamp(), resolver, GUCEF_NULL, scene, report, root ) );

        ASSERT_TRUE( scene.coordinateSystem == CUnrealStaticMeshConverter::GetCoordinateSystem() );
        ASSERT_TRUE( "BP_Lamp" == scene.nodes[ root ].name && -1 == scene.nodes[ root ].parent );
        const Int32 sceneRoot = ChildNamed( scene, root, "DefaultSceneRoot" );
        ASSERT_TRUE( sceneRoot >= 0 );
        const Int32 base = ChildNamed( scene, (UInt32) sceneRoot, "Base" );
        ASSERT_TRUE( base >= 0 );
        const Int32 lightNode = ChildNamed( scene, (UInt32) base, "Light" );
        ASSERT_TRUE( lightNode >= 0 );

        ASSERT_TRUE( Near( scene.nodes[ (size_t) base ].transform.position.x, 0.0 ) && Near( scene.nodes[ (size_t) base ].transform.position.z, 10.0 ) );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) base ].transform.scale.x, 1.0 ) && Near( scene.nodes[ (size_t) base ].transform.rotation.w, 1.0 ) );
        ASSERT_TRUE( ChildNamed( scene, (UInt32) base, "SM_Base" ) >= 0 && MeshBelow( scene, (UInt32) base ) >= 0 );
        ASSERT_TRUE( 1 == scene.meshes.size() );

        ASSERT_TRUE( 1 == scene.lights.size() && scene.nodes[ (size_t) lightNode ].light == 0 );
        ASSERT_TRUE( LIGHTTYPE_POINT == scene.lights[ 0 ].type && Near( scene.lights[ 0 ].intensity, 8.0 ) );
        ASSERT_TRUE( Near( scene.lights[ 0 ].colour[ 0 ], 1.0 ) && Near( scene.lights[ 0 ].colour[ 1 ], 0.5776 ) && Near( scene.lights[ 0 ].colour[ 2 ], 0.1274 ) );
        ASSERT_TRUE( Near( scene.lights[ 0 ].range, 1000.0 ) );

        ASSERT_TRUE( 1 == scene.prefabs.size() && "BP_Lamp" == scene.prefabs[ 0 ].name && root == scene.prefabs[ 0 ].rootNode );
        const CORE::CDataNode* defaults = scene.nodes[ root ].extras.FindChild( "defaults" );
        ASSERT_TRUE( GUCEF_NULL != defaults && GUCEF_NULL != defaults->FindChild( "bLit" ) && defaults->FindChild( "bLit" )->GetValue().AsBool() );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_SKIPPED, "Blueprint logic is not converted: 2 event graph nodes, 1 functions" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        DeleteWorkFile( "blueprintconv/SM_Base.uasset" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: a mesh that two components use is read once and its nodes are copies; another set of override materials builds the mesh again" )
    try
    {
        GUCEF::vector< UInt8 > meshBytes;
        BuildMeshPackage( "/Game/Props/SM_Base", "SM_Base", meshBytes );
        ASSERT_TRUE( WriteWorkFile( "blueprintconv/SM_Base.uasset", meshBytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Props/SM_Base", WorkVfsPath( "blueprintconv/SM_Base.uasset" ) );

        CUnrealBlueprint blueprint;
        blueprint.name = "BP_Pair";
        blueprint.generatedClassName = "BP_Pair_C";
        for ( UInt32 c=0; c<3; ++c )
        {
            CUnrealBlueprint::SComponent component = MakeComponent( 0 == c ? "A" : ( 1 == c ? "B" : "C" ), "StaticMeshComponent", -1 );
            SetObject( component, "StaticMesh", "/Game/Props/SM_Base.SM_Base" );
            SetVector( component, "RelativeLocation", (Float32) c * 100, 0, 0 );
            if ( 2 == c )
            {
                CORE::CDataNode* materials = Prop( component, "OverrideMaterials" );
                SetReference( materials->AddChild( "0" ), "/Game/Materials/M_Missing.M_Missing" );
            }
            blueprint.components.push_back( component );
        }

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( blueprint, resolver, GUCEF_NULL, scene, report, root ) );
        const Int32 a = ChildNamed( scene, root, "A" );
        const Int32 b = ChildNamed( scene, root, "B" );
        const Int32 c = ChildNamed( scene, root, "C" );
        ASSERT_TRUE( a >= 0 && b >= 0 && c >= 0 );
        ASSERT_TRUE( MeshBelow( scene, (UInt32) a ) >= 0 && MeshBelow( scene, (UInt32) a ) == MeshBelow( scene, (UInt32) b ) );
        ASSERT_TRUE( MeshBelow( scene, (UInt32) c ) >= 0 && MeshBelow( scene, (UInt32) c ) != MeshBelow( scene, (UInt32) a ) );
        ASSERT_TRUE( 2 == scene.meshes.size() );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) b ].transform.position.x, 100.0 ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "/Game/Materials/M_Missing.M_Missing is not in the pack" ) );
        DeleteWorkFile( "blueprintconv/SM_Base.uasset" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: box, sphere and capsule components give colliders, a yaw of 90 degrees the rotation (0,0,0.70711,0.70711), no collision gives none" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CUnrealBlueprint blueprint;
        blueprint.name = "BP_Shapes";
        CUnrealBlueprint::SComponent box = MakeComponent( "Box", "BoxComponent", -1 );
        SetVector( box, "BoxExtent", 10, 20, 30 );
        CORE::CDataNode* rotator = Prop( box, "RelativeRotation" );
        rotator->SetAttribute( "pitch", (Float32) 0 ); rotator->SetAttribute( "yaw", (Float32) 90 ); rotator->SetAttribute( "roll", (Float32) 0 );
        SetVector( box, "RelativeScale3D", 2, 2, 2 );
        blueprint.components.push_back( box );
        CUnrealBlueprint::SComponent sphere = MakeComponent( "Sphere", "SphereComponent", -1 );
        SetFloat( sphere, "SphereRadius", 15.0 );
        blueprint.components.push_back( sphere );
        CUnrealBlueprint::SComponent capsule = MakeComponent( "Capsule", "CapsuleComponent", -1 );
        SetFloat( capsule, "CapsuleHalfHeight", 50.0 );
        SetFloat( capsule, "CapsuleRadius", 20.0 );
        blueprint.components.push_back( capsule );
        CUnrealBlueprint::SComponent none = MakeComponent( "Ghost", "BoxComponent", -1 );
        {
            CORE::CDataNode* bodyInstance = Prop( none, "BodyInstance" );
            bodyInstance->AddChild( "CollisionEnabled" )->SetValue( CORE::CVariant( CORE::CString( "ECollisionEnabled::NoCollision" ) ) );
        }
        blueprint.components.push_back( none );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( blueprint, resolver, GUCEF_NULL, scene, report, root ) );
        const CAssetNode& boxNode = scene.nodes[ (size_t) ChildNamed( scene, root, "Box" ) ];
        ASSERT_TRUE( 1 == boxNode.colliders.size() && COLLIDERSHAPE_BOX == boxNode.colliders[ 0 ].shape );
        ASSERT_TRUE( Near( boxNode.colliders[ 0 ].halfExtents[ 0 ], 10.0 ) && Near( boxNode.colliders[ 0 ].halfExtents[ 1 ], 20.0 ) && Near( boxNode.colliders[ 0 ].halfExtents[ 2 ], 30.0 ) );
        ASSERT_TRUE( !boxNode.colliders[ 0 ].trigger );
        ASSERT_TRUE( Near( boxNode.transform.rotation.x, 0.0 ) && Near( boxNode.transform.rotation.y, 0.0 ) && Near( boxNode.transform.rotation.z, 0.70711 ) && Near( boxNode.transform.rotation.w, 0.70711 ) );
        ASSERT_TRUE( Near( boxNode.transform.scale.y, 2.0 ) );
        const CAssetNode& sphereNode = scene.nodes[ (size_t) ChildNamed( scene, root, "Sphere" ) ];
        ASSERT_TRUE( 1 == sphereNode.colliders.size() && COLLIDERSHAPE_SPHERE == sphereNode.colliders[ 0 ].shape && Near( sphereNode.colliders[ 0 ].radius, 15.0 ) );
        const CAssetNode& capsuleNode = scene.nodes[ (size_t) ChildNamed( scene, root, "Capsule" ) ];
        ASSERT_TRUE( 1 == capsuleNode.colliders.size() && COLLIDERSHAPE_CAPSULE == capsuleNode.colliders[ 0 ].shape );
        ASSERT_TRUE( Near( capsuleNode.colliders[ 0 ].radius, 20.0 ) && Near( capsuleNode.colliders[ 0 ].height, 100.0 ) && Near( capsuleNode.colliders[ 0 ].transform.rotation.x, 0.70711 ) );
        ASSERT_TRUE( scene.nodes[ (size_t) ChildNamed( scene, root, "Ghost" ) ].colliders.empty() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_SKIPPED, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: a mesh that is not in the pack gives a warning, the node stays and the conversion succeeds" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( MakeLamp(), resolver, GUCEF_NULL, scene, report, root ) );
        const Int32 sceneRoot = ChildNamed( scene, root, "DefaultSceneRoot" );
        ASSERT_TRUE( sceneRoot >= 0 );
        const Int32 base = ChildNamed( scene, (UInt32) sceneRoot, "Base" );
        ASSERT_TRUE( base >= 0 && scene.nodes[ (size_t) base ].children.size() == 1 && -1 == MeshBelow( scene, (UInt32) base ) );
        ASSERT_TRUE( 0 == scene.meshes.size() && 1 == scene.lights.size() );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "The static mesh /Game/Props/SM_Base.SM_Base is not in the pack" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: the parent Blueprint is read through the resolver, its components come first, the handler override replaces the Intensity of its light and the defaults merge parent first" )
    try
    {
        GUCEF::vector< UInt8 > meshBytes;
        BuildMeshPackage( "/Game/Props/SM_Base", "SM_Base", meshBytes );
        ASSERT_TRUE( WriteWorkFile( "blueprintconv/SM_Base.uasset", meshBytes ) );
        GUCEF::vector< UInt8 > baseBytes;
        BuildBaseBlueprintPackage( false, baseBytes );
        ASSERT_TRUE( WriteWorkFile( "blueprintconv/BP_Base.uasset", baseBytes ) );
        GUCEF::vector< UInt8 > childBytes;
        BuildChildBlueprintPackage( childBytes );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Props/SM_Base", WorkVfsPath( "blueprintconv/SM_Base.uasset" ) );
        resolver.AddPackage( "/Game/Props/BP_Base", WorkVfsPath( "blueprintconv/BP_Base.uasset" ) );

        // the reader gives the handler record next to the own component
        CUnrealPackage childPackage;
        ASSERT_TRUE( childPackage.OpenMemory( &childBytes[ 0 ], (UInt32) childBytes.size(), "BP_Child" ) );
        CUnrealBlueprintReader reader;
        CUnrealBlueprint child;
        ASSERT_TRUE( reader.Read( childPackage, 0, child ) );
        ASSERT_TRUE( "/Game/Props/BP_Base.BP_Base_C" == child.parentClassPath );
        ASSERT_TRUE( 1 == child.components.size() && "Extra" == child.components[ 0 ].name );
        ASSERT_TRUE( reader.GetNotes().empty() );
        ASSERT_TRUE( 1 == child.overrides.size() );
        if ( 1 == child.overrides.size() )
        {
            ASSERT_TRUE( "BP_Base_C" == child.overrides[ 0 ].ownerClass && "Lamp" == child.overrides[ 0 ].variableName && "PointLightComponent" == child.overrides[ 0 ].className );
            ASSERT_TRUE( Near( CUnrealObjectProperties( child.overrides[ 0 ].properties ).GetDouble( "Intensity" ), 12500.0 ) );
        }

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( child, resolver, GUCEF_NULL, scene, report, root ) );
        ASSERT_TRUE( "BP_Child" == scene.nodes[ root ].name );
        const Int32 parentRoot = ChildNamed( scene, root, "Root" );
        ASSERT_TRUE( parentRoot >= 0 );
        const Int32 lamp = ChildNamed( scene, (UInt32) parentRoot, "Lamp" );
        const Int32 extra = ChildNamed( scene, (UInt32) parentRoot, "Extra" );
        ASSERT_TRUE( lamp >= 0 && extra >= 0 );
        ASSERT_TRUE( 1 == scene.lights.size() && Near( scene.lights[ 0 ].intensity, 20.0 ) );
        ASSERT_TRUE( MeshBelow( scene, (UInt32) extra ) >= 0 );
        const CORE::CDataNode* defaults = scene.nodes[ root ].extras.FindChild( "defaults" );
        ASSERT_TRUE( GUCEF_NULL != defaults && GUCEF_NULL != defaults->FindChild( "bParent" ) && GUCEF_NULL != defaults->FindChild( "bChild" ) );
        ASSERT_TRUE( !defaults->FindChild( "bLit" )->GetValue().AsBool( true ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_WARNING, "parent" ) );

        // without the parent in the pack the own components stay and the report says what is missing
        CUnrealObjectPathResolver lonely;
        lonely.AddPackage( "/Game/Props/SM_Base", WorkVfsPath( "blueprintconv/SM_Base.uasset" ) );
        CAssetScene lonelyScene;
        CConversionReport lonelyReport;
        UInt32 lonelyRoot = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( child, lonely, GUCEF_NULL, lonelyScene, lonelyReport, lonelyRoot ) );
        ASSERT_TRUE( ChildNamed( lonelyScene, lonelyRoot, "Extra" ) >= 0 && ChildNamed( lonelyScene, lonelyRoot, "Root" ) < 0 );
        ASSERT_TRUE( 1 == CountItems( lonelyReport, REPORTITEM_WARNING, "is not in the pack: its components are not part of the Blueprint" ) );
        ASSERT_TRUE( 1 == CountItems( lonelyReport, REPORTITEM_INFO, "overrides the component Lamp" ) );
        DeleteWorkFile( "blueprintconv/SM_Base.uasset" );
        DeleteWorkFile( "blueprintconv/BP_Base.uasset" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: a parent that is its own ancestor is read once, a native parent class and a native attachment are reported, a Blueprint of another kind is skipped" )
    try
    {
        GUCEF::vector< UInt8 > baseBytes;
        BuildBaseBlueprintPackage( true, baseBytes );
        ASSERT_TRUE( WriteWorkFile( "blueprintconv/BP_Base.uasset", baseBytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Props/BP_Base", WorkVfsPath( "blueprintconv/BP_Base.uasset" ) );

        CUnrealBlueprint cyclic;
        cyclic.name = "BP_Leaf";
        cyclic.parentClassPath = "/Game/Props/BP_Base.BP_Base_C";
        cyclic.components.push_back( MakeComponent( "Leaf", "SceneComponent", -1 ) );
        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( cyclic, resolver, GUCEF_NULL, scene, report, root ) );
        const Int32 inheritedRoot = ChildNamed( scene, root, "Root" );
        ASSERT_TRUE( inheritedRoot >= 0 && ChildNamed( scene, (UInt32) inheritedRoot, "Leaf" ) >= 0 );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "is its own ancestor" ) );
        DeleteWorkFile( "blueprintconv/BP_Base.uasset" );

        CUnrealBlueprint hero;
        hero.name = "BP_Hero";
        hero.parentClassPath = "/Script/Engine.Character";
        CUnrealBlueprint::SComponent weapon = MakeComponent( "Weapon", "SceneComponent", -1 );
        weapon.parentNativeName = "Mesh";
        weapon.attachSocket = "hand_r";
        hero.components.push_back( weapon );
        CAssetScene heroScene;
        CConversionReport heroReport;
        UInt32 heroRoot = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( hero, resolver, GUCEF_NULL, heroScene, heroReport, heroRoot ) );
        ASSERT_TRUE( 1 == CountItems( heroReport, REPORTITEM_SKIPPED, "inherited native components of the parent class Character" ) );
        ASSERT_TRUE( 1 == CountItems( heroReport, REPORTITEM_INFO, "attaches to the native component Mesh of the parent class" ) );
        const CAssetNode& weaponNode = heroScene.nodes[ (size_t) ChildNamed( heroScene, heroRoot, "Weapon" ) ];
        ASSERT_TRUE( "Mesh" == weaponNode.extras.GetAttributeValue( "attachedToNativeComponent" ).AsString() && "hand_r" == weaponNode.extras.GetAttributeValue( "attachSocket" ).AsString() );

        CUnrealBlueprint animation;
        animation.name = "ABP_Hero";
        animation.kind = CUnrealBlueprint::KIND_ANIMBLUEPRINT;
        CAssetScene otherScene;
        CConversionReport otherReport;
        UInt32 otherRoot = 0;
        ASSERT_TRUE( !CUnrealBlueprintConverter::AddToScene( animation, resolver, GUCEF_NULL, otherScene, otherReport, otherRoot ) );
        ASSERT_TRUE( otherScene.nodes.empty() && 1 == CountItems( otherReport, REPORTITEM_SKIPPED, "only Blueprints of actors" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: a mesh placer of the caller receives the mesh path and the override materials and no geometry is read" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CUnrealBlueprint lamp = MakeLamp();
        CORE::CDataNode* materials = Prop( lamp.components[ 1 ], "OverrideMaterials" );
        SetReference( materials->AddChild( "0" ), "/Game/Materials/M_Red.M_Red" );
        materials->AddChild( "1" );

        CRecordingPlacer placer;
        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( lamp, resolver, placer, scene, report, root ) );
        ASSERT_TRUE( 1 == placer.paths.size() && "/Game/Props/SM_Base.SM_Base" == placer.paths[ 0 ] );
        ASSERT_TRUE( 1 == placer.overrides.size() && 2 == placer.overrides[ 0 ].size() && "/Game/Materials/M_Red.M_Red" == placer.overrides[ 0 ][ 0 ] && placer.overrides[ 0 ][ 1 ].IsNULLOrEmpty() );
        const Int32 base = ChildNamed( scene, (UInt32) ChildNamed( scene, root, "DefaultSceneRoot" ), "Base" );
        ASSERT_TRUE( base >= 0 && ChildNamed( scene, (UInt32) base, "reference" ) >= 0 );
        ASSERT_TRUE( 0 == scene.meshes.size() && 0 == scene.materials.size() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_WARNING, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: child actors become prefab instances, an instanced mesh is placed once and reported, other components keep their class and properties in the extras" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CUnrealBlueprint blueprint;
        blueprint.name = "BP_Mixed";
        CUnrealBlueprint::SComponent child = MakeComponent( "Door", "ChildActorComponent", -1 );
        SetObject( child, "ChildActorClass", "/Game/Props/BP_Door.BP_Door_C" );
        blueprint.components.push_back( child );
        CUnrealBlueprint::SComponent instanced = MakeComponent( "Fence", "HierarchicalInstancedStaticMeshComponent", -1 );
        SetObject( instanced, "StaticMesh", "/Game/Props/SM_Fence.SM_Fence" );
        CORE::CDataNode* instances = Prop( instanced, "PerInstanceSMData" );
        instances->AddChild( "0" ); instances->AddChild( "1" ); instances->AddChild( "2" );
        blueprint.components.push_back( instanced );
        CUnrealBlueprint::SComponent audio = MakeComponent( "Hum", "AudioComponent", -1 );
        SetObject( audio, "Sound", "/Game/Audio/S_Hum.S_Hum" );
        blueprint.components.push_back( audio );
        CUnrealBlueprint::SComponent camera = MakeComponent( "Cam", "CineCameraComponent", -1 );
        SetFloat( camera, "CurrentFocalLength", 35.0 );
        blueprint.components.push_back( camera );
        CUnrealBlueprint::SComponent hidden = MakeComponent( "Marker", "SceneComponent", -1 );
        Prop( hidden, "bVisible" )->SetValue( CORE::CVariant( false ) );
        blueprint.components.push_back( hidden );

        CRecordingPlacer placer;
        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( blueprint, resolver, placer, scene, report, root ) );

        const Int32 door = ChildNamed( scene, root, "Door" );
        ASSERT_TRUE( door >= 0 && "/Game/Props/BP_Door.BP_Door" == scene.nodes[ (size_t) door ].prefabInstance );
        ASSERT_TRUE( 1 == scene.prefabs.size() && 1 == scene.prefabs[ 0 ].instances.size() && (UInt32) door == scene.prefabs[ 0 ].instances[ 0 ].node && "/Game/Props/BP_Door.BP_Door" == scene.prefabs[ 0 ].instances[ 0 ].sourcePrefab );
        ASSERT_TRUE( 1 == placer.paths.size() && "/Game/Props/SM_Fence.SM_Fence" == placer.paths[ 0 ] );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_APPROXIMATION, "3 instances are not carried" ) );
        const CAssetNode& fence = scene.nodes[ (size_t) ChildNamed( scene, root, "Fence" ) ];
        ASSERT_TRUE( fence.extras.GetAttributeValue( "instanced" ).AsBool() );

        const CAssetNode& hum = scene.nodes[ (size_t) ChildNamed( scene, root, "Hum" ) ];
        const CORE::CDataNode* component = hum.extras.FindChild( "component" );
        ASSERT_TRUE( GUCEF_NULL != component && "AudioComponent" == component->GetAttributeValue( "className" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL != component->FindChild( "properties" ) && GUCEF_NULL != component->FindChild( "properties" )->FindChild( "Sound" ) );
        const CAssetNode& cam = scene.nodes[ (size_t) ChildNamed( scene, root, "Cam" ) ];
        ASSERT_TRUE( GUCEF_NULL != cam.extras.FindChild( "camera" ) && GUCEF_NULL != cam.extras.FindChild( "camera" )->FindChild( "properties" )->FindChild( "CurrentFocalLength" ) );
        ASSERT_TRUE( !scene.nodes[ (size_t) ChildNamed( scene, root, "Marker" ) ].extras.GetAttributeValue( "visible" ).AsBool( true ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Components kept in the extras of their nodes: 1 AudioComponent" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: light units to candela (unitless 5000 is 8, 1000 lumens of a point 79.577), spot and directional lights shine along +X through a child node, lights that do not affect the world are left out" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CUnrealBlueprint blueprint;
        blueprint.name = "BP_Lights";
        blueprint.components.push_back( MakeComponent( "Plain", "PointLightComponent", -1 ) );
        CUnrealBlueprint::SComponent lumens = MakeComponent( "Lumens", "PointLightComponent", -1 );
        SetFloat( lumens, "Intensity", 1000.0 );
        SetText( lumens, "IntensityUnits", "ELightUnits::Lumens" );
        blueprint.components.push_back( lumens );
        CUnrealBlueprint::SComponent spot = MakeComponent( "Spot", "SpotLightComponent", -1 );
        SetFloat( spot, "Intensity", 1000.0 );
        SetText( spot, "IntensityUnits", "ELightUnits::Lumens" );
        SetFloat( spot, "OuterConeAngle", 44.0 );
        blueprint.components.push_back( spot );
        CUnrealBlueprint::SComponent sun = MakeComponent( "Sun", "DirectionalLightComponent", -1 );
        SetFloat( sun, "Intensity", 3.0 );
        blueprint.components.push_back( sun );
        CUnrealBlueprint::SComponent off = MakeComponent( "Off", "PointLightComponent", -1 );
        Prop( off, "bAffectsWorld" )->SetValue( CORE::CVariant( false ) );
        blueprint.components.push_back( off );

        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( blueprint, resolver, GUCEF_NULL, scene, report, root ) );
        ASSERT_TRUE( 4 == scene.lights.size() );
        ASSERT_TRUE( Near( scene.lights[ 0 ].intensity, 8.0 ) && Near( scene.lights[ 1 ].intensity, 79.577 ) );
        ASSERT_TRUE( LIGHTTYPE_SPOT == scene.lights[ 2 ].type && fabs( scene.lights[ 2 ].intensity - 567.07 ) < 0.01 && Near( scene.lights[ 2 ].outerConeAngle, 44.0 * 3.14159265 / 180.0 ) );
        ASSERT_TRUE( LIGHTTYPE_DIRECTIONAL == scene.lights[ 3 ].type && Near( scene.lights[ 3 ].intensity, 3.0 ) );
        ASSERT_TRUE( scene.nodes[ (size_t) ChildNamed( scene, root, "Plain" ) ].light >= 0 );
        const Int32 spotNode = ChildNamed( scene, root, "Spot" );
        ASSERT_TRUE( spotNode >= 0 && scene.nodes[ (size_t) spotNode ].light < 0 );
        const Int32 spotLight = ChildNamed( scene, (UInt32) spotNode, "Spot.light" );
        ASSERT_TRUE( spotLight >= 0 && 2 == scene.nodes[ (size_t) spotLight ].light );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) spotLight ].transform.rotation.z, 0.70711 ) && Near( scene.nodes[ (size_t) spotLight ].transform.rotation.w, 0.70711 ) );
        ASSERT_TRUE( scene.nodes[ (size_t) ChildNamed( scene, root, "Off" ) ].light < 0 );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "does not affect the world" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BlueprintConverter: a SplineMeshComponent node of the script goes to PlaceSplineMesh with its spline parameters, the placed mesh replaces the not deformed approximation, the default placer keeps the approximation" )
    try
    {
        GUCEF::vector< UInt8 > blueprintBytes;
        BuildSyntheticPipeBlueprintPackage( blueprintBytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &blueprintBytes[ 0 ], (UInt32) blueprintBytes.size(), "BP_Pipe" ) );
        CUnrealBlueprintReader reader;
        CUnrealBlueprint pipe;
        ASSERT_TRUE( reader.Read( package, 0, pipe ) );
        ASSERT_TRUE( 2 == pipe.components.size() && "Pipe" == pipe.components[ 1 ].name && "SplineMeshComponent" == pipe.components[ 1 ].className );

        CUnrealObjectPathResolver resolver;
        CSplineRecordingPlacer placer;
        CAssetScene scene;
        CConversionReport report;
        UInt32 root = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( pipe, resolver, placer, scene, report, root ) );
        const Int32 pipeNode = ChildNamed( scene, (UInt32) ChildNamed( scene, root, "Root" ), "Pipe" );
        ASSERT_TRUE( pipeNode >= 0 );
        ASSERT_TRUE( 1 == placer.splinePaths.size() && "/Game/Props/SM_Pipe.SM_Pipe" == placer.splinePaths[ 0 ] && (UInt32) pipeNode == placer.splineNodes[ 0 ] );
        ASSERT_TRUE( 0 == placer.paths.size() );
        const CUnrealSplineMeshParams& params = placer.splineParams[ 0 ];
        ASSERT_TRUE( Near( params.startPos[ 0 ], 0.0 ) && Near( params.startTangent[ 0 ], 100.0 ) && Near( params.startTangent[ 1 ], 0.0 ) );
        ASSERT_TRUE( Near( params.endPos[ 0 ], 100.0 ) && Near( params.endPos[ 1 ], 100.0 ) && Near( params.endTangent[ 0 ], 0.0 ) && Near( params.endTangent[ 1 ], 100.0 ) );
        ASSERT_TRUE( ChildNamed( scene, (UInt32) pipeNode, "splineReference" ) >= 0 );
        const CAssetNode& node = scene.nodes[ (size_t) pipeNode ];
        ASSERT_TRUE( node.extras.GetAttributeValue( "splineMesh" ).AsBool() && "/Game/Props/SM_Pipe.SM_Pipe" == node.extras.GetAttributeValue( "staticMesh" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL == node.extras.FindChild( "component" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION, "not deformed along its spline" ) );

        // a placer without spline support: the properties stay with the node and the report says that the mesh is not deformed
        CRecordingPlacer plain;
        CAssetScene plainScene;
        CConversionReport plainReport;
        UInt32 plainRoot = 0;
        ASSERT_TRUE( CUnrealBlueprintConverter::AddToScene( pipe, resolver, plain, plainScene, plainReport, plainRoot ) );
        const Int32 plainPipe = ChildNamed( plainScene, (UInt32) ChildNamed( plainScene, plainRoot, "Root" ), "Pipe" );
        ASSERT_TRUE( plainPipe >= 0 && GUCEF_NULL != plainScene.nodes[ (size_t) plainPipe ].extras.FindChild( "component" ) );
        ASSERT_TRUE( 0 == plain.paths.size() );
        ASSERT_TRUE( 1 == CountItems( plainReport, REPORTITEM_APPROXIMATION, "not deformed along its spline" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
