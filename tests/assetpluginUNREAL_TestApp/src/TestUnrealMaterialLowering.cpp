/*
 *  assetpluginUNREAL_TestApp: Tests of the lowering of material graphs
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#include "assetpluginUNREAL_CUnrealMaterialLowering.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#include "assetpluginUNREAL_CUnrealMaterialAttributes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H
#include "assetpluginUNREAL_CUnrealWindDescriptor.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALWINDDESCRIPTOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALLOWERING_H
#include "TestUnrealMaterialLowering.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALLOWERING_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALLOWERING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static const char* const PackFunctionPath = "/Game/Functions/MF_Sway.MF_Sway";

static bool
Near( Float32 a, Float32 b )
{
    return fabs( a - b ) <= 1e-4 * ( 1.0 + fabs( b ) );
}

/*-------------------------------------------------------------------------*/

/** No texture can be read: the graphs of these tests sample none */
class CNoTextures : public MATERIAL::CMaterialGraphEvaluator::CITextureSampler ,
                    public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        return false;
    }
    virtual bool Sample( const CORE::CString& objectPath, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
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
SetProperty( CUnrealMaterialGraph::SNode& node, const char* name, const CORE::CVariant& value )
{
    node.properties.AddChild( name )->SetValue( value );
}

static void
SetObjectProperty( CUnrealMaterialGraph::SNode& node, const char* name, const char* path )
{
    node.properties.AddChild( name )->SetAttribute( "path", CORE::CString( path ) );
}

static void
SetColour( CUnrealMaterialGraph::SNode& node, const char* name, Float32 r, Float32 g, Float32 b, Float32 a )
{
    CORE::CDataNode* colour = node.properties.AddChild( name );
    colour->SetAttribute( "r", r );
    colour->SetAttribute( "g", g );
    colour->SetAttribute( "b", b );
    colour->SetAttribute( "a", a );
}

static void
Connect( CUnrealMaterialGraph::SNode& node, const char* key, Int32 from, const char* inputName = "" )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    link.inputName = inputName;
    node.inputs[ key ] = link;
}

static void
MaskRgb( CUnrealMaterialGraph::SNode& node, const char* key )
{
    CUnrealMaterialGraph::SLink& link = node.inputs[ key ];
    link.masked = true;
    link.components[ 0 ] = link.components[ 1 ] = link.components[ 2 ] = true;
}

static void
SetOutput( CUnrealMaterialGraph& graph, const char* output, Int32 from )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    graph.outputs[ output ] = link;
}

static CUnrealMaterialGraph::SNode&
AddConstant3( CUnrealMaterialGraph& graph, Int32 index, Float32 x, Float32 y, Float32 z )
{
    CUnrealMaterialGraph::SNode& node = AddExpression( graph, index, "Constant3Vector" );
    SetColour( node, "Constant", x, y, z, 0.0f );
    return node;
}

static CUnrealMaterialGraph::SNode&
AddScalar( CUnrealMaterialGraph& graph, Int32 index, Float32 value )
{
    CUnrealMaterialGraph::SNode& node = AddExpression( graph, index, "Constant" );
    SetProperty( node, "R", value );
    return node;
}

/*-------------------------------------------------------------------------*/

