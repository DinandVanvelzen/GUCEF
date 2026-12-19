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

#include "assetpluginUNREAL_CUnrealCustomVersion.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H
#include "assetpluginUNREAL_CUnrealNiagaraGasConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGASCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#include "assetpluginUNREAL_CUnrealNiagaraMeshRenderer.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H
#include "assetpluginUNREAL_CUnrealParticleMaterialBaker.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMATERIALBAKER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#include "assetpluginUNREAL_CUnrealEngineMeshes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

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

/** Whether an item of the report holds the text */
static bool
ReportHolds( const ASSETCONVERTER::CConversionReport& report, const char* text )
{
    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                return true;
    return false;
}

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


/*-------------------------------------------------------------------------*/

/*
 *  A synthetic Niagara system in a package: the system, its emitters with their graph (nodes with the pins in the form the
 *  packages store them), renderers, simulation stages and data interfaces. The module inputs are the default values of
 *  the pins of the function call nodes, which the reader takes as the values of the inputs. The exports are placed in the
 *  order of the building function; a first pass finds the index of each name, the second writes the references.
 */

namespace NS {

typedef GUCEF::map< CORE::CString, Int32 > TIndexMap;

static CTestType NT( const char* name ) { return CTestType( name ); }
static CTestType NT( const char* name, const CTestType& a ) { return CTestType( name, a ); }

struct SInput { CORE::CString name; CORE::CString value; };
struct SFunction { CORE::CString function; CORE::CString script; GUCEF::vector< SInput > inputs; };
struct SChain { CORE::CString usage; UInt32 usageId; GUCEF::vector< SFunction > functions; };    // usageId 0: none
struct SStage { CORE::CString name; UInt32 iterations; CORE::CString behavior; UInt32 scriptId; };    // scriptId 0: no script
struct SEmitter
{
    CORE::CString name;
    GUCEF::vector< SChain > chains;
    GUCEF::vector< SStage > stages;
    CORE::CString renderer;             /**< "", "mesh" or "sprite" */
    CORE::CString material;             /**< the override material of the mesh renderer */
    CORE::CString facing;               /**< the facing mode of the mesh renderer */
    CORE::CString readsEmitter;         /**< a ParticleRead interface on the input "Particle Source" of the module whose function name is in readsFunction */
    CORE::CString readsFunction;
};
struct SScene
{
    GUCEF::vector< SEmitter > emitters;
    bool worldSize;                     /**< the user parameter WorldSpaceSize (300, 200, 100) */
};

static SFunction Fn( const char* function, const char* script ) { SFunction f; f.function = function; f.script = script; return f; }
static void In( SFunction& f, const char* name, const char* value ) { SInput i; i.name = name; i.value = value; f.inputs.push_back( i ); }

class CBuilder
{
    public:

    CTestPackageWriter writer;
    TIndexMap index;
    bool planning;
    Int32 parameterMap, niagaraPackage;
    GUCEF::map< CORE::CString, Int32 > classes;

