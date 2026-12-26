/*
 *  assetpluginUNREAL: Evaluates the expression graph of an Unreal material at a texture coordinate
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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#include "assetpluginUNREAL_CUnrealMaterialAttributes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CUnrealMaterialGraphEvaluator::SValue V;
typedef CUnrealMaterialGraph::SNode N;

static const UInt32 MaxDepth = 256;             /**< deeper is a loop through the functions */

/** The object name of an object path: what follows the last '.' */
static CORE::CString
ObjectName( const CORE::CString& path )
{GUCEF_TRACE;

    const Int32 dot = path.HasChar( '.', false );
    return dot >= 0 ? path.SubstrFromRange( (UInt32) dot + 1, path.Length() ) : path;
}

/** The layers of a stack in order: the first, then every visible one */
static void
VisibleLayers( const CUnrealResolvedMaterial::SLayerStack& stack, GUCEF::vector< UInt32 >& order )
{GUCEF_TRACE;

    order.clear();
    for ( UInt32 i=0; i<(UInt32) stack.layers.size(); ++i )
        if ( stack.IsVisible( i ) )
            order.push_back( i );
}


/** The components of a binary operation: a scalar spreads over the other, else the shorter count */
static UInt32
CountOf( const V& a, const V& b )
{
    if ( 1 == a.count ) return b.count;
    if ( 1 == b.count ) return a.count;
    return a.count < b.count ? a.count : b.count;
}

enum EBinary { B_ADD, B_SUB, B_MUL, B_DIV, B_MIN, B_MAX, B_POW, B_STEP };

static V
Binary( const V& a, const V& b, EBinary op )
{
    V out;
    out.count = CountOf( a, b );
    for ( UInt32 c=0; c<out.count; ++c )
    {
        const Float32 x = a.Get( c );
        const Float32 y = b.Get( c );
        Float32 r = 0.0f;
        switch ( op )
        {
            case B_ADD: r = x + y; break;
            case B_SUB: r = x - y; break;
            case B_MUL: r = x * y; break;
            case B_DIV: r = 0.0f != y ? x / y : 0.0f; break;
            case B_MIN: r = x < y ? x : y; break;
            case B_MAX: r = x > y ? x : y; break;
            case B_POW: r = (Float32) pow( (double) ( x > 0.0f ? x : 0.0f ), (double) y ); break;
            case B_STEP: r = y >= x ? 1.0f : 0.0f; break;      // step( Y, X ): 1 where X >= Y
        }
        out.v[ c ] = r;
    }
    return out;
}

enum EUnary { U_ONEMINUS, U_SATURATE, U_ABS, U_FRAC, U_FLOOR, U_CEIL, U_ROUND, U_SQRT };

static V
Unary( const V& a, EUnary op )
{
    V out = a;
    for ( UInt32 c=0; c<a.count; ++c )
    {
        const Float32 x = a.v[ c ];
        switch ( op )
        {
            case U_ONEMINUS: out.v[ c ] = 1.0f - x; break;
            case U_SATURATE: out.v[ c ] = MATH::Clamp01< Float32 >( x ); break;
            case U_ABS: out.v[ c ] = (Float32) fabs( x ); break;
            case U_FRAC: out.v[ c ] = x - (Float32) floor( x ); break;
            case U_FLOOR: out.v[ c ] = (Float32) floor( x ); break;
            case U_CEIL: out.v[ c ] = (Float32) ceil( x ); break;
            case U_ROUND: out.v[ c ] = (Float32) floor( x + 0.5f ); break;
            case U_SQRT: out.v[ c ] = (Float32) sqrt( x > 0.0f ? x : 0.0f ); break;
        }
    }
    return out;
}

static Float32
Length( const V& a )
{
    Float32 sum = 0.0f;
    for ( UInt32 c=0; c<a.count; ++c )
        sum += a.v[ c ] * a.v[ c ];
    return (Float32) sqrt( sum );
}

/** The components of an operation on several values: a scalar spreads over the others, else the shortest count */
static UInt32
CountOf( const V& a, const V& b, const V& c )
{
    UInt32 count = 1;
    const V* values[ 3 ] = { &a, &b, &c };
    for ( UInt32 i=0; i<3; ++i )
        if ( values[ i ]->count > 1 )
            count = 1 == count ? values[ i ]->count : ( values[ i ]->count < count ? values[ i ]->count : count );
    return count;
}

static V
MixValues( const V& a, const V& b, const V& t )
{
    V out;
    out.count = CountOf( a, b, t );
    for ( UInt32 c=0; c<out.count; ++c )
        out.v[ c ] = MATH::Lerp< Float32 >( a.Get( c ), b.Get( c ), t.Get( c ) );
    return out;
}

static V
Append( const V& a, const V& b )
{
    V out = a;
    for ( UInt32 c=0; c<b.count && out.count<4; ++c )
        out.v[ out.count++ ] = b.v[ c ];
    return out;
}

/** The components a link takes from the value of its expression */
static V
ApplyMask( const V& value, const CUnrealMaterialGraph::SLink& link )
{
    if ( !link.masked )
        return value;
    V out;
    out.count = 0;
    out.texture = value.texture;
    for ( UInt32 c=0; c<4; ++c )
        if ( link.components[ c ] )
            out.v[ out.count++ ] = value.Get( c );
    if ( 0 == out.count )
        return value;
    return out;
}

static void
RgbToHsv( const Float32* rgb, Float32* hsv )
{
    const Float32 maximum = rgb[ 0 ] > rgb[ 1 ] ? ( rgb[ 0 ] > rgb[ 2 ] ? rgb[ 0 ] : rgb[ 2 ] ) : ( rgb[ 1 ] > rgb[ 2 ] ? rgb[ 1 ] : rgb[ 2 ] );
    const Float32 minimum = rgb[ 0 ] < rgb[ 1 ] ? ( rgb[ 0 ] < rgb[ 2 ] ? rgb[ 0 ] : rgb[ 2 ] ) : ( rgb[ 1 ] < rgb[ 2 ] ? rgb[ 1 ] : rgb[ 2 ] );
    const Float32 delta = maximum - minimum;
    Float32 hue = 0.0f;
    if ( delta > 1e-6f )
    {
        if ( maximum == rgb[ 0 ] ) hue = ( rgb[ 1 ] - rgb[ 2 ] ) / delta;
        else if ( maximum == rgb[ 1 ] ) hue = 2.0f + ( rgb[ 2 ] - rgb[ 0 ] ) / delta;
        else hue = 4.0f + ( rgb[ 0 ] - rgb[ 1 ] ) / delta;
        hue /= 6.0f;
        if ( hue < 0.0f ) hue += 1.0f;
    }
    hsv[ 0 ] = hue;
    hsv[ 1 ] = maximum > 1e-6f ? delta / maximum : 0.0f;
    hsv[ 2 ] = maximum;
}

static void
HsvToRgb( const Float32* hsv, Float32* rgb )
{
    const Float32 h = ( hsv[ 0 ] - (Float32) floor( hsv[ 0 ] ) ) * 6.0f;
    const Float32 s = hsv[ 1 ], v = hsv[ 2 ];
    const Int32 sector = (Int32) h;
    const Float32 f = h - (Float32) sector;
    const Float32 p = v * ( 1.0f - s ), q = v * ( 1.0f - s * f ), t = v * ( 1.0f - s * ( 1.0f - f ) );
    switch ( sector % 6 )
    {
        case 0: rgb[ 0 ] = v; rgb[ 1 ] = t; rgb[ 2 ] = p; break;
        case 1: rgb[ 0 ] = q; rgb[ 1 ] = v; rgb[ 2 ] = p; break;
        case 2: rgb[ 0 ] = p; rgb[ 1 ] = v; rgb[ 2 ] = t; break;
        case 3: rgb[ 0 ] = p; rgb[ 1 ] = q; rgb[ 2 ] = v; break;
        case 4: rgb[ 0 ] = t; rgb[ 1 ] = p; rgb[ 2 ] = v; break;
        default: rgb[ 0 ] = v; rgb[ 1 ] = p; rgb[ 2 ] = q; break;
    }
}

