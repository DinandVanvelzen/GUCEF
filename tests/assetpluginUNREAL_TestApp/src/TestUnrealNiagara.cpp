/*
 *  assetpluginUNREAL_TestApp: the tests of the reading of Niagara effects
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
#include <cstring>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#include "assetpluginUNREAL_CUnrealNiagaraValue.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#include "assetpluginUNREAL_CUnrealNiagaraParameterStore.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H
#include "assetpluginUNREAL_CUnrealNiagaraEmitterReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H
#include "assetpluginUNREAL_CUnrealNiagaraSystemConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#include "assetpluginUNREAL_CUnrealMaterialMapper.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealNiagara.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;
using namespace GUCEF::ASSETCONVERTER;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

typedef CUnrealMaterialGraph::SNode TGraphNode;

/** A node of a synthetic material graph */
static TGraphNode&
AddNode( CUnrealMaterialGraph& graph, Int32 index, const char* className )
{
    TGraphNode& node = graph.nodes[ index ];
    node.className = className;
    node.name = CORE::CString( className ) + "_" + CORE::Int32ToString( index );
    return node;
}

/** Connects an input of a node (or of the material when 'node' is NULL) to output 0 of the expression 'from' */
static void
Connect( CUnrealMaterialGraph& graph, TGraphNode* node, const char* input, Int32 from )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    link.outputIndex = 0;
    if ( GUCEF_NULL == node )
        graph.outputs[ input ] = link;
    else
        node->inputs[ input ] = link;
}

/** A property of a node with a value */
static void
SetProperty( TGraphNode& node, const char* name, const CORE::CString& value )
{
    CORE::CDataNode* child = node.properties.AddChild( name );
    child->SetValue( value );
}

/** The volume of a sound that is 0.8 until its fade starts at 1 s before 2 s of system age */
static bool
FadeInFunction( void*, Float32 t, Float32, Float32& value )
{
    const Float32 x = t - 2.0f;
    const Float32 c = x <= -1.0f ? 1.0f : ( x < 0.0f ? -x : 0.0f );
    value = 0.8f * c;
    return true;
}

/** max( 0, 1 - t / 5 ) */
static bool
LinearDownFunction( void*, Float32 t, Float32, Float32& value )
{
    value = 1.0f - t / 5.0f;
    if ( value < 0.0f )
        value = 0.0f;
    return true;
}

/** 0.5 * ( 1 - fade ), the same at every system age */
static bool
HalfFadeFunction( void*, Float32, Float32 fade, Float32& value )
{
    value = 0.5f * ( 1.0f - fade );
    return true;
}

/** ( t < 1 ? 1 : 0.5 ) - 0.25 * fade: the fade depends on the system age */
static bool
AgeDependentFadeFunction( void*, Float32 t, Float32 fade, Float32& value )
{
    value = ( t < 1.0f ? 1.0f : 0.5f ) - 0.25f * fade;
    return true;
}

static CORE::CString::StringVector
Strings( const char* const* items, UInt32 count )
{
    CORE::CString::StringVector out;
    for ( UInt32 i=0; i<count; ++i )
        out.push_back( items[ i ] );
    return out;
}

/** A texture whose colour is its coordinate: red u, green v */
class CCoordinateTexture : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString&, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        rgba[ 0 ] = u;
        rgba[ 1 ] = v;
        rgba[ 2 ] = 0.0f;
        rgba[ 3 ] = 1.0f;
        return true;
    }
};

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

/**
 *  The package of a material whose emissive output links to a vector parameter: export 0 the Material, export 1 the parameter
 *  Tint (2, 1, 0.5), export 2 the editor-only data. editorOnly false: no editor-only export, the output sits on the material
 *  (the layout before UE 5.1). editorOnly true: the output sits in the export of MaterialEditorOnlyData, named by the
 *  EditorOnlyData property of the material unless unnamed is true.
 */