/** Lowers the offset of the material and evaluates it on the CPU: the offset in engine axes and metres */
static bool
LowerAndEvaluate( const CUnrealResolvedMaterial& material, const MATERIAL::CMaterialGraphEvaluator::SContext& context,
                  Float32 offset[ 3 ], MATERIAL::CMaterialGraph& graph )
{
    CUnrealMaterialLowering lowering( material );
    if ( !lowering.LowerWorldPositionOffset( graph ) )
        return false;
    CNoTextures textures;
    MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
    const CUnrealMaterialLowering::TValueMap& values = lowering.GetParameterValues();
    for ( CUnrealMaterialLowering::TValueMap::const_iterator v = values.begin(); v != values.end(); ++v )
        evaluator.SetParameter( (*v).first, &(*v).second[ 0 ], (UInt32) (*v).second.size() );
    Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    UInt32 width = 0;
    if ( !evaluator.Evaluate( "worldPositionOffset", context, out, width ) || 3 != width || !evaluator.GetProblems().empty() )
        return false;
    for ( UInt32 c=0; c<3; ++c )
        offset[ c ] = out[ c ];
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
NearVector( const Float32* a, Float32 x, Float32 y, Float32 z )
{
    return Near( a[ 0 ], x ) && Near( a[ 1 ], y ) && Near( a[ 2 ], z );
}

/*-------------------------------------------------------------------------*/

static bool
HasUnsupported( const CUnrealResolvedMaterial& material, const CORE::CString& text )
{
    CUnrealMaterialLowering lowering( material );
    MATERIAL::CMaterialGraph graph;
    if ( lowering.LowerWorldPositionOffset( graph ) )
        return false;
    const CORE::CString::StringSet& unsupported = lowering.GetUnsupported();
    for ( CORE::CString::StringSet::const_iterator u = unsupported.begin(); u != unsupported.end(); ++u )
        if ( (*u).HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Every texture is the colour (u, v, 0.5, 1) at the coordinate: both evaluators read the same values */
class CUvTextures : public MATERIAL::CMaterialGraphEvaluator::CITextureSampler ,
                    public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        rgba[ 0 ] = uvw[ 0 ]; rgba[ 1 ] = dims > 1 ? uvw[ 1 ] : uvw[ 0 ]; rgba[ 2 ] = 0.5f; rgba[ 3 ] = 1.0f;
        return true;
    }
    virtual bool Sample( const CORE::CString& objectPath, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        rgba[ 0 ] = u; rgba[ 1 ] = v; rgba[ 2 ] = 0.5f; rgba[ 3 ] = 1.0f;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Lowers the whole material and compares IR output 'output' on the CPU with material input 'input' of the Unreal
 *  evaluator at the texture coordinate (u, v), component by component (the IR output has the width of the output)
 */
static bool
SameOutput( const CUnrealResolvedMaterial& material, const char* input, const char* output, Float32 u, Float32 v )
{
    CUnrealMaterialLowering lowering( material );
    MATERIAL::CMaterialGraph graph;
    if ( !lowering.Lower( graph ) )
        return false;
    CUvTextures textures;
    MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
    const CUnrealMaterialLowering::TValueMap& values = lowering.GetParameterValues();
    for ( CUnrealMaterialLowering::TValueMap::const_iterator i = values.begin(); i != values.end(); ++i )
        evaluator.SetParameter( (*i).first, &(*i).second[ 0 ], (UInt32) (*i).second.size() );
    MATERIAL::CMaterialGraphEvaluator::SContext context;
    context.uv[ 0 ][ 0 ] = u;
    context.uv[ 0 ][ 1 ] = v;
    Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    UInt32 width = 0;
    if ( !evaluator.Evaluate( output, context, out, width ) || 0 == width || !evaluator.GetProblems().empty() )
        return false;
    CUnrealMaterialGraphEvaluator unreal( material, textures );
    CUnrealMaterialGraphEvaluator::SValue expected;
    if ( !unreal.Evaluate( input, u, v, expected ) )
        return false;
    for ( UInt32 c=0; c<width; ++c )
        if ( !Near( out[ c ], expected.Get( c ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether the whole lowering fails and names 'text' */
static bool
HasUnsupportedOutput( const CUnrealResolvedMaterial& material, const CORE::CString& text )
{
    CUnrealMaterialLowering lowering( material );
    MATERIAL::CMaterialGraph graph;
    if ( lowering.Lower( graph ) )
        return false;
    const CORE::CString::StringSet& unsupported = lowering.GetUnsupported();
    for ( CORE::CString::StringSet::const_iterator u = unsupported.begin(); u != unsupported.end(); ++u )
        if ( (*u).HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** A lit opaque material with every pixel input connected: parameters, a texture, uv, Desaturation, SphereMask */
static void
MakeLitMaterial( CUnrealResolvedMaterial& material )
{
    material.name = "MI_Lit";
    material.scalars[ "Metal" ] = 0.8;
    CUnrealResolvedMaterial::SColour tint = { 0.5, 0.25, 1.0, 1.0 };
    material.colours[ "Tint" ] = tint;
    material.textures[ "BaseTex" ] = "/Game/Textures/T_Base.T_Base";
    CUnrealMaterialGraph& g = material.graph;
    CUnrealMaterialGraph::SNode& tintNode = AddExpression( g, 1, "VectorParameter" );
    SetProperty( tintNode, "ParameterName", "Tint" );
    SetColour( tintNode, "DefaultValue", 1.0f, 1.0f, 1.0f, 1.0f );
    CUnrealMaterialGraph::SNode& sample = AddExpression( g, 2, "TextureSampleParameter2D" );
    SetProperty( sample, "ParameterName", "BaseTex" );
    SetObjectProperty( sample, "Texture", "/Game/Textures/T_Default.T_Default" );
    CUnrealMaterialGraph::SNode& base = AddExpression( g, 3, "Multiply" );
    Connect( base, "A", 2 );
    MaskRgb( base, "A" );
    Connect( base, "B", 1 );
    MaskRgb( base, "B" );
    SetOutput( g, "BaseColor", 3 );
    CUnrealMaterialGraph::SNode& metal = AddExpression( g, 4, "ScalarParameter" );
    SetProperty( metal, "ParameterName", "Metal" );
    SetProperty( metal, "DefaultValue", 0.0f );
    SetOutput( g, "Metallic", 4 );
    AddScalar( g, 5, 0.35f );
    SetOutput( g, "Specular", 5 );
    AddExpression( g, 6, "TextureCoordinate" );
    CUnrealMaterialGraph::SNode& uv3 = AddExpression( g, 7, "AppendVector" );
    Connect( uv3, "A", 6 );
    Connect( uv3, "B", 5 );
    AddConstant3( g, 8, 0.5f, 0.5f, 0.35f );
    CUnrealMaterialGraph::SNode& mask = AddExpression( g, 9, "SphereMask" );
    Connect( mask, "A", 7 );
    Connect( mask, "B", 8 );
    SetProperty( mask, "AttenuationRadius", 0.8f );
    SetProperty( mask, "HardnessPercent", 40.0f );
    SetOutput( g, "Roughness", 9 );
    CUnrealMaterialGraph::SNode& grey = AddExpression( g, 10, "Desaturation" );
    Connect( grey, "Input", 3 );
    AddScalar( g, 11, 0.6f );
    Connect( grey, "Fraction", 11 );
    SetOutput( g, "EmissiveColor", 10 );
    AddConstant3( g, 12, 0.0f, 0.6f, 0.8f );
    SetOutput( g, "Normal", 12 );
    AddScalar( g, 13, 0.7f );
    SetOutput( g, "AmbientOcclusion", 13 );
    // pixel inputs the opaque defaultLit model does not use: not lowered
    SetOutput( g, "Opacity", 13 );
    SetOutput( g, "OpacityMask", 13 );
}

/*-------------------------------------------------------------------------*/

/** A package with the Texture2D /Game/Textures/T_Tex: a raw BGRA8 source of 2 x 2 texels and the given AddressX / AddressY */
static void
BuildAddressTexturePackage( const char* addressX, const char* addressY, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1018 );
    writer.packageName = "/Game/Textures/T_Tex";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Texture2D" );
    GUCEF::vector< UInt8 > raw( 16 );
    for ( size_t i=0; i<raw.size(); ++i )
        raw[ i ] = (UInt8) ( 40 + i * 9 );
    const UInt32 payload = writer.AddPayload( raw, true );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Source", StructType( "TextureSource" ) );
    {
        CTestPropertyWriter::SOpen a = p.Begin( "SizeX", CTestType( "IntProperty" ) ); body.I32( 2 ); p.End( a );
        a = p.Begin( "SizeY", CTestType( "IntProperty" ) ); body.I32( 2 ); p.End( a );
        a = p.Begin( "NumSlices", CTestType( "IntProperty" ) ); body.I32( 1 ); p.End( a );
        a = p.Begin( "NumMips", CTestType( "IntProperty" ) ); body.I32( 1 ); p.End( a );
        a = p.Begin( "CompressionFormat", CTestType( "ByteProperty", CTestType( "ETextureSourceCompressionFormat" ) ) ); writer.names.WriteName( body, "TSCF_None" ); p.End( a );
        a = p.Begin( "Format", CTestType( "ByteProperty", CTestType( "ETextureSourceFormat" ) ) ); writer.names.WriteName( body, "TSF_BGRA8" ); p.End( a );
        p.None();
    }
    p.End( o );
    o = p.Begin( "AddressX", CTestType( "ByteProperty", CTestType( "TextureAddress" ) ) ); writer.names.WriteName( body, addressX ); p.End( o );
    o = p.Begin( "AddressY", CTestType( "ByteProperty", CTestType( "TextureAddress" ) ) ); writer.names.WriteName( body, addressY ); p.End( o );
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();
    body.Bool32( false );
    body.U8( 0 ); body.U8( 0 );
    writer.WriteEditorBulkData( body, payload );
    body.Zero( 8 );
    writer.AddExport( -2, 0, "T_Tex", body, scriptEnd );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A ColorMaterialInput of a material that links to the export 'exportIndex' (output 0) */
static void
WriteMaterialInput( CTestPackageWriter& writer, CTestPropertyWriter& m, CTestByteWriter& material, const char* input, Int32 exportIndex )
{
    CTestPropertyWriter::SOpen link = m.Begin( input, StructType( "ColorMaterialInput" ), false, 0, true );
    material.I32( exportIndex + 1 ); material.I32( 0 ); writer.names.WriteName( material, "None" );
    for ( UInt32 i=0; i<5; ++i ) material.I32( 0 );
    material.U32( 0 ); material.U8( 0 ); material.U8( 0 ); material.U8( 0 ); material.U8( 255 );
    m.End( link );
}

/**
 *  The package of the material /Game/Materials/M_Tex: export 0 the Material, export 1 the TextureSampleParameter2D "TexParam"
 *  (the sampler of the texture asset) on the emissive colour, export 2 a TextureSample with SamplerSource 'samplerSource' on
 *  the base colour; both sample /Game/Textures/T_Tex
 */
static void
BuildTextureMaterialPackage( const char* samplerSource, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Materials/M_Tex";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Material" );
    const Int32 parameterClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionTextureSampleParameter2D" );
    const Int32 sampleClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionTextureSample" );
    const Int32 texturePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Textures/T_Tex" );
    const Int32 textureObject = writer.AddImport( "/Script/Engine", "Texture2D", texturePackage, "T_Tex" );

    CTestByteWriter material;
    writer.BeginBody( material );
    CTestPropertyWriter m( material, writer.names, writer.ue4, writer.ue5 );
    WriteMaterialInput( writer, m, material, "EmissiveColor", 1 );
    WriteMaterialInput( writer, m, material, "BaseColor", 2 );
    m.None();
    const Int32 materialExport = writer.AddExport( materialClass, 0, "M_Tex", material );

    CTestByteWriter parameter;
    writer.BeginBody( parameter );
    CTestPropertyWriter p( parameter, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "ParameterName", CTestType( "NameProperty" ) );
    writer.names.WriteName( parameter, "TexParam" );
    p.End( o );
    o = p.Begin( "Texture", CTestType( "ObjectProperty" ) );
    parameter.I32( textureObject );
    p.End( o );
    p.None();
    writer.AddExport( parameterClass, materialExport, "MaterialExpressionTextureSampleParameter2D_0", parameter );

    CTestByteWriter sample;
    writer.BeginBody( sample );
    CTestPropertyWriter q( sample, writer.names, writer.ue4, writer.ue5 );
    o = q.Begin( "Texture", CTestType( "ObjectProperty" ) );
    sample.I32( textureObject );
    q.End( o );
    o = q.Begin( "SamplerSource", CTestType( "ByteProperty", CTestType( "ESamplerSourceMode" ) ) );
    writer.names.WriteName( sample, samplerSource );
    q.End( o );
    q.None();
    writer.AddExport( sampleClass, materialExport, "MaterialExpressionTextureSample_0", sample );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of the material layer function /Game/Layers/ML_Flat in the layout of UE5 version 1017: export 0 the
 *  MaterialFunctionMaterialLayer, export 1 a Constant 0.25, export 2 the MaterialLayerOutput whose A (an expression input
 *  flagged as natively serialised) takes the constant
 */
static void
BuildLayerFunctionPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1017 );
    writer.packageName = "/Game/Layers/ML_Flat";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 functionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialFunctionMaterialLayer" );
    const Int32 constantClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionConstant" );
    const Int32 outputClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionMaterialLayerOutput" );

    CTestByteWriter function;
    writer.BeginBody( function );
    CTestPropertyWriter f( function, writer.names, writer.ue4, writer.ue5 );
    f.None();
    const Int32 functionExport = writer.AddExport( functionClass, 0, "ML_Flat", function );

    CTestByteWriter constant;
    writer.BeginBody( constant );
    CTestPropertyWriter c( constant, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = c.Begin( "R", CTestType( "FloatProperty" ) );
    constant.F32( 0.25f );
    c.End( o );
    c.None();
    writer.AddExport( constantClass, functionExport, "MaterialExpressionConstant_0", constant );

    CTestByteWriter output;
    writer.BeginBody( output );
    CTestPropertyWriter q( output, writer.names, writer.ue4, writer.ue5 );
    o = q.Begin( "A", StructType( "ExpressionInput" ), false, 0, true );
    output.I32( 2 ); output.I32( 0 ); writer.names.WriteName( output, "None" );
    for ( UInt32 i=0; i<5; ++i ) output.I32( 0 );
    q.End( o );
    q.None();
    writer.AddExport( outputClass, functionExport, "MaterialExpressionMaterialLayerOutput_0", output );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of the instance /Game/Materials/MI_Tex of M_Tex whose base property overrides store BlendMode BLEND_Masked
 *  without its bOverride_BlendMode flag and set bOverride_TwoSided without a TwoSided value (the default, false, is not stored)
 *  plus bOverride_OpacityMaskClipValue with the value 0.6
 */
static void
BuildOverrideInstancePackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Materials/MI_Tex";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 instanceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialInstanceConstant" );
    const Int32 parentPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Materials/M_Tex" );
    const Int32 parent = writer.AddImport( "/Script/Engine", "Material", parentPackage, "M_Tex" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Parent", CTestType( "ObjectProperty" ) );
    body.I32( parent );
    p.End( o );
    o = p.Begin( "BasePropertyOverrides", StructType( "MaterialInstanceBasePropertyOverrides" ) );
    {
        CTestPropertyWriter::SOpen a = p.Begin( "bOverride_TwoSided", CTestType( "BoolProperty" ), true ); p.End( a );
        a = p.Begin( "bOverride_OpacityMaskClipValue", CTestType( "BoolProperty" ), true ); p.End( a );
        a = p.Begin( "BlendMode", CTestType( "ByteProperty", CTestType( "EBlendMode" ) ) ); writer.names.WriteName( body, "BLEND_Masked" ); p.End( a );
        a = p.Begin( "OpacityMaskClipValue", CTestType( "FloatProperty" ) ); body.F32( 0.6f ); p.End( a );
        p.None();
    }
    p.End( o );
    p.None();
    writer.AddExport( instanceClass, 0, "MI_Tex", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The texture index of the binding of the graph texture 'name' of the material; -1 without one */
static Int32
BoundTexture( const CAssetMaterial& material, const CORE::CString& name )
{
    const CORE::CDataNode* extension = material.extensions.FindChild( "GUCEF_material_graph" );
    const CORE::CDataNode* bindings = GUCEF_NULL != extension ? extension->FindChild( "textureBindings" ) : GUCEF_NULL;
    for ( const CORE::CDataNode* b = GUCEF_NULL != bindings ? bindings->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != b; b = b->GetNext() )
        if ( b->GetAttributeValueOrChildValueByName( "name" ).AsString() == name )
            return b->GetAttributeValueOrChildValueByName( "texture" ).AsInt32( -1 );
    return -1;
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealMaterialLoweringTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.MaterialLowering" );

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: sin( time ) * (0,0,10) cm is an offset of 0.1 m up in the engine at t = 0.25 s" )
    try
    {
        CUnrealResolvedMaterial material;
        material.name = "M_Sway";
        CUnrealMaterialGraph& g = material.graph;
        AddExpression( g, 1, "Time" );
        Connect( AddExpression( g, 2, "Sine" ), "Input", 1 );
        AddConstant3( g, 3, 0.0f, 0.0f, 10.0f );
        CUnrealMaterialGraph::SNode& mul = AddExpression( g, 4, "Multiply" );
        Connect( mul, "A", 2 );
        Connect( mul, "B", 3 );
        SetOutput( g, "WorldPositionOffset", 4 );

        CUnrealMaterialLowering lowering( material );
        ASSERT_TRUE( lowering.HasWorldPositionOffset() );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        context.gameTime = 0.25f;
        context.time = 0.0f;
        Float32 offset[ 3 ];
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LowerAndEvaluate( material, context, offset, graph ) );
        ASSERT_TRUE( NearVector( offset, 0.0f, 0.1f, 0.0f ) );
        ASSERT_TRUE( 100.0f == graph.unitsPerMetre && "unreal" == graph.source && 1 == graph.outputs.size() );
        ASSERT_TRUE( !graph.HasIdentityAxes() );

        // the graph survives a serialisation round trip
        CORE::CDataNode document;
        ASSERT_TRUE( graph.Serialize( document ) );
        MATERIAL::CMaterialGraph copy;
        ASSERT_TRUE( copy.Deserialize( document ) );
        CNoTextures textures;
        MATERIAL::CMaterialGraphEvaluator evaluator( copy, textures );
        Float32 out[ 4 ];
        UInt32 width = 0;
        ASSERT_TRUE( evaluator.Evaluate( "worldPositionOffset", context, out, width ) && NearVector( out, 0.0f, 0.1f, 0.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the world position is read in Unreal axes and centimetres and the offset goes back to the engine" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        AddExpression( g, 1, "WorldPosition" );
        AddScalar( g, 2, 0.5f );
        CUnrealMaterialGraph::SNode& half = AddExpression( g, 3, "Multiply" );
        Connect( half, "A", 1 );
        Connect( half, "B", 2 );
        SetOutput( g, "WorldPositionOffset", 3 );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        context.worldPosition[ 0 ] = 1.0f; context.worldPosition[ 1 ] = 2.0f; context.worldPosition[ 2 ] = 3.0f;
        Float32 offset[ 3 ];
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LowerAndEvaluate( material, context, offset, graph ) );
        ASSERT_TRUE( NearVector( offset, 0.5f, 1.0f, 1.5f ) );

        // only the Unreal Z (up) of the position: the engine up axis
        CUnrealResolvedMaterial up;
        CUnrealMaterialGraph& u = up.graph;
        AddExpression( u, 1, "WorldPosition" );
        CUnrealMaterialGraph::SNode& mask = AddExpression( u, 2, "ComponentMask" );
        SetProperty( mask, "B", true );
        Connect( mask, "Input", 1 );
        AddScalar( u, 3, 0.0f );
        CUnrealMaterialGraph::SNode& xy = AddExpression( u, 4, "AppendVector" );
        Connect( xy, "A", 3 );
        Connect( xy, "B", 3 );
        CUnrealMaterialGraph::SNode& xyz = AddExpression( u, 5, "AppendVector" );
        Connect( xyz, "A", 4 );
        Connect( xyz, "B", 2 );
        SetOutput( u, "WorldPositionOffset", 5 );
        ASSERT_TRUE( LowerAndEvaluate( up, context, offset, graph ) );
        ASSERT_TRUE( NearVector( offset, 0.0f, 2.0f, 0.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: CPU round trip: the lowered graph gives the values of the Unreal evaluator (parameters, instance values, static switch, pack function, lerp, clamp, power, if)" )
    try
    {
        CUnrealResolvedMaterial material;
        material.name = "MI_Sway";
        material.scalars[ "Amplitude" ] = 3.0;
        CUnrealResolvedMaterial::SColour direction = { 1.0, -2.0, 0.5, 9.0 };
        material.colours[ "Direction" ] = direction;
        material.switches[ "UseFixed" ] = false;
        CUnrealMaterialGraph& g = material.graph;

        CUnrealMaterialGraph::SNode& amplitude = AddExpression( g, 1, "ScalarParameter" );
        SetProperty( amplitude, "ParameterName", "Amplitude" );
        SetProperty( amplitude, "DefaultValue", 1.0f );
        CUnrealMaterialGraph::SNode& vector = AddExpression( g, 2, "VectorParameter" );
        SetProperty( vector, "ParameterName", "Direction" );
        SetColour( vector, "DefaultValue", 0.0f, 0.0f, 1.0f, 1.0f );
        AddScalar( g, 3, 0.2f );
        CUnrealMaterialGraph::SNode& sine = AddExpression( g, 4, "Sine" );
        Connect( sine, "Input", 3 );
        CUnrealMaterialGraph::SNode& scaled = AddExpression( g, 5, "Multiply" );
        Connect( scaled, "A", 2 );
        MaskRgb( scaled, "A" );
        Connect( scaled, "B", 1 );
        CUnrealMaterialGraph::SNode& swayed = AddExpression( g, 6, "Multiply" );
        Connect( swayed, "A", 5 );
        Connect( swayed, "B", 4 );

        // the pack function: In (scalar, preview 2) * (0, 0, 4); the call gives In = 0.5
        CUnrealMaterialGraph& f = material.graph.functions[ PackFunctionPath ];
        f.path = PackFunctionPath;
        CUnrealMaterialGraph::SNode& in = AddExpression( f, 1, "FunctionInput" );
        SetProperty( in, "InputName", "In" );
        SetProperty( in, "InputType", "FunctionInput_Scalar" );
        AddConstant3( f, 2, 0.0f, 0.0f, 4.0f );
        CUnrealMaterialGraph::SNode& body = AddExpression( f, 3, "Multiply" );
        Connect( body, "A", 1 );
        Connect( body, "B", 2 );
        CUnrealMaterialGraph::SNode& result = AddExpression( f, 4, "FunctionOutput" );
        SetProperty( result, "OutputName", "Result" );
        Connect( result, "A", 3 );
        CUnrealMaterialGraph::SNode& call = AddExpression( g, 7, "MaterialFunctionCall" );
        SetObjectProperty( call, "MaterialFunction", PackFunctionPath );
        AddScalar( g, 8, 0.5f );
        Connect( call, "FunctionInputs[0].Input", 8, "In" );

        CUnrealMaterialGraph::SNode& sum = AddExpression( g, 9, "Add" );
        Connect( sum, "A", 6 );
        Connect( sum, "B", 7 );
        CUnrealMaterialGraph::SNode& mixed = AddExpression( g, 10, "LinearInterpolate" );
        Connect( mixed, "A", 9 );
        Connect( mixed, "B", 7 );
        SetProperty( mixed, "ConstAlpha", 0.25f );
        CUnrealMaterialGraph::SNode& clamped = AddExpression( g, 11, "Clamp" );
        Connect( clamped, "Input", 10 );
        SetProperty( clamped, "MinDefault", -1.0f );
        SetProperty( clamped, "MaxDefault", 2.5f );
        CUnrealMaterialGraph::SNode& power = AddExpression( g, 12, "Power" );
        Connect( power, "Base", 1 );
        SetProperty( power, "ConstExponent", 2.0f );
        CUnrealMaterialGraph::SNode& choice = AddExpression( g, 13, "If" );
        Connect( choice, "A", 12 );
        SetProperty( choice, "ConstB", 4.0f );
        Connect( choice, "AGreaterThanB", 11 );
        Connect( choice, "ALessThanB", 7 );
        AddConstant3( g, 14, 100.0f, 100.0f, 100.0f );
        CUnrealMaterialGraph::SNode& fixed = AddExpression( g, 15, "StaticSwitchParameter" );
        SetProperty( fixed, "ParameterName", "UseFixed" );
        SetProperty( fixed, "DefaultValue", true );
        Connect( fixed, "A", 14 );
        Connect( fixed, "B", 13 );
        SetOutput( g, "WorldPositionOffset", 15 );

        // the Unreal evaluator in the source axes and units
        CNoTextures textures;
        CUnrealMaterialGraphEvaluator unreal( material, textures );
        CUnrealMaterialGraphEvaluator::SValue expected;
        ASSERT_TRUE( unreal.Evaluate( "WorldPositionOffset", 0.0f, 0.0f, expected ) && 3 == expected.count );

        // the lowered graph on the CPU, converted back to the source: s = A^T * o * unitsPerMetre
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        Float32 offset[ 3 ];
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LowerAndEvaluate( material, context, offset, graph ) );
        for ( UInt32 i=0; i<3; ++i )
        {
            Float32 source = 0.0f;
            for ( UInt32 j=0; j<3; ++j )
                source += graph.sourceAxes[ 3 * i + j ] * offset[ j ] * graph.unitsPerMetre;
            ASSERT_TRUE( Near( source, expected.v[ i ] ) );
        }
        // the switch picked B, the static parts are gone: no switch and no call in the graph
        ASSERT_TRUE( 2 == graph.parameters.GetNrOfDirectChildNodes() );
        for ( size_t n=0; n<graph.nodes.size(); ++n )
            ASSERT_FALSE( 100.0f == graph.nodes[ n ].attributes.GetAttributeValue( "value" ).AsFloat32( 0.0f ) );

        // the parameters keep the defaults of the master; the instance values are separate
        CUnrealMaterialLowering lowering( material );
        ASSERT_TRUE( lowering.LowerWorldPositionOffset( graph ) );
        CUnrealMaterialLowering::TValueMap::const_iterator a = lowering.GetParameterValues().find( "Amplitude" );
        ASSERT_TRUE( a != lowering.GetParameterValues().end() && 1 == (*a).second.size() && 3.0f == (*a).second[ 0 ] );
        CUnrealMaterialLowering::TValueMap::const_iterator d = lowering.GetParameterValues().find( "Direction" );
        ASSERT_TRUE( d != lowering.GetParameterValues().end() && 4 == (*d).second.size() && -2.0f == (*d).second[ 1 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a collection parameter is a collection entry with the default of the pack collection" )
    try
    {
        CUnrealResolvedMaterial material;
        const char* collection = "/Game/Wind/MPC_Wind.MPC_Wind";
        material.collectionScalars[ CUnrealResolvedMaterial::CollectionKey( collection, "Strength" ) ] = 0.7;
        CUnrealMaterialGraph& g = material.graph;
        CUnrealMaterialGraph::SNode& strength = AddExpression( g, 1, "CollectionParameter" );
        SetObjectProperty( strength, "Collection", collection );
        SetProperty( strength, "ParameterName", "Strength" );
        AddConstant3( g, 2, 0.0f, 0.0f, 1.0f );
        CUnrealMaterialGraph::SNode& mul = AddExpression( g, 3, "Multiply" );
        Connect( mul, "A", 2 );
        Connect( mul, "B", 1 );
        SetOutput( g, "WorldPositionOffset", 3 );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        Float32 offset[ 3 ];
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LowerAndEvaluate( material, context, offset, graph ) );
        ASSERT_TRUE( NearVector( offset, 0.0f, 0.007f, 0.0f ) );
        ASSERT_TRUE( 1 == graph.collections.GetNrOfDirectChildNodes() );
        ASSERT_TRUE( "Strength" == graph.collections.GetChildAtIndex( 0 )->GetAttributeValue( "parameter" ).AsString() );

        // a collection that is not in the pack has no known type: named, no graph
        CUnrealResolvedMaterial outside;
        outside.graph = material.graph;
        ASSERT_TRUE( HasUnsupported( outside, "the collection parameter Strength" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the offset of MakeMaterialAttributes and SetMaterialAttributes bundles" )
    try
    {
        CUnrealResolvedMaterial made;
        CUnrealMaterialGraph& g = made.graph;
        AddConstant3( g, 1, 0.0f, 0.0f, 50.0f );
        Connect( AddExpression( g, 2, "MakeMaterialAttributes" ), "WorldPositionOffset", 1 );
        SetOutput( g, "MaterialAttributes", 2 );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        Float32 offset[ 3 ];
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LowerAndEvaluate( made, context, offset, graph ) );
        ASSERT_TRUE( NearVector( offset, 0.0f, 0.5f, 0.0f ) );

        CUnrealResolvedMaterial set;
        CUnrealMaterialGraph& s = set.graph;
        AddConstant3( s, 1, 0.0f, 0.0f, 50.0f );
        Connect( AddExpression( s, 2, "MakeMaterialAttributes" ), "WorldPositionOffset", 1 );
        AddConstant3( s, 3, 10.0f, 0.0f, 0.0f );
        CUnrealMaterialGraph::SNode& setter = AddExpression( s, 4, "SetMaterialAttributes" );
        Connect( setter, "Inputs[0]", 2 );
        Connect( setter, "Inputs[1]", 3, "WorldPositionOffset" );
        SetOutput( s, "MaterialAttributes", 4 );
        ASSERT_TRUE( LowerAndEvaluate( set, context, offset, graph ) );
        ASSERT_TRUE( NearVector( offset, 0.1f, 0.0f, 0.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: engine functions of the library: ObjectPivotPoint, MakeFloat3, BreakOutFloat3Components, CheapContrast" )
    try
    {
        CUnrealResolvedMaterial pivot;
        CUnrealMaterialGraph& p = pivot.graph;
        SetObjectProperty( AddExpression( p, 1, "MaterialFunctionCall" ), "MaterialFunction", "/Engine/Functions/Engine_MaterialFunctions02/ObjectPivotPoint.ObjectPivotPoint" );
        SetOutput( p, "WorldPositionOffset", 1 );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        context.objectPosition[ 0 ] = 4.0f; context.objectPosition[ 1 ] = 5.0f; context.objectPosition[ 2 ] = 6.0f;
        Float32 offset[ 3 ];
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LowerAndEvaluate( pivot, context, offset, graph ) );
        ASSERT_TRUE( NearVector( offset, 4.0f, 5.0f, 6.0f ) );

        // MakeFloat3( CheapContrast( 0.6, 0.5 ), 0, BreakOutFloat3Components( (1, 2, 3) ).B ) = (0.7, 0, 3) cm
        CUnrealResolvedMaterial functions;
        CUnrealMaterialGraph& g = functions.graph;
        AddScalar( g, 1, 0.6f );
        AddScalar( g, 2, 0.5f );
        CUnrealMaterialGraph::SNode& contrast = AddExpression( g, 3, "MaterialFunctionCall" );
        SetObjectProperty( contrast, "MaterialFunction", "/Engine/Functions/Engine_MaterialFunctions01/ImageAdjustment/CheapContrast.CheapContrast" );
        Connect( contrast, "FunctionInputs[0].Input", 1, "In" );
        Connect( contrast, "FunctionInputs[1].Input", 2, "Contrast" );
        AddConstant3( g, 4, 1.0f, 2.0f, 3.0f );
        CUnrealMaterialGraph::SNode& breakOut = AddExpression( g, 5, "MaterialFunctionCall" );
        SetObjectProperty( breakOut, "MaterialFunction", "/Engine/Functions/Engine_MaterialFunctions02/Utility/BreakOutFloat3Components.BreakOutFloat3Components" );
        Connect( breakOut, "FunctionInputs[0].Input", 4, "Float3" );
        CORE::CDataNode* outputs = breakOut.properties.AddChild( "FunctionOutputs" );
        static const char* const names[] = { "R", "G", "B" };
        for ( UInt32 o=0; o<3; ++o )
            outputs->AddChild( "item" )->AddChild( "Output" )->AddChild( "OutputName" )->SetValue( names[ o ] );
        CUnrealMaterialGraph::SNode& make = AddExpression( g, 6, "MaterialFunctionCall" );
        SetObjectProperty( make, "MaterialFunction", "/Engine/Functions/Engine_MaterialFunctions02/Utility/MakeFloat3.MakeFloat3" );
        Connect( make, "FunctionInputs[0].Input", 3, "X" );
        Connect( make, "FunctionInputs[2].Input", 5, "Z" );
        make.inputs[ "FunctionInputs[2].Input" ].outputIndex = 2;
        SetOutput( g, "WorldPositionOffset", 6 );
        ASSERT_TRUE( LowerAndEvaluate( functions, context, offset, graph ) );
        // source (0.7, 0, 3) cm: Unreal Y is engine Z, Unreal Z is engine Y
        ASSERT_TRUE( NearVector( offset, 0.007f, 0.03f, 0.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: what has no exact counterpart is named and gives no graph (expression, engine function, mismatched components)" )
    try
    {
        CUnrealResolvedMaterial noise;
        AddExpression( noise.graph, 1, "Noise" );
        SetOutput( noise.graph, "WorldPositionOffset", 1 );
        ASSERT_TRUE( HasUnsupported( noise, "the expression Noise" ) );

        CUnrealResolvedMaterial grass;
        SetObjectProperty( AddExpression( grass.graph, 1, "MaterialFunctionCall" ), "MaterialFunction",
                           "/Engine/Functions/Engine_MaterialFunctions01/WorldPositionOffset/SimpleGrassWind.SimpleGrassWind" );
        SetOutput( grass.graph, "WorldPositionOffset", 1 );
        ASSERT_TRUE( HasUnsupported( grass, "the engine function SimpleGrassWind" ) );

        CUnrealResolvedMaterial mismatch;
        CUnrealMaterialGraph::SNode& two = AddExpression( mismatch.graph, 1, "Constant2Vector" );
        SetProperty( two, "R", 1.0f );
        AddConstant3( mismatch.graph, 2, 1.0f, 2.0f, 3.0f );
        CUnrealMaterialGraph::SNode& add = AddExpression( mismatch.graph, 3, "Add" );
        Connect( add, "A", 1 );
        Connect( add, "B", 2 );
        SetOutput( mismatch.graph, "WorldPositionOffset", 3 );
        ASSERT_TRUE( HasUnsupported( mismatch, "do not match" ) );

        // no offset: nothing to lower
        CUnrealResolvedMaterial none;
        AddScalar( none.graph, 1, 1.0f );
        CUnrealMaterialLowering lowering( none );
        MATERIAL::CMaterialGraph graph;
        ASSERT_FALSE( lowering.HasWorldPositionOffset() );
        ASSERT_FALSE( lowering.LowerWorldPositionOffset( graph ) );
        ASSERT_TRUE( lowering.GetUnsupported().empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: with an offset graph the wind description is no approximation" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        AddExpression( g, 1, "Time" );
        Connect( AddExpression( g, 2, "Sine" ), "Input", 1 );
        AddConstant3( g, 3, 0.0f, 0.0f, 10.0f );
        CUnrealMaterialGraph::SNode& mul = AddExpression( g, 4, "Multiply" );
        Connect( mul, "A", 2 );
        Connect( mul, "B", 3 );
        SetOutput( g, "WorldPositionOffset", 4 );
        CAssetMaterial asset;
        asset.name = "M_Sway";
        CConversionReport report;
        if ( CUnrealWindDescriptor::Apply( g, material, asset, report, true ) )
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_APPROXIMATION ) );
        CConversionReport without;
        if ( CUnrealWindDescriptor::Apply( g, material, asset, without, false ) )
            ASSERT_TRUE( 1 == without.GetItemCount( REPORTITEM_APPROXIMATION ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: every pixel input of a lit opaque material, CPU round trip per output against the Unreal evaluator" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        static const char* const pairs[][ 2 ] = { { "BaseColor", "baseColor" }, { "Metallic", "metallic" }, { "Specular", "specular" },
                                                  { "Roughness", "roughness" }, { "EmissiveColor", "emissive" }, { "Normal", "normal" },
                                                  { "AmbientOcclusion", "ambientOcclusion" } };
        const Float32 coordinates[][ 2 ] = { { 0.25f, 0.75f }, { 0.9f, 0.1f }, { 0.5f, 0.5f } };
        for ( UInt32 p=0; p<7; ++p )
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( SameOutput( material, pairs[ p ][ 0 ], pairs[ p ][ 1 ], coordinates[ c ][ 0 ], coordinates[ c ][ 1 ] ) );

        CUnrealMaterialLowering lowering( material );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( lowering.Lower( graph ) );
        ASSERT_TRUE( "defaultLit" == graph.shadingModel && "opaque" == graph.blend && "surface" == graph.domain && graph.tangentSpaceNormal );
        ASSERT_TRUE( 7 == graph.outputs.size() );
        ASSERT_TRUE( graph.outputs.end() == graph.outputs.find( "opacity" ) && graph.outputs.end() == graph.outputs.find( "opacityMask" ) );
        // the texture: the instance value, bound per material, no default in the shared graph; sampled with the mips of the pixel stage
        ASSERT_TRUE( 1 == lowering.GetTextures().size() && "/Game/Textures/T_Base.T_Base" == lowering.GetTextures().find( "BaseTex" )->second );
        ASSERT_TRUE( 1 == graph.textures.GetNrOfDirectChildNodes() && graph.textures.GetChildAtIndex( 0 )->GetAttributeValue( "default" ).AsString().IsNULLOrEmpty() );
        bool sampled = false;
        for ( size_t n=0; n<graph.nodes.size(); ++n )
            if ( "sample2d" == graph.nodes[ n ].op )
                sampled = "default" == graph.nodes[ n ].attributes.GetAttributeValue( "mip" ).AsString();
        ASSERT_TRUE( sampled );
        ASSERT_TRUE( 0.8f == lowering.GetParameterValues().find( "Metal" )->second[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the outputs of a bundle (Make, Set by GUID, Blend 0.25, Break, function of the pack) are those the evaluator reads" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        AddConstant3( g, 1, 1.0f, 0.0f, 0.0f );
        AddScalar( g, 2, 0.2f );
        CUnrealMaterialGraph::SNode& made = AddExpression( g, 3, "MakeMaterialAttributes" );
        Connect( made, "BaseColor", 1 );
        Connect( made, "Roughness", 2 );
        AddConstant3( g, 4, 0.0f, 0.0f, 1.0f );
        CUnrealMaterialGraph::SNode& set = AddExpression( g, 5, "SetMaterialAttributes" );
        Connect( set, "Inputs[0]", 3 );
        Connect( set, "Inputs[1]", 4 );
        set.properties.AddChild( "AttributeSetTypes", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty )->SetValue( CUnrealMaterialAttributes::GuidOf( "BaseColor" ) );
        // a function of the pack passes the bundle through
        CUnrealMaterialGraph& f = material.graph.functions[ PackFunctionPath ];
        f.path = PackFunctionPath;
        CUnrealMaterialGraph::SNode& in = AddExpression( f, 1, "FunctionInput" );
        SetProperty( in, "InputName", "Attributes" );
        SetProperty( in, "InputType", "FunctionInput_MaterialAttributes" );
        CUnrealMaterialGraph::SNode& result = AddExpression( f, 2, "FunctionOutput" );
        SetProperty( result, "OutputName", "Result" );
        Connect( result, "A", 1 );
        CUnrealMaterialGraph::SNode& call = AddExpression( g, 6, "MaterialFunctionCall" );
        SetObjectProperty( call, "MaterialFunction", PackFunctionPath );
        Connect( call, "FunctionInputs[0].Input", 5, "Attributes" );
        CUnrealMaterialGraph::SNode& blend = AddExpression( g, 7, "BlendMaterialAttributes" );
        Connect( blend, "A", 3 );
        Connect( blend, "B", 6 );
        AddScalar( g, 8, 0.25f );
        Connect( blend, "Alpha", 8 );
        SetOutput( g, "MaterialAttributes", 7 );
        // emissive = the roughness of the Make bundle through Break (output 3), as a pin
        CUnrealMaterialGraph::SNode& broken = AddExpression( g, 9, "BreakMaterialAttributes" );
        Connect( broken, "MaterialAttributes", 3 );
        g.outputs[ "EmissiveColor" ].node = 9;
        g.outputs[ "EmissiveColor" ].outputIndex = 3;

        static const char* const pairs[][ 2 ] = { { "BaseColor", "baseColor" }, { "Roughness", "roughness" }, { "Metallic", "metallic" },
                                                  { "Specular", "specular" }, { "AmbientOcclusion", "ambientOcclusion" }, { "EmissiveColor", "emissive" } };
        for ( UInt32 p=0; p<6; ++p )
            ASSERT_TRUE( SameOutput( material, pairs[ p ][ 0 ], pairs[ p ][ 1 ], 0.5f, 0.5f ) );
        CUnrealMaterialLowering lowering( material );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( lowering.Lower( graph ) );
        ASSERT_FALSE( lowering.HasWorldPositionOffset() );
        ASSERT_TRUE( graph.outputs.end() == graph.outputs.find( "worldPositionOffset" ) && graph.outputs.end() == graph.outputs.find( "normal" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: shading models and blend modes give the outputs the engine uses (masked foliage, cloth, unlit translucent)" )
    try
    {
        CUnrealResolvedMaterial foliage;
        MakeLitMaterial( foliage );
        foliage.shadingModel = "MSM_TwoSidedFoliage";
        foliage.blendMode = "BLEND_Masked";
        foliage.twoSided = true;
        foliage.opacityMaskClipValue = 0.4;
        AddConstant3( foliage.graph, 20, 0.2f, 0.9f, 0.1f );
        SetOutput( foliage.graph, "SubsurfaceColor", 20 );
        ASSERT_TRUE( SameOutput( foliage, "SubsurfaceColor", "subsurfaceColor", 0.5f, 0.5f ) );
        ASSERT_TRUE( SameOutput( foliage, "Opacity", "opacity", 0.5f, 0.5f ) );
        ASSERT_TRUE( SameOutput( foliage, "OpacityMask", "opacityMask", 0.5f, 0.5f ) );
        MATERIAL::CMaterialGraph graph;
        CUnrealMaterialLowering lowering( foliage );
        ASSERT_TRUE( lowering.Lower( graph ) );
        ASSERT_TRUE( "twoSidedFoliage" == graph.shadingModel && "masked" == graph.blend && graph.twoSided && Near( graph.opacityMaskClip, 0.4f ) );
        ASSERT_TRUE( 10 == graph.outputs.size() );

        // cloth: the ClearCoat pin is the cloth amount (customData0); not connected it has the default 1
        CUnrealResolvedMaterial cloth;
        MakeLitMaterial( cloth );
        cloth.shadingModel = "MSM_Cloth";
        CUnrealMaterialLowering clothLowering( cloth );
        ASSERT_TRUE( clothLowering.Lower( graph ) );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        CUvTextures textures;
        MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
        Float32 out[ 4 ];
        UInt32 width = 0;
        ASSERT_TRUE( evaluator.Evaluate( "customData0", context, out, width ) && 1 == width && Near( out[ 0 ], 1.0f ) );
        ASSERT_TRUE( evaluator.Evaluate( "subsurfaceColor", context, out, width ) && 3 == width && NearVector( out, 1.0f, 1.0f, 1.0f ) );

        // unlit translucent: emissive and opacity, nothing of the lit surface
        CUnrealResolvedMaterial unlit;
        MakeLitMaterial( unlit );
        unlit.shadingModel = "MSM_Unlit";
        unlit.blendMode = "BLEND_Translucent";
        ASSERT_TRUE( SameOutput( unlit, "EmissiveColor", "emissive", 0.3f, 0.6f ) );
        ASSERT_TRUE( SameOutput( unlit, "Opacity", "opacity", 0.3f, 0.6f ) );
        CUnrealMaterialLowering unlitLowering( unlit );
        ASSERT_TRUE( unlitLowering.Lower( graph ) );
        ASSERT_TRUE( "unlit" == graph.shadingModel && "translucent" == graph.blend && 2 == graph.outputs.size() );

        // the world position offset of the whole material is lowered for the vertex stage: level 0 samples
        CUnrealResolvedMaterial moving;
        MakeLitMaterial( moving );
        CUnrealMaterialGraph::SNode& offset = AddExpression( moving.graph, 21, "Multiply" );
        Connect( offset, "A", 2 );
        MaskRgb( offset, "A" );
        AddScalar( moving.graph, 22, 10.0f );
        Connect( offset, "B", 22 );
        SetOutput( moving.graph, "WorldPositionOffset", 21 );
        CUnrealMaterialLowering movingLowering( moving );
        ASSERT_TRUE( movingLowering.HasWorldPositionOffset() && movingLowering.Lower( graph ) );
        UInt32 levels = 0, defaults = 0;
        for ( size_t n=0; n<graph.nodes.size(); ++n )
            if ( "sample2d" == graph.nodes[ n ].op )
                ( "level" == graph.nodes[ n ].attributes.GetAttributeValue( "mip" ).AsString() ? levels : defaults )++;
        ASSERT_TRUE( 1 == levels && 1 == defaults && 8 == graph.outputs.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: what the runtime pixel stage refuses is named and gives no graph" )
    try
    {
        static const char* const models[][ 2 ] = { { "MSM_ClearCoat", "clearCoat" }, { "MSM_Hair", "hair" }, { "MSM_Eye", "eye" },
                                                   { "MSM_ThinTranslucent", "thinTranslucent" }, { "MSM_SingleLayerWater", "singleLayerWater" },
                                                   { "MSM_SubsurfaceProfile", "subsurfaceProfile" }, { "MSM_PreintegratedSkin", "preintegratedSkin" },
                                                   { "MSM_FromMaterialExpression", "perPixel" } };
        for ( UInt32 m=0; m<8; ++m )
        {
            CUnrealResolvedMaterial material;
            MakeLitMaterial( material );
            material.shadingModel = models[ m ][ 0 ];
            ASSERT_TRUE( HasUnsupportedOutput( material, CORE::CString( "the shading model " ) + models[ m ][ 1 ] ) );
        }
        CUnrealResolvedMaterial decal;
        MakeLitMaterial( decal );
        decal.materialDomain = "MD_DeferredDecal";
        ASSERT_TRUE( HasUnsupportedOutput( decal, "the material domain MD_DeferredDecal" ) );
        CUnrealResolvedMaterial depth;
        MakeLitMaterial( depth );
        SetOutput( depth.graph, "PixelDepthOffset", 5 );
        ASSERT_TRUE( HasUnsupportedOutput( depth, "the material input PixelDepthOffset" ) );
        CUnrealResolvedMaterial pixelNormal;
        MakeLitMaterial( pixelNormal );
        AddExpression( pixelNormal.graph, 30, "PixelNormalWS" );
        SetOutput( pixelNormal.graph, "BaseColor", 30 );
        ASSERT_TRUE( HasUnsupportedOutput( pixelNormal, "the expression PixelNormalWS" ) );
        CUnrealResolvedMaterial noise;
        MakeLitMaterial( noise );
        AddExpression( noise.graph, 30, "Noise" );
        SetOutput( noise.graph, "Roughness", 30 );
        ASSERT_TRUE( HasUnsupportedOutput( noise, "the expression Noise" ) );
        CUnrealResolvedMaterial lit;
        MakeLitMaterial( lit );
        lit.blendMode = "BLEND_Translucent";
        ASSERT_TRUE( HasUnsupportedOutput( lit, "the translucency lighting mode TLM_VolumetricNonDirectional" ) );
        lit.translucencyLightingMode = "TLM_SurfacePerPixelLighting";
        ASSERT_TRUE( SameOutput( lit, "Opacity", "opacity", 0.5f, 0.5f ) );
        AddConstant3( lit.graph, 31, 1.0f, 1.0f, 1.0f );
        SetOutput( lit.graph, "Refraction", 31 );
        ASSERT_TRUE( HasUnsupportedOutput( lit, "the material input Refraction" ) );
        CUnrealResolvedMaterial dithered;
        MakeLitMaterial( dithered );
        dithered.blendMode = "BLEND_Masked";
        dithered.ditherOpacityMask = true;
        ASSERT_TRUE( HasUnsupportedOutput( dithered, "the dithered opacity mask" ) );
        // a particle input in a mesh material: the runtime has no particle data
        CUnrealResolvedMaterial particle;
        MakeLitMaterial( particle );
        AddExpression( particle.graph, 30, "ParticleColor" );
        SetOutput( particle.graph, "EmissiveColor", 30 );
        ASSERT_TRUE( HasUnsupportedOutput( particle, "the input particleColor" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a material function instance gives its parameter and texture values to the lowered function" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        CUnrealMaterialGraph& f = material.graph.functions[ PackFunctionPath ];
        f.path = PackFunctionPath;
        CUnrealMaterialGraph::SNode& gain = AddExpression( f, 1, "ScalarParameter" );
        SetProperty( gain, "ParameterName", "Gain" );
        SetProperty( gain, "DefaultValue", 1.0f );
        CUnrealMaterialGraph::SNode& sample = AddExpression( f, 2, "TextureSampleParameter2D" );
        SetProperty( sample, "ParameterName", "Mask" );
        SetObjectProperty( sample, "Texture", "/Game/Textures/T_Default.T_Default" );
        CUnrealMaterialGraph::SNode& mul = AddExpression( f, 3, "Multiply" );
        Connect( mul, "A", 2 );
        MaskRgb( mul, "A" );
        Connect( mul, "B", 1 );
        CUnrealMaterialGraph::SNode& result = AddExpression( f, 4, "FunctionOutput" );
        SetProperty( result, "OutputName", "Result" );
        Connect( result, "A", 3 );
        f.overrides[ "Gain" ] = CUnrealMaterialGraph::TFloatVector( 1, 2.5f );
        f.textureOverrides[ "Mask" ] = "/Game/Textures/T_Mask.T_Mask";
        CUnrealMaterialGraph::SNode& call = AddExpression( g, 1, "MaterialFunctionCall" );
        SetObjectProperty( call, "MaterialFunction", PackFunctionPath );
        SetOutput( g, "BaseColor", 1 );
        ASSERT_TRUE( SameOutput( material, "BaseColor", "baseColor", 0.2f, 0.4f ) );
        CUnrealMaterialLowering lowering( material );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( lowering.Lower( graph ) );
        ASSERT_TRUE( 2.5f == lowering.GetParameterValues().find( "Gain" )->second[ 0 ] );
        ASSERT_TRUE( "/Game/Textures/T_Mask.T_Mask" == lowering.GetTextures().find( "Mask" )->second );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the importer binds the textures of the graph to the converted texture of the pack, with the address of the texture asset or of the sampler source; base property overrides need their flags" )
    try
    {
        GUCEF::vector< UInt8 > textureBytes;
        BuildAddressTexturePackage( "TA_Clamp", "TA_Mirror", textureBytes );
        ASSERT_TRUE( WriteWorkFile( "graphtextures/T_Tex.uasset", textureBytes ) );
        GUCEF::vector< UInt8 > materialBytes;
        BuildTextureMaterialPackage( "SSM_Clamp_WorldGroupSettings", materialBytes );
        ASSERT_TRUE( WriteWorkFile( "graphtextures/M_Tex.uasset", materialBytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Textures/T_Tex", WorkVfsPath( "graphtextures/T_Tex.uasset" ) );
        resolver.AddPackage( "/Game/Materials/M_Tex", WorkVfsPath( "graphtextures/M_Tex.uasset" ) );

        CAssetScene scene;
        scene.AddNode( "Root" );
        CConversionReport report;
        ASSERT_TRUE( 0 == CUnrealMaterialImporter::AddMaterialOfPath( "/Game/Materials/M_Tex.M_Tex", "Slot", resolver, scene, report ) );
        if ( scene.materialGraphs.empty() )
        {
            // what the lowering names, for the log of a failing run
            CUnrealResolvedMaterial resolved;
            CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "graphtextures/M_Tex.uasset" ), resolver, resolved );
            CUnrealMaterialLowering lowering( resolved );
            MATERIAL::CMaterialGraph failed;
            lowering.Lower( failed );
            const CORE::CString::StringSet& names = lowering.GetUnsupported();
            for ( CORE::CString::StringSet::const_iterator n = names.begin(); n != names.end(); ++n )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialLowering test: not supported: " << *n );
            for ( size_t p=0; p<resolved.problems.size(); ++p )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialLowering test: problem: " << resolved.problems[ p ] );
        }
        ASSERT_TRUE( 1 == scene.materialGraphs.size() );
        const CAssetMaterialGraph& graph = scene.materialGraphs[ 0 ];
        // the texture of the asset sampler, and the texture of the clamp sampler; the texture object of the clamp sample is no graph texture
        ASSERT_TRUE( 2 == graph.textures.GetNrOfDirectChildNodes() );
        const CORE::CDataNode* plain = GUCEF_NULL;
        const CORE::CDataNode* clamped = GUCEF_NULL;
        for ( const CORE::CDataNode* t = graph.textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
        {
            const CORE::CString name = t->GetAttributeValueOrChildValueByName( "name" ).AsString();
            if ( "TexParam" == name )
                plain = t;
            if ( name.HasSubstr( "#clamp" ) > 0 )
                clamped = t;
        }
        ASSERT_TRUE( GUCEF_NULL != plain && GUCEF_NULL != clamped );
        CORE::CString::StringVector address;
        ASSERT_FALSE( plain->GetValuesOfChildByName( "address", address ) && !address.empty() );
        address.clear();
        clamped->GetValuesOfChildByName( "address", address );
        ASSERT_TRUE( 2 == address.size() && "clamp" == address[ 0 ] && "clamp" == address[ 1 ] );
        const CORE::CString clampedName = clamped->GetAttributeValueOrChildValueByName( "name" ).AsString();

        // the texture is converted once; both graph textures are bound to it; the asset address is on the texture of the scene
        const UInt32 filled = CUnrealTextureConverter::AttachToMaterials( resolver, GUCEF_NULL, WorkVfsPath( "graphtextures/out" ), scene, report );
        ASSERT_TRUE( filled >= 2 );
        ASSERT_TRUE( 1 == scene.textures.size() );
        ASSERT_TRUE( IMAGE::WRAPMODE_CLAMP == scene.textures[ 0 ].wrapS && IMAGE::WRAPMODE_MIRROR == scene.textures[ 0 ].wrapT );
        ASSERT_TRUE( 0 == BoundTexture( scene.materials[ 0 ], "TexParam" ) && 0 == BoundTexture( scene.materials[ 0 ], clampedName ) );

        // the cleanup keeps the texture the graph binds
        ASSERT_TRUE( 0 == scene.RemoveUnusedTextures() );
        GUCEF::vector< Int32 > bound;
        scene.materials[ 0 ].GetGraphTextureIndices( bound );
        ASSERT_TRUE( 2 == bound.size() && 0 == bound[ 0 ] && 0 == bound[ 1 ] );

        // an instance: a base property override applies only with its bOverride_ flag; a set flag without a value is the default
        GUCEF::vector< UInt8 > instanceBytes;
        BuildOverrideInstancePackage( instanceBytes );
        ASSERT_TRUE( WriteWorkFile( "graphtextures/MI_Tex.uasset", instanceBytes ) );
        resolver.AddPackage( "/Game/Materials/MI_Tex", WorkVfsPath( "graphtextures/MI_Tex.uasset" ) );
        CUnrealResolvedMaterial instance;
        ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "graphtextures/MI_Tex.uasset" ), resolver, instance ) );
        ASSERT_TRUE( "BLEND_Masked" != instance.blendMode );
        ASSERT_TRUE( instance.hasTwoSided && !instance.twoSided );
        ASSERT_TRUE( instance.hasClipValue && Near( 0.6f, (Float32) instance.opacityMaskClipValue ) );

        // the terrain weightmap sampler has no counterpart: the material has no graph
        BuildTextureMaterialPackage( "SSM_TerrainWeightmapGroupSettings", materialBytes );
        ASSERT_TRUE( WriteWorkFile( "graphtextures/M_Tex.uasset", materialBytes ) );
        CAssetScene refused;
        refused.AddNode( "Root" );
        CConversionReport refusedReport;
        ASSERT_TRUE( 0 == CUnrealMaterialImporter::AddMaterialOfPath( "/Game/Materials/M_Tex.M_Tex", "Slot", resolver, refused, refusedReport ) );
        ASSERT_TRUE( refused.materialGraphs.empty() && GUCEF_NULL == refused.materials[ 0 ].extensions.FindChild( "GUCEF_material_graph" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the output of a material layer function is a function output; a material layer stack is refused by name in both evaluators" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildLayerFunctionPackage( bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "ML_Flat.uasset" ) );
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& layer = material.graph.functions[ "/Game/Layers/ML_Flat.ML_Flat" ];
        ASSERT_TRUE( layer.Read( package, 0, GUCEF_NULL, GUCEF_NULL ) );
        ASSERT_TRUE( GUCEF_NULL != layer.FindNode( 2 ) && "FunctionOutput" == layer.FindNode( 2 )->className );
        ASSERT_TRUE( 1 == layer.FindNode( 2 )->inputs.find( "A" )->second.node );

        // a plain call of the layer function
        CUnrealMaterialGraph::SNode& call = AddExpression( material.graph, 1, "MaterialFunctionCall" );
        SetObjectProperty( call, "MaterialFunction", "/Game/Layers/ML_Flat.ML_Flat" );
        SetOutput( material.graph, "Roughness", 1 );
        ASSERT_TRUE( SameOutput( material, "Roughness", "roughness", 0.5f, 0.5f ) );
        CUvTextures textures;
        CUnrealMaterialGraphEvaluator direct( material, textures );
        CUnrealMaterialGraphEvaluator::SValue value;
        ASSERT_TRUE( direct.Evaluate( "Roughness", 0.5f, 0.5f, value ) && Near( value.v[ 0 ], 0.25f ) );

        // the stack: the binding of the layer input and of the blend inputs is not verified against the engine
        CUnrealResolvedMaterial layered;
        AddExpression( layered.graph, 1, "MaterialAttributeLayers" );
        SetOutput( layered.graph, "MaterialAttributes", 1 );
        ASSERT_TRUE( HasUnsupportedOutput( layered, "material layer stack" ) );
        CUnrealMaterialGraphEvaluator refused( layered, textures );
        ASSERT_FALSE( refused.Evaluate( "BaseColor", 0.5f, 0.5f, value ) );
        bool named = false;
        for ( CORE::CString::StringSet::const_iterator u = refused.GetUnsupported().begin(); u != refused.GetUnsupported().end(); ++u )
            named = named || (*u).HasSubstr( "material layer stack" ) >= 0;
        ASSERT_TRUE( named );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
