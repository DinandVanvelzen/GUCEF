/*
 *  assetpluginUNREAL_TestApp: the tests of the data assets of materials (curves, curve atlases, parameter collections)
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

#include <cmath>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H
#include "assetpluginUNREAL_CUnrealCurveConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCURVECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealParameterCollectionConverter.h"
#include "assetpluginUNREAL_CUnrealSubsurfaceProfileConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARAMETERCOLLECTIONCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#include "assetpluginUNREAL_CUnrealLandscapeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H ? */

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALASSETS_H
#include "TestUnrealMaterialAssets.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALASSETS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALASSETS_H ? */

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

typedef CTestType T;

static bool
Near( Float32 a, Float32 b )
{
    return std::fabs( a - b ) <= 1e-4f * ( 1.0f + std::fabs( b ) );
}

/*-------------------------------------------------------------------------*/

static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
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

/** A key of an FRichCurve as the native RichCurveKey stores it */
class CKeySpec
{
    public:
    UInt8 interp;
    UInt8 weightMode;
    Float32 time;
    Float32 value;
    Float32 arrive;
    Float32 leave;

    CKeySpec( UInt8 interpMode, Float32 t, Float32 v, Float32 arriveTangent, Float32 leaveTangent, UInt8 weight = 0 )
        : interp( interpMode ), weightMode( weight ), time( t ), value( v ), arrive( arriveTangent ), leave( leaveTangent ) {}
};

/** The members of an FRichCurve struct (the tag of the curve is written by the caller); 'post' an ERichCurveExtrapolation name or NULL */
static void
WriteRichCurveBody( CTestPropertyWriter& p, CTestByteWriter& b, const GUCEF::vector< CKeySpec >& keys, const char* post )
{
    if ( !keys.empty() )
    {
        // the complete type name layout flags the natively serialised elements on the tag of the array
        CTestPropertyWriter::SOpen o = p.Begin( "Keys", T( "ArrayProperty", StructType( "RichCurveKey" ) ), false, 0, p.IsNewLayout() );
        b.I32( (Int32) keys.size() );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "Keys", "RichCurveKey" );
        for ( size_t i=0; i<keys.size(); ++i )
        {
            b.U8( keys[ i ].interp );
            b.U8( 1 );                      // RCTM_User
            b.U8( keys[ i ].weightMode );
            b.F32( keys[ i ].time );
            b.F32( keys[ i ].value );
            b.F32( keys[ i ].arrive );
            b.F32( 0.0f );
            b.F32( keys[ i ].leave );
            b.F32( 0.0f );
        }
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );
    }
    if ( GUCEF_NULL != post )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "PostInfinityExtrap", T( "ByteProperty", T( "ERichCurveExtrapolation" ) ) );
        p.Names().WriteName( b, post );
        p.End( o );
    }
    p.None();
}

/*-------------------------------------------------------------------------*/

/** One curve of a curve asset: the static array element 'index' of FloatCurves, or FloatCurve when index is -1 */
class CCurveSpec
{
    public:
    Int32 index;
    GUCEF::vector< CKeySpec > keys;
    const char* post;

    CCurveSpec( Int32 element ) : index( element ), keys(), post( GUCEF_NULL ) {}
};

