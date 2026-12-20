/*
 *  pluginglueOGRE: compiles the material graph (MATERIAL::CMaterialGraph) into run time shader system programs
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#include "gucefMATERIAL_CMaterialGraphCustomCode.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#include "gucefMATERIAL_CMaterialGraphIntrinsics.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#include "OgreShaderFunctionAtom.h"
#include "OgreStringConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATERIAL::CMaterialGraph TGraph;
typedef CMaterialGraphCompiler TCompiler;

/** A value an instruction reads: a local, an input of the transform state, a uniform, a constant or a vertex attribute */
class COperand
{
    public:

    enum EKind { KIND_LOCAL = 0, KIND_INPUT, KIND_UNIFORM, KIND_CONSTANT, KIND_VERTEX };

    EKind kind;
    Int32 index;            /**< the local, the input (EVertexInput) or the content of the vertex attribute */
    Ogre::String name;      /**< the uniform */
    Int32 type;             /**< the GpuConstantType of a uniform or vertex attribute */
    Int32 autoConstant;     /**< the AutoConstantType of a uniform, -1 for a named one */
    UInt32 autoData;        /**< what the automatic value is taken from, such as the texture unit */
    bool isPerObject;       /**< whether a named uniform has a value of its own for every object */
    Int32 samplerUnit;      /**< the texture unit of a sampler uniform, -1 for another */
    Ogre::RTShader::Operand::OpMask mask;
    Float32 value[ 4 ];
    UInt32 width;

    COperand( void )
        : kind( KIND_CONSTANT ), index( -1 ), name(), type( Ogre::GCT_FLOAT1 ), autoConstant( -1 ), autoData( 0 ), isPerObject( false ), samplerUnit( -1 )
        , mask( Ogre::RTShader::Operand::OPM_ALL ), width( 1 )
    {
        value[ 0 ] = value[ 1 ] = value[ 2 ] = value[ 3 ] = 0.0f;
    }

    COperand& Mask( Ogre::RTShader::Operand::OpMask m, UInt32 w ) { mask = m; width = w; return *this; }
};

/** One call: kind 0 a library function, 1 a built-in, 2 an assignment; 'out' the local written, -1 the output */
class CInstruction
{
    public:

    Int32 kind;
    Ogre::String name;
    GUCEF::vector< COperand > args;
    Int32 out;
};

const Ogre::RTShader::Operand::OpMask ComponentMasks[ 4 ] = { Ogre::RTShader::Operand::OPM_X, Ogre::RTShader::Operand::OPM_Y,
                                                               Ogre::RTShader::Operand::OPM_Z, Ogre::RTShader::Operand::OPM_W };

Ogre::GpuConstantType
FloatType( UInt32 width )
{
    switch ( width )
    {
        case 2 : return Ogre::GCT_FLOAT2;
        case 3 : return Ogre::GCT_FLOAT3;
        case 4 : return Ogre::GCT_FLOAT4;
        default : return Ogre::GCT_FLOAT1;
    }
}

const char*
VectorName( UInt32 width )
{
    switch ( width )
    {
        case 2 : return "vec2";
        case 3 : return "vec3";
        case 4 : return "vec4";
        default : return "float";
    }
}

const char*
SplatName( UInt32 width )
{
    switch ( width )
    {
        case 2 : return "vec2_splat";
        case 3 : return "vec3_splat";
        default : return "vec4_splat";
    }
}

/** The frames of 'transform': 0 tangent, 1 local, 2 world, 3 view, 4 camera, 5 instance */
Float32
ParseFrame( const CORE::CString& name )
{
    if ( "tangent" == name ) return 0.0f;
    if ( "local" == name ) return 1.0f;
    if ( "view" == name ) return 3.0f;
    if ( "camera" == name ) return 4.0f;
    if ( "instance" == name ) return 5.0f;
    return 2.0f;
}

CORE::CString
Attribute( const TGraph::SNode& node, const char* name )
{
    return node.attributes.GetAttributeValueOrChildValueByName( name ).AsString();
}

/** Builds the instructions of one vertex output or of the surface outputs of the pixel stage */
class CStageBuilder
{
    public:

    CStageBuilder( const TGraph& graph, const Ogre::String& prefix, const TCompiler::TTextureUnitMap* units, bool isPixelStage = false,
                   bool isTerrainLayer = false, const Ogre::String& uniformPrefix = Ogre::String() );

    /** Builds the instructions; 'inputMask' and 'textures' get what the output needs */
    bool Build( TCompiler::EVertexOutput output, CORE::CString& problem );

    /** Builds the instructions of every surface output of the pixel stage; output k is written to the out index -1 - k */
    bool BuildPixel( CORE::CString& problem );

    UInt32 GetInputMask( void ) const { return m_inputMask; }
    UInt32 GetSceneTextures( void ) const { return m_sceneTextures; }
    const CORE::CString::StringSet& GetTextures( void ) const { return m_textures; }

    /** Makes the program have the shader libraries that the calls come from */
    void AddLibraries( Ogre::RTShader::Program& program ) const;

    /** 'outs' holds the parameter of out index -1 - k at k */
    bool Emit( Ogre::RTShader::Program& program, Ogre::RTShader::Function& main, int stage, const TCompiler::TInputMap& inputs,
               const GUCEF::vector< Ogre::RTShader::ParameterPtr >& outs, CORE::CString& problem ) const;

    void WriteText( CORE::CString& text ) const;

    private:

    Int32 NewLocal( UInt32 width );
    void Add( Int32 kind, const Ogre::String& name, const GUCEF::vector< COperand >& args, Int32 out );
    COperand Local( Int32 local ) const;
    bool IsSrgbTexture( const CORE::CString& texture ) const;
    COperand Value( Int32 node ) const;
    COperand Arg( Int32 node, UInt32 width );
    COperand Input( Int32 input, UInt32 width );
    COperand Constant( const Float32* values, UInt32 width ) const;
    COperand Scalar( Float32 value ) const;
    COperand Uniform( const Ogre::String& name, Ogre::GpuConstantType type, Int32 autoConstant, Int32 unit, UInt32 width ) const;
    COperand Vertex( Int32 content, Ogre::GpuConstantType type, UInt32 width ) const;
    COperand Axis( UInt32 k ) const;
    Int32 ToSource( const COperand& engine, Float32 scale, const char* function = "GUCEF_MG_ToSource" );
    Int32 Call( const char* function, const GUCEF::vector< COperand >& args, UInt32 width, Int32 kind = 0 );
    Int32 CameraVector( void );
    COperand SceneUv( const TGraph::SNode& node, bool hasUv );
    bool SceneSampler( UInt32 texture, Int32 n, COperand& sampler, CORE::CString& problem );
    COperand SceneProjection( void ) const;
    Int32 NormalSource( void );
    bool PixelNormalSource( Int32& result, CORE::CString& problem );
    Int32 ReflectionVector( Int32 normal );
    bool CompileNodes( const GUCEF::vector< Int32 >& order, CORE::CString& problem );
    bool TextureUnit( Int32 n, const CORE::CString& texture, Int32& unit, CORE::CString& problem );
    COperand Sun( void ) const;
    Int32 TangentSource( void );
    bool CompileNode( Int32 n, CORE::CString& problem );
    bool CompilePixelNode( Int32 n, Int32& result, CORE::CString& problem );
    CORE::CString OperandText( const COperand& operand ) const;

    bool BuildTerrainLayerOutputs( CORE::CString& problem );

    MATERIAL::CMaterialGraphCustomCode m_customCode;
    const TGraph& m_graph;
    Ogre::String m_prefix;
    Ogre::String m_uniformPrefix;
    bool m_isTerrainLayer;
    const TCompiler::TTextureUnitMap* m_units;
    GUCEF::vector< UInt32 > m_localWidths;
    GUCEF::vector< CInstruction > m_code;
    GUCEF::map< Int32, Int32 > m_nodeLocals;
    GUCEF::map< Int32, Int32 > m_splats;            /**< node * 8 + width -> the local of the broadcast scalar */
    Int32 m_cameraVector;
    Int32 m_normal;
    Int32 m_tangent;
    Int32 m_pixelNormal;
    bool m_isInNormal;          /**< whether the nodes that are compiled lead to the output 'normal', whose own normal is that of the vertex */
    bool m_hasArrays;
    UInt32 m_inputMask;
    UInt32 m_sceneTextures;     /**< the bits of CMaterialGraphCompiler::ESceneTexture the nodes read */
    CORE::CString::StringSet m_textures;
    Float32 m_mirror;
    bool m_isPixelStage;
};

/*-------------------------------------------------------------------------*/

CStageBuilder::CStageBuilder( const TGraph& graph, const Ogre::String& prefix, const TCompiler::TTextureUnitMap* units, bool isPixelStage,
                              bool isTerrainLayer, const Ogre::String& uniformPrefix )
    : m_customCode( graph ), m_graph( m_customCode.GetGraph() ), m_prefix( prefix ), m_uniformPrefix( uniformPrefix ), m_isTerrainLayer( isTerrainLayer ), m_units( units ), m_localWidths(), m_code(), m_nodeLocals(), m_splats()
    , m_cameraVector( -1 ), m_normal( -1 ), m_tangent( -1 ), m_pixelNormal( -1 ), m_isInNormal( false ), m_hasArrays( false ), m_inputMask( 0 ), m_sceneTextures( 0 ), m_textures(), m_mirror( 1.0f ), m_isPixelStage( isPixelStage )
{GUCEF_TRACE;

    const Float32* a = graph.sourceAxes;
    const Float32 det = a[ 0 ] * ( a[ 4 ] * a[ 8 ] - a[ 5 ] * a[ 7 ] ) - a[ 1 ] * ( a[ 3 ] * a[ 8 ] - a[ 5 ] * a[ 6 ] ) + a[ 2 ] * ( a[ 3 ] * a[ 7 ] - a[ 4 ] * a[ 6 ] );
    m_mirror = det < 0.0f ? -1.0f : 1.0f;
}

/*-------------------------------------------------------------------------*/