static void
BuildEditorOnlyMaterialPackage( bool editorOnly, bool unnamed, bool materialHoldsOutput, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Fx/M_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Material" );
    const Int32 parameterClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionVectorParameter" );
    const Int32 dataClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialEditorOnlyData" );

    // the input struct: expression (package index), output, input name, masks, constant flag, constant colour
    #define WRITE_EMISSIVE( p, body, writerRef ) \
    { \
        CTestPropertyWriter::SOpen link = p.Begin( "EmissiveColor", StructType( "ColorMaterialInput" ), false, 0, true ); \
        body.I32( 2 ); body.I32( 0 ); writerRef.names.WriteName( body, "None" ); \
        for ( UInt32 m=0; m<5; ++m ) body.I32( 0 ); \
        body.U32( 0 ); body.U8( 0 ); body.U8( 0 ); body.U8( 0 ); body.U8( 255 ); \
        p.End( link ); \
    }

    CTestByteWriter material;
    writer.BeginBody( material );
    CTestPropertyWriter m( material, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = m.Begin( "BlendMode", CTestType( "ByteProperty", CTestType( "EBlendMode" ) ) );
    writer.names.WriteName( material, "BLEND_Additive" );
    m.End( o );
    if ( editorOnly && !unnamed )
    {
        o = m.Begin( "EditorOnlyData", CTestType( "ObjectProperty" ) );
        material.I32( 3 );
        m.End( o );
    }
    if ( materialHoldsOutput )
        WRITE_EMISSIVE( m, material, writer )
    m.None();
    const Int32 materialExport = writer.AddExport( materialClass, 0, "M_Test", material );

    CTestByteWriter parameter;
    writer.BeginBody( parameter );
    CTestPropertyWriter p( parameter, writer.names, writer.ue4, writer.ue5 );
    o = p.Begin( "ParameterName", CTestType( "NameProperty" ) );
    writer.names.WriteName( parameter, "Tint" );
    p.End( o );
    o = p.Begin( "DefaultValue", StructType( "LinearColor" ), false, 0, true );
    parameter.F32( 2.0f ); parameter.F32( 1.0f ); parameter.F32( 0.5f ); parameter.F32( 1.0f );
    p.End( o );
    p.None();
    writer.AddExport( parameterClass, materialExport, "MaterialExpressionVectorParameter_0", parameter );

    if ( editorOnly )
    {
        CTestByteWriter data;
        writer.BeginBody( data );
        CTestPropertyWriter d( data, writer.names, writer.ue4, writer.ue5 );
        WRITE_EMISSIVE( d, data, writer )
        d.None();
        writer.AddExport( dataClass, materialExport, "MaterialEditorOnlyData_0", data );
    }
    #undef WRITE_EMISSIVE
    writer.Build( bytes );
}

/**
 *  The package of a decal material: the domain MD_DeferredDecal, the blend mode BLEND_Translucent and the DecalBlendMode 'decalBlend'
 *  (not written when null: the default of the engine).
 */
static void
BuildDecalMaterialPackage( const char* decalBlend, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Decals/M_Decal";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Material" );

    CTestByteWriter material;
    writer.BeginBody( material );
    CTestPropertyWriter m( material, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = m.Begin( "MaterialDomain", CTestType( "ByteProperty", CTestType( "EMaterialDomain" ) ) );
    writer.names.WriteName( material, "MD_DeferredDecal" );
    m.End( o );
    o = m.Begin( "BlendMode", CTestType( "ByteProperty", CTestType( "EBlendMode" ) ) );
    writer.names.WriteName( material, "BLEND_Translucent" );
    m.End( o );
    if ( GUCEF_NULL != decalBlend )
    {
        o = m.Begin( "DecalBlendMode", CTestType( "ByteProperty", CTestType( "EDecalBlendMode" ) ) );
        writer.names.WriteName( material, decalBlend );
        m.End( o );
    }
    m.None();
    writer.AddExport( materialClass, 0, "M_Decal", material );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of a parameter collection with the scalar Glow = 3 and the vector Tint = (0.5, 1, 0, 1) as defaults.
 */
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
    CTestPropertyWriter::SOpen o = p.Begin( "ScalarParameters", CTestType( "ArrayProperty", StructType( "CollectionScalarParameter" ) ) );
    body.I32( 1 );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "ScalarParameters", "CollectionScalarParameter" );
    CTestPropertyWriter::SOpen a = p.Begin( "ParameterName", CTestType( "NameProperty" ) ); writer.names.WriteName( body, "Glow" ); p.End( a );
    a = p.Begin( "DefaultValue", CTestType( "FloatProperty" ) ); body.F32( 3.0f ); p.End( a );
    p.None();
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
    o = p.Begin( "VectorParameters", CTestType( "ArrayProperty", StructType( "CollectionVectorParameter" ) ) );
    body.I32( 1 );
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "VectorParameters", "CollectionVectorParameter" );
    a = p.Begin( "ParameterName", CTestType( "NameProperty" ) ); writer.names.WriteName( body, "Tint" ); p.End( a );
    a = p.Begin( "DefaultValue", StructType( "LinearColor" ), false, 0, true );
    body.F32( 0.5f ); body.F32( 1.0f ); body.F32( 0.0f ); body.F32( 1.0f );
    p.End( a );
    p.None();
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
    p.None();
    writer.AddExport( collectionClass, 0, "MPC_Test", body );
    writer.Build( bytes );
}

/**
 *  The package of a material whose EmissiveColor links to a CollectionParameter of the collection /Game/Fx/MPC_Test:
 *  export 0 the Material, export 1 the expression reading the parameter 'parameterName'.
 */
static void
BuildCollectionMaterialPackage( const char* parameterName, GUCEF::vector< UInt8 >& bytes )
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
    CTestPropertyWriter::SOpen o = p.Begin( "Collection", CTestType( "ObjectProperty" ) );
    expression.I32( collectionObject );
    p.End( o );
    o = p.Begin( "ParameterName", CTestType( "NameProperty" ) );
    writer.names.WriteName( expression, parameterName );
    p.End( o );
    p.None();
    writer.AddExport( expressionClass, materialExport, "MaterialExpressionCollectionParameter_0", expression );
    writer.Build( bytes );
}

namespace {

typedef CUnrealNiagaraValue V;

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1e-3f )
{
    return std::fabs( a - b ) <= tolerance;
}

/** A parameter of a store as the property reader gives it: an element of SortedParameterOffsets */
void
AddParameter( CORE::CDataNode& sorted, const char* name, const char* typeName, Int32 offset )
{
    CORE::CDataNode element( "element" );
    element.SetAttribute( "name", name );
    element.SetAttribute( "typeName", typeName );
    element.SetAttribute( "offset", CORE::Int32ToString( offset ) );
    sorted.AddChild( element );
}