/** A package /Game/Curves/<name> with one curve export of the class; 'hue' is written as AdjustHue when not 0 */
static void
BuildCurvePackage( Int32 legacy, Int32 ue4, Int32 ue5, const char* className, const char* name, const GUCEF::vector< CCurveSpec >& curves, Float32 hue, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = CORE::CString( "/Game/Curves/" ) + name;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 curveClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, className );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    for ( size_t c=0; c<curves.size(); ++c )
    {
        CTestPropertyWriter::SOpen o = curves[ c ].index < 0 ? p.Begin( "FloatCurve", StructType( "RichCurve" ) ) : p.Begin( "FloatCurves", StructType( "RichCurve" ), false, curves[ c ].index );
        WriteRichCurveBody( p, body, curves[ c ].keys, curves[ c ].post );
        p.End( o );
    }
    if ( 0.0f != hue )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "AdjustHue", T( "FloatProperty" ) );
        body.F32( hue );
        p.End( o );
    }
    p.None();
    writer.AddExport( curveClass, 0, name, body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Writes the package at work/materialassets/<name>.uasset and opens it */
static bool
WriteAndOpen( const char* name, const GUCEF::vector< UInt8 >& bytes, CUnrealPackage& package )
{
    const CORE::CString path = CORE::CString( "materialassets/" ) + name + ".uasset";
    return WriteWorkFile( path, bytes ) && package.Open( WorkVfsPath( path ) );
}

/*-------------------------------------------------------------------------*/

/** The collection package /Game/Fx/MPC_Test: scalar Glow 3, vector Tint (0.5, 1, 0, 1), vector Plain without a stored value */
static void
BuildCollectionPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Fx/MPC_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 collectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialParameterCollection" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "ScalarParameters", T( "ArrayProperty", StructType( "CollectionScalarParameter" ) ) );
    body.I32( 1 );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "ScalarParameters", "CollectionScalarParameter" );
    CTestPropertyWriter::SOpen a = p.Begin( "ParameterName", T( "NameProperty" ) ); writer.names.WriteName( body, "Glow" ); p.End( a );
    a = p.Begin( "DefaultValue", T( "FloatProperty" ) ); body.F32( 3.0f ); p.End( a );
    p.None();
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
    o = p.Begin( "VectorParameters", T( "ArrayProperty", StructType( "CollectionVectorParameter" ) ) );
    body.I32( 2 );
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "VectorParameters", "CollectionVectorParameter" );
    a = p.Begin( "ParameterName", T( "NameProperty" ) ); writer.names.WriteName( body, "Tint" ); p.End( a );
    a = p.Begin( "DefaultValue", StructType( "LinearColor" ), false, 0, true );
    body.F32( 0.5f ); body.F32( 1.0f ); body.F32( 0.0f ); body.F32( 1.0f );
    p.End( a );
    p.None();
    a = p.Begin( "ParameterName", T( "NameProperty" ) ); writer.names.WriteName( body, "Plain" ); p.End( a );
    p.None();
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
    p.None();
    writer.AddExport( collectionClass, 0, "MPC_Test", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The material /Game/Skin/M_Skin with the shading model MSM_SubsurfaceProfile and the profile /Game/Skin/SSP_Face; its EmissiveColor is a constant */
static void
BuildProfileMaterialPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Skin/M_Skin";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Material" );
    const Int32 constantClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionConstant" );
    const Int32 profilePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Skin/SSP_Face" );
    const Int32 profileObject = writer.AddImport( "/Script/Engine", "SubsurfaceProfile", profilePackage, "SSP_Face" );

    CTestByteWriter material;
    writer.BeginBody( material );
    CTestPropertyWriter m( material, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = m.Begin( "ShadingModel", T( "ByteProperty", T( "EMaterialShadingModel" ) ) );
    writer.names.WriteName( material, "MSM_SubsurfaceProfile" );
    m.End( o );
    o = m.Begin( "SubsurfaceProfile", T( "ObjectProperty" ) );
    material.I32( profileObject );
    m.End( o );
    CTestPropertyWriter::SOpen link = m.Begin( "EmissiveColor", StructType( "ColorMaterialInput" ), false, 0, true );
    material.I32( 2 ); material.I32( 0 ); writer.names.WriteName( material, "None" );
    for ( UInt32 i=0; i<5; ++i ) material.I32( 0 );
    material.U32( 0 ); material.U8( 0 ); material.U8( 0 ); material.U8( 0 ); material.U8( 255 );
    m.End( link );
    m.None();
    const Int32 materialExport = writer.AddExport( materialClass, 0, "M_Skin", material );

    CTestByteWriter constant;
    writer.BeginBody( constant );
    CTestPropertyWriter c( constant, writer.names, writer.ue4, writer.ue5 );
    o = c.Begin( "R", T( "FloatProperty" ) );
    constant.F32( 0.5f );
    c.End( o );
    c.None();
    writer.AddExport( constantClass, materialExport, "MaterialExpressionConstant_0", constant );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A SubsurfaceProfile package /Game/Skin/SSP_Face: the struct Settings with bEnableBurley and MeanFreePathDistance 0.1 as the packs store it; 'all' adds every other field of the Burley parametrisation */
static void
BuildProfilePackage( GUCEF::vector< UInt8 >& bytes, bool burley, bool all, float worldUnitScale )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Skin/SSP_Face";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 profileClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SubsurfaceProfile" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen settings = p.Begin( "Settings", StructType( "SubsurfaceProfileStruct" ) );
    CTestPropertyWriter::SOpen a;
    if ( all )
    {
        a = p.Begin( "SurfaceAlbedo", StructType( "LinearColor" ), false, 0, true ); body.F32( 0.9f ); body.F32( 0.7f ); body.F32( 0.5f ); body.F32( 1.0f ); p.End( a );
        a = p.Begin( "MeanFreePathColor", StructType( "LinearColor" ), false, 0, true ); body.F32( 1.0f ); body.F32( 0.3f ); body.F32( 0.2f ); body.F32( 1.0f ); p.End( a );
    }
    a = p.Begin( "MeanFreePathDistance", T( "FloatProperty" ) ); body.F32( 0.1f ); p.End( a );
    if ( all )
    {
        a = p.Begin( "WorldUnitScale", T( "FloatProperty" ) ); body.F32( worldUnitScale ); p.End( a );
        a = p.Begin( "bEnableMeanFreePath", T( "BoolProperty" ), true ); p.End( a );
        a = p.Begin( "Tint", StructType( "LinearColor" ), false, 0, true ); body.F32( 1.0f ); body.F32( 0.5f ); body.F32( 0.25f ); body.F32( 1.0f ); p.End( a );
        a = p.Begin( "BoundaryColorBleed", StructType( "LinearColor" ), false, 0, true ); body.F32( 1.0f ); body.F32( 1.0f ); body.F32( 1.0f ); body.F32( 1.0f ); p.End( a );
        a = p.Begin( "TransmissionTintColor", StructType( "LinearColor" ), false, 0, true ); body.F32( 0.5f ); body.F32( 0.5f ); body.F32( 0.5f ); body.F32( 1.0f ); p.End( a );
        a = p.Begin( "ExtinctionScale", T( "FloatProperty" ) ); body.F32( 2.0f ); p.End( a );
        a = p.Begin( "NormalScale", T( "FloatProperty" ) ); body.F32( 0.5f ); p.End( a );
        a = p.Begin( "ScatteringDistribution", T( "FloatProperty" ) ); body.F32( 0.0f ); p.End( a );
        a = p.Begin( "IOR", T( "FloatProperty" ) ); body.F32( 1.4f ); p.End( a );
        a = p.Begin( "Roughness0", T( "FloatProperty" ) ); body.F32( 0.75f ); p.End( a );
        a = p.Begin( "Roughness1", T( "FloatProperty" ) ); body.F32( 1.3f ); p.End( a );
        a = p.Begin( "LobeMix", T( "FloatProperty" ) ); body.F32( 0.85f ); p.End( a );
    }
    a = p.Begin( "bEnableBurley", T( "BoolProperty" ), burley ); p.End( a );
    p.None();
    p.End( settings );
    p.None();
    writer.AddExport( profileClass, 0, "SSP_Face", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A struct node of the tree of the property reader / of the defaults of the settings: a colour has the attributes r, g, b */
static void
AddColourField( CORE::CDataNode& parent, const char* name, float r, float g, float b )
{
    CORE::CDataNode* node = parent.AddChild( name, GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "r", r );
    node->SetAttribute( "g", g );
    node->SetAttribute( "b", b );
}

static void
AddFloatField( CORE::CDataNode& parent, const char* name, float value )
{
    CORE::CDataNode* node = parent.AddChild( name );
    node->SetValue( CORE::CVariant( value ) );
}

static void
AddBoolField( CORE::CDataNode& parent, const char* name, bool value )
{
    CORE::CDataNode* node = parent.AddChild( name );
    node->SetValue( CORE::CVariant( value ) );
}

/** The engine defaults of the fields a pack leaves out, as the settings of a conversion give them (the values are those of the test) */
static void
BuildProfileDefaults( CORE::CDataNode& defaults )
{
    AddBoolField( defaults, "bEnableMeanFreePath", true );
    AddFloatField( defaults, "WorldUnitScale", 1.0f );
    AddColourField( defaults, "SurfaceAlbedo", 0.9f, 0.7f, 0.5f );
    AddColourField( defaults, "MeanFreePathColor", 1.0f, 0.3f, 0.2f );
    AddColourField( defaults, "Tint", 1.0f, 1.0f, 1.0f );
    AddColourField( defaults, "BoundaryColorBleed", 1.0f, 1.0f, 1.0f );
    AddColourField( defaults, "TransmissionTintColor", 1.0f, 1.0f, 1.0f );
    AddFloatField( defaults, "ExtinctionScale", 1.0f );
    AddFloatField( defaults, "NormalScale", 0.08f );
    AddFloatField( defaults, "ScatteringDistribution", 0.0f );
    AddFloatField( defaults, "IOR", 1.55f );
    AddFloatField( defaults, "Roughness0", 0.75f );
    AddFloatField( defaults, "Roughness1", 1.3f );
    AddFloatField( defaults, "LobeMix", 0.85f );
}

/*-------------------------------------------------------------------------*/

/** The material /Game/Fx/M_Coll whose EmissiveColor is the CollectionParameter Glow of /Game/Fx/MPC_Test */
static void
BuildCollectionMaterialPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Fx/M_Coll";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Material" );
    const Int32 expressionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionCollectionParameter" );
    const Int32 collectionPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Fx/MPC_Test" );
    const Int32 collectionObject = writer.AddImport( "/Script/Engine", "MaterialParameterCollection", collectionPackage, "MPC_Test" );

    CTestByteWriter material;
    writer.BeginBody( material );
    CTestPropertyWriter m( material, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen link = m.Begin( "EmissiveColor", StructType( "ColorMaterialInput" ), false, 0, true );
    material.I32( 2 ); material.I32( 0 ); writer.names.WriteName( material, "None" );
    for ( UInt32 i=0; i<5; ++i ) material.I32( 0 );
    material.U32( 0 ); material.U8( 0 ); material.U8( 0 ); material.U8( 0 ); material.U8( 255 );
    m.End( link );
    m.None();
    const Int32 materialExport = writer.AddExport( materialClass, 0, "M_Coll", material );

    CTestByteWriter expression;
    writer.BeginBody( expression );
    CTestPropertyWriter p( expression, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Collection", T( "ObjectProperty" ) );
    expression.I32( collectionObject );
    p.End( o );
    o = p.Begin( "ParameterName", T( "NameProperty" ) );
    writer.names.WriteName( expression, "Glow" );
    p.End( o );
    p.None();
    writer.AddExport( expressionClass, materialExport, "MaterialExpressionCollectionParameter_0", expression );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The atlas /Game/Curves/CA_Atlas with the rows C_Red (in the pack) and C_Gone (not in the pack) */
static void
BuildAtlasPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Curves/CA_Atlas";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 atlasClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "CurveLinearColorAtlas" );
    const Int32 redPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Curves/C_Red" );
    const Int32 red = writer.AddImport( "/Script/Engine", "CurveLinearColor", redPackage, "C_Red" );
    const Int32 gonePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Curves/C_Gone" );
    const Int32 gone = writer.AddImport( "/Script/Engine", "CurveLinearColor", gonePackage, "C_Gone" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "GradientCurves", T( "ArrayProperty", T( "ObjectProperty" ) ) );
    body.I32( 2 );
    body.I32( red );
    body.I32( gone );
    p.End( o );
    p.None();
    writer.AddExport( atlasClass, 0, "CA_Atlas", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Samples no texture */
class CNoTextures : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString&, Float32, Float32, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        rgba[ 0 ] = rgba[ 1 ] = rgba[ 2 ] = rgba[ 3 ] = 0.0f;
        return false;
    }
};

/*-------------------------------------------------------------------------*/

static CUnrealMaterialGraph::SNode&
AddExpression( CUnrealMaterialGraph& graph, Int32 index, const char* className )
{
    CUnrealMaterialGraph::SNode& node = graph.nodes[ index ];
    node.className = className;
    node.name = CORE::CString( className ) + "_" + CORE::Int32ToString( index );
    return node;
}

static void
Connect( CUnrealMaterialGraph::SNode& node, const char* key, Int32 from )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    link.outputIndex = 0;
    node.inputs[ key ] = link;
}

/**
 *  A landscape material graph with a grass output (export 1) of two entries: entry 0 Lerp( LayerSample A, LayerSample B, 0.25 ),
 *  entry 1 LayerSample A directly
 */
static void
BuildGrassGraph( CUnrealResolvedMaterial& material )
{
    CUnrealMaterialGraph& graph = material.graph;
    CUnrealMaterialGraph::SNode& output = AddExpression( graph, 1, "LandscapeGrassOutput" );
    Connect( output, "GrassTypes[0].Input", 2 );
    Connect( output, "GrassTypes[1].Input", 3 );
    CUnrealMaterialGraph::SNode& lerp = AddExpression( graph, 2, "LinearInterpolate" );
    Connect( lerp, "A", 3 );
    Connect( lerp, "B", 4 );
    Connect( lerp, "Alpha", 5 );
    AddExpression( graph, 3, "LandscapeLayerSample" ).properties.AddChild( "ParameterName" )->SetValue( CORE::CVariant( "A" ) );
    AddExpression( graph, 4, "LandscapeLayerSample" ).properties.AddChild( "ParameterName" )->SetValue( CORE::CVariant( "B" ) );
    AddExpression( graph, 5, "Constant" ).properties.AddChild( "R" )->SetValue( CORE::CVariant( 0.25f ) );
}

/*-------------------------------------------------------------------------*/

/** The keys of the cubic test curve: (0, 0) leave 2, (1, 1) flat, (2, 0) */
static void
CubicKeys( GUCEF::vector< CKeySpec >& keys )
{
    keys.push_back( CKeySpec( 2, 0.0f, 0.0f, 0.0f, 2.0f ) );
    keys.push_back( CKeySpec( 2, 1.0f, 1.0f, 0.0f, 0.0f ) );
    keys.push_back( CKeySpec( 2, 2.0f, 0.0f, -1.0f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealMaterialAssetsTests( void )
{
    GUCEF_TESTFW_TESTCASE( "MaterialAssets: a CurveFloat with cubic keys is one channel with the stored keys, tangents and cycle extrapolation (UE 5.0 and 5.4 layouts)" )
    try
    {
        // ( legacy, ue4, ue5 ): the classic tag layout and the complete type name layout
        static const Int32 versions[ 2 ][ 3 ] = { { -8, 522, 1009 }, { -9, 522, 1012 } };
        for ( UInt32 v=0; v<2; ++v )
        {
            GUCEF::vector< CCurveSpec > curves( 1, CCurveSpec( -1 ) );
            CubicKeys( curves[ 0 ].keys );
            curves[ 0 ].post = "RCCE_Cycle";
            GUCEF::vector< UInt8 > bytes;
            BuildCurvePackage( versions[ v ][ 0 ], versions[ v ][ 1 ], versions[ v ][ 2 ], "CurveFloat", "C_Float", curves, 0.0f, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( WriteAndOpen( "C_Float", bytes, package ) );
            CAssetCurve curve;
            CORE::CString problem;
            ASSERT_TRUE( CUnrealCurveConverter::Read( package, 0, curve, problem ) );
            ASSERT_TRUE( "/Game/Curves/C_Float.C_Float" == curve.name && "unreal" == curve.source );
            ASSERT_TRUE( 1 == curve.channels.size() && 3 == curve.channels[ 0 ].keys.size() );
            ASSERT_TRUE( CAssetCurve::INTERPOLATION_CUBIC == curve.channels[ 0 ].keys[ 0 ].interpolation );
            ASSERT_TRUE( CAssetCurve::TANGENTMODE_USER == curve.channels[ 0 ].keys[ 0 ].tangentMode );
            ASSERT_TRUE( Near( curve.channels[ 0 ].keys[ 0 ].leaveTangent, 2.0f ) && Near( curve.channels[ 0 ].keys[ 2 ].arriveTangent, -1.0f ) );
            ASSERT_TRUE( CAssetCurve::EXTRAPOLATION_CONSTANT == curve.channels[ 0 ].preInfinity && CAssetCurve::EXTRAPOLATION_CYCLE == curve.channels[ 0 ].postInfinity );
            // the Hermite segment at 0.5: 0.125 * 1 * 2 + 0.5 * 1 = 0.75; one cycle later the same
            ASSERT_TRUE( Near( curve.Evaluate( 0, 0.5f ), 0.75f ) );
            ASSERT_TRUE( Near( curve.Evaluate( 0, 2.5f ), 0.75f ) );

            CAssetScene scene;
            CConversionReport report;
            Int32 index = -1;
            ASSERT_TRUE( CUnrealCurveConverter::AddToScene( package, 0, scene, report, index ) && 0 == index && 1 == scene.curves.size() );
            ASSERT_TRUE( CUnrealCurveConverter::AddToScene( package, 0, scene, report, index ) && 0 == index && 1 == scene.curves.size() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: a CurveLinearColor has four channels, alpha without keys is 1; a CurveVector three channels without keys are 0" )
    try
    {
        GUCEF::vector< CCurveSpec > curves( 1, CCurveSpec( 0 ) );
        curves[ 0 ].keys.push_back( CKeySpec( 0, 0.0f, 0.0f, 0.0f, 0.0f ) );
        curves[ 0 ].keys.push_back( CKeySpec( 0, 1.0f, 1.0f, 0.0f, 0.0f ) );
        curves.push_back( CCurveSpec( 2 ) );
        curves[ 1 ].keys.push_back( CKeySpec( 1, 0.0f, 0.25f, 0.0f, 0.0f ) );
        GUCEF::vector< UInt8 > bytes;
        BuildCurvePackage( -8, 522, 1009, "CurveLinearColor", "C_Red", curves, 0.0f, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( WriteAndOpen( "C_Red", bytes, package ) );
        CAssetCurve curve;
        CORE::CString problem;
        ASSERT_TRUE( CUnrealCurveConverter::Read( package, 0, curve, problem ) );
        ASSERT_TRUE( 4 == curve.channels.size() );
        Float32 rgba[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        curve.EvaluateColour( 0.5f, rgba );
        ASSERT_TRUE( Near( rgba[ 0 ], 0.5f ) && Near( rgba[ 1 ], 0.0f ) && Near( rgba[ 2 ], 0.25f ) && Near( rgba[ 3 ], 1.0f ) );
        ASSERT_TRUE( curve.adjust.IsDefault() );

        bytes.clear();
        BuildCurvePackage( -8, 522, 1009, "CurveVector", "C_Vector", GUCEF::vector< CCurveSpec >(), 0.0f, bytes );
        CUnrealPackage vectorPackage;
        ASSERT_TRUE( WriteAndOpen( "C_Vector", bytes, vectorPackage ) );
        ASSERT_TRUE( CUnrealCurveConverter::Read( vectorPackage, 0, curve, problem ) );
        ASSERT_TRUE( 3 == curve.channels.size() && Near( curve.Evaluate( 2, 7.0f ), 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: colour adjustments, weighted tangents and linear extrapolation are refused by name" )
    try
    {
        GUCEF::vector< CCurveSpec > curves( 1, CCurveSpec( 0 ) );
        curves[ 0 ].keys.push_back( CKeySpec( 0, 0.0f, 0.0f, 0.0f, 0.0f ) );
        GUCEF::vector< UInt8 > bytes;
        BuildCurvePackage( -8, 522, 1009, "CurveLinearColor", "C_Hue", curves, 30.0f, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( WriteAndOpen( "C_Hue", bytes, package ) );
        CAssetScene scene;
        CConversionReport report;
        Int32 index = -1;
        ASSERT_FALSE( CUnrealCurveConverter::AddToScene( package, 0, scene, report, index ) );
        ASSERT_TRUE( scene.curves.empty() && -1 == index );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "AdjustHue" ) );

        curves[ 0 ].keys.push_back( CKeySpec( 2, 1.0f, 1.0f, 0.0f, 0.0f, 3 ) );
        bytes.clear();
        BuildCurvePackage( -8, 522, 1009, "CurveVector", "C_Weighted", curves, 0.0f, bytes );
        CUnrealPackage weighted;
        ASSERT_TRUE( WriteAndOpen( "C_Weighted", bytes, weighted ) );
        CAssetCurve curve;
        CORE::CString problem;
        ASSERT_FALSE( CUnrealCurveConverter::Read( weighted, 0, curve, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "RCTWM_WeightedBoth" ) >= 0 );

        GUCEF::vector< CCurveSpec > linear( 1, CCurveSpec( -1 ) );
        CubicKeys( linear[ 0 ].keys );
        linear[ 0 ].post = "RCCE_Linear";
        bytes.clear();
        BuildCurvePackage( -8, 522, 1009, "CurveFloat", "C_Linear", linear, 0.0f, bytes );
        CUnrealPackage linearPackage;
        ASSERT_TRUE( WriteAndOpen( "C_Linear", bytes, linearPackage ) );
        ASSERT_FALSE( CUnrealCurveConverter::Read( linearPackage, 0, curve, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "RCCE_Linear" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: the rows of a curve atlas that are in the pack become curves named by their object paths" )
    try
    {
        GUCEF::vector< CCurveSpec > curves( 1, CCurveSpec( 0 ) );
        curves[ 0 ].keys.push_back( CKeySpec( 0, 0.0f, 1.0f, 0.0f, 0.0f ) );
        GUCEF::vector< UInt8 > bytes;
        BuildCurvePackage( -8, 522, 1009, "CurveLinearColor", "C_Red", curves, 0.0f, bytes );
        ASSERT_TRUE( WriteWorkFile( "materialassets/C_Red.uasset", bytes ) );
        bytes.clear();
        BuildAtlasPackage( bytes );
        CUnrealPackage atlas;
        ASSERT_TRUE( WriteAndOpen( "CA_Atlas", bytes, atlas ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Curves/C_Red", WorkVfsPath( "materialassets/C_Red.uasset" ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( 1 == CUnrealCurveConverter::AddAtlasCurves( atlas, 0, resolver, scene, report ) );
        ASSERT_TRUE( 1 == scene.curves.size() && "/Game/Curves/C_Red.C_Red" == scene.curves[ 0 ].name );
        ASSERT_TRUE( 0 == CUnrealCurveConverter::FindCurve( scene, "/Game/Curves/C_Red.C_Red" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "not in the pack" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: a MaterialParameterCollection is a parameter collection named by its object path" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildCollectionPackage( bytes );
        CUnrealPackage package;
        ASSERT_TRUE( WriteAndOpen( "MPC_Test", bytes, package ) );
        CAssetParameterCollection collection;
        CORE::CString::StringVector notes;
        CORE::CString problem;
        ASSERT_TRUE( CUnrealParameterCollectionConverter::Read( package, 0, collection, notes, problem ) );
        ASSERT_TRUE( "/Game/Fx/MPC_Test.MPC_Test" == collection.name && notes.empty() );
        Float32 glow = 0.0f;
        ASSERT_TRUE( collection.GetScalar( "Glow", glow ) && Near( glow, 3.0f ) );
        Float32 tint[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        ASSERT_TRUE( collection.GetVector( "Tint", tint ) && Near( tint[ 0 ], 0.5f ) && Near( tint[ 1 ], 1.0f ) && Near( tint[ 2 ], 0.0f ) && Near( tint[ 3 ], 1.0f ) );
        Float32 plain[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
        ASSERT_TRUE( collection.GetVector( "Plain", plain ) && Near( plain[ 0 ], 0.0f ) && Near( plain[ 3 ], 0.0f ) );

        // the graph entries name the collection; the engine's own collections are not assets
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Fx/MPC_Test", WorkVfsPath( "materialassets/MPC_Test.uasset" ) );
        CAssetMaterialGraph graph;
        graph.AddCollection( "/Game/Fx/MPC_Test.MPC_Test", "Glow", "float" );
        graph.AddCollection( "/Game/Fx/MPC_Test.MPC_Test", "Tint", "float4" );
        graph.AddCollection( "gucef:wind", "direction", "float4" );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( 1 == CUnrealParameterCollectionConverter::AddCollectionsOfGraph( graph, resolver, scene, report ) );
        ASSERT_TRUE( 0 == CUnrealParameterCollectionConverter::FindCollection( scene, "/Game/Fx/MPC_Test.MPC_Test" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: packages that hold only a parameter collection, a curve or a subsurface profile are imported, not failed" )
    try
    {
        TAssetImporterPtr importer;
        ASSERT_TRUE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) );
        GUCEF::vector< UInt8 > bytes;
        BuildCollectionPackage( bytes );
        ASSERT_TRUE( WriteWorkFile( "materialassets/MPC_Alone.uasset", bytes ) );
        CAssetPackContext context;
        CAssetScene collectionScene;
        CConversionReport report;
        ASSERT_TRUE( importer->Import( WorkVfsPath( "materialassets/MPC_Alone.uasset" ), context, collectionScene, report ) );
        ASSERT_TRUE( 1 == collectionScene.parameterCollections.size() );

        GUCEF::vector< CCurveSpec > curves( 1, CCurveSpec( -1 ) );
        curves[ 0 ].keys.push_back( CKeySpec( 0, 0.0f, 1.0f, 0.0f, 0.0f ) );
        bytes.clear();
        BuildCurvePackage( -8, 522, 1009, "CurveFloat", "C_Alone", curves, 0.0f, bytes );
        ASSERT_TRUE( WriteWorkFile( "materialassets/C_Alone.uasset", bytes ) );
        CAssetScene curveScene;
        ASSERT_TRUE( importer->Import( WorkVfsPath( "materialassets/C_Alone.uasset" ), context, curveScene, report ) );
        ASSERT_TRUE( 1 == curveScene.curves.size() );

        bytes.clear();
        BuildProfilePackage( bytes, true, true, 1.0f );
        ASSERT_TRUE( WriteWorkFile( "materialassets/SSP_Alone.uasset", bytes ) );
        CAssetScene profileScene;
        ASSERT_TRUE( importer->Import( WorkVfsPath( "materialassets/SSP_Alone.uasset" ), context, profileScene, report ) );
        ASSERT_TRUE( 1 == profileScene.subsurfaceProfiles.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: a SubsurfaceProfile with every Burley field stored is a profile in metres; a profile as the packs store it needs the defaults of the engine" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildProfilePackage( bytes, true, true, 1.0f );
        CUnrealPackage package;
        ASSERT_TRUE( WriteAndOpen( "SSP_Face", bytes, package ) );
        CAssetSubsurfaceProfile profile;
        CORE::CString problem;
        ASSERT_TRUE( CUnrealSubsurfaceProfileConverter::Read( package, 0, GUCEF_NULL, profile, problem ) );
        ASSERT_TRUE( "/Game/Skin/SSP_Face.SSP_Face" == profile.name && "unreal" == profile.source && "burley" == profile.model && "regular" == profile.transmissionMode );
        // the mean free path: MeanFreePathColor times MeanFreePathDistance in centimetres, in metres: ( 1, 0.3, 0.2 ) * 0.1 cm = ( 0.001, 0.0003, 0.0002 ) m
        ASSERT_TRUE( Near( profile.meanFreePath[ 0 ], 0.001f ) && Near( profile.meanFreePath[ 1 ], 0.0003f ) && Near( profile.meanFreePath[ 2 ], 0.0002f ) );
        ASSERT_TRUE( Near( profile.surfaceAlbedo[ 0 ], 0.9f ) && Near( profile.surfaceAlbedo[ 1 ], 0.7f ) && Near( profile.surfaceAlbedo[ 2 ], 0.5f ) );
        ASSERT_TRUE( Near( profile.tint[ 0 ], 1.0f ) && Near( profile.tint[ 1 ], 0.5f ) && Near( profile.tint[ 2 ], 0.25f ) );
        ASSERT_TRUE( Near( profile.transmissionTint[ 1 ], 0.5f ) && Near( profile.extinctionScale, 2.0f ) && Near( profile.normalScale, 0.5f ) );
        ASSERT_TRUE( Near( profile.ior, 1.4f ) && Near( profile.roughness0, 0.75f ) && Near( profile.roughness1, 1.3f ) && Near( profile.lobeMix, 0.85f ) );
        ASSERT_TRUE( profile.GetUnsupportedControls().IsNULLOrEmpty() );
        // the Burley scale of the red channel with the albedo 0.9 and the extinction scale 2: d = l / ( 2 s( A ) ), s( 0.9 ) = 1.85 - 0.9 + 7 * 0.1^3 = 0.957
        Float32 scales[ 3 ] = { 0.0f, 0.0f, 0.0f };
        profile.GetBurleyScales( scales );
        ASSERT_TRUE( std::fabs( scales[ 0 ] - 0.001f / ( 2.0f * 0.957f ) ) < 1e-7f );

        // the scene entry once, by the object path
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( 0 == CUnrealSubsurfaceProfileConverter::AddToScene( package, 0, scene, report ) );
        ASSERT_TRUE( 0 == CUnrealSubsurfaceProfileConverter::AddToScene( package, 0, scene, report ) && 1 == scene.subsurfaceProfiles.size() );
        ASSERT_TRUE( 0 == CUnrealSubsurfaceProfileConverter::FindProfile( scene, "/Game/Skin/SSP_Face.SSP_Face" ) && -1 == CUnrealSubsurfaceProfileConverter::FindProfile( scene, "/Game/Skin/Other.Other" ) );

        // by the object path through the resolver
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Skin/SSP_Face", WorkVfsPath( "materialassets/SSP_Face.uasset" ) );
        CAssetScene other;
        ASSERT_TRUE( 0 == CUnrealSubsurfaceProfileConverter::AddProfileOfPath( "/Game/Skin/SSP_Face.SSP_Face", resolver, other, problem ) && 1 == other.subsurfaceProfiles.size() );
        ASSERT_TRUE( -1 == CUnrealSubsurfaceProfileConverter::AddProfileOfPath( "/Game/Skin/Missing.Missing", resolver, other, problem ) && problem.HasSubstr( "is not in the pack" ) >= 0 );
        ASSERT_TRUE( -1 == CUnrealSubsurfaceProfileConverter::AddProfileOfPath( CORE::CString::Empty, resolver, other, problem ) && problem.HasSubstr( "names no subsurface profile" ) >= 0 );

        // a profile as the real packs store it (bEnableBurley and MeanFreePathDistance only): refused naming the fields, converted with the defaults of the engine
        GUCEF::vector< UInt8 > sparseBytes;
        BuildProfilePackage( sparseBytes, true, false, 1.0f );
        CUnrealPackage sparse;
        ASSERT_TRUE( WriteAndOpen( "SSP_Sparse", sparseBytes, sparse ) );
        ASSERT_FALSE( CUnrealSubsurfaceProfileConverter::Read( sparse, 0, GUCEF_NULL, profile, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "SurfaceAlbedo" ) >= 0 && problem.HasSubstr( "MeanFreePathColor" ) >= 0 && problem.HasSubstr( "WorldUnitScale" ) >= 0 && problem.HasSubstr( "MeanFreePathDistance" ) < 0 );
        CORE::CDataNode defaults( "defaults" );
        BuildProfileDefaults( defaults );
        ASSERT_TRUE( CUnrealSubsurfaceProfileConverter::Read( sparse, 0, &defaults, profile, problem ) );
        ASSERT_TRUE( Near( profile.meanFreePath[ 0 ], 0.001f ) && Near( profile.meanFreePath[ 1 ], 0.0003f ) && Near( profile.ior, 1.55f ) && Near( profile.normalScale, 0.08f ) );
        CAssetScene viaSettings;
        viaSettings.settings.AddChild( CUnrealSubsurfaceProfileConverter::DefaultsSettingName, GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( -1 == CUnrealSubsurfaceProfileConverter::AddToScene( sparse, 0, viaSettings, report ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "not converted" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: a SubsurfaceProfile that is not Burley, uses the diffuse mean free path or a world unit scale other than 1 is refused by name" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildProfilePackage( bytes, false, true, 1.0f );
        CUnrealPackage separable;
        ASSERT_TRUE( WriteAndOpen( "SSP_Separable", bytes, separable ) );
        CAssetSubsurfaceProfile profile;
        CORE::CString problem;
        ASSERT_FALSE( CUnrealSubsurfaceProfileConverter::Read( separable, 0, GUCEF_NULL, profile, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "separable" ) >= 0 && problem.HasSubstr( "bEnableBurley" ) >= 0 );

        GUCEF::vector< UInt8 > scaled;
        BuildProfilePackage( scaled, true, true, 2.5f );
        CUnrealPackage scaledPackage;
        ASSERT_TRUE( WriteAndOpen( "SSP_Scaled", scaled, scaledPackage ) );
        ASSERT_FALSE( CUnrealSubsurfaceProfileConverter::Read( scaledPackage, 0, GUCEF_NULL, profile, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "WorldUnitScale is 2.5" ) >= 0 && problem.HasSubstr( "MeanFreePathDistance" ) >= 0 );

        // the diffuse mean free path: the defaults say the switch is off
        GUCEF::vector< UInt8 > sparse;
        BuildProfilePackage( sparse, true, false, 1.0f );
        CUnrealPackage sparsePackage;
        ASSERT_TRUE( WriteAndOpen( "SSP_Diffuse", sparse, sparsePackage ) );
        CORE::CDataNode defaults( "defaults" );
        BuildProfileDefaults( defaults );
        defaults.FindChild( "bEnableMeanFreePath" )->SetValue( CORE::CVariant( false ) );
        ASSERT_FALSE( CUnrealSubsurfaceProfileConverter::Read( sparsePackage, 0, &defaults, profile, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "diffuse mean free path" ) >= 0 );

        // a scaling that is no unit scale leaves a defaults world unit scale of 1 as it is; one that is not 1 is refused
        defaults.FindChild( "bEnableMeanFreePath" )->SetValue( CORE::CVariant( true ) );
        defaults.FindChild( "WorldUnitScale" )->SetValue( CORE::CVariant( 2.229f ) );
        ASSERT_FALSE( CUnrealSubsurfaceProfileConverter::Read( sparsePackage, 0, &defaults, profile, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "WorldUnitScale is 2.229" ) >= 0 );

        // an export that is no profile
        GUCEF::vector< UInt8 > collection;
        BuildCollectionPackage( collection );
        CUnrealPackage notProfile;
        ASSERT_TRUE( WriteAndOpen( "MPC_Not", collection, notProfile ) );
        ASSERT_FALSE( CUnrealSubsurfaceProfileConverter::Read( notProfile, 0, GUCEF_NULL, profile, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LandscapeGrass: a grass input Lerp( layer A, layer B, 0.25 ) is 0.75 A + 0.25 B per vertex; a plain layer sample names the layer; grass maps survive the terrain round trip" )
    try
    {
        CUnrealResolvedMaterial material;
        BuildGrassGraph( material );
        CNoTextures textures;
        CUnrealMaterialGraphEvaluator evaluator( material, textures );
        CORE::CString::StringVector names;
        names.push_back( "A" );
        names.push_back( "B" );
        static const Float32 a[] = { 1.0f, 0.0f, 0.2f, 1.0f };
        static const Float32 b[] = { 0.0f, 1.0f, 0.8f, 1.0f };
        for ( UInt32 v=0; v<4; ++v )
        {
            GUCEF::vector< Float32 > weights;
            weights.push_back( a[ v ] );
            weights.push_back( b[ v ] );
            evaluator.SetLandscapeWeights( names, weights );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( evaluator.EvaluateInput( 1, "GrassTypes[0].Input", (Float32) ( v % 2 ), (Float32) ( v / 2 ), value ) );
            ASSERT_TRUE( Near( value.Get( 0 ), 0.75f * a[ v ] + 0.25f * b[ v ] ) );
        }

        // the reader: entry 1 is a plain layer sample of A
        CUnrealResolvedMaterial withOutput;
        BuildGrassGraph( withOutput );
        CORE::CDataNode* types = withOutput.graph.nodes[ 1 ].properties.AddChild( "GrassTypes", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 e=0; e<2; ++e )
        {
            CORE::CDataNode* entry = types->AddChild( CORE::UInt32ToString( e ) );
            entry->AddChild( "Name" )->SetValue( CORE::CVariant( 0 == e ? "Mixed" : "OnA" ) );
            entry->AddChild( "GrassType" )->SetAttribute( "path", CORE::CString( 0 == e ? "/Game/Grass/GT_Mixed.GT_Mixed" : "/Game/Grass/GT_A.GT_A" ) );
        }
        CUnrealLandscapeMaterialReader::TLayerSurfaceVector surfaces;
        CUnrealLandscapeMaterialReader::TGrassOutputVector outputs;
        CORE::CString::StringVector notes;
        CORE::CString error;
        CUnrealLandscapeMaterialReader::ReadGraph( withOutput, surfaces, notes, error, &outputs );    // no layer blend: false, the grass outputs are read
        ASSERT_TRUE( 2 == outputs.size() );
        ASSERT_TRUE( outputs[ 0 ].isConnected && outputs[ 0 ].layer.IsNULLOrEmpty() && 1 == outputs[ 0 ].node && 0 == outputs[ 0 ].entry );
        ASSERT_TRUE( outputs[ 1 ].isConnected && "A" == outputs[ 1 ].layer && 1 == outputs[ 1 ].entry );

        // the converter on a 2 x 2 terrain with the layers A and B
        CAssetTerrain terrain;
        terrain.name = "LS";
        terrain.columns = 2;
        terrain.rows = 2;
        terrain.layers.resize( 2 );
        terrain.layers[ 0 ].name = "A";
        terrain.layers[ 1 ].name = "B";
        CUnrealLandscapeAssembler::TLayerWeightVector layerWeights( 2 );
        for ( UInt32 v=0; v<4; ++v )
        {
            layerWeights[ 0 ].push_back( (UInt8) ( a[ v ] * 255.0f + 0.5f ) );
            layerWeights[ 1 ].push_back( (UInt8) ( b[ v ] * 255.0f + 0.5f ) );
        }
        CUnrealObjectPathResolver resolver;
        CConversionReport report;
        ASSERT_TRUE( 2 == CUnrealLandscapeConverter::AddGrassMaps( withOutput, outputs, layerWeights, textures, resolver, WorkVfsPath( "materialassets" ), terrain, report ) );
        ASSERT_TRUE( 2 == terrain.grassMaps.size() );
        ASSERT_TRUE( -1 == terrain.grassMaps[ 0 ].layer && 1 == terrain.grassMaps[ 0 ].density.sources.size() && "Mixed" == terrain.grassMaps[ 0 ].input );
        ASSERT_TRUE( 0 == terrain.grassMaps[ 1 ].layer && terrain.grassMaps[ 1 ].density.sources.empty() && "/Game/Grass/GT_A.GT_A" == terrain.grassMaps[ 1 ].grassType );

        CORE::CDataNode node;
        ASSERT_TRUE( terrain.Serialize( node ) );
        CAssetTerrain back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( 2 == back.grassMaps.size() && back.grassMaps[ 0 ].density.sources == terrain.grassMaps[ 0 ].density.sources && 0 == back.grassMaps[ 1 ].layer );
        ASSERT_TRUE( back.grassMaps[ 0 ].grassType == "/Game/Grass/GT_Mixed.GT_Mixed" && back.grassMaps[ 0 ].IsValid() && back.grassMaps[ 1 ].IsValid() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: a material with the shading model subsurfaceProfile converts the profile it names with its graph; without the profile in the pack it keeps its PBR factors and the report names the profile" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildProfilePackage( bytes, true, true, 1.0f );
        ASSERT_TRUE( WriteWorkFile( "materialassets/SSP_Face.uasset", bytes ) );
        bytes.clear();
        BuildProfileMaterialPackage( bytes );
        ASSERT_TRUE( WriteWorkFile( "materialassets/M_Skin.uasset", bytes ) );

        // the profile is in the pack: the graph names it and the scene holds the profile once
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Skin/SSP_Face", WorkVfsPath( "materialassets/SSP_Face.uasset" ) );
        resolver.AddPackage( "/Game/Skin/M_Skin", WorkVfsPath( "materialassets/M_Skin.uasset" ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( 0 == CUnrealMaterialImporter::AddMaterialOfPath( "/Game/Skin/M_Skin.M_Skin", "slot", resolver, scene, report ) );
        ASSERT_TRUE( 1 == scene.materialGraphs.size() );
        ASSERT_TRUE( "subsurfaceProfile" == scene.materialGraphs[ 0 ].shadingModel && "/Game/Skin/SSP_Face.SSP_Face" == scene.materialGraphs[ 0 ].subsurfaceProfile );
        ASSERT_TRUE( 1 == scene.subsurfaceProfiles.size() && 0 == CUnrealSubsurfaceProfileConverter::FindProfile( scene, "/Game/Skin/SSP_Face.SSP_Face" ) );
        ASSERT_TRUE( "burley" == scene.subsurfaceProfiles[ 0 ].model );
        // a second material of the pack with the same profile reuses the entry
        ASSERT_TRUE( CUnrealMaterialImporter::AddMaterialOfPath( "/Game/Skin/M_Skin.M_Skin", "other", resolver, scene, report ) >= 0 );
        ASSERT_TRUE( 1 == scene.subsurfaceProfiles.size() );

        // the profile is not in the pack: no graph, the report names the profile and the material keeps its PBR factors
        CUnrealObjectPathResolver lacking;
        lacking.AddPackage( "/Game/Skin/M_Skin", WorkVfsPath( "materialassets/M_Skin.uasset" ) );
        CAssetScene without;
        CConversionReport withoutReport;
        ASSERT_TRUE( 0 == CUnrealMaterialImporter::AddMaterialOfPath( "/Game/Skin/M_Skin.M_Skin", "slot", lacking, without, withoutReport ) );
        ASSERT_TRUE( without.materialGraphs.empty() && without.subsurfaceProfiles.empty() && 1 == without.materials.size() );
        bool named = false;
        for ( size_t e=0; e<withoutReport.GetEntries().size(); ++e )
            for ( size_t i=0; i<withoutReport.GetEntries()[ e ].items.size(); ++i )
            {
                const CORE::CString& message = withoutReport.GetEntries()[ e ].items[ i ].message;
                named = named || ( message.HasSubstr( "/Game/Skin/SSP_Face.SSP_Face" ) >= 0 && message.HasSubstr( "is not in the pack" ) >= 0 );
            }
        ASSERT_TRUE( named );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialAssets: a material whose graph reads a collection of the pack puts the collection in the scene under the name of the graph entry" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildCollectionPackage( bytes );
        ASSERT_TRUE( WriteWorkFile( "materialassets/MPC_Test.uasset", bytes ) );
        bytes.clear();
        BuildCollectionMaterialPackage( bytes );
        ASSERT_TRUE( WriteWorkFile( "materialassets/M_Coll.uasset", bytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Fx/MPC_Test", WorkVfsPath( "materialassets/MPC_Test.uasset" ) );
        resolver.AddPackage( "/Game/Fx/M_Coll", WorkVfsPath( "materialassets/M_Coll.uasset" ) );
        CAssetScene scene;
        CConversionReport report;
        const Int32 material = CUnrealMaterialImporter::AddMaterialOfPath( "/Game/Fx/M_Coll.M_Coll", "slot", resolver, scene, report );
        ASSERT_TRUE( 0 == material );
        ASSERT_TRUE( 1 == scene.materialGraphs.size() );
        const CORE::CDataNode* entry = scene.materialGraphs[ 0 ].collections.GetFirstChild();
        ASSERT_TRUE( GUCEF_NULL != entry );
        const CORE::CString name = entry->GetAttributeValueOrChildValueByName( "collection" ).AsString();
        ASSERT_TRUE( 1 == scene.parameterCollections.size() && name == scene.parameterCollections[ 0 ].name );
        Float32 glow = 0.0f;
        ASSERT_TRUE( scene.parameterCollections[ 0 ].GetScalar( "Glow", glow ) && Near( glow, 3.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
