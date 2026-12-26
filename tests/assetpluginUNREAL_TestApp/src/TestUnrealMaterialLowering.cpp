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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#include "assetpluginUNREAL_CUnrealMaterialMapper.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H ? */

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

/** Lowers the whole material and evaluates the IR output 'output' on the CPU at the mesh texture coordinate (u, v); false when the lowering refuses */
static bool
IrOutput( const CUnrealResolvedMaterial& material, const char* output, Float32 u, Float32 v, Float32 out[ 4 ], UInt32& width )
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
    context.uv[ 0 ][ 0 ] = context.uv[ 1 ][ 0 ] = u;
    context.uv[ 0 ][ 1 ] = context.uv[ 1 ][ 1 ] = v;
    for ( UInt32 c=0; c<4; ++c )
        out[ c ] = 0.0f;
    return evaluator.Evaluate( output, context, out, width ) && 0 != width && evaluator.GetProblems().empty();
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
 *  The package of the material /Game/Materials/M_Custom with NumCustomizedUVs 1: export 0 the Material whose fixed array CustomizedUVs
 *  has the element 0 on export 1 (a Constant2Vector 0.3, 0.7) and the element 1 on export 2 (a Constant2Vector 0.9, 0.1), whose
 *  EmissiveColor is export 3, a TextureSample without coordinates
 */
