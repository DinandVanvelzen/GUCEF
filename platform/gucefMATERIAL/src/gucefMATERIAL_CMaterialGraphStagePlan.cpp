/*
 *  gucefMATERIAL: the plan of a material graph for a compiler that writes shader text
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#include "gucefMATERIAL_CMaterialGraphStagePlan.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#include "gucefMATERIAL_CMaterialGraphCustomCode.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The evaluator asks for a sampler; the ops that are folded sample nothing */
class CConstantSampler : public CMaterialGraphEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString&, const Float32*, UInt32, Float32[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return false;
    }
};

bool
ReadConstant( const CMaterialGraph::SNode& node, Float32 value[ 4 ] )
{GUCEF_TRACE;

    value[ 0 ] = value[ 1 ] = value[ 2 ] = value[ 3 ] = 0.0f;
    if ( "bool" == node.op )
    {
        value[ 0 ] = node.attributes.GetAttributeValueOrChildValueByName( "value" ).AsBool( false ) ? 1.0f : 0.0f;
        return true;
    }
    if ( "const" != node.op )
        return false;
    CORE::CDataNode::TVariantVector values;
    node.attributes.GetValuesOfChildByName( "value", values );
    for ( size_t k=0; k<values.size() && k<4; ++k )
        value[ k ] = values[ k ].AsFloat32( 0.0f );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphStagePlan::SValue::SValue( void )
    : name()
    , collection()
    , collectionIndex( -1 )
    , width( 1 )
    , offset( 0 )
{GUCEF_TRACE;

    defaults[ 0 ] = defaults[ 1 ] = defaults[ 2 ] = defaults[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CMaterialGraphStagePlan::STexture::STexture( void )
    : name()
    , kind( "2d" )
    , defaultResource()
    , filter( "trilinear" )
    , anisotropy( 1 )
    , srgb( false )
    , uvSets( 0 )
    , inOpacityMask( false )
    , inVertexOutputs( false )
{GUCEF_TRACE;

    address[ 0 ] = address[ 1 ] = "wrap";
}

/*-------------------------------------------------------------------------*/

CMaterialGraphStagePlan::CMaterialGraphStagePlan( void )
    : m_graph()
    , m_customCodeProblem()
    , m_values()
    , m_textures()
    , m_valueOfNode()
    , m_textureOfNode()
    , m_freeOffsets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphStagePlan::~CMaterialGraphStagePlan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CMaterialGraph&
CMaterialGraphStagePlan::GetGraph( void ) const
{GUCEF_TRACE;

    return m_graph;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphStagePlan::IsFoldable( Int32 op )
{GUCEF_TRACE;

    if ( op >= CMaterialGraph::OP_ADD && op <= CMaterialGraph::OP_APPEND )
        return true;
    switch ( op )
    {
        case CMaterialGraph::OP_ROTATEABOUTAXIS :
        case CMaterialGraph::OP_NOISE :
        case CMaterialGraph::OP_UNITYGRADIENTNOISE :
        case CMaterialGraph::OP_UNITYSIMPLENOISE :
        case CMaterialGraph::OP_UNITYVORONOI :
        case CMaterialGraph::OP_DITHER :
        case CMaterialGraph::OP_BLACKBODY :
        case CMaterialGraph::OP_SPHEREMASK :
        case CMaterialGraph::OP_HUESHIFT :
        case CMaterialGraph::OP_COLOURSPACE :
        case CMaterialGraph::OP_SPEEDTREEWIND :
            return true;
        default :
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphStagePlan::GetConstant( Int32 node, Float32 value[ 4 ] ) const
{GUCEF_TRACE;

    if ( node < 0 || (size_t) node >= m_graph.nodes.size() )
        return false;
    return ReadConstant( m_graph.nodes[ node ], value );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphStagePlan::FoldBranch( UInt32 node )
{GUCEF_TRACE;

    CMaterialGraph::SNode& source = m_graph.nodes[ node ];
    Float32 a[ 4 ], b[ 4 ];
    if ( source.in.size() != 5 || !GetConstant( source.in[ 0 ], a ) || !GetConstant( source.in[ 1 ], b ) )
        return;
    const Float32 threshold = source.attributes.GetAttributeValueOrChildValueByName( "threshold" ).AsFloat32( 0.0f );
    const Int32 branch = source.in[ fabsf( a[ 0 ] - b[ 0 ] ) <= threshold ? 3 : ( a[ 0 ] > b[ 0 ] ? 2 : 4 ) ];

    CORE::CString mask;
    static const char* const components[ 4 ] = { "x", "y", "z", "w" };
    const bool isScalar = 1 == m_graph.nodes[ branch ].width;
    for ( UInt32 c=0; c<source.width; ++c )
        mask += components[ isScalar ? 0 : c ];
    source.op = "swizzle";
    source.in.assign( 1, branch );
    source.attributes = CORE::CDataNode();
    source.attributes.SetAttribute( "mask", mask );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphStagePlan::Fold( void )
{GUCEF_TRACE;

    GUCEF::vector< Int32 > roots, order;
    for ( GUCEF::map< CORE::CString, Int32 >::const_iterator i=m_graph.outputs.begin(); i!=m_graph.outputs.end(); ++i )
        roots.push_back( (*i).second );
    if ( !m_graph.GetEvaluationOrder( roots, order ) )
        return;

    // a graph of one node with constants for its operands gives the value of the node, whatever the size of the graph
    CConstantSampler sampler;
    const CMaterialGraphEvaluator::SContext context;
    for ( size_t o=0; o<order.size(); ++o )
    {
        const UInt32 index = (UInt32) order[ o ];
        if ( CMaterialGraph::OP_IF == CMaterialGraph::FindOp( m_graph.nodes[ index ].op ) )
            FoldBranch( index );
        CMaterialGraph::SNode& node = m_graph.nodes[ index ];
        if ( node.in.empty() || !IsFoldable( CMaterialGraph::FindOp( node.op ) ) )
            continue;

        CMaterialGraph single;
        single.unitsPerMetre = 1.0f;
        CMaterialGraph::SNode copy( node );
        bool isConstant = true;
        for ( size_t i=0; i<node.in.size() && isConstant; ++i )
        {
            Float32 value[ 4 ];
            isConstant = GetConstant( node.in[ i ], value );
            if ( isConstant )
                copy.in[ i ] = single.AddConstant( value, m_graph.nodes[ node.in[ i ] ].width );
        }
        if ( !isConstant )
            continue;
        single.nodes.push_back( copy );
        single.outputs[ "value" ] = (Int32) single.nodes.size() - 1;

        CMaterialGraphEvaluator evaluator( single, sampler );
        Float32 result[ 4 ];
        UInt32 width = 0;
        if ( !evaluator.Evaluate( "value", context, result, width ) || width != node.width )
            continue;
        bool isFinite = true;
        for ( UInt32 c=0; c<width; ++c )
            isFinite = isFinite && result[ c ] - result[ c ] == 0.0f;
        if ( !isFinite )
            continue;
        const Int32 constant = m_graph.AddConstant( result, width );
        const CMaterialGraph::SNode folded( m_graph.nodes[ constant ] );
        m_graph.nodes.pop_back();
        m_graph.nodes[ index ] = folded;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraphStagePlan::GetNeedsOfNode( const CMaterialGraph::SNode& node )
{GUCEF_TRACE;

    const CORE::CDataNode& a = node.attributes;
    switch ( CMaterialGraph::FindOp( node.op ) )
    {
        case CMaterialGraph::OP_TEXTUREOBJECT : return NEED_TEXTURES;
        case CMaterialGraph::OP_TEXCOORD :
        {
            const Int32 set = a.GetAttributeValueOrChildValueByName( "set" ).AsInt32( 0 );
            return (UInt32) NEED_UV0 << ( set < 0 ? 0 : ( set > 7 ? 7 : set ) );
        }
        case CMaterialGraph::OP_VERTEXCOLOR : return NEED_VERTEXCOLOUR;
        case CMaterialGraph::OP_TIME : return NEED_TIME;
        case CMaterialGraph::OP_WORLDPOSITION :
        {
            const CORE::CString kind = a.GetAttributeValueOrChildValueByName( "kind" ).AsString();
            if ( "noOffsets" == kind )
                return NEED_WORLDPOSITIONNOOFFSETS;
            return "cameraRelative" == kind ? NEED_WORLDPOSITION | NEED_CAMERAPOSITION : NEED_WORLDPOSITION;
        }
        case CMaterialGraph::OP_OBJECTPOSITION :
            return "boundsCenter" == a.GetAttributeValueOrChildValueByName( "kind" ).AsString() ? NEED_OBJECTBOUNDS | NEED_OBJECTMATRIX : NEED_OBJECTMATRIX;
        case CMaterialGraph::OP_OBJECTBOUNDS :
        case CMaterialGraph::OP_OBJECTRADIUS : return NEED_OBJECTBOUNDS | NEED_OBJECTMATRIX;
        case CMaterialGraph::OP_OBJECTORIENTATION : return NEED_OBJECTMATRIX;
        case CMaterialGraph::OP_CAMERAPOSITION : return NEED_CAMERAPOSITION;
        case CMaterialGraph::OP_CAMERAVECTOR : return NEED_WORLDPOSITION | NEED_CAMERAPOSITION;
        case CMaterialGraph::OP_VERTEXNORMALWS :
        case CMaterialGraph::OP_PIXELNORMALWS : return NEED_NORMAL;
        case CMaterialGraph::OP_VERTEXTANGENTWS : return NEED_TANGENT;
        case CMaterialGraph::OP_REFLECTIONVECTORWS : return NEED_NORMAL | NEED_WORLDPOSITION | NEED_CAMERAPOSITION;
        case CMaterialGraph::OP_SCREENPOSITION :
            return "pixel" == a.GetAttributeValueOrChildValueByName( "kind" ).AsString() ? NEED_SCREENPOSITION : NEED_SCREENPOSITION | NEED_VIEWSIZE;
        case CMaterialGraph::OP_PIXELDEPTH : return NEED_PIXELDEPTH;
        case CMaterialGraph::OP_SCENEDEPTH :
        case CMaterialGraph::OP_SCENECOLOR :
        case CMaterialGraph::OP_SCENETEXTURE :
            return node.in.empty() ? NEED_SCENETEXTURES | NEED_SCREENPOSITION | NEED_VIEWSIZE : NEED_SCENETEXTURES;
        case CMaterialGraph::OP_TWOSIDEDSIGN : return NEED_FACESIGN;
        case CMaterialGraph::OP_PERINSTANCERANDOM :
        case CMaterialGraph::OP_PERINSTANCEFADE : return NEED_INSTANCE;
        case CMaterialGraph::OP_VIEWSIZE : return NEED_VIEWSIZE;
        case CMaterialGraph::OP_EXPOSURE : return NEED_EXPOSURE;
        case CMaterialGraph::OP_SUNDIRECTION :
        case CMaterialGraph::OP_SUNILLUMINANCE : return NEED_SUN;
        case CMaterialGraph::OP_LIGHTVECTOR : return NEED_LIGHTVECTOR;
        case CMaterialGraph::OP_DECALPOSITION : return NEED_DECALPOSITION | NEED_OBJECTMATRIX;
        case CMaterialGraph::OP_PARTICLECOLOR :
        case CMaterialGraph::OP_PARTICLERANDOM :
        case CMaterialGraph::OP_DYNAMICPARAMETER : return NEED_PARTICLE;
        case CMaterialGraph::OP_DDX :
        case CMaterialGraph::OP_DDY : return NEED_DERIVATIVES;
        case CMaterialGraph::OP_SAMPLE2D :
        case CMaterialGraph::OP_SAMPLECUBE :
        {
            const CORE::CString mip = a.GetAttributeValueOrChildValueByName( "mip" ).AsString();
            return "level" == mip || "grad" == mip ? NEED_TEXTURES : NEED_TEXTURES | NEED_DERIVATIVES;
        }
        case CMaterialGraph::OP_TEXTURESIZE : return NEED_TEXTURES;
        case CMaterialGraph::OP_TRANSFORM :
        {
            UInt32 needs = 0;
            const bool isPosition = "position" == a.GetAttributeValueOrChildValueByName( "kind" ).AsString();
            const CORE::CString frames[ 2 ] = { a.GetAttributeValueOrChildValueByName( "from" ).AsString(), a.GetAttributeValueOrChildValueByName( "to" ).AsString() };
            for ( UInt32 i=0; i<2; ++i )
            {
                if ( "tangent" == frames[ i ] ) needs |= NEED_NORMAL | NEED_TANGENT;
                else if ( "local" == frames[ i ] || "instance" == frames[ i ] ) needs |= NEED_OBJECTMATRIX;
                else if ( "view" == frames[ i ] ) needs |= NEED_VIEWMATRIX;
                else if ( "camera" == frames[ i ] && isPosition ) needs |= NEED_CAMERAPOSITION;
            }
            return needs;
        }
        case CMaterialGraph::OP_FRESNEL :
            return node.in.size() > 2 ? NEED_WORLDPOSITION | NEED_CAMERAPOSITION : NEED_NORMAL | NEED_WORLDPOSITION | NEED_CAMERAPOSITION;
        case CMaterialGraph::OP_DEPTHFADE : return NEED_SCENETEXTURES | NEED_PIXELDEPTH | NEED_SCREENPOSITION | NEED_VIEWSIZE;
        case CMaterialGraph::OP_POM :
        {
            const UInt32 needs = NEED_TEXTURES | NEED_NORMAL | NEED_TANGENT | NEED_WORLDPOSITION | NEED_CAMERAPOSITION | NEED_DERIVATIVES;
            return "shadow" == a.GetAttributeValueOrChildValueByName( "outputs" ).AsString() ? needs | NEED_LIGHTVECTOR : needs;
        }
        default : return 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphStagePlan::GetStageOutputs( CMaterialGraph::EStage stage, TNameVector& outputNames ) const
{GUCEF_TRACE;

    outputNames.clear();
    UInt32 count = 0;
    const char* const* names = CMaterialGraph::GetOutputNames( count );
    for ( UInt32 i=0; i<count; ++i )
        if ( m_graph.outputs.find( names[ i ] ) != m_graph.outputs.end() && CMaterialGraph::IsVertexOutput( names[ i ] ) == ( CMaterialGraph::STAGE_VERTEX == stage ) )
            outputNames.push_back( names[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphStagePlan::GetNodes( const TNameVector& outputNames, TNodeIdVector& nodes, UInt32& needs ) const
{GUCEF_TRACE;

    nodes.clear();
    needs = 0;
    TNodeIdVector roots;
    for ( size_t i=0; i<outputNames.size(); ++i )
    {
        GUCEF::map< CORE::CString, Int32 >::const_iterator found = m_graph.outputs.find( outputNames[ i ] );
        if ( found != m_graph.outputs.end() )
            roots.push_back( (*found).second );
    }
    if ( roots.empty() || !m_graph.GetEvaluationOrder( roots, nodes ) )
    {
        nodes.clear();
        return;
    }
    for ( size_t n=0; n<nodes.size(); ++n )
        needs |= GetNeedsOfNode( m_graph.nodes[ nodes[ n ] ] );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphStagePlan::PlaceValue( SValue& value )
{GUCEF_TRACE;

    // the first group of four with room for it
    for ( size_t g=0; g<m_freeOffsets.size(); ++g )
    {
        if ( m_freeOffsets[ g ] + value.width <= 4 )
        {
            value.offset = (UInt32) g * 4 + m_freeOffsets[ g ];
            m_freeOffsets[ g ] += value.width;
            return;
        }
    }
    value.offset = (UInt32) m_freeOffsets.size() * 4;
    m_freeOffsets.push_back( value.width );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphStagePlan::CollectValues( const GUCEF::vector< bool >& used )
{GUCEF_TRACE;

    m_values.clear();
    m_freeOffsets.clear();
    m_valueOfNode.assign( m_graph.nodes.size(), -1 );
    TValueVector found;
    GUCEF::map< CORE::CString, UInt32 > parameterIndex;
    GUCEF::map< Int32, UInt32 > collectionIndex;

    // the definitions that a used node reads, in the order of the graph
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        const bool isCollection = 1 == pass;
        Int32 index = 0;
        for ( const CORE::CDataNode* d = ( isCollection ? m_graph.collections : m_graph.parameters ).GetFirstChild(); GUCEF_NULL != d; d = d->GetNext(), ++index )
        {
            SValue value;
            value.name = d->GetAttributeValueOrChildValueByName( isCollection ? "parameter" : "name" ).AsString();
            bool isUsed = false;
            for ( size_t n=0; n<m_graph.nodes.size() && !isUsed; ++n )
            {
                if ( !used[ n ] )
                    continue;
                const CMaterialGraph::SNode& node = m_graph.nodes[ n ];
                if ( isCollection )
                    isUsed = "collectionParam" == node.op && index == node.attributes.GetAttributeValueOrChildValueByName( "index" ).AsInt32( -1 );
                else
                    isUsed = "param" == node.op && value.name == node.attributes.GetAttributeValueOrChildValueByName( "name" ).AsString();
            }
            if ( !isUsed )
                continue;
            if ( isCollection )
            {
                value.collection = d->GetAttributeValueOrChildValueByName( "collection" ).AsString();
                value.collectionIndex = index;
                value.width = m_graph.GetCollectionWidth( (UInt32) index );
            }
            else
                value.width = m_graph.GetParameterWidth( value.name );
            CORE::CDataNode::TVariantVector defaults;
            if ( d->GetValuesOfChildByName( "default", defaults ) )
                for ( size_t k=0; k<defaults.size() && k<value.width; ++k )
                    value.defaults[ k ] = defaults[ k ].AsFloat32( 0.0f );
            found.push_back( value );
        }
        // no group of four has both kinds: the collection entries can be written on their own
        GUCEF::vector< UInt32 > closed( m_freeOffsets.size(), 4 );
        m_freeOffsets.swap( closed );
        for ( UInt32 width=4; width>0; --width )
        {
            for ( size_t i=0; i<found.size(); ++i )
            {
                if ( found[ i ].width != width )
                    continue;
                PlaceValue( found[ i ] );
                size_t at = 0;
                while ( at < m_values.size() && m_values[ at ].offset < found[ i ].offset )
                    ++at;
                m_values.insert( m_values.begin() + at, found[ i ] );
            }
        }
        found.clear();
    }

    for ( UInt32 i=0; i<m_values.size(); ++i )
    {
        if ( m_values[ i ].collectionIndex < 0 )
            parameterIndex[ m_values[ i ].name ] = i;
        else
            collectionIndex[ m_values[ i ].collectionIndex ] = i;
    }
    for ( size_t n=0; n<m_graph.nodes.size(); ++n )
    {
        if ( !used[ n ] )
            continue;
        const CMaterialGraph::SNode& node = m_graph.nodes[ n ];
        if ( "param" == node.op )
            m_valueOfNode[ n ] = (Int32) parameterIndex[ node.attributes.GetAttributeValueOrChildValueByName( "name" ).AsString() ];
        else
        if ( "collectionParam" == node.op )
            m_valueOfNode[ n ] = (Int32) collectionIndex[ node.attributes.GetAttributeValueOrChildValueByName( "index" ).AsInt32( -1 ) ];
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphStagePlan::CollectTextures( const GUCEF::vector< bool >& used )
{GUCEF_TRACE;

    m_textures.clear();
    m_textureOfNode.assign( m_graph.nodes.size(), -1 );

    GUCEF::set< CORE::CString > usedNames, maskNames, vertexNames;
    TNodeIdVector maskNodes;
    UInt32 maskNeeds = 0;
    TNameVector maskOutput( 1, "opacityMask" );
    if ( "masked" == m_graph.blend )
        GetNodes( maskOutput, maskNodes, maskNeeds );
    for ( size_t n=0; n<maskNodes.size(); ++n )
        if ( "textureObject" == m_graph.nodes[ maskNodes[ n ] ].op )
            maskNames.insert( m_graph.nodes[ maskNodes[ n ] ].attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString() );
    TNodeIdVector vertexNodes;
    TNameVector vertexOutputs;
    UInt32 vertexNeeds = 0;
    GetStageOutputs( CMaterialGraph::STAGE_VERTEX, vertexOutputs );
    if ( !vertexOutputs.empty() )
        GetNodes( vertexOutputs, vertexNodes, vertexNeeds );
    for ( size_t n=0; n<vertexNodes.size(); ++n )
        if ( "textureObject" == m_graph.nodes[ vertexNodes[ n ] ].op )
            vertexNames.insert( m_graph.nodes[ vertexNodes[ n ] ].attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString() );
    for ( size_t n=0; n<m_graph.nodes.size(); ++n )
        if ( used[ n ] && "textureObject" == m_graph.nodes[ n ].op )
            usedNames.insert( m_graph.nodes[ n ].attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString() );

    GUCEF::map< CORE::CString, Int32 > indices;
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        for ( const CORE::CDataNode* d = m_graph.textures.GetFirstChild(); GUCEF_NULL != d; d = d->GetNext() )
        {
            STexture texture;
            texture.name = d->GetAttributeValueOrChildValueByName( "name" ).AsString();
            texture.inOpacityMask = maskNames.find( texture.name ) != maskNames.end();
            texture.inVertexOutputs = vertexNames.find( texture.name ) != vertexNames.end();
            if ( usedNames.find( texture.name ) == usedNames.end() || texture.inOpacityMask != ( 0 == pass ) )
                continue;
            const CORE::CString kind = d->GetAttributeValueOrChildValueByName( "kind" ).AsString();
            if ( !kind.IsNULLOrEmpty() )
                texture.kind = kind;
            texture.defaultResource = d->GetAttributeValueOrChildValueByName( "default" ).AsString();
            texture.srgb = d->GetAttributeValueOrChildValueByName( "srgb" ).AsBool( false );
            const CORE::CString filter = d->GetAttributeValueOrChildValueByName( "filter" ).AsString();
            if ( !filter.IsNULLOrEmpty() )
                texture.filter = filter;
            texture.anisotropy = d->GetAttributeValueOrChildValueByName( "anisotropy" ).AsUInt32( 1 );
            if ( 0 == texture.anisotropy )
                texture.anisotropy = 1;
            CORE::CDataNode::TVariantVector address;
            if ( d->GetValuesOfChildByName( "address", address ) && !address.empty() )
            {
                texture.address[ 0 ] = address[ 0 ].AsString();
                texture.address[ 1 ] = address.size() > 1 ? address[ 1 ].AsString() : texture.address[ 0 ];
            }
            indices[ texture.name ] = (Int32) m_textures.size();
            m_textures.push_back( texture );
        }
    }

    for ( size_t n=0; n<m_graph.nodes.size(); ++n )
        if ( used[ n ] && "textureObject" == m_graph.nodes[ n ].op )
            m_textureOfNode[ n ] = indices[ m_graph.nodes[ n ].attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString() ];
    for ( size_t n=0; n<m_graph.nodes.size(); ++n )
    {
        const CMaterialGraph::SNode& node = m_graph.nodes[ n ];
        if ( !used[ n ] || node.in.empty() || "textureObject" != m_graph.nodes[ node.in[ 0 ] ].op )
            continue;
        m_textureOfNode[ n ] = m_textureOfNode[ node.in[ 0 ] ];
        if ( node.in.size() < 2 )
            continue;
        TNodeIdVector coordinate( 1, node.in[ 1 ] ), nodes;
        if ( m_graph.GetEvaluationOrder( coordinate, nodes ) )
            for ( size_t i=0; i<nodes.size(); ++i )
                m_textures[ m_textureOfNode[ n ] ].uvSets |= GetNeedsOfNode( m_graph.nodes[ nodes[ i ] ] ) & NEED_UV_MASK;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphStagePlan::Build( const CMaterialGraph& graph, CORE::CString& problem )
{GUCEF_TRACE;

    m_graph = graph;
    m_customCodeProblem.Clear();
    m_values.clear();
    m_textures.clear();
    m_valueOfNode.clear();
    m_textureOfNode.clear();
    m_freeOffsets.clear();
    bool isValid = m_graph.Validate( problem );
    if ( isValid )
    {
        // the code can have ops that a stage does not have
        CMaterialGraphCustomCode::Lower( m_graph, m_customCodeProblem );
        isValid = m_graph.Validate( problem );
    }
    if ( !isValid )
    {
        m_graph = CMaterialGraph();
        return false;
    }
    Fold();

    TNodeIdVector roots, order;
    for ( GUCEF::map< CORE::CString, Int32 >::const_iterator i=m_graph.outputs.begin(); i!=m_graph.outputs.end(); ++i )
        roots.push_back( (*i).second );
    m_graph.GetEvaluationOrder( roots, order );
    GUCEF::vector< bool > used( m_graph.nodes.size(), false );
    for ( size_t o=0; o<order.size(); ++o )
        used[ order[ o ] ] = true;
    CollectValues( used );
    CollectTextures( used );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMaterialGraphStagePlan::GetCustomCodeProblem( void ) const
{GUCEF_TRACE;

    return m_customCodeProblem;
}

/*-------------------------------------------------------------------------*/

const CMaterialGraphStagePlan::TValueVector&
CMaterialGraphStagePlan::GetValues( void ) const
{GUCEF_TRACE;

    return m_values;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialGraphStagePlan::GetValueBlockSize( void ) const
{GUCEF_TRACE;

    return (UInt32) m_freeOffsets.size() * 4;
}

/*-------------------------------------------------------------------------*/

const CMaterialGraphStagePlan::SValue*
CMaterialGraphStagePlan::FindValueOfNode( Int32 node ) const
{GUCEF_TRACE;

    if ( node < 0 || (size_t) node >= m_valueOfNode.size() || m_valueOfNode[ node ] < 0 )
        return GUCEF_NULL;
    return &m_values[ m_valueOfNode[ node ] ];
}

/*-------------------------------------------------------------------------*/

const CMaterialGraphStagePlan::TTextureVector&
CMaterialGraphStagePlan::GetTextures( void ) const
{GUCEF_TRACE;

    return m_textures;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraphStagePlan::GetTextureOfNode( Int32 node ) const
{GUCEF_TRACE;

    return node < 0 || (size_t) node >= m_textureOfNode.size() ? -1 : m_textureOfNode[ node ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