Int32
CStageBuilder::NewLocal( UInt32 width )
{GUCEF_TRACE;

    m_localWidths.push_back( width );
    return (Int32) m_localWidths.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CStageBuilder::Add( Int32 kind, const Ogre::String& name, const GUCEF::vector< COperand >& args, Int32 out )
{GUCEF_TRACE;

    CInstruction instruction;
    instruction.kind = kind;
    instruction.name = name;
    instruction.args = args;
    instruction.out = out;
    m_code.push_back( instruction );
}

/*-------------------------------------------------------------------------*/

Int32
CStageBuilder::Call( const char* function, const GUCEF::vector< COperand >& args, UInt32 width, Int32 kind )
{GUCEF_TRACE;

    const Int32 local = NewLocal( width );
    Add( kind, function, args, local );
    return local;
}

/*-------------------------------------------------------------------------*/

/** Whether a texture of "textures" holds sRGB colours */
bool
CStageBuilder::IsSrgbTexture( const CORE::CString& texture ) const
{GUCEF_TRACE;

    for ( const CORE::CDataNode* t = m_graph.textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
        if ( texture == t->GetAttributeValueOrChildValueByName( "name" ).AsString() )
            return t->GetAttributeValueOrChildValueByName( "srgb" ).AsBool( false );
    return false;
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Local( Int32 local ) const
{GUCEF_TRACE;

    COperand operand;
    operand.kind = COperand::KIND_LOCAL;
    operand.index = local;
    operand.width = m_localWidths[ local ];
    return operand;
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Value( Int32 node ) const
{GUCEF_TRACE;

    GUCEF::map< Int32, Int32 >::const_iterator found = m_nodeLocals.find( node );
    return Local( (*found).second );
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Arg( Int32 node, UInt32 width )
{GUCEF_TRACE;

    COperand value = Value( node );
    if ( value.width == width || 1 != value.width )
        return value;
    const Int32 key = node * 8 + (Int32) width;
    GUCEF::map< Int32, Int32 >::const_iterator found = m_splats.find( key );
    if ( found != m_splats.end() )
        return Local( (*found).second );
    GUCEF::vector< COperand > args( 1, value );
    const Int32 local = Call( SplatName( width ), args, width, 1 );
    m_splats[ key ] = local;
    return Local( local );
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Input( Int32 input, UInt32 width )
{GUCEF_TRACE;

    m_inputMask |= ( 1u << (UInt32) input );
    COperand operand;
    operand.kind = COperand::KIND_INPUT;
    operand.index = (Int32) input;
    operand.width = width;
    return operand;
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Constant( const Float32* values, UInt32 width ) const
{GUCEF_TRACE;

    COperand operand;
    operand.kind = COperand::KIND_CONSTANT;
    operand.width = width;
    for ( UInt32 c=0; c<width && c<4; ++c )
        operand.value[ c ] = values[ c ];
    return operand;
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Scalar( Float32 value ) const
{GUCEF_TRACE;

    return Constant( &value, 1 );
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Uniform( const Ogre::String& name, Ogre::GpuConstantType type, Int32 autoConstant, Int32 unit, UInt32 width ) const
{GUCEF_TRACE;

    COperand operand;
    operand.kind = COperand::KIND_UNIFORM;
    operand.name = name;
    operand.type = (Int32) type;
    operand.autoConstant = autoConstant;
    operand.samplerUnit = unit;
    operand.width = width;
    return operand;
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Vertex( Int32 content, Ogre::GpuConstantType type, UInt32 width ) const
{GUCEF_TRACE;

    COperand operand;
    operand.kind = COperand::KIND_VERTEX;
    operand.index = content;
    operand.type = (Int32) type;
    operand.width = width;
    return operand;
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::Axis( UInt32 k ) const
{GUCEF_TRACE;

    return Constant( m_graph.sourceAxes + k * 3, 3 );
}

/*-------------------------------------------------------------------------*/

Int32
CStageBuilder::ToSource( const COperand& engine, Float32 scale, const char* function )
{GUCEF_TRACE;

    GUCEF::vector< COperand > args;
    args.push_back( engine );
    args.push_back( Axis( 0 ) );
    args.push_back( Axis( 1 ) );
    args.push_back( Axis( 2 ) );
    args.push_back( Scalar( scale ) );
    return Call( function, args, 3 );
}

/*-------------------------------------------------------------------------*/

Int32
CStageBuilder::CameraVector( void )
{GUCEF_TRACE;

    if ( m_cameraVector >= 0 )
        return m_cameraVector;
    GUCEF::vector< COperand > args;
    args.push_back( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_CAMERA_POSITION, -1, 4 ).Mask( Ogre::RTShader::Operand::OPM_XYZ, 3 ) );
    args.push_back( Input( TCompiler::VERTEX_INPUT_WORLD_POSITION, 4 ).Mask( Ogre::RTShader::Operand::OPM_XYZ, 3 ) );
    const Int32 delta = NewLocal( 3 );
    Add( 3, "-", args, delta );
    GUCEF::vector< COperand > normalise( 1, Local( delta ) );
    const Int32 unit = Call( "GUCEF_MG_Normalize", normalise, 3 );
    m_cameraVector = ToSource( Local( unit ), 1.0f );
    return m_cameraVector;
}

/*-------------------------------------------------------------------------*/

Int32
CStageBuilder::NormalSource( void )
{GUCEF_TRACE;

    if ( m_normal >= 0 )
        return m_normal;
    GUCEF::vector< COperand > args( 1, Input( TCompiler::VERTEX_INPUT_NORMAL_WS, 3 ) );
    m_normal = ToSource( Local( Call( "GUCEF_MG_Normalize", args, 3 ) ), 1.0f );
    return m_normal;
}

/*-------------------------------------------------------------------------*/

Int32
CStageBuilder::TangentSource( void )
{GUCEF_TRACE;

    if ( m_tangent >= 0 )
        return m_tangent;
    GUCEF::vector< COperand > args( 1, Input( TCompiler::VERTEX_INPUT_TANGENT_WS, 3 ) );
    m_tangent = ToSource( Local( Call( "GUCEF_MG_Normalize", args, 3 ) ), 1.0f );
    return m_tangent;
}

/*-------------------------------------------------------------------------*/

/** The normal of the pixel: the output 'normal' of the graph in the world, or the normal of the vertex for the nodes of that output and for a graph without it */
bool
CStageBuilder::PixelNormalSource( Int32& result, CORE::CString& problem )
{GUCEF_TRACE;

    const GUCEF::map< CORE::CString, Int32 >::const_iterator output = m_graph.outputs.find( "normal" );
    if ( !m_isPixelStage || m_isInNormal || output == m_graph.outputs.end() )
    {
        result = NormalSource();
        return true;
    }
    if ( m_pixelNormal >= 0 )
    {
        result = m_pixelNormal;
        return true;
    }
    GUCEF::vector< Int32 > order;
    if ( !m_graph.GetEvaluationOrder( GUCEF::vector< Int32 >( 1, (*output).second ), order ) )
    {
        problem = "the graph has a cycle or an output that is not a node";
        return false;
    }
    m_isInNormal = true;
    const bool isCompiled = CompileNodes( order, problem );
    m_isInNormal = false;
    if ( !isCompiled )
        return false;
    COperand value = Arg( (*output).second, 3 );
    if ( value.width < 3 )
    {
        problem = "the output 'normal' has " + CORE::ToString( value.width ) + " components, it needs 3";
        return false;
    }
    if ( value.width > 3 )
        value.Mask( Ogre::RTShader::Operand::OPM_XYZ, 3 );
    GUCEF::vector< COperand > args;
    if ( !m_graph.tangentSpaceNormal )
    {
        GUCEF::vector< COperand > toEngine;
        toEngine.push_back( value );
        toEngine.push_back( Axis( 0 ) );
        toEngine.push_back( Axis( 1 ) );
        toEngine.push_back( Axis( 2 ) );
        toEngine.push_back( Scalar( 1.0f ) );
        value = Local( Call( "GUCEF_MG_ToEngine", toEngine, 3 ) );
    }
    args.push_back( value );
    args.push_back( Input( TCompiler::PIXEL_INPUT_NORMAL_WS, 3 ) );
    args.push_back( Input( TCompiler::PIXEL_INPUT_TANGENT_FRAME, 4 ) );
    args.push_back( Scalar( m_graph.tangentSpaceNormal ? 1.0f : 0.0f ) );
    args.push_back( Scalar( m_graph.twoSided ? 1.0f : 0.0f ) );
    args.push_back( Input( TCompiler::PIXEL_INPUT_TWO_SIDED_SIGN, 1 ) );
    m_pixelNormal = ToSource( Local( Call( "GUCEF_MG_SurfaceNormal", args, 3 ) ), 1.0f );
    result = m_pixelNormal;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CStageBuilder::ReflectionVector( Int32 normal )
{GUCEF_TRACE;

    GUCEF::vector< COperand > args;
    args.push_back( Local( normal ) );
    args.push_back( Local( CameraVector() ) );
    return Call( "GUCEF_MG_ReflectionVector", args, 3 );
}

/*-------------------------------------------------------------------------*/

/** The direction towards the sun in the world, in the axes of the engine */
COperand
CStageBuilder::Sun( void ) const
{GUCEF_TRACE;

    return Uniform( TCompiler::GetSunUniformName(), Ogre::GCT_FLOAT4, -1, -1, 4 ).Mask( Ogre::RTShader::Operand::OPM_XYZ, 3 );
}

/*-------------------------------------------------------------------------*/

/** Compiles the nodes that are not compiled yet */
bool
CStageBuilder::CompileNodes( const GUCEF::vector< Int32 >& order, CORE::CString& problem )
{GUCEF_TRACE;

    for ( size_t i=0; i<order.size(); ++i )
        if ( m_nodeLocals.end() == m_nodeLocals.find( order[ i ] ) && !CompileNode( order[ i ], problem ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The texture unit of the pass that has the name of the texture */
bool
CStageBuilder::TextureUnit( Int32 n, const CORE::CString& texture, Int32& unit, CORE::CString& problem )
{GUCEF_TRACE;

    m_textures.insert( texture );
    unit = 0;
    if ( GUCEF_NULL == m_units )
        return true;
    const TCompiler::TTextureUnitMap::const_iterator found = m_units->find( texture );
    if ( found == m_units->end() )
    {
        problem = "node " + CORE::ToString( n ) + ": the pass has no texture unit named '" + texture + "'";
        return false;
    }
    unit = (Int32) (*found).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStageBuilder::AddLibraries( Ogre::RTShader::Program& program ) const
{GUCEF_TRACE;

    program.addDependency( "GucefMaterialGraph" );
    if ( m_hasArrays )
        program.addDependency( "GucefMaterialGraphArray" );
}

/*-------------------------------------------------------------------------*/

bool
CStageBuilder::CompileNode( Int32 n, CORE::CString& problem )
{GUCEF_TRACE;

    typedef Ogre::RTShader::Operand TOperand;
    const TGraph::SNode& node = m_graph.nodes[ n ];
    const Int32 op = TGraph::FindOp( node.op );
    const UInt32 w = node.width < 1 ? 1 : ( node.width > 4 ? 4 : node.width );
    const Float32 upm = m_graph.unitsPerMetre;
    GUCEF::vector< COperand > args;
    Int32 result = -1;

    #define UNARY( fn ) { args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( fn, args, w ); break; }
    #define BINARY( fn ) { args.push_back( Arg( node.in[ 0 ], w ) ); args.push_back( Arg( node.in[ 1 ], w ) ); result = Call( fn, args, w ); break; }
    #define TERNARY( fn ) { for ( UInt32 k=0; k<3; ++k ) args.push_back( Arg( node.in[ k ], w ) ); result = Call( fn, args, w ); break; }
    #define OPERATOR( c ) { args.push_back( Arg( node.in[ 0 ], w ) ); args.push_back( Arg( node.in[ 1 ], w ) ); result = NewLocal( w ); Add( 3, c, args, result ); break; }

    switch ( op )
    {
        case TGraph::OP_CONST :
        {
            CORE::CDataNode::TVariantVector values;
            node.attributes.GetValuesOfChildByName( "value", values );
            Float32 v[ 4 ] = { 0, 0, 0, 0 };
            for ( size_t k=0; k<values.size() && k<4; ++k )
                v[ k ] = values[ k ].AsFloat32( 0.0f );
            args.push_back( Constant( v, w ) );
            result = NewLocal( w );
            Add( 2, "", args, result );
            break;
        }
        case TGraph::OP_BOOL :
            args.push_back( Scalar( node.attributes.GetAttributeValueOrChildValueByName( "value" ).AsBool( false ) ? 1.0f : 0.0f ) );
            result = NewLocal( 1 );
            Add( 2, "", args, result );
            break;
        case TGraph::OP_PARAM :
        case TGraph::OP_COLLECTIONPARAM :
        {
            Ogre::String uniform;
            if ( TGraph::OP_PARAM == op )
            {
                const CORE::CString parameterName = Attribute( node, "name" );
                UInt32 index = 0;
                bool isFound = false;
                for ( const CORE::CDataNode* p = m_graph.parameters.GetFirstChild(); GUCEF_NULL != p && !isFound; p = p->GetNext(), ++index )
                    isFound = p->GetAttributeValueOrChildValueByName( "name" ).AsString() == parameterName;
                if ( !isFound )
                {
                    problem = "node " + CORE::ToString( n ) + ": the parameter '" + parameterName + "' is not defined";
                    return false;
                }
                uniform = m_uniformPrefix + TCompiler::GetParameterUniformName( index - 1 );
            }
            else
                uniform = m_uniformPrefix + TCompiler::GetCollectionUniformName( (UInt32) node.attributes.GetAttributeValueOrChildValueByName( "index" ).AsInt32( 0 ) );
            static const Ogre::RTShader::Operand::OpMask masks[ 4 ] = { TOperand::OPM_X, TOperand::OPM_XY, TOperand::OPM_XYZ, TOperand::OPM_ALL };
            args.push_back( Uniform( uniform, Ogre::GCT_FLOAT4, -1, -1, 4 ).Mask( masks[ w - 1 ], w ) );
            result = NewLocal( w );
            Add( 2, "", args, result );
            break;
        }
        case TGraph::OP_TEXTUREOBJECT :
            // only feeds the sampling ops, which read the texture name of the node
            return true;
        case TGraph::OP_TEXCOORD :
        {
            Int32 set = node.attributes.GetAttributeValueOrChildValueByName( "set" ).AsInt32( 0 );
            set = set < 0 ? 0 : ( set > 7 ? 7 : set );
            if ( m_isPixelStage )
                args.push_back( Input( TCompiler::PIXEL_INPUT_TEXCOORD0 + set, 2 ) );
            else
            args.push_back( Vertex( Ogre::RTShader::Parameter::SPC_TEXTURE_COORDINATE0 + set, Ogre::GCT_FLOAT2, 2 ) );
            result = NewLocal( 2 );
            Add( 2, "", args, result );
            break;
        }
        case TGraph::OP_VERTEXCOLOR :
        case TGraph::OP_PARTICLECOLOR :
            // the vertices of a particle have its colour
            args.push_back( m_isPixelStage ? Input( TCompiler::PIXEL_INPUT_VERTEX_COLOUR, 4 ) : Vertex( Ogre::RTShader::Parameter::SPC_COLOR_DIFFUSE, Ogre::GCT_FLOAT4, 4 ) );
            result = NewLocal( 4 );
            Add( 2, "", args, result );
            break;
        case TGraph::OP_TIME :
        {
            const CORE::CString kind = Attribute( node, "kind" );
            const Float32 period = node.attributes.GetAttributeValueOrChildValueByName( "period" ).AsFloat32( 0.0f );
            COperand time = Uniform( TCompiler::GetTimeUniformName(), Ogre::GCT_FLOAT4, -1, -1, 4 ).Mask( "delta" == kind ? TOperand::OPM_Z : ( "game" == kind ? TOperand::OPM_Y : TOperand::OPM_X ), 1 );
            args.push_back( time );
            if ( "period" == kind && period > 0.0f )
            {
                args.push_back( Scalar( period ) );
                result = Call( "GUCEF_MG_Fmod", args, 1 );
            }
            else
            {
                result = NewLocal( 1 );
                Add( 2, "", args, result );
            }
            break;
        }
        case TGraph::OP_WORLDPOSITION :
        {
            if ( m_isPixelStage && "noOffsets" == Attribute( node, "kind" ) && m_graph.outputs.end() != m_graph.outputs.find( "worldPositionOffset" ) )
            {
                problem = "node " + CORE::ToString( n ) + ": worldPosition kind noOffsets in the pixel stage of a graph with a worldPositionOffset is not available";
                return false;
            }
            COperand position = Input( TCompiler::VERTEX_INPUT_WORLD_POSITION, 4 ).Mask( TOperand::OPM_XYZ, 3 );
            if ( "cameraRelative" == Attribute( node, "kind" ) )
            {
                args.push_back( position );
                args.push_back( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_CAMERA_POSITION, -1, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
                const Int32 delta = NewLocal( 3 );
                Add( 3, "-", args, delta );
                position = Local( delta );
            }
            result = ToSource( position, upm );
            break;
        }
        case TGraph::OP_DECALPOSITION :
        case TGraph::OP_OBJECTPOSITION :
        {
            const bool isBoundsCentre = "boundsCenter" == Attribute( node, "kind" );
            args.push_back( Input( TCompiler::VERTEX_INPUT_OBJECT_TO_WORLD, 16 ) );
            if ( isBoundsCentre )
            {
                GUCEF::vector< COperand > point;
                point.push_back( Input( TCompiler::VERTEX_INPUT_OBJECT_BOUNDS, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
                point.push_back( Scalar( 1.0f ) );
                args.push_back( Local( Call( "vec4", point, 4, 1 ) ) );
            }
            else
            {
                const Float32 origin[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
                args.push_back( Constant( origin, 4 ) );
            }
            const Int32 world = Call( "mul", args, 4, 1 );
            result = ToSource( Local( world ).Mask( TOperand::OPM_XYZ, 3 ), upm );
            break;
        }
        case TGraph::OP_OBJECTBOUNDS :
        {
            args.push_back( Input( TCompiler::VERTEX_INPUT_OBJECT_TO_WORLD, 16 ) );
            args.push_back( Input( TCompiler::VERTEX_INPUT_OBJECT_SIZE, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
            result = ToSource( Local( Call( "GUCEF_MG_WorldBoundsSize", args, 3 ) ), upm, "GUCEF_MG_BoundsToSource" );
            break;
        }
        case TGraph::OP_OBJECTRADIUS :
        {
            args.push_back( Input( TCompiler::VERTEX_INPUT_OBJECT_TO_WORLD, 16 ) );
            args.push_back( Input( TCompiler::VERTEX_INPUT_OBJECT_BOUNDS, 4 ).Mask( TOperand::OPM_W, 1 ) );
            const Int32 radius = Call( "GUCEF_MG_WorldRadius", args, 1 );
            GUCEF::vector< COperand > scaled;
            scaled.push_back( Local( radius ) );
            scaled.push_back( Scalar( upm ) );
            result = NewLocal( 1 );
            Add( 3, "*", scaled, result );
            break;
        }
        case TGraph::OP_OBJECTORIENTATION :
        {
            args.push_back( Input( TCompiler::VERTEX_INPUT_OBJECT_TO_WORLD, 16 ) );
            const Float32 axis[ 4 ] = { 0.0f, 0.0f, 1.0f, 0.0f };
            args.push_back( Constant( axis, 4 ) );
            const Int32 world = Call( "mul", args, 4, 1 );
            GUCEF::vector< COperand > normalise( 1, Local( world ).Mask( TOperand::OPM_XYZ, 3 ) );
            result = ToSource( Local( Call( "GUCEF_MG_Normalize", normalise, 3 ) ), 1.0f );
            break;
        }
        case TGraph::OP_CAMERAPOSITION :
            result = ToSource( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_CAMERA_POSITION, -1, 4 ).Mask( TOperand::OPM_XYZ, 3 ), upm );
            break;
        case TGraph::OP_CAMERAVECTOR : result = CameraVector(); break;
        case TGraph::OP_VERTEXNORMALWS : result = NormalSource(); break;
        case TGraph::OP_VERTEXTANGENTWS : result = TangentSource(); break;
        case TGraph::OP_PERINSTANCERANDOM :
        case TGraph::OP_PARTICLERANDOM :
        case TGraph::OP_PERINSTANCEFADE :
            args.push_back( Input( TGraph::OP_PERINSTANCEFADE == op ? TCompiler::VERTEX_INPUT_INSTANCE_FADE : TCompiler::VERTEX_INPUT_INSTANCE_RANDOM, 1 ) );
            result = NewLocal( 1 );
            Add( 2, "", args, result );
            break;
        case TGraph::OP_DYNAMICPARAMETER :
        {
            const Int32 group = node.attributes.GetAttributeValueOrChildValueByName( "group" ).AsInt32( 0 );
            if ( group < 0 || group >= (Int32) TCompiler::DynamicParameterCount )
            {
                problem = "node " + CORE::ToString( n ) + ": an object has the values of the groups 0 to 3 of dynamicParameter";
                return false;
            }
            COperand value = Uniform( TCompiler::GetDynamicParameterUniformName( (UInt32) group ), Ogre::GCT_FLOAT4, -1, -1, 4 );
            value.isPerObject = true;
            args.push_back( value );
            result = NewLocal( 4 );
            Add( 2, "", args, result );
            break;
        }
        case TGraph::OP_VIEWSIZE :
            args.push_back( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_VIEWPORT_SIZE, -1, 4 ).Mask( TOperand::OPM_XY, 2 ) );
            result = NewLocal( 2 );
            Add( 2, "", args, result );
            break;
        case TGraph::OP_EXPOSURE :
            args.push_back( Uniform( TCompiler::GetExposureUniformName(), Ogre::GCT_FLOAT1, -1, -1, 1 ) );
            result = NewLocal( 1 );
            Add( 2, "", args, result );
            break;
        case TGraph::OP_SUNDIRECTION : result = ToSource( Sun(), 1.0f ); break;
        case TGraph::OP_SUNILLUMINANCE :
            args.push_back( Uniform( TCompiler::GetSunIlluminanceUniformName(), Ogre::GCT_FLOAT4, -1, -1, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
            result = NewLocal( 3 );
            Add( 2, "", args, result );
            break;
        case TGraph::OP_LIGHTVECTOR :
            args.push_back( Sun() );
            result = ToSource( Local( Call( "GUCEF_MG_Normalize", args, 3 ) ), 1.0f );
            break;
        case TGraph::OP_TEXTURESIZE :
        {
            Int32 unit = 0;
            if ( !TextureUnit( n, Attribute( m_graph.nodes[ node.in[ 0 ] ], "texture" ), unit, problem ) )
                return false;
            COperand size = Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_TEXTURE_SIZE, -1, 4 );
            size.autoData = (UInt32) unit;
            args.push_back( size.Mask( TOperand::OPM_XY, 2 ) );
            result = NewLocal( 2 );
            Add( 2, "", args, result );
            break;
        }

        case TGraph::OP_ADD : OPERATOR( "+" )
        case TGraph::OP_SUB : OPERATOR( "-" )
        case TGraph::OP_MUL : OPERATOR( "*" )
        case TGraph::OP_DIV : OPERATOR( "/" )
        case TGraph::OP_MIN : args.push_back( Arg( node.in[ 0 ], w ) ); args.push_back( Arg( node.in[ 1 ], w ) ); result = Call( "min", args, w, 1 ); break;
        case TGraph::OP_MAX : args.push_back( Arg( node.in[ 0 ], w ) ); args.push_back( Arg( node.in[ 1 ], w ) ); result = Call( "max", args, w, 1 ); break;
        case TGraph::OP_POW : BINARY( "GUCEF_MG_Pow" )
        case TGraph::OP_FMOD : BINARY( "GUCEF_MG_Fmod" )
        case TGraph::OP_ATAN2 : BINARY( "GUCEF_MG_Atan2" )
        case TGraph::OP_STEP : args.push_back( Arg( node.in[ 0 ], w ) ); args.push_back( Arg( node.in[ 1 ], w ) ); result = Call( "step", args, w, 1 ); break;
        case TGraph::OP_ABS : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "abs", args, w, 1 ); break;
        case TGraph::OP_SIGN : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "sign", args, w, 1 ); break;
        case TGraph::OP_FLOOR : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "floor", args, w, 1 ); break;
        case TGraph::OP_CEIL : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "ceil", args, w, 1 ); break;
        case TGraph::OP_FRAC : UNARY( "GUCEF_MG_Frac" )
        case TGraph::OP_ROUND : UNARY( "GUCEF_MG_Round" )
        case TGraph::OP_SATURATE : UNARY( "GUCEF_MG_Saturate" )
        case TGraph::OP_ONEMINUS :
            args.push_back( Scalar( 1.0f ) );
            args.push_back( Arg( node.in[ 0 ], w ) );
            result = NewLocal( w );
            Add( 3, "-", args, result );
            break;
        case TGraph::OP_NEGATE :
            args.push_back( Scalar( 0.0f ) );
            args.push_back( Arg( node.in[ 0 ], w ) );
            result = NewLocal( w );
            Add( 3, "-", args, result );
            break;
        case TGraph::OP_SQRT : UNARY( "GUCEF_MG_Sqrt" )
        case TGraph::OP_RSQRT : UNARY( "GUCEF_MG_Rsqrt" )
        case TGraph::OP_EXP : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "exp", args, w, 1 ); break;
        case TGraph::OP_EXP2 : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "exp2", args, w, 1 ); break;
        case TGraph::OP_LOG : UNARY( "GUCEF_MG_Log" )
        case TGraph::OP_LOG2 : UNARY( "GUCEF_MG_Log2" )
        case TGraph::OP_SIN : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "sin", args, w, 1 ); break;
        case TGraph::OP_COS : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "cos", args, w, 1 ); break;
        case TGraph::OP_TAN : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "tan", args, w, 1 ); break;
        case TGraph::OP_ASIN : UNARY( "GUCEF_MG_Asin" )
        case TGraph::OP_ACOS : UNARY( "GUCEF_MG_Acos" )
        case TGraph::OP_ATAN : args.push_back( Arg( node.in[ 0 ], w ) ); result = Call( "atan", args, w, 1 ); break;
        case TGraph::OP_CLAMP : TERNARY( "GUCEF_MG_Clamp" )
        case TGraph::OP_LERP : TERNARY( "GUCEF_MG_Lerp" )
        case TGraph::OP_SMOOTHSTEP : TERNARY( "GUCEF_MG_SmoothStep" )
        case TGraph::OP_REMAP :
            for ( UInt32 k=0; k<5; ++k )
                args.push_back( Arg( node.in[ k ], w ) );
            result = Call( "GUCEF_MG_Remap", args, w );
            break;
        case TGraph::OP_IF :
            args.push_back( Value( node.in[ 0 ] ).Mask( TOperand::OPM_X, 1 ) );
            args.push_back( Value( node.in[ 1 ] ).Mask( TOperand::OPM_X, 1 ) );
            args.push_back( Scalar( node.attributes.GetAttributeValueOrChildValueByName( "threshold" ).AsFloat32( 0.0f ) ) );
            for ( UInt32 k=2; k<5; ++k )
                args.push_back( Arg( node.in[ k ], w ) );
            result = Call( "GUCEF_MG_If", args, w );
            break;

        case TGraph::OP_DOT :
        case TGraph::OP_DISTANCE :
        {
            const UInt32 width = Value( node.in[ 0 ] ).width;
            args.push_back( Arg( node.in[ 0 ], width ) );
            args.push_back( Arg( node.in[ 1 ], width ) );
            result = Call( TGraph::OP_DOT == op ? "dot" : "distance", args, 1, 1 );
            break;
        }
        case TGraph::OP_CROSS : args.push_back( Value( node.in[ 0 ] ) ); args.push_back( Value( node.in[ 1 ] ) ); result = Call( "cross", args, 3, 1 ); break;
        case TGraph::OP_LENGTH : args.push_back( Value( node.in[ 0 ] ) ); result = Call( "length", args, 1, 1 ); break;
        case TGraph::OP_NORMALIZE : UNARY( "GUCEF_MG_Normalize" )
        case TGraph::OP_SWIZZLE :
        {
            Int32 components[ 4 ] = { 0, 0, 0, 0 };
            const Int32 count = TGraph::ParseSwizzle( Attribute( node, "mask" ), components );
            const COperand input = Value( node.in[ 0 ] );
            for ( Int32 c=0; c<count; ++c )
            {
                if ( components[ c ] < 4 )
                {
                    COperand component = input;
                    if ( input.width > 1 )
                        component.Mask( ComponentMasks[ components[ c ] ], 1 );
                    args.push_back( component );
                }
                else
                    args.push_back( Scalar( 4 == components[ c ] ? 0.0f : 1.0f ) );
            }
            result = NewLocal( w );
            if ( 1 == count )
                Add( 2, "", args, result );
            else
                Add( 1, VectorName( (UInt32) count ), args, result );
            break;
        }
        case TGraph::OP_APPEND :
            for ( size_t k=0; k<node.in.size(); ++k )
                args.push_back( Value( node.in[ k ] ) );
            result = Call( VectorName( w ), args, w, 1 );
            break;
        case TGraph::OP_TRANSFORM :
        {
            const Int32 normal = NormalSource();
            const Int32 tangent = TangentSource();
            GUCEF::vector< COperand > frame;
            frame.push_back( Local( normal ) );
            frame.push_back( Local( tangent ) );
            frame.push_back( Scalar( m_mirror ) );
            const Int32 bitangent = Call( "GUCEF_MG_Bitangent", frame, 3 );
            args.push_back( Value( node.in[ 0 ] ) );
            args.push_back( Scalar( "position" == Attribute( node, "kind" ) ? 1.0f : 0.0f ) );
            args.push_back( Scalar( ParseFrame( Attribute( node, "from" ) ) ) );
            args.push_back( Scalar( ParseFrame( Attribute( node, "to" ) ) ) );
            args.push_back( Input( TCompiler::VERTEX_INPUT_OBJECT_TO_WORLD, 16 ) );
            args.push_back( Uniform( "", Ogre::GCT_MATRIX_4X4, (Int32) Ogre::GpuProgramParameters::ACT_VIEW_MATRIX, -1, 16 ) );
            args.push_back( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_CAMERA_POSITION, -1, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
            args.push_back( Local( tangent ) );
            args.push_back( Local( bitangent ) );
            args.push_back( Local( normal ) );
            args.push_back( Axis( 0 ) );
            args.push_back( Axis( 1 ) );
            args.push_back( Axis( 2 ) );
            args.push_back( Scalar( upm ) );
            result = Call( "GUCEF_MG_Transform", args, 3 );
            break;
        }
        case TGraph::OP_ROTATEABOUTAXIS :
            for ( UInt32 k=0; k<4; ++k )
                args.push_back( Value( node.in[ k ] ) );
            result = Call( "GUCEF_MG_RotateAboutAxis", args, 3 );
            break;

        case TGraph::OP_SAMPLE2D :
        case TGraph::OP_SAMPLECUBE :
        {
            const bool isCube = TGraph::OP_SAMPLECUBE == op;
            const CORE::CString texture = Attribute( m_graph.nodes[ node.in[ 0 ] ], "texture" );
            const bool isArray = !isCube && "2dArray" == m_graph.GetTextureKind( texture );
            m_hasArrays = m_hasArrays || isArray;
            Int32 unit = 0;
            if ( !TextureUnit( n, texture, unit, problem ) )
                return false;
            args.push_back( Uniform( "gucefMgTexture" + CORE::ToString( unit ), isCube ? Ogre::GCT_SAMPLERCUBE : ( isArray ? Ogre::GCT_SAMPLER2DARRAY : Ogre::GCT_SAMPLER2D ), -1, unit, 1 ) );
            COperand coordinate = Value( node.in[ 1 ] );
            if ( isArray && coordinate.width < 3 )
            {
                // without a slice the first one
                GUCEF::vector< COperand > place;
                place.push_back( coordinate );
                place.push_back( Scalar( 0.0f ) );
                coordinate = Local( Call( "vec3", place, 3, 1 ) );
            }
            if ( coordinate.width > ( isCube || isArray ? 3u : 2u ) )
                coordinate.Mask( isCube || isArray ? TOperand::OPM_XYZ : TOperand::OPM_XY, isCube || isArray ? 3 : 2 );
            args.push_back( coordinate );
            const CORE::CString mip = Attribute( node, "mip" );
            const char* function = isCube ? "GUCEF_MG_SampleCubeLevel" : ( isArray ? "GUCEF_MG_SampleArrayLevel" : "GUCEF_MG_Sample2dLevel" );
            if ( m_isPixelStage && ( mip.IsNULLOrEmpty() || "default" == mip ) )
                function = isCube ? "GUCEF_MG_SampleCube" : ( isArray ? "GUCEF_MG_SampleArray" : "GUCEF_MG_Sample2d" );
            else
            if ( m_isPixelStage && "bias" == mip )
                function = isCube ? "GUCEF_MG_SampleCubeBias" : ( isArray ? "GUCEF_MG_SampleArrayBias" : "GUCEF_MG_Sample2dBias" );
            else
            if ( m_isPixelStage && "grad" == mip )
                function = isCube ? "GUCEF_MG_SampleCubeGrad" : ( isArray ? "GUCEF_MG_SampleArrayGrad" : "GUCEF_MG_Sample2dGrad" );
            else
            if ( "level" != mip )
            {
                problem = "node " + CORE::ToString( n ) + ": " + node.op + " with mip '" + mip + "' is not available in the " + ( m_isPixelStage ? "pixel" : "vertex" ) + " stage";
                return false;
            }
            for ( UInt32 k=2; k<4 && k<node.in.size(); ++k )
            {
                if ( "grad" == mip )
                    args.push_back( isCube ? Value( node.in[ k ] ).Mask( TOperand::OPM_XYZ, 3 ) : Value( node.in[ k ] ).Mask( TOperand::OPM_XY, 2 ) );
                else
                    args.push_back( Value( node.in[ k ] ).Mask( TOperand::OPM_X, 1 ) );
            }
            Int32 sampled = Call( function, args, 4 );
            if ( IsSrgbTexture( texture ) )
            {
                // the texels of an sRGB texture to linear colour as the texturing of the shader generator does (gamma 2.2)
                GUCEF::vector< COperand > texel( 1, Local( sampled ) );
                sampled = Call( "GUCEF_MG_GammaToLinear", texel, 4 );
            }
            static const Ogre::RTShader::Operand::OpMask masks[ 4 ] = { TOperand::OPM_X, TOperand::OPM_XY, TOperand::OPM_XYZ, TOperand::OPM_ALL };
            GUCEF::vector< COperand > take( 1, Local( sampled ).Mask( masks[ w - 1 ], w ) );
            result = NewLocal( w );
            Add( 2, "", take, result );
            break;
        }

        case TGraph::OP_NOISE :
        {
            const CORE::CString function = Attribute( node, "function" );
            Float32 f = 3.0f;
            if ( "simplex" == function ) f = 0.0f;
            else if ( "perlinGradient" == function ) f = 1.0f;
            else if ( "fastGradient" == function ) f = 2.0f;
            else if ( "value" == function ) f = 4.0f;
            else if ( "voronoi" == function ) f = 5.0f;
            const CORE::CDataNode& a = node.attributes;
            const Float32 quality = (Float32) a.GetAttributeValueOrChildValueByName( "quality" ).AsInt32( 1 );
            const Float32 levels = (Float32) a.GetAttributeValueOrChildValueByName( "levels" ).AsInt32( 1 );
            const Float32 first[ 4 ] = { f, quality < 0.0f ? 0.0f : quality, levels < 1.0f ? 1.0f : levels, a.GetAttributeValueOrChildValueByName( "turbulence" ).AsBool( false ) ? 1.0f : 0.0f };
            const Float32 second[ 4 ] = { a.GetAttributeValueOrChildValueByName( "scale" ).AsFloat32( 1.0f ), a.GetAttributeValueOrChildValueByName( "outputMin" ).AsFloat32( 0.0f ),
                                          a.GetAttributeValueOrChildValueByName( "outputMax" ).AsFloat32( 1.0f ), a.GetAttributeValueOrChildValueByName( "levelScale" ).AsFloat32( 2.0f ) };
            const Float32 third[ 4 ] = { a.GetAttributeValueOrChildValueByName( "tiling" ).AsBool( false ) ? 1.0f : 0.0f, a.GetAttributeValueOrChildValueByName( "repeatSize" ).AsFloat32( 512.0f ), 0.0f, 0.0f };
            args.push_back( Arg( node.in[ 0 ], 3 ) );
            args.push_back( Constant( first, 4 ) );
            args.push_back( Constant( second, 4 ) );
            args.push_back( Constant( third, 4 ) );
            result = Call( "GUCEF_MG_Noise", args, 1 );
            break;
        }
        case TGraph::OP_UNITYGRADIENTNOISE :
        case TGraph::OP_UNITYSIMPLENOISE :
            args.push_back( Value( node.in[ 0 ] ).Mask( TOperand::OPM_XY, 2 ) );
            args.push_back( Value( node.in[ 1 ] ).Mask( TOperand::OPM_X, 1 ) );
            if ( "deterministic" == Attribute( node, "hash" ) )
                result = Call( TGraph::OP_UNITYGRADIENTNOISE == op ? "GUCEF_MG_UnityGradientNoiseDeterministic" : "GUCEF_MG_UnitySimpleNoiseDeterministic", args, 1 );
            else
                result = Call( TGraph::OP_UNITYGRADIENTNOISE == op ? "GUCEF_MG_UnityGradientNoise" : "GUCEF_MG_UnitySimpleNoise", args, 1 );
            break;
        case TGraph::OP_UNITYVORONOI :
            args.push_back( Value( node.in[ 0 ] ).Mask( TOperand::OPM_XY, 2 ) );
            args.push_back( Value( node.in[ 1 ] ).Mask( TOperand::OPM_X, 1 ) );
            args.push_back( Value( node.in[ 2 ] ).Mask( TOperand::OPM_X, 1 ) );
            result = Call( "GUCEF_MG_UnityVoronoi", args, 2 );
            break;
        case TGraph::OP_BLACKBODY : args.push_back( Value( node.in[ 0 ] ).Mask( TOperand::OPM_X, 1 ) ); result = Call( "GUCEF_MG_BlackBody", args, 3 ); break;
        case TGraph::OP_SPHEREMASK :
        {
            const UInt32 width = Value( node.in[ 0 ] ).width;
            args.push_back( Arg( node.in[ 0 ], width ) );
            args.push_back( Arg( node.in[ 1 ], width ) );
            args.push_back( Value( node.in[ 2 ] ).Mask( TOperand::OPM_X, 1 ) );
            args.push_back( Value( node.in[ 3 ] ).Mask( TOperand::OPM_X, 1 ) );
            result = Call( "GUCEF_MG_SphereMask", args, 1 );
            break;
        }
        case TGraph::OP_FRESNEL :
        {
            Int32 normal = -1;
            if ( node.in.size() < 3 && !PixelNormalSource( normal, problem ) )
                return false;
            args.push_back( Value( node.in[ 0 ] ).Mask( TOperand::OPM_X, 1 ) );
            args.push_back( Value( node.in[ 1 ] ).Mask( TOperand::OPM_X, 1 ) );
            args.push_back( normal < 0 ? Value( node.in[ 2 ] ) : Local( normal ) );
            args.push_back( Local( CameraVector() ) );
            result = Call( "GUCEF_MG_Fresnel", args, 1 );
            break;
        }
        case TGraph::OP_HUESHIFT :
            args.push_back( Value( node.in[ 0 ] ) );
            args.push_back( Value( node.in[ 1 ] ).Mask( TOperand::OPM_X, 1 ) );
            result = Call( "GUCEF_MG_HueShift", args, 3 );
            break;
        case TGraph::OP_COLOURSPACE :
        {
            const CORE::CString from = Attribute( node, "from" ), to = Attribute( node, "to" );
            args.push_back( Value( node.in[ 0 ] ) );
            args.push_back( Scalar( "linear" == from ? 1.0f : ( "hsv" == from ? 2.0f : 0.0f ) ) );
            args.push_back( Scalar( "linear" == to ? 1.0f : ( "hsv" == to ? 2.0f : 0.0f ) ) );
            result = Call( "GUCEF_MG_ColourSpace", args, 3 );
            break;
        }
        case TGraph::OP_SPEEDTREEWIND :
        {
            // a block that is not there is all 0
            static const Float32 none[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            for ( UInt32 k=0; k<4 + (UInt32) MATERIAL::CMaterialGraphIntrinsics::MaxTreeWindBlocks; ++k )
                args.push_back( k < node.in.size() ? Value( node.in[ k ] ) : Constant( none, 4 ) );
            result = Call( "GUCEF_MG_TreeWind", args, 3 );
            break;
        }
        case TGraph::OP_CUSTOM :
            problem = "node " + CORE::ToString( n ) + " (custom): " + m_customCode.GetProblem();
            return false;
        default :
            if ( m_isPixelStage )
            {
                if ( !CompilePixelNode( n, result, problem ) )
                    return false;
                break;
            }
            problem = "node " + CORE::ToString( n ) + ": the op '" + node.op + "' is not available in the vertex stage of GUCEF_Transform";
            return false;
    }

    #undef UNARY
    #undef BINARY
    #undef TERNARY
    #undef OPERATOR

    if ( result < 0 )
    {
        problem = "node " + CORE::ToString( n ) + ": the op '" + node.op + "' could not be compiled";
        return false;
    }
    m_nodeLocals[ n ] = result;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The position in the viewport (y up, 0 .. 1) of the optional uv operand of a scene texture node; without one (or without 'hasUv': the operands are other values) the position of the pixel */
COperand
CStageBuilder::SceneUv( const TGraph::SNode& node, bool hasUv )
{GUCEF_TRACE;

    if ( hasUv && !node.in.empty() )
        return Arg( node.in[ 0 ], 2 );
    GUCEF::vector< COperand > args;
    args.push_back( Input( TCompiler::PIXEL_INPUT_FRAG_COORD, 4 ) );
    args.push_back( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_VIEWPORT_SIZE, -1, 4 ) );
    args.push_back( Uniform( "", Ogre::GCT_FLOAT1, (Int32) Ogre::GpuProgramParameters::ACT_RENDER_TARGET_FLIPPING, -1, 1 ) );
    args.push_back( Scalar( 0.0f ) );
    return Local( Call( "GUCEF_MG_ScreenPosition", args, 2 ) );
}

/*-------------------------------------------------------------------------*/

COperand
CStageBuilder::SceneProjection( void ) const
{GUCEF_TRACE;

    return Uniform( "", Ogre::GCT_MATRIX_4X4, (Int32) Ogre::GpuProgramParameters::ACT_PROJECTION_MATRIX, -1, 16 );
}

/*-------------------------------------------------------------------------*/

/** The sampler of a scene texture: the texture unit the pass has under its reserved name (CMaterialGraphCompiler::GetSceneTextureUnitName) */
bool
CStageBuilder::SceneSampler( UInt32 texture, Int32 n, COperand& sampler, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_isTerrainLayer )
    {
        problem = "node " + CORE::ToString( n ) + ": the scene textures are not available for a terrain layer: the terrain surface is drawn with the opaque scene";
        return false;
    }
    m_sceneTextures |= texture;
    Int32 unit = 0;
    if ( GUCEF_NULL != m_units )
    {
        TCompiler::TTextureUnitMap::const_iterator found = m_units->find( TCompiler::GetSceneTextureUnitName( (TCompiler::ESceneTexture) texture ) );
        if ( found == m_units->end() )
        {
            problem = "node " + CORE::ToString( n ) + ": the pass has no texture unit named '" + TCompiler::GetSceneTextureUnitName( (TCompiler::ESceneTexture) texture ) + "'";
            return false;
        }
        unit = (Int32) (*found).second;
    }
    sampler = Uniform( "gucefMgTexture" + CORE::ToString( unit ), Ogre::GCT_SAMPLER2D, -1, unit, 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageBuilder::CompilePixelNode( Int32 n, Int32& result, CORE::CString& problem )
{GUCEF_TRACE;

    typedef Ogre::RTShader::Operand TOperand;
    const TGraph::SNode& node = m_graph.nodes[ n ];
    const Int32 op = TGraph::FindOp( node.op );
    const UInt32 w = node.width < 1 ? 1 : ( node.width > 4 ? 4 : node.width );
    GUCEF::vector< COperand > args;
    switch ( op )
    {
        case TGraph::OP_TWOSIDEDSIGN :
            args.push_back( Input( TCompiler::PIXEL_INPUT_TWO_SIDED_SIGN, 1 ) );
            result = NewLocal( 1 );
            Add( 2, "", args, result );
            return true;
        case TGraph::OP_DDX :
        case TGraph::OP_DDY :
            args.push_back( Arg( node.in[ 0 ], w ) );
            result = Call( TGraph::OP_DDX == op ? "dFdx" : "dFdy", args, w, 1 );
            return true;
        case TGraph::OP_SCREENPOSITION :
            // the pixel position input of the fragment, the size of the viewport and the flipping of the render target give the position with the origin at the lower left corner
            args.push_back( Input( TCompiler::PIXEL_INPUT_FRAG_COORD, 4 ) );
            args.push_back( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_VIEWPORT_SIZE, -1, 4 ) );
            args.push_back( Uniform( "", Ogre::GCT_FLOAT1, (Int32) Ogre::GpuProgramParameters::ACT_RENDER_TARGET_FLIPPING, -1, 1 ) );
            args.push_back( Scalar( "pixel" == Attribute( node, "kind" ) ? 1.0f : 0.0f ) );
            result = Call( "GUCEF_MG_ScreenPosition", args, 2 );
            return true;
        case TGraph::OP_DITHER :
            args.push_back( Arg( node.in[ 0 ], w ) );
            args.push_back( Value( node.in[ 1 ] ).Mask( TOperand::OPM_XY, 2 ) );
            result = Call( "GUCEF_MG_Dither", args, w );
            return true;
        case TGraph::OP_PIXELDEPTH :
            args.push_back( Input( TCompiler::VERTEX_INPUT_WORLD_POSITION, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
            args.push_back( Uniform( "", Ogre::GCT_MATRIX_4X4, (Int32) Ogre::GpuProgramParameters::ACT_VIEW_MATRIX, -1, 16 ) );
            args.push_back( Scalar( m_graph.unitsPerMetre ) );
            result = Call( "GUCEF_MG_PixelDepth", args, 1 );
            return true;
        case TGraph::OP_SCENEDEPTH :
        {
            COperand sampler;
            if ( !SceneSampler( TCompiler::SCENE_TEXTURE_DEPTH, n, sampler, problem ) )
                return false;
            args.push_back( sampler );
            args.push_back( SceneUv( node, true ) );
            args.push_back( SceneProjection() );
            args.push_back( Scalar( m_graph.unitsPerMetre ) );
            result = Call( "GUCEF_MG_SceneDepth", args, 1 );
            return true;
        }
        case TGraph::OP_SCENECOLOR :
        {
            COperand sampler;
            if ( !SceneSampler( TCompiler::SCENE_TEXTURE_COLOUR, n, sampler, problem ) )
                return false;
            args.push_back( sampler );
            args.push_back( SceneUv( node, true ) );
            args.push_back( Uniform( TCompiler::GetExposureUniformName(), Ogre::GCT_FLOAT1, -1, -1, 1 ) );
            result = Call( "GUCEF_MG_SceneColour", args, 3 );
            return true;
        }
        case TGraph::OP_SCENETEXTURE :
        {
            // the ids of the runtime: 0 the colour of the opaque scene (alpha 1), 1 its depth in metres (the red channel), 2 its normal and 3
            // its ambient occlusion, both from the depth
            const Int32 id = node.attributes.GetAttributeValueOrChildValueByName( "id" ).AsInt32( -1 );
            if ( id < 0 || id > 3 )
            {
                problem = "node " + CORE::ToString( n ) + ": the scene texture " + CORE::ToString( id ) + " is not available: the runtime has the colour (0), the depth (1), the normal (2) and the ambient occlusion (3) of the opaque scene; "
                          "the values of its materials (4 to 6) are not kept, a surface is lit in the pass that draws it";
                return false;
            }
            COperand sampler;
            if ( !SceneSampler( 0 == id ? TCompiler::SCENE_TEXTURE_COLOUR : TCompiler::SCENE_TEXTURE_DEPTH, n, sampler, problem ) )
                return false;
            args.push_back( sampler );
            args.push_back( SceneUv( node, true ) );
            GUCEF::vector< COperand > texel;
            if ( 0 == id )
            {
                args.push_back( Uniform( TCompiler::GetExposureUniformName(), Ogre::GCT_FLOAT1, -1, -1, 1 ) );
                texel.push_back( Local( Call( "GUCEF_MG_SceneColour", args, 3 ) ) );
                texel.push_back( Scalar( 1.0f ) );
            }
            else
            if ( id > 1 )
            {
                args.push_back( SceneProjection() );
                args.push_back( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_VIEWPORT_SIZE, -1, 4 ) );
                args.push_back( Uniform( "", Ogre::GCT_FLOAT1, (Int32) Ogre::GpuProgramParameters::ACT_RENDER_TARGET_FLIPPING, -1, 1 ) );
                if ( 2 == id )
                {
                    args.push_back( Uniform( "", Ogre::GCT_MATRIX_4X4, (Int32) Ogre::GpuProgramParameters::ACT_INVERSE_VIEW_MATRIX, -1, 16 ) );
                    texel.push_back( Local( ToSource( Local( Call( "GUCEF_MG_SceneNormal", args, 3 ) ), 1.0f ) ) );
                }
                else
                {
                    args.push_back( Uniform( TCompiler::GetSceneOcclusionUniformName(), Ogre::GCT_FLOAT4, -1, -1, 4 ) );
                    texel.push_back( Local( Call( "GUCEF_MG_SceneOcclusion", args, 1 ) ) );
                    texel.push_back( Scalar( 0.0f ) );
                    texel.push_back( Scalar( 0.0f ) );
                }
                texel.push_back( Scalar( 1.0f ) );
            }
            else
            {
                args.push_back( SceneProjection() );
                args.push_back( Scalar( 1.0f ) );
                texel.push_back( Local( Call( "GUCEF_MG_SceneDepth", args, 1 ) ) );
                texel.push_back( Scalar( 0.0f ) );
                texel.push_back( Scalar( 0.0f ) );
                texel.push_back( Scalar( 1.0f ) );
            }
            result = Call( "vec4", texel, 4, 1 );
            return true;
        }
        case TGraph::OP_DEPTHFADE :
        {
            COperand sampler;
            if ( !SceneSampler( TCompiler::SCENE_TEXTURE_DEPTH, n, sampler, problem ) )
                return false;
            GUCEF::vector< COperand > depthArgs;
            depthArgs.push_back( sampler );
            depthArgs.push_back( SceneUv( node, false ) );
            depthArgs.push_back( SceneProjection() );
            depthArgs.push_back( Scalar( m_graph.unitsPerMetre ) );
            const Int32 sceneDepth = Call( "GUCEF_MG_SceneDepth", depthArgs, 1 );
            args.push_back( Value( node.in[ 0 ] ) );
            args.push_back( Value( node.in[ 1 ] ) );
            args.push_back( Local( sceneDepth ) );
            GUCEF::vector< COperand > pixelArgs;
            pixelArgs.push_back( Input( TCompiler::VERTEX_INPUT_WORLD_POSITION, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
            pixelArgs.push_back( Uniform( "", Ogre::GCT_MATRIX_4X4, (Int32) Ogre::GpuProgramParameters::ACT_VIEW_MATRIX, -1, 16 ) );
            pixelArgs.push_back( Scalar( m_graph.unitsPerMetre ) );
            args.push_back( Local( Call( "GUCEF_MG_PixelDepth", pixelArgs, 1 ) ) );
            result = Call( "GUCEF_MG_DepthFade", args, 1 );
            return true;
        }
        case TGraph::OP_PIXELNORMALWS : return PixelNormalSource( result, problem );
        case TGraph::OP_REFLECTIONVECTORWS :
        {
            Int32 normal = -1;
            if ( !PixelNormalSource( normal, problem ) )
                return false;
            result = ReflectionVector( normal );
            return true;
        }
        case TGraph::OP_POM :
        {
            const CORE::CString texture = Attribute( m_graph.nodes[ node.in[ 0 ] ], "texture" );
            if ( "2d" != m_graph.GetTextureKind( texture ) )
            {
                problem = "node " + CORE::ToString( n ) + ": the texture '" + texture + "' of pom is not of the kind 2d";
                return false;
            }
            Int32 unit = 0;
            if ( !TextureUnit( n, texture, unit, problem ) )
                return false;
            args.push_back( Uniform( "gucefMgTexture" + CORE::ToString( unit ), Ogre::GCT_SAMPLER2D, -1, unit, 1 ) );
            args.push_back( Value( node.in[ 1 ] ).Mask( TOperand::OPM_XY, 2 ) );
            for ( UInt32 k=2; k<6; ++k )
                args.push_back( Value( node.in[ k ] ).Mask( TOperand::OPM_X, 1 ) );
            Int32 channel = node.attributes.GetAttributeValueOrChildValueByName( "channel" ).AsInt32( 0 );
            channel = channel < 0 ? 0 : ( channel > 3 ? 3 : channel );
            Float32 channels[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            channels[ channel ] = 1.0f;
            args.push_back( Constant( channels, 4 ) );
            args.push_back( Uniform( "", Ogre::GCT_FLOAT4, (Int32) Ogre::GpuProgramParameters::ACT_CAMERA_POSITION, -1, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
            args.push_back( Input( TCompiler::VERTEX_INPUT_WORLD_POSITION, 4 ).Mask( TOperand::OPM_XYZ, 3 ) );
            args.push_back( Input( TCompiler::PIXEL_INPUT_NORMAL_WS, 3 ) );
            args.push_back( Input( TCompiler::PIXEL_INPUT_TANGENT_FRAME, 4 ) );
            args.push_back( Sun() );
            // the traced values: the coordinate, the way along the view ray and the light that reaches the point
            const CORE::CString outputs = Attribute( node, "outputs" );
            const bool isShadow = "shadow" == outputs, isDepth = "pixelDepthOffset" == outputs;
            args.push_back( Scalar( isShadow ? 1.0f : 0.0f ) );
            GUCEF::vector< COperand > traced( 1, Local( Call( "GUCEF_MG_Pom", args, 4 ) ) );
            traced[ 0 ].Mask( isShadow ? TOperand::OPM_W : ( isDepth ? TOperand::OPM_Z : TOperand::OPM_XY ), isShadow || isDepth ? 1 : 2 );
            result = NewLocal( isShadow || isDepth ? 1 : 2 );
            Add( 2, "", traced, result );
            return true;
        }
        default :
            problem = "node " + CORE::ToString( n ) + ": the op '" + node.op + "' is not available in the pixel stage of GucefMaterialGraph";
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CStageBuilder::BuildPixel( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_graph.shadingModel.IsNULLOrEmpty() && "defaultLit" != m_graph.shadingModel && "unlit" != m_graph.shadingModel &&
         "subsurface" != m_graph.shadingModel && "twoSidedFoliage" != m_graph.shadingModel && "cloth" != m_graph.shadingModel &&
         "clearCoat" != m_graph.shadingModel && "subsurfaceProfile" != m_graph.shadingModel && "hair" != m_graph.shadingModel )
    {
        problem = "the shading model '" + m_graph.shadingModel + "' is not available: the lighting state has defaultLit, unlit, subsurface, subsurfaceProfile, twoSidedFoliage, cloth, clearCoat and hair";
        return false;
    }
    if ( m_isTerrainLayer )
    {
        if ( !m_graph.shadingModel.IsNULLOrEmpty() && "defaultLit" != m_graph.shadingModel )
        {
            problem = "the shading model '" + m_graph.shadingModel + "' is not available for a terrain layer: the terrain is lit as defaultLit";
            return false;
        }
        if ( !m_graph.blend.IsNULLOrEmpty() && "opaque" != m_graph.blend && "masked" != m_graph.blend )
        {
            problem = "the blend '" + m_graph.blend + "' is not available for a terrain layer: the layers are blended by the terrain";
            return false;
        }
        for ( GUCEF::map< CORE::CString, Int32 >::const_iterator i = m_graph.outputs.begin(); i != m_graph.outputs.end(); ++i )
        {
            const CORE::CString& name = (*i).first;
            if ( "baseColor" == name || "metallic" == name || "roughness" == name || "ambientOcclusion" == name || "normal" == name || "layerHeight" == name )
                continue;
            if ( "specular" == name )
                problem = "the output 'specular' is not available for a terrain layer: the terrain lighting has the reflectance of specular 0.5 (Cook Torrance's fixed 0.04)";
            else
                problem = "the output '" + name + "' is not available for a terrain layer: the terrain surface has baseColor, metallic, roughness, ambientOcclusion, normal and layerHeight";
            return false;
        }
        GUCEF::vector< Int32 > order;
        if ( !m_graph.GetStageNodes( TGraph::STAGE_PIXEL, order ) )
        {
            problem = "the graph has a cycle or an output that is not a node";
            return false;
        }
        return CompileNodes( order, problem ) && BuildTerrainLayerOutputs( problem );
    }

    const bool isLit = "unlit" != m_graph.shadingModel;
    if ( isLit && !m_graph.shadingModel.IsNULLOrEmpty() && "defaultLit" != m_graph.shadingModel && m_graph.outputs.end() != m_graph.outputs.find( "anisotropy" ) )
    {
        problem = "the output 'anisotropy' is not available with the shading model '" + m_graph.shadingModel + "': the anisotropic lobe (Filament's anisotropic GGX) is that of defaultLit";
        return false;
    }
    if ( "hair" == m_graph.shadingModel )
    {
        // the strand has no normal of a surface: its normal is the tangent of the strand, the frame of the hair lobes follows from it
        static const char* const noHairOutputs[] = { "normal", "tangent", GUCEF_NULL };
        for ( const char* const* output = noHairOutputs; GUCEF_NULL != *output; ++output )
        {
            if ( m_graph.outputs.end() != m_graph.outputs.find( *output ) )
            {
                problem = CORE::CString( "the output '" ) + *output + "' is not available with the shading model hair: the normal of a strand is its tangent (the vertex normal of the ribbon)";
                return false;
            }
        }
    }
    const bool isTranslucent = !m_graph.blend.IsNULLOrEmpty() && "opaque" != m_graph.blend && "masked" != m_graph.blend;
    const bool isDecal = "decal" == m_graph.domain;
    if ( isDecal && !isTranslucent )
    {
        problem = "a graph of the domain decal needs a blend that lets the surface under it through, not '" + m_graph.blend + "'";
        return false;
    }
    const bool hasRefraction = m_graph.outputs.end() != m_graph.outputs.find( "refraction" );
    if ( hasRefraction )
    {
        if ( "indexOfRefraction" != m_graph.refractionMode )
        {
            problem = "the refraction mode '" + m_graph.refractionMode + "' is not available: the runtime has indexOfRefraction (the index of the medium behind a surface, Snell's law at the pixel normal); the offset of pixelNormalOffset is defined by the engine that has it and not published";
            return false;
        }
        if ( "translucent" != m_graph.blend )
        {
            problem = "the output 'refraction' needs the blend translucent (the refracted opaque scene is blended with the lit colour by the opacity), not '" + m_graph.blend + "'";
            return false;
        }
        m_sceneTextures |= TCompiler::SCENE_TEXTURE_COLOUR | TCompiler::SCENE_TEXTURE_DEPTH;
    }
    if ( isLit && isTranslucent && "surfacePerPixel" != m_graph.translucencyLighting )
    {
        problem = "the translucency lighting '" + m_graph.translucencyLighting + "' is not available: the lighting state lights a translucent surface per pixel with every light "
                  "(surfacePerPixel); the volumetric modes need the translucency lighting volume and the formulas of the surface mode of Unreal Engine are not known exactly";
        return false;
    }
    if ( m_graph.ditherOpacityMask )
    {
        problem = "ditherOpacityMask is not available: the pattern of the dithered opacity mask of Unreal Engine is not defined for the pixel stage";
        return false;
    }
    for ( GUCEF::map< CORE::CString, Int32 >::const_iterator i = m_graph.outputs.begin(); i != m_graph.outputs.end(); ++i )
    {
        if ( TGraph::IsVertexOutput( (*i).first ) )
            continue;
        bool isKnown = "refraction" == (*i).first;
        for ( Int32 k=0; k<(Int32) TCompiler::PIXEL_OUTPUT_COUNT && !isKnown; ++k )
            isKnown = (*i).first == TCompiler::GetPixelOutputName( (TCompiler::EPixelOutput) k );
        if ( !isKnown )
        {
            if ( "clearCoatNormal" == (*i).first )
                problem = "the output 'clearCoatNormal' is not available: the clear coat layer is lit with the normal of the base layer (Filament's clear coat has a separate normal that this lighting state does not carry)";
            else
            if ( "diffusionProfile" == (*i).first )
                problem = "the output 'diffusionProfile' is not available: the subsurface profile of a surface is that of its material graph ('subsurfaceProfile'), not an output";
            else
                problem = "the output '" + (*i).first + "' is not available: the pixel stage has the surface outputs of defaultLit, unlit, subsurface, subsurfaceProfile, twoSidedFoliage, cloth, clearCoat and hair";
            return false;
        }
        if ( ( "clearCoat" == (*i).first || "clearCoatRoughness" == (*i).first ) && "clearCoat" != m_graph.shadingModel )
        {
            problem = "the output '" + (*i).first + "' belongs to the shading model clearCoat, not to " + ( m_graph.shadingModel.IsNULLOrEmpty() ? CORE::CString( "defaultLit" ) : m_graph.shadingModel );
            return false;
        }
        if ( "thickness" == (*i).first && "subsurfaceProfile" != m_graph.shadingModel )
        {
            problem = "the output 'thickness' belongs to the shading model subsurfaceProfile, not to " + ( m_graph.shadingModel.IsNULLOrEmpty() ? CORE::CString( "defaultLit" ) : m_graph.shadingModel );
            return false;
        }
    }

    GUCEF::vector< Int32 > order;
    if ( !m_graph.GetStageNodes( TGraph::STAGE_PIXEL, order ) )
    {
        problem = "the graph has a cycle or an output that is not a node";
        return false;
    }
    if ( !CompileNodes( order, problem ) )
        return false;

    if ( hasRefraction )
    {
        GUCEF::vector< COperand > args( 1, Arg( m_graph.outputs.find( "refraction" )->second, 1 ) );
        Add( 2, "", args, -1 - (Int32) TCompiler::SURFACE_OUTPUT_REFRACTION );
    }
    for ( Int32 k=0; k<(Int32) TCompiler::PIXEL_OUTPUT_COUNT; ++k )
    {
        const TCompiler::EPixelOutput output = (TCompiler::EPixelOutput) k;
        const UInt32 width = TCompiler::GetPixelOutputWidth( output );
        GUCEF::map< CORE::CString, Int32 >::const_iterator found = m_graph.outputs.find( TCompiler::GetPixelOutputName( output ) );
        GUCEF::vector< COperand > args;
        if ( isDecal && TCompiler::PIXEL_OUTPUT_OPACITY == output )
        {
            // the vertices of a decal hold its opacity: the fade by time, by distance and by the angle of the surface
            args.push_back( found == m_graph.outputs.end() ? Scalar( 1.0f ) : Value( (*found).second ).Mask( Ogre::RTShader::Operand::OPM_X, 1 ) );
            args.push_back( Input( TCompiler::PIXEL_INPUT_VERTEX_COLOUR, 4 ).Mask( Ogre::RTShader::Operand::OPM_W, 1 ) );
            Add( 3, "*", args, -1 - k );
            continue;
        }
        const bool isModulate = "modulate" == m_graph.blend;
        if ( isDecal && ( isModulate || "alphaComposite" == m_graph.blend ) &&
             ( TCompiler::PIXEL_OUTPUT_EMISSIVE == output || TCompiler::PIXEL_OUTPUT_BASE_COLOR == output || TCompiler::PIXEL_OUTPUT_SPECULAR == output ) )
        {
            // these blends do not take the colour times the opacity: the fade is in the colour, black for the one and white for the factor
            Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            TCompiler::GetPixelOutputDefault( output, value );
            const bool isFactor = isModulate && TCompiler::PIXEL_OUTPUT_EMISSIVE == output;
            const Float32 none[ 3 ] = { isFactor ? 1.0f : 0.0f, isFactor ? 1.0f : 0.0f, isFactor ? 1.0f : 0.0f };
            args.push_back( Constant( none, width ) );
            args.push_back( found == m_graph.outputs.end() ? Constant( value, width ) : Arg( (*found).second, width ) );
            if ( args[ 1 ].width != width )
            {
                problem = CORE::CString( "the output '" ) + TCompiler::GetPixelOutputName( output ) + "' has " + CORE::ToString( args[ 1 ].width ) + " components, it needs " + CORE::ToString( width );
                return false;
            }
            args.push_back( Input( TCompiler::PIXEL_INPUT_VERTEX_COLOUR, 4 ).Mask( Ogre::RTShader::Operand::OPM_W, 1 ) );
            Add( 0, "GUCEF_MG_Fade", args, -1 - k );
            continue;
        }
        if ( found == m_graph.outputs.end() )
        {
            if ( TCompiler::PIXEL_OUTPUT_NORMAL == output && !m_graph.tangentSpaceNormal )
            {
                // a world space normal output: without it the surface has the vertex normal
                args.push_back( Input( TCompiler::PIXEL_INPUT_NORMAL_WS, 3 ) );
                Add( 1, "normalize", args, -1 - k );
                continue;
            }
            if ( TCompiler::PIXEL_OUTPUT_TANGENT == output && !m_graph.tangentSpaceNormal && m_graph.outputs.end() != m_graph.outputs.find( "anisotropy" ) )
            {
                // a world space tangent output: without it the anisotropy follows the vertex tangent
                args.push_back( Input( TCompiler::PIXEL_INPUT_TANGENT_WS, 3 ) );
                Add( 1, "normalize", args, -1 - k );
                continue;
            }
            Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            TCompiler::GetPixelOutputDefault( output, value );
            args.push_back( Constant( value, width ) );
            Add( 2, "", args, -1 - k );
            continue;
        }
        COperand value = Arg( (*found).second, width );
        if ( value.width < width )
        {
            problem = CORE::CString( "the output '" ) + TCompiler::GetPixelOutputName( output ) + "' has " + CORE::ToString( value.width ) + " components, it needs " + CORE::ToString( width );
            return false;
        }
        if ( value.width > width )
        {
            static const Ogre::RTShader::Operand::OpMask masks[ 4 ] = { Ogre::RTShader::Operand::OPM_X, Ogre::RTShader::Operand::OPM_XY, Ogre::RTShader::Operand::OPM_XYZ, Ogre::RTShader::Operand::OPM_ALL };
            value.Mask( masks[ width - 1 ], width );
        }
        args.push_back( value );
        if ( ( TCompiler::PIXEL_OUTPUT_NORMAL == output || TCompiler::PIXEL_OUTPUT_TANGENT == output ) && !m_graph.tangentSpaceNormal )
        {
            // a world space normal or tangent in the axes of the source back to the axes of the engine
            args.push_back( Axis( 0 ) );
            args.push_back( Axis( 1 ) );
            args.push_back( Axis( 2 ) );
            args.push_back( Scalar( 1.0f ) );
            Add( 0, "GUCEF_MG_ToEngine", args, -1 - k );
            continue;
        }
        Add( 2, "", args, -1 - k );
    }
    if ( 0 != m_sceneTextures && ( m_graph.blend.IsNULLOrEmpty() || "opaque" == m_graph.blend || "masked" == m_graph.blend ) )
    {
        problem = "the scene textures (sceneDepth, sceneColor, sceneTexture, depthFade and the refraction) are read by a surface that is drawn after the opaque scene; "
                  "the blend '" + m_graph.blend + "' is drawn with the opaque scene and would read the texture it draws into";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageBuilder::BuildTerrainLayerOutputs( CORE::CString& problem )
{GUCEF_TRACE;

    // the inputs that a terrain does not have
    static const Int32 refused[] = { TCompiler::PIXEL_INPUT_INSTANCE_RANDOM, TCompiler::PIXEL_INPUT_INSTANCE_FADE, TCompiler::PIXEL_INPUT_OBJECT_BOUNDS,
                                     TCompiler::PIXEL_INPUT_OBJECT_SIZE, TCompiler::PIXEL_INPUT_VERTEX_COLOUR };
    static const char* refusedNames[] = { "perInstanceRandom", "perInstanceFade", "objectRadius / objectPosition boundsCenter", "objectBounds", "vertexColor" };
    for ( UInt32 k=0; k<5; ++k )
    {
        if ( 0 != ( m_inputMask & ( 1u << (UInt32) refused[ k ] ) ) )
        {
            problem = CORE::CString( "the input " ) + refusedNames[ k ] + " is not available for a terrain layer: a terrain does not have it";
            return false;
        }
    }
    for ( Int32 set=3; set<8; ++set )
    {
        if ( 0 != ( m_inputMask & ( 1u << (UInt32) ( TCompiler::PIXEL_INPUT_TEXCOORD0 + set ) ) ) )
        {
            problem = "the input texCoord " + CORE::ToString( set ) + " is not available for a terrain layer: it has the sets 0 (layer), 1 (local metres) and 2 (page)";
            return false;
        }
    }

    static const TCompiler::EPixelOutput surface[] = { TCompiler::PIXEL_OUTPUT_BASE_COLOR, TCompiler::PIXEL_OUTPUT_METALLIC, TCompiler::PIXEL_OUTPUT_ROUGHNESS,
                                                       TCompiler::PIXEL_OUTPUT_AMBIENT_OCCLUSION, TCompiler::PIXEL_OUTPUT_NORMAL };
    for ( UInt32 s=0; s<6; ++s )
    {
        const bool isHeight = 5 == s;
        const Int32 k = isHeight ? (Int32) TCompiler::TERRAIN_LAYER_OUTPUT_HEIGHT : (Int32) surface[ s ];
        const char* name = isHeight ? "layerHeight" : TCompiler::GetPixelOutputName( surface[ s ] );
        GUCEF::map< CORE::CString, Int32 >::const_iterator found = m_graph.outputs.find( name );
        GUCEF::vector< COperand > args;
        if ( found == m_graph.outputs.end() )
        {
            if ( isHeight )
                continue;
            if ( TCompiler::PIXEL_OUTPUT_NORMAL == surface[ s ] && !m_graph.tangentSpaceNormal )
            {
                // a world space normal output: without it the surface has the normal of the terrain
                args.push_back( Input( TCompiler::PIXEL_INPUT_NORMAL_WS, 3 ) );
                Add( 1, "normalize", args, -1 - k );
                continue;
            }
            Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            TCompiler::GetPixelOutputDefault( surface[ s ], value );
            args.push_back( Constant( value, TCompiler::GetPixelOutputWidth( surface[ s ] ) ) );
            Add( 2, "", args, -1 - k );
            continue;
        }
        const UInt32 width = isHeight ? 1 : TCompiler::GetPixelOutputWidth( surface[ s ] );
        COperand value = Arg( (*found).second, width );
        if ( value.width < width )
        {
            problem = CORE::CString( "the output '" ) + name + "' has " + CORE::ToString( value.width ) + " components, it needs " + CORE::ToString( width );
            return false;
        }
        if ( value.width > width )
        {
            static const Ogre::RTShader::Operand::OpMask masks[ 4 ] = { Ogre::RTShader::Operand::OPM_X, Ogre::RTShader::Operand::OPM_XY, Ogre::RTShader::Operand::OPM_XYZ, Ogre::RTShader::Operand::OPM_ALL };
            value.Mask( masks[ width - 1 ], width );
        }
        args.push_back( value );
        if ( !isHeight && TCompiler::PIXEL_OUTPUT_NORMAL == surface[ s ] && !m_graph.tangentSpaceNormal )
        {
            // a world space normal in the axes of the source back to the axes of the engine
            args.push_back( Axis( 0 ) );
            args.push_back( Axis( 1 ) );
            args.push_back( Axis( 2 ) );
            args.push_back( Scalar( 1.0f ) );
            Add( 0, "GUCEF_MG_ToEngine", args, -1 - k );
            continue;
        }
        Add( 2, "", args, -1 - k );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageBuilder::Build( TCompiler::EVertexOutput output, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString outputName = TCompiler::GetVertexOutputName( output );
    GUCEF::map< CORE::CString, Int32 >::const_iterator found = m_graph.outputs.find( outputName );
    if ( found == m_graph.outputs.end() )
        return true;
    GUCEF::vector< Int32 > roots( 1, (*found).second );
    GUCEF::vector< Int32 > order;
    if ( !m_graph.GetEvaluationOrder( roots, order ) )
    {
        problem = "the graph has a cycle or an output that is not a node";
        return false;
    }
    if ( !CompileNodes( order, problem ) )
        return false;

    // the output back to the axes of the engine and to metres; a scalar is a vector of three equal values
    GUCEF::vector< COperand > args;
    args.push_back( Arg( (*found).second, 3 ) );
    if ( args[ 0 ].width > 3 )
        args[ 0 ].Mask( Ogre::RTShader::Operand::OPM_XYZ, 3 );
    args.push_back( Axis( 0 ) );
    args.push_back( Axis( 1 ) );
    args.push_back( Axis( 2 ) );
    args.push_back( Scalar( 1.0f / m_graph.unitsPerMetre ) );
    Add( 0, "GUCEF_MG_ToEngine", args, -1 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStageBuilder::Emit( Ogre::RTShader::Program& vs, Ogre::RTShader::Function& main, int stage, const TCompiler::TInputMap& inputs,
                     const GUCEF::vector< Ogre::RTShader::ParameterPtr >& outs, CORE::CString& problem ) const
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    GUCEF::vector< ParameterPtr > locals( m_localWidths.size() );
    for ( size_t i=0; i<m_localWidths.size(); ++i )
        locals[ i ] = main.resolveLocalParameter( FloatType( m_localWidths[ i ] ), m_prefix + Ogre::StringConverter::toString( i ) );

    FunctionStageRef code = main.getStage( stage );
    for ( size_t i=0; i<m_code.size(); ++i )
    {
        const CInstruction& instruction = m_code[ i ];
        std::vector< Operand > operands;
        for ( size_t k=0; k<instruction.args.size(); ++k )
        {
            const COperand& arg = instruction.args[ k ];
            ParameterPtr parameter;
            switch ( arg.kind )
            {
                case COperand::KIND_LOCAL : parameter = locals[ arg.index ]; break;
                case COperand::KIND_INPUT :
                {
                    TCompiler::TInputMap::const_iterator found = inputs.find( arg.index );
                    if ( found != inputs.end() )
                        parameter = (*found).second;
                    break;
                }
                case COperand::KIND_UNIFORM :
                {
                    if ( arg.autoConstant >= 0 )
                        parameter = vs.resolveParameter( (Ogre::GpuProgramParameters::AutoConstantType) arg.autoConstant, arg.autoData );
                    else
                    {
                        UniformParameterPtr uniform = vs.getParameterByName( arg.name );
                        if ( !uniform )
                        {
                            // the program appends the index to the name it is given: the name is set afterwards, so
                            // the transform state finds the uniform by the name of the class description
                            uniform = vs.resolveParameter( (Ogre::GpuConstantType) arg.type, arg.samplerUnit, (Ogre::uint16) ( arg.isPerObject ? Ogre::GPV_PER_OBJECT : Ogre::GPV_GLOBAL ), arg.name );
                            if ( uniform )
                                uniform->_rename( arg.name );
                        }
                        parameter = uniform;
                    }
                    break;
                }
                case COperand::KIND_VERTEX : parameter = main.resolveInputParameter( arg.index, (Ogre::GpuConstantType) arg.type ); break;
                case COperand::KIND_CONSTANT :
                {
                    switch ( arg.width )
                    {
                        case 2 : parameter = ParameterFactory::createConstParam( Ogre::Vector2( arg.value[ 0 ], arg.value[ 1 ] ) ); break;
                        case 3 : parameter = ParameterFactory::createConstParam( Ogre::Vector3( arg.value[ 0 ], arg.value[ 1 ], arg.value[ 2 ] ) ); break;
                        case 4 : parameter = ParameterFactory::createConstParam( Ogre::Vector4( arg.value[ 0 ], arg.value[ 1 ], arg.value[ 2 ], arg.value[ 3 ] ) ); break;
                        default : parameter = ParameterFactory::createConstParam( arg.value[ 0 ] ); break;
                    }
                    break;
                }
            }
            if ( !parameter )
            {
                problem = "instruction " + CORE::ToString( (UInt32) i ) + " (" + instruction.name + "): an input of the stage is missing";
                return false;
            }
            operands.push_back( Operand( parameter, Operand::OPS_IN, arg.mask ) );
        }
        ParameterPtr target = instruction.out < 0 ? ( (size_t) ( -1 - instruction.out ) < outs.size() ? outs[ -1 - instruction.out ] : ParameterPtr() ) : locals[ instruction.out ];
        if ( !target )
        {
            problem = "instruction " + CORE::ToString( (UInt32) i ) + " (" + instruction.name + "): its output is missing";
            return false;
        }
        operands.push_back( Operand( target, Operand::OPS_OUT ) );
        switch ( instruction.kind )
        {
            // the library functions return their result as the built-ins do: "out = name( args )"
            case 0 :
            case 1 : code.callBuiltin( instruction.name.c_str(), operands ); break;
            case 2 : code.assign( operands ); break;
            default : code.binaryOp( instruction.name[ 0 ], operands ); break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CStageBuilder::OperandText( const COperand& operand ) const
{GUCEF_TRACE;

    static const char* inputNames[ TCompiler::PIXEL_INPUT_COUNT ] = { "worldPosition", "objectToWorld", "normalWS", "tangentWS",
                                                                       "instanceRandom", "instanceFade", "objectBounds", "objectSize",
                                                                       "twoSidedSign", "vertexColour", "texCoord0", "texCoord1", "texCoord2",
                                                                       "texCoord3", "texCoord4", "texCoord5", "texCoord6", "texCoord7", "fragCoord", "tangentFrame" };
    CORE::CString text;
    switch ( operand.kind )
    {
        case COperand::KIND_LOCAL : text = CORE::CString( m_prefix ) + CORE::ToString( operand.index ); break;
        case COperand::KIND_INPUT : text = CORE::CString( "input:" ) + inputNames[ operand.index ]; break;
        case COperand::KIND_UNIFORM : text = operand.autoConstant >= 0 ? "auto:" + CORE::ToString( operand.autoConstant ) + ( operand.autoData > 0 ? ":" + CORE::ToString( operand.autoData ) : CORE::CString() ) : CORE::CString( operand.name ); break;
        case COperand::KIND_VERTEX : text = "vertex:" + CORE::ToString( operand.index ); break;
        case COperand::KIND_CONSTANT :
        {
            text = 1 == operand.width ? CORE::CString() : CORE::CString( VectorName( operand.width ) ) + "(";
            for ( UInt32 c=0; c<operand.width; ++c )
                text += ( c > 0 ? ", " : "" ) + CORE::ToString( operand.value[ c ] );
            if ( operand.width > 1 )
                text += ")";
            return text;
        }
    }
    if ( Ogre::RTShader::Operand::OPM_ALL != operand.mask )
    {
        text += ".";
        static const char components[ 4 ] = { 'x', 'y', 'z', 'w' };
        for ( UInt32 c=0; c<4; ++c )
            if ( 0 != ( (Int32) operand.mask & ( 1 << c ) ) )
                text += components[ c ];
    }
    return text;
}

/*-------------------------------------------------------------------------*/

void
CStageBuilder::WriteText( CORE::CString& text ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_code.size(); ++i )
    {
        const CInstruction& instruction = m_code[ i ];
        CORE::CString target = CORE::CString( m_prefix ) + CORE::ToString( instruction.out );
        if ( instruction.out < 0 )
            target = m_isPixelStage ? CORE::CString( "out:" ) + TCompiler::GetPixelOutputName( (TCompiler::EPixelOutput) ( -1 - instruction.out ) ) : CORE::CString( "out" );
        CORE::CString line = target + " = ";
        if ( 2 == instruction.kind )
            line += OperandText( instruction.args[ 0 ] );
        else
        if ( 3 == instruction.kind )
            line += OperandText( instruction.args[ 0 ] ) + " " + instruction.name + " " + OperandText( instruction.args[ 1 ] );
        else
        {
            line += instruction.name + "(";
            for ( size_t k=0; k<instruction.args.size(); ++k )
                line += ( k > 0 ? ", " : " " ) + OperandText( instruction.args[ k ] );
            line += " )";
        }
        text += line + "\n";
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CMaterialGraphCompiler::DynamicParameterCount;

/*-------------------------------------------------------------------------*/

const char*
CMaterialGraphCompiler::GetVertexOutputName( EVertexOutput output )
{GUCEF_TRACE;

    return VERTEX_OUTPUT_POSITION_OS == output ? "positionOS" : "worldPositionOffset";
}

/*-------------------------------------------------------------------------*/

Ogre::String
CMaterialGraphCompiler::GetParameterUniformName( UInt32 parameterIndex )
{GUCEF_TRACE;

    return "gucefMgParam" + Ogre::StringConverter::toString( parameterIndex );
}

/*-------------------------------------------------------------------------*/

Ogre::String
CMaterialGraphCompiler::GetCollectionUniformName( UInt32 collectionIndex )
{GUCEF_TRACE;

    return "gucefMgCollection" + Ogre::StringConverter::toString( collectionIndex );
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphCompiler::GetTimeUniformName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefMgTime";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphCompiler::GetExposureUniformName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefMgExposure";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphCompiler::GetSunUniformName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefMgSun";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphCompiler::GetSunIlluminanceUniformName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefMgSunIlluminance";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphCompiler::GetSceneOcclusionUniformName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefMgSceneOcclusion";
    return name;
}

/*-------------------------------------------------------------------------*/

Ogre::String
CMaterialGraphCompiler::GetDynamicParameterUniformName( UInt32 group )
{GUCEF_TRACE;

    return "gucefMgDynamic" + Ogre::StringConverter::toString( group );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::GetVertexStageNeeds( const MATERIAL::CMaterialGraph& graph   ,
                                             EVertexOutput output                    ,
                                             UInt32& inputMask                       ,
                                             CORE::CString::StringSet& textures      ,
                                             CORE::CString& problem                  )
{GUCEF_TRACE;

    CStageBuilder builder( graph, "gucefMg", GUCEF_NULL );
    if ( !builder.Build( output, problem ) )
        return false;
    inputMask = builder.GetInputMask();
    textures = builder.GetTextures();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::CompileVertexStage( const MATERIAL::CMaterialGraph& graph      ,
                                            EVertexOutput output                       ,
                                            Ogre::RTShader::Program& vsProgram         ,
                                            Ogre::RTShader::Function& vsMain           ,
                                            int stage                                  ,
                                            const TInputMap& inputs                    ,
                                            const TTextureUnitMap& textureUnits        ,
                                            const Ogre::String& localPrefix            ,
                                            Ogre::RTShader::ParameterPtr out           ,
                                            CORE::CString& problem                     )
{GUCEF_TRACE;

    if ( !out )
    {
        problem = "there is no output parameter";
        return false;
    }
    CStageBuilder builder( graph, localPrefix, &textureUnits );
    if ( !builder.Build( output, problem ) )
        return false;
    builder.AddLibraries( vsProgram );
    return builder.Emit( vsProgram, vsMain, stage, inputs, GUCEF::vector< Ogre::RTShader::ParameterPtr >( 1, out ), problem );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::CompileToText( const MATERIAL::CMaterialGraph& graph   ,
                                       MATERIAL::CMaterialGraph::EStage stage  ,
                                       CORE::CString& text                     ,
                                       CORE::CString& problem                  )
{GUCEF_TRACE;

    text.Clear();
    if ( !graph.Validate( problem ) )
        return false;
    if ( MATERIAL::CMaterialGraph::STAGE_PIXEL == stage )
    {
        CStageBuilder builder( graph, "gucefMgS", GUCEF_NULL, true );
        if ( !builder.BuildPixel( problem ) )
            return false;
        text += "# pixel\n";
        builder.WriteText( text );
        return true;
    }
    const EVertexOutput outputs[ 2 ] = { VERTEX_OUTPUT_POSITION_OS, VERTEX_OUTPUT_WORLD_POSITION_OFFSET };
    const char* prefixes[ 2 ] = { "gucefMgP", "gucefMgW" };
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( graph.outputs.end() == graph.outputs.find( GetVertexOutputName( outputs[ i ] ) ) )
            continue;
        CStageBuilder builder( graph, prefixes[ i ], GUCEF_NULL );
        if ( !builder.Build( outputs[ i ], problem ) )
            return false;
        text += CORE::CString( "# " ) + GetVertexOutputName( outputs[ i ] ) + "\n";
        builder.WriteText( text );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::HasSurfaceRefraction( const MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    return graph.outputs.end() != graph.outputs.find( "refraction" );
}

/*-------------------------------------------------------------------------*/

const char*
CMaterialGraphCompiler::GetSceneTextureUnitName( ESceneTexture texture )
{GUCEF_TRACE;

    return SCENE_TEXTURE_COLOUR == texture ? "scene:colour" : "scene:depth";
}

/*-------------------------------------------------------------------------*/

const char*
CMaterialGraphCompiler::GetPixelOutputName( EPixelOutput output )
{GUCEF_TRACE;

    static const char* names[ PIXEL_OUTPUT_COUNT ] = { "baseColor", "metallic", "specular", "roughness", "emissive", "opacity",
                                                       "opacityMask", "normal", "ambientOcclusion", "subsurfaceColor", "customData0",
                                                       "anisotropy", "tangent", "clearCoat", "clearCoatRoughness", "thickness" };
    return (UInt32) output < (UInt32) PIXEL_OUTPUT_COUNT ? names[ output ] : "";
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraphCompiler::GetPixelOutputWidth( EPixelOutput output )
{GUCEF_TRACE;

    return PIXEL_OUTPUT_BASE_COLOR == output || PIXEL_OUTPUT_EMISSIVE == output || PIXEL_OUTPUT_NORMAL == output || PIXEL_OUTPUT_SUBSURFACE_COLOR == output ||
           PIXEL_OUTPUT_TANGENT == output ? 3 : 1;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphCompiler::GetPixelOutputDefault( EPixelOutput output, Float32 value[ 4 ] )
{GUCEF_TRACE;

    value[ 0 ] = value[ 1 ] = value[ 2 ] = value[ 3 ] = 0.0f;
    switch ( output )
    {
        case PIXEL_OUTPUT_SPECULAR :
        case PIXEL_OUTPUT_ROUGHNESS : value[ 0 ] = 0.5f; break;
        case PIXEL_OUTPUT_OPACITY :
        case PIXEL_OUTPUT_OPACITY_MASK :
        case PIXEL_OUTPUT_AMBIENT_OCCLUSION :
        case PIXEL_OUTPUT_CUSTOM_DATA0 :
        case PIXEL_OUTPUT_CLEAR_COAT :
        case PIXEL_OUTPUT_THICKNESS : value[ 0 ] = 1.0f; break;
        case PIXEL_OUTPUT_SUBSURFACE_COLOR : value[ 0 ] = value[ 1 ] = value[ 2 ] = 1.0f; break;
        case PIXEL_OUTPUT_NORMAL : value[ 2 ] = 1.0f; break;
        case PIXEL_OUTPUT_TANGENT : value[ 0 ] = 1.0f; break;
        default : break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::HasPixelOutput( const MATERIAL::CMaterialGraph& graph, EPixelOutput output )
{GUCEF_TRACE;

    return graph.outputs.end() != graph.outputs.find( GetPixelOutputName( output ) );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::GetPixelStageNeeds( const MATERIAL::CMaterialGraph& graph   ,
                                            UInt32& inputMask                       ,
                                            CORE::CString::StringSet& textures      ,
                                            CORE::CString& problem                  ,
                                            UInt32* sceneTextures                   )
{GUCEF_TRACE;

    CStageBuilder builder( graph, "gucefMgS", GUCEF_NULL, true );
    if ( !builder.BuildPixel( problem ) )
        return false;
    inputMask = builder.GetInputMask();
    textures = builder.GetTextures();
    if ( GUCEF_NULL != sceneTextures )
        *sceneTextures = builder.GetSceneTextures();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::CompilePixelStage( const MATERIAL::CMaterialGraph& graph      ,
                                           Ogre::RTShader::Program& psProgram         ,
                                           Ogre::RTShader::Function& psMain           ,
                                           int stage                                  ,
                                           const TInputMap& inputs                    ,
                                           const TTextureUnitMap& textureUnits        ,
                                           const TOutputMap& outputs                  ,
                                           CORE::CString& problem                     )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::RTShader::ParameterPtr > outs( PIXEL_OUTPUT_COUNT + 1 );
    for ( TOutputMap::const_iterator i = outputs.begin(); i != outputs.end(); ++i )
        if ( (*i).first >= 0 && (*i).first <= (Int32) SURFACE_OUTPUT_REFRACTION )
            outs[ (*i).first ] = (*i).second;
    CStageBuilder builder( graph, "gucefMgS", &textureUnits, true );
    if ( !builder.BuildPixel( problem ) )
        return false;
    builder.AddLibraries( psProgram );
    return builder.Emit( psProgram, psMain, stage, inputs, outs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::GetTerrainLayerNeeds( const MATERIAL::CMaterialGraph& graph   ,
                                              UInt32& inputMask                       ,
                                              CORE::CString::StringSet& textures      ,
                                              CORE::CString& problem                  )
{GUCEF_TRACE;

    CStageBuilder builder( graph, "gucefMgL", GUCEF_NULL, true, true );
    if ( !builder.BuildPixel( problem ) )
        return false;
    inputMask = builder.GetInputMask();
    textures = builder.GetTextures();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphCompiler::CompileTerrainLayer( const MATERIAL::CMaterialGraph& graph      ,
                                             Ogre::RTShader::Program& psProgram         ,
                                             Ogre::RTShader::Function& psMain           ,
                                             int stage                                  ,
                                             const TInputMap& inputs                    ,
                                             const TTextureUnitMap& textureUnits        ,
                                             const TOutputMap& outputs                  ,
                                             const Ogre::String& localPrefix            ,
                                             const Ogre::String& uniformPrefix          ,
                                             CORE::CString& problem                     )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::RTShader::ParameterPtr > outs( PIXEL_OUTPUT_COUNT + 1 );
    for ( TOutputMap::const_iterator i = outputs.begin(); i != outputs.end(); ++i )
        if ( (*i).first >= 0 && (*i).first <= TERRAIN_LAYER_OUTPUT_HEIGHT )
            outs[ (*i).first ] = (*i).second;
    CStageBuilder builder( graph, localPrefix, &textureUnits, true, true, uniformPrefix );
    if ( !builder.BuildPixel( problem ) )
        return false;
    builder.AddLibraries( psProgram );
    return builder.Emit( psProgram, psMain, stage, inputs, outs, problem );
}

/*-------------------------------------------------------------------------*/

CMaterialGraphCompiler::CMaterialGraphCompiler( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphCompiler::~CMaterialGraphCompiler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