static void
BuildCustomizedUvMaterialPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Materials/M_Custom";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Material" );
    const Int32 vectorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionConstant2Vector" );
    const Int32 sampleClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionTextureSample" );
    const Int32 texturePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Textures/T_Tex" );
    const Int32 textureObject = writer.AddImport( "/Script/Engine", "Texture2D", texturePackage, "T_Tex" );

    CTestByteWriter material;
    writer.BeginBody( material );
    CTestPropertyWriter m( material, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = m.Begin( "NumCustomizedUVs", CTestType( "IntProperty" ) );
    material.I32( 1 );
    m.End( o );
    for ( Int32 element=0; element<2; ++element )
    {
        CTestPropertyWriter::SOpen link = m.Begin( "CustomizedUVs", StructType( "Vector2MaterialInput" ), false, element, true );
        material.I32( element + 2 ); material.I32( 0 ); writer.names.WriteName( material, "None" );
        for ( UInt32 i=0; i<5; ++i ) material.I32( 0 );
        material.U32( 0 ); material.F32( 0.0f ); material.F32( 0.0f );
        m.End( link );
    }
    WriteMaterialInput( writer, m, material, "EmissiveColor", 3 );
    m.None();
    const Int32 materialExport = writer.AddExport( materialClass, 0, "M_Custom", material );

    static const float values[ 2 ][ 2 ] = { { 0.3f, 0.7f }, { 0.9f, 0.1f } };
    for ( UInt32 v=0; v<2; ++v )
    {
        CTestByteWriter vector;
        writer.BeginBody( vector );
        CTestPropertyWriter c( vector, writer.names, writer.ue4, writer.ue5 );
        o = c.Begin( "R", CTestType( "FloatProperty" ) );
        vector.F32( values[ v ][ 0 ] );
        c.End( o );
        o = c.Begin( "G", CTestType( "FloatProperty" ) );
        vector.F32( values[ v ][ 1 ] );
        c.End( o );
        c.None();
        writer.AddExport( vectorClass, materialExport, 0 == v ? "MaterialExpressionConstant2Vector_0" : "MaterialExpressionConstant2Vector_1", vector );
    }

    CTestByteWriter sample;
    writer.BeginBody( sample );
    CTestPropertyWriter q( sample, writer.names, writer.ue4, writer.ue5 );
    o = q.Begin( "Texture", CTestType( "ObjectProperty" ) );
    sample.I32( textureObject );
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

/** An ExpressionInput (natively serialised) that links to export 'exportIndex', output 0 */
static void
WriteExpressionInput( CTestPackageWriter& writer, CTestPropertyWriter& p, CTestByteWriter& body, const char* input, const char* structName, Int32 exportIndex )
{
    CTestPropertyWriter::SOpen link = p.Begin( input, StructType( structName ), false, 0, true );
    body.I32( exportIndex + 1 ); body.I32( 0 ); writer.names.WriteName( body, "None" );
    for ( UInt32 i=0; i<5; ++i ) body.I32( 0 );
    p.End( link );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of the material layer /Game/Layers/<name>: export 0 the MaterialFunctionMaterialLayer, export 1 the
 *  ScalarParameter "Rough" with the default 'rough', export 2 a MakeMaterialAttributes whose Roughness takes it, export 3
 *  the MaterialLayerOutput that takes the bundle
 */
static void
BuildStackLayerPackage( const char* name, Float32 rough, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1017 );
    writer.packageName = CORE::CString( "/Game/Layers/" ) + name;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 functionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialFunctionMaterialLayer" );
    const Int32 parameterClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionScalarParameter" );
    const Int32 makeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionMakeMaterialAttributes" );
    const Int32 outputClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionMaterialLayerOutput" );

    CTestByteWriter function;
    writer.BeginBody( function );
    CTestPropertyWriter f( function, writer.names, writer.ue4, writer.ue5 );
    f.None();
    const Int32 functionExport = writer.AddExport( functionClass, 0, name, function );

    CTestByteWriter parameter;
    writer.BeginBody( parameter );
    CTestPropertyWriter p( parameter, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "ParameterName", CTestType( "NameProperty" ) );
    writer.names.WriteName( parameter, "Rough" );
    p.End( o );
    o = p.Begin( "DefaultValue", CTestType( "FloatProperty" ) );
    parameter.F32( rough );
    p.End( o );
    p.None();
    writer.AddExport( parameterClass, functionExport, "MaterialExpressionScalarParameter_0", parameter );

    CTestByteWriter make;
    writer.BeginBody( make );
    CTestPropertyWriter m( make, writer.names, writer.ue4, writer.ue5 );
    WriteExpressionInput( writer, m, make, "Roughness", "ExpressionInput", 1 );
    m.None();
    writer.AddExport( makeClass, functionExport, "MaterialExpressionMakeMaterialAttributes_0", make );

    CTestByteWriter output;
    writer.BeginBody( output );
    CTestPropertyWriter q( output, writer.names, writer.ue4, writer.ue5 );
    WriteExpressionInput( writer, q, output, "A", "ExpressionInput", 2 );
    q.None();
    writer.AddExport( outputClass, functionExport, "MaterialExpressionMaterialLayerOutput_0", output );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of the layer blend /Game/Layers/MLB_Mix: the inputs "Bottom Layer" (export 1) and "Top Layer" (export 2), the
 *  constant 0.25 (export 3), a BlendMaterialAttributes of A = top and B = bottom (export 4) when 'topIsA' is set, else of
 *  A = bottom and B = top, and the output that takes it (export 5)
 */
static void
BuildStackBlendPackage( bool topIsA, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1017 );
    writer.packageName = "/Game/Layers/MLB_Mix";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 functionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialFunctionMaterialLayerBlend" );
    const Int32 inputClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionFunctionInput" );
    const Int32 constantClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionConstant" );
    const Int32 blendClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionBlendMaterialAttributes" );
    const Int32 outputClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionMaterialLayerOutput" );

    CTestByteWriter function;
    writer.BeginBody( function );
    CTestPropertyWriter f( function, writer.names, writer.ue4, writer.ue5 );
    f.None();
    const Int32 functionExport = writer.AddExport( functionClass, 0, "MLB_Mix", function );

    const char* const inputNames[ 2 ] = { "Bottom Layer", "Top Layer" };
    for ( UInt32 i=0; i<2; ++i )
    {
        CTestByteWriter input;
        writer.BeginBody( input );
        CTestPropertyWriter p( input, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "InputName", CTestType( "NameProperty" ) );
        writer.names.WriteName( input, inputNames[ i ] );
        p.End( o );
        o = p.Begin( "InputType", CTestType( "ByteProperty", CTestType( "EFunctionInputType" ) ) );
        writer.names.WriteName( input, "FunctionInput_MaterialAttributes" );
        p.End( o );
        p.None();
        writer.AddExport( inputClass, functionExport, CORE::CString( "MaterialExpressionFunctionInput_" ) + CORE::UInt32ToString( i ), input );
    }

    CTestByteWriter constant;
    writer.BeginBody( constant );
    CTestPropertyWriter c( constant, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = c.Begin( "R", CTestType( "FloatProperty" ) );
    constant.F32( 0.25f );
    c.End( o );
    c.None();
    writer.AddExport( constantClass, functionExport, "MaterialExpressionConstant_0", constant );

    CTestByteWriter blend;
    writer.BeginBody( blend );
    CTestPropertyWriter b( blend, writer.names, writer.ue4, writer.ue5 );
    WriteExpressionInput( writer, b, blend, "A", "MaterialAttributesInput", topIsA ? 2 : 1 );
    WriteExpressionInput( writer, b, blend, "B", "MaterialAttributesInput", topIsA ? 1 : 2 );
    WriteExpressionInput( writer, b, blend, "Alpha", "ExpressionInput", 3 );
    b.None();
    writer.AddExport( blendClass, functionExport, "MaterialExpressionBlendMaterialAttributes_0", blend );

    CTestByteWriter output;
    writer.BeginBody( output );
    CTestPropertyWriter q( output, writer.names, writer.ue4, writer.ue5 );
    WriteExpressionInput( writer, q, output, "A", "ExpressionInput", 4 );
    q.None();
    writer.AddExport( outputClass, functionExport, "MaterialExpressionMaterialLayerOutput_0", output );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The package of the material /Game/Materials/M_Layered: its MaterialAttributes output is a MaterialAttributeLayers expression without default layers */
static void
BuildLayeredMasterPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1017 );
    writer.packageName = "/Game/Materials/M_Layered";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Material" );
    const Int32 stackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionMaterialAttributeLayers" );

    CTestByteWriter material;
    writer.BeginBody( material );
    CTestPropertyWriter m( material, writer.names, writer.ue4, writer.ue5 );
    WriteExpressionInput( writer, m, material, "MaterialAttributes", "MaterialAttributesInput", 1 );
    CTestPropertyWriter::SOpen o = m.Begin( "bUseMaterialAttributes", CTestType( "BoolProperty" ), true );
    m.End( o );
    m.None();
    const Int32 materialExport = writer.AddExport( materialClass, 0, "M_Layered", material );

    CTestByteWriter stack;
    writer.BeginBody( stack );
    CTestPropertyWriter s( stack, writer.names, writer.ue4, writer.ue5 );
    s.None();
    writer.AddExport( stackClass, materialExport, "MaterialExpressionMaterialAttributeLayers_0", stack );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of the instance /Game/Materials/MI_Layered of M_Layered: StaticParametersRuntime.MaterialLayers holds the
 *  layers ML_A, ML_B, the blend MLB_Mix and the states 'states' (one bool per layer, none when empty); the scalar parameter
 *  Rough of layer 1 is 0.6
 */
static void
BuildLayeredInstancePackage( const GUCEF::vector< bool >& states, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1017 );
    writer.packageName = "/Game/Materials/MI_Layered";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 instanceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialInstanceConstant" );
    const Int32 parentPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Materials/M_Layered" );
    const Int32 parent = writer.AddImport( "/Script/Engine", "Material", parentPackage, "M_Layered" );
    const Int32 layerAPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Layers/ML_A" );
    const Int32 layerA = writer.AddImport( "/Script/Engine", "MaterialFunctionMaterialLayer", layerAPackage, "ML_A" );
    const Int32 layerBPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Layers/ML_B" );
    const Int32 layerB = writer.AddImport( "/Script/Engine", "MaterialFunctionMaterialLayer", layerBPackage, "ML_B" );
    const Int32 blendPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Layers/MLB_Mix" );
    const Int32 blend = writer.AddImport( "/Script/Engine", "MaterialFunctionMaterialLayerBlend", blendPackage, "MLB_Mix" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Parent", CTestType( "ObjectProperty" ) );
    body.I32( parent );
    p.End( o );

    // Rough of layer 1
    o = p.Begin( "ScalarParameterValues", CTestType( "ArrayProperty", StructType( "ScalarParameterValue" ) ) );
    body.I32( 1 );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "ScalarParameterValues", "ScalarParameterValue" );
    {
        CTestPropertyWriter::SOpen info = p.Begin( "ParameterInfo", StructType( "MaterialParameterInfo" ) );
        {
            CTestPropertyWriter::SOpen a = p.Begin( "Name", CTestType( "NameProperty" ) ); writer.names.WriteName( body, "Rough" ); p.End( a );
            a = p.Begin( "Association", CTestType( "ByteProperty", CTestType( "EMaterialParameterAssociation" ) ) ); writer.names.WriteName( body, "LayerParameter" ); p.End( a );
            a = p.Begin( "Index", CTestType( "IntProperty" ) ); body.I32( 1 ); p.End( a );
            p.None();
        }
        p.End( info );
        CTestPropertyWriter::SOpen value = p.Begin( "ParameterValue", CTestType( "FloatProperty" ) );
        body.F32( 0.6f );
        p.End( value );
        p.None();
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );

    o = p.Begin( "StaticParametersRuntime", StructType( "StaticParameterSetRuntimeData" ) );
    {
        CTestPropertyWriter::SOpen layers = p.Begin( "MaterialLayers", StructType( "MaterialLayersFunctionsRuntimeData" ) );
        {
            CTestPropertyWriter::SOpen a = p.Begin( "Layers", CTestType( "ArrayProperty", CTestType( "ObjectProperty" ) ) );
            body.I32( 2 ); body.I32( layerA ); body.I32( layerB );
            p.End( a );
            a = p.Begin( "Blends", CTestType( "ArrayProperty", CTestType( "ObjectProperty" ) ) );
            body.I32( 1 ); body.I32( blend );
            p.End( a );
            if ( !states.empty() )
            {
                a = p.Begin( "LayerStates", CTestType( "ArrayProperty", CTestType( "BoolProperty" ) ) );
                body.I32( (Int32) states.size() );
                for ( size_t i=0; i<states.size(); ++i )
                    body.U8( states[ i ] ? 1 : 0 );
                p.End( a );
            }
            p.None();
        }
        p.End( layers );
        p.None();
    }
    p.End( o );
    p.None();
    writer.AddExport( instanceClass, 0, "MI_Layered", body );
    writer.Build( bytes );
}


/*-------------------------------------------------------------------------*/

/** The atlas /Game/Curves/CA_Atlas with the rows C_Red (index 0) and C_Blue (index 1), TextureHeight 4 */
static void
BuildRowAtlasPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Curves/CA_Atlas";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 atlasClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "CurveLinearColorAtlas" );
    const Int32 redPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Curves/C_Red" );
    const Int32 red = writer.AddImport( "/Script/Engine", "CurveLinearColor", redPackage, "C_Red" );
    const Int32 bluePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Curves/C_Blue" );
    const Int32 blue = writer.AddImport( "/Script/Engine", "CurveLinearColor", bluePackage, "C_Blue" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "GradientCurves", CTestType( "ArrayProperty", CTestType( "ObjectProperty" ) ) );
    body.I32( 2 ); body.I32( red ); body.I32( blue );
    p.End( o );
    o = p.Begin( "TextureHeight", CTestType( "IntProperty" ) );
    body.I32( 4 );
    p.End( o );
    p.None();
    writer.AddExport( atlasClass, 0, "CA_Atlas", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** The master /Game/Materials/M_Atlas with a CurveAtlasRowParameter "Row" of the atlas CA_Atlas and the curve 'curve' */
static void
BuildAtlasMasterPackage( const char* curve, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, 522, 1009 );
    writer.packageName = "/Game/Materials/M_Atlas";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Material" );
    const Int32 rowClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialExpressionCurveAtlasRowParameter" );
    const Int32 atlasPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Curves/CA_Atlas" );
    const Int32 atlas = writer.AddImport( "/Script/Engine", "CurveLinearColorAtlas", atlasPackage, "CA_Atlas" );
    const Int32 curvePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, CORE::CString( "/Game/Curves/" ) + curve );
    const Int32 curveObject = writer.AddImport( "/Script/Engine", "CurveLinearColor", curvePackage, curve );

    CTestByteWriter material;
    writer.BeginBody( material );
    CTestPropertyWriter m( material, writer.names, writer.ue4, writer.ue5 );
    m.None();
    const Int32 materialExport = writer.AddExport( materialClass, 0, "M_Atlas", material );

    CTestByteWriter row;
    writer.BeginBody( row );
    CTestPropertyWriter p( row, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "ParameterName", CTestType( "NameProperty" ) );
    writer.names.WriteName( row, "Row" );
    p.End( o );
    o = p.Begin( "Atlas", CTestType( "ObjectProperty" ) );
    row.I32( atlas );
    p.End( o );
    o = p.Begin( "Curve", CTestType( "ObjectProperty" ) );
    row.I32( curveObject );
    p.End( o );
    p.None();
    writer.AddExport( rowClass, materialExport, "MaterialExpressionCurveAtlasRowParameter_0", row );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** An entry of the static switches of a material instance */
class CTestStaticSwitch
{
    public:

    CORE::CString name;
    bool value;
    bool isOverridden;

    CTestStaticSwitch( const char* switchName, bool switchValue, bool overridden ) : name( switchName ), value( switchValue ), isOverridden( overridden ) {}
};

/** The place of the static switches of a material instance, which differs between the engine versions */
enum TStaticSwitchPlace
{
    STATICSWITCHES_OF_INSTANCE = 0,     /**< StaticParameters of the instance, before UE 5.1 */
    STATICSWITCHES_OF_EDITOR_DATA,      /**< StaticParameters of the editor-only data object of the instance, UE 5.1 */
    STATICSWITCHES_OF_RUNTIME_DATA      /**< StaticParametersRuntime of the instance, UE 5.2 and later */
};

/** Writes a static parameter set with one static switch per name; one without a value has no Value property */
static void
WriteStaticSwitches( CTestPackageWriter& writer, CTestByteWriter& body, CTestPropertyWriter& p, const char* property, const char* structName, const GUCEF::vector< CTestStaticSwitch >& switches )
{
    CTestPropertyWriter::SOpen set = p.Begin( property, StructType( structName ) );
    CTestPropertyWriter::SOpen list = p.Begin( "StaticSwitchParameters", CTestType( "ArrayProperty", StructType( "StaticSwitchParameter" ) ) );
    body.I32( (Int32) switches.size() );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "StaticSwitchParameters", "StaticSwitchParameter" );
    for ( size_t i=0; i<switches.size(); ++i )
    {
        if ( switches[ i ].value )
            p.End( p.Begin( "Value", CTestType( "BoolProperty" ), true ) );
        CTestPropertyWriter::SOpen info = p.Begin( "ParameterInfo", StructType( "MaterialParameterInfo" ) );
        CTestPropertyWriter::SOpen name = p.Begin( "Name", CTestType( "NameProperty" ) );
        writer.names.WriteName( body, switches[ i ].name );
        p.End( name );
        p.None();
        p.End( info );
        if ( switches[ i ].isOverridden )
            p.End( p.Begin( "bOverride", CTestType( "BoolProperty" ), true ) );
        p.None();
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( list );
    p.None();
    p.End( set );
}

/** The package of the material instance /Game/Materials/'name' of 'parentName' with static switches in the form of an engine version */
static void
BuildSwitchInstancePackage( const char* name, const char* parentName, TStaticSwitchPlace place, const GUCEF::vector< CTestStaticSwitch >& switches, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( STATICSWITCHES_OF_INSTANCE == place ? -7 : ( STATICSWITCHES_OF_EDITOR_DATA == place ? -8 : -9 ), 522,
                               STATICSWITCHES_OF_INSTANCE == place ? 0 : ( STATICSWITCHES_OF_EDITOR_DATA == place ? 1008 : 1017 ) );
    writer.packageName = CORE::CString( "/Game/Materials/" ) + name;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 instanceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialInstanceConstant" );
    const Int32 editorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MaterialInstanceEditorOnlyData" );
    const Int32 parentPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, CORE::CString( "/Game/Materials/" ) + parentName );
    const Int32 parent = writer.AddImport( "/Script/Engine", "MaterialInstanceConstant", parentPackage, parentName );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Parent", CTestType( "ObjectProperty" ) );
    body.I32( parent );
    p.End( o );
    if ( STATICSWITCHES_OF_INSTANCE == place )
        WriteStaticSwitches( writer, body, p, "StaticParameters", "StaticParameterSet", switches );
    if ( STATICSWITCHES_OF_RUNTIME_DATA == place )
        WriteStaticSwitches( writer, body, p, "StaticParametersRuntime", "StaticParameterSetRuntimeData", switches );
    p.None();
    const Int32 instance = writer.AddExport( instanceClass, 0, name, body );

    if ( STATICSWITCHES_OF_INSTANCE != place )
    {
        CTestByteWriter editor;
        writer.BeginBody( editor );
        CTestPropertyWriter e( editor, writer.names, writer.ue4, writer.ue5 );
        if ( STATICSWITCHES_OF_EDITOR_DATA == place )
            WriteStaticSwitches( writer, editor, e, "StaticParameters", "StaticParameterSetEditorOnlyData", switches );
        e.None();
        writer.AddExport( editorClass, instance, CORE::CString( name ) + "EditorOnlyData", editor );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Takes one channel of the output of a link, 0 to 3 for red to alpha */
static void
MaskChannel( CUnrealMaterialGraph::SNode& node, const char* key, UInt32 channel )
{GUCEF_TRACE;

    CUnrealMaterialGraph::SLink& link = node.inputs[ key ];
    link.masked = true;
    link.components[ channel ] = true;
}

/** A texture parameter; the graph names a default texture, the material may name another */
static void
AddTexture( CUnrealResolvedMaterial& material, Int32 index, const char* parameter, const char* object )
{GUCEF_TRACE;

    CUnrealMaterialGraph::SNode& sample = AddExpression( material.graph, index, "TextureSampleParameter2D" );
    SetProperty( sample, "ParameterName", CORE::CString( parameter ) );
    SetObjectProperty( sample, "Texture", "/Game/Textures/T_Default.T_Default" );
    material.textures[ parameter ] = object;
}

/** The slots that are recorded for the texture of a parameter, empty when it has none */
static CORE::CString
SlotOf( const CAssetMaterial& material, const char* parameter )
{GUCEF_TRACE;

    const CORE::CDataNode* entry = material.source.textures.FindChild( parameter );
    return GUCEF_NULL != entry ? entry->GetAttributeValue( "slot" ).AsString() : CORE::CString();
}

/** The channel 'target' of the texture that is built for a slot: its source, its channel, scale and bias */
static bool
IsBuiltFrom( const CAssetMaterial& material, const char* slot, UInt32 target, const char* object, UInt32 channel, Float32 scale, Float32 bias )
{GUCEF_TRACE;

    for ( CORE::CDataNode::const_iterator e = material.source.textures.ConstBegin(); e != material.source.textures.ConstEnd(); ++e )
    {
        const CORE::CDataNode* channels = (*e)->FindChild( "channels" );
        if ( GUCEF_NULL == channels || (*e)->GetAttributeValue( "slot" ).AsString() != slot )
            continue;
        for ( CORE::CDataNode::const_iterator c = channels->ConstBegin(); c != channels->ConstEnd(); ++c )
            if ( (*c)->GetAttributeValue( "target" ).AsUInt32( 9 ) == target )
                return (*c)->GetAttributeValue( "object" ).AsString() == object && (*c)->GetAttributeValue( "channel" ).AsUInt32( 0 ) == channel &&
                       Near( (*c)->GetAttributeValue( "scale" ).AsFloat32( 0.0f ), scale ) && Near( (*c)->GetAttributeValue( "bias" ).AsFloat32( 0.0f ), bias );
    }
    return false;
}

static bool
HasReportText( const CConversionReport& report, const char* text )
{GUCEF_TRACE;

    for ( size_t e=0; e<report.GetEntries().size(); ++e )
        for ( size_t i=0; i<report.GetEntries()[ e ].items.size(); ++i )
            if ( report.GetEntries()[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                return true;
    return false;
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

/*-------------------------------------------------------------------------*/

/** Lowers the material and evaluates one IR output on the CPU; false when the lowering fails */
static bool
LowerAndEvaluateOutput( const CUnrealResolvedMaterial& material, const char* output, Float32 out[ 4 ], UInt32& width, CORE::CString::StringSet* unsupported = GUCEF_NULL )
{
    CUnrealMaterialLowering lowering( material );
    MATERIAL::CMaterialGraph graph;
    const bool lowered = lowering.Lower( graph );
    if ( GUCEF_NULL != unsupported )
        *unsupported = lowering.GetUnsupported();
    if ( !lowered )
        return false;
    CUvTextures textures;
    MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
    const CUnrealMaterialLowering::TValueMap& values = lowering.GetParameterValues();
    for ( CUnrealMaterialLowering::TValueMap::const_iterator i = values.begin(); i != values.end(); ++i )
        evaluator.SetParameter( (*i).first, &(*i).second[ 0 ], (UInt32) (*i).second.size() );
    MATERIAL::CMaterialGraphEvaluator::SContext context;
    return evaluator.Evaluate( output, context, out, width ) && evaluator.GetProblems().empty();
}

/*-------------------------------------------------------------------------*/

static bool
Mentions( const CORE::CString::StringSet& names, const char* text )
{
    for ( CORE::CString::StringSet::const_iterator u = names.begin(); u != names.end(); ++u )
        if ( (*u).HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** A layer function: SetMaterialAttributes( its bundle input, Roughness = parameter 'Rough' (default 'rough'), BaseColor = colour [, Metallic = metallic] ) */
static void
AddLayerFunction( CUnrealResolvedMaterial& material, const char* path, Float32 rough, Float32 r, Float32 g, Float32 b, bool setsMetallic, Float32 metallic )
{
    CUnrealMaterialGraph& f = material.graph.functions[ path ];
    f.path = path;
    CUnrealMaterialGraph::SNode& in = AddExpression( f, 1, "FunctionInput" );
    SetProperty( in, "InputName", "Material Attributes" );
    SetProperty( in, "InputType", "FunctionInput_MaterialAttributes" );
    CUnrealMaterialGraph::SNode& parameter = AddExpression( f, 2, "ScalarParameter" );
    SetProperty( parameter, "ParameterName", "Rough" );
    SetProperty( parameter, "DefaultValue", rough );
    AddConstant3( f, 3, r, g, b );
    AddScalar( f, 5, metallic );
    CUnrealMaterialGraph::SNode& set = AddExpression( f, 4, "SetMaterialAttributes" );
    Connect( set, "Inputs[0]", 1 );
    Connect( set, "Inputs[1]", 2 );
    Connect( set, "Inputs[2]", 3 );
    CORE::CDataNode* types = set.properties.AddChild( "AttributeSetTypes", GUCEF_DATATYPE_ARRAY );
    types->AddChild( CORE::CString::Empty )->SetValue( CUnrealMaterialAttributes::GuidOf( "Roughness" ) );
    types->AddChild( CORE::CString::Empty )->SetValue( CUnrealMaterialAttributes::GuidOf( "BaseColor" ) );
    if ( setsMetallic )
    {
        Connect( set, "Inputs[3]", 5 );
        types->AddChild( CORE::CString::Empty )->SetValue( CUnrealMaterialAttributes::GuidOf( "Metallic" ) );
    }
    CUnrealMaterialGraph::SNode& out = AddExpression( f, 6, "FunctionOutput" );
    SetProperty( out, "OutputName", "Result" );
    Connect( out, "A", 4 );
}

/*-------------------------------------------------------------------------*/

/** A blend function: lerp( A, B, alpha ) of the inputs named 'first' (A) and 'second' (B) */
static void
AddBlendFunction( CUnrealResolvedMaterial& material, const char* path, const char* first, const char* second, Float32 alpha )
{
    CUnrealMaterialGraph& f = material.graph.functions[ path ];
    f.path = path;
    CUnrealMaterialGraph::SNode& a = AddExpression( f, 1, "FunctionInput" );
    SetProperty( a, "InputName", first );
    SetProperty( a, "InputType", "FunctionInput_MaterialAttributes" );
    CUnrealMaterialGraph::SNode& b = AddExpression( f, 2, "FunctionInput" );
    SetProperty( b, "InputName", second );
    SetProperty( b, "InputType", "FunctionInput_MaterialAttributes" );
    AddScalar( f, 3, alpha );
    CUnrealMaterialGraph::SNode& blend = AddExpression( f, 4, "BlendMaterialAttributes" );
    Connect( blend, "A", 1 );
    Connect( blend, "B", 2 );
    Connect( blend, "Alpha", 3 );
    CUnrealMaterialGraph::SNode& out = AddExpression( f, 5, "FunctionOutput" );
    SetProperty( out, "OutputName", "Result" );
    Connect( out, "A", 4 );
}

/*-------------------------------------------------------------------------*/

static void
SetStack( CUnrealResolvedMaterial& material, const char* blend )
{
    AddExpression( material.graph, 1, "MaterialAttributeLayers" );
    SetOutput( material.graph, "MaterialAttributes", 1 );
    material.layerStack.layers.push_back( "/Game/Layers/ML_A.ML_A" );
    material.layerStack.layers.push_back( "/Game/Layers/ML_B.ML_B" );
    material.layerStack.blends.push_back( blend );
}


/*-------------------------------------------------------------------------*/

/** Textures by name: a path with "Red" is red, any other blue */
class CColourTextures : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString& objectPath, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        const bool red = objectPath.HasSubstr( "Red" ) >= 0;
        rgba[ 0 ] = red ? 1.0f : 0.0f; rgba[ 1 ] = 0.0f; rgba[ 2 ] = red ? 0.0f : 1.0f; rgba[ 3 ] = 1.0f;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Evaluates a material output with the Unreal evaluator; false when it refuses (the names in 'unsupported') */
static bool
EvaluateOutput( const CUnrealResolvedMaterial& material, const char* output, Float32 out[ 4 ], UInt32& width, CORE::CString::StringSet* unsupported = GUCEF_NULL )
{
    CColourTextures textures;
    CUnrealMaterialGraphEvaluator evaluator( material, textures );
    CUnrealMaterialGraphEvaluator::SValue value;
    const bool ok = evaluator.Evaluate( output, 0.5f, 0.5f, value );
    if ( GUCEF_NULL != unsupported )
        *unsupported = evaluator.GetUnsupported();
    width = value.count;
    for ( UInt32 c=0; c<4; ++c )
        out[ c ] = value.Get( c );
    return ok;
}

/*-------------------------------------------------------------------------*/

/**
 *  A layer function that sets the Roughness to the output of the function 'inner' of the pack (a call that gives the
 *  parameter 'Inner' of that function), the BaseColor to a sample of the texture parameter 'Tex' times a colour the
 *  switch 'Pick' selects (red when the switch is on, else white) and passes its bundle input through
 */
static void
AddParameterLayerFunction( CUnrealResolvedMaterial& material, const char* path, const char* inner )
{
    CUnrealMaterialGraph& f = material.graph.functions[ path ];
    f.path = path;
    CUnrealMaterialGraph::SNode& in = AddExpression( f, 1, "FunctionInput" );
    SetProperty( in, "InputName", "Material Attributes" );
    SetProperty( in, "InputType", "FunctionInput_MaterialAttributes" );
    CUnrealMaterialGraph::SNode& call = AddExpression( f, 2, "MaterialFunctionCall" );
    SetObjectProperty( call, "MaterialFunction", inner );
    CUnrealMaterialGraph::SNode& sample = AddExpression( f, 3, "TextureSampleParameter2D" );
    SetProperty( sample, "ParameterName", "Tex" );
    SetObjectProperty( sample, "Texture", "/Game/Textures/T_Default.T_Default" );
    AddConstant3( f, 4, 1.0f, 1.0f, 1.0f );
    AddConstant3( f, 5, 1.0f, 0.0f, 0.0f );
    CUnrealMaterialGraph::SNode& pick = AddExpression( f, 6, "StaticSwitchParameter" );
    SetProperty( pick, "ParameterName", "Pick" );
    SetProperty( pick, "DefaultValue", false );
    Connect( pick, "A", 5 );
    Connect( pick, "B", 4 );
    CUnrealMaterialGraph::SNode& colour = AddExpression( f, 7, "Multiply" );
    Connect( colour, "A", 3 );
    MaskRgb( colour, "A" );
    Connect( colour, "B", 6 );
    MaskRgb( colour, "B" );
    CUnrealMaterialGraph::SNode& set = AddExpression( f, 8, "SetMaterialAttributes" );
    Connect( set, "Inputs[0]", 1 );
    Connect( set, "Inputs[1]", 2 );
    Connect( set, "Inputs[2]", 7 );
    CORE::CDataNode* types = set.properties.AddChild( "AttributeSetTypes", GUCEF_DATATYPE_ARRAY );
    types->AddChild( CORE::CString::Empty )->SetValue( CUnrealMaterialAttributes::GuidOf( "Roughness" ) );
    types->AddChild( CORE::CString::Empty )->SetValue( CUnrealMaterialAttributes::GuidOf( "BaseColor" ) );
    CUnrealMaterialGraph::SNode& out = AddExpression( f, 9, "FunctionOutput" );
    SetProperty( out, "OutputName", "Result" );
    Connect( out, "A", 8 );
}

/*-------------------------------------------------------------------------*/

/** A function of the pack that gives the scalar parameter 'Inner' (default 'value') */
static void
AddInnerFunction( CUnrealResolvedMaterial& material, const char* path, Float32 value )
{
    CUnrealMaterialGraph& f = material.graph.functions[ path ];
    f.path = path;
    CUnrealMaterialGraph::SNode& parameter = AddExpression( f, 1, "ScalarParameter" );
    SetProperty( parameter, "ParameterName", "Inner" );
    SetProperty( parameter, "DefaultValue", value );
    CUnrealMaterialGraph::SNode& out = AddExpression( f, 2, "FunctionOutput" );
    SetProperty( out, "OutputName", "Result" );
    Connect( out, "A", 1 );
}

/*-------------------------------------------------------------------------*/

static void
PerformUnrealMaterialLayerStackTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a layer stack blends layer 1 over layer 0 with the blend function, parameters by layer association" )
    try
    {
        // the blend names its inputs: A is the bottom layer, B the top layer
        CUnrealResolvedMaterial material;
        AddLayerFunction( material, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( material, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( material, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.25f );
        SetStack( material, "/Game/Layers/MLB_Mix.MLB_Mix" );
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;
        // defaults: the layers have their own default of the parameter with the same name
        ASSERT_TRUE( LowerAndEvaluateOutput( material, "roughness", out, width ) && 1 == width && Near( out[ 0 ], 0.2f + 0.25f * ( 0.8f - 0.2f ) ) );
        ASSERT_TRUE( LowerAndEvaluateOutput( material, "baseColor", out, width ) && 3 == width && NearVector( out, 0.75f, 0.0f, 0.25f ) );
        // the instance sets the parameter of layer 1 only
        material.scalars[ "Rough@L1" ] = 0.6;
        ASSERT_TRUE( LowerAndEvaluateOutput( material, "roughness", out, width ) && Near( out[ 0 ], 0.2f + 0.25f * ( 0.6f - 0.2f ) ) );
        material.scalars[ "Rough@L0" ] = 0.4;
        ASSERT_TRUE( LowerAndEvaluateOutput( material, "roughness", out, width ) && Near( out[ 0 ], 0.4f + 0.25f * ( 0.6f - 0.4f ) ) );
        // a parameter of the plain name is no parameter of a layer
        material.scalars.clear();
        material.scalars[ "Rough" ] = 0.9;
        ASSERT_TRUE( LowerAndEvaluateOutput( material, "roughness", out, width ) && Near( out[ 0 ], 0.2f + 0.25f * ( 0.8f - 0.2f ) ) );

        // the names decide, not the order of the inputs: the same blend with A = top and B = bottom
        CUnrealResolvedMaterial swapped;
        AddLayerFunction( swapped, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( swapped, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( swapped, "/Game/Layers/MLB_Mix.MLB_Mix", "Top Layer", "Bottom Layer", 0.25f );
        SetStack( swapped, "/Game/Layers/MLB_Mix.MLB_Mix" );
        ASSERT_TRUE( LowerAndEvaluateOutput( swapped, "roughness", out, width ) && Near( out[ 0 ], 0.8f + 0.25f * ( 0.2f - 0.8f ) ) );

        // the default stack of the expression when no instance of the chain sets one; states in the editor-only part
        CUnrealResolvedMaterial viaNode;
        AddLayerFunction( viaNode, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( viaNode, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( viaNode, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.25f );
        CUnrealMaterialGraph::SNode& stackNode = AddExpression( viaNode.graph, 1, "MaterialAttributeLayers" );
        SetOutput( viaNode.graph, "MaterialAttributes", 1 );
        CORE::CDataNode* defaults = stackNode.properties.AddChild( "DefaultLayers" );
        defaults->AddChild( "Layers", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty )->SetAttribute( "path", CORE::CString( "/Game/Layers/ML_A.ML_A" ) );
        defaults->FindChild( "Layers" )->AddChild( CORE::CString::Empty )->SetAttribute( "path", CORE::CString( "/Game/Layers/ML_B.ML_B" ) );
        defaults->AddChild( "Blends", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty )->SetAttribute( "path", CORE::CString( "/Game/Layers/MLB_Mix.MLB_Mix" ) );
        ASSERT_TRUE( LowerAndEvaluateOutput( viaNode, "roughness", out, width ) && Near( out[ 0 ], 0.2f + 0.25f * ( 0.8f - 0.2f ) ) );
        CORE::CDataNode* states = defaults->AddChild( "EditorOnly" )->AddChild( "LayerStates", GUCEF_DATATYPE_ARRAY );
        states->AddChild( CORE::CString::Empty )->SetValue( true );
        states->AddChild( CORE::CString::Empty )->SetValue( false );
        CUnrealResolvedMaterial::SLayerStack read;
        ASSERT_TRUE( CUnrealResolvedMaterial::ReadLayerStack( *defaults, read ) );
        ASSERT_TRUE( 2 == read.layers.size() && 1 == read.blends.size() && read.IsVisible( 0 ) && !read.IsVisible( 1 ) );
        ASSERT_TRUE( LowerAndEvaluateOutput( viaNode, "roughness", out, width ) && Near( out[ 0 ], 0.2f ) );

        // a layer that is not visible is not part of the stack
        material.scalars.clear();
        material.layerStack.visible.push_back( true );
        material.layerStack.visible.push_back( false );
        ASSERT_TRUE( LowerAndEvaluateOutput( material, "roughness", out, width ) && Near( out[ 0 ], 0.2f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: what the layer stack does not verify is named: connected input pin, unnamed blend inputs, layer inputs passed through, missing functions" )
    try
    {
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;
        CORE::CString::StringSet names;

        // a blend function whose inputs name neither layer
        CUnrealResolvedMaterial unnamed;
        AddLayerFunction( unnamed, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( unnamed, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( unnamed, "/Game/Layers/MLB_Mix.MLB_Mix", "Base", "Layer", 0.25f );
        SetStack( unnamed, "/Game/Layers/MLB_Mix.MLB_Mix" );
        ASSERT_FALSE( LowerAndEvaluateOutput( unnamed, "roughness", out, width, &names ) );
        ASSERT_TRUE( Mentions( names, "names neither the top nor the bottom layer" ) );

        // the Input pin of the stack expression is piped to every layer: layer 1 passes the metallic of its input through
        CUnrealResolvedMaterial connected;
        AddLayerFunction( connected, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, true, 0.7f );
        AddLayerFunction( connected, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( connected, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.25f );
        SetStack( connected, "/Game/Layers/MLB_Mix.MLB_Mix" );
        CUnrealMaterialGraph::SNode& bundle = AddExpression( connected.graph, 2, "SetMaterialAttributes" );
        AddScalar( connected.graph, 3, 0.4f );
        Connect( bundle, "Inputs[1]", 3 );
        bundle.properties.AddChild( "AttributeSetTypes", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty )->SetValue( CUnrealMaterialAttributes::GuidOf( "Metallic" ) );
        Connect( connected.graph.nodes[ 1 ], "Input", 2 );
        ASSERT_TRUE( LowerAndEvaluateOutput( connected, "metallic", out, width, &names ) );
        ASSERT_TRUE( out[ 0 ] > 0.6249f && out[ 0 ] < 0.6251f );        // 0.7 * 0.75 + 0.4 * 0.25
        ASSERT_TRUE( LowerAndEvaluateOutput( connected, "roughness", out, width ) );
        ASSERT_TRUE( out[ 0 ] > 0.3499f && out[ 0 ] < 0.3501f );

        // without an Input pin the input of a layer takes its preview: layer 1 passes metallic 0
        CUnrealResolvedMaterial passed;
        AddLayerFunction( passed, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, true, 0.7f );
        AddLayerFunction( passed, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( passed, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.25f );
        SetStack( passed, "/Game/Layers/MLB_Mix.MLB_Mix" );
        ASSERT_TRUE( LowerAndEvaluateOutput( passed, "metallic", out, width ) );
        ASSERT_TRUE( out[ 0 ] > 0.5249f && out[ 0 ] < 0.5251f );        // 0.7 * 0.75

        // the blend function is not in the pack
        CUnrealResolvedMaterial missing;
        AddLayerFunction( missing, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( missing, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        SetStack( missing, "/Game/Layers/MLB_Gone.MLB_Gone" );
        ASSERT_FALSE( LowerAndEvaluateOutput( missing, "roughness", out, width, &names ) );
        ASSERT_TRUE( Mentions( names, "MLB_Gone is not in the pack" ) );

        // a stack expression without a stack
        CUnrealResolvedMaterial empty;
        AddExpression( empty.graph, 1, "MaterialAttributeLayers" );
        SetOutput( empty.graph, "MaterialAttributes", 1 );
        ASSERT_FALSE( LowerAndEvaluateOutput( empty, "roughness", out, width, &names ) );
        ASSERT_TRUE( Mentions( names, "material layer stack without layers" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the Unreal evaluator walks the layer stack as the lowering does: blend by input name, layer parameters, visibility, default stack" )
    try
    {
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;
        CUnrealResolvedMaterial material;
        AddLayerFunction( material, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( material, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( material, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.25f );
        SetStack( material, "/Game/Layers/MLB_Mix.MLB_Mix" );
        ASSERT_TRUE( EvaluateOutput( material, "Roughness", out, width ) && 1 == width && Near( out[ 0 ], 0.2f + 0.25f * ( 0.8f - 0.2f ) ) );
        ASSERT_TRUE( EvaluateOutput( material, "BaseColor", out, width ) && 3 == width && NearVector( out, 0.75f, 0.0f, 0.25f ) );
        ASSERT_TRUE( SameOutput( material, "Roughness", "roughness", 0.5f, 0.5f ) && SameOutput( material, "BaseColor", "baseColor", 0.5f, 0.5f ) );

        // parameters by association: the plain name is no parameter of a layer
        material.scalars[ "Rough@L1" ] = 0.6;
        ASSERT_TRUE( EvaluateOutput( material, "Roughness", out, width ) && Near( out[ 0 ], 0.2f + 0.25f * ( 0.6f - 0.2f ) ) );
        material.scalars[ "Rough@L0" ] = 0.4;
        ASSERT_TRUE( EvaluateOutput( material, "Roughness", out, width ) && Near( out[ 0 ], 0.4f + 0.25f * ( 0.6f - 0.4f ) ) );
        ASSERT_TRUE( SameOutput( material, "Roughness", "roughness", 0.5f, 0.5f ) );
        material.scalars.clear();
        material.scalars[ "Rough" ] = 0.9;
        ASSERT_TRUE( EvaluateOutput( material, "Roughness", out, width ) && Near( out[ 0 ], 0.2f + 0.25f * ( 0.8f - 0.2f ) ) );

        // the names decide, not the order of the inputs
        CUnrealResolvedMaterial swapped;
        AddLayerFunction( swapped, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( swapped, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( swapped, "/Game/Layers/MLB_Mix.MLB_Mix", "Top Layer", "Bottom Layer", 0.25f );
        SetStack( swapped, "/Game/Layers/MLB_Mix.MLB_Mix" );
        ASSERT_TRUE( EvaluateOutput( swapped, "Roughness", out, width ) && Near( out[ 0 ], 0.8f + 0.25f * ( 0.2f - 0.8f ) ) );

        // the default stack of the expression, its states, and a layer that is not visible
        CUnrealResolvedMaterial viaNode;
        AddLayerFunction( viaNode, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( viaNode, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( viaNode, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.25f );
        CUnrealMaterialGraph::SNode& stackNode = AddExpression( viaNode.graph, 1, "MaterialAttributeLayers" );
        SetOutput( viaNode.graph, "MaterialAttributes", 1 );
        CORE::CDataNode* defaults = stackNode.properties.AddChild( "DefaultLayers" );
        defaults->AddChild( "Layers", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty )->SetAttribute( "path", CORE::CString( "/Game/Layers/ML_A.ML_A" ) );
        defaults->FindChild( "Layers" )->AddChild( CORE::CString::Empty )->SetAttribute( "path", CORE::CString( "/Game/Layers/ML_B.ML_B" ) );
        defaults->AddChild( "Blends", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty )->SetAttribute( "path", CORE::CString( "/Game/Layers/MLB_Mix.MLB_Mix" ) );
        ASSERT_TRUE( EvaluateOutput( viaNode, "Roughness", out, width ) && Near( out[ 0 ], 0.2f + 0.25f * ( 0.8f - 0.2f ) ) );
        CORE::CDataNode* states = defaults->AddChild( "EditorOnly" )->AddChild( "LayerStates", GUCEF_DATATYPE_ARRAY );
        states->AddChild( CORE::CString::Empty )->SetValue( true );
        states->AddChild( CORE::CString::Empty )->SetValue( false );
        ASSERT_TRUE( EvaluateOutput( viaNode, "Roughness", out, width ) && Near( out[ 0 ], 0.2f ) );
        material.scalars.clear();
        material.layerStack.visible.push_back( true );
        material.layerStack.visible.push_back( false );
        ASSERT_TRUE( EvaluateOutput( material, "Roughness", out, width ) && Near( out[ 0 ], 0.2f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the Unreal evaluator gives every use of one function in a stack its own parameters (called function, texture, static switch), three layers" )
    try
    {
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;
        // one layer function used for layers 0 and 2, a function of the pack called from it, the blend of layer 1 and 2 the same function
        CUnrealResolvedMaterial material;
        AddInnerFunction( material, "/Game/Layers/MF_Inner.MF_Inner", 0.1f );
        AddParameterLayerFunction( material, "/Game/Layers/ML_P.ML_P", "/Game/Layers/MF_Inner.MF_Inner" );
        AddBlendFunction( material, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.5f );
        AddExpression( material.graph, 1, "MaterialAttributeLayers" );
        SetOutput( material.graph, "MaterialAttributes", 1 );
        material.layerStack.layers.push_back( "/Game/Layers/ML_P.ML_P" );
        material.layerStack.layers.push_back( "/Game/Layers/ML_P.ML_P" );
        material.layerStack.layers.push_back( "/Game/Layers/ML_P.ML_P" );
        material.layerStack.blends.push_back( "/Game/Layers/MLB_Mix.MLB_Mix" );
        material.layerStack.blends.push_back( "/Game/Layers/MLB_Mix.MLB_Mix" );
        material.scalars[ "Inner@L0" ] = 0.2;
        material.scalars[ "Inner@L1" ] = 0.6;
        material.scalars[ "Inner@L2" ] = 1.0;
        material.textures[ "Tex@L0" ] = "/Game/T_Red.T_Red";
        material.textures[ "Tex@L1" ] = "/Game/T_Blue.T_Blue";
        material.textures[ "Tex@L2" ] = "/Game/T_Blue.T_Blue";
        // ( ( L0 + L1 ) / 2 + L2 ) / 2
        ASSERT_TRUE( EvaluateOutput( material, "Roughness", out, width ) && Near( out[ 0 ], ( ( 0.2f + 0.6f ) * 0.5f + 1.0f ) * 0.5f ) );
        // base colour: L0 red, L1 blue, L2 blue, the static switch off (white): ( ( red + blue ) / 2 + blue ) / 2
        ASSERT_TRUE( EvaluateOutput( material, "BaseColor", out, width ) && NearVector( out, 0.25f, 0.0f, 0.75f ) );
        // the switch of layer 0 on: its red texture times red stays red
        material.switches[ "Pick@L0" ] = true;
        ASSERT_TRUE( EvaluateOutput( material, "BaseColor", out, width ) && NearVector( out, 0.25f, 0.0f, 0.75f ) );
        material.switches[ "Pick@L1" ] = true;
        // and the switch of layer 1: its blue texture times red is black
        ASSERT_TRUE( EvaluateOutput( material, "BaseColor", out, width ) && NearVector( out, 0.25f, 0.0f, 0.5f ) );
        // a global value for a parameter of a layer does not apply (the layer takes its own association only)
        material.scalars[ "Inner" ] = 0.9;
        material.scalars.erase( "Inner@L1" );
        ASSERT_TRUE( EvaluateOutput( material, "Roughness", out, width ) && Near( out[ 0 ], ( ( 0.2f + 0.1f ) * 0.5f + 1.0f ) * 0.5f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the Unreal evaluator names what the layer stack does not verify, as the lowering does" )
    try
    {
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;
        CORE::CString::StringSet names;

        CUnrealResolvedMaterial unnamed;
        AddLayerFunction( unnamed, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( unnamed, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( unnamed, "/Game/Layers/MLB_Mix.MLB_Mix", "Base", "Layer", 0.25f );
        SetStack( unnamed, "/Game/Layers/MLB_Mix.MLB_Mix" );
        ASSERT_FALSE( EvaluateOutput( unnamed, "Roughness", out, width, &names ) );
        ASSERT_TRUE( Mentions( names, "names neither the top nor the bottom layer" ) );

        // the Input pin of the stack expression is piped to every layer: layer 1 passes the metallic of its input through
        CUnrealResolvedMaterial connected;
        AddLayerFunction( connected, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, true, 0.7f );
        AddLayerFunction( connected, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( connected, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.25f );
        SetStack( connected, "/Game/Layers/MLB_Mix.MLB_Mix" );
        CUnrealMaterialGraph::SNode& bundle = AddExpression( connected.graph, 2, "SetMaterialAttributes" );
        AddScalar( connected.graph, 3, 0.4f );
        Connect( bundle, "Inputs[1]", 3 );
        bundle.properties.AddChild( "AttributeSetTypes", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty )->SetValue( CUnrealMaterialAttributes::GuidOf( "Metallic" ) );
        Connect( connected.graph.nodes[ 1 ], "Input", 2 );
        ASSERT_TRUE( EvaluateOutput( connected, "Metallic", out, width, &names ) );
        ASSERT_TRUE( out[ 0 ] > 0.6249f && out[ 0 ] < 0.6251f );        // 0.7 * 0.75 + 0.4 * 0.25
        ASSERT_TRUE( EvaluateOutput( connected, "Roughness", out, width ) );
        ASSERT_TRUE( out[ 0 ] > 0.3499f && out[ 0 ] < 0.3501f );

        // without an Input pin the input of a layer takes its preview: layer 1 passes metallic 0
        CUnrealResolvedMaterial passed;
        AddLayerFunction( passed, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, true, 0.7f );
        AddLayerFunction( passed, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        AddBlendFunction( passed, "/Game/Layers/MLB_Mix.MLB_Mix", "Bottom Layer", "Top Layer", 0.25f );
        SetStack( passed, "/Game/Layers/MLB_Mix.MLB_Mix" );
        ASSERT_TRUE( EvaluateOutput( passed, "Metallic", out, width ) );
        ASSERT_TRUE( out[ 0 ] > 0.5249f && out[ 0 ] < 0.5251f );        // 0.7 * 0.75

        CUnrealResolvedMaterial missing;
        AddLayerFunction( missing, "/Game/Layers/ML_A.ML_A", 0.2f, 1.0f, 0.0f, 0.0f, false, 0.0f );
        AddLayerFunction( missing, "/Game/Layers/ML_B.ML_B", 0.8f, 0.0f, 0.0f, 1.0f, false, 0.0f );
        SetStack( missing, "/Game/Layers/MLB_Gone.MLB_Gone" );
        ASSERT_FALSE( EvaluateOutput( missing, "Roughness", out, width, &names ) );
        ASSERT_TRUE( Mentions( names, "MLB_Gone is not in the pack" ) );

        CUnrealResolvedMaterial empty;
        AddExpression( empty.graph, 1, "MaterialAttributeLayers" );
        SetOutput( empty.graph, "MaterialAttributes", 1 );
        ASSERT_FALSE( EvaluateOutput( empty, "Roughness", out, width, &names ) );
        ASSERT_TRUE( Mentions( names, "material layer stack without layers" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: an instance with StaticParametersRuntime.MaterialLayers of a synthetic package gives its stack through the importer into scene.materialGraphs" )
    try
    {
        const char* const names[] = { "ML_A", "ML_B" };
        const Float32 roughs[] = { 0.2f, 0.8f };
        CUnrealObjectPathResolver resolver;
        for ( UInt32 i=0; i<2; ++i )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildStackLayerPackage( names[ i ], roughs[ i ], bytes );
            const CORE::CString file = CORE::CString( "layerstack/" ) + names[ i ] + ".uasset";
            ASSERT_TRUE( WriteWorkFile( file, bytes ) );
            resolver.AddPackage( CORE::CString( "/Game/Layers/" ) + names[ i ], WorkVfsPath( file ) );
        }
        GUCEF::vector< UInt8 > bytes;
        BuildStackBlendPackage( false, bytes );
        ASSERT_TRUE( WriteWorkFile( "layerstack/MLB_Mix.uasset", bytes ) );
        resolver.AddPackage( "/Game/Layers/MLB_Mix", WorkVfsPath( "layerstack/MLB_Mix.uasset" ) );
        BuildLayeredMasterPackage( bytes );
        ASSERT_TRUE( WriteWorkFile( "layerstack/M_Layered.uasset", bytes ) );
        resolver.AddPackage( "/Game/Materials/M_Layered", WorkVfsPath( "layerstack/M_Layered.uasset" ) );
        GUCEF::vector< bool > states;
        states.push_back( true );
        states.push_back( true );
        BuildLayeredInstancePackage( states, bytes );
        ASSERT_TRUE( WriteWorkFile( "layerstack/MI_Layered.uasset", bytes ) );
        resolver.AddPackage( "/Game/Materials/MI_Layered", WorkVfsPath( "layerstack/MI_Layered.uasset" ) );

        // the reader: the stack of the instance, the states, the functions of the pack, the parameter of layer 1
        CUnrealResolvedMaterial resolved;
        ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "layerstack/MI_Layered.uasset" ), resolver, resolved ) );
        ASSERT_TRUE( 2 == resolved.layerStack.layers.size() && 1 == resolved.layerStack.blends.size() );
        ASSERT_TRUE( "/Game/Layers/ML_A.ML_A" == resolved.layerStack.layers[ 0 ] && "/Game/Layers/ML_B.ML_B" == resolved.layerStack.layers[ 1 ] );
        ASSERT_TRUE( "/Game/Layers/MLB_Mix.MLB_Mix" == resolved.layerStack.blends[ 0 ] );
        ASSERT_TRUE( 2 == resolved.layerStack.visible.size() && resolved.layerStack.IsVisible( 0 ) && resolved.layerStack.IsVisible( 1 ) );
        ASSERT_TRUE( resolved.graph.functions.end() != resolved.graph.functions.find( "/Game/Layers/ML_A.ML_A" ) );
        ASSERT_TRUE( resolved.graph.functions.end() != resolved.graph.functions.find( "/Game/Layers/MLB_Mix.MLB_Mix" ) );
        ASSERT_TRUE( 1 == resolved.scalars.size() && resolved.HasScalar( "Rough@L1" ) && Near( 0.6f, (Float32) resolved.scalars[ "Rough@L1" ] ) );

        // both evaluators: lerp( layer 0, layer 1, 0.25 ) of the roughness
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;
        const Float32 expected = 0.2f + 0.25f * ( 0.6f - 0.2f );
        ASSERT_TRUE( EvaluateOutput( resolved, "Roughness", out, width ) && Near( out[ 0 ], expected ) );
        ASSERT_TRUE( SameOutput( resolved, "Roughness", "roughness", 0.5f, 0.5f ) );

        // the importer: the graph of the scene and the values of the instance
        CAssetScene scene;
        scene.AddNode( "Root" );
        CConversionReport report;
        ASSERT_TRUE( 0 == CUnrealMaterialImporter::AddMaterialOfPath( "/Game/Materials/MI_Layered.MI_Layered", "Slot", resolver, scene, report ) );
        ASSERT_TRUE( 1 == scene.materialGraphs.size() );
        const CORE::CDataNode* extension = scene.materials[ 0 ].extensions.FindChild( "GUCEF_material_graph" );
        const CORE::CDataNode* values = GUCEF_NULL != extension ? extension->FindChild( "parameters" ) : GUCEF_NULL;
        CORE::CString::StringVector rough1;
        ASSERT_TRUE( GUCEF_NULL != values && values->GetValuesOfChildByName( "Rough@L1", rough1 ) && 1 == rough1.size() && Near( 0.6f, CORE::StringToFloat( rough1[ 0 ], 0.0f ) ) );
        CNoTextures noTextures;
        MATERIAL::CMaterialGraphEvaluator irEvaluator( scene.materialGraphs[ 0 ], noTextures );
        for ( const CORE::CDataNode* v = values->GetFirstChild(); GUCEF_NULL != v; v = v->GetNext() )
        {
            CORE::CString::StringVector list;
            values->GetValuesOfChildByName( v->GetName(), list );
            Float32 numbers[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            for ( size_t i=0; i<list.size() && i<4; ++i )
                numbers[ i ] = CORE::StringToFloat( list[ i ], 0.0f );
            irEvaluator.SetParameter( v->GetName(), numbers, (UInt32) ( list.size() < 4 ? list.size() : 4 ) );
        }
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        ASSERT_TRUE( irEvaluator.Evaluate( "roughness", context, out, width ) && 1 == width && Near( out[ 0 ], expected ) );

        // the states of the stack: layer 1 is not part of it
        states[ 1 ] = false;
        BuildLayeredInstancePackage( states, bytes );
        ASSERT_TRUE( WriteWorkFile( "layerstack/MI_Layered.uasset", bytes ) );
        CUnrealResolvedMaterial hidden;
        ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "layerstack/MI_Layered.uasset" ), resolver, hidden ) );
        ASSERT_TRUE( 2 == hidden.layerStack.visible.size() && hidden.layerStack.IsVisible( 0 ) && !hidden.layerStack.IsVisible( 1 ) );
        ASSERT_TRUE( EvaluateOutput( hidden, "Roughness", out, width ) && Near( out[ 0 ], 0.2f ) );
        ASSERT_TRUE( SameOutput( hidden, "Roughness", "roughness", 0.5f, 0.5f ) );

        // the blend with A = top: the names of its inputs decide
        BuildStackBlendPackage( true, bytes );
        ASSERT_TRUE( WriteWorkFile( "layerstack/MLB_Mix.uasset", bytes ) );
        states[ 1 ] = true;
        BuildLayeredInstancePackage( states, bytes );
        ASSERT_TRUE( WriteWorkFile( "layerstack/MI_Layered.uasset", bytes ) );
        CUnrealResolvedMaterial swapped;
        ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "layerstack/MI_Layered.uasset" ), resolver, swapped ) );
        ASSERT_TRUE( EvaluateOutput( swapped, "Roughness", out, width ) && Near( out[ 0 ], 0.6f + 0.25f * ( 0.2f - 0.6f ) ) );
        ASSERT_TRUE( SameOutput( swapped, "Roughness", "roughness", 0.5f, 0.5f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a curve atlas row parameter of the master takes the row of its curve in the atlas when no instance picks one" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< UInt8 > bytes;
        BuildRowAtlasPackage( bytes );
        ASSERT_TRUE( WriteWorkFile( "atlasrow/CA_Atlas.uasset", bytes ) );
        resolver.AddPackage( "/Game/Curves/CA_Atlas", WorkVfsPath( "atlasrow/CA_Atlas.uasset" ) );
        BuildAtlasMasterPackage( "C_Blue", bytes );
        ASSERT_TRUE( WriteWorkFile( "atlasrow/M_Atlas.uasset", bytes ) );
        resolver.AddPackage( "/Game/Materials/M_Atlas", WorkVfsPath( "atlasrow/M_Atlas.uasset" ) );
        CUnrealResolvedMaterial resolved;
        ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "atlasrow/M_Atlas.uasset" ), resolver, resolved ) );
        // row 1 of 4: ( 1 + 0.5 ) / 4
        ASSERT_TRUE( resolved.atlasRows.end() != resolved.atlasRows.find( "Row" ) && Near( 0.375f, (Float32) resolved.atlasRows[ "Row" ] ) );
        ASSERT_TRUE( "/Game/Curves/CA_Atlas.CA_Atlas" == resolved.atlasPaths[ "Row" ] );

        // a curve that is not a row of the atlas is named
        BuildAtlasMasterPackage( "C_Gone", bytes );
        ASSERT_TRUE( WriteWorkFile( "atlasrow/M_Atlas.uasset", bytes ) );
        CUnrealResolvedMaterial missing;
        CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "atlasrow/M_Atlas.uasset" ), resolver, missing );
        ASSERT_TRUE( missing.atlasRows.empty() );
        bool named = false;
        for ( size_t i=0; i<missing.problems.size(); ++i )
            named = named || missing.problems[ i ].HasSubstr( "curve atlas row of Row" ) >= 0;
        ASSERT_TRUE( named );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: BumpOffset is Coordinate + Eye.xy * ( Height - ReferencePlane ) * HeightRatio with the camera vector in tangent space" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        AddScalar( g, 1, 0.9f );
        CUnrealMaterialGraph::SNode& bump = AddExpression( g, 2, "BumpOffset" );
        Connect( bump, "Height", 1 );
        SetProperty( bump, "HeightRatio", 0.1f );
        AddScalar( g, 3, 0.0f );
        CUnrealMaterialGraph::SNode& append = AddExpression( g, 4, "AppendVector" );
        Connect( append, "A", 2 );
        Connect( append, "B", 3 );
        SetOutput( g, "EmissiveColor", 4 );

        MATERIAL::CMaterialGraphEvaluator::SContext context;
        context.uv[ 0 ][ 0 ] = 0.25f; context.uv[ 0 ][ 1 ] = 0.75f;
        context.cameraPosition[ 0 ] = 0.0f; context.cameraPosition[ 1 ] = 0.6f; context.cameraPosition[ 2 ] = 0.8f;
        CUvTextures textures;
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;

        // a surface with the normal +Z and the tangent +X: the camera vector in tangent space is ( 0, 0.6, 0.8 ); the reference plane is 0.5
        {
            CUnrealMaterialLowering lowering( material );
            MATERIAL::CMaterialGraph graph;
            ASSERT_TRUE( lowering.Lower( graph ) );
            MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
            ASSERT_TRUE( evaluator.Evaluate( "emissive", context, out, width ) && 3 == width && evaluator.GetProblems().empty() );
            ASSERT_TRUE( Near( out[ 0 ], 0.25f ) && Near( out[ 1 ], 0.75f + 0.6f * 0.4f * 0.1f ) );
        }

        // HeightRatioInput supersedes the property
        AddScalar( g, 5, 0.2f );
        Connect( bump, "HeightRatioInput", 5 );
        {
            CUnrealMaterialLowering lowering( material );
            MATERIAL::CMaterialGraph graph;
            ASSERT_TRUE( lowering.Lower( graph ) );
            MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
            ASSERT_TRUE( evaluator.Evaluate( "emissive", context, out, width ) && Near( out[ 1 ], 0.75f + 0.6f * 0.4f * 0.2f ) );
        }

        // the documented default of the reference plane is 0.5 when the package does not store it
        CUnrealResolvedMaterial defaults;
        AddScalar( defaults.graph, 1, 0.9f );
        CUnrealMaterialGraph::SNode& plain = AddExpression( defaults.graph, 2, "BumpOffset" );
        Connect( plain, "Height", 1 );
        SetProperty( plain, "HeightRatio", 0.05f );
        AddScalar( defaults.graph, 3, 0.0f );
        CUnrealMaterialGraph::SNode& plainAppend = AddExpression( defaults.graph, 4, "AppendVector" );
        Connect( plainAppend, "A", 2 );
        Connect( plainAppend, "B", 3 );
        SetOutput( defaults.graph, "EmissiveColor", 4 );
        {
            CUnrealMaterialLowering lowering( defaults );
            MATERIAL::CMaterialGraph graph;
            ASSERT_TRUE( lowering.Lower( graph ) );
            MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
            ASSERT_TRUE( evaluator.Evaluate( "emissive", context, out, width ) && Near( out[ 1 ], 0.75f + 0.6f * 0.4f * 0.05f ) );
        }

        // no stored HeightRatio and no HeightRatioInput: the default of the engine is not documented, refused by name
        CUnrealResolvedMaterial noRatio;
        AddScalar( noRatio.graph, 1, 0.9f );
        CUnrealMaterialGraph::SNode& noRatioBump = AddExpression( noRatio.graph, 2, "BumpOffset" );
        Connect( noRatioBump, "Height", 1 );
        AddScalar( noRatio.graph, 3, 0.0f );
        CUnrealMaterialGraph::SNode& noRatioAppend = AddExpression( noRatio.graph, 4, "AppendVector" );
        Connect( noRatioAppend, "A", 2 );
        Connect( noRatioAppend, "B", 3 );
        SetOutput( noRatio.graph, "EmissiveColor", 4 );
        ASSERT_TRUE( HasUnsupportedOutput( noRatio, "BumpOffset without a stored HeightRatio and without a HeightRatioInput" ) );

        // no height: refused by name
        CUnrealResolvedMaterial noHeight;
        AddExpression( noHeight.graph, 1, "BumpOffset" );
        AddScalar( noHeight.graph, 3, 0.0f );
        CUnrealMaterialGraph::SNode& noHeightAppend = AddExpression( noHeight.graph, 4, "AppendVector" );
        Connect( noHeightAppend, "A", 1 );
        Connect( noHeightAppend, "B", 3 );
        SetOutput( noHeight.graph, "EmissiveColor", 4 );
        ASSERT_TRUE( HasUnsupportedOutput( noHeight, "BumpOffset without its Height input" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a curve atlas row parameter samples its atlas at ( input time, row ) with the row as a parameter of the instance" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        AddScalar( g, 1, 0.6f );
        CUnrealMaterialGraph::SNode& row = AddExpression( g, 2, "CurveAtlasRowParameter" );
        SetProperty( row, "ParameterName", CORE::CString( "Row" ) );
        Connect( row, "InputTime", 1 );
        SetOutput( g, "EmissiveColor", 2 );

        // without the row of its curve the material is refused by name
        ASSERT_TRUE( HasUnsupportedOutput( material, "the curve atlas row parameter Row without the row of its curve in its atlas" ) );

        material.atlasPaths[ "Row" ] = "/Game/Curves/CA_Atlas.CA_Atlas";
        material.atlasRows[ "Row" ] = 0.75;
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.3f, 0.3f ) );

        CUnrealMaterialLowering lowering( material );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( lowering.Lower( graph ) );
        // the atlas is bound as a linear texture of the graph and the row is a parameter with the value of the instance
        ASSERT_TRUE( lowering.GetTextures().end() != lowering.GetTextures().find( "Row" ) && "/Game/Curves/CA_Atlas.CA_Atlas" == lowering.GetTextures().find( "Row" )->second );
        ASSERT_TRUE( graph.HasTexture( "Row" ) );
        const CUnrealMaterialLowering::TValueMap& values = lowering.GetParameterValues();
        ASSERT_TRUE( values.end() != values.find( "Row@row" ) && 1 == values.find( "Row@row" )->second.size() && Near( 0.75f, values.find( "Row@row" )->second[ 0 ] ) );

        // another instance of the master picks another row: only the value of the parameter changes
        CUvTextures textures;
        MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
        const Float32 other = 0.25f;
        evaluator.SetParameter( "Row@row", &other, 1 );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;
        ASSERT_TRUE( evaluator.Evaluate( "emissive", context, out, width ) && 3 == width && Near( out[ 0 ], 0.6f ) && Near( out[ 1 ], 0.25f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the world position offset alone binds the textures it samples like the whole lowering" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        CUnrealMaterialGraph::SNode& sample = AddExpression( g, 1, "TextureSampleParameter2D" );
        SetProperty( sample, "ParameterName", "WindTex" );
        SetObjectProperty( sample, "Texture", "/Game/Textures/T_Wind.T_Wind" );
        SetProperty( sample, "SamplerType", "SAMPLERTYPE_LinearColor" );
        AddConstant3( g, 2, 1.0f, 2.0f, 3.0f );
        CUnrealMaterialGraph::SNode& mul = AddExpression( g, 3, "Multiply" );
        Connect( mul, "A", 1 );
        MaskRgb( mul, "A" );
        Connect( mul, "B", 2 );
        SetOutput( g, "WorldPositionOffset", 3 );

        CUnrealMaterialLowering offsetOnly( material );
        MATERIAL::CMaterialGraph offsetGraph;
        ASSERT_TRUE( offsetOnly.LowerWorldPositionOffset( offsetGraph ) );
        ASSERT_TRUE( 1 == offsetOnly.GetTextures().size() );
        ASSERT_TRUE( "/Game/Textures/T_Wind.T_Wind" == offsetOnly.GetTextures().find( "WindTex" )->second );
        ASSERT_TRUE( offsetGraph.HasTexture( "WindTex" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: Fresnel with its normal is the engine formula; without a normal it needs the pixel normal; anisotropy and tangent of the lit default model are outputs" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        AddConstant3( g, 1, 0.0f, 0.0f, 1.0f );
        CUnrealMaterialGraph::SNode& fresnel = AddExpression( g, 2, "Fresnel" );
        Connect( fresnel, "Normal", 1 );
        SetProperty( fresnel, "Exponent", 5.0f );
        SetProperty( fresnel, "BaseReflectFraction", 0.04f );
        SetOutput( g, "EmissiveColor", 2 );
        AddScalar( g, 3, 0.5f );
        SetOutput( g, "Anisotropy", 3 );
        AddConstant3( g, 4, 1.0f, 0.0f, 0.0f );
        SetOutput( g, "Tangent", 4 );

        CUnrealMaterialLowering lowering( material );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( lowering.Lower( graph ) );
        ASSERT_TRUE( graph.outputs.end() != graph.outputs.find( "anisotropy" ) && graph.outputs.end() != graph.outputs.find( "tangent" ) );
        CUvTextures textures;
        MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        context.cameraPosition[ 0 ] = 0.0f; context.cameraPosition[ 1 ] = 1.0f; context.cameraPosition[ 2 ] = 1.0f;
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;
        // 0.04 + 0.96 * ( 1 - cos 45 degrees )^5 with Exponent 5 and BaseReflectFraction 0.04
        const Float32 facing = 0.70710678f;
        const Float32 expected = 0.04f + 0.96f * powf( 1.0f - facing, 5.0f );
        ASSERT_TRUE( evaluator.Evaluate( "emissive", context, out, width ) && 3 == width && NearVector( out, expected, expected, expected ) );
        ASSERT_TRUE( evaluator.Evaluate( "anisotropy", context, out, width ) && 1 == width && Near( out[ 0 ], 0.5f ) );

        // the exponent and base of the expression
        fresnel.properties.FindChild( "Exponent" )->SetValue( 2.0f );
        fresnel.properties.FindChild( "BaseReflectFraction" )->SetValue( 0.5f );
        CUnrealMaterialLowering second( material );
        MATERIAL::CMaterialGraph secondGraph;
        ASSERT_TRUE( second.Lower( secondGraph ) );
        MATERIAL::CMaterialGraphEvaluator secondEvaluator( secondGraph, textures );
        const Float32 expected2 = 0.5f + 0.5f * powf( 1.0f - facing, 2.0f );
        ASSERT_TRUE( secondEvaluator.Evaluate( "emissive", context, out, width ) && NearVector( out, expected2, expected2, expected2 ) );

        // the default normal is the pixel normal
        CUnrealResolvedMaterial pixel;
        CUnrealMaterialGraph::SNode& pixelFresnel = AddExpression( pixel.graph, 1, "Fresnel" );
        SetProperty( pixelFresnel, "Exponent", 5.0f );
        SetProperty( pixelFresnel, "BaseReflectFraction", 0.04f );
        SetOutput( pixel.graph, "EmissiveColor", 1 );
        ASSERT_TRUE( HasUnsupportedOutput( pixel, "pixelNormalWS" ) );

        // a package stores the exponent and the base only when they differ from the engine default (5.0 and 0.04): a node
        // without them takes the default
        CUnrealResolvedMaterial defaults;
        CUnrealMaterialGraph::SNode& e1 = AddExpression( defaults.graph, 1, "Fresnel" );
        AddConstant3( defaults.graph, 2, 0.0f, 0.0f, 1.0f );
        Connect( e1, "Normal", 2 );
        SetOutput( defaults.graph, "EmissiveColor", 1 );
        MATERIAL::CMaterialGraph defaultsGraph;
        CUnrealMaterialLowering defaultsLowering( defaults );
        ASSERT_TRUE( defaultsLowering.Lower( defaultsGraph ) );
        // the evaluator takes the term of a surface facing the camera: the base reflect fraction
        Float32 outValue[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 outWidth = 0;
        ASSERT_TRUE( EvaluateOutput( defaults, "EmissiveColor", outValue, outWidth ) && Near( outValue[ 0 ], 0.04f ) );
        // the pin of the base supplies it
        AddScalar( defaults.graph, 3, 0.25f );
        Connect( e1, "BaseReflectFractionIn", 3 );
        ASSERT_TRUE( EvaluateOutput( defaults, "EmissiveColor", outValue, outWidth ) && Near( outValue[ 0 ], 0.25f ) );
        MATERIAL::CMaterialGraph pinnedGraph;
        CUnrealMaterialLowering pinnedLowering( defaults );
        ASSERT_TRUE( pinnedLowering.Lower( pinnedGraph ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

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

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the shading model subsurfaceProfile names the profile; the opacity input, a missing profile and a translucent blend are refused by name" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        // the lit material of the helper connects Opacity and OpacityMask for the models that do not use them: the profile model uses Opacity
        material.graph.outputs.erase( "Opacity" );
        material.shadingModel = "MSM_SubsurfaceProfile";
        material.subsurfaceProfile = "/Game/Skin/SSP_Face.SSP_Face";
        CUnrealMaterialLowering lowering( material );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( lowering.Lower( graph ) );
        ASSERT_TRUE( "subsurfaceProfile" == graph.shadingModel && "/Game/Skin/SSP_Face.SSP_Face" == graph.subsurfaceProfile );
        ASSERT_TRUE( graph.outputs.end() == graph.outputs.find( "opacity" ) && graph.outputs.end() == graph.outputs.find( "subsurfaceColor" ) && graph.outputs.end() != graph.outputs.find( "baseColor" ) );
        CORE::CString problem;
        ASSERT_TRUE( graph.Validate( problem ) );

        // the Opacity input masks the scattering in the engine: connected, it is named
        CUnrealResolvedMaterial masked = material;
        AddScalar( masked.graph, 40, 0.5f );
        SetOutput( masked.graph, "Opacity", 40 );
        ASSERT_TRUE( HasUnsupportedOutput( masked, "the material input Opacity of the shading model subsurfaceProfile" ) );

        // no profile named
        CUnrealResolvedMaterial without = material;
        without.subsurfaceProfile.Clear();
        ASSERT_TRUE( HasUnsupportedOutput( without, "the shading model subsurfaceProfile without a subsurface profile" ) );

        // translucent blend modes
        CUnrealResolvedMaterial translucent = material;
        translucent.blendMode = "BLEND_Translucent";
        ASSERT_TRUE( HasUnsupportedOutput( translucent, "the shading model subsurfaceProfile with the blend mode BLEND_Translucent" ) );

        // masked is lowered
        CUnrealResolvedMaterial clip = material;
        clip.blendMode = "BLEND_Masked";
        MATERIAL::CMaterialGraph maskedGraph;
        CUnrealMaterialLowering clipLowering( clip );
        ASSERT_TRUE( clipLowering.Lower( maskedGraph ) && "masked" == maskedGraph.blend && maskedGraph.outputs.end() != maskedGraph.outputs.find( "opacityMask" ) );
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
                                                   { "MSM_PreintegratedSkin", "preintegratedSkin" },
                                                   { "MSM_FromMaterialExpression", "perPixel" } };
        for ( UInt32 m=0; m<7; ++m )
        {
            CUnrealResolvedMaterial material;
            MakeLitMaterial( material );
            material.shadingModel = models[ m ][ 0 ];
            ASSERT_TRUE( HasUnsupportedOutput( material, CORE::CString( "the shading model " ) + models[ m ][ 1 ] ) );
        }
        // the decal domain: the graph is a decal graph that changes the properties of the surface its blend mode names
        {
            const char* const modes[][ 2 ] = { { "", "63" }, { "DBM_Translucent", "63" }, { "DBM_Stain", "1" }, { "DBM_Normal", "2" }, { "DBM_Emissive", "32" },
                                               { "DBM_DBuffer_ColorNormalRoughness", "7" }, { "DBM_DBuffer_Color", "1" }, { "DBM_DBuffer_NormalRoughness", "6" },
                                               { "DBM_AmbientOcclusion", "16" }, { "DBM_DBuffer_AlphaComposite", "7" } };
            for ( UInt32 m=0; m<sizeof( modes ) / sizeof( modes[ 0 ] ); ++m )
            {
                CUnrealResolvedMaterial decal;
                MakeLitMaterial( decal );
                decal.materialDomain = "MD_DeferredDecal";
                decal.decalBlendMode = modes[ m ][ 0 ];
                MATERIAL::CMaterialGraph decalGraph;
                CUnrealMaterialLowering decalLowering( decal );
                ASSERT_TRUE( decalLowering.Lower( decalGraph ) );
                ASSERT_TRUE( "decal" == decalGraph.domain );
                ASSERT_TRUE( (UInt32) CORE::StringToUInt32( modes[ m ][ 1 ] ) == decalGraph.GetDecalAffects() );
            }
            // a translucent decal needs no translucency lighting mode
            CUnrealResolvedMaterial translucentDecal;
            MakeLitMaterial( translucentDecal );
            translucentDecal.materialDomain = "MD_DeferredDecal";
            translucentDecal.blendMode = "BLEND_Translucent";
            MATERIAL::CMaterialGraph translucentGraph;
            CUnrealMaterialLowering translucentLowering( translucentDecal );
            ASSERT_TRUE( translucentLowering.Lower( translucentGraph ) && "surfacePerPixel" == translucentGraph.translucencyLighting );
            CUnrealResolvedMaterial unknown;
            MakeLitMaterial( unknown );
            unknown.materialDomain = "MD_DeferredDecal";
            unknown.decalBlendMode = "DBM_MadeUp";
            ASSERT_TRUE( HasUnsupportedOutput( unknown, "the decal blend mode DBM_MadeUp" ) );
            CUnrealResolvedMaterial lightFunction;
            MakeLitMaterial( lightFunction );
            lightFunction.materialDomain = "MD_LightFunction";
            ASSERT_TRUE( HasUnsupportedOutput( lightFunction, "the material domain MD_LightFunction" ) );
            CUnrealResolvedMaterial postProcess;
            MakeLitMaterial( postProcess );
            postProcess.materialDomain = "MD_PostProcess";
            ASSERT_TRUE( HasUnsupportedOutput( postProcess, "the material domain MD_PostProcess" ) );
        }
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
        CUnrealResolvedMaterial custom;
        MakeLitMaterial( custom );
        AddExpression( custom.graph, 30, "Custom" );
        SetProperty( custom.graph.nodes[ 30 ], "Code", "return 1;" );
        SetOutput( custom.graph, "Roughness", 30 );
        ASSERT_TRUE( HasUnsupportedOutput( custom, "the expression Custom (its Code property is HLSL source" ) );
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

    GUCEF_TESTFW_TESTCASE( "MaterialSlots: the names of texture parameters give their slot, with underscores, short, packed and misspelled names" )
    try
    {
        class CExpectation
        {
            public:
            const char* parameter;
            const char* slot;
        };
        static const CExpectation expected[] = {
            { "BaseColor_Map", "baseColorTexture" }, { "Color", "baseColorTexture" }, { "Colour Map", "baseColorTexture" }, { "Main_Texture", "baseColorTexture" }, { "Base maps", "baseColorTexture" },
            { "Bsae Color", "baseColorTexture" }, { "Albedo", "baseColorTexture" }, { "Normnal", "normalTexture" }, { "Normal_Map", "normalTexture" },
            { "Emission", "emissiveTexture" }, { "Emmisive Map", "emissiveTexture" }, { "AORM", "occlusionTexture and metallicRoughnessTexture" },
            { "ARM_Tex", "occlusionTexture and metallicRoughnessTexture" }, { "ORM", "occlusionTexture and metallicRoughnessTexture" },
            { "Occlusion_Roughness_Metallic", "occlusionTexture and metallicRoughnessTexture" }, { "Ambient Occlusion", "occlusionTexture" },
            { "Height", "" }, { "Ramp Texture", "" }, { "Marble", "" }, { "Armour Mask", "" }, { "Detail Mask", "" },
            { "Albedo Tint Mask ", "" }, { "Base Color Masks", "" }, { "Normal_Mask", "" } };
        for ( size_t i=0; i<sizeof( expected ) / sizeof( expected[ 0 ] ); ++i )
        {
            CUnrealResolvedMaterial resolved;
            resolved.textures[ expected[ i ].parameter ] = "/Game/T_Some.T_Some";
            CAssetMaterial material;
            CConversionReport report;
            CUnrealMaterialMapper::Map( resolved, "MI_Names", material, report );
            if ( SlotOf( material, expected[ i ].parameter ) != CORE::CString( expected[ i ].slot ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialSlots test: " << expected[ i ].parameter << " has the slot \"" << SlotOf( material, expected[ i ].parameter ) << "\"" );
            ASSERT_TRUE( SlotOf( material, expected[ i ].parameter ) == CORE::CString( expected[ i ].slot ) );
            // a texture without a slot is named, not left out in silence
            ASSERT_TRUE( ( CORE::CString( expected[ i ].slot ).IsNULLOrEmpty() ) == HasReportText( report, "have no slot in the metal-roughness material" ) );
        }

        // the names of the textures tell when those of the parameters do not, unless several textures have the name
        {
            CUnrealResolvedMaterial resolved;
            resolved.textures[ "Layer_X Texture" ] = "/Game/T_Wall_BaseColor.T_Wall_BaseColor";
            resolved.textures[ "Layer_Y Texture" ] = "/Game/T_Wall_ORM.T_Wall_ORM";
            CAssetMaterial material;
            CConversionReport report;
            CUnrealMaterialMapper::Map( resolved, "MI_Objects", material, report );
            ASSERT_TRUE( "baseColorTexture" == SlotOf( material, "Layer_X Texture" ) );
            ASSERT_TRUE( "occlusionTexture and metallicRoughnessTexture" == SlotOf( material, "Layer_Y Texture" ) );
            resolved.textures[ "Layer_Z Texture" ] = "/Game/T_Roof_BaseColor.T_Roof_BaseColor";
            CAssetMaterial several;
            CUnrealMaterialMapper::Map( resolved, "MI_Several", several, report );
            ASSERT_TRUE( SlotOf( several, "Layer_X Texture" ).IsNULLOrEmpty() && SlotOf( several, "Layer_Z Texture" ).IsNULLOrEmpty() );
            resolved.textures[ "Albedo" ] = "/Game/T_Door.T_Door";
            CAssetMaterial named;
            CUnrealMaterialMapper::Map( resolved, "MI_Named", named, report );
            ASSERT_TRUE( "baseColorTexture" == SlotOf( named, "Albedo" ) );
        }
        // a short last word tells in a set of textures of one name only
        static const char* const shortNames[ 3 ] = { "/Game/T_Wall_B.T_Wall_B", "/Game/T_Wall_BC.T_Wall_BC", "/Game/T_Wall_D.T_Wall_D" };
        for ( UInt32 i=0; i<3; ++i )
        {
            CUnrealResolvedMaterial resolved;
            resolved.textures[ "Layer_X Texture" ] = shortNames[ i ];
            resolved.textures[ "Layer_Y Texture" ] = "/Game/T_Roof_N.T_Roof_N";
            CAssetMaterial alone, set;
            CConversionReport report;
            CUnrealMaterialMapper::Map( resolved, "MI_Alone", alone, report );
            ASSERT_TRUE( SlotOf( alone, "Layer_X Texture" ).IsNULLOrEmpty() );
            resolved.textures[ "Layer_Y Texture" ] = "/Game/T_Wall_N.T_Wall_N";
            CUnrealMaterialMapper::Map( resolved, "MI_Set", set, report );
            ASSERT_TRUE( "baseColorTexture" == SlotOf( set, "Layer_X Texture" ) );
        }

        // a packed texture has the factors 1 where no parameter gives others, the emission is that of its texture
        CUnrealResolvedMaterial resolved;
        resolved.textures[ "Color" ] = "/Game/T_Base.T_Base";
        resolved.textures[ "AORM" ] = "/Game/T_Orm.T_Orm";
        resolved.textures[ "Emission" ] = "/Game/T_Glow.T_Glow";
        const CUnrealResolvedMaterial::SColour black = { 0.0, 0.0, 0.0, 1.0 };
        resolved.colours[ "Base Color Tint" ] = black;
        CAssetMaterial material;
        CConversionReport report;
        CUnrealMaterialMapper::Map( resolved, "MI_Names", material, report );
        ASSERT_TRUE( 1.0f == material.roughnessFactor && 1.0f == material.metallicFactor );
        ASSERT_TRUE( 1.0f == material.emissiveFactor[ 0 ] && 1.0f == material.emissiveFactor[ 1 ] && 1.0f == material.emissiveFactor[ 2 ] );
        // the black default of a tint does not hide the texture
        ASSERT_TRUE( 1.0f == material.baseColorFactor[ 0 ] && 1.0f == material.baseColorFactor[ 1 ] && 1.0f == material.baseColorFactor[ 2 ] );

        // the same three values in another channel order, or in textures of their own, are packed anew
        CUnrealResolvedMaterial other;
        other.textures[ "RMA" ] = "/Game/T_Rma.T_Rma";
        CUnrealMaterialMapper::Map( other, "MI_Rma", material, report );
        ASSERT_TRUE( IsBuiltFrom( material, "metallicRoughnessTexture", 1, "/Game/T_Rma.T_Rma", 0, 1.0f, 0.0f ) );
        ASSERT_TRUE( IsBuiltFrom( material, "metallicRoughnessTexture", 2, "/Game/T_Rma.T_Rma", 1, 1.0f, 0.0f ) );
        ASSERT_TRUE( IsBuiltFrom( material, "occlusionTexture", 0, "/Game/T_Rma.T_Rma", 2, 1.0f, 0.0f ) );
        class CPackedOrder
        {
            public:
            const char* parameter;
            UInt32 roughness;
            UInt32 metallic;
            UInt32 occlusion;
        };
        static const CPackedOrder orders[] = { { "RMO", 0, 1, 2 }, { "MRA", 1, 0, 2 }, { "MRO_Map", 1, 0, 2 }, { "OMR", 2, 1, 0 }, { "AMR", 2, 1, 0 }, { "ROM", 0, 2, 1 }, { "RAM Texture", 0, 2, 1 }, { "MOR", 2, 0, 1 }, { "MAR", 2, 0, 1 } };
        for ( size_t i=0; i<sizeof( orders ) / sizeof( orders[ 0 ] ); ++i )
        {
            other.textures.clear();
            other.textures[ orders[ i ].parameter ] = "/Game/T_Packed.T_Packed";
            CAssetMaterial packed;
            CUnrealMaterialMapper::Map( other, "MI_Packed", packed, report );
            ASSERT_TRUE( IsBuiltFrom( packed, "metallicRoughnessTexture", 1, "/Game/T_Packed.T_Packed", orders[ i ].roughness, 1.0f, 0.0f ) );
            ASSERT_TRUE( IsBuiltFrom( packed, "metallicRoughnessTexture", 2, "/Game/T_Packed.T_Packed", orders[ i ].metallic, 1.0f, 0.0f ) );
            // the occlusion is read from red: a texture that has it there is the occlusion texture as it is
            ASSERT_TRUE( 0 == orders[ i ].occlusion ? "occlusionTexture" == SlotOf( packed, orders[ i ].parameter ) :
                                                      IsBuiltFrom( packed, "occlusionTexture", 0, "/Game/T_Packed.T_Packed", orders[ i ].occlusion, 1.0f, 0.0f ) );
        }
        // the object tells it too: T_Panel_RMO, next to a colour of the same name
        other.textures.clear();
        other.textures[ "Layer_X Texture" ] = "/Game/T_Panel_BC.T_Panel_BC";
        other.textures[ "Layer_Y Texture" ] = "/Game/T_Panel_RMO.T_Panel_RMO";
        CAssetMaterial panel;
        CUnrealMaterialMapper::Map( other, "MI_Panel", panel, report );
        ASSERT_TRUE( "baseColorTexture" == SlotOf( panel, "Layer_X Texture" ) );
        ASSERT_TRUE( IsBuiltFrom( panel, "metallicRoughnessTexture", 2, "/Game/T_Panel_RMO.T_Panel_RMO", 1, 1.0f, 0.0f ) );
        other.textures.clear();
        other.textures[ "Roughness_Map" ] = "/Game/T_R.T_R";
        other.textures[ "Metallic_Map" ] = "/Game/T_M.T_M";
        CUnrealMaterialMapper::Map( other, "MI_Own", material, report );
        ASSERT_TRUE( IsBuiltFrom( material, "metallicRoughnessTexture", 1, "/Game/T_R.T_R", 0, 1.0f, 0.0f ) );
        ASSERT_TRUE( IsBuiltFrom( material, "metallicRoughnessTexture", 2, "/Game/T_M.T_M", 0, 1.0f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSlots: the material graph tells which texture is the base colour and which colour is its factor, whatever the parameters are called" )
    try
    {
        CUnrealResolvedMaterial resolved;
        resolved.shadingModel = "MSM_DefaultLit";
        AddTexture( resolved, 1, "Paint", "/Game/T_Paint.T_Paint" );
        CUnrealMaterialGraph& g = resolved.graph;
        SetProperty( AddExpression( g, 2, "VectorParameter" ), "ParameterName", CORE::CString( "Shade" ) );
        SetColour( g.nodes[ 2 ], "DefaultValue", 1.0f, 1.0f, 1.0f, 1.0f );
        CUnrealMaterialGraph::SNode& base = AddExpression( g, 3, "Multiply" );
        Connect( base, "A", 1 );
        MaskRgb( base, "A" );
        Connect( base, "B", 2 );
        MaskRgb( base, "B" );
        SetOutput( g, "BaseColor", 3 );
        const CUnrealResolvedMaterial::SColour shade = { 0.5, 0.25, 0.75, 1.0 };
        const CUnrealResolvedMaterial::SColour unused = { 0.02, 0.0, 0.01, 1.0 };
        resolved.colours[ "Shade" ] = shade;
        // a tint by its name that the graph does not use for the base colour
        resolved.colours[ "Color" ] = unused;

        // red: roughness between 0.2 and 0.8, green: metallic, blue: occlusion
        AddTexture( resolved, 4, "Packed", "/Game/T_Packed.T_Packed" );
        CUnrealMaterialGraph::SNode& remap = AddExpression( g, 5, "LinearInterpolate" );
        SetProperty( remap, "ConstA", 0.2f );
        SetProperty( remap, "ConstB", 0.8f );
        Connect( remap, "Alpha", 4 );
        MaskChannel( remap, "Alpha", 0 );
        SetOutput( g, "Roughness", 5 );
        CUnrealMaterialGraph::SNode& metal = AddExpression( g, 6, "Multiply" );
        Connect( metal, "A", 4 );
        MaskChannel( metal, "A", 1 );
        SetProperty( metal, "ConstB", 1.0f );
        SetOutput( g, "Metallic", 6 );
        CUnrealMaterialGraph::SNode& occlusion = AddExpression( g, 7, "Multiply" );
        Connect( occlusion, "A", 4 );
        MaskChannel( occlusion, "A", 2 );
        SetProperty( occlusion, "ConstB", 1.0f );
        SetOutput( g, "AmbientOcclusion", 7 );

        // a glowing texture, six times
        AddTexture( resolved, 8, "Lamp", "/Game/T_Lamp.T_Lamp" );
        CUnrealMaterialGraph::SNode& glow = AddExpression( g, 9, "Multiply" );
        Connect( glow, "A", 8 );
        MaskRgb( glow, "A" );
        SetProperty( glow, "ConstB", 6.0f );
        SetOutput( g, "EmissiveColor", 9 );

        CAssetMaterial material;
        CConversionReport report;
        CUnrealMaterialMapper::Map( resolved, "MI_Graph", material, report );
        ASSERT_TRUE( NearVector( material.baseColorFactor, 0.5f, 0.25f, 0.75f ) );
        ASSERT_TRUE( "baseColorTexture" == SlotOf( material, "Paint" ) );
        ASSERT_TRUE( IsBuiltFrom( material, "metallicRoughnessTexture", 1, "/Game/T_Packed.T_Packed", 0, 0.6f, 0.2f ) );
        ASSERT_TRUE( IsBuiltFrom( material, "metallicRoughnessTexture", 2, "/Game/T_Packed.T_Packed", 1, 1.0f, 0.0f ) );
        ASSERT_TRUE( IsBuiltFrom( material, "occlusionTexture", 0, "/Game/T_Packed.T_Packed", 2, 1.0f, 0.0f ) );
        ASSERT_TRUE( 1.0f == material.roughnessFactor && 1.0f == material.metallicFactor );
        ASSERT_TRUE( "emissiveTexture" == SlotOf( material, "Lamp" ) );
        ASSERT_TRUE( Near( material.emissiveStrength, 6.0f ) && NearVector( material.emissiveFactor, 1.0f, 1.0f, 1.0f ) );

        // the mask of a masked material in the alpha of the base colour texture needs no texture of its own, one of another texture does
        resolved.blendMode = "BLEND_Masked";
        CUnrealMaterialGraph::SNode& mask = AddExpression( g, 10, "Multiply" );
        Connect( mask, "A", 1 );
        MaskChannel( mask, "A", 3 );
        SetProperty( mask, "ConstB", 1.0f );
        SetOutput( g, "OpacityMask", 10 );
        CUnrealMaterialMapper::Map( resolved, "MI_Masked", material, report );
        ASSERT_TRUE( "baseColorTexture" == SlotOf( material, "Paint" ) && 1.0f == material.baseColorFactor[ 3 ] );
        AddTexture( resolved, 11, "Holes", "/Game/T_Holes.T_Holes" );
        CUnrealMaterialGraph::SNode& holes = AddExpression( g, 12, "Multiply" );
        Connect( holes, "A", 11 );
        MaskChannel( holes, "A", 0 );
        SetProperty( holes, "ConstB", 1.0f );
        SetOutput( g, "OpacityMask", 12 );
        CUnrealMaterialMapper::Map( resolved, "MI_Holes", material, report );
        ASSERT_TRUE( IsBuiltFrom( material, "baseColorTexture", 0, "/Game/T_Paint.T_Paint", 0, 1.0f, 0.0f ) );
        ASSERT_TRUE( IsBuiltFrom( material, "baseColorTexture", 3, "/Game/T_Holes.T_Holes", 0, 1.0f, 0.0f ) );
        ASSERT_TRUE( SlotOf( material, "Paint" ).IsNULLOrEmpty() );

        // a hue shift of the engine by nothing leaves the colour, one without a colour is not evaluated
        CUnrealMaterialGraph::SNode& hue = AddExpression( g, 14, "MaterialFunctionCall" );
        SetObjectProperty( hue, "MaterialFunction", "/Engine/Functions/Engine_MaterialFunctions02/HueShift.HueShift" );
        SetProperty( AddExpression( g, 15, "Constant" ), "R", 0.0f );
        Connect( hue, "FunctionInputs[0].Input", 15, "Hue Shift Percentage" );
        Connect( hue, "FunctionInputs[1].Input", 3, "Texture" );
        SetOutput( g, "BaseColor", 14 );
        CUnrealMaterialMapper::Map( resolved, "MI_Hue", material, report );
        ASSERT_TRUE( NearVector( material.baseColorFactor, 0.5f, 0.25f, 0.75f ) );
        ASSERT_TRUE( IsBuiltFrom( material, "baseColorTexture", 0, "/Game/T_Paint.T_Paint", 0, 1.0f, 0.0f ) );
        g.nodes[ 14 ].inputs.erase( "FunctionInputs[1].Input" );
        CConversionReport hueReport;
        CUnrealMaterialMapper::Map( resolved, "MI_NoHue", material, hueReport );
        ASSERT_TRUE( HasReportText( hueReport, "HueShift without a colour" ) );

        // an expression that is not evaluated: the names tell, and the report names the expression
        AddExpression( g, 13, "ExpressionOfNoVersion" );
        SetOutput( g, "BaseColor", 13 );
        CConversionReport unknownReport;
        CUnrealMaterialMapper::Map( resolved, "MI_Unknown", material, unknownReport );
        ASSERT_TRUE( NearVector( material.baseColorFactor, 0.02f, 0.0f, 0.01f ) );
        ASSERT_TRUE( HasReportText( unknownReport, "ExpressionOfNoVersion" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSlots: the static switches of an instance are read where each engine version keeps them, and the graph takes the texture they choose" )
    try
    {
        for ( UInt32 place=0; place<3; ++place )
        {
            const CORE::CString folder = "staticswitches" + CORE::UInt32ToString( place );
            // the instance turns the map on and another switch off, and leaves a third to its parent, which turns it on
            GUCEF::vector< CTestStaticSwitch > ofInstance, ofParent;
            ofInstance.push_back( CTestStaticSwitch( "Use Map", true, true ) );
            ofInstance.push_back( CTestStaticSwitch( "Use Tint", false, true ) );
            ofInstance.push_back( CTestStaticSwitch( "Use Glow", false, false ) );
            ofParent.push_back( CTestStaticSwitch( "Use Map", false, true ) );
            ofParent.push_back( CTestStaticSwitch( "Use Tint", true, true ) );
            ofParent.push_back( CTestStaticSwitch( "Use Glow", true, true ) );
            CUnrealObjectPathResolver resolver;
            GUCEF::vector< UInt8 > bytes;
            BuildSwitchInstancePackage( "MI_Child", "MI_Parent", (TStaticSwitchPlace) place, ofInstance, bytes );
            ASSERT_TRUE( WriteWorkFile( folder + "/MI_Child.uasset", bytes ) );
            resolver.AddPackage( "/Game/Materials/MI_Child", WorkVfsPath( folder + "/MI_Child.uasset" ) );
            BuildSwitchInstancePackage( "MI_Parent", "MI_NotInThePack", (TStaticSwitchPlace) place, ofParent, bytes );
            ASSERT_TRUE( WriteWorkFile( folder + "/MI_Parent.uasset", bytes ) );
            resolver.AddPackage( "/Game/Materials/MI_Parent", WorkVfsPath( folder + "/MI_Parent.uasset" ) );
            CUnrealResolvedMaterial resolved;
            ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( folder + "/MI_Child.uasset" ), resolver, resolved ) );
            ASSERT_TRUE( 2 == resolved.chain.size() && 3 == resolved.switches.size() );
            ASSERT_TRUE( resolved.HasSwitch( "Use Map" ) && resolved.switches[ "Use Map" ] );
            ASSERT_TRUE( resolved.HasSwitch( "Use Tint" ) && !resolved.switches[ "Use Tint" ] );
            ASSERT_TRUE( resolved.HasSwitch( "Use Glow" ) && resolved.switches[ "Use Glow" ] );

            // the graph of the master: a map or a constant colour, the constant by default
            resolved.shadingModel = "MSM_DefaultLit";
            AddTexture( resolved, 1, "Paint", "/Game/T_Paint.T_Paint" );
            AddConstant3( resolved.graph, 2, 0.5f, 0.5f, 0.5f );
            CUnrealMaterialGraph::SNode& choice = AddExpression( resolved.graph, 3, "StaticSwitchParameter" );
            SetProperty( choice, "ParameterName", "Use Map" );
            SetProperty( choice, "DefaultValue", false );
            Connect( choice, "A", 1 );
            MaskRgb( choice, "A" );
            Connect( choice, "B", 2 );
            SetOutput( resolved.graph, "BaseColor", 3 );
            CAssetMaterial material;
            CConversionReport report;
            CUnrealMaterialMapper::Map( resolved, "MI_Child", material, report );
            ASSERT_TRUE( "baseColorTexture" == SlotOf( material, "Paint" ) && NearVector( material.baseColorFactor, 1.0f, 1.0f, 1.0f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSlots: a constant colour that covers what faces up does not hide the texture of the other sides" )
    try
    {
        for ( UInt32 normal=0; normal<2; ++normal )
        {
            CUnrealResolvedMaterial resolved;
            resolved.shadingModel = "MSM_DefaultLit";
            AddTexture( resolved, 1, "Paint", "/Game/T_Paint.T_Paint" );
            CUnrealMaterialGraph& g = resolved.graph;
            AddConstant3( g, 2, 0.9f, 0.9f, 0.9f );
            AddExpression( g, 3, 0 == normal ? "VertexNormalWS" : "PixelNormalWS" );
            CUnrealMaterialGraph::SNode& cover = AddExpression( g, 4, "LinearInterpolate" );
            Connect( cover, "A", 1 );
            MaskRgb( cover, "A" );
            Connect( cover, "B", 2 );
            Connect( cover, "Alpha", 3 );
            MaskChannel( cover, "Alpha", 2 );
            SetOutput( g, "BaseColor", 4 );
            CAssetMaterial material;
            CConversionReport report;
            CUnrealMaterialMapper::Map( resolved, "MI_Covered", material, report );
            ASSERT_TRUE( "baseColorTexture" == SlotOf( material, "Paint" ) && NearVector( material.baseColorFactor, 1.0f, 1.0f, 1.0f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialSlots: a texture that is built from the channels of others becomes one texture of the scene, a source that is missing is one everywhere" )
    try
    {
        GUCEF::vector< UInt8 > textureBytes;
        BuildAddressTexturePackage( "TA_Clamp", "TA_Mirror", textureBytes );
        ASSERT_TRUE( WriteWorkFile( "slottextures/T_Tex.uasset", textureBytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Textures/T_Tex", WorkVfsPath( "slottextures/T_Tex.uasset" ) );

        CUnrealResolvedMaterial resolved;
        resolved.textures[ "RMA" ] = "/Game/Textures/T_Tex.T_Tex";
        CAssetScene scene;
        scene.AddNode( "Root" );
        CConversionReport report;
        scene.materials.resize( 3 );
        CUnrealMaterialMapper::Map( resolved, "MI_First", scene.materials[ 0 ], report );
        CUnrealMaterialMapper::Map( resolved, "MI_Second", scene.materials[ 1 ], report );
        resolved.textures.clear();
        resolved.textures[ "Roughness" ] = "/Game/Textures/T_Gone.T_Gone";
        resolved.textures[ "Metallic" ] = "/Game/Textures/T_Tex.T_Tex";
        CUnrealMaterialMapper::Map( resolved, "MI_Third", scene.materials[ 2 ], report );
        ASSERT_TRUE( 6 > CUnrealTextureConverter::AttachToMaterials( resolver, GUCEF_NULL, WorkVfsPath( "slottextures/out" ), scene, report ) );

        // the texture itself, metallic-roughness and occlusion of the first two materials, metallic-roughness of the third
        ASSERT_TRUE( 4 == scene.textures.size() );
        const Int32 packed = scene.materials[ 0 ].metallicRoughnessTexture.textureIndex;
        ASSERT_TRUE( packed > 0 && packed == scene.materials[ 1 ].metallicRoughnessTexture.textureIndex );
        ASSERT_TRUE( scene.materials[ 0 ].occlusionTexture.textureIndex > 0 && scene.materials[ 0 ].occlusionTexture.textureIndex == scene.materials[ 1 ].occlusionTexture.textureIndex );
        if ( packed > 0 )
        {
            const CAssetTexture& texture = scene.textures[ (size_t) packed ];
            ASSERT_TRUE( 1 == texture.sources.size() && texture.sources[ 0 ] == scene.textures[ 0 ].sources[ 0 ] );
            ASSERT_TRUE( TEXTUREUSAGE_MASK == texture.usage && IMAGE::WRAPMODE_CLAMP == texture.wrapS && IMAGE::WRAPMODE_MIRROR == texture.wrapT );
            ASSERT_TRUE( !texture.operations.empty() && TEXTUREOPERATION_PACK == texture.operations[ 0 ].type );
            if ( !texture.operations.empty() )
            {
                ASSERT_TRUE( 0 == texture.operations[ 0 ].packSources[ 1 ] && 0 == texture.operations[ 0 ].packChannels[ 1 ] );
                ASSERT_TRUE( 0 == texture.operations[ 0 ].packSources[ 2 ] && 1 == texture.operations[ 0 ].packChannels[ 2 ] );
            }
        }

        const Int32 third = scene.materials[ 2 ].metallicRoughnessTexture.textureIndex;
        ASSERT_TRUE( third > 0 && third != packed );
        if ( third > 0 )
        {
            const CAssetTexture& partial = scene.textures[ (size_t) third ];
            ASSERT_TRUE( partial.operations.size() > 1 && -1 == partial.operations[ 0 ].packSources[ 1 ] && 0 == partial.operations[ 0 ].packSources[ 2 ] );
            bool isOne = false;
            for ( size_t o=1; o<partial.operations.size(); ++o )
                isOne = isOne || ( TEXTUREOPERATION_SCALEBIAS == partial.operations[ o ].type && 2 == partial.operations[ o ].channelMask && 0.0f == partial.operations[ o ].scale && 1.0f == partial.operations[ o ].bias );
            ASSERT_TRUE( isOne );
        }
        ASSERT_TRUE( HasReportText( report, "T_Gone" ) );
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

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a static switch between two attribute bundles takes the bundle the switch value names (instance value or default)" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        CUnrealMaterialGraph& g = material.graph;
        g.outputs.clear();
        AddConstant3( g, 1, 1.0f, 0.0f, 0.0f );
        AddConstant3( g, 2, 0.0f, 0.5f, 0.0f );
        CUnrealMaterialGraph::SNode& bundleA = AddExpression( g, 3, "MakeMaterialAttributes" );
        Connect( bundleA, "EmissiveColor", 1 );
        CUnrealMaterialGraph::SNode& bundleB = AddExpression( g, 4, "MakeMaterialAttributes" );
        Connect( bundleB, "EmissiveColor", 2 );
        CUnrealMaterialGraph::SNode& select = AddExpression( g, 5, "StaticSwitchParameter" );
        SetProperty( select, "ParameterName", "UseRed" );
        SetProperty( select, "DefaultValue", true );
        Connect( select, "A", 3 );
        Connect( select, "B", 4 );
        SetOutput( g, "MaterialAttributes", 5 );
        Float32 out[ 4 ];
        UInt32 width = 0;

        // the default of the parameter picks A
        ASSERT_TRUE( IrOutput( material, "emissive", 0.5f, 0.5f, out, width ) && 3 == width && NearVector( out, 1.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.5f, 0.5f ) );

        // an instance that switches it off picks B
        material.switches[ "UseRed" ] = false;
        ASSERT_TRUE( IrOutput( material, "emissive", 0.5f, 0.5f, out, width ) && NearVector( out, 0.0f, 0.5f, 0.0f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.5f, 0.5f ) );

        // a StaticSwitch whose value comes from a static bool
        CUnrealMaterialGraph::SNode& flag = AddExpression( g, 6, "StaticBool" );
        SetProperty( flag, "DefaultValue", false );
        CUnrealMaterialGraph::SNode& staticSwitch = AddExpression( g, 7, "StaticSwitch" );
        Connect( staticSwitch, "Value", 6 );
        Connect( staticSwitch, "A", 3 );
        Connect( staticSwitch, "B", 4 );
        SetOutput( g, "MaterialAttributes", 7 );
        ASSERT_TRUE( IrOutput( material, "emissive", 0.5f, 0.5f, out, width ) && NearVector( out, 0.0f, 0.5f, 0.0f ) );
        flag.properties.FindChild( "DefaultValue" )->SetValue( CORE::CVariant( true ) );
        ASSERT_TRUE( IrOutput( material, "emissive", 0.5f, 0.5f, out, width ) && NearVector( out, 1.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.5f, 0.5f ) );

        // the chosen input is not connected: named
        select.inputs.erase( "B" );
        SetOutput( g, "MaterialAttributes", 5 );
        ASSERT_TRUE( HasUnsupportedOutput( material, "a static switch whose chosen input is not connected" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a named reroute carries an attribute bundle, a value and a static bool of the declaration with exactly its name; MakeFloat3 and BreakOutFloat3Components in both evaluators" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        CUnrealMaterialGraph& g = material.graph;
        g.outputs.clear();
        // two declarations, the name of the first is the start of the name of the second
        AddConstant3( g, 1, 1.0f, 0.0f, 0.0f );
        CUnrealMaterialGraph::SNode& wrong = AddExpression( g, 2, "MakeMaterialAttributes" );
        Connect( wrong, "EmissiveColor", 1 );
        CUnrealMaterialGraph::SNode& first = AddExpression( g, 3, "NamedRerouteDeclaration" );
        first.name = "MaterialExpressionNamedRerouteDeclaration_1";
        Connect( first, "Input", 2 );
        // MakeFloat3( 0.25, 0, BreakOutFloat3Components( ( 0.1, 0.2, 0.75 ) ).B )
        AddScalar( g, 4, 0.25f );
        AddConstant3( g, 5, 0.1f, 0.2f, 0.75f );
        CUnrealMaterialGraph::SNode& breakOut = AddExpression( g, 6, "MaterialFunctionCall" );
        SetObjectProperty( breakOut, "MaterialFunction", "/Engine/Functions/Engine_MaterialFunctions02/Utility/BreakOutFloat3Components.BreakOutFloat3Components" );
        Connect( breakOut, "FunctionInputs[0].Input", 5, "Float3" );
        CORE::CDataNode* outputs = breakOut.properties.AddChild( "FunctionOutputs" );
        static const char* const names[] = { "R", "G", "B" };
        for ( UInt32 o=0; o<3; ++o )
            outputs->AddChild( "item" )->AddChild( "Output" )->AddChild( "OutputName" )->SetValue( names[ o ] );
        CUnrealMaterialGraph::SNode& make = AddExpression( g, 7, "MaterialFunctionCall" );
        SetObjectProperty( make, "MaterialFunction", "/Engine/Functions/Engine_MaterialFunctions02/Utility/MakeFloat3.MakeFloat3" );
        Connect( make, "FunctionInputs[0].Input", 4, "X" );
        Connect( make, "FunctionInputs[2].Input", 6, "Z" );
        make.inputs[ "FunctionInputs[2].Input" ].outputIndex = 2;
        CUnrealMaterialGraph::SNode& right = AddExpression( g, 8, "MakeMaterialAttributes" );
        Connect( right, "EmissiveColor", 7 );
        CUnrealMaterialGraph::SNode& second = AddExpression( g, 9, "NamedRerouteDeclaration" );
        second.name = "MaterialExpressionNamedRerouteDeclaration_10";
        Connect( second, "Input", 8 );
        CUnrealMaterialGraph::SNode& usage = AddExpression( g, 10, "NamedRerouteUsage" );
        SetObjectProperty( usage, "Declaration", "/Game/M_Test.M_Test:MaterialExpressionNamedRerouteDeclaration_10" );
        SetOutput( g, "MaterialAttributes", 10 );
        Float32 out[ 4 ];
        UInt32 width = 0;
        ASSERT_TRUE( IrOutput( material, "emissive", 0.5f, 0.5f, out, width ) && NearVector( out, 0.25f, 0.0f, 0.75f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.5f, 0.5f ) );

        // a value
        second.inputs.clear();
        Connect( second, "Input", 7 );
        first.inputs.clear();
        Connect( first, "Input", 1 );
        g.outputs.clear();
        SetOutput( g, "EmissiveColor", 10 );
        ASSERT_TRUE( IrOutput( material, "emissive", 0.5f, 0.5f, out, width ) && NearVector( out, 0.25f, 0.0f, 0.75f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.5f, 0.5f ) );

        // a static bool
        SetProperty( AddExpression( g, 11, "StaticBool" ), "DefaultValue", true );
        second.inputs.clear();
        Connect( second, "Input", 11 );
        CUnrealMaterialGraph::SNode& staticSwitch = AddExpression( g, 12, "StaticSwitch" );
        Connect( staticSwitch, "Value", 10 );
        Connect( staticSwitch, "A", 5 );
        Connect( staticSwitch, "B", 1 );
        SetOutput( g, "EmissiveColor", 12 );
        ASSERT_TRUE( IrOutput( material, "emissive", 0.5f, 0.5f, out, width ) && NearVector( out, 0.1f, 0.2f, 0.75f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.5f, 0.5f ) );

        // a declaration the graph does not have is named, for a value and for a bundle
        usage.properties.FindChild( "Declaration" )->SetAttribute( "path", "/Game/M_Test.M_Test:MaterialExpressionNamedRerouteDeclaration_2" );
        SetOutput( g, "EmissiveColor", 10 );
        ASSERT_TRUE( HasUnsupportedOutput( material, "a named reroute without its declaration" ) );
        g.outputs.clear();
        SetOutput( g, "MaterialAttributes", 10 );
        ASSERT_TRUE( HasUnsupportedOutput( material, "a named reroute without its declaration" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: FlattenNormal is lerp( Normal, ( 0, 0, 1 ), Flatness ); a call without both inputs is refused by name" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        CUnrealMaterialGraph& g = material.graph;
        AddConstant3( g, 20, 0.6f, 0.0f, 0.8f );
        AddScalar( g, 21, 0.25f );
        CUnrealMaterialGraph::SNode& flatten = AddExpression( g, 22, "MaterialFunctionCall" );
        SetObjectProperty( flatten, "MaterialFunction", "/Engine/Functions/Engine_MaterialFunctions01/Texturing/FlattenNormal.FlattenNormal" );
        Connect( flatten, "FunctionInputs[0].Input", 20, "Normal" );
        Connect( flatten, "FunctionInputs[1].Input", 21, "Flatness" );
        SetOutput( g, "Normal", 22 );
        Float32 out[ 4 ];
        UInt32 width = 0;

        // 0.25 of the way to the flat normal: ( 0.6 * 0.75, 0, 0.8 * 0.75 + 0.25 ) in tangent space
        ASSERT_TRUE( IrOutput( material, "normal", 0.5f, 0.5f, out, width ) && 3 == width && NearVector( out, 0.45f, 0.0f, 0.85f ) );
        ASSERT_TRUE( SameOutput( material, "Normal", "normal", 0.5f, 0.5f ) );

        // flatness 0 returns the normal, flatness 1 the flat normal, flatness 2 goes through it (the lerp is not clamped)
        g.nodes[ 21 ].properties.FindChild( "R" )->SetValue( CORE::CVariant( 0.0f ) );
        ASSERT_TRUE( IrOutput( material, "normal", 0.5f, 0.5f, out, width ) && NearVector( out, 0.6f, 0.0f, 0.8f ) );
        g.nodes[ 21 ].properties.FindChild( "R" )->SetValue( CORE::CVariant( 1.0f ) );
        ASSERT_TRUE( IrOutput( material, "normal", 0.5f, 0.5f, out, width ) && NearVector( out, 0.0f, 0.0f, 1.0f ) );
        g.nodes[ 21 ].properties.FindChild( "R" )->SetValue( CORE::CVariant( 2.0f ) );
        ASSERT_TRUE( IrOutput( material, "normal", 0.5f, 0.5f, out, width ) && NearVector( out, -0.6f, 0.0f, 1.2f ) );

        // an input that is not connected: the preview values of the engine function are not in the pack
        flatten.inputs.erase( "FunctionInputs[1].Input" );
        ASSERT_TRUE( HasUnsupportedOutput( material, "the engine function FlattenNormal with these inputs" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a feature level switch takes its SM5 input, else its Default input; both missing is refused by name" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        CUnrealMaterialGraph& g = material.graph;
        AddScalar( g, 20, 0.2f );
        AddScalar( g, 21, 0.7f );
        CUnrealMaterialGraph::SNode& levels = AddExpression( g, 22, "FeatureLevelSwitch" );
        Connect( levels, "Default", 20 );
        Connect( levels, "Inputs[1]", 20 );
        SetOutput( g, "Roughness", 22 );
        Float32 out[ 4 ];
        UInt32 width = 0;
        // no SM5 override: the Default input
        ASSERT_TRUE( IrOutput( material, "roughness", 0.5f, 0.5f, out, width ) && Near( out[ 0 ], 0.2f ) );
        // the SM5 override (ERHIFeatureLevel 3)
        Connect( levels, "Inputs[3]", 21 );
        ASSERT_TRUE( IrOutput( material, "roughness", 0.5f, 0.5f, out, width ) && Near( out[ 0 ], 0.7f ) );
        ASSERT_TRUE( SameOutput( material, "Roughness", "roughness", 0.5f, 0.5f ) );
        // through a bundle
        CUnrealMaterialGraph::SNode& bundle = AddExpression( g, 23, "MakeMaterialAttributes" );
        Connect( bundle, "Roughness", 21 );
        CUnrealMaterialGraph::SNode& other = AddExpression( g, 24, "MakeMaterialAttributes" );
        Connect( other, "Roughness", 20 );
        CUnrealMaterialGraph::SNode& bundles = AddExpression( g, 25, "FeatureLevelSwitch" );
        Connect( bundles, "Default", 24 );
        Connect( bundles, "Inputs[3]", 23 );
        g.outputs.clear();
        SetOutput( g, "MaterialAttributes", 25 );
        ASSERT_TRUE( IrOutput( material, "roughness", 0.5f, 0.5f, out, width ) && Near( out[ 0 ], 0.7f ) );
        ASSERT_TRUE( SameOutput( material, "Roughness", "roughness", 0.5f, 0.5f ) );
        // no usable input
        levels.inputs.clear();
        g.outputs.clear();
        SetOutput( g, "Roughness", 22 );
        ASSERT_TRUE( HasUnsupportedOutput( material, "a feature level switch whose input for SM5 and whose Default input are not connected" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the sampler type Normal unpacks two channels to a tangent space normal with z rebuilt, linear; the alpha pin is refused" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        CUnrealMaterialGraph& g = material.graph;
        CUnrealMaterialGraph::SNode& sample = AddExpression( g, 20, "TextureSample" );
        SetObjectProperty( sample, "Texture", "/Game/Textures/T_Normal.T_Normal" );
        SetProperty( sample, "SamplerType", "SAMPLERTYPE_Normal" );
        g.outputs.clear();
        SetOutput( g, "Normal", 20 );
        CUnrealMaterialGraph::SLink& pin = g.outputs[ "Normal" ];
        pin.masked = true;
        pin.components[ 0 ] = pin.components[ 1 ] = pin.components[ 2 ] = true;
        Float32 out[ 4 ];
        UInt32 width = 0;

        // the texture reads ( u, v, 0.5, 1 ): at ( 0.75, 0.25 ) the unpacked xy is ( 0.5, -0.5 ) and z = sqrt( 1 - 0.25 - 0.25 )
        ASSERT_TRUE( IrOutput( material, "normal", 0.75f, 0.25f, out, width ) && 3 == width && NearVector( out, 0.5f, -0.5f, 0.70710678f ) );
        ASSERT_TRUE( SameOutput( material, "Normal", "normal", 0.75f, 0.25f ) );
        // xy longer than 1: z is 0
        ASSERT_TRUE( IrOutput( material, "normal", 0.95f, 0.95f, out, width ) && NearVector( out, 0.9f, 0.9f, 0.0f ) );
        // the texture of the graph is linear
        CUnrealMaterialLowering lowering( material );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( lowering.Lower( graph ) && 1 == graph.textures.GetNrOfDirectChildNodes() );
        ASSERT_FALSE( graph.textures.GetFirstChild()->GetAttributeValueOrChildValueByName( "srgb" ).AsBool( true ) );
        // a colour sampler keeps the texel as it is, sRGB
        sample.properties.FindChild( "SamplerType" )->SetValue( CORE::CVariant( "SAMPLERTYPE_Color" ) );
        CUnrealMaterialLowering colour( material );
        MATERIAL::CMaterialGraph colourGraph;
        ASSERT_TRUE( colour.Lower( colourGraph ) && colourGraph.textures.GetFirstChild()->GetAttributeValueOrChildValueByName( "srgb" ).AsBool( false ) );
        ASSERT_TRUE( IrOutput( material, "normal", 0.75f, 0.25f, out, width ) && NearVector( out, 0.75f, 0.25f, 0.5f ) );

        // the alpha pin of a normal sample: refused
        sample.properties.FindChild( "SamplerType" )->SetValue( CORE::CVariant( "SAMPLERTYPE_Normal" ) );
        g.outputs.clear();
        CUnrealMaterialGraph::SLink alpha;
        alpha.node = 20;
        alpha.outputIndex = 4;
        g.outputs[ "Roughness" ] = alpha;
        ASSERT_TRUE( HasUnsupportedOutput( material, "the alpha output of a texture sample of the sampler type SAMPLERTYPE_Normal" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: a scalar on the coordinate input of a texture sample is replicated to both coordinates" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        CUnrealMaterialGraph& g = material.graph;
        AddScalar( g, 20, 0.25f );
        CUnrealMaterialGraph::SNode& sample = AddExpression( g, 21, "TextureSample" );
        SetObjectProperty( sample, "Texture", "/Game/Textures/T_Any.T_Any" );
        Connect( sample, "Coordinates", 20, "" );
        g.outputs.clear();
        SetOutput( g, "EmissiveColor", 21 );
        CUnrealMaterialGraph::SLink& pin = g.outputs[ "EmissiveColor" ];
        pin.masked = true;
        pin.components[ 0 ] = pin.components[ 1 ] = pin.components[ 2 ] = true;
        Float32 out[ 4 ];
        UInt32 width = 0;

        // the texture reads ( u, v, 0.5, 1 ): at the coordinate ( 0.25, 0.25 ) both the lowered graph and the evaluator give ( 0.25, 0.25, 0.5 )
        ASSERT_TRUE( IrOutput( material, "emissive", 0.9f, 0.1f, out, width ) && 3 == width && NearVector( out, 0.25f, 0.25f, 0.5f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.9f, 0.1f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: customised texture coordinates that are affine in the mesh coordinates are evaluated per pixel; others are refused by name; inactive inputs are ignored" )
    try
    {
        CUnrealResolvedMaterial material;
        MakeLitMaterial( material );
        CUnrealMaterialGraph& g = material.graph;
        g.outputs.clear();
        // CustomizedUVs0 = TextureCoordinate0 * ( 2, 3 ) + ( 0.1, 0.2 ); the sample without coordinates reads the customised set 0
        AddExpression( g, 20, "TextureCoordinate" );
        CUnrealMaterialGraph::SNode& scale = AddExpression( g, 21, "Constant2Vector" );
        SetProperty( scale, "R", 2.0f );
        SetProperty( scale, "G", 3.0f );
        CUnrealMaterialGraph::SNode& multiply = AddExpression( g, 22, "Multiply" );
        Connect( multiply, "A", 20 );
        Connect( multiply, "B", 21 );
        CUnrealMaterialGraph::SNode& shift = AddExpression( g, 23, "Constant2Vector" );
        SetProperty( shift, "R", 0.1f );
        SetProperty( shift, "G", 0.2f );
        CUnrealMaterialGraph::SNode& add = AddExpression( g, 24, "Add" );
        Connect( add, "A", 22 );
        Connect( add, "B", 23 );
        SetOutput( g, "CustomizedUVs0", 24 );
        CUnrealMaterialGraph::SNode& sample = AddExpression( g, 25, "TextureSample" );
        SetObjectProperty( sample, "Texture", "/Game/Textures/T_Any.T_Any" );
        SetOutput( g, "EmissiveColor", 25 );
        CUnrealMaterialGraph::SLink& emissive = g.outputs[ "EmissiveColor" ];
        emissive.masked = true;
        emissive.components[ 0 ] = emissive.components[ 1 ] = emissive.components[ 2 ] = true;
        Float32 out[ 4 ];
        UInt32 width = 0;

        // the material customises no coordinate: the input is not active in the engine and the sample reads the mesh coordinates
        ASSERT_TRUE( IrOutput( material, "emissive", 0.25f, 0.5f, out, width ) && NearVector( out, 0.25f, 0.5f, 0.5f ) );
        // one customised coordinate: the texture is read at ( 0.25 * 2 + 0.1, 0.5 * 3 + 0.2 ) = ( 0.6, 1.7 )
        material.numCustomizedUVs = 1;
        ASSERT_TRUE( IrOutput( material, "emissive", 0.25f, 0.5f, out, width ) && 3 == width && NearVector( out, 0.6f, 1.7f, 0.5f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.25f, 0.5f ) );

        // a texture coordinate expression of that index reads it with its tiling; an index the material does not customise reads the mesh coordinates
        CUnrealMaterialGraph::SNode& coordinate = AddExpression( g, 26, "TextureCoordinate" );
        SetProperty( coordinate, "UTiling", 2.0f );
        CUnrealMaterialGraph::SNode& tiled = AddExpression( g, 27, "TextureSample" );
        SetObjectProperty( tiled, "Texture", "/Game/Textures/T_Any.T_Any" );
        Connect( tiled, "Coordinates", 26 );
        SetOutput( g, "EmissiveColor", 27 );
        g.outputs[ "EmissiveColor" ].masked = true;
        g.outputs[ "EmissiveColor" ].components[ 0 ] = g.outputs[ "EmissiveColor" ].components[ 1 ] = g.outputs[ "EmissiveColor" ].components[ 2 ] = true;
        ASSERT_TRUE( IrOutput( material, "emissive", 0.25f, 0.5f, out, width ) && NearVector( out, 1.2f, 1.7f, 0.5f ) );
        ASSERT_TRUE( SameOutput( material, "EmissiveColor", "emissive", 0.25f, 0.5f ) );
        SetProperty( coordinate, "CoordinateIndex", 1.0f );
        ASSERT_TRUE( IrOutput( material, "emissive", 0.25f, 0.5f, out, width ) && NearVector( out, 0.5f, 0.5f, 0.5f ) );

        // an expression of the vertex values that is not affine, TextureCoordinate0 * TextureCoordinate0, is refused by name
        CUnrealResolvedMaterial squared = material;
        CUnrealMaterialGraph& q = squared.graph;
        q.outputs.clear();
        CUnrealMaterialGraph::SNode& square = AddExpression( q, 30, "Multiply" );
        Connect( square, "A", 20 );
        Connect( square, "B", 20 );
        SetOutput( q, "CustomizedUVs0", 30 );
        SetOutput( q, "EmissiveColor", 25 );
        ASSERT_TRUE( HasUnsupportedOutput( squared, "is not an affine function of the mesh texture coordinates" ) );

        // a function of values that do not depend on the vertex is exact whatever it is: TextureCoordinate0 + Sine( 0.5 )
        CUnrealResolvedMaterial uniform = material;
        CUnrealMaterialGraph& u = uniform.graph;
        u.outputs.clear();
        AddScalar( u, 31, 0.5f );
        CUnrealMaterialGraph::SNode& sine = AddExpression( u, 32, "Sine" );
        Connect( sine, "Input", 31 );
        SetProperty( sine, "Period", 4.0f );
        CUnrealMaterialGraph::SNode& offset = AddExpression( u, 33, "Add" );
        Connect( offset, "A", 20 );
        Connect( offset, "B", 32 );
        SetOutput( u, "CustomizedUVs0", 33 );
        SetOutput( u, "EmissiveColor", 25 );
        u.outputs[ "EmissiveColor" ].masked = true;
        u.outputs[ "EmissiveColor" ].components[ 0 ] = u.outputs[ "EmissiveColor" ].components[ 1 ] = u.outputs[ "EmissiveColor" ].components[ 2 ] = true;
        // sin( 0.5 * 2 pi / 4 ) = sin( pi / 4 )
        ASSERT_TRUE( IrOutput( uniform, "emissive", 0.25f, 0.5f, out, width ) && Near( out[ 0 ], 0.25f + 0.70710678f ) && Near( out[ 1 ], 0.5f + 0.70710678f ) );
        ASSERT_TRUE( SameOutput( uniform, "EmissiveColor", "emissive", 0.25f, 0.5f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: the fixed array CustomizedUVs of a material package gives the inputs CustomizedUVs0 .. 7 and the sample without coordinates reads the customised set" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildCustomizedUvMaterialPackage( bytes );
        ASSERT_TRUE( WriteWorkFile( "customuv/M_Custom.uasset", bytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Materials/M_Custom", WorkVfsPath( "customuv/M_Custom.uasset" ) );
        CUnrealResolvedMaterial resolved;
        ASSERT_TRUE( CUnrealMaterialInstanceReader::Resolve( WorkVfsPath( "customuv/M_Custom.uasset" ), resolver, resolved ) );
        ASSERT_TRUE( 1 == resolved.numCustomizedUVs );
        CUnrealMaterialGraph::TLinkMap::const_iterator first = resolved.graph.outputs.find( "CustomizedUVs0" );
        CUnrealMaterialGraph::TLinkMap::const_iterator second = resolved.graph.outputs.find( "CustomizedUVs1" );
        ASSERT_TRUE( first != resolved.graph.outputs.end() && second != resolved.graph.outputs.end() );
        ASSERT_TRUE( first->second.node != second->second.node && resolved.graph.outputs.end() == resolved.graph.outputs.find( "CustomizedUVs" ) );

        // only the first coordinate is customised: the sample reads ( 0.3, 0.7 ) wherever the mesh coordinate is
        Float32 out[ 4 ];
        UInt32 width = 0;
        resolved.graph.outputs[ "EmissiveColor" ].masked = true;
        resolved.graph.outputs[ "EmissiveColor" ].components[ 0 ] = resolved.graph.outputs[ "EmissiveColor" ].components[ 1 ] = resolved.graph.outputs[ "EmissiveColor" ].components[ 2 ] = true;
        ASSERT_TRUE( IrOutput( resolved, "emissive", 0.9f, 0.2f, out, width ) && NearVector( out, 0.3f, 0.7f, 0.5f ) );
        ASSERT_TRUE( SameOutput( resolved, "EmissiveColor", "emissive", 0.9f, 0.2f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialLowering: PixelDepth, SceneDepth, SceneColor and DepthFade of a translucent material are lowered to the scene inputs of the runtime in centimetres; SceneColor viewport UVs have their origin flipped; the input mode OffsetFraction and the Refraction pin are refused by name" )
    try
    {
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        context.pixelDepth = 3.0f;      // metres
        context.sceneDepth = 3.25f;
        context.sceneColour[ 0 ] = 0.2f;
        context.sceneColour[ 1 ] = 0.4f;
        context.sceneColour[ 2 ] = 0.6f;
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;

        // DepthFade( 0.8, 50 cm ) with the scene 25 cm behind the surface: 0.8 * 0.5
        CUnrealResolvedMaterial fade;
        MakeLitMaterial( fade );
        fade.blendMode = "BLEND_Translucent";
        fade.translucencyLightingMode = "TLM_SurfacePerPixelLighting";
        CUnrealMaterialGraph::SNode& depthFade = AddExpression( fade.graph, 40, "DepthFade" );
        SetProperty( depthFade, "OpacityDefault", 0.8f );
        SetProperty( depthFade, "FadeDistanceDefault", 50.0f );
        SetOutput( fade.graph, "Opacity", 40 );
        MATERIAL::CMaterialGraph fadeGraph;
        CUnrealMaterialLowering fadeLowering( fade );
        ASSERT_TRUE( fadeLowering.Lower( fadeGraph ) );
        {
            CUvTextures textures;
            MATERIAL::CMaterialGraphEvaluator evaluator( fadeGraph, textures );
            ASSERT_TRUE( evaluator.Evaluate( "opacity", context, out, width ) && 1 == width );
            ASSERT_TRUE( ::fabs( out[ 0 ] - 0.4f ) < 1.0e-4f );
            // the surface behind the scene: no fade
            MATERIAL::CMaterialGraphEvaluator::SContext behind = context;
            behind.sceneDepth = 2.0f;
            ASSERT_TRUE( evaluator.Evaluate( "opacity", behind, out, width ) && ::fabs( out[ 0 ] ) < 1.0e-6f );
            // the fade distance and the opacity of the inputs
            CUnrealResolvedMaterial wired = fade;
            AddScalar( wired.graph, 41, 0.5f );
            AddScalar( wired.graph, 42, 100.0f );
            CUnrealMaterialGraph::SNode& wiredFade = AddExpression( wired.graph, 43, "DepthFade" );
            Connect( wiredFade, "InOpacity", 41 );
            Connect( wiredFade, "FadeDistance", 42 );
            SetOutput( wired.graph, "Opacity", 43 );
            MATERIAL::CMaterialGraph wiredGraph;
            CUnrealMaterialLowering wiredLowering( wired );
            ASSERT_TRUE( wiredLowering.Lower( wiredGraph ) );
            MATERIAL::CMaterialGraphEvaluator wiredEvaluator( wiredGraph, textures );
            ASSERT_TRUE( wiredEvaluator.Evaluate( "opacity", context, out, width ) && ::fabs( out[ 0 ] - 0.125f ) < 1.0e-4f );
        }

        // PixelDepth and SceneDepth in centimetres
        for ( UInt32 which=0; which<2; ++which )
        {
            CUnrealResolvedMaterial depth;
            MakeLitMaterial( depth );
            depth.blendMode = "BLEND_Translucent";
            depth.translucencyLightingMode = "TLM_SurfacePerPixelLighting";
            AddExpression( depth.graph, 40, 0 == which ? "PixelDepth" : "SceneDepth" );
            SetOutput( depth.graph, "Opacity", 40 );
            MATERIAL::CMaterialGraph depthGraph;
            CUnrealMaterialLowering depthLowering( depth );
            ASSERT_TRUE( depthLowering.Lower( depthGraph ) );
            CUvTextures textures;
            MATERIAL::CMaterialGraphEvaluator evaluator( depthGraph, textures );
            ASSERT_TRUE( evaluator.Evaluate( "opacity", context, out, width ) && ::fabs( out[ 0 ] - ( 0 == which ? 300.0f : 325.0f ) ) < 1.0e-2f );
        }

        // SceneColor without UVs: the colour of the pixel; with viewport UVs: v = 1 - v for the runtime
        CUnrealResolvedMaterial colour;
        MakeLitMaterial( colour );
        colour.blendMode = "BLEND_Translucent";
        colour.translucencyLightingMode = "TLM_SurfacePerPixelLighting";
        AddExpression( colour.graph, 40, "SceneColor" );
        SetOutput( colour.graph, "EmissiveColor", 40 );
        MATERIAL::CMaterialGraph colourGraph;
        CUnrealMaterialLowering colourLowering( colour );
        ASSERT_TRUE( colourLowering.Lower( colourGraph ) );
        {
            CUvTextures textures;
            MATERIAL::CMaterialGraphEvaluator evaluator( colourGraph, textures );
            ASSERT_TRUE( evaluator.Evaluate( "emissive", context, out, width ) && 3 == width );
            ASSERT_TRUE( ::fabs( out[ 0 ] - 0.2f ) < 1.0e-5f && ::fabs( out[ 1 ] - 0.4f ) < 1.0e-5f && ::fabs( out[ 2 ] - 0.6f ) < 1.0e-5f );
        }
        CUnrealResolvedMaterial uvColour = colour;
        CUnrealMaterialGraph::SNode& uvNode = AddExpression( uvColour.graph, 41, "Constant2Vector" );
        SetProperty( uvNode, "R", 0.25f );
        SetProperty( uvNode, "G", 0.75f );
        Connect( uvColour.graph.nodes[ 40 ], "Input", 41 );
        MATERIAL::CMaterialGraph uvGraph;
        CUnrealMaterialLowering uvLowering( uvColour );
        ASSERT_TRUE( uvLowering.Lower( uvGraph ) );
        Int32 sceneNode = -1;
        for ( size_t n=0; n<uvGraph.nodes.size(); ++n )
            if ( uvGraph.nodes[ n ].op == "sceneColor" )
                sceneNode = (Int32) n;
        ASSERT_TRUE( sceneNode >= 0 && 1 == uvGraph.nodes[ (size_t) sceneNode ].in.size() );
        const MATERIAL::CMaterialGraph::SNode& appended = uvGraph.nodes[ (size_t) uvGraph.nodes[ (size_t) sceneNode ].in[ 0 ] ];
        ASSERT_TRUE( appended.op == "append" && 2 == appended.in.size() && uvGraph.nodes[ (size_t) appended.in[ 1 ] ].op == "oneMinus" );

        // refused by name
        CUnrealResolvedMaterial offset = colour;
        SetProperty( offset.graph.nodes[ 40 ], "InputMode", "OffsetFraction" );
        ASSERT_TRUE( HasUnsupportedOutput( offset, "the expression SceneColor with the input mode OffsetFraction" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    PerformUnrealMaterialLayerStackTests();
}

/*-------------------------------------------------------------------------*/