/** The colour of a LinearColor property (r, g, b, a attributes) */
static bool
ColourProperty( const N& node, const char* name, V& out )
{
    const CORE::CDataNode* child = node.properties.FindChild( name );
    if ( GUCEF_NULL == child )
        return false;
    // the members of a FLinearColor as CUnrealNativeStructs names them; a member that is not there keeps the value of 'out'
    static const char* const rgba[] = { "r", "g", "b", "a" };
    out.count = 4;
    for ( UInt32 c=0; c<4; ++c )
        out.v[ c ] = child->GetAttributeValue( rgba[ c ] ).AsFloat32( out.v[ c ] );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealMaterialGraphEvaluator::SValue::SValue( void )
    : count( 1 )
    , texture()
{GUCEF_TRACE;

    v[ 0 ] = v[ 1 ] = v[ 2 ] = v[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialGraphEvaluator::SValue
CUnrealMaterialGraphEvaluator::SValue::Scalar( Float32 value )
{GUCEF_TRACE;

    SValue out;
    out.v[ 0 ] = value;
    out.count = 1;
    return out;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialGraphEvaluator::SValue
CUnrealMaterialGraphEvaluator::SValue::Vector( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    SValue out;
    out.count = count > 4 ? 4 : ( 0 == count ? 1 : count );
    for ( UInt32 c=0; c<out.count; ++c )
        out.v[ c ] = values[ c ];
    return out;
}

/*-------------------------------------------------------------------------*/

Float32
CUnrealMaterialGraphEvaluator::SValue::Get( UInt32 component ) const
{GUCEF_TRACE;

    if ( 1 == count )
        return v[ 0 ];
    return component < count ? v[ component ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialGraphEvaluator::CITextureSampler::~CITextureSampler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::SKey::operator<( const SKey& other ) const
{
    if ( graph != other.graph ) return graph < other.graph;
    if ( call != other.call ) return call < other.call;
    if ( node != other.node ) return node < other.node;
    if ( output != other.output ) return output < other.output;
    if ( stackNode != other.stackNode ) return stackNode < other.stackNode;
    if ( kind != other.kind ) return kind < other.kind;
    return index < other.index;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::SStackKey::operator<( const SStackKey& other ) const
{
    if ( stackNode != other.stackNode ) return stackNode < other.stackNode;
    if ( call != other.call ) return call < other.call;
    if ( level != other.level ) return level < other.level;
    return attribute < other.attribute;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialGraphEvaluator::CUnrealMaterialGraphEvaluator( const CUnrealResolvedMaterial& material, CITextureSampler& sampler )
    : m_material( material )
    , m_sampler( sampler )
    , m_u( 0.0f )
    , m_v( 0.0f )
    , m_tilesX( 1 )
    , m_tilesY( 1 )
    , m_column( 0 )
    , m_row( 0 )
    , m_usesSheet( false )
    , m_landscapeLayer()
    , m_landscapeWeightNames()
    , m_landscapeWeights()
    , m_cache()
    , m_stackCache()
    , m_stacks()
    , m_attributeSet( false )
    , m_depth( 0 )
    , m_unsupported()
    , m_approximations()
    , m_sampled()
    , m_isVertexStage( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<8; ++i )
        m_customizedKnown[ i ] = false;

    for ( UInt32 c=0; c<4; ++c )
        m_particleColour[ c ] = 1.0f;
    m_surfaceNormal[ 0 ] = m_surfaceNormal[ 1 ] = 0.0f;
    m_surfaceNormal[ 2 ] = 1.0f;
    for ( UInt32 g=0; g<4; ++g )
        for ( UInt32 c=0; c<4; ++c )
            m_dynamic[ g ][ c ] = -1e30f;       // unset: the default of the expression
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialGraphEvaluator::SetParticleColour( const Float32 rgba[ 4 ] )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
        m_particleColour[ c ] = rgba[ c ];
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialGraphEvaluator::SetSurfaceNormal( const Float32 normal[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        m_surfaceNormal[ c ] = normal[ c ];
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialGraphEvaluator::SetDynamicParameters( UInt32 group, const Float32 values[ 4 ] )
{GUCEF_TRACE;

    if ( group < 4 )
        for ( UInt32 c=0; c<4; ++c )
            m_dynamic[ group ][ c ] = values[ c ];
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialGraphEvaluator::SetSheet( UInt32 tilesX, UInt32 tilesY )
{GUCEF_TRACE;

    m_tilesX = tilesX > 0 ? tilesX : 1;
    m_tilesY = tilesY > 0 ? tilesY : 1;
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialGraphEvaluator::SetLandscapeLayer( const CORE::CString& layerName )
{GUCEF_TRACE;

    m_landscapeLayer = layerName;
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialGraphEvaluator::SetLandscapeWeights( const CORE::CString::StringVector& names, const GUCEF::vector< Float32 >& weights )
{GUCEF_TRACE;

    m_landscapeWeightNames = names;
    m_landscapeWeights = weights;
    m_landscapeWeights.resize( names.size(), 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::EvaluateInput( Int32 nodeExport, const CORE::CString& input, Float32 u, Float32 v, SValue& value )
{GUCEF_TRACE;

    m_u = u;
    m_v = v;
    m_column = m_row = 0;
    m_cache.clear();
    m_stackCache.clear();
    m_depth = 0;
    for ( UInt32 i=0; i<8; ++i )
        m_customizedKnown[ i ] = false;
    const CUnrealMaterialGraph::SNode* node = m_material.graph.FindNode( nodeExport );
    if ( GUCEF_NULL == node )
        return Fail( "the expression " + CORE::Int32ToString( nodeExport ) + " is not in the graph" );
    CUnrealMaterialGraph::TLinkMap::const_iterator i = node->inputs.find( input );
    if ( i == node->inputs.end() || !(*i).second.IsConnected() )
        return Fail( "the input " + input + " of " + node->name + " is not connected" );
    SFrame frame = { &m_material.graph, GUCEF_NULL, GUCEF_NULL };
    return LinkValue( frame, (*i).second, value );
}

/*-------------------------------------------------------------------------*/

const CUnrealMaterialGraph::SNode*
CUnrealMaterialGraphEvaluator::AttributesNode( void ) const
{GUCEF_TRACE;

    CUnrealMaterialGraph::TLinkMap::const_iterator i = m_material.graph.outputs.find( "MaterialAttributes" );
    if ( i == m_material.graph.outputs.end() || !(*i).second.IsConnected() )
        return GUCEF_NULL;
    const CUnrealMaterialGraph::SNode* node = m_material.graph.FindNode( (*i).second.node );
    return ( GUCEF_NULL != node && "MakeMaterialAttributes" == node->className ) ? node : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::LandscapeExpression( const SFrame& frame, const N& node, SValue& out, bool& handled )
{GUCEF_TRACE;

    handled = true;
    const CORE::CString& c = node.className;
    const SValue zero = SValue::Scalar( 0.0f );
    if ( m_landscapeLayer.IsNULLOrEmpty() && !m_landscapeWeightNames.empty() )
    {
        // the weights of all layers at one vertex
        if ( "LandscapeLayerSample" == c || "LandscapeLayerWeight" == c )
        {
            const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
            Float32 weight = 0.0f;
            for ( size_t l=0; GUCEF_NULL != name && l<m_landscapeWeightNames.size(); ++l )
                if ( m_landscapeWeightNames[ l ] == name->GetValue().AsString() )
                    weight = m_landscapeWeights[ l ];
            if ( "LandscapeLayerSample" == c )
            {
                out = SValue::Scalar( weight );
                return true;
            }
            SValue base, layer;
            if ( !Link( frame, node, "Base", zero, base ) || !Link( frame, node, "Layer", zero, layer ) )
                return false;
            out = base;
            out.count = base.count > layer.count ? base.count : layer.count;
            for ( UInt32 k=0; k<out.count; ++k )
                out.v[ k ] = base.Get( k ) + layer.Get( k ) * weight;
            return true;
        }
        if ( "LandscapeLayerBlend" == c || "LandscapeLayerSwitch" == c || "LandscapeVisibilityMask" == c )
            return Fail( c + " with the weights of all layers (the weights of a vertex: the blend of the engine, the layers of the component and the visibility are not evaluated)" );
    }
    if ( "LandscapeLayerBlend" == c )
    {
        const CORE::CDataNode* layers = node.properties.FindChild( "Layers" );
        for ( UInt32 i=0; GUCEF_NULL != layers && i<layers->GetNrOfDirectChildNodes(); ++i )
        {
            const CORE::CDataNode* name = layers->GetChildAtIndex( i )->FindChild( "LayerName" );
            if ( GUCEF_NULL != name && name->GetValue().AsString() == m_landscapeLayer )
                return Link( frame, node, "Layers[" + CORE::UInt32ToString( i ) + "].LayerInput", zero, out );
        }
        out = zero;
        return true;
    }
    if ( "LandscapeLayerSample" == c || "LandscapeLayerWeight" == c || "LandscapeLayerSwitch" == c )
    {
        const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
        const bool used = GUCEF_NULL != name && name->GetValue().AsString() == m_landscapeLayer;
        if ( "LandscapeLayerSample" == c )
        {
            out = SValue::Scalar( used ? 1.0f : 0.0f );
            return true;
        }
        if ( "LandscapeLayerSwitch" == c )
            return Link( frame, node, used ? "LayerUsed" : "LayerNotUsed", zero, out );
        // base + layer * weight
        SValue base, layer;
        if ( !Link( frame, node, "Base", zero, base ) )
            return false;
        out = base;
        if ( !used )
            return true;
        if ( !Link( frame, node, "Layer", zero, layer ) )
            return false;
        out.count = base.count > layer.count ? base.count : layer.count;
        for ( UInt32 k=0; k<out.count; ++k )
            out.v[ k ] = base.Get( k ) + layer.Get( k );
        return true;
    }
    if ( "LandscapeLayerCoords" == c )
    {
        const Float32 scale = Property( node, "MappingScale", 1.0f );
        const Float32 inverse = scale > 0.0f ? 1.0f / scale : 1.0f;
        const Float32 values[ 2 ] = { m_u * inverse, m_v * inverse };
        out = SValue::Vector( values, 2 );
        return true;
    }
    if ( "LandscapeVisibilityMask" == c )
    {
        out = SValue::Scalar( 1.0f );
        return true;
    }
    handled = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::UsesSheet( void ) const
{GUCEF_TRACE;

    return m_usesSheet;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnrealMaterialGraphEvaluator::GetUnsupported( void ) const
{GUCEF_TRACE;

    return m_unsupported;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnrealMaterialGraphEvaluator::GetApproximations( void ) const
{GUCEF_TRACE;

    return m_approximations;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnrealMaterialGraphEvaluator::GetSampledTextures( void ) const
{GUCEF_TRACE;

    return m_sampled;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::Fail( const CORE::CString& what )
{GUCEF_TRACE;

    m_unsupported.insert( what );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialGraphEvaluator::Approximate( const CORE::CString& what )
{GUCEF_TRACE;

    m_approximations.insert( what );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::HasOutput( const CORE::CString& output ) const
{GUCEF_TRACE;

    CUnrealMaterialGraph::TLinkMap::const_iterator i = m_material.graph.outputs.find( output );
    if ( ( i == m_material.graph.outputs.end() || !(*i).second.IsConnected() ) && GUCEF_NULL != AttributesNode() )
    {
        // a material that gives its attributes as one bundle: the input of the MakeMaterialAttributes node
        CUnrealMaterialGraph::TLinkMap::const_iterator attribute = AttributesNode()->inputs.find( output );
        return attribute != AttributesNode()->inputs.end() && (*attribute).second.IsConnected();
    }
    CUnrealMaterialGraph::TLinkMap::const_iterator bundle = m_material.graph.outputs.find( "MaterialAttributes" );
    if ( ( i == m_material.graph.outputs.end() || !(*i).second.IsConnected() ) && bundle != m_material.graph.outputs.end() && (*bundle).second.IsConnected() )
    {
        // another bundle (Set, Blend, a function): every attribute has a value, set or the default
        Float32 values[ 4 ];
        return CUnrealMaterialAttributes::DefaultOf( output, values ) > 0 || CUnrealMaterialAttributes::IsVertexAttribute( output );
    }
    return i != m_material.graph.outputs.end() && ( (*i).second.IsConnected() || (*i).second.useConstant );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::Evaluate( const CORE::CString& output, Float32 u, Float32 v, SValue& value )
{GUCEF_TRACE;

    m_u = u;
    m_v = v;
    m_column = m_row = 0;
    if ( m_tilesX * m_tilesY > 1 )
    {
        // the frame the coordinate is in, and the coordinate within it
        const Float32 x = u * (Float32) m_tilesX;
        const Float32 y = v * (Float32) m_tilesY;
        m_column = x <= 0.0f ? 0 : ( (UInt32) x >= m_tilesX ? m_tilesX - 1 : (UInt32) x );
        m_row = y <= 0.0f ? 0 : ( (UInt32) y >= m_tilesY ? m_tilesY - 1 : (UInt32) y );
        m_u = x - (Float32) m_column;
        m_v = y - (Float32) m_row;
    }
    m_cache.clear();
    m_stackCache.clear();
    m_depth = 0;
    for ( UInt32 i=0; i<8; ++i )
        m_customizedKnown[ i ] = false;
    CUnrealMaterialGraph::TLinkMap::const_iterator i = m_material.graph.outputs.find( output );
    if ( ( i == m_material.graph.outputs.end() || !(*i).second.IsConnected() ) && GUCEF_NULL != AttributesNode() )
    {
        CUnrealMaterialGraph::TLinkMap::const_iterator attribute = AttributesNode()->inputs.find( output );
        if ( attribute == AttributesNode()->inputs.end() || !(*attribute).second.IsConnected() )
            return Fail( "the attribute " + output + " is not connected" );
        SFrame attributesFrame = { &m_material.graph, GUCEF_NULL, GUCEF_NULL };
        return LinkValue( attributesFrame, (*attribute).second, value );
    }
    CUnrealMaterialGraph::TLinkMap::const_iterator bundle = m_material.graph.outputs.find( "MaterialAttributes" );
    if ( ( i == m_material.graph.outputs.end() || !(*i).second.IsConnected() ) && bundle != m_material.graph.outputs.end() && (*bundle).second.IsConnected() )
    {
        SFrame bundleFrame = { &m_material.graph, GUCEF_NULL, GUCEF_NULL };
        return AttributeOf( bundleFrame, (*bundle).second, output, value );
    }
    if ( i == m_material.graph.outputs.end() )
        return Fail( "the output " + output + " is not there" );
    const CUnrealMaterialGraph::SLink& link = (*i).second;
    if ( !link.IsConnected() )
    {
        if ( link.useConstant && link.constantCount > 0 )
        {
            value = SValue::Vector( link.constant, link.constantCount );
            return true;
        }
        return Fail( "the output " + output + " is not connected" );
    }
    SFrame frame = { &m_material.graph, GUCEF_NULL, GUCEF_NULL };
    return LinkValue( frame, link, value );
}

/*-------------------------------------------------------------------------*/

Float32
CUnrealMaterialGraphEvaluator::Property( const N& node, const char* name, Float32 fallback ) const
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    return GUCEF_NULL == child ? fallback : child->GetValue().AsFloat32( fallback );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::BoolProperty( const N& node, const char* name, bool fallback ) const
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    return GUCEF_NULL == child ? fallback : child->GetValue().AsBool( fallback );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialGraphEvaluator::TextureOf( const SFrame& frame, const N& node ) const
{GUCEF_TRACE;

    // the texture a layer or blend association gives, else a function instance, else the instance chain, else the expression
    const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
    const CORE::CString baseName = GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString();
    const CORE::CString key = baseName.IsNULLOrEmpty() ? baseName : ParameterKey( frame, baseName );
    if ( !key.IsNULLOrEmpty() && key != baseName )
    {
        CUnrealResolvedMaterial::TTextureMap::const_iterator i = m_material.textures.find( key );
        if ( i != m_material.textures.end() && !(*i).second.IsNULLOrEmpty() )
            return (*i).second;
    }
    for ( const SFrame* f = &frame; !baseName.IsNULLOrEmpty() && GUCEF_NULL != f; f = f->caller )
    {
        CORE::CString::StringMap::const_iterator i = f->graph->textureOverrides.find( baseName );
        if ( i != f->graph->textureOverrides.end() && !(*i).second.IsNULLOrEmpty() )
            return (*i).second;
    }
    if ( !key.IsNULLOrEmpty() && key == baseName )
    {
        CUnrealResolvedMaterial::TTextureMap::const_iterator i = m_material.textures.find( key );
        if ( i != m_material.textures.end() && !(*i).second.IsNULLOrEmpty() )
            return (*i).second;
    }
    const CORE::CDataNode* texture = node.properties.FindChild( "Texture" );
    return GUCEF_NULL == texture ? CORE::CString() : texture->GetAttributeValue( "path" ).AsString();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::LinkValue( const SFrame& frame, const CUnrealMaterialGraph::SLink& link, SValue& out )
{GUCEF_TRACE;

    SValue value;
    if ( !Node( frame, link.node, link.outputIndex, value ) )
        return false;
    out = ApplyMask( value, link );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::Link( const SFrame& frame, const N& node, const CORE::CString& input, const SValue& fallback, SValue& out )
{GUCEF_TRACE;

    CUnrealMaterialGraph::TLinkMap::const_iterator i = node.inputs.find( input );
    if ( i == node.inputs.end() || !(*i).second.IsConnected() )
    {
        out = fallback;
        return true;
    }
    return LinkValue( frame, (*i).second, out );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::Node( const SFrame& frame, Int32 index, Int32 outputIndex, SValue& out )
{GUCEF_TRACE;

    const N* node = frame.graph->FindNode( index );
    if ( GUCEF_NULL == node )
        return Fail( "a link to an expression that is not there" );
    // a function called from a layer or blend of a stack is a different evaluation for each of them: parameters carry the association
    const SFrame* association = &frame;
    while ( GUCEF_NULL != association && 0 == association->kind )
        association = association->caller;
    SKey key = { frame.graph, frame.call, index, outputIndex,
                 GUCEF_NULL != association ? association->stackNode : GUCEF_NULL,
                 GUCEF_NULL != association ? association->kind : 0,
                 GUCEF_NULL != association ? association->index : 0 };
    TCache::const_iterator cached = m_cache.find( key );
    if ( cached != m_cache.end() )
    {
        out = (*cached).second;
        return true;
    }
    if ( ++m_depth > MaxDepth )
        return Fail( "the graph loops" );
    const bool ok = Expression( frame, *node, outputIndex, out );
    --m_depth;
    if ( ok )
        m_cache[ key ] = out;
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::Sample( const CORE::CString& texture, const SValue& uv, SValue& out )
{GUCEF_TRACE;

    if ( texture.IsNULLOrEmpty() )
        return Fail( "a texture sample without a texture" );
    Float32 rgba[ 4 ];
    if ( !m_sampler.Sample( texture, uv.Get( 0 ), uv.count > 1 ? uv.v[ 1 ] : uv.Get( 0 ), rgba ) )
        return Fail( "the texture " + texture + " cannot be read" );
    m_sampled.insert( texture );
    out = SValue::Vector( rgba, 4 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::TexCoord( UInt32 index, SValue& out )
{GUCEF_TRACE;

    const Float32 mesh[ 2 ] = { m_u, m_v };
    out = SValue::Vector( mesh, 2 );
    if ( m_isVertexStage || index >= m_material.numCustomizedUVs || index >= 8 )
        return true;
    if ( m_customizedKnown[ index ] )
    {
        out = m_customized[ index ];
        return true;
    }

    // the input of the material, evaluated in the vertex stage: its texture coordinates are those of the mesh
    const CORE::CString input = "CustomizedUVs" + CORE::UInt32ToString( index );
    CUnrealMaterialGraphEvaluator vertex( m_material, m_sampler );
    vertex.m_isVertexStage = true;
    vertex.m_u = m_u;
    vertex.m_v = m_v;
    vertex.m_depth = 0;
    SFrame frame = { &m_material.graph, GUCEF_NULL, GUCEF_NULL };
    bool ok = true, given = false;
    CUnrealMaterialGraph::TLinkMap::const_iterator pin = m_material.graph.outputs.find( input );
    CUnrealMaterialGraph::TLinkMap::const_iterator bundle = m_material.graph.outputs.find( "MaterialAttributes" );
    if ( pin != m_material.graph.outputs.end() && (*pin).second.IsConnected() )
    {
        given = true;
        ok = vertex.LinkValue( frame, (*pin).second, out );
    }
    else
    if ( bundle != m_material.graph.outputs.end() && (*bundle).second.IsConnected() )
    {
        vertex.m_attributeSet = false;
        ok = vertex.AttributeOf( frame, (*bundle).second, input, out );
        given = vertex.m_attributeSet;
    }
    m_unsupported.insert( vertex.m_unsupported.begin(), vertex.m_unsupported.end() );
    m_approximations.insert( vertex.m_approximations.begin(), vertex.m_approximations.end() );
    m_sampled.insert( vertex.m_sampled.begin(), vertex.m_sampled.end() );
    if ( !given )
        out = SValue::Vector( mesh, 2 );
    if ( ok )
    {
        m_customized[ index ] = out;
        m_customizedKnown[ index ] = true;
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::StaticSwitchValue( const SFrame& frame, const N& node, SValue& out )
{GUCEF_TRACE;

    bool value = BoolProperty( node, "DefaultValue", false );
    const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
    if ( GUCEF_NULL != name )
    {
        CUnrealResolvedMaterial::TSwitchMap::const_iterator i = m_material.switches.find( ParameterKey( frame, name->GetValue().AsString() ) );
        if ( i != m_material.switches.end() )
            value = (*i).second;
    }
    out = SValue::Scalar( value ? 1.0f : 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::Expression( const SFrame& frame, const N& node, Int32 outputIndex, SValue& out )
{GUCEF_TRACE;

    const CORE::CString& c = node.className;
    if ( !m_landscapeLayer.IsNULLOrEmpty() || !m_landscapeWeightNames.empty() )
    {
        bool handled = false;
        const bool done = LandscapeExpression( frame, node, out, handled );
        if ( handled )
            return done;
    }
    const SValue zero = SValue::Scalar( 0.0f );
    const SValue one = SValue::Scalar( 1.0f );
    SValue uv;
    if ( !TexCoord( 0, uv ) )
        return false;
    SValue a, b, t;

    // arithmetic with the constants of the expression for inputs that are not connected
    struct SBinary { const char* name; EBinary op; Float32 constA; Float32 constB; };
    static const SBinary binaries[] = {
        { "Add", B_ADD, 0.0f, 1.0f }, { "Subtract", B_SUB, 1.0f, 1.0f }, { "Multiply", B_MUL, 0.0f, 1.0f },
        { "Divide", B_DIV, 1.0f, 2.0f }, { "Min", B_MIN, 0.0f, 1.0f }, { "Max", B_MAX, 0.0f, 1.0f }, { GUCEF_NULL, B_ADD, 0.0f, 0.0f } };
    for ( const SBinary* op = binaries; GUCEF_NULL != op->name; ++op )
    {
        if ( c != op->name )
            continue;
        if ( !Link( frame, node, "A", SValue::Scalar( Property( node, "ConstA", op->constA ) ), a ) ||
             !Link( frame, node, "B", SValue::Scalar( Property( node, "ConstB", op->constB ) ), b ) )
            return false;
        out = Binary( a, b, op->op );
        return true;
    }
    struct SUnary { const char* name; EUnary op; };
    static const SUnary unaries[] = {
        { "OneMinus", U_ONEMINUS }, { "Saturate", U_SATURATE }, { "Abs", U_ABS }, { "Frac", U_FRAC }, { "Floor", U_FLOOR },
        { "Ceil", U_CEIL }, { "Round", U_ROUND }, { "SquareRoot", U_SQRT }, { GUCEF_NULL, U_ABS } };
    for ( const SUnary* op = unaries; GUCEF_NULL != op->name; ++op )
    {
        if ( c != op->name )
            continue;
        if ( !Link( frame, node, "Input", zero, a ) )
            return false;
        out = Unary( a, op->op );
        return true;
    }

    if ( "Power" == c )
    {
        if ( !Link( frame, node, "Base", zero, a ) || !Link( frame, node, "Exponent", SValue::Scalar( Property( node, "ConstExponent", 2.0f ) ), b ) )
            return false;
        out = Binary( a, b, B_POW );
        return true;
    }
    if ( "Step" == c )
    {
        if ( !Link( frame, node, "Y", SValue::Scalar( Property( node, "ConstY", 0.0f ) ), a ) || !Link( frame, node, "X", SValue::Scalar( Property( node, "ConstX", 1.0f ) ), b ) )
            return false;
        out = Binary( a, b, B_STEP );
        return true;
    }
    if ( "LinearInterpolate" == c )
    {
        if ( !Link( frame, node, "A", SValue::Scalar( Property( node, "ConstA", 0.0f ) ), a ) ||
             !Link( frame, node, "B", SValue::Scalar( Property( node, "ConstB", 1.0f ) ), b ) ||
             !Link( frame, node, "Alpha", SValue::Scalar( Property( node, "ConstAlpha", 0.5f ) ), t ) )
            return false;
        out = MixValues( a, b, t );
        return true;
    }
    if ( "SmoothStep" == c )
    {
        SValue x;
        if ( !Link( frame, node, "Min", SValue::Scalar( Property( node, "ConstMin", 0.0f ) ), a ) ||
             !Link( frame, node, "Max", SValue::Scalar( Property( node, "ConstMax", 1.0f ) ), b ) ||
             !Link( frame, node, "Value", SValue::Scalar( Property( node, "ConstValue", 0.0f ) ), x ) )
            return false;
        out.count = CountOf( a, b, x );
        for ( UInt32 i=0; i<out.count; ++i )
        {
            const Float32 range = b.Get( i ) - a.Get( i );
            const Float32 s = MATH::Clamp01< Float32 >( 0.0f != range ? ( x.Get( i ) - a.Get( i ) ) / range : 0.0f );
            out.v[ i ] = s * s * ( 3.0f - 2.0f * s );
        }
        return true;
    }
    if ( "Clamp" == c )
    {
        if ( !Link( frame, node, "Input", zero, t ) ||
             !Link( frame, node, "Min", SValue::Scalar( Property( node, "MinDefault", 0.0f ) ), a ) ||
             !Link( frame, node, "Max", SValue::Scalar( Property( node, "MaxDefault", 1.0f ) ), b ) )
            return false;
        const CORE::CDataNode* mode = node.properties.FindChild( "ClampMode" );
        const CORE::CString clampMode = GUCEF_NULL != mode ? mode->GetValue().AsString() : CORE::CString( "CMODE_Clamp" );
        out = t;
        if ( clampMode.HasSubstr( "ClampMax" ) < 0 )
            out = Binary( out, a, B_MAX );
        if ( clampMode.HasSubstr( "ClampMin" ) < 0 )
            out = Binary( out, b, B_MIN );
        return true;
    }
    if ( "AppendVector" == c )
    {
        if ( !Link( frame, node, "A", zero, a ) || !Link( frame, node, "B", zero, b ) )
            return false;
        out = Append( a, b );
        return true;
    }
    if ( "ComponentMask" == c )
    {
        if ( !Link( frame, node, "Input", zero, a ) )
            return false;
        static const char* const flags[] = { "R", "G", "B", "A" };
        out.count = 0;
        for ( UInt32 i=0; i<4; ++i )
            if ( BoolProperty( node, flags[ i ], false ) )
                out.v[ out.count++ ] = a.Get( i );
        if ( 0 == out.count )
            out = a;
        return true;
    }
    if ( "DotProduct" == c || "Distance" == c || "CrossProduct" == c )
    {
        if ( !Link( frame, node, "A", zero, a ) || !Link( frame, node, "B", zero, b ) )
            return false;
        if ( "CrossProduct" == c )
        {
            const Float32 r[ 3 ] = { a.Get( 1 ) * b.Get( 2 ) - a.Get( 2 ) * b.Get( 1 ), a.Get( 2 ) * b.Get( 0 ) - a.Get( 0 ) * b.Get( 2 ), a.Get( 0 ) * b.Get( 1 ) - a.Get( 1 ) * b.Get( 0 ) };
            out = SValue::Vector( r, 3 );
            return true;
        }
        if ( "Distance" == c )
        {
            out = SValue::Scalar( Length( Binary( a, b, B_SUB ) ) );
            return true;
        }
        Float32 sum = 0.0f;
        const UInt32 count = CountOf( a, b );
        for ( UInt32 i=0; i<count; ++i )
            sum += a.Get( i ) * b.Get( i );
        out = SValue::Scalar( sum );
        return true;
    }
    if ( "Length" == c || "Normalize" == c )
    {
        if ( !Link( frame, node, node.inputs.find( "VectorInput" ) != node.inputs.end() ? "VectorInput" : "Input", zero, a ) )
            return false;
        const Float32 length = Length( a );
        if ( "Length" == c )
            out = SValue::Scalar( length );
        else
        {
            out = a;
            for ( UInt32 i=0; i<a.count; ++i )
                out.v[ i ] = length > 0.0f ? a.v[ i ] / length : 0.0f;
        }
        return true;
    }
    if ( "Sine" == c || "Cosine" == c )
    {
        if ( !Link( frame, node, "Input", zero, a ) )
            return false;
        const Float32 period = Property( node, "Period", 1.0f );
        out = a;
        for ( UInt32 i=0; i<a.count; ++i )
        {
            const Float32 x = 0.0f != period ? a.v[ i ] * 2.0f * MATH::CTMathConstants< Float32 >::Pi() / period : a.v[ i ];
            out.v[ i ] = "Sine" == c ? (Float32) sin( x ) : (Float32) cos( x );
        }
        return true;
    }
    if ( "Desaturation" == c )
    {
        if ( !Link( frame, node, "Input", zero, a ) || !Link( frame, node, "Fraction", one, t ) )
            return false;
        const Float32 defaults[ 4 ] = { 0.3f, 0.59f, 0.11f, 0.0f };
        V factors = SValue::Vector( defaults, 4 );
        ColourProperty( node, "LuminanceFactors", factors );
        const Float32 luminance = a.Get( 0 ) * factors.v[ 0 ] + a.Get( 1 ) * factors.v[ 1 ] + a.Get( 2 ) * factors.v[ 2 ];
        out = MixValues( a, SValue::Scalar( luminance ), t );
        return true;
    }
    if ( "If" == c )
    {
        SValue gt, eq, lt;
        if ( !Link( frame, node, "A", zero, a ) || !Link( frame, node, "B", SValue::Scalar( Property( node, "ConstB", 0.0f ) ), b ) ||
             !Link( frame, node, "AGreaterThanB", zero, gt ) || !Link( frame, node, "ALessThanB", zero, lt ) )
            return false;
        const bool hasEquals = node.inputs.find( "AEqualsB" ) != node.inputs.end() && node.inputs.find( "AEqualsB" )->second.IsConnected();
        const Float32 threshold = Property( node, "EqualsThreshold", 0.00001f );
        const Float32 difference = a.Get( 0 ) - b.Get( 0 );
        if ( hasEquals && fabs( difference ) <= threshold )
            return Link( frame, node, "AEqualsB", zero, out );
        out = difference > 0.0f ? gt : lt;
        return true;
    }

    // constants and parameters
    if ( "Constant" == c )
    {
        out = SValue::Scalar( Property( node, "R", 0.0f ) );
        return true;
    }
    if ( "Constant2Vector" == c )
    {
        const Float32 values[ 2 ] = { Property( node, "R", 0.0f ), Property( node, "G", 0.0f ) };
        out = SValue::Vector( values, 2 );
        return true;
    }
    if ( "Constant3Vector" == c || "Constant4Vector" == c )
    {
        const Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        out = SValue::Vector( values, 4 );
        ColourProperty( node, "Constant", out );
        out.count = "Constant3Vector" == c ? 3 : 4;
        return true;
    }
    if ( "CurveAtlasRowParameter" == c )
    {
        // the colour of the atlas row of the curve the instance picks, at the time of the input
        const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
        const CORE::CString key = GUCEF_NULL != name ? ParameterKey( frame, name->GetValue().AsString() ) : CORE::CString();
        CUnrealResolvedMaterial::TScalarMap::const_iterator row = m_material.atlasRows.find( key );
        CUnrealResolvedMaterial::TTextureMap::const_iterator atlas = m_material.atlasPaths.find( key );
        if ( row == m_material.atlasRows.end() || atlas == m_material.atlasPaths.end() )
            return Fail( "the curve atlas row parameter " + key + " without the row of its curve" );
        if ( !Link( frame, node, "InputTime", zero, a ) )
            return false;
        const Float32 coordinates[ 2 ] = { a.Get( 0 ), (Float32) (*row).second };
        return Sample( (*atlas).second, SValue::Vector( coordinates, 2 ), out );
    }
    if ( "ScalarParameter" == c )
    {
        // the parameter of a layer or blend is that of its association only; a global one takes the function instance value over the chain
        const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
        const CORE::CString baseName = GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString();
        const CORE::CString key = ParameterKey( frame, baseName );
        const bool isAssociated = key != baseName;
        Float32 value = Property( node, "DefaultValue", 0.0f );
        const CUnrealMaterialGraph::TFloatVector* instanceValue = GUCEF_NULL != name ? OverrideOf( frame, baseName ) : GUCEF_NULL;
        const bool hasInstanceValue = GUCEF_NULL != instanceValue && !instanceValue->empty();
        if ( hasInstanceValue && isAssociated )
            value = (*instanceValue)[ 0 ];
        if ( GUCEF_NULL != name )
        {
            CUnrealResolvedMaterial::TScalarMap::const_iterator i = m_material.scalars.find( key );
            if ( i != m_material.scalars.end() )
                value = (Float32) (*i).second;
        }
        if ( hasInstanceValue && !isAssociated )
            value = (*instanceValue)[ 0 ];
        out = SValue::Scalar( value );
        return true;
    }
    if ( "VectorParameter" == c )
    {
        const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
        const CORE::CString baseName = GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString();
        const CORE::CString key = ParameterKey( frame, baseName );
        const bool isAssociated = key != baseName;
        const Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        out = SValue::Vector( values, 4 );
        ColourProperty( node, "DefaultValue", out );
        const CUnrealMaterialGraph::TFloatVector* instanceValue = GUCEF_NULL != name ? OverrideOf( frame, baseName ) : GUCEF_NULL;
        const bool hasInstanceValue = GUCEF_NULL != instanceValue && 4 == instanceValue->size();
        if ( hasInstanceValue && isAssociated )
            out = SValue::Vector( &(*instanceValue)[ 0 ], 4 );
        if ( GUCEF_NULL != name )
        {
            CUnrealResolvedMaterial::TColourMap::const_iterator i = m_material.colours.find( key );
            if ( i != m_material.colours.end() )
            {
                const Float32 colour[ 4 ] = { (Float32) (*i).second.r, (Float32) (*i).second.g, (Float32) (*i).second.b, (Float32) (*i).second.a };
                out = SValue::Vector( colour, 4 );
            }
        }
        if ( hasInstanceValue && !isAssociated )
            out = SValue::Vector( &(*instanceValue)[ 0 ], 4 );
        return true;
    }
    if ( "StaticBoolParameter" == c || "StaticBool" == c )
        return StaticSwitchValue( frame, node, out );
    if ( "StaticSwitchParameter" == c || "StaticSwitch" == c )
    {
        SValue condition;
        if ( "StaticSwitch" == c )
        {
            if ( !Link( frame, node, "Value", SValue::Scalar( BoolProperty( node, "DefaultValue", false ) ? 1.0f : 0.0f ), condition ) )
                return false;
        }
        else
            StaticSwitchValue( frame, node, condition );
        return Link( frame, node, condition.v[ 0 ] > 0.5f ? "A" : "B", zero, out );
    }
    if ( "FeatureLevelSwitch" == c )
    {
        // the override input of SM5 (ERHIFeatureLevel 3) when connected, else the Default input
        CUnrealMaterialGraph::TLinkMap::const_iterator level = node.inputs.find( "Inputs[3]" );
        if ( level == node.inputs.end() || !(*level).second.IsConnected() )
            level = node.inputs.find( "Default" );
        if ( level == node.inputs.end() || !(*level).second.IsConnected() )
            return Fail( "a feature level switch whose input for SM5 and whose Default input are not connected" );
        return LinkValue( frame, (*level).second, out );
    }
    if ( "Reroute" == c || "NamedRerouteDeclaration" == c )
        return Link( frame, node, "Input", zero, out );
    if ( "NamedRerouteUsage" == c )
    {
        const Int32 declaration = frame.graph->FindNamedReroute( node );
        if ( declaration >= 0 )
            return Node( frame, declaration, 0, out );
        return Fail( "a named reroute without its declaration" );
    }

    // the particle and the time
    if ( "ParticleColor" == c || "VertexColor" == c )
    {
        out = SValue::Vector( m_particleColour, 4 );
        return true;
    }
    if ( "DynamicParameter" == c )
    {
        UInt32 group = (UInt32) Property( node, "ParameterIndex", 0.0f );
        group = group > 3 ? 3 : group;
        const Float32 ones[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
        out = SValue::Vector( ones, 4 );
        ColourProperty( node, "DefaultValue", out );
        for ( UInt32 i=0; i<4; ++i )
            if ( m_dynamic[ group ][ i ] > -1e29f )
                out.v[ i ] = m_dynamic[ group ][ i ];
        return true;
    }
    if ( "Time" == c || "ParticleRelativeTime" == c || "ParticleRandom" == c )
    {
        if ( "ParticleRandom" == c )
            Approximate( "the random value of a particle is 0.5" );
        out = SValue::Scalar( "ParticleRandom" == c ? 0.5f : 0.0f );
        return true;
    }
    if ( "TextureCoordinate" == c )
    {
        SValue coordinate;
        if ( !TexCoord( (UInt32) Property( node, "CoordinateIndex", 0.0f ), coordinate ) )
            return false;
        const Float32 values[ 2 ] = { coordinate.Get( 0 ) * Property( node, "UTiling", 1.0f ), coordinate.Get( 1 ) * Property( node, "VTiling", 1.0f ) };
        out = SValue::Vector( values, 2 );
        return true;
    }
    if ( "Panner" == c )
    {
        SValue time, speed;
        const Float32 speedValues[ 2 ] = { Property( node, "SpeedX", 0.0f ), Property( node, "SpeedY", 0.0f ) };
        if ( !Link( frame, node, "Coordinate", uv, a ) || !Link( frame, node, "Time", zero, time ) || !Link( frame, node, "Speed", SValue::Vector( speedValues, 2 ), speed ) )
            return false;
        out = a;
        if ( out.count < 2 ) { out.v[ 1 ] = out.v[ 0 ]; out.count = 2; }
        out.v[ 0 ] += speed.Get( 0 ) * time.Get( 0 );
        out.v[ 1 ] += ( speed.count > 1 ? speed.v[ 1 ] : speed.Get( 0 ) ) * time.Get( 0 );
        if ( BoolProperty( node, "bFractionalPart", false ) )
            out = Unary( out, U_FRAC );
        return true;
    }
    if ( "Rotator" == c )
    {
        Approximate( "the speed of the rotator is taken as turns per second: the documentation of the engine gives no unit" );
        SValue time;
        if ( !Link( frame, node, "Coordinate", uv, a ) || !Link( frame, node, "Time", zero, time ) )
            return false;
        const Float32 angle = time.Get( 0 ) * Property( node, "Speed", 0.25f ) * 2.0f * MATH::CTMathConstants< Float32 >::Pi();
        const Float32 cx = Property( node, "CenterX", 0.5f ), cy = Property( node, "CenterY", 0.5f );
        const Float32 x = a.Get( 0 ) - cx, y = ( a.count > 1 ? a.v[ 1 ] : a.Get( 0 ) ) - cy;
        const Float32 values[ 2 ] = { cx + x * (Float32) cos( angle ) - y * (Float32) sin( angle ), cy + x * (Float32) sin( angle ) + y * (Float32) cos( angle ) };
        out = SValue::Vector( values, 2 );
        return true;
    }

    // textures
    if ( "TextureObject" == c || "TextureObjectParameter" == c )
    {
        out = zero;
        out.texture = TextureOf( frame, node );
        return true;
    }
    if ( "TextureSample" == c || "TextureSampleParameter2D" == c )
    {
        SValue object, coordinates;
        if ( !Link( frame, node, "TextureObject", zero, object ) || !Link( frame, node, "Coordinates", uv, coordinates ) )
            return false;
        const CORE::CString texture = object.texture.IsNULLOrEmpty() ? TextureOf( frame, node ) : object.texture;
        if ( !Sample( texture, coordinates, out ) )
            return false;
        const CORE::CDataNode* samplerType = node.properties.FindChild( "SamplerType" );
        if ( GUCEF_NULL != samplerType && "SAMPLERTYPE_Normal" == samplerType->GetValue().AsString() )
        {
            // two channels of the texel give x and y in -1 .. 1, z is rebuilt (the alpha of a normal map is not part of the unpacked normal)
            if ( 4 == outputIndex )
                return Fail( "the alpha output of a texture sample of the sampler type SAMPLERTYPE_Normal" );
            const Float32 x = out.v[ 0 ] * 2.0f - 1.0f, y = out.v[ 1 ] * 2.0f - 1.0f;
            const Float32 rest = 1.0f - ( x * x + y * y );
            const Float32 unpacked[ 4 ] = { x, y, (Float32) sqrt( (double) ( rest > 0.0f ? ( rest < 1.0f ? rest : 1.0f ) : 0.0f ) ), 1.0f };
            out = SValue::Vector( unpacked, 4 );
        }
        return true;
    }
    if ( "TextureSampleParameterSubUV" == c || "ParticleSubUV" == c )
    {
        // the frame of the particle: the frame of the sheet being evaluated (SetSheet()), the whole texture without one
        SValue object, coordinates;
        if ( !Link( frame, node, "TextureObject", zero, object ) || !Link( frame, node, "Coordinates", uv, coordinates ) )
            return false;
        const CORE::CString texture = object.texture.IsNULLOrEmpty() ? TextureOf( frame, node ) : object.texture;
        const Float32 cu = coordinates.Get( 0 );
        const Float32 cv = coordinates.count > 1 ? coordinates.v[ 1 ] : cu;
        const Float32 inFrame[ 2 ] = { ( (Float32) m_column + ( cu - floorf( cu ) ) ) / (Float32) m_tilesX, ( (Float32) m_row + ( cv - floorf( cv ) ) ) / (Float32) m_tilesY };
        m_usesSheet = true;
        if ( BoolProperty( node, "bBlend", true ) && m_tilesX * m_tilesY > 1 )
            Approximate( "the blend between flipbook frames is left out" );
        return Sample( texture, SValue::Vector( inFrame, 2 ), out );
    }

    // what depends on the scene: the value of a sprite that faces the camera in open space
    if ( "DepthFade" == c )
    {
        Approximate( "the depth fade is left out (no geometry behind the particle)" );
        return Link( frame, node, "InOpacity", SValue::Scalar( Property( node, "OpacityDefault", 1.0f ) ), out );
    }
    if ( "Fresnel" == c )
    {
        // pow( 1 - max( Normal dot Camera, 0 ), Exponent ) is 0 for a surface facing the camera: the term is the base reflect fraction.
        // The property is not stored when it equals the engine default, 0.04.
        Approximate( "the fresnel term is that of a surface facing the camera" );
        const CUnrealMaterialGraph::TLinkMap::const_iterator base = node.inputs.find( "BaseReflectFractionIn" );
        if ( base != node.inputs.end() && (*base).second.IsConnected() )
            return LinkValue( frame, (*base).second, out );
        out = SValue::Scalar( Property( node, "BaseReflectFraction", 0.04f ) );
        return true;
    }
    if ( "TwoSidedSign" == c )
    {
        out = one;
        return true;
    }
    if ( "WorldPosition" == c || "ObjectPositionWS" == c || "ActorPositionWS" == c || "CameraPositionWS" == c )
    {
        Approximate( "world positions are those of a particle at the origin" );
        const Float32 values[ 3 ] = { 0.0f, 0.0f, 0.0f };
        out = SValue::Vector( values, 3 );
        return true;
    }
    if ( "VertexNormalWS" == c || "PixelNormalWS" == c )
    {
        Approximate( "the vectors of the view are those of a sprite facing the camera" );
        out = SValue::Vector( m_surfaceNormal, 3 );
        return true;
    }
    if ( "ReflectionVectorWS" == c || "CameraVectorWS" == c )
    {
        Approximate( "the vectors of the view are those of a sprite facing the camera" );
        const Float32 values[ 3 ] = { 0.0f, 0.0f, 1.0f };
        out = SValue::Vector( values, 3 );
        return true;
    }
    if ( "Transform" == c || "TransformPosition" == c )
    {
        Approximate( "transforms between spaces are left out" );
        return Link( frame, node, "Input", zero, out );
    }
    if ( "BumpOffset" == c )
    {
        Approximate( "the bump offset is left out" );
        return Link( frame, node, "Coordinate", uv, out );
    }
    if ( "CollectionParameter" == c )
    {
        const CORE::CDataNode* collection = node.properties.FindChild( "Collection" );
        const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
        if ( GUCEF_NULL != collection && GUCEF_NULL != name )
        {
            const CORE::CString key = CUnrealResolvedMaterial::CollectionKey( collection->GetAttributeValue( "path" ).AsString(), name->GetValue().AsString() );
            CUnrealResolvedMaterial::TScalarMap::const_iterator s = m_material.collectionScalars.find( key );
            if ( s != m_material.collectionScalars.end() )
            {
                out = SValue::Scalar( (Float32) (*s).second );
                return true;
            }
            CUnrealResolvedMaterial::TColourMap::const_iterator v = m_material.collectionColours.find( key );
            if ( v != m_material.collectionColours.end() )
            {
                const Float32 values[ 4 ] = { (Float32) (*v).second.r, (Float32) (*v).second.g, (Float32) (*v).second.b, (Float32) (*v).second.a };
                out = SValue::Vector( values, 4 );
                return true;
            }
        }
        Approximate( "a parameter collection value that the pack does not hold is 0 (collections are set by the game)" );
        out = zero;
        return true;
    }
    if ( "BlackBody" == c )
    {
        // the colour of a black body by its temperature: a fit of red, green and blue over 1000..12000 K
        if ( !Link( frame, node, "Temp", SValue::Scalar( 6500.0f ), a ) )
            return false;
        const Float32 k = a.Get( 0 ) / 100.0f;
        Float32 rgb[ 3 ];
        rgb[ 0 ] = k <= 66.0f ? 1.0f : MATH::Clamp01< Float32 >( 1.292936f * (Float32) pow( k - 60.0f, -0.1332047592f ) );
        rgb[ 1 ] = k <= 66.0f ? MATH::Clamp01< Float32 >( 0.3900815788f * (Float32) log( k ) - 0.6318414438f ) : MATH::Clamp01< Float32 >( 1.1298908609f * (Float32) pow( k - 60.0f, -0.0755148492f ) );
        rgb[ 2 ] = k >= 66.0f ? 1.0f : ( k <= 19.0f ? 0.0f : MATH::Clamp01< Float32 >( 0.5432067891f * (Float32) log( k - 10.0f ) - 1.1962540891f ) );
        out = SValue::Vector( rgb, 3 );
        return true;
    }
    if ( "SphereMask" == c )
    {
        SValue radius, hardness;
        if ( !Link( frame, node, "A", zero, a ) || !Link( frame, node, "B", zero, b ) ||
             !Link( frame, node, "Radius", SValue::Scalar( Property( node, "AttenuationRadius", 256.0f ) ), radius ) ||
             !Link( frame, node, "Hardness", SValue::Scalar( Property( node, "HardnessPercent", 100.0f ) ), hardness ) )
            return false;
        const Float32 distance = Length( Binary( a, b, B_SUB ) );
        const Float32 r = radius.Get( 0 ) > 1e-6f ? radius.Get( 0 ) : 1e-6f;
        Float32 h = hardness.Get( 0 ) / 100.0f;
        h = h > 0.9999f ? 0.9999f : ( h < 0.0f ? 0.0f : h );
        out = SValue::Scalar( MATH::Clamp01< Float32 >( ( 1.0f - distance / r ) / ( 1.0f - h ) ) );
        return true;
    }

    // material attributes bundles: an output that is one attribute
    if ( "BreakMaterialAttributes" == c || "GetMaterialAttributes" == c )
    {
        CORE::CString attribute;
        if ( "BreakMaterialAttributes" == c )
            attribute = outputIndex >= 0 ? CUnrealMaterialAttributes::BreakOutput( (UInt32) outputIndex ) : CORE::CString();
        else
        {
            const CORE::CDataNode* types = node.properties.FindChild( "AttributeGetTypes" );
            if ( outputIndex >= 1 && GUCEF_NULL != types && (UInt32) outputIndex <= types->GetNrOfDirectChildNodes() )
                attribute = CUnrealMaterialAttributes::NameOfGuid( types->GetChildAtIndex( (UInt32) outputIndex - 1 )->GetValue().AsString() );
        }
        if ( attribute.IsNULLOrEmpty() )
            return Fail( "the output " + CORE::Int32ToString( outputIndex ) + " of the expression " + c );
        CUnrealMaterialGraph::TLinkMap::const_iterator bundle = node.inputs.find( "MaterialAttributes" );
        if ( bundle == node.inputs.end() || !(*bundle).second.IsConnected() )
            return AttributeDefault( attribute, out );
        return AttributeOf( frame, (*bundle).second, attribute, out );
    }

    // functions
    if ( "MaterialFunctionCall" == c )
        return FunctionCall( frame, node, outputIndex, out );
    if ( "FunctionInput" == c )
        return FunctionInput( frame, node, out );
    if ( "FunctionOutput" == c )
        return Link( frame, node, "A", zero, out );

    return Fail( "the expression " + c );
}

/*-------------------------------------------------------------------------*/

const CUnrealMaterialGraph::TFloatVector*
CUnrealMaterialGraphEvaluator::OverrideOf( const SFrame& frame, const CORE::CString& parameter ) const
{GUCEF_TRACE;

    for ( const SFrame* f = &frame; GUCEF_NULL != f; f = f->caller )
    {
        CUnrealMaterialGraph::TOverrideMap::const_iterator i = f->graph->overrides.find( parameter );
        if ( i != f->graph->overrides.end() )
            return &(*i).second;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::AttributeDefault( const CORE::CString& attribute, SValue& out )
{GUCEF_TRACE;

    Float32 values[ 4 ];
    const UInt32 count = CUnrealMaterialAttributes::DefaultOf( attribute, values );
    if ( count > 0 )
    {
        out = SValue::Vector( values, count );
        return true;
    }
    if ( 0 == attribute.HasSubstr( "CustomizedUVs" ) )
    {
        // a customized coordinate that is not set is the texture coordinate
        const Float32 uv[ 2 ] = { m_u, m_v };
        out = SValue::Vector( uv, 2 );
        return true;
    }
    return Fail( "the material attribute " + attribute );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::AttributeOf( const SFrame& frame, const CUnrealMaterialGraph::SLink& link, const CORE::CString& attribute, SValue& out )
{GUCEF_TRACE;

    if ( !link.IsConnected() )
        return AttributeDefault( attribute, out );
    const N* node = frame.graph->FindNode( link.node );
    if ( GUCEF_NULL == node )
        return Fail( "a link to an expression that is not there" );
    if ( ++m_depth > MaxDepth )
        return Fail( "the graph loops" );
    bool ok = false;
    const CORE::CString& c = node->className;
    CUnrealMaterialGraph::TLinkMap::const_iterator i;
    if ( "MakeMaterialAttributes" == c )
    {
        i = node->inputs.find( attribute );
        if ( i != node->inputs.end() && (*i).second.IsConnected() )
        {
            m_attributeSet = true;
            ok = LinkValue( frame, (*i).second, out );
        }
        else
            ok = AttributeDefault( attribute, out );
    }
    else
    if ( "SetMaterialAttributes" == c )
    {
        // Inputs[0] is the bundle, Inputs[i] sets the attribute of AttributeSetTypes[i - 1] (else of the input name)
        const CORE::CDataNode* types = node->properties.FindChild( "AttributeSetTypes" );
        const CUnrealMaterialGraph::SLink* set = GUCEF_NULL;
        for ( i = node->inputs.begin(); i != node->inputs.end(); ++i )
        {
            const CORE::CString& key = (*i).first;
            if ( 0 != key.HasSubstr( "Inputs[" ) || "Inputs[0]" == key )
                continue;
            const UInt32 index = CORE::StringToUInt32( key.SubstrFromRange( 7, key.Length() - 1 ), 0 );
            CORE::CString name;
            if ( GUCEF_NULL != types && index >= 1 && index <= types->GetNrOfDirectChildNodes() )
                name = CUnrealMaterialAttributes::NameOfGuid( types->GetChildAtIndex( index - 1 )->GetValue().AsString() );
            if ( name.IsNULLOrEmpty() )
                name = (*i).second.inputName;
            if ( name == attribute && (*i).second.IsConnected() )
                set = &(*i).second;
        }
        if ( GUCEF_NULL != set )
        {
            m_attributeSet = true;
            ok = LinkValue( frame, *set, out );
        }
        else
        {
            i = node->inputs.find( "Inputs[0]" );
            ok = i != node->inputs.end() ? AttributeOf( frame, (*i).second, attribute, out ) : AttributeDefault( attribute, out );
        }
    }
    else
    if ( "BlendMaterialAttributes" == c )
    {
        // per attribute: A, B or lerp( A, B, Alpha ); the vertex attributes follow VertexAttributeBlendType
        const CORE::CDataNode* mode = node->properties.FindChild( CUnrealMaterialAttributes::IsVertexAttribute( attribute ) ? "VertexAttributeBlendType" : "PixelAttributeBlendType" );
        const CORE::CString blend = GUCEF_NULL != mode ? mode->GetValue().AsString() : CORE::CString( "Blend" );
        const CUnrealMaterialGraph::SLink none;
        i = node->inputs.find( "A" );
        const CUnrealMaterialGraph::SLink& linkA = i != node->inputs.end() ? (*i).second : none;
        i = node->inputs.find( "B" );
        const CUnrealMaterialGraph::SLink& linkB = i != node->inputs.end() ? (*i).second : none;
        SValue a, b, alpha;
        if ( blend.HasSubstr( "UseA" ) >= 0 )
            ok = AttributeOf( frame, linkA, attribute, out );
        else
        if ( blend.HasSubstr( "UseB" ) >= 0 )
            ok = AttributeOf( frame, linkB, attribute, out );
        else
        {
            ok = AttributeOf( frame, linkA, attribute, a ) && AttributeOf( frame, linkB, attribute, b ) &&
                 Link( frame, *node, "Alpha", SValue::Scalar( 0.0f ), alpha );
            if ( ok )
                out = MixValues( a, b, alpha );
        }
    }
    else
    if ( "NamedRerouteUsage" == c )
    {
        const Int32 declaration = frame.graph->FindNamedReroute( *node );
        if ( declaration < 0 )
            Fail( "a named reroute without its declaration" );
        else
        {
            CUnrealMaterialGraph::SLink declared;
            declared.node = declaration;
            ok = AttributeOf( frame, declared, attribute, out );
        }
    }
    else
    if ( "Reroute" == c || "NamedRerouteDeclaration" == c || "FunctionOutput" == c || "GetMaterialAttributes" == c )
    {
        i = node->inputs.find( "GetMaterialAttributes" == c ? "MaterialAttributes" : ( "FunctionOutput" == c ? "A" : "Input" ) );
        ok = i != node->inputs.end() ? AttributeOf( frame, (*i).second, attribute, out ) : AttributeDefault( attribute, out );
    }
    else
    if ( "FunctionInput" == c )
    {
        // the bundle of the call, else the preview; a blend function of a layer stack takes the stack below and the layer
        bool done = false;
        if ( 2 == frame.kind )
        {
            const CORE::CDataNode* nameNode = node->properties.FindChild( "InputName" );
            const CORE::CString inputName = GUCEF_NULL != nameNode ? nameNode->GetValue().AsString() : CORE::CString( "In" );
            const CORE::CString name = inputName.Lowercase();
            const bool isBottom = name.HasSubstr( "bottom" ) >= 0;
            const bool isTop = name.HasSubstr( "top" ) >= 0;
            if ( isBottom == isTop )
                ok = Fail( "the input " + inputName + " of a blend function of a material layer stack (it names neither the top nor the bottom layer)" );
            else
            {
                const CUnrealMaterialGraph::SNode* stackNode = static_cast< const CUnrealMaterialGraph::SNode* >( frame.stackNode );
                ok = isBottom ? StackAttribute( *frame.caller, *stackNode, *frame.stack, frame.level - 1, attribute, out )
                              : LayerAttribute( *frame.caller, *stackNode, *frame.stack, (UInt32) frame.index + 1, frame.level, attribute, out );
            }
            done = true;
        }
        if ( !done && GUCEF_NULL != frame.call && GUCEF_NULL != frame.caller )
        {
            const CORE::CDataNode* nameNode = node->properties.FindChild( "InputName" );
            const CORE::CString name = GUCEF_NULL != nameNode ? nameNode->GetValue().AsString() : CORE::CString( "In" );
            for ( i = frame.call->inputs.begin(); i != frame.call->inputs.end() && !done; ++i )
                if ( (*i).second.inputName == name && (*i).second.IsConnected() )
                {
                    ok = AttributeOf( *frame.caller, (*i).second, attribute, out );
                    done = true;
                }
        }
        if ( !done && 1 == frame.kind && GUCEF_NULL != frame.caller && GUCEF_NULL != frame.stackNode )
        {
            // the input of a layer function is the Input pin of the stack expression, which the engine pipes to every layer
            const CUnrealMaterialGraph::SNode* stackNode = static_cast< const CUnrealMaterialGraph::SNode* >( frame.stackNode );
            i = stackNode->inputs.find( "Input" );
            if ( i != stackNode->inputs.end() && (*i).second.IsConnected() )
            {
                ok = AttributeOf( *frame.caller, (*i).second, attribute, out );
                done = true;
            }
        }
        if ( !done )
        {
            i = node->inputs.find( "Preview" );
            ok = i != node->inputs.end() ? AttributeOf( frame, (*i).second, attribute, out ) : AttributeDefault( attribute, out );
        }
    }
    else
    if ( "MaterialFunctionCall" == c )
    {
        // the bundle of the output of the function of the pack that the link takes
        const CORE::CDataNode* function = node->properties.FindChild( "MaterialFunction" );
        const CORE::CString path = GUCEF_NULL != function ? function->GetAttributeValue( "path" ).AsString() : CORE::CString();
        CORE::CString outputName;
        const CORE::CDataNode* outputs = node->properties.FindChild( "FunctionOutputs" );
        if ( GUCEF_NULL != outputs && link.outputIndex >= 0 && (UInt32) link.outputIndex < outputs->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* output = outputs->GetChildAtIndex( (UInt32) link.outputIndex )->FindChild( "Output" );
            const CORE::CDataNode* name = GUCEF_NULL != output ? output->FindChild( "OutputName" ) : GUCEF_NULL;
            if ( GUCEF_NULL != name )
                outputName = name->GetValue().AsString();
        }
        CUnrealMaterialGraph::TFunctionMap::const_iterator graph = m_material.graph.functions.find( path );
        bool hasOutput = false;
        ok = graph != m_material.graph.functions.end() ? false : Fail( "the material attributes of the engine function " + path );
        for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = graph != m_material.graph.functions.end() ? (*graph).second.nodes.begin() : m_material.graph.nodes.end();
              graph != m_material.graph.functions.end() && n != (*graph).second.nodes.end(); ++n )
        {
            const CORE::CDataNode* name = (*n).second.properties.FindChild( "OutputName" );
            const CORE::CString thisName = GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString( "Result" );
            if ( "FunctionOutput" != (*n).second.className || ( !outputName.IsNULLOrEmpty() && thisName != outputName ) )
                continue;
            SFrame inner = { &(*graph).second, node, &frame };
            CUnrealMaterialGraph::SLink outputLink;
            outputLink.node = (*n).first;
            ok = AttributeOf( inner, outputLink, attribute, out );
            hasOutput = true;
            break;
        }
        if ( !hasOutput && graph != m_material.graph.functions.end() )
            Fail( "the output " + outputName + " of the function " + path );
    }
    else
    if ( "StaticSwitchParameter" == c || "StaticSwitch" == c )
    {
        // the bundle of the chosen input of the compile time switch
        SValue condition;
        bool known = true;
        if ( "StaticSwitch" == c )
            known = Link( frame, *node, "Value", SValue::Scalar( BoolProperty( *node, "DefaultValue", false ) ? 1.0f : 0.0f ), condition );
        else
            StaticSwitchValue( frame, *node, condition );
        if ( known )
        {
            i = node->inputs.find( condition.v[ 0 ] > 0.5f ? "A" : "B" );
            if ( i == node->inputs.end() || !(*i).second.IsConnected() )
                Fail( "a static switch whose chosen input is not connected" );
            else
                ok = AttributeOf( frame, (*i).second, attribute, out );
        }
    }
    else
    if ( "FeatureLevelSwitch" == c )
    {
        i = node->inputs.find( "Inputs[3]" );
        if ( i == node->inputs.end() || !(*i).second.IsConnected() )
            i = node->inputs.find( "Default" );
        if ( i == node->inputs.end() || !(*i).second.IsConnected() )
            Fail( "a feature level switch whose input for SM5 and whose Default input are not connected" );
        else
            ok = AttributeOf( frame, (*i).second, attribute, out );
    }
    else
    if ( "MaterialAttributeLayers" == c )
        ok = LayerStackAttribute( frame, link.node, *node, attribute, out );
    else
        ok = Fail( "the material attributes of the expression " + c );
    --m_depth;
    if ( ok )
        out = ApplyMask( out, link );
    return ok;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialGraphEvaluator::ParameterKey( const SFrame& frame, const CORE::CString& name ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return name;
    for ( const SFrame* f = &frame; GUCEF_NULL != f; f = f->caller )
    {
        if ( 1 == f->kind )
            return CUnrealResolvedMaterial::ParameterKey( name, "LayerParameter", f->index );
        if ( 2 == f->kind )
            return CUnrealResolvedMaterial::ParameterKey( name, "BlendParameter", f->index );
    }
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::OutputLinkOf( const CUnrealMaterialGraph& function, const CORE::CString& path, CUnrealMaterialGraph::SLink& link )
{GUCEF_TRACE;

    Int32 found = -1;
    for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = function.nodes.begin(); n != function.nodes.end(); ++n )
        if ( "FunctionOutput" == (*n).second.className )
        {
            if ( found >= 0 )
                return Fail( "the layer or blend function " + ObjectName( path ) + " with several outputs (the engine output of a layer function is not verified)" );
            found = (*n).first;
        }
    if ( found < 0 )
        return Fail( "the layer or blend function " + ObjectName( path ) + " without an output" );
    link = CUnrealMaterialGraph::SLink();
    link.node = found;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::LayerStackAttribute( const SFrame& frame, Int32 exportIndex, const N& node, const CORE::CString& attribute, SValue& out )
{GUCEF_TRACE;

    // the walk of CUnrealMaterialLowering::LayerStackAttribute
    TStackMap::const_iterator known = m_stacks.find( &node );
    if ( known == m_stacks.end() )
    {
        // the stack of the instance chain, else the default stack of the expression
        CUnrealResolvedMaterial::SLayerStack stack = m_material.layerStack;
        if ( stack.IsEmpty() )
        {
            const CORE::CDataNode* defaults = node.properties.FindChild( "DefaultLayers" );
            if ( GUCEF_NULL == defaults || !CUnrealResolvedMaterial::ReadLayerStack( *defaults, stack ) )
                return Fail( "a material layer stack without layers (no instance of the chain sets one and the expression holds none)" );
        }
        known = m_stacks.insert( TStackMap::value_type( &node, stack ) ).first;
    }
    const CUnrealResolvedMaterial::SLayerStack& stack = (*known).second;
    GUCEF::vector< UInt32 > order;
    VisibleLayers( stack, order );
    if ( order.empty() )
        return Fail( "a material layer stack without layers (no instance of the chain sets one and the expression holds none)" );
    for ( size_t o=0; o<order.size(); ++o )
    {
        const CORE::CString& layer = stack.layers[ order[ o ] ];
        const CORE::CString* blend = o > 0 && order[ o ] - 1 < stack.blends.size() ? &stack.blends[ order[ o ] - 1 ] : GUCEF_NULL;
        if ( layer.IsNULLOrEmpty() || m_material.graph.functions.find( layer ) == m_material.graph.functions.end() )
            return Fail( "the layer " + CORE::UInt32ToString( order[ o ] ) + " of the material layer stack (" + ( layer.IsNULLOrEmpty() ? CORE::CString( "no function" ) : ObjectName( layer ) + " is not in the pack" ) + ")" );
        if ( o > 0 && ( GUCEF_NULL == blend || blend->IsNULLOrEmpty() || m_material.graph.functions.find( *blend ) == m_material.graph.functions.end() ) )
            return Fail( "the blend of layer " + CORE::UInt32ToString( order[ o ] ) + " of the material layer stack (" + ( GUCEF_NULL == blend || blend->IsNULLOrEmpty() ? CORE::CString( "no function" ) : ObjectName( *blend ) + " is not in the pack" ) + ")" );
    }
    (void) exportIndex;
    return StackAttribute( frame, node, stack, (UInt32) order.size() - 1, attribute, out );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::StackAttribute( const SFrame& frame, const N& node, const CUnrealResolvedMaterial::SLayerStack& stack, UInt32 level, const CORE::CString& attribute, SValue& out )
{GUCEF_TRACE;

    SStackKey key;
    key.stackNode = &node;
    key.call = frame.call;
    key.level = level;
    key.attribute = attribute;
    TStackCache::const_iterator cached = m_stackCache.find( key );
    if ( cached != m_stackCache.end() )
    {
        out = (*cached).second.value;
        if ( (*cached).second.isSet )
            m_attributeSet = true;
        return true;
    }
    GUCEF::vector< UInt32 > order;
    VisibleLayers( stack, order );
    const bool outerSet = m_attributeSet;
    m_attributeSet = false;
    SValue value;
    bool ok = false;
    if ( 0 == level )
        ok = LayerAttribute( frame, node, stack, order[ 0 ], 0, attribute, value );
    else
    {
        // the blend function of the layer over the stack below it: its bottom input is that stack, its top input the layer
        const CORE::CString& path = stack.blends[ order[ level ] - 1 ];
        const CUnrealMaterialGraph& function = m_material.graph.functions.find( path )->second;
        CUnrealMaterialGraph::SLink output;
        if ( OutputLinkOf( function, path, output ) )
        {
            SFrame inner = { &function, GUCEF_NULL, &frame, 2, (Int32) order[ level ] - 1, level, &stack, &node };
            ok = AttributeOf( inner, output, attribute, value );
        }
    }
    const bool isSet = m_attributeSet;
    m_attributeSet = outerSet || isSet;
    if ( ok )
    {
        out = value;
        SStackResult entry;
        entry.value = value;
        entry.isSet = isSet;
        m_stackCache[ key ] = entry;
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::LayerAttribute( const SFrame& frame, const N& node, const CUnrealResolvedMaterial::SLayerStack& stack, UInt32 layer, UInt32 level, const CORE::CString& attribute, SValue& out )
{GUCEF_TRACE;

    const CORE::CString& path = stack.layers[ layer ];
    const CUnrealMaterialGraph& function = m_material.graph.functions.find( path )->second;
    CUnrealMaterialGraph::SLink output;
    if ( !OutputLinkOf( function, path, output ) )
        return false;
    SFrame inner = { &function, GUCEF_NULL, &frame, 1, (Int32) layer, level, &stack, &node };

    return AttributeOf( inner, output, attribute, out );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::FunctionCall( const SFrame& frame, const N& node, Int32 outputIndex, SValue& out )
{GUCEF_TRACE;

    const CORE::CDataNode* function = node.properties.FindChild( "MaterialFunction" );
    const CORE::CString path = GUCEF_NULL != function ? function->GetAttributeValue( "path" ).AsString() : CORE::CString();

    // the name of the output the link takes
    CORE::CString outputName;
    const CORE::CDataNode* outputs = node.properties.FindChild( "FunctionOutputs" );
    if ( GUCEF_NULL != outputs && outputIndex >= 0 && (UInt32) outputIndex < outputs->GetNrOfDirectChildNodes() )
    {
        const CORE::CDataNode* output = outputs->GetChildAtIndex( (UInt32) outputIndex )->FindChild( "Output" );
        const CORE::CDataNode* name = GUCEF_NULL != output ? output->FindChild( "OutputName" ) : GUCEF_NULL;
        if ( GUCEF_NULL != name )
            outputName = name->GetValue().AsString();
    }

    CUnrealMaterialGraph::TFunctionMap::const_iterator graph = m_material.graph.functions.find( path );
    if ( graph == m_material.graph.functions.end() )
    {
        const Int32 dot = path.HasChar( '.', false );
        const CORE::CString name = dot >= 0 ? path.SubstrFromRange( (UInt32) dot + 1, path.Length() ) : path;
        return EngineFunction( frame, node, name, outputName, out );
    }

    // the function of the pack: its output of that name, evaluated with the inputs of this call
    const CUnrealMaterialGraph& functionGraph = (*graph).second;
    for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = functionGraph.nodes.begin(); n != functionGraph.nodes.end(); ++n )
    {
        if ( "FunctionOutput" != (*n).second.className )
            continue;
        const CORE::CDataNode* name = (*n).second.properties.FindChild( "OutputName" );
        const CORE::CString thisName = GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString( "Result" );
        if ( !outputName.IsNULLOrEmpty() && thisName != outputName )
            continue;
        SFrame inner = { &functionGraph, &node, &frame };
        return Node( inner, (*n).first, 0, out );
    }
    return Fail( "the output " + outputName + " of the function " + path );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::CallInput( const SFrame& frame, const N& call, const CORE::CString& inputName, const SValue& fallback, SValue& out )
{GUCEF_TRACE;

    for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = call.inputs.begin(); i != call.inputs.end(); ++i )
        if ( (*i).second.inputName.Equals( inputName, false ) )
        {
            if ( !(*i).second.IsConnected() )
                break;
            return LinkValue( frame, (*i).second, out );
        }
    out = fallback;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::CallInputLike( const SFrame& frame, const N& call, const CORE::CString& part, const SValue& fallback, SValue& out )
{GUCEF_TRACE;

    for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = call.inputs.begin(); i != call.inputs.end(); ++i )
        if ( (*i).second.inputName.Lowercase().HasSubstr( part ) >= 0 )
        {
            if ( !(*i).second.IsConnected() )
                break;
            return LinkValue( frame, (*i).second, out );
        }
    out = fallback;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::FunctionInput( const SFrame& frame, const N& node, SValue& out )
{GUCEF_TRACE;

    const CORE::CDataNode* nameNode = node.properties.FindChild( "InputName" );
    const CORE::CString name = GUCEF_NULL != nameNode ? nameNode->GetValue().AsString() : CORE::CString( "In" );

    // the value the call gives, in the frame of the caller
    if ( GUCEF_NULL != frame.call && GUCEF_NULL != frame.caller )
        for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = frame.call->inputs.begin(); i != frame.call->inputs.end(); ++i )
            if ( (*i).second.inputName == name && (*i).second.IsConnected() )
                return LinkValue( *frame.caller, (*i).second, out );

    // else the preview: its link, else the preview value
    CUnrealMaterialGraph::TLinkMap::const_iterator preview = node.inputs.find( "Preview" );
    if ( preview != node.inputs.end() && (*preview).second.IsConnected() )
        return LinkValue( frame, (*preview).second, out );
    const CORE::CDataNode* value = node.properties.FindChild( "PreviewValue" );
    Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    if ( GUCEF_NULL != value )
    {
        static const char* const xyzw[] = { "x", "y", "z", "w" };
        for ( UInt32 c=0; c<4; ++c )
            values[ c ] = value->GetAttributeValue( xyzw[ c ] ).AsFloat32( 0.0f );
    }
    const CORE::CDataNode* type = node.properties.FindChild( "InputType" );
    const CORE::CString inputType = GUCEF_NULL != type ? type->GetValue().AsString() : CORE::CString( "FunctionInput_Vector3" );
    UInt32 count = 3;
    if ( inputType.HasSubstr( "Scalar" ) >= 0 || inputType.HasSubstr( "StaticBool" ) >= 0 ) count = 1;
    else if ( inputType.HasSubstr( "Vector2" ) >= 0 ) count = 2;
    else if ( inputType.HasSubstr( "Vector4" ) >= 0 ) count = 4;
    else if ( inputType.HasSubstr( "Texture" ) >= 0 ) return Fail( "a texture input of a function without a texture" );
    out = SValue::Vector( values, count );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraphEvaluator::EngineFunction( const SFrame& frame, const N& call, const CORE::CString& function, const CORE::CString& output, SValue& out )
{GUCEF_TRACE;

    const SValue zero = SValue::Scalar( 0.0f );
    const SValue one = SValue::Scalar( 1.0f );
    SValue uv;
    if ( !TexCoord( 0, uv ) )
        return false;
    const Float32 centreValues[ 2 ] = { 0.5f, 0.5f };
    const SValue centre = SValue::Vector( centreValues, 2 );
    SValue a, b, t;

    if ( "RadialGradientExponential" == function )
    {
        SValue radius, density, invert;
        if ( !CallInput( frame, call, "UVs", uv, a ) || !CallInput( frame, call, "CenterPosition", centre, b ) ||
             !CallInput( frame, call, "Radius", SValue::Scalar( 0.5f ), radius ) || !CallInput( frame, call, "Density", SValue::Scalar( 2.33f ), density ) ||
             !CallInput( frame, call, "Invert Density", zero, invert ) )
            return false;
        const Float32 r = radius.Get( 0 ) > 1e-6f ? radius.Get( 0 ) : 1e-6f;
        const Float32 distance = Length( Binary( a, b, B_SUB ) ) / r;
        const Float32 gradient = (Float32) pow( (double) MATH::Clamp01< Float32 >( 1.0f - distance ), (double) density.Get( 0 ) );
        out = SValue::Scalar( invert.Get( 0 ) > 0.5f ? 1.0f - gradient : gradient );
        return true;
    }
    if ( "VectorToRadialValue" == function )
    {
        if ( !CallInput( frame, call, "Vector or UVs", uv, a ) )
            return false;
        const Float32 x = a.Get( 0 ) - 0.5f, y = ( a.count > 1 ? a.v[ 1 ] : a.Get( 0 ) ) - 0.5f;
        const Float32 angle = (Float32) atan2( (double) x, (double) y ) / ( 2.0f * MATH::CTMathConstants< Float32 >::Pi() ) + 0.5f;
        const Float32 distance = (Float32) sqrt( x * x + y * y ) * 2.0f;
        const CORE::CString lower = output.Lowercase();
        if ( lower.HasSubstr( "angle" ) >= 0 || lower.HasSubstr( "radial value" ) >= 0 )
            out = SValue::Scalar( angle );
        else
        if ( lower.HasSubstr( "distance" ) >= 0 || lower.HasSubstr( "length" ) >= 0 )
            out = SValue::Scalar( distance );
        else
        {
            const Float32 values[ 2 ] = { angle, distance };
            out = SValue::Vector( values, 2 );
        }
        return true;
    }
    if ( "VectorLength" == function )
    {
        if ( !CallInput( frame, call, "Vector", zero, a ) )
            return false;
        out = SValue::Scalar( Length( a ) );
        return true;
    }
    if ( "DitherTemporalAA" == function )
    {
        Approximate( "the temporal dither of the opacity is left out" );
        return CallInput( frame, call, "Alpha Threshold", SValue::Scalar( 0.5f ), out );
    }
    if ( "CheapContrast" == function )
    {
        SValue contrast;
        if ( !CallInput( frame, call, "In", zero, a ) || !CallInput( frame, call, "Contrast", zero, contrast ) )
            return false;
        const Float32 k = contrast.Get( 0 );
        out = a;
        for ( UInt32 i=0; i<a.count; ++i )
            out.v[ i ] = MATH::Clamp01< Float32 >( -k + a.v[ i ] * ( 1.0f + 2.0f * k ) );
        return true;
    }
    if ( "MakeFloat2" == function || "MakeFloat3" == function || "MakeFloat4" == function )
    {
        // the scalars X, Y, Z and W appended, 0 when not connected
        static const char* const names[] = { "X", "Y", "Z", "W" };
        const UInt32 count = "MakeFloat2" == function ? 2 : ( "MakeFloat3" == function ? 3 : 4 );
        Float32 values[ 4 ];
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( !CallInput( frame, call, names[ i ], zero, a ) )
                return false;
            values[ i ] = a.Get( 0 );
        }
        out = SValue::Vector( values, count );
        return true;
    }
    if ( "BreakOutFloat2Components" == function || "BreakOutFloat3Components" == function || "BreakOutFloat4Components" == function )
    {
        // the component R, G, B or A of the only input
        static const char* const names[] = { "R", "G", "B", "A" };
        const UInt32 count = "BreakOutFloat2Components" == function ? 2 : ( "BreakOutFloat3Components" == function ? 3 : 4 );
        if ( 1 != call.inputs.size() || !(*call.inputs.begin()).second.IsConnected() )
            return Fail( "the engine material function " + function + " without its input" );
        if ( !LinkValue( frame, (*call.inputs.begin()).second, a ) )
            return false;
        for ( UInt32 i=0; i<count; ++i )
            if ( output.Equals( names[ i ], false ) || ( output.IsNULLOrEmpty() && 0 == i ) )
            {
                out = SValue::Scalar( a.Get( i ) );
                return true;
            }
        return Fail( "the output " + output + " of the engine material function " + function );
    }
    if ( "FlattenNormal" == function )
    {
        // lerp( Normal, ( 0, 0, 1 ), Flatness ): Flatness 0 keeps the normal, 1 is the flat normal; no normalisation
        bool hasNormal = false, hasFlatness = false;
        for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = call.inputs.begin(); i != call.inputs.end(); ++i )
        {
            hasNormal = hasNormal || ( (*i).second.inputName.Equals( "Normal", false ) && (*i).second.IsConnected() );
            hasFlatness = hasFlatness || ( (*i).second.inputName.Equals( "Flatness", false ) && (*i).second.IsConnected() );
        }
        if ( !hasNormal || !hasFlatness )
            return Fail( "the engine function FlattenNormal without its inputs Normal and Flatness" );
        const Float32 flat[ 3 ] = { 0.0f, 0.0f, 1.0f };
        if ( !CallInput( frame, call, "Normal", zero, a ) || !CallInput( frame, call, "Flatness", zero, t ) )
            return false;
        out = MixValues( a, SValue::Vector( flat, 3 ), t );
        return true;
    }
    if ( "HueShift" == function )
    {
        SValue shift;
        // the colour is the input "Texture" of the engine function; a value outside the colours tells that no input has it
        const SValue none = SValue::Scalar( -1e30f );
        if ( !CallInput( frame, call, "Hue Shift Percentage", zero, shift ) || !CallInput( frame, call, "Texture", none, a ) )
            return false;
        if ( a.Get( 0 ) <= -1e30f && !CallInput( frame, call, "Color", none, a ) )
            return false;
        if ( a.Get( 0 ) <= -1e30f )
            return Fail( "the engine material function HueShift without a colour" );
        Float32 rgb[ 3 ] = { a.Get( 0 ), a.Get( 1 ), a.Get( 2 ) }, hsv[ 3 ];
        RgbToHsv( rgb, hsv );
        hsv[ 0 ] += shift.Get( 0 );
        HsvToRgb( hsv, rgb );
        out = SValue::Vector( rgb, 3 );
        return true;
    }
    if ( "SoftOpacity" == function )
    {
        Approximate( "the soft opacity keeps the opacity (no depth fade)" );
        return CallInput( frame, call, "Opacity", one, out );
    }
    if ( "DeriveHDRfromLDR" == function )
        return CallInput( frame, call, "LDR", zero, out );
    if ( "Fresnel_Function" == function )
    {
        Approximate( "the fresnel term is that of a surface facing the camera" );
        out = zero;
        return true;
    }
    if ( "Blend_LinearBurn" == function || "Blend_ColorBurn" == function )
    {
        if ( !CallInput( frame, call, "Base", zero, a ) || !CallInput( frame, call, "Blend", zero, b ) )
            return false;
        out.count = CountOf( a, b );
        for ( UInt32 i=0; i<out.count; ++i )
            out.v[ i ] = "Blend_LinearBurn" == function ? MATH::Clamp01< Float32 >( a.Get( i ) + b.Get( i ) - 1.0f ) : MATH::Clamp01< Float32 >( 1.0f - ( 1.0f - a.Get( i ) ) / ( b.Get( i ) > 1e-4f ? b.Get( i ) : 1e-4f ) );
        return true;
    }
    if ( "3ColorBlend" == function )
    {
        SValue third;
        if ( !CallInput( frame, call, "A", zero, a ) || !CallInput( frame, call, "B", zero, b ) || !CallInput( frame, call, "C", zero, third ) || !CallInput( frame, call, "Alpha", zero, t ) )
            return false;
        const Float32 alpha = t.Get( 0 );
        out = alpha < 0.5f ? MixValues( a, b, SValue::Scalar( alpha * 2.0f ) ) : MixValues( b, third, SValue::Scalar( alpha * 2.0f - 1.0f ) );
        return true;
    }
    if ( "Motion_4WayChaos" == function )
    {
        // four pans of a texture, averaged; at time 0 they all sample the coordinate
        SValue texture;
        if ( !CallInput( frame, call, "Texture", zero, texture ) || !CallInput( frame, call, "Coordinates", uv, a ) )
            return false;
        Approximate( "the chaos motion of a texture stands still" );
        return Sample( texture.texture, a, out );
    }
    if ( "FlipBook" == function )
    {
        // a frame of a sheet of rows x columns, left to right and top to bottom, picked by the phase 0..1
        SValue texture, phase, rows, columns;
        if ( !CallInputLike( frame, call, "texture", zero, texture ) || !CallInputLike( frame, call, "uv", uv, a ) ||
             !CallInputLike( frame, call, "phase", zero, phase ) || !CallInputLike( frame, call, "rows", SValue::Scalar( 8.0f ), rows ) ||
             !CallInputLike( frame, call, "columns", SValue::Scalar( 8.0f ), columns ) )
            return false;
        if ( texture.texture.IsNULLOrEmpty() )
            return Fail( "a flipbook without a texture" );
        const Int32 rowCount = rows.Get( 0 ) >= 1.0f ? (Int32) rows.Get( 0 ) : 1;
        const Int32 columnCount = columns.Get( 0 ) >= 1.0f ? (Int32) columns.Get( 0 ) : 1;
        const Int32 frames = rowCount * columnCount;
        const Float32 p = phase.Get( 0 ) - floorf( phase.Get( 0 ) );
        Int32 index = (Int32) floorf( p * (Float32) frames );
        index = index < 0 ? 0 : ( index >= frames ? frames - 1 : index );
        if ( frames > 1 )
            Approximate( "the flipbook function draws the frame of its phase at time 0" );
        const Float32 cu = a.Get( 0 );
        const Float32 cv = a.count > 1 ? a.v[ 1 ] : cu;
        const Float32 inFrame[ 2 ] = { ( (Float32) ( index % columnCount ) + ( cu - floorf( cu ) ) ) / (Float32) columnCount,
                                       ( (Float32) ( index / columnCount ) + ( cv - floorf( cv ) ) ) / (Float32) rowCount };
        SValue sample;
        if ( !Sample( texture.texture, SValue::Vector( inFrame, 2 ), sample ) )
            return false;
        const CORE::CString lower = output.Lowercase();
        static const char* const channels[] = { "r", "g", "b", "a" };
        for ( UInt32 i=0; i<4; ++i )
            if ( lower == channels[ i ] )
            {
                out = SValue::Scalar( sample.Get( i ) );
                return true;
            }
        out = sample;
        if ( "rgb" == lower && out.count > 3 )
            out.count = 3;
        return true;
    }
    if ( "CameraOffset" == function )
        return Fail( "the camera offset of the vertices" );
    return Fail( "the engine material function " + function );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