    CBuilder( bool plan, const TIndexMap& known ) : writer( -8, 522, 1012 ), index( known ), planning( plan ), parameterMap( 0 ), niagaraPackage( 0 )
    {
        writer.packageName = "/Game/FX/NS_Test";
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::BlueprintsObjectVersion(), 4 ) );
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::Ue5MainStreamObjectVersion(), 50 ) );
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::Ue5ReleaseStreamObjectVersion(), 36 ) );
        niagaraPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Niagara" );
        parameterMap = writer.AddImport( "/Script/CoreUObject", "ScriptStruct", niagaraPackage, "NiagaraParameterMap" );
    }

    Int32 Class( const char* name )
    {
        GUCEF::map< CORE::CString, Int32 >::iterator found = classes.find( name );
        if ( found != classes.end() )
            return (*found).second;
        return classes[ name ] = writer.AddImport( "/Script/CoreUObject", "Class", niagaraPackage, name );
    }

    /** The package index of the export of the name (the index plus one) */
    Int32 Ref( const CORE::CString& name ) const
    {
        if ( planning )
            return 1;
        TIndexMap::const_iterator found = index.find( name );
        return found == index.end() ? 0 : (*found).second + 1;
    }

    Int32 Idx( const CORE::CString& name ) const { return Ref( name ) - 1; }

    void Add( const CORE::CString& name, const char* className, Int32 outer, const CTestByteWriter& body )
    {
        if ( planning )
            index[ name ] = (Int32) writer.exports.size();
        writer.AddExport( Class( className ), outer, name, body );
    }

    // the properties
    void Obj( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 ref ) { CTestPropertyWriter::SOpen o = p.Begin( name, NT( "ObjectProperty" ) ); b.I32( ref ); p.End( o ); }
    void Objs( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const GUCEF::vector< Int32 >& refs )
    {
        CTestPropertyWriter::SOpen o = p.Begin( name, NT( "ArrayProperty", NT( "ObjectProperty" ) ) );
        b.I32( (Int32) refs.size() );
        for ( size_t r=0; r<refs.size(); ++r )
            b.I32( refs[ r ] );
        p.End( o );
    }
    void Str( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const CORE::CString& value ) { CTestPropertyWriter::SOpen o = p.Begin( name, NT( "StrProperty" ) ); b.Str( value ); p.End( o ); }
    void Name( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const CORE::CString& value ) { CTestPropertyWriter::SOpen o = p.Begin( name, NT( "NameProperty" ) ); writer.names.WriteName( b, value ); p.End( o ); }
    void Bool( CTestPropertyWriter& p, const char* name, bool value ) { CTestPropertyWriter::SOpen o = p.Begin( name, NT( "BoolProperty" ), value ); p.End( o ); }
    void Int( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 value ) { CTestPropertyWriter::SOpen o = p.Begin( name, NT( "IntProperty" ) ); b.I32( value ); p.End( o ); }
    void Enum( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* enumName, const CORE::CString& value ) { CTestPropertyWriter::SOpen o = p.Begin( name, NT( "ByteProperty", NT( enumName ) ) ); writer.names.WriteName( b, value ); p.End( o ); }
    void GuidProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, UInt32 id ) { CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Guid" ), false, 0, p.IsNewLayout() ); b.Guid( CUnrealGuid( id, 0x4E53, 0x47554944, id * 7 ) ); p.End( o ); }

    // the pins of a node
    struct SLink { Int32 node; Int32 pin; };
    struct SPin { CORE::CString name; UInt8 direction; CORE::CString category; CORE::CString defaultValue; GUCEF::vector< SLink > links; };
    typedef GUCEF::map< CORE::CString, GUCEF::vector< SPin > > TPinMap;
    TPinMap pins;

    Int32 AddPin( const CORE::CString& node, const char* name, UInt8 direction, const char* category, const char* value = "" )
    {
        SPin pin;
        pin.name = name; pin.direction = direction; pin.category = category; pin.defaultValue = value;
        pins[ node ].push_back( pin );
        return (Int32) pins[ node ].size() - 1;
    }

    void Link( const CORE::CString& a, Int32 pinA, const CORE::CString& b, Int32 pinB )
    {
        SLink toB = { Idx( b ), pinB };
        SLink toA = { Idx( a ), pinA };
        pins[ a ][ pinA ].links.push_back( toB );
        pins[ b ][ pinB ].links.push_back( toA );
    }

    static CUnrealGuid PinId( Int32 nodeExport, Int32 pin ) { return CUnrealGuid( (UInt32) nodeExport + 1, (UInt32) pin + 1, 0x50494E, 0 ); }

    static void Text( CTestByteWriter& out ) { out.U32( 0 ); out.U8( 0xFF ); out.Bool32( false ); }

    static void PinRef( CTestByteWriter& out, Int32 nodeExport, Int32 pin ) { out.Bool32( false ); out.I32( nodeExport + 1 ); out.Guid( PinId( nodeExport, pin ) ); }

    void WritePins( CTestByteWriter& out, const CORE::CString& node )
    {
        const GUCEF::vector< SPin >& set = pins[ node ];
        const Int32 nodeExport = Idx( node );
        out.I32( (Int32) set.size() );
        for ( size_t q=0; q<set.size(); ++q )
        {
            const SPin& pin = set[ q ];
            PinRef( out, nodeExport, (Int32) q );
            out.I32( nodeExport + 1 );
            out.Guid( PinId( nodeExport, (Int32) q ) );
            writer.names.WriteName( out, pin.name );
            Text( out );
            out.I32( 0 );
            out.Str( "" );
            out.U8( pin.direction );
            writer.names.WriteName( out, pin.category );
            writer.names.WriteName( out, "None" );
            out.I32( "struct" == pin.category ? parameterMap : 0 );
            out.U8( 0 );
            out.Bool32( false );
            out.Bool32( false );
            out.I32( 0 );
            writer.names.WriteName( out, "None" );
            out.Guid( CUnrealGuid() );
            out.Bool32( false );
            out.Bool32( false );
            out.Bool32( false );
            out.Str( pin.defaultValue );
            out.Str( "" );
            out.I32( 0 );
            Text( out );
            out.I32( (Int32) pin.links.size() );
            for ( size_t l=0; l<pin.links.size(); ++l )
                PinRef( out, pin.links[ l ].node, pin.links[ l ].pin );
            out.I32( 0 );
            out.Bool32( true );
            out.Bool32( true );
            out.Guid( CUnrealGuid() );
            out.U32( 0 );
        }
    }

    void FinishNode( CTestPropertyWriter& p, CTestByteWriter& body, const CORE::CString& node )
    {
        p.None();
        body.Bool32( false );
        WritePins( body, node );
    }

    /** The graph nodes of one script: the function calls in a chain of parameter map pins that ends in the output node */
    void AddChain( const CORE::CString& prefix, const SChain& chain, Int32 graphRef )
    {
        CORE::CString previous;
        Int32 previousOut = 0;
        for ( size_t f=0; f<chain.functions.size(); ++f )
        {
            const SFunction& fn = chain.functions[ f ];
            const CORE::CString node = prefix + "_fn" + CORE::UInt32ToString( (UInt32) f );
            AddPin( node, "InputMap", 0, "struct" );
            const Int32 out = AddPin( node, "OutputMap", 1, "struct" );
            for ( size_t i=0; i<fn.inputs.size(); ++i )
                AddPin( node, fn.inputs[ i ].name.C_String(), 0, "real", fn.inputs[ i ].value.C_String() );
            if ( !previous.IsNULLOrEmpty() )
                Link( previous, previousOut, node, 0 );
            previous = node;
            previousOut = out;
        }
        const CORE::CString output = prefix + "_out";
        AddPin( output, "InputMap", 0, "struct" );
        if ( !previous.IsNULLOrEmpty() )
            Link( previous, previousOut, output, 0 );
    }

    void WriteChainNodes( const CORE::CString& prefix, const SChain& chain, Int32 graphRef )
    {
        for ( size_t f=0; f<chain.functions.size(); ++f )
        {
            const SFunction& fn = chain.functions[ f ];
            const CORE::CString node = prefix + "_fn" + CORE::UInt32ToString( (UInt32) f );
            const Int32 modulePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, ( CORE::CString( "/NiagaraFluids/Modules/" ) + fn.script ).C_String() );
            const Int32 script = writer.AddImport( "/Script/Niagara", "NiagaraScript", modulePackage, fn.script.C_String() );
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            Obj( p, body, "FunctionScript", script );
            Str( p, body, "FunctionDisplayName", fn.function );
            FinishNode( p, body, node );
            Add( node, "NiagaraNodeFunctionCall", graphRef, body );
        }
        const CORE::CString output = prefix + "_out";
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        Enum( p, body, "ScriptType", "ENiagaraScriptUsage", chain.usage );
        if ( 0 != chain.usageId )
            GuidProperty( p, body, "ScriptTypeId", chain.usageId );
        FinishNode( p, body, output );
        Add( output, "NiagaraNodeOutput", graphRef, body );
    }

    void Build( const SScene& scene, GUCEF::vector< UInt8 >& bytes )
    {
        const Int32 vector3 = writer.AddImport( "/Script/CoreUObject", "ScriptStruct", writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/CoreUObject" ), "Vector3f" );
        const Int32 cube = writer.AddImport( "/Script/Engine", "StaticMesh", writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Engine/BasicShapes/Cube" ), "Cube" );
        const size_t count = scene.emitters.size();

        // the system
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "EmitterHandles", NT( "ArrayProperty", StructType( "NiagaraEmitterHandle" ) ) );
            body.I32( (Int32) count );
            CTestPropertyWriter::SOpen inner;
            if ( !p.IsNewLayout() )
                inner = p.BeginInnerStructTag( "EmitterHandles", "NiagaraEmitterHandle" );
            for ( size_t e=0; e<count; ++e )
            {
                Name( p, body, "Name", scene.emitters[ e ].name );
                Bool( p, "bIsEnabled", true );
                Obj( p, body, "Instance", Ref( "emitter" + CORE::UInt32ToString( (UInt32) e ) ) );
                p.None();
            }
            if ( !p.IsNewLayout() )
                p.End( inner );
            p.End( o );
            if ( scene.worldSize )
            {
                CTestPropertyWriter::SOpen store = p.Begin( "ExposedParameters", StructType( "NiagaraParameterStore" ) );
                CTestPropertyWriter::SOpen sorted = p.Begin( "SortedParameterOffsets", NT( "ArrayProperty", StructType( "NiagaraVariableWithOffset" ) ) );
                body.I32( 1 );
                CTestPropertyWriter::SOpen innerSorted;
                if ( !p.IsNewLayout() )
                    innerSorted = p.BeginInnerStructTag( "SortedParameterOffsets", "NiagaraVariableWithOffset" );
                writer.names.WriteName( body, "User.WorldSpaceSize" );
                CTestPropertyWriter::SOpen type = p.Begin( "ClassStructOrEnum", NT( "ObjectProperty" ) );
                body.I32( vector3 );
                p.End( type );
                p.None();
                body.I32( 0 );
                if ( !p.IsNewLayout() )
                    p.End( innerSorted );
                p.End( sorted );
                CTestPropertyWriter::SOpen data = p.Begin( "ParameterData", NT( "ArrayProperty", NT( "ByteProperty" ) ) );
                body.I32( 12 );
                body.F32( 300.0f ); body.F32( 200.0f ); body.F32( 100.0f );
                p.End( data );
                p.None();
                p.End( store );
            }
            p.None();
            body.Bool32( false );
            Add( "system", "NiagaraSystem", 0, body );
        }
        for ( size_t e=0; e<count; ++e )
        {
            const SEmitter& em = scene.emitters[ e ];
            const CORE::CString id = CORE::UInt32ToString( (UInt32) e );
            GUCEF::vector< Int32 > renderers, stages;
            if ( !em.renderer.IsNULLOrEmpty() )
                renderers.push_back( Ref( "renderer" + id ) );
            for ( size_t s=0; s<em.stages.size(); ++s )
                stages.push_back( Ref( "stage" + id + "_" + CORE::UInt32ToString( (UInt32) s ) ) );
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            Str( p, body, "UniqueEmitterName", em.name );
            Obj( p, body, "GraphSource", Ref( "source" + id ) );
            if ( !renderers.empty() )
                Objs( p, body, "RendererProperties", renderers );
            if ( !stages.empty() )
                Objs( p, body, "SimulationStages", stages );
            p.None();
            body.Bool32( false );
            Add( "emitter" + id, "NiagaraEmitter", 0, body );
        }
        for ( size_t e=0; e<count; ++e )
        {
            const CORE::CString id = CORE::UInt32ToString( (UInt32) e );
            { CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); Obj( p, body, "NodeGraph", Ref( "graph" + id ) ); p.None(); body.Bool32( false ); Add( "source" + id, "NiagaraScriptSource", 0, body ); }
            { CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); body.Bool32( false ); Add( "graph" + id, "NiagaraGraph", 0, body ); }
        }
        for ( size_t e=0; e<count; ++e )
        {
            const SEmitter& em = scene.emitters[ e ];
            const CORE::CString id = CORE::UInt32ToString( (UInt32) e );
            for ( size_t s=0; s<em.stages.size(); ++s )
            {
                const CORE::CString stage = "stage" + id + "_" + CORE::UInt32ToString( (UInt32) s );
                if ( 0 != em.stages[ s ].scriptId )
                {
                    CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                    GuidProperty( p, body, "UsageId", em.stages[ s ].scriptId );
                    p.None(); body.Bool32( false );
                    Add( stage + "_script", "NiagaraScript", 0, body );
                }
                CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                Name( p, body, "SimulationStageName", em.stages[ s ].name );
                Bool( p, "bEnabled", true );
                Int( p, body, "Iterations", (Int32) em.stages[ s ].iterations );
                Enum( p, body, "ExecuteBehavior", "ENiagaraSimStageExecuteBehavior", em.stages[ s ].behavior );
                Enum( p, body, "IterationSource", "ENiagaraIterationSource", "DataInterface" );
                if ( 0 != em.stages[ s ].scriptId )
                    Obj( p, body, "Script", Ref( stage + "_script" ) );
                p.None(); body.Bool32( false );
                Add( stage, "NiagaraSimulationStageGeneric", 0, body );
            }
            if ( !em.renderer.IsNULLOrEmpty() )
            {
                CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                if ( "mesh" == em.renderer )
                {
                    CTestPropertyWriter::SOpen meshes = p.Begin( "Meshes", NT( "ArrayProperty", StructType( "NiagaraMeshRendererMeshProperties" ) ) );
                    body.I32( 1 );
                    CTestPropertyWriter::SOpen innerMeshes;
                    if ( !p.IsNewLayout() )
                        innerMeshes = p.BeginInnerStructTag( "Meshes", "NiagaraMeshRendererMeshProperties" );
                    Obj( p, body, "Mesh", cube );
                    p.None();
                    if ( !p.IsNewLayout() )
                        p.End( innerMeshes );
                    p.End( meshes );
                    if ( !em.facing.IsNULLOrEmpty() )
                        Enum( p, body, "FacingMode", "ENiagaraMeshFacingMode", em.facing );
                    if ( !em.material.IsNULLOrEmpty() )
                    {
                        const Int32 materialPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, ( CORE::CString( "/NiagaraFluids/Materials/Grid3D/Instances/" ) + em.material ).C_String() );
                        const Int32 material = writer.AddImport( "/Script/Engine", "MaterialInstanceConstant", materialPackage, em.material.C_String() );
                        CTestPropertyWriter::SOpen overrides = p.Begin( "OverrideMaterials", NT( "ArrayProperty", StructType( "NiagaraMeshMaterialOverride" ) ) );
                        body.I32( 1 );
                        CTestPropertyWriter::SOpen innerOverrides;
                        if ( !p.IsNewLayout() )
                            innerOverrides = p.BeginInnerStructTag( "OverrideMaterials", "NiagaraMeshMaterialOverride" );
                        Obj( p, body, "ExplicitMat", material );
                        p.None();
                        if ( !p.IsNewLayout() )
                            p.End( innerOverrides );
                        p.End( overrides );
                    }
                }
                p.None(); body.Bool32( false );
                Add( "renderer" + id, "mesh" == em.renderer ? "NiagaraMeshRendererProperties" : "NiagaraSpriteRendererProperties", 0, body );
            }
            if ( !em.readsEmitter.IsNULLOrEmpty() )
            {
                CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
                Str( p, body, "EmitterName", em.readsEmitter );
                p.None(); body.Bool32( false );
                Add( "di" + id, "NiagaraDataInterfaceParticleRead", 0, body );
            }
        }
        for ( size_t e=0; e<count; ++e )
        {
            const SEmitter& em = scene.emitters[ e ];
            const CORE::CString id = CORE::UInt32ToString( (UInt32) e );
            for ( size_t c=0; c<em.chains.size(); ++c )
                AddChain( "n" + id + "_" + CORE::UInt32ToString( (UInt32) c ), em.chains[ c ], Ref( "graph" + id ) );
            if ( !em.readsEmitter.IsNULLOrEmpty() )
            {
                AddPin( "set" + id, "Map", 0, "struct" );
                const Int32 setPin = AddPin( "set" + id, ( em.readsFunction + ".Particle Source" ).C_String(), 0, "object" );
                const Int32 inputPin = AddPin( "input" + id, "Out", 1, "object" );
                Link( "set" + id, setPin, "input" + id, inputPin );
            }
        }
        for ( size_t e=0; e<count; ++e )
        {
            const SEmitter& em = scene.emitters[ e ];
            const CORE::CString id = CORE::UInt32ToString( (UInt32) e );
            for ( size_t c=0; c<em.chains.size(); ++c )
                WriteChainNodes( "n" + id + "_" + CORE::UInt32ToString( (UInt32) c ), em.chains[ c ], Ref( "graph" + id ) );
            if ( !em.readsEmitter.IsNULLOrEmpty() )
            {
                { CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); FinishNode( p, body, "set" + id ); Add( "set" + id, "NiagaraNodeParameterMapSet", Ref( "graph" + id ), body ); }
                { CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); Obj( p, body, "DataInterface", Ref( "di" + id ) ); FinishNode( p, body, "input" + id ); Add( "input" + id, "NiagaraNodeInput", Ref( "graph" + id ), body ); }
            }
        }
        writer.Build( bytes );
    }
};