/** Appends the little endian bytes of a value to ParameterData as elements of a byte array */
void
AddBytes( CORE::CDataNode& data, const void* value )
{
    UInt8 bytes[ 4 ];
    std::memcpy( bytes, value, 4 );
    for ( UInt32 b=0; b<4; ++b )
    {
        CORE::CDataNode element( "element" );
        element.SetValue( CORE::UInt32ToString( bytes[ b ] ) );
        data.AddChild( element );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealNiagaraTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Niagara" );

    GUCEF_TESTFW_TESTCASE( "Niagara value: a constant and a random range become a constant and a random-between curve" )
    try
    {
        const V constant = V::Scalar( 3.0f );
        ASSERT_TRUE( constant.known && constant.IsConstantOverTime() && !constant.IsRandom() );
        ASSERT_TRUE( Near( constant.ToCurve( 0 ).GetAverage(), 3.0f ) );

        const Float32 low[ 1 ] = { 1.0f };
        const Float32 high[ 1 ] = { 2.0f };
        const V range = V::Random( 1, low, high );
        ASSERT_TRUE( range.IsRandom() && range.IsConstantOverTime() );
        const ASSETCONVERTER::CAssetParticleCurve curve = range.ToCurve( 0 );
        ASSERT_TRUE( Near( curve.GetMaximum(), 2.0f ) && Near( curve.GetAverage(), 1.5f ) );

        // a range times a constant scales both ends; a sum of ranges adds the ends
        const V doubled = V::Combine( range, V::Scalar( 2.0f ), V::OPERATION_MULTIPLY );
        ASSERT_TRUE( Near( doubled.GetLow( 0, 0 ), 2.0f ) && Near( doubled.GetHigh( 0, 0 ), 4.0f ) );
        const V sum = V::Combine( range, range, V::OPERATION_ADD );
        ASSERT_TRUE( Near( sum.GetLow( 0, 0 ), 2.0f ) && Near( sum.GetHigh( 0, 0 ), 4.0f ) );

        // an unknown operand makes the result unknown
        ASSERT_FALSE( V::Combine( range, V::Unknown( "test" ), V::OPERATION_ADD ).known );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara value: the particle age ramp and a curve sampled by it become a curve over the lifetime" )
    try
    {
        const V age = V::Ramp( V::DOMAIN_PARTICLE_AGE );
        ASSERT_FALSE( age.IsConstantOverTime() );
        const V scaled = V::Combine( age, V::Scalar( 10.0f ), V::OPERATION_MULTIPLY );
        const ASSETCONVERTER::CAssetParticleCurve overLife = scaled.ToCurve( 0 );
        ASSERT_TRUE( Near( overLife.GetAverageAt( 0.0f ), 0.0f, 0.05f ) && Near( overLife.GetAverageAt( 0.5f ), 5.0f, 0.05f ) && Near( overLife.GetAverageAt( 1.0f ), 10.0f, 0.05f ) );

        // a falling table (a curve data interface) sampled at the age
        GUCEF::vector< Float32 > table;
        table.push_back( 4.0f );
        table.push_back( 2.0f );
        table.push_back( 0.0f );
        const V falling = V::Curve( 1, table, 0.0f, 1.0f );
        ASSERT_TRUE( falling.isCurve );
        const ASSETCONVERTER::CAssetParticleCurve sampled = falling.SampleCurve( age ).ToCurve( 0 );
        ASSERT_TRUE( Near( sampled.GetAverageAt( 0.0f ), 4.0f, 0.05f ) && Near( sampled.GetAverageAt( 0.25f ), 3.0f, 0.05f ) && Near( sampled.GetAverageAt( 1.0f ), 0.0f, 0.05f ) );

        // a linear curve needs no more than its two end keys
        ASSERT_TRUE( sampled.curveMax.size() <= 3 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara value: colours become a colour, random colours or a gradient" )
    try
    {
        const Float32 red[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.5f };
        const Float32 blue[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
        const V colour = V::Constant( 4, red );
        ASSETCONVERTER::CAssetParticleGradient gradient = colour.ToGradient();
        Float32 rgba[ 4 ] = { 0, 0, 0, 0 };
        gradient.GetAverageAt( 0.5f, rgba );
        ASSERT_TRUE( Near( rgba[ 0 ], 1.0f ) && Near( rgba[ 2 ], 0.0f ) && Near( rgba[ 3 ], 0.5f ) );

        // a colour over the age, from red to blue
        const V fade = V::Lerp( V::Constant( 4, red ), V::Constant( 4, blue ), V::Ramp( V::DOMAIN_PARTICLE_AGE ) );
        gradient = fade.ToGradient();
        gradient.GetAverageAt( 1.0f, rgba );
        ASSERT_TRUE( Near( rgba[ 0 ], 0.0f, 0.05f ) && Near( rgba[ 2 ], 1.0f, 0.05f ) && Near( rgba[ 3 ], 1.0f, 0.05f ) );
        gradient.GetAverageAt( 0.0f, rgba );
        ASSERT_TRUE( Near( rgba[ 0 ], 1.0f, 0.05f ) && Near( rgba[ 3 ], 0.5f, 0.05f ) );

        // three components: alpha is 1
        const V rgb = V::Constant( 3, blue );
        rgb.ToGradient().GetAverageAt( 0.0f, rgba );
        ASSERT_TRUE( Near( rgba[ 2 ], 1.0f ) && Near( rgba[ 3 ], 1.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara parameter store: floats, vectors, booleans and enumerations by name, without case" )
    try
    {
        CORE::CDataNode store( "InstanceParamStore" );
        CORE::CDataNode sorted( "SortedParameterOffsets" );
        AddParameter( sorted, "User.Size", "NiagaraFloat", 0 );
        AddParameter( sorted, "User.Tint", "LinearColor", 4 );
        AddParameter( sorted, "User.Enabled", "NiagaraBool", 20 );
        AddParameter( sorted, "User.Mode", "ENiagaraExecutionState", 24 );
        store.AddChild( sorted );
        CORE::CDataNode data( "ParameterData" );
        const Float32 size = 2.5f;
        const Float32 tint[ 4 ] = { 0.25f, 0.5f, 0.75f, 1.0f };
        const Int32 enabled = 1;
        const Int32 mode = 3;
        AddBytes( data, &size );
        for ( UInt32 c=0; c<4; ++c )
            AddBytes( data, &tint[ c ] );
        AddBytes( data, &enabled );
        AddBytes( data, &mode );
        store.AddChild( data );

        CUnrealNiagaraParameterStore parameters;
        ASSERT_TRUE( parameters.Read( store ) );
        ASSERT_TRUE( 4 == parameters.GetParameters().size() );
        Float32 values[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( parameters.GetFloats( "User.Size", 1, values ) && Near( values[ 0 ], 2.5f ) );
        ASSERT_TRUE( parameters.GetFloats( "user.tint", 4, values ) && Near( values[ 0 ], 0.25f ) && Near( values[ 3 ], 1.0f ) );
        ASSERT_TRUE( parameters.GetFloats( "User.Enabled", 1, values ) && Near( values[ 0 ], 1.0f ) );
        ASSERT_TRUE( parameters.GetFloats( "User.Mode", 1, values ) && Near( values[ 0 ], 3.0f ) );
        ASSERT_FALSE( parameters.GetFloats( "User.Missing", 1, values ) );

        // a store without parameters is not read
        CUnrealNiagaraParameterStore empty;
        ASSERT_FALSE( empty.Read( CORE::CDataNode( "InstanceParamStore" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: the colour and the opacity of a particle material evaluate over the quad" )
        try
        {
            // emissive = Tint * particle colour; opacity = saturate( 1 - distance( uv, (0.5, 0.5) ) * 2 )
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& graph = material.graph;
            TGraphNode& tint = AddNode( graph, 1, "VectorParameter" );
            SetProperty( tint, "ParameterName", "Tint" );
            AddNode( graph, 2, "ParticleColor" );
            TGraphNode& emissive = AddNode( graph, 3, "Multiply" );
            Connect( graph, &emissive, "A", 1 );
            Connect( graph, &emissive, "B", 2 );
            AddNode( graph, 4, "TextureCoordinate" );
            TGraphNode& centre = AddNode( graph, 5, "Constant2Vector" );
            SetProperty( centre, "R", "0.5" );
            SetProperty( centre, "G", "0.5" );
            TGraphNode& distance = AddNode( graph, 6, "Distance" );
            Connect( graph, &distance, "A", 4 );
            Connect( graph, &distance, "B", 5 );
            TGraphNode& doubled = AddNode( graph, 7, "Multiply" );
            Connect( graph, &doubled, "A", 6 );
            SetProperty( doubled, "ConstB", "2" );
            TGraphNode& inverted = AddNode( graph, 8, "OneMinus" );
            Connect( graph, &inverted, "Input", 7 );
            TGraphNode& opacity = AddNode( graph, 9, "Saturate" );
            Connect( graph, &opacity, "Input", 8 );
            Connect( graph, GUCEF_NULL, "EmissiveColor", 3 );
            Connect( graph, GUCEF_NULL, "Opacity", 9 );
            const CUnrealResolvedMaterial::SColour colour = { 2.0, 1.0, 0.5, 1.0 };
            material.colours[ "Tint" ] = colour;

            CNoTextures textures;
            CUnrealMaterialGraphEvaluator evaluator( material, textures );
            const Float32 particle[ 4 ] = { 0.5f, 1.0f, 1.0f, 1.0f };
            evaluator.SetParticleColour( particle );
            ASSERT_TRUE( evaluator.HasOutput( "EmissiveColor" ) && evaluator.HasOutput( "Opacity" ) && !evaluator.HasOutput( "BaseColor" ) );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) );
            ASSERT_TRUE( Near( value.Get( 0 ), 1.0f ) && Near( value.Get( 1 ), 1.0f ) && Near( value.Get( 2 ), 0.5f ) );
            ASSERT_TRUE( evaluator.Evaluate( "Opacity", 0.5f, 0.5f, value ) && Near( value.Get( 0 ), 1.0f ) );
            ASSERT_TRUE( evaluator.Evaluate( "Opacity", 0.5f, 0.25f, value ) && Near( value.Get( 0 ), 0.5f ) );
            ASSERT_TRUE( evaluator.Evaluate( "Opacity", 0.0f, 0.0f, value ) && Near( value.Get( 0 ), 0.0f ) );
            ASSERT_TRUE( evaluator.GetUnsupported().empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a colour default is read by member, and an unknown expression stops the evaluation" )
        try
        {
            // a vector parameter that the material does not set: its default, a FLinearColor as the property reader stores it
            CUnrealResolvedMaterial material;
            TGraphNode& tint = AddNode( material.graph, 1, "VectorParameter" );
            SetProperty( tint, "ParameterName", "Unset" );
            CORE::CDataNode* defaults = tint.properties.AddChild( "DefaultValue" );
            defaults->SetAttribute( "r", "0.25" );
            defaults->SetAttribute( "g", "0.5" );
            defaults->SetAttribute( "b", "0.75" );
            defaults->SetAttribute( "a", "1" );
            Connect( material.graph, GUCEF_NULL, "EmissiveColor", 1 );
            AddNode( material.graph, 2, "SceneTexture" );
            Connect( material.graph, GUCEF_NULL, "Opacity", 2 );

            CNoTextures textures;
            CUnrealMaterialGraphEvaluator evaluator( material, textures );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) );
            ASSERT_TRUE( Near( value.Get( 0 ), 0.25f ) && Near( value.Get( 1 ), 0.5f ) && Near( value.Get( 2 ), 0.75f ) );
            ASSERT_FALSE( evaluator.Evaluate( "Opacity", 0.5f, 0.5f, value ) );
            ASSERT_FALSE( evaluator.GetUnsupported().empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a flipbook sample reads the frame of the sheet being evaluated, the texture coordinate is within the frame" )
        try
        {
            CUnrealResolvedMaterial material;
            TGraphNode& flipbook = AddNode( material.graph, 1, "TextureSampleParameterSubUV" );
            CORE::CDataNode* texture = flipbook.properties.AddChild( "Texture" );
            texture->SetAttribute( "path", "/Game/Fx/T_Sheet.T_Sheet" );
            Connect( material.graph, GUCEF_NULL, "EmissiveColor", 1 );
            AddNode( material.graph, 2, "TextureCoordinate" );
            Connect( material.graph, GUCEF_NULL, "Opacity", 2 );

            CCoordinateTexture textures;
            CUnrealMaterialGraphEvaluator evaluator( material, textures );
            evaluator.SetSheet( 2, 2 );
            CUnrealMaterialGraphEvaluator::SValue value;
            // (0.75, 0.25) of the sheet: the centre of the frame in column 1, row 0
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.75f, 0.25f, value ) );
            ASSERT_TRUE( Near( value.Get( 0 ), 0.75f ) && Near( value.Get( 1 ), 0.25f ) );
            ASSERT_TRUE( evaluator.Evaluate( "Opacity", 0.75f, 0.25f, value ) && Near( value.Get( 0 ), 0.5f ) && Near( value.Get( 1 ), 0.5f ) );
            ASSERT_TRUE( evaluator.UsesSheet() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: the engine flipbook function samples the frame of its phase" )
        try
        {
            CUnrealResolvedMaterial material;
            TGraphNode& call = AddNode( material.graph, 1, "MaterialFunctionCall" );
            call.properties.AddChild( "MaterialFunction" )->SetAttribute( "path", "/Engine/Functions/Engine_MaterialFunctions02/Texturing/FlipBook.FlipBook" );
            call.properties.AddChild( "FunctionOutputs" )->AddChild( "Item" )->AddChild( "Output" )->AddChild( "OutputName" )->SetValue( "RGB" );
            TGraphNode& texture = AddNode( material.graph, 2, "TextureObject" );
            texture.properties.AddChild( "Texture" )->SetAttribute( "path", "/Game/Fx/T_Sheet.T_Sheet" );
            TGraphNode& phase = AddNode( material.graph, 3, "Constant" );
            SetProperty( phase, "R", "0.6" );
            TGraphNode& rows = AddNode( material.graph, 4, "Constant" );
            SetProperty( rows, "R", "2" );
            TGraphNode& columns = AddNode( material.graph, 5, "Constant" );
            SetProperty( columns, "R", "2" );
            // the inputs of a call are named by inputName, as the graph reader fills it
            static const char* const inputs[] = { "Texture", "Animation Phase (0-1)", "Number of Rows", "Number of Columns" };
            for ( Int32 i=0; i<4; ++i )
            {
                Connect( material.graph, &call, inputs[ i ], i + 2 );
                call.inputs[ inputs[ i ] ].inputName = inputs[ i ];
            }
            Connect( material.graph, GUCEF_NULL, "EmissiveColor", 1 );

            CCoordinateTexture textures;
            CUnrealMaterialGraphEvaluator evaluator( material, textures );
            CUnrealMaterialGraphEvaluator::SValue value;
            // phase 0.6 of 4 frames: frame 2, column 0 and row 1; the centre of the quad is (0.25, 0.75) of the texture
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) );
            ASSERT_TRUE( 3 == value.count && Near( value.Get( 0 ), 0.25f ) && Near( value.Get( 1 ), 0.75f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara reader: a parameter override gives the value of an engine parameter until it is cleared" )
        try
        {
            CUnrealNiagaraEmitterReader reader;
            ASSERT_FALSE( reader.GetParameter( "Engine.System.Age" ).known );
            reader.SetParameterOverride( "Engine.System.Age", CUnrealNiagaraValue::Scalar( 2.5f ) );
            const CUnrealNiagaraValue value = reader.GetParameter( "Engine.System.Age" );
            ASSERT_TRUE( value.known && Near( value.GetAverage( 0 ), 2.5f ) );
            reader.ClearParameterOverrides();
            ASSERT_FALSE( reader.GetParameter( "Engine.System.Age" ).known );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara time curve: a curve sampled at the system age minus an offset becomes a linear curve over seconds" )
        try
        {
            AUDIO::TAudioFxCurve curve;
            bool settled = false;
            ASSERT_TRUE( CUnrealNiagaraSystemConverter::SampleOverSystemAge( &FadeInFunction, GUCEF_NULL, 4.0f, 1000.0f, curve, settled ) );
            ASSERT_TRUE( settled );
            ASSERT_TRUE( 3 == curve.GetKeyCount() );
            ASSERT_TRUE( Near( curve.GetKey( 0 ).time, 0.0f ) && Near( curve.GetKey( 0 ).value, 0.8f ) );
            ASSERT_TRUE( Near( curve.GetKey( 1 ).time, 1.0f ) && Near( curve.GetKey( 1 ).value, 0.8f ) );
            ASSERT_TRUE( Near( curve.GetKey( 2 ).time, 2.0f ) && Near( curve.GetKey( 2 ).value, 0.0f ) );
            ASSERT_TRUE( Near( curve.Evaluate( 1.5f ), 0.4f ) );
            ASSERT_TRUE( Near( curve.Evaluate( 0.5f ), 0.8f ) );
            ASSERT_TRUE( Near( curve.Evaluate( 3.5f ), 0.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara time curve: the horizon doubles while the value still changes" )
        try
        {
            AUDIO::TAudioFxCurve curve;
            bool settled = false;
            ASSERT_TRUE( CUnrealNiagaraSystemConverter::SampleOverSystemAge( &LinearDownFunction, GUCEF_NULL, 2.0f, 1000.0f, curve, settled ) );
            ASSERT_TRUE( settled );
            ASSERT_TRUE( 2 == curve.GetKeyCount() );
            ASSERT_TRUE( Near( curve.GetKey( 1 ).time, 5.0f ) && Near( curve.GetKey( 1 ).value, 0.0f ) );
            ASSERT_TRUE( Near( curve.Evaluate( 2.5f ), 0.5f ) );

            AUDIO::TAudioFxCurve limited;
            ASSERT_TRUE( CUnrealNiagaraSystemConverter::SampleOverSystemAge( &LinearDownFunction, GUCEF_NULL, 2.0f, 3.0f, limited, settled ) );
            ASSERT_FALSE( settled );
            ASSERT_TRUE( limited.GetKeyCount() >= 2 );
            ASSERT_TRUE( limited.GetKey( limited.GetKeyCount() - 1 ).time <= 3.0f + 1.0e-4f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara time curve: the volume after a stop from a fade value" )
        try
        {
            GUCEF::vector< Float32 > times;
            times.push_back( 0.0f );
            times.push_back( 1.0f );
            AUDIO::TAudioFxCurve curve;
            bool separable = false;
            ASSERT_TRUE( CUnrealNiagaraSystemConverter::SampleAfterStop( &HalfFadeFunction, GUCEF_NULL, times, 0.3f, curve, separable ) );
            ASSERT_TRUE( separable );
            ASSERT_TRUE( 2 == curve.GetKeyCount() );
            ASSERT_TRUE( Near( curve.GetKey( 0 ).time, 0.0f ) && Near( curve.GetKey( 0 ).value, 1.0f ) );
            ASSERT_TRUE( Near( curve.GetKey( 1 ).time, 0.3f ) && Near( curve.GetKey( 1 ).value, 0.0f ) );
            ASSERT_TRUE( Near( curve.Evaluate( 0.15f ), 0.5f ) );

            GUCEF::vector< Float32 > ages;
            ages.push_back( 0.0f );
            ages.push_back( 2.0f );
            AUDIO::TAudioFxCurve dependent;
            ASSERT_TRUE( CUnrealNiagaraSystemConverter::SampleAfterStop( &AgeDependentFadeFunction, GUCEF_NULL, ages, 0.3f, dependent, separable ) );
            ASSERT_FALSE( separable );
            ASSERT_TRUE( dependent.GetKeyCount() >= 2 );
            ASSERT_TRUE( Near( dependent.GetKey( dependent.GetKeyCount() - 1 ).time, 0.3f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara deactivation fade: recognised from what its script reads and writes" )
        try
        {
            static const char* const reads[] = { "Engine.Owner.ExecutionState|ENiagaraExecutionState", "Engine.Time|NiagaraFloat", "Module.Seconds|NiagaraFloat",
                                                 "Module.State|ENiagaraExecutionState", "Particles.StopTime|NiagaraFloat" };
            static const char* const writes[] = { "DataInstance.Alive|NiagaraBool", "Output.Module.Ramp|NiagaraFloat", "Particles.StopTime|NiagaraFloat" };
            CORE::CString output, duration;
            ASSERT_TRUE( CUnrealNiagaraSystemConverter::RecogniseDeactivationFade( Strings( reads, 5 ), Strings( writes, 3 ), output, duration ) );
            ASSERT_TRUE( "Ramp" == output && "Seconds" == duration );

            // no read of the state the owner asks for
            static const char* const noState[] = { "Engine.Time|NiagaraFloat", "Module.Seconds|NiagaraFloat", "Particles.StopTime|NiagaraFloat" };
            ASSERT_FALSE( CUnrealNiagaraSystemConverter::RecogniseDeactivationFade( Strings( noState, 3 ), Strings( writes, 3 ), output, duration ) );

            // two float outputs
            static const char* const twoOutputs[] = { "DataInstance.Alive|NiagaraBool", "Output.Module.Ramp|NiagaraFloat", "Output.Module.Other|NiagaraFloat" };
            ASSERT_FALSE( CUnrealNiagaraSystemConverter::RecogniseDeactivationFade( Strings( reads, 5 ), Strings( twoOutputs, 3 ), output, duration ) );

            // no write of the liveness of the particle
            static const char* const noAlive[] = { "Output.Module.Ramp|NiagaraFloat", "Particles.StopTime|NiagaraFloat" };
            ASSERT_FALSE( CUnrealNiagaraSystemConverter::RecogniseDeactivationFade( Strings( reads, 5 ), Strings( noAlive, 2 ), output, duration ) );

            // two float inputs
            static const char* const twoInputs[] = { "Engine.Owner.ExecutionState|ENiagaraExecutionState", "Engine.Time|NiagaraFloat", "Module.Seconds|NiagaraFloat",
                                                     "Module.Extra|NiagaraFloat" };
            ASSERT_FALSE( CUnrealNiagaraSystemConverter::RecogniseDeactivationFade( Strings( twoInputs, 4 ), Strings( writes, 3 ), output, duration ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material outputs: the outputs held by the editor-only data export (UE 5.1 and later) are part of the graph" )
        try
        {
            // the export named by the EditorOnlyData property, and the export found by its class and outer
            for ( UInt32 form=0; form<2; ++form )
            {
                GUCEF::vector< UInt8 > bytes;
                BuildEditorOnlyMaterialPackage( true, 1 == form, false, bytes );
                ASSERT_TRUE( WriteWorkFile( "material/M_Test.uasset", bytes ) );
                CUnrealObjectPathResolver resolver;
                CUnrealResolvedMaterial material;
                ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "material/M_Test.uasset" ), resolver, material ) );
                ASSERT_TRUE( "BLEND_Additive" == material.blendMode );
                CNoTextures textures;
                CUnrealMaterialGraphEvaluator evaluator( material, textures );
                ASSERT_TRUE( evaluator.HasOutput( "EmissiveColor" ) );
                CUnrealMaterialGraphEvaluator::SValue value;
                ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) );
                ASSERT_TRUE( Near( value.Get( 0 ), 2.0f ) && Near( value.Get( 1 ), 1.0f ) && Near( value.Get( 2 ), 0.5f ) );
            }

            // no editor-only export and no output: no output
            GUCEF::vector< UInt8 > bare;
            BuildEditorOnlyMaterialPackage( false, false, false, bare );
            ASSERT_TRUE( WriteWorkFile( "material/M_Bare.uasset", bare ) );
            CUnrealObjectPathResolver resolver;
            CUnrealResolvedMaterial bareMaterial;
            ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "material/M_Bare.uasset" ), resolver, bareMaterial ) );
            CNoTextures textures;
            CUnrealMaterialGraphEvaluator bareEvaluator( bareMaterial, textures );
            ASSERT_FALSE( bareEvaluator.HasOutput( "EmissiveColor" ) );

            // the layout before UE 5.1: the output on the material itself
            GUCEF::vector< UInt8 > old;
            BuildEditorOnlyMaterialPackage( false, false, true, old );
            ASSERT_TRUE( WriteWorkFile( "material/M_Old.uasset", old ) );
            CUnrealResolvedMaterial oldMaterial;
            ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "material/M_Old.uasset" ), resolver, oldMaterial ) );
            CUnrealMaterialGraphEvaluator oldEvaluator( oldMaterial, textures );
            CUnrealMaterialGraphEvaluator::SValue oldValue;
            ASSERT_TRUE( oldEvaluator.HasOutput( "EmissiveColor" ) && oldEvaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, oldValue ) );
            ASSERT_TRUE( Near( oldValue.Get( 0 ), 2.0f ) && Near( oldValue.Get( 2 ), 0.5f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal materials: the domain and the decal blend mode of the material become the domain, the blend and the affected properties" )
        try
        {
            class SCase { public: const char* mode; CAssetMaterial::EDecalBlend blend; UInt32 affects; };
            const UInt32 base = CAssetDecal::AFFECTS_BASECOLOUR, normal = CAssetDecal::AFFECTS_NORMAL, roughness = CAssetDecal::AFFECTS_ROUGHNESS;
            const UInt32 all = 63;
            const SCase cases[] = {
                { GUCEF_NULL, CAssetMaterial::DECALBLEND_TRANSLUCENT, all },
                { "DBM_Translucent", CAssetMaterial::DECALBLEND_TRANSLUCENT, all },
                { "DBM_DBuffer_ColorNormalRoughness", CAssetMaterial::DECALBLEND_TRANSLUCENT, base | normal | roughness },
                { "DBM_DBuffer_Color", CAssetMaterial::DECALBLEND_TRANSLUCENT, base },
                { "DBM_DBuffer_Normal", CAssetMaterial::DECALBLEND_TRANSLUCENT, normal },
                { "DBM_DBuffer_NormalRoughness", CAssetMaterial::DECALBLEND_TRANSLUCENT, normal | roughness },
                { "DBM_Stain", CAssetMaterial::DECALBLEND_STAIN, base },
                { "DBM_Normal", CAssetMaterial::DECALBLEND_TRANSLUCENT, normal },
                { "DBM_Emissive", CAssetMaterial::DECALBLEND_EMISSIVE, CAssetDecal::AFFECTS_EMISSIVE },
                { "DBM_AlphaComposite", CAssetMaterial::DECALBLEND_ALPHACOMPOSITE, base | normal | roughness }
            };
            for ( UInt32 c=0; c<sizeof(cases)/sizeof(cases[0]); ++c )
            {
                GUCEF::vector< UInt8 > bytes;
                BuildDecalMaterialPackage( cases[ c ].mode, bytes );
                ASSERT_TRUE( WriteWorkFile( "material/M_Decal.uasset", bytes ) );
                CUnrealObjectPathResolver resolver;
                CUnrealResolvedMaterial resolved;
                ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "material/M_Decal.uasset" ), resolver, resolved ) );
                ASSERT_TRUE( "MD_DeferredDecal" == resolved.materialDomain );
                ASSERT_TRUE( ( GUCEF_NULL == cases[ c ].mode ? CORE::CString() : CORE::CString( cases[ c ].mode ) ) == resolved.decalBlendMode );

                CAssetMaterial material;
                CConversionReport report;
                CUnrealMaterialMapper::Map( resolved, "M_Decal", material, report );
                ASSERT_TRUE( CAssetMaterial::DOMAIN_DECAL == material.domain && ALPHAMODE_BLEND == material.alphaMode );
                ASSERT_TRUE( cases[ c ].blend == material.decalBlend && cases[ c ].affects == material.decalAffects );
            }

            // the opacity of the graph is the alpha of the base colour; an instance of a decal material is a decal material
            CUnrealResolvedMaterial instance;
            instance.chain.push_back( "/Game/MI_Decal" );
            instance.masterPath = "/Game/M_Decal.M_Decal";
            instance.materialDomain = "MD_DeferredDecal";
            instance.decalBlendMode = "DBM_DBuffer_Normal";
            instance.blendMode = "BLEND_Translucent";
            instance.scalars[ "Opacity" ] = 0.25;
            CAssetMaterial material;
            CConversionReport report;
            CUnrealMaterialMapper::Map( instance, "MI_Decal", material, report );
            ASSERT_TRUE( CAssetMaterial::DOMAIN_DECAL == material.domain && CAssetDecal::AFFECTS_NORMAL == material.decalAffects && Near( 0.25f, material.baseColorFactor[ 3 ] ) );

            // a surface material stays a surface material
            CUnrealResolvedMaterial surface;
            surface.blendMode = "BLEND_Opaque";
            CAssetMaterial surfaceMaterial;
            CUnrealMaterialMapper::Map( surface, "M_Surface", surfaceMaterial, report );
            ASSERT_TRUE( CAssetMaterial::DOMAIN_SURFACE == surfaceMaterial.domain );

            // a decal blend mode without a counterpart is reported
            CUnrealResolvedMaterial volumetric;
            volumetric.materialDomain = "MD_DeferredDecal";
            volumetric.decalBlendMode = "DBM_VolumetricDistanceFunction";
            CConversionReport volumetricReport;
            CAssetMaterial volumetricMaterial;
            CUnrealMaterialMapper::Map( volumetric, "M_Volume", volumetricMaterial, volumetricReport );
            UInt32 reported = 0;
            for ( size_t e=0; e<volumetricReport.GetEntries().size(); ++e )
                for ( size_t i=0; i<volumetricReport.GetEntries()[ e ].items.size(); ++i )
                    if ( volumetricReport.GetEntries()[ e ].items[ i ].message.HasSubstr( "DBM_VolumetricDistanceFunction" ) >= 0 )
                        ++reported;
            ASSERT_TRUE( 1 == reported );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a collection parameter reads the default of the collection of the pack, and 0 with a problem line when the collection is not in the pack" )
        try
        {
            GUCEF::vector< UInt8 > collectionBytes;
            BuildCollectionPackage( collectionBytes );
            ASSERT_TRUE( WriteWorkFile( "material/MPC_Test.uasset", collectionBytes ) );
            CNoTextures textures;

            // the scalar Glow = 3, then the vector Tint = (0.5, 1, 0, 1)
            for ( UInt32 form=0; form<2; ++form )
            {
                GUCEF::vector< UInt8 > bytes;
                BuildCollectionMaterialPackage( 0 == form ? "Glow" : "Tint", bytes );
                ASSERT_TRUE( WriteWorkFile( "material/M_Coll.uasset", bytes ) );
                CUnrealObjectPathResolver resolver;
                resolver.AddPackage( "/Game/Fx/MPC_Test", WorkVfsPath( "material/MPC_Test.uasset" ) );
                CUnrealResolvedMaterial material;
                ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "material/M_Coll.uasset" ), resolver, material ) );
                ASSERT_TRUE( material.problems.empty() );
                CUnrealMaterialGraphEvaluator evaluator( material, textures );
                CUnrealMaterialGraphEvaluator::SValue value;
                ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) );
                if ( 0 == form )
                    ASSERT_TRUE( Near( value.Get( 0 ), 3.0f ) );
                else
                    ASSERT_TRUE( Near( value.Get( 0 ), 0.5f ) && Near( value.Get( 1 ), 1.0f ) && Near( value.Get( 2 ), 0.0f ) );
                ASSERT_TRUE( evaluator.GetUnsupported().empty() );
            }

            // a collection outside the pack: 0 and one problem line
            GUCEF::vector< UInt8 > bytes;
            BuildCollectionMaterialPackage( "Glow", bytes );
            ASSERT_TRUE( WriteWorkFile( "material/M_Coll.uasset", bytes ) );
            CUnrealObjectPathResolver emptyResolver;
            CUnrealResolvedMaterial missing;
            ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "material/M_Coll.uasset" ), emptyResolver, missing ) );
            ASSERT_TRUE( 1 == missing.problems.size() && missing.problems[ 0 ].HasSubstr( "MPC_Test is not in the pack" ) >= 0 );
            CUnrealMaterialGraphEvaluator evaluator( missing, textures );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) && Near( value.Get( 0 ), 0.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "Niagara mapping: a velocity vortex is an orbit at the radius of the spawn shape and not an acceleration" )
        try
        {
            const Float32 up[ 3 ] = { 0.0f, 0.0f, 2.0f };
            ASSETCONVERTER::CAssetParticleSystem ring;
            ring.shape.type = ASSETCONVERTER::PARTICLESHAPE_CIRCLE;
            ring.shape.radius = 50.0f;
            CORE::CString::StringVector notes;
            CUnrealNiagaraSystemConverter::ApplyVortexVelocity( V::Scalar( 100.0f ), V::Constant( 3, up ), "NMS_VortexVelocity", ring, notes );
            ASSERT_TRUE( ring.orbitalVelocity.enabled );
            ASSERT_TRUE( Near( ring.orbitalVelocity.z.GetAverage(), 2.0f ) && Near( ring.orbitalVelocity.x.GetAverage(), 0.0f ) && Near( ring.orbitalVelocity.y.GetAverage(), 0.0f ) );
            ASSERT_TRUE( Near( ring.tangentialAcceleration.GetAverage(), 0.0f ) && Near( ring.radialAcceleration.GetAverage(), 0.0f ) );
            ASSERT_TRUE( 1 == notes.size() );

            // a point has no radius: the vortex is left out and reported
            ASSETCONVERTER::CAssetParticleSystem point;
            point.shape.type = ASSETCONVERTER::PARTICLESHAPE_POINT;
            CORE::CString::StringVector pointNotes;
            CUnrealNiagaraSystemConverter::ApplyVortexVelocity( V::Scalar( 100.0f ), V::Constant( 3, up ), "NMS_VortexVelocity", point, pointNotes );
            ASSERT_FALSE( point.orbitalVelocity.enabled );
            ASSERT_TRUE( 1 == pointNotes.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara mapping: a sprite size of 0 becomes the Niagara default of 50 centimetres with a note, a set size stays" )
        try
        {
            ASSETCONVERTER::CAssetParticleSystem empty;
            empty.name = "NE_Test";
            empty.startSize = ASSETCONVERTER::CAssetParticleCurve( 0.0f );
            CORE::CString::StringVector notes;
            CUnrealNiagaraSystemConverter::ApplySpriteSizeDefault( empty, notes );
            ASSERT_TRUE( Near( empty.startSize.GetMaximum(), 50.0f ) );
            ASSERT_TRUE( 1 == notes.size() && notes[ 0 ].HasSubstr( "NE_Test" ) >= 0 );

            ASSETCONVERTER::CAssetParticleSystem set;
            set.startSize = ASSETCONVERTER::CAssetParticleCurve( 17.5f );
            CORE::CString::StringVector setNotes;
            CUnrealNiagaraSystemConverter::ApplySpriteSizeDefault( set, setNotes );
            ASSERT_TRUE( Near( set.startSize.GetMaximum(), 17.5f ) && setNotes.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