/** Builds the package of the scene and opens it; false when the package cannot be built or opened */
static bool
Open( const SScene& scene, GUCEF::vector< UInt8 >& bytes, CUnrealPackage& package )
{
    CBuilder plan( true, TIndexMap() );
    GUCEF::vector< UInt8 > unused;
    plan.Build( scene, unused );
    CBuilder real( false, plan.index );
    real.Build( scene, bytes );
    return !bytes.empty() && package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "NS_Test" );
}

/** The number of report items of the kind whose message holds the text */
static UInt32
CountItems( const ASSETCONVERTER::CConversionReport& report, ASSETCONVERTER::TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/** The gas emitter of the template with the values of the census, a stage script and a source emitter that feeds it */
static SScene
MakeGasScene( bool worldSize )
{
    SScene scene;
    scene.worldSize = worldSize;
    SEmitter gas;
    gas.name = "Gas";
    gas.renderer = "mesh";
    gas.material = "MI_RayMarch_Fire_Ramps";
    gas.readsEmitter = "Child";
    gas.readsFunction = "Grid3D_Gas_ParticleScatterSource001";
    SChain spawn;
    spawn.usage = "EmitterSpawnScript";
    spawn.usageId = 0;
    SFunction controls = Fn( "Grid3D_GAS_CONTROLS_SPAWN001", "Grid3D_GAS_CONTROLS_SPAWN" );
    In( controls, "Delta Time Scale", "0.4" ); In( controls, "Static Delta Time", "0.0166667" ); In( controls, "Density Buoyancy", "-200.0" );
    In( controls, "Temperature Buoyancy", "30.0" ); In( controls, "Density Dissipation", "5.0" ); In( controls, "Temperature Dissipation", "5.0" );
    In( controls, "Velocity Dissipation", "1.0" ); In( controls, "Vorticity Confinement", "20.0" ); In( controls, "Pressure Solve Iterations", "8" );
    In( controls, "Pressure Relaxation", "0.9" ); In( controls, "Lighting Res Mult", "0.5" );
    spawn.functions.push_back( controls );
    SFunction scalability = Fn( "Grid3D_GAS_SCALABILITY_SPAWN001", "Grid3D_GAS_SCALABILITY_SPAWN" );
    In( scalability, "Resolution Max Axis", "256" );
    spawn.functions.push_back( scalability );
    SFunction resolution = Fn( "SetResolution001", "Grid3D_SetResolution" );
    In( resolution, "NumCellsMaxAxis", "300" );
    spawn.functions.push_back( resolution );
    SFunction init = Fn( "Grid3D_Gas_Init001", "Grid3D_Gas_Init" );
    In( init, "Emit Radius", "50.0" ); In( init, "Density", "10.0" ); In( init, "Temperature", "50.0" );
    In( init, "Noise Frequency 1", "0.01" ); In( init, "Noise Frequency 2", "0.05" ); In( init, "Noise Speed 1", "2.0" ); In( init, "Noise Speed 2", "10.0" );
    spawn.functions.push_back( init );
    SFunction scatter = Fn( "Grid3D_Gas_ParticleScatterSource001", "Grid3D_Gas_ParticleScatterSource" );
    In( scatter, "Density Splat Size", "1" ); In( scatter, "Temperature Splat Size", "1" ); In( scatter, "Velocity Splat Size", "2" );
    In( scatter, "Velocity Mult", "0.1" ); In( scatter, "Falloff", "true" ); In( scatter, "Scale By Dt", "true" );
    spawn.functions.push_back( scatter );
    gas.chains.push_back( spawn );
    // the stages: the first has a script with a usage id, the second takes the output node by its position, the third has none
    SChain solve; solve.usage = "ParticleSimulationStageScript"; solve.usageId = 11;
    SFunction pressure = Fn( "Grid3D_PressureIteration001", "Grid3D_PressureIteration" );
    In( pressure, "Relaxation", "0.9" );
    solve.functions.push_back( pressure );
    gas.chains.push_back( solve );
    SChain advect; advect.usage = "ParticleSimulationStageScript"; advect.usageId = 12;
    SFunction advectVelocity = Fn( "Grid3D_AdvectVector001", "Grid3D_AdvectVector" );
    In( advectVelocity, "InterpolationType", "0" );
    advect.functions.push_back( advectVelocity );
    gas.chains.push_back( advect );
    SStage stage; stage.name = "Solve Pressure"; stage.iterations = 8; stage.behavior = "NotOnSimulationReset"; stage.scriptId = 11;
    gas.stages.push_back( stage );
    stage.name = "Advect Velocity"; stage.iterations = 1; stage.behavior = "Always"; stage.scriptId = 0;
    gas.stages.push_back( stage );
    stage.name = "Extra Stage"; stage.scriptId = 0;
    gas.stages.push_back( stage );
    scene.emitters.push_back( gas );

    // the emitter of the source particles: no renderer
    SEmitter child;
    child.name = "Child";
    SChain particleSpawn;
    particleSpawn.usage = "ParticleSpawnScript";
    particleSpawn.usageId = 0;
    SFunction attributes = Fn( "SetFluidSourceAttributes001", "SetFluidSourceAttributes" );
    In( attributes, "Density", "3.0" );
    particleSpawn.functions.push_back( attributes );
    child.chains.push_back( particleSpawn );
    scene.emitters.push_back( child );
    return scene;
}

/** A system with a mesh renderer emitter and a sprite emitter that aligns its sprites to the mesh orientation */
static SScene
MakeMeshScene( void )
{
    SScene scene;
    scene.worldSize = false;
    SEmitter debris;
    debris.name = "Debris";
    debris.renderer = "mesh";
    debris.facing = "ENiagaraMeshFacingMode::Velocity";
    SChain spawn;
    spawn.usage = "ParticleSpawnScript";
    spawn.usageId = 0;
    spawn.functions.push_back( Fn( "InitializeParticle001", "InitializeParticle" ) );
    debris.chains.push_back( spawn );
    scene.emitters.push_back( debris );
    SEmitter sparks;
    sparks.name = "Sparks";
    sparks.renderer = "sprite";
    SChain update;
    update.usage = "ParticleUpdateScript";
    update.usageId = 0;
    update.functions.push_back( Fn( "AlignSpriteToMeshOrientation001", "AlignSpriteToMeshOrientation" ) );
    sparks.chains.push_back( update );
    scene.emitters.push_back( sparks );
    return scene;
}

}

/*-------------------------------------------------------------------------*/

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

    GUCEF_TESTFW_TESTCASE( "Niagara meshes: the engine meshes that are documented are made with their dimensions, the others are refused by name" )
        try
        {
            CUnrealStaticMesh cube;
            CORE::CString note, refusal;
            ASSERT_TRUE( CUnrealEngineMeshes::IsEngineMesh( "/Engine/EngineMeshes/s_cube_1cm_flippednormals" ) && !CUnrealEngineMeshes::IsEngineMesh( "/Game/Meshes/Rock" ) );
            ASSERT_TRUE( CUnrealEngineMeshes::Make( "/Engine/EngineMeshes/s_cube_1cm_flippednormals", cube, note, refusal ) );
            ASSERT_TRUE( 1 == cube.lods.size() && 12 == cube.GetTriangleCount( 0 ) && note.HasSubstr( "s_cube_1cm_flippednormals" ) >= 0 );
            Float32 minimum[ 3 ] = { 0.0f, 0.0f, 0.0f }, maximum[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( cube.GetPositionBounds( 0, minimum, maximum ) );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( Near( -0.5f, minimum[ c ] ) && Near( 0.5f, maximum[ c ] ) );
            // the geometric normal of every triangle agrees with the vertex normals
            ASSERT_TRUE( Near( 1.0f, cube.lods[ 0 ].windingAgreement ) );

            CUnrealStaticMesh sphere;
            ASSERT_TRUE( CUnrealEngineMeshes::Make( "/Engine/BasicShapes/Sphere", sphere, note, refusal ) );
            ASSERT_TRUE( sphere.GetPositionBounds( 0, minimum, maximum ) );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( Near( -50.0f, minimum[ c ] ) && Near( 50.0f, maximum[ c ] ) );
            ASSERT_TRUE( Near( 1.0f, sphere.lods[ 0 ].windingAgreement ) );

            CUnrealStaticMesh plane;
            ASSERT_TRUE( CUnrealEngineMeshes::Make( "/Engine/BasicShapes/Plane", plane, note, refusal ) );
            ASSERT_TRUE( plane.GetPositionBounds( 0, minimum, maximum ) );
            ASSERT_TRUE( Near( -50.0f, minimum[ 0 ] ) && Near( 50.0f, maximum[ 0 ] ) && Near( -50.0f, minimum[ 1 ] ) && Near( 50.0f, maximum[ 1 ] ) && Near( 0.0f, minimum[ 2 ] ) && Near( 0.0f, maximum[ 2 ] ) );
            ASSERT_TRUE( 2 == plane.GetTriangleCount( 0 ) );

            // the cylinder and the cone stand along Z
            CUnrealStaticMesh cylinder, cone;
            ASSERT_TRUE( CUnrealEngineMeshes::Make( "/Engine/BasicShapes/Cylinder", cylinder, note, refusal ) );
            ASSERT_TRUE( cylinder.GetPositionBounds( 0, minimum, maximum ) );
            ASSERT_TRUE( Near( -50.0f, minimum[ 2 ] ) && Near( 50.0f, maximum[ 2 ] ) && Near( 50.0f, maximum[ 0 ] ) );
            ASSERT_TRUE( Near( 1.0f, cylinder.lods[ 0 ].windingAgreement ) );
            ASSERT_TRUE( CUnrealEngineMeshes::Make( "/Engine/BasicShapes/Cone", cone, note, refusal ) );
            ASSERT_TRUE( cone.GetPositionBounds( 0, minimum, maximum ) );
            ASSERT_TRUE( Near( -50.0f, minimum[ 2 ] ) && Near( 50.0f, maximum[ 2 ] ) );
            ASSERT_TRUE( Near( 1.0f, cone.lods[ 0 ].windingAgreement ) );

            // what the pack does not hold and the documentation does not size is refused by name
            const char* const refused[ 3 ] = { "/Engine/EditorMeshes/EditorSphere", "/Engine/EditorMeshes/Axis_Guide", "/Engine/EngineMeshes/FlattenPlaneMesh" };
            for ( UInt32 r=0; r<3; ++r )
            {
                CUnrealStaticMesh none;
                CORE::CString noNote, why;
                ASSERT_FALSE( CUnrealEngineMeshes::Make( refused[ r ], none, noNote, why ) );
                ASSERT_TRUE( why.HasSubstr( refused[ r ] ) >= 0 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara meshes: the mesh renderer properties become the mesh settings of a particle system: facing, locked axis, sorting, culling, scale, rotation, pivot, and the engine mesh with its stand-in note" )
        try
        {
            CORE::CDataNode properties( "Properties" );
            CORE::CDataNode* meshes = properties.AddChild( "Meshes" );
            CORE::CDataNode* first = meshes->AddChild( "0" );
            first->AddChild( "Mesh" )->SetAttribute( "path", "/Engine/EngineMeshes/s_cube_1cm_flippednormals" );
            CORE::CDataNode* scale = first->AddChild( "Scale" );
            scale->SetAttribute( "x", "40" ); scale->SetAttribute( "y", "40" ); scale->SetAttribute( "z", "80" );
            CORE::CDataNode* rotation = first->AddChild( "Rotation" );
            rotation->SetAttribute( "pitch", "0" ); rotation->SetAttribute( "yaw", "90" ); rotation->SetAttribute( "roll", "0" );
            CORE::CDataNode* pivot = first->AddChild( "PivotOffset" );
            pivot->SetAttribute( "x", "0" ); pivot->SetAttribute( "y", "0" ); pivot->SetAttribute( "z", "3.7" );
            first->AddChild( "PivotOffsetSpace" )->SetValue( "ENiagaraMeshPivotOffsetSpace::Mesh" );
            CORE::CDataNode* second = meshes->AddChild( "1" );
            second->AddChild( "Mesh" )->SetAttribute( "path", "/Engine/BasicShapes/Sphere" );
            properties.AddChild( "FacingMode" )->SetValue( "ENiagaraMeshFacingMode::Velocity" );
            properties.AddChild( "bLockedAxisEnable" )->SetValue( "true" );
            CORE::CDataNode* locked = properties.AddChild( "LockedAxis" );
            locked->SetAttribute( "x", "0" ); locked->SetAttribute( "y", "0" ); locked->SetAttribute( "z", "1" );
            properties.AddChild( "LockedAxisSpace" )->SetValue( "ENiagaraMeshLockedAxisSpace::World" );
            properties.AddChild( "SortMode" )->SetValue( "ENiagaraSortMode::ViewDistance" );
            properties.AddChild( "bEnableCameraDistanceCulling" )->SetValue( "true" );
            properties.AddChild( "MinCameraDistance" )->SetValue( "150" );
            properties.AddChild( "MaxCameraDistance" )->SetValue( "9000" );
            CORE::CDataNode* tiles = properties.AddChild( "SubImageSize" );
            tiles->SetAttribute( "x", "4" ); tiles->SetAttribute( "y", "2" );
            properties.AddChild( "bSubImageBlend" )->SetValue( "true" );

            CUnrealPackage package;
            CUnrealObjectPathResolver resolver;
            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CConversionReport report;
            CUnrealParticleMeshCache cache( resolver, GUCEF_NULL, scene, report );
            ASSETCONVERTER::CAssetParticleSystem system;
            // the second mesh is drawn by the particles that spawn with Particles.MeshIndex 1
            system.source.SetAttribute( "meshIndexLow", "1" );
            system.source.SetAttribute( "meshIndexHigh", "1" );
            CORE::CString::StringVector notes;
            ASSERT_TRUE( CUnrealNiagaraMeshRenderer::ReadRenderer( package, properties, "NS_Test", cache, resolver, scene, report, system, notes ) );
            ASSERT_TRUE( ASSETCONVERTER::PARTICLERENDER_MESH == system.renderer.mode );
            ASSERT_TRUE( 2 == system.meshParticles.meshes.size() && 2 == scene.meshes.size() );
            if ( 2 == system.meshParticles.meshes.size() )
            {
                const ASSETCONVERTER::CAssetParticleSystem::SMeshEntry& a = system.meshParticles.meshes[ 0 ];
                const ASSETCONVERTER::CAssetParticleSystem::SMeshEntry& b = system.meshParticles.meshes[ 1 ];
                ASSERT_TRUE( a.mesh >= 0 && b.mesh >= 0 && a.mesh != b.mesh );
                ASSERT_TRUE( Near( 0.0f, a.weight ) && Near( 1.0f, b.weight ) );
                ASSERT_TRUE( Near( 40.0f, a.scale[ 0 ] ) && Near( 40.0f, a.scale[ 1 ] ) && Near( 80.0f, a.scale[ 2 ] ) );
                ASSERT_TRUE( Near( 3.7f, a.pivot[ 2 ] ) && Near( 0.0f, a.pivot[ 0 ] ) );
                // a yaw of 90 degrees is a turn of 90 degrees about Z
                ASSERT_TRUE( Near( 0.70710678f, a.rotation[ 2 ] ) && Near( 0.70710678f, a.rotation[ 3 ] ) && Near( 0.0f, a.rotation[ 0 ] ) && Near( 0.0f, a.rotation[ 1 ] ) );
                ASSERT_TRUE( Near( 1.0f, b.rotation[ 3 ] ) );
            }
            // the report names the stand-in of the engine cube
            ASSERT_TRUE( ReportHolds( report, "s_cube_1cm_flippednormals" ) );
            ASSERT_TRUE( ASSETCONVERTER::PARTICLEMESHFACING_VELOCITY == system.meshParticles.facing );
            ASSERT_TRUE( system.meshParticles.lockedAxisEnabled && Near( 1.0f, system.meshParticles.lockedAxis[ 2 ] ) && ASSETCONVERTER::PARTICLESPACE_WORLD == system.meshParticles.lockedAxisSpace );
            ASSERT_TRUE( ASSETCONVERTER::PARTICLESORT_DISTANCE == system.renderer.sortMode );
            ASSERT_TRUE( Near( 150.0f, system.meshParticles.minCameraDistance ) && Near( 9000.0f, system.meshParticles.maxCameraDistance ) );
            ASSERT_TRUE( system.textureSheet.enabled && 4 == system.textureSheet.tilesX && 2 == system.textureSheet.tilesY && system.meshParticles.subUvBlend );
            // the mesh axes of the source and the notes that name what the engine does not document
            ASSERT_TRUE( Near( 1.0f, system.meshParticles.facingAxis[ 0 ] ) && Near( 1.0f, system.meshParticles.upAxis[ 2 ] ) );
            bool facingNote = false, pivotNote = false, billboards = false;
            for ( size_t n=0; n<notes.size(); ++n )
            {
                facingNote = facingNote || notes[ n ].HasSubstr( "does not document which mesh axis" ) >= 0;
                pivotNote = pivotNote || notes[ n ].HasSubstr( "does not document the sign" ) >= 0;
                billboards = billboards || notes[ n ].HasSubstr( "billboards" ) >= 0;
            }
            ASSERT_TRUE( facingNote && pivotNote && !billboards );

            // a mesh that cannot be made leaves a renderer with no mesh, and the report names the mesh
            CORE::CDataNode empty( "Properties" );
            CORE::CDataNode* editorMeshes = empty.AddChild( "Meshes" );
            editorMeshes->AddChild( "0" )->AddChild( "Mesh" )->SetAttribute( "path", "/Engine/EditorMeshes/EditorSphere" );
            ASSETCONVERTER::CAssetParticleSystem none;
            CORE::CString::StringVector noneNotes;
            ASSERT_FALSE( CUnrealNiagaraMeshRenderer::ReadRenderer( package, empty, "NS_Test", cache, resolver, scene, report, none, noneNotes ) );
            ASSERT_TRUE( ReportHolds( report, "EditorSphere" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara meshes: the mesh modules: scale at the spawn, the start orientation, the rotation about an axis in turns per second, a constant orientation, the mesh index" )
        try
        {
            // Particles.Scale: one random factor for the three axes, between 0.5 and 1.5, 100 centimetres per unit
            ASSETCONVERTER::CAssetParticleSystem scaled;
            const Float32 low[ 3 ] = { 0.5f, 0.5f, 0.5f };
            const Float32 high[ 3 ] = { 1.5f, 1.5f, 1.5f };
            CUnrealNiagaraMeshRenderer::ApplyScale( V::Random( 3, low, high ), true, scaled );
            ASSERT_TRUE( Near( 100.0f, scaled.startSize.GetAverage() ) && scaled.meshParticles.scaleUniform );
            ASSERT_TRUE( Near( 0.5f, scaled.meshParticles.scaleMin[ 1 ] ) && Near( 1.5f, scaled.meshParticles.scaleMax[ 1 ] ) );

            // three different components are not one random factor
            ASSETCONVERTER::CAssetParticleSystem perAxis;
            const Float32 axes[ 3 ] = { 1.0f, 2.0f, 4.0f };
            CUnrealNiagaraMeshRenderer::ApplyScale( V::Constant( 3, axes ), false, perAxis );
            ASSERT_TRUE( !perAxis.meshParticles.scaleUniform && Near( 4.0f, perAxis.meshParticles.scaleMin[ 2 ] ) && Near( 4.0f, perAxis.meshParticles.scaleMax[ 2 ] ) );

            // UpdateMeshOrientation: half a turn per second about Z is 180 degrees per second
            ASSETCONVERTER::CAssetParticleSystem spun;
            CORE::CString::StringVector notes;
            const Float32 up[ 3 ] = { 0.0f, 0.0f, 1.0f };
            CUnrealNiagaraMeshRenderer::ApplyUpdateOrientation( V::Scalar( 0.5f ), V::Constant( 3, up ), "UpdateMeshOrientation", spun, notes );
            ASSERT_TRUE( spun.angularVelocity3D && Near( 180.0f, spun.angularVelocity.GetAverage() ) && Near( 0.0f, spun.angularVelocityX.GetAverage() ) && Near( 0.0f, spun.angularVelocityY.GetAverage() ) );
            ASSERT_TRUE( notes.empty() );

            // InitialMeshOrientation: a random rotation of up to a quarter turn about X is a start rotation of 0 to 90 degrees about X
            ASSETCONVERTER::CAssetParticleSystem turned;
            const Float32 turnLow[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const Float32 turnHigh[ 3 ] = { 0.25f, 0.0f, 0.0f };
            const V turn = V::Random( 3, turnLow, turnHigh );
            CORE::CString::StringVector turnNotes;
            CUnrealNiagaraMeshRenderer::ApplyInitialOrientation( GUCEF_NULL, GUCEF_NULL, &turn, "InitialMeshOrientation", turned, turnNotes );
            ASSERT_TRUE( turned.startRotation3D && Near( 0.0f, turned.startRotationX.GetMinimum() ) && Near( 90.0f, turned.startRotationX.GetMaximum() ) );

            // an orientation vector that is fixed turns the mesh axis +X to it: +X to +Y is a quarter turn about Z
            ASSETCONVERTER::CAssetParticleSystem aimed;
            const Float32 toY[ 3 ] = { 0.0f, 1.0f, 0.0f };
            const V aim = V::Constant( 3, toY );
            CORE::CString::StringVector aimNotes;
            CUnrealNiagaraMeshRenderer::ApplyInitialOrientation( &aim, GUCEF_NULL, GUCEF_NULL, "InitialMeshOrientation", aimed, aimNotes );
            ASSERT_TRUE( 1 == aimed.meshParticles.meshes.size() && aimed.meshParticles.meshes[ 0 ].mesh < 0 );
            if ( 1 == aimed.meshParticles.meshes.size() )
                ASSERT_TRUE( Near( 0.70710678f, aimed.meshParticles.meshes[ 0 ].rotation[ 2 ] ) && Near( 0.70710678f, aimed.meshParticles.meshes[ 0 ].rotation[ 3 ] ) );

            // a vector that depends on the particle is refused by name, nothing is rotated
            ASSETCONVERTER::CAssetParticleSystem varying;
            const Float32 varyLow[ 3 ] = { 0.0f, 0.0f, 1.0f };
            const Float32 varyHigh[ 3 ] = { 1.0f, 0.0f, 0.0f };
            const V vary = V::Random( 3, varyLow, varyHigh );
            CORE::CString::StringVector varyNotes;
            CUnrealNiagaraMeshRenderer::ApplyInitialOrientation( &vary, GUCEF_NULL, GUCEF_NULL, "InitialMeshOrientation", varying, varyNotes );
            ASSERT_TRUE( 1 == varyNotes.size() && varyNotes[ 0 ].HasSubstr( "InitialMeshOrientation" ) >= 0 );

            // Particles.MeshOrientation as a constant quaternion (a quarter turn about Z) is the rotation of every mesh
            ASSETCONVERTER::CAssetParticleSystem assigned;
            const Float32 quarter[ 4 ] = { 0.0f, 0.0f, 0.70710678f, 0.70710678f };
            CORE::CString::StringVector assignNotes;
            CUnrealNiagaraMeshRenderer::ApplyOrientationAssignment( V::Constant( 4, quarter ), assigned, assignNotes );
            ASSERT_TRUE( 1 == assigned.meshParticles.meshes.size() && assignNotes.empty() );
            if ( 1 == assigned.meshParticles.meshes.size() )
                ASSERT_TRUE( Near( 0.70710678f, assigned.meshParticles.meshes[ 0 ].rotation[ 2 ] ) );

            // Particles.MeshIndex: 1 to 2 draws the meshes 1 and 2
            ASSETCONVERTER::CAssetParticleSystem indexed;
            const Float32 indexLow[ 1 ] = { 1.0f };
            const Float32 indexHigh[ 1 ] = { 2.0f };
            CORE::CString::StringVector indexNotes;
            CUnrealNiagaraMeshRenderer::ApplyMeshIndex( V::Random( 1, indexLow, indexHigh ), indexed, indexNotes );
            ASSERT_TRUE( 1 == indexed.source.GetAttributeValue( "meshIndexLow" ).AsInt32() && 2 == indexed.source.GetAttributeValue( "meshIndexHigh" ).AsInt32() );

            // the rotator of the engine: yaw 90 is a quarter turn about Z, pitch 90 a quarter turn about -Y, roll 90 a quarter turn about -X (the engine's sign convention of FRotator)
            Float32 q[ 4 ];
            CUnrealNiagaraMeshRenderer::RotatorToQuaternion( 0.0f, 90.0f, 0.0f, q );
            ASSERT_TRUE( Near( 0.70710678f, q[ 2 ] ) && Near( 0.70710678f, q[ 3 ] ) && Near( 0.0f, q[ 0 ] ) && Near( 0.0f, q[ 1 ] ) );
            CUnrealNiagaraMeshRenderer::RotatorToQuaternion( 90.0f, 0.0f, 0.0f, q );
            ASSERT_TRUE( Near( -0.70710678f, q[ 1 ] ) && Near( 0.70710678f, q[ 3 ] ) );
            CUnrealNiagaraMeshRenderer::RotatorToQuaternion( 0.0f, 0.0f, 90.0f, q );
            ASSERT_TRUE( Near( -0.70710678f, q[ 0 ] ) && Near( 0.70710678f, q[ 3 ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara meshes: sprites aligned to Particles.MeshOrientation are mesh particles of a quad of 1 cm whose scale is the sprite size, with the orientation of the emitter" )
        try
        {
            CUnrealStaticMesh quad;
            CORE::CString note, refusal;
            ASSERT_TRUE( CUnrealEngineMeshes::IsEngineMesh( CUnrealEngineMeshes::GetSpriteQuadPath() ) );
            ASSERT_TRUE( CUnrealEngineMeshes::Make( CUnrealEngineMeshes::GetSpriteQuadPath(), quad, note, refusal ) );
            ASSERT_TRUE( note.IsNULLOrEmpty() && 2 == quad.GetTriangleCount( 0 ) && Near( 1.0f, quad.lods[ 0 ].windingAgreement ) );
            Float32 minimum[ 3 ] = { 0.0f, 0.0f, 0.0f }, maximum[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( quad.GetPositionBounds( 0, minimum, maximum ) );
            ASSERT_TRUE( Near( 0.0f, minimum[ 0 ] ) && Near( 0.0f, maximum[ 0 ] ) && Near( -0.5f, minimum[ 1 ] ) && Near( 0.5f, maximum[ 1 ] ) && Near( -0.5f, minimum[ 2 ] ) && Near( 0.5f, maximum[ 2 ] ) );
            ASSERT_TRUE( quad.lods[ 0 ].sections.size() == 1 && Near( 1.0f, quad.lods[ 0 ].sections[ 0 ].normals[ 0 ] ) );

            // the sprites: a size between 20 and 40 centimetres, rotating, with a size over the lifetime
            ASSETCONVERTER::CAssetParticleSystem sprites;
            sprites.startSize = ASSETCONVERTER::CAssetParticleCurve::RandomBetween( 20.0f, 40.0f );
            sprites.startRotation = ASSETCONVERTER::CAssetParticleCurve( 15.0f );
            sprites.sizeOverLifetimeEnabled = true;
            sprites.sizeOverLifetime = ASSETCONVERTER::CAssetParticleCurve( 0.5f );
            // the emitter's orientation: the template of the mesh modules, a quarter turn about Z
            ASSETCONVERTER::CAssetParticleSystem aligned;
            const Float32 quarter[ 4 ] = { 0.0f, 0.0f, 0.70710678f, 0.70710678f };
            CORE::CString::StringVector notes;
            CUnrealNiagaraMeshRenderer::ApplyOrientationAssignment( V::Constant( 4, quarter ), aligned, notes );
            CUnrealNiagaraMeshRenderer::ApplySpriteQuad( sprites, 7, aligned, notes );
            ASSERT_TRUE( ASSETCONVERTER::PARTICLERENDER_MESH == aligned.renderer.mode && 7 == aligned.renderer.mesh );
            ASSERT_TRUE( 1 == aligned.meshParticles.meshes.size() && 7 == aligned.meshParticles.meshes[ 0 ].mesh && Near( 1.0f, aligned.meshParticles.meshes[ 0 ].weight ) );
            ASSERT_TRUE( Near( 0.70710678f, aligned.meshParticles.meshes[ 0 ].rotation[ 2 ] ) && Near( 0.70710678f, aligned.meshParticles.meshes[ 0 ].rotation[ 3 ] ) );
            ASSERT_TRUE( ASSETCONVERTER::PARTICLEMESHFACING_DEFAULT == aligned.meshParticles.facing && !aligned.meshParticles.lockedAxisEnabled );
            // the sprite size in centimetres is the scale of the quad of 1 cm
            ASSERT_TRUE( Near( 100.0f, aligned.startSize.GetAverage() ) && aligned.meshParticles.scaleUniform );
            ASSERT_TRUE( Near( 20.0f, aligned.meshParticles.scaleMin[ 1 ] ) && Near( 40.0f, aligned.meshParticles.scaleMax[ 1 ] ) && Near( 40.0f, aligned.meshParticles.scaleMax[ 2 ] ) );
            ASSERT_TRUE( aligned.sizeOverLifetimeEnabled && Near( 0.5f, aligned.sizeOverLifetime.GetAverage() ) );
            // what the engine does not document is named, the sprite rotation is refused by name
            bool axesNote = false, rotationNote = false;
            for ( size_t n=0; n<notes.size(); ++n )
            {
                axesNote = axesNote || notes[ n ].HasSubstr( "does not document which axes" ) >= 0;
                rotationNote = rotationNote || notes[ n ].HasSubstr( "Particles.SpriteRotation" ) >= 0;
            }
            ASSERT_TRUE( axesNote && rotationNote && aligned.startRotation.IsZero() );

            // a sprite size per axis is the scale per axis
            ASSETCONVERTER::CAssetParticleSystem wide;
            wide.startSize3D = true;
            wide.startSize = ASSETCONVERTER::CAssetParticleCurve( 10.0f );
            wide.startSizeY = ASSETCONVERTER::CAssetParticleCurve( 30.0f );
            ASSETCONVERTER::CAssetParticleSystem wideOut;
            CORE::CString::StringVector wideNotes;
            CUnrealNiagaraMeshRenderer::ApplySpriteQuad( wide, 7, wideOut, wideNotes );
            ASSERT_TRUE( !wideOut.meshParticles.scaleUniform && Near( 1.0f, wideOut.meshParticles.scaleMax[ 0 ] ) && Near( 10.0f, wideOut.meshParticles.scaleMax[ 1 ] ) && Near( 30.0f, wideOut.meshParticles.scaleMax[ 2 ] ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara meshes: the material graph of mesh particles is baked like that of sprites, repeating outside the unit square of the UV set; sprites keep the clamped picture" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            BuildEditorOnlyMaterialPackage( true, false, false, bytes );
            ASSERT_TRUE( WriteWorkFile( "material/M_BakeMesh.uasset", bytes ) );
            CUnrealObjectPathResolver resolver;
            resolver.AddPackage( "/Game/FX/M_BakeMesh", WorkVfsPath( "material/M_BakeMesh.uasset" ) );

            for ( UInt32 pass=0; pass<2; ++pass )
            {
                const bool meshes = 0 == pass;
                ASSETCONVERTER::CAssetScene scene;
                ASSETCONVERTER::CAssetMaterial material;
                material.name = "M_BakeMesh";
                material.source.properties.SetAttribute( "objectPath", "/Game/FX/M_BakeMesh.M_BakeMesh" );
                scene.materials.push_back( material );
                ASSETCONVERTER::CAssetParticleSystem system;
                system.renderer.mode = meshes ? ASSETCONVERTER::PARTICLERENDER_MESH : ASSETCONVERTER::PARTICLERENDER_BILLBOARD;
                system.renderer.material = 0;
                scene.particleSystems.push_back( system );
                ASSETCONVERTER::CConversionReport report;
                ASSERT_TRUE( 1 == CUnrealParticleMaterialBaker::Bake( resolver, GUCEF_NULL, WorkVfsPath( meshes ? "bakemesh/a" : "bakeflat/a" ), scene, report ) );
                ASSERT_TRUE( 1 == scene.textures.size() && scene.materials[ 0 ].baseColorTexture.textureIndex >= 0 );
                if ( 1 == scene.textures.size() )
                {
                    ASSERT_TRUE( ( meshes ? IMAGE::WRAPMODE_REPEAT : IMAGE::WRAPMODE_CLAMP ) == scene.textures[ 0 ].wrapS );
                    ASSERT_TRUE( ( meshes ? IMAGE::WRAPMODE_REPEAT : IMAGE::WRAPMODE_CLAMP ) == scene.textures[ 0 ].wrapT );
                }
                bool noted = false;
                const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
                for ( size_t e=0; e<entries.size(); ++e )
                    for ( size_t i=0; i<entries[ e ].items.size(); ++i )
                        noted = noted || entries[ e ].items[ i ].message.HasSubstr( "unit square of the first UV set" ) >= 0;
                ASSERT_TRUE( noted == meshes );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara system package: the Grid3D gas emitter becomes a gas simulation at its own node, the source emitter keeps its particles, the stages are read" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            CUnrealPackage package;
            ASSERT_TRUE( NS::Open( NS::MakeGasScene( true ), bytes, package ) );
            CUnrealObjectPathResolver resolver;
            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CConversionReport report;
            UInt32 root = 0;
            ASSERT_TRUE( CUnrealNiagaraSystemConverter::AddToScene( package, 0, resolver, scene, report, root ) );

            // the reader: the stages with their modules, the one without a usage id by position, the one without an output by name
            {
                CUnrealNiagaraParameterStore user;
                CUnrealNiagaraEmitterReader reader;
                ASSERT_TRUE( reader.ReadEmitter( package, 1, user ) );
                ASSERT_TRUE( CUnrealNiagaraGasConverter::IsGasEmitter( reader ) );
                const CUnrealNiagaraEmitterReader::TSimulationStageVector& stages = reader.GetSimulationStages();
                ASSERT_TRUE( 3 == stages.size() );
                if ( 3 == stages.size() )
                {
                    ASSERT_TRUE( "Solve Pressure" == stages[ 0 ].name && 8 == stages[ 0 ].iterations && "NotOnSimulationReset" == stages[ 0 ].executeBehavior && "DataInterface" == stages[ 0 ].iterationSource );
                    ASSERT_TRUE( stages[ 0 ].modulesFound && !stages[ 0 ].matchedByOrder && 1 == stages[ 0 ].modules.size() && "Grid3D_PressureIteration" == stages[ 0 ].modules[ 0 ].scriptName );
                    ASSERT_TRUE( stages[ 1 ].modulesFound && stages[ 1 ].matchedByOrder && 1 == stages[ 1 ].modules.size() && "Grid3D_AdvectVector" == stages[ 1 ].modules[ 0 ].scriptName );
                    ASSERT_TRUE( !stages[ 2 ].modulesFound && stages[ 2 ].modules.empty() );
                }
                ASSERT_TRUE( "Child" == CUnrealNiagaraGasConverter::FindSourceEmitter( reader ) );
            }

            // the scene: one gas at the node of the emitter, the source emitter as a particle system without a renderer
            ASSERT_TRUE( 1 == scene.gasSimulations.size() && 0 == scene.meshes.size() );
            ASSERT_TRUE( 1 == scene.particleSystems.size() && ASSETCONVERTER::PARTICLERENDER_NONE == scene.particleSystems[ 0 ].renderer.mode );
            Int32 gasNode = -1, childNode = -1;
            for ( size_t n=0; n<scene.nodes.size(); ++n )
            {
                if ( "Gas" == scene.nodes[ n ].name ) gasNode = (Int32) n;
                if ( "Child" == scene.nodes[ n ].name ) childNode = (Int32) n;
            }
            ASSERT_TRUE( gasNode >= 0 && childNode >= 0 && (Int32) root == scene.nodes[ (size_t) gasNode ].parent );
            ASSERT_TRUE( 0 == scene.nodes[ (size_t) gasNode ].gasSimulation && 0 == scene.nodes[ (size_t) childNode ].particleSystem );

            // the values of the emitter in the units of the pack
            const ASSETCONVERTER::CAssetGasSimulation gas = scene.gasSimulations[ 0 ];
            ASSERT_TRUE( Near( 300.0f, gas.extents[ 0 ] ) && Near( 200.0f, gas.extents[ 1 ] ) && Near( 100.0f, gas.extents[ 2 ] ) );
            ASSERT_TRUE( 256 == gas.resolutionMaxAxis && 8 == gas.pressureIterations );
            ASSERT_TRUE( Near( 0.4f, gas.deltaTimeScale ) && Near( 0.0166667f, gas.staticDeltaTime, 1e-6f ) && Near( 0.9f, gas.pressureRelaxation ) && Near( 0.5f, gas.lightingResMult ) );
            ASSERT_TRUE( Near( -200.0f, gas.densityBuoyancy ) && Near( 30.0f, gas.temperatureBuoyancy ) );
            ASSERT_TRUE( Near( 5.0f, gas.densityDissipation ) && Near( 5.0f, gas.temperatureDissipation ) && Near( 1.0f, gas.velocityDissipation ) && Near( 20.0f, gas.vorticityConfinement ) );
            ASSERT_TRUE( 2 == gas.sources.size() );
            if ( 2 == gas.sources.size() )
            {
                ASSERT_TRUE( -1 == gas.sources[ 0 ].sourceParticleSystem && Near( 50.0f, gas.sources[ 0 ].radius ) && Near( 10.0f, gas.sources[ 0 ].density ) && Near( 50.0f, gas.sources[ 0 ].temperature ) );
                ASSERT_TRUE( Near( 0.01f, gas.sources[ 0 ].noiseFrequency[ 0 ], 1e-6f ) && Near( 0.05f, gas.sources[ 0 ].noiseFrequency[ 1 ], 1e-6f ) && Near( 2.0f, gas.sources[ 0 ].noiseSpeed[ 0 ] ) && Near( 10.0f, gas.sources[ 0 ].noiseSpeed[ 1 ] ) );
                ASSERT_TRUE( 0 == gas.sources[ 1 ].sourceParticleSystem );
                ASSERT_TRUE( 1 == gas.sources[ 1 ].splatCellsDensity && 1 == gas.sources[ 1 ].splatCellsTemperature && 2 == gas.sources[ 1 ].splatCellsVelocity );
                ASSERT_TRUE( Near( 0.1f, gas.sources[ 1 ].velocityMult ) && gas.sources[ 1 ].falloff && gas.sources[ 1 ].scaleByDt );
            }
            // the ramp of the engine instance of the volume material
            ASSERT_TRUE( 5 == gas.temperatureRamp.size() );
            if ( 5 == gas.temperatureRamp.size() )
                ASSERT_TRUE( Near( 0.25f, gas.temperatureRamp[ 1 ].t ) && Near( 0.5f, gas.temperatureRamp[ 1 ].colour[ 0 ] ) && Near( 0.05f, gas.temperatureRamp[ 1 ].colour[ 1 ] ) && Near( 0.85f, gas.temperatureRamp[ 4 ].colour[ 2 ] ) );

            // what the package does not tell is reported by name
            ASSERT_TRUE( ReportHolds( report, "VERIFY-G1" ) && ReportHolds( report, "VERIFY-G4" ) && ReportHolds( report, "VERIFY-G6" ) && ReportHolds( report, "VERIFY-G7" ) );
            ASSERT_TRUE( ReportHolds( report, "the stage \"Extra Stage\" is not a stage of the gas template" ) );
            ASSERT_TRUE( ReportHolds( report, "the script of the stage \"Advect Velocity\" has no usage id" ) );
            ASSERT_TRUE( ReportHolds( report, "the stage \"Compute Curl\" of the gas template is not in the emitter" ) );
            ASSERT_TRUE( ReportHolds( report, "the grid resolution is the quality level value of the scalability module (256 cells" ) );
            ASSERT_TRUE( 0 == NS::CountItems( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "the Grid3D gas is not converted" ) );

            // the normaliser: metres, up is +Y; the system of the Unreal converters is X right, Z up, -Y forward: source Z becomes Y, source Y becomes -Z, X stays
            ASSERT_TRUE( ASSETCONVERTER::CAssetNormaliser::Normalise( scene, report ) );
            const ASSETCONVERTER::CAssetGasSimulation& normalised = scene.gasSimulations[ 0 ];
            ASSERT_TRUE( Near( 3.0f, normalised.extents[ 0 ] ) && Near( 1.0f, normalised.extents[ 1 ] ) && Near( 2.0f, normalised.extents[ 2 ] ) );
            ASSERT_TRUE( Near( -2.0f, normalised.densityBuoyancy ) && Near( 0.3f, normalised.temperatureBuoyancy ) );
            if ( 2 == normalised.sources.size() )
            {
                ASSERT_TRUE( Near( 0.5f, normalised.sources[ 0 ].radius ) && Near( 1.0f, normalised.sources[ 0 ].noiseFrequency[ 0 ] ) && Near( 5.0f, normalised.sources[ 0 ].noiseFrequency[ 1 ] ) );
                ASSERT_TRUE( Near( 2.0f, normalised.sources[ 0 ].noiseSpeed[ 0 ] ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara system package: a Grid3D gas emitter without a stored WorldSpaceSize is refused by name and its source emitter keeps its particles" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            CUnrealPackage package;
            ASSERT_TRUE( NS::Open( NS::MakeGasScene( false ), bytes, package ) );
            CUnrealObjectPathResolver resolver;
            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CConversionReport report;
            UInt32 root = 0;
            // the system converts nothing that is drawn: the gas is refused and the other emitter has no renderer
            CUnrealNiagaraSystemConverter::AddToScene( package, 0, resolver, scene, report, root );
            ASSERT_TRUE( 0 == scene.gasSimulations.size() );
            ASSERT_TRUE( 1 == NS::CountItems( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "the Grid3D gas is not converted" ) );
            ASSERT_TRUE( ReportHolds( report, "WorldSpaceSize" ) && ReportHolds( report, "VERIFY-G2" ) );
            for ( size_t n=0; n<scene.nodes.size(); ++n )
                ASSERT_TRUE( scene.nodes[ n ].gasSimulation < 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara system package: a mesh renderer emitter becomes a mesh particle system, and sprites aligned to the mesh orientation become a quad of the mesh particles" )
        try
        {
            GUCEF::vector< UInt8 > bytes;
            CUnrealPackage package;
            ASSERT_TRUE( NS::Open( NS::MakeMeshScene(), bytes, package ) );
            CUnrealObjectPathResolver resolver;
            ASSETCONVERTER::CAssetScene scene;
            ASSETCONVERTER::CConversionReport report;
            UInt32 root = 0;
            ASSERT_TRUE( CUnrealNiagaraSystemConverter::AddToScene( package, 0, resolver, scene, report, root ) );
            ASSERT_TRUE( 2 == scene.particleSystems.size() && 2 == scene.meshes.size() && 0 == scene.gasSimulations.size() );
            Int32 debris = -1, sparks = -1;
            for ( size_t n=0; n<scene.nodes.size(); ++n )
            {
                if ( "Debris" == scene.nodes[ n ].name ) debris = scene.nodes[ n ].particleSystem;
                if ( "Sparks" == scene.nodes[ n ].name ) sparks = scene.nodes[ n ].particleSystem;
            }
            ASSERT_TRUE( debris >= 0 && sparks >= 0 );
            if ( debris >= 0 && sparks >= 0 )
            {
                // M4: the engine cube of the mesh renderer, facing the velocity
                const ASSETCONVERTER::CAssetParticleSystem& mesh = scene.particleSystems[ (size_t) debris ];
                ASSERT_TRUE( ASSETCONVERTER::PARTICLERENDER_MESH == mesh.renderer.mode );
                ASSERT_TRUE( 1 == mesh.meshParticles.meshes.size() && mesh.meshParticles.meshes[ 0 ].mesh >= 0 && mesh.renderer.mesh == mesh.meshParticles.meshes[ 0 ].mesh );
                ASSERT_TRUE( ASSETCONVERTER::PARTICLEMESHFACING_VELOCITY == mesh.meshParticles.facing );

                // M8: the sprites are the quad of the engine, with the axes of the module
                const ASSETCONVERTER::CAssetParticleSystem& quad = scene.particleSystems[ (size_t) sparks ];
                ASSERT_TRUE( ASSETCONVERTER::PARTICLERENDER_MESH == quad.renderer.mode );
                ASSERT_TRUE( 1 == quad.meshParticles.meshes.size() && quad.meshParticles.meshes[ 0 ].mesh >= 0 && quad.meshParticles.meshes[ 0 ].mesh != mesh.meshParticles.meshes[ 0 ].mesh );
                ASSERT_TRUE( ASSETCONVERTER::PARTICLEMESHFACING_DEFAULT == quad.meshParticles.facing && !quad.meshParticles.lockedAxisEnabled );
                ASSERT_TRUE( Near( 1.0f, quad.meshParticles.facingAxis[ 0 ] ) && Near( 1.0f, quad.meshParticles.upAxis[ 2 ] ) );
                ASSERT_TRUE( ReportHolds( report, "AlignSpriteToMeshOrientation" ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
