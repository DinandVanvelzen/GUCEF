/*
 *  gucefMATERIAL: the CPU evaluator of the material graph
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
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#include "gucefMATERIAL_CMaterialGraphIntrinsics.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHINTRINSICS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include "gucefMATERIAL_CMaterialGraphEvaluator.h"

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

typedef CMaterialGraphIntrinsics TIntrinsics;

namespace {

inline MATH::TFloat32Vector3D Vector3( const Float32* v ) { return MATH::TFloat32Vector3D( v[ 0 ], v[ 1 ], v[ 2 ] ); }
inline Float32 Dot3( const Float32* a, const Float32* b ) { return Vector3( a ).Dot( Vector3( b ) ); }

void
Normalise3( const Float32* in, Float32* out )
{
    const MATH::TFloat32Vector3D result = Vector3( in ).Normalized();
    out[ 0 ] = result.x; out[ 1 ] = result.y; out[ 2 ] = result.z;
}

void
Cross3( const Float32* a, const Float32* b, Float32* out )
{
    const MATH::TFloat32Vector3D result = Vector3( a ).Cross( Vector3( b ) );
    out[ 0 ] = result.x; out[ 1 ] = result.y; out[ 2 ] = result.z;
}

/** The inverse of the 3x3 matrix in the first three columns of the rows; the matrix itself when it is singular */
void
Invert3x3( const Float32 m[ 3 ][ 4 ], Float32 inv[ 3 ][ 3 ] )
{
    const Float32 a = m[ 0 ][ 0 ], b = m[ 0 ][ 1 ], c = m[ 0 ][ 2 ];
    const Float32 d = m[ 1 ][ 0 ], e = m[ 1 ][ 1 ], f = m[ 1 ][ 2 ];
    const Float32 g = m[ 2 ][ 0 ], h = m[ 2 ][ 1 ], i = m[ 2 ][ 2 ];
    const Float32 det = a * ( e * i - f * h ) - b * ( d * i - f * g ) + c * ( d * h - e * g );
    if ( fabsf( det ) < 1e-20f )
    {
        for ( UInt32 r=0; r<3; ++r )
            for ( UInt32 k=0; k<3; ++k )
                inv[ r ][ k ] = m[ r ][ k ];
        return;
    }
    const Float32 s = 1.0f / det;
    inv[ 0 ][ 0 ] = ( e * i - f * h ) * s; inv[ 0 ][ 1 ] = ( c * h - b * i ) * s; inv[ 0 ][ 2 ] = ( b * f - c * e ) * s;
    inv[ 1 ][ 0 ] = ( f * g - d * i ) * s; inv[ 1 ][ 1 ] = ( a * i - c * g ) * s; inv[ 1 ][ 2 ] = ( c * d - a * f ) * s;
    inv[ 2 ][ 0 ] = ( d * h - e * g ) * s; inv[ 2 ][ 1 ] = ( b * g - a * h ) * s; inv[ 2 ][ 2 ] = ( a * e - b * d ) * s;
}

inline Float32 Component( const Float32* v, UInt32 width, UInt32 c ) { return v[ 1 == width ? 0 : c ]; }

Int32
ParseSpace( const CORE::CString& name )
{
    if ( "linear" == name ) return (Int32) TIntrinsics::SPACE_LINEAR;
    if ( "hsv" == name ) return (Int32) TIntrinsics::SPACE_HSV;
    return (Int32) TIntrinsics::SPACE_RGB;
}

/** 0 tangent, 1 local, 2 world, 3 view, 4 camera, 5 instance */
Int32
ParseFrame( const CORE::CString& name )
{
    if ( "tangent" == name ) return 0;
    if ( "local" == name ) return 1;
    if ( "view" == name ) return 3;
    if ( "camera" == name ) return 4;
    if ( "instance" == name ) return 5;
    return 2;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphEvaluator::SContext::SContext( void )
    : hasWorldPositionNoOffsets( false )
    , hasObjectBoundsCenter( false )
    , objectRadius( 0.0f )
    , time( 0.0f )
    , gameTime( 0.0f )
    , gameDelta( 0.0f )
    , pixelDepth( 0.0f )
    , sceneDepth( 0.0f )
    , twoSidedSign( 1.0f )
    , perInstanceRandom( 0.0f )
    , perInstanceFade( 1.0f )
    , exposure( 1.0f )
    , particleRandom( 0.0f )
{GUCEF_TRACE;

    memset( uv, 0, sizeof( uv ) );
    vertexColour[ 0 ] = vertexColour[ 1 ] = vertexColour[ 2 ] = vertexColour[ 3 ] = 1.0f;
    memset( worldPosition, 0, sizeof( worldPosition ) );
    memset( worldPositionNoOffsets, 0, sizeof( worldPositionNoOffsets ) );
    memset( objectPosition, 0, sizeof( objectPosition ) );
    memset( objectBoundsCenter, 0, sizeof( objectBoundsCenter ) );
    memset( objectBounds, 0, sizeof( objectBounds ) );
    memset( objectOrientation, 0, sizeof( objectOrientation ) );
    objectOrientation[ 2 ] = 1.0f;
    memset( normal, 0, sizeof( normal ) );
    normal[ 2 ] = 1.0f;
    memset( pixelNormal, 0, sizeof( pixelNormal ) );
    memset( tangent, 0, sizeof( tangent ) );
    tangent[ 0 ] = 1.0f;
    memset( cameraPosition, 0, sizeof( cameraPosition ) );
    memset( screenPosition, 0, sizeof( screenPosition ) );
    memset( pixelPosition, 0, sizeof( pixelPosition ) );
    memset( sceneColour, 0, sizeof( sceneColour ) );
    viewSize[ 0 ] = viewSize[ 1 ] = 1.0f;
    memset( sunDirection, 0, sizeof( sunDirection ) );
    sunDirection[ 2 ] = 1.0f;
    sunIlluminance[ 0 ] = sunIlluminance[ 1 ] = sunIlluminance[ 2 ] = 1.0f;
    memset( lightVector, 0, sizeof( lightVector ) );
    lightVector[ 2 ] = 1.0f;
    memset( decalPosition, 0, sizeof( decalPosition ) );
    particleColour[ 0 ] = particleColour[ 1 ] = particleColour[ 2 ] = particleColour[ 3 ] = 1.0f;
    memset( dynamicParameters, 0, sizeof( dynamicParameters ) );
    memset( objectToWorld, 0, sizeof( objectToWorld ) );
    memset( worldToView, 0, sizeof( worldToView ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        objectToWorld[ i ][ i ] = 1.0f;
        worldToView[ i ][ i ] = 1.0f;
    }
}

/*-------------------------------------------------------------------------*/

CMaterialGraphEvaluator::CITextureSampler::~CITextureSampler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphEvaluator::CITextureSampler::GetSize( const CORE::CString& texture, UInt32 size[ 3 ] )
{GUCEF_TRACE;

    (void) texture;
    (void) size;
    return false;
}

/*-------------------------------------------------------------------------*/

CMaterialGraphEvaluator::CMaterialGraphEvaluator( const CMaterialGraph& graph, CITextureSampler& sampler )
    : m_customCode( graph )
    , m_graph( m_customCode.GetGraph() )
    , m_sampler( sampler )
    , m_nodes()
    , m_parameterValues()
    , m_parameterIndex()
    , m_collectionValues()
    , m_orders()
    , m_values()
    , m_problems()
    , m_context( GUCEF_NULL )
    , m_sourceContext()
    , m_identityAxes( graph.HasIdentityAxes() )
    , m_axesDeterminant( 1.0f )
{GUCEF_TRACE;

    const Float32* a = graph.sourceAxes;
    m_axesDeterminant = a[ 0 ] * ( a[ 4 ] * a[ 8 ] - a[ 5 ] * a[ 7 ] ) - a[ 1 ] * ( a[ 3 ] * a[ 8 ] - a[ 5 ] * a[ 6 ] ) + a[ 2 ] * ( a[ 3 ] * a[ 7 ] - a[ 4 ] * a[ 6 ] );
    m_axesDeterminant = m_axesDeterminant < 0.0f ? -1.0f : 1.0f;
    Compile();
}

/*-------------------------------------------------------------------------*/

CMaterialGraphEvaluator::~CMaterialGraphEvaluator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::Compile( void )
{GUCEF_TRACE;

    // the parameters and their defaults
    for ( const CORE::CDataNode* p = m_graph.parameters.GetFirstChild(); GUCEF_NULL != p; p = p->GetNext() )
    {
        const CORE::CString parameterName = p->GetAttributeValueOrChildValueByName( "name" ).AsString();
        const UInt32 width = m_graph.GetParameterWidth( parameterName );
        TFloatVector values( width > 0 ? width : 1, 0.0f );
        CORE::CDataNode::TVariantVector defaults;
        if ( p->GetValuesOfChildByName( "default", defaults ) )
            for ( size_t k=0; k<defaults.size() && k<values.size(); ++k )
                values[ k ] = defaults[ k ].AsFloat32( 0.0f );
        m_parameterIndex[ parameterName ] = (UInt32) m_parameterValues.size();
        m_parameterValues.push_back( values );
    }

    // the collection entries and their defaults
    UInt32 collectionIndex = 0;
    for ( const CORE::CDataNode* c = m_graph.collections.GetFirstChild(); GUCEF_NULL != c; c = c->GetNext(), ++collectionIndex )
    {
        const UInt32 width = m_graph.GetCollectionWidth( collectionIndex );
        TFloatVector values( width > 0 ? width : 1, 0.0f );
        CORE::CDataNode::TVariantVector defaults;
        if ( c->GetValuesOfChildByName( "default", defaults ) )
            for ( size_t k=0; k<defaults.size() && k<values.size(); ++k )
                values[ k ] = defaults[ k ].AsFloat32( 0.0f );
        m_collectionValues.push_back( values );
    }

    // the nodes with their attributes read once
    m_nodes.resize( m_graph.nodes.size() );
    for ( size_t n=0; n<m_graph.nodes.size(); ++n )
    {
        const CMaterialGraph::SNode& source = m_graph.nodes[ n ];
        SCompiled& node = m_nodes[ n ];
        node.op = CMaterialGraph::FindOp( source.op );
        node.in = source.in;
        node.width = source.width;
        memset( node.f, 0, sizeof( node.f ) );
        memset( node.i, 0, sizeof( node.i ) );
        memset( node.mask, 0, sizeof( node.mask ) );
        node.maskCount = 0;
        node.flag = false;
        const CORE::CDataNode& a = source.attributes;
        switch ( node.op )
        {
            case CMaterialGraph::OP_CONST :
            {
                CORE::CDataNode::TVariantVector values;
                a.GetValuesOfChildByName( "value", values );
                for ( size_t k=0; k<values.size() && k<4; ++k )
                    node.f[ k ] = values[ k ].AsFloat32( 0.0f );
                break;
            }
            case CMaterialGraph::OP_BOOL :
                node.f[ 0 ] = a.GetAttributeValueOrChildValueByName( "value" ).AsBool( false ) ? 1.0f : 0.0f;
                break;
            case CMaterialGraph::OP_PARAM :
            {
                node.text = a.GetAttributeValueOrChildValueByName( "name" ).AsString();
                GUCEF::map< CORE::CString, UInt32 >::const_iterator found = m_parameterIndex.find( node.text );
                node.i[ 0 ] = found != m_parameterIndex.end() ? (Int32) (*found).second : -1;
                break;
            }
            case CMaterialGraph::OP_TEXTUREOBJECT :
                node.text = a.GetAttributeValueOrChildValueByName( "texture" ).AsString();
                break;
            case CMaterialGraph::OP_COLLECTIONPARAM :
                node.i[ 0 ] = a.GetAttributeValueOrChildValueByName( "index" ).AsInt32( -1 );
                break;
            case CMaterialGraph::OP_TEXCOORD :
                node.i[ 0 ] = a.GetAttributeValueOrChildValueByName( "set" ).AsInt32( 0 );
                break;
            case CMaterialGraph::OP_TIME :
            {
                const CORE::CString kind = a.GetAttributeValueOrChildValueByName( "kind" ).AsString();
                node.i[ 0 ] = "game" == kind ? 1 : ( "period" == kind ? 2 : ( "delta" == kind ? 3 : 0 ) );
                node.f[ 0 ] = a.GetAttributeValueOrChildValueByName( "period" ).AsFloat32( 0.0f );
                break;
            }
            case CMaterialGraph::OP_WORLDPOSITION :
            {
                const CORE::CString kind = a.GetAttributeValueOrChildValueByName( "kind" ).AsString();
                node.i[ 0 ] = "noOffsets" == kind ? 1 : ( "cameraRelative" == kind ? 2 : 0 );
                break;
            }
            case CMaterialGraph::OP_OBJECTPOSITION :
                node.i[ 0 ] = "boundsCenter" == a.GetAttributeValueOrChildValueByName( "kind" ).AsString() ? 1 : 0;
                break;
            case CMaterialGraph::OP_SCREENPOSITION :
                node.i[ 0 ] = "pixel" == a.GetAttributeValueOrChildValueByName( "kind" ).AsString() ? 1 : 0;
                break;
            case CMaterialGraph::OP_SCENETEXTURE :
                node.i[ 0 ] = a.GetAttributeValueOrChildValueByName( "id" ).AsInt32( 0 );
                break;
            case CMaterialGraph::OP_DYNAMICPARAMETER :
                node.i[ 0 ] = a.GetAttributeValueOrChildValueByName( "group" ).AsInt32( 0 );
                break;
            case CMaterialGraph::OP_IF :
                node.f[ 0 ] = a.GetAttributeValueOrChildValueByName( "threshold" ).AsFloat32( 0.0f );
                break;
            case CMaterialGraph::OP_SWIZZLE :
            {
                const Int32 count = CMaterialGraph::ParseSwizzle( a.GetAttributeValueOrChildValueByName( "mask" ).AsString(), node.mask );
                node.maskCount = count > 0 ? (UInt32) count : 0;
                break;
            }
            case CMaterialGraph::OP_UNITYGRADIENTNOISE : case CMaterialGraph::OP_UNITYSIMPLENOISE :
                node.flag = "deterministic" == a.GetAttributeValueOrChildValueByName( "hash" ).AsString();
                break;
            case CMaterialGraph::OP_TRANSFORM :
                node.i[ 0 ] = ParseFrame( a.GetAttributeValueOrChildValueByName( "from" ).AsString() );
                node.i[ 1 ] = ParseFrame( a.GetAttributeValueOrChildValueByName( "to" ).AsString() );
                node.flag = "position" == a.GetAttributeValueOrChildValueByName( "kind" ).AsString();
                break;
            case CMaterialGraph::OP_SAMPLE2D : case CMaterialGraph::OP_SAMPLECUBE :
                break;
            case CMaterialGraph::OP_NOISE :
            {
                const CORE::CString function = a.GetAttributeValueOrChildValueByName( "function" ).AsString();
                Int32 f = (Int32) TIntrinsics::NOISE_GRADIENT;
                if ( "simplex" == function ) f = (Int32) TIntrinsics::NOISE_SIMPLEX;
                else if ( "perlinGradient" == function ) f = (Int32) TIntrinsics::NOISE_PERLINGRADIENT;
                else if ( "fastGradient" == function ) f = (Int32) TIntrinsics::NOISE_FASTGRADIENT;
                else if ( "value" == function ) f = (Int32) TIntrinsics::NOISE_VALUE;
                else if ( "voronoi" == function ) f = (Int32) TIntrinsics::NOISE_VORONOI;
                node.i[ 0 ] = f;
                node.i[ 1 ] = a.GetAttributeValueOrChildValueByName( "quality" ).AsInt32( 1 );
                node.i[ 2 ] = a.GetAttributeValueOrChildValueByName( "levels" ).AsInt32( 1 );
                node.flag = a.GetAttributeValueOrChildValueByName( "turbulence" ).AsBool( false );
                node.f[ 0 ] = a.GetAttributeValueOrChildValueByName( "scale" ).AsFloat32( 1.0f );
                node.f[ 1 ] = a.GetAttributeValueOrChildValueByName( "outputMin" ).AsFloat32( 0.0f );
                node.f[ 2 ] = a.GetAttributeValueOrChildValueByName( "outputMax" ).AsFloat32( 1.0f );
                node.f[ 3 ] = a.GetAttributeValueOrChildValueByName( "levelScale" ).AsFloat32( 2.0f );
                node.f[ 4 ] = a.GetAttributeValueOrChildValueByName( "tiling" ).AsBool( false ) ? 1.0f : 0.0f;
                node.f[ 5 ] = a.GetAttributeValueOrChildValueByName( "repeatSize" ).AsFloat32( 512.0f );
                break;
            }
            case CMaterialGraph::OP_POM :
            {
                node.i[ 0 ] = a.GetAttributeValueOrChildValueByName( "channel" ).AsInt32( 0 );
                const CORE::CString outputs = a.GetAttributeValueOrChildValueByName( "outputs" ).AsString();
                node.i[ 1 ] = "pixelDepthOffset" == outputs ? 1 : ( "shadow" == outputs ? 2 : 0 );
                break;
            }
            case CMaterialGraph::OP_COLOURSPACE :
                node.i[ 0 ] = ParseSpace( a.GetAttributeValueOrChildValueByName( "from" ).AsString() );
                node.i[ 1 ] = ParseSpace( a.GetAttributeValueOrChildValueByName( "to" ).AsString() );
                break;
            default :
                break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::SetParameter( const CORE::CString& parameterName, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, UInt32 >::const_iterator found = m_parameterIndex.find( parameterName );
    if ( found == m_parameterIndex.end() )
    {
        AddProblem( "the parameter '" + parameterName + "' is not in the graph" );
        return;
    }
    TFloatVector& target = m_parameterValues[ (*found).second ];
    if ( 1 == count && target.size() > 1 )
    {
        for ( size_t k=0; k<target.size(); ++k )
            target[ k ] = values[ 0 ];
        return;
    }
    if ( count != target.size() )
        AddProblem( "the parameter '" + parameterName + "' takes " + CORE::ToString( (UInt32) target.size() ) + " values and got " + CORE::ToString( count ) );
    for ( size_t k=0; k<target.size(); ++k )
        target[ k ] = k < count ? values[ k ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::SetCollectionValue( UInt32 collection, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( collection >= m_collectionValues.size() )
    {
        AddProblem( "the collection entry " + CORE::ToString( collection ) + " is not in the graph" );
        return;
    }
    TFloatVector& target = m_collectionValues[ collection ];
    for ( size_t k=0; k<target.size(); ++k )
        target[ k ] = k < count ? values[ k ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CMaterialGraphEvaluator::GetProblems( void ) const
{GUCEF_TRACE;

    return m_problems;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::AddProblem( const CORE::CString& problem )
{GUCEF_TRACE;

    m_problems.insert( problem );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::ToSource( const Float32* engine, Float32* source ) const
{GUCEF_TRACE;

    // A^T * v: the components are the dot products with the axes of the source, which are the columns of A
    const Float32* a = m_graph.sourceAxes;
    const Float32 e[ 3 ] = { engine[ 0 ], engine[ 1 ], engine[ 2 ] };
    for ( UInt32 k=0; k<3; ++k )
        source[ k ] = a[ k * 3 ] * e[ 0 ] + a[ k * 3 + 1 ] * e[ 1 ] + a[ k * 3 + 2 ] * e[ 2 ];
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::ToEngine( const Float32* source, Float32* engine ) const
{GUCEF_TRACE;

    // A * v: the sum of the components times the axes of the source
    const Float32* a = m_graph.sourceAxes;
    const Float32 s[ 3 ] = { source[ 0 ], source[ 1 ], source[ 2 ] };
    for ( UInt32 k=0; k<3; ++k )
        engine[ k ] = a[ k ] * s[ 0 ] + a[ 3 + k ] * s[ 1 ] + a[ 6 + k ] * s[ 2 ];
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::ConvertContextToSource( const SContext& engine, SContext& source ) const
{GUCEF_TRACE;

    source = engine;
    const Float32* a = m_graph.sourceAxes;

    ToSource( engine.worldPosition, source.worldPosition );
    ToSource( engine.worldPositionNoOffsets, source.worldPositionNoOffsets );
    ToSource( engine.objectPosition, source.objectPosition );
    ToSource( engine.objectBoundsCenter, source.objectBoundsCenter );
    ToSource( engine.cameraPosition, source.cameraPosition );
    ToSource( engine.decalPosition, source.decalPosition );
    ToSource( engine.objectOrientation, source.objectOrientation );
    ToSource( engine.normal, source.normal );
    ToSource( engine.pixelNormal, source.pixelNormal );
    ToSource( engine.tangent, source.tangent );
    ToSource( engine.sunDirection, source.sunDirection );
    ToSource( engine.lightVector, source.lightVector );

    // the bounds are extents: the absolute value of A^T
    for ( UInt32 k=0; k<3; ++k )
        source.objectBounds[ k ] = fabsf( a[ k * 3 ] ) * engine.objectBounds[ 0 ] + fabsf( a[ k * 3 + 1 ] ) * engine.objectBounds[ 1 ] + fabsf( a[ k * 3 + 2 ] ) * engine.objectBounds[ 2 ];

    // the object matrix maps the local axes of the object, which are the axes of the source too, to the world:
    // A^T * L * A for the linear part and A^T * t for the translation (kept in metres: the nodes scale it)
    for ( UInt32 r=0; r<3; ++r )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            Float32 sum = 0.0f;
            for ( UInt32 i=0; i<3; ++i )
                for ( UInt32 j=0; j<3; ++j )
                    sum += a[ r * 3 + i ] * engine.objectToWorld[ i ][ j ] * a[ c * 3 + j ];
            source.objectToWorld[ r ][ c ] = sum;
        }
    }
    const Float32 translation[ 3 ] = { engine.objectToWorld[ 0 ][ 3 ], engine.objectToWorld[ 1 ][ 3 ], engine.objectToWorld[ 2 ][ 3 ] };
    Float32 translationSource[ 3 ];
    ToSource( translation, translationSource );
    for ( UInt32 r=0; r<3; ++r )
        source.objectToWorld[ r ][ 3 ] = translationSource[ r ];

    // the view space keeps the axes of the engine: the matrix maps a world vector of the source to the view
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            source.worldToView[ r ][ c ] = engine.worldToView[ r ][ 0 ] * a[ c * 3 ] + engine.worldToView[ r ][ 1 ] * a[ c * 3 + 1 ] + engine.worldToView[ r ][ 2 ] * a[ c * 3 + 2 ];
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::GetTangentFrame( Float32 t[ 3 ], Float32 b[ 3 ], Float32 n[ 3 ] ) const
{GUCEF_TRACE;

    GetPixelNormal( n );
    Normalise3( m_context->tangent, t );
    Cross3( n, t, b );

    // the cross product of vectors of a mirrored basis points the other way: the bitangent is the same physical vector
    if ( m_axesDeterminant < 0.0f )
        for ( UInt32 k=0; k<3; ++k )
            b[ k ] = -b[ k ];
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::GetCameraVector( Float32 v[ 3 ] ) const
{GUCEF_TRACE;

    const Float32 d[ 3 ] = { m_context->cameraPosition[ 0 ] - m_context->worldPosition[ 0 ],
                             m_context->cameraPosition[ 1 ] - m_context->worldPosition[ 1 ],
                             m_context->cameraPosition[ 2 ] - m_context->worldPosition[ 2 ] };
    Normalise3( d, v );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::GetPixelNormal( Float32 n[ 3 ] ) const
{GUCEF_TRACE;

    const Float32* source = Dot3( m_context->pixelNormal, m_context->pixelNormal ) > 1e-12f ? m_context->pixelNormal : m_context->normal;
    Normalise3( source, n );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphEvaluator::Evaluate( const CORE::CString& output, const SContext& context, Float32 out[ 4 ], UInt32& width )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, Int32 >::const_iterator found = m_graph.outputs.find( output );
    if ( found == m_graph.outputs.end() || (*found).second < 0 || (size_t) (*found).second >= m_nodes.size() )
        return false;
    const Int32 root = (*found).second;

    GUCEF::map< CORE::CString, GUCEF::vector< Int32 > >::iterator cached = m_orders.find( output );
    if ( cached == m_orders.end() )
    {
        GUCEF::vector< Int32 > roots( 1, root );
        GUCEF::vector< Int32 > order;
        if ( !m_graph.GetEvaluationOrder( roots, order ) )
        {
            AddProblem( "the graph has a cycle" );
            return false;
        }
        cached = m_orders.insert( std::make_pair( output, order ) ).first;
    }

    if ( m_identityAxes )
        m_context = &context;
    else
    {
        ConvertContextToSource( context, m_sourceContext );
        m_context = &m_sourceContext;
    }
    if ( m_values.size() != m_nodes.size() )
        m_values.resize( m_nodes.size() );
    const GUCEF::vector< Int32 >& order = (*cached).second;
    for ( size_t o=0; o<order.size(); ++o )
        EvaluateNode( (UInt32) order[ o ] );

    const SValue& value = m_values[ root ];
    width = value.w;
    for ( UInt32 c=0; c<4; ++c )
        out[ c ] = c < value.w ? value.v[ c ] : 0.0f;

    // the outputs that are vectors of the source go back to the axes of the engine
    const bool offset = "worldPositionOffset" == output || "positionOS" == output;
    if ( offset && 1 == value.w )
    {
        // a scalar position output is the vector ( s, s, s ), as the vertex stage of the runtime broadcasts it
        out[ 1 ] = out[ 2 ] = out[ 0 ];
        width = 3;
    }
    if ( !m_identityAxes && ( offset || ( "normal" == output && !m_graph.tangentSpaceNormal ) ) )
    {
        if ( 1 == value.w )
            out[ 1 ] = out[ 2 ] = out[ 0 ];
        ToEngine( out, out );
        out[ 3 ] = 0.0f;
        width = 3;
    }
    if ( offset || "pixelDepthOffset" == output )
        for ( UInt32 c=0; c<width; ++c )
            out[ c ] /= m_graph.unitsPerMetre;
    m_context = GUCEF_NULL;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::EvaluateTransform( const SCompiled& node, SValue& r )
{GUCEF_TRACE;

    const SContext& ctx = *m_context;
    const Float32 upm = m_graph.unitsPerMetre;
    const SValue& input = m_values[ node.in[ 0 ] ];
    Float32 v[ 3 ] = { input.v[ 0 ], input.v[ 1 ], input.v[ 2 ] };
    const bool position = node.flag;
    const Int32 from = node.i[ 0 ], to = node.i[ 1 ];

    Float32 n[ 3 ], t[ 3 ], b[ 3 ];
    GetTangentFrame( t, b, n );

    // to world space
    Float32 w[ 3 ] = { v[ 0 ], v[ 1 ], v[ 2 ] };
    if ( 0 == from )
    {
        for ( UInt32 k=0; k<3; ++k )
            w[ k ] = t[ k ] * v[ 0 ] + b[ k ] * v[ 1 ] + n[ k ] * v[ 2 ];
    }
    else
    if ( 1 == from || 5 == from )
    {
        for ( UInt32 k=0; k<3; ++k )
            w[ k ] = ctx.objectToWorld[ k ][ 0 ] * v[ 0 ] + ctx.objectToWorld[ k ][ 1 ] * v[ 1 ] + ctx.objectToWorld[ k ][ 2 ] * v[ 2 ] + ( position ? ctx.objectToWorld[ k ][ 3 ] * upm : 0.0f );
    }
    else
    if ( 3 == from )
    {
        Float32 inv[ 3 ][ 3 ];
        Invert3x3( ctx.worldToView, inv );
        Float32 p[ 3 ];
        for ( UInt32 k=0; k<3; ++k )
            p[ k ] = v[ k ] - ( position ? ctx.worldToView[ k ][ 3 ] * upm : 0.0f );
        for ( UInt32 k=0; k<3; ++k )
            w[ k ] = inv[ k ][ 0 ] * p[ 0 ] + inv[ k ][ 1 ] * p[ 1 ] + inv[ k ][ 2 ] * p[ 2 ];
    }
    else
    if ( 4 == from && position )
    {
        for ( UInt32 k=0; k<3; ++k )
            w[ k ] = v[ k ] + ctx.cameraPosition[ k ] * upm;
    }

    // from world space
    Float32 o[ 3 ] = { w[ 0 ], w[ 1 ], w[ 2 ] };
    if ( 0 == to )
    {
        o[ 0 ] = Dot3( w, t ); o[ 1 ] = Dot3( w, b ); o[ 2 ] = Dot3( w, n );
    }
    else
    if ( 1 == to || 5 == to )
    {
        Float32 inv[ 3 ][ 3 ];
        Invert3x3( ctx.objectToWorld, inv );
        Float32 p[ 3 ];
        for ( UInt32 k=0; k<3; ++k )
            p[ k ] = w[ k ] - ( position ? ctx.objectToWorld[ k ][ 3 ] * upm : 0.0f );
        for ( UInt32 k=0; k<3; ++k )
            o[ k ] = inv[ k ][ 0 ] * p[ 0 ] + inv[ k ][ 1 ] * p[ 1 ] + inv[ k ][ 2 ] * p[ 2 ];
    }
    else
    if ( 3 == to )
    {
        for ( UInt32 k=0; k<3; ++k )
            o[ k ] = ctx.worldToView[ k ][ 0 ] * w[ 0 ] + ctx.worldToView[ k ][ 1 ] * w[ 1 ] + ctx.worldToView[ k ][ 2 ] * w[ 2 ] + ( position ? ctx.worldToView[ k ][ 3 ] * upm : 0.0f );
    }
    else
    if ( 4 == to && position )
    {
        for ( UInt32 k=0; k<3; ++k )
            o[ k ] = w[ k ] - ctx.cameraPosition[ k ] * upm;
    }
    r.v[ 0 ] = o[ 0 ]; r.v[ 1 ] = o[ 1 ]; r.v[ 2 ] = o[ 2 ];
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::EvaluatePom( const SCompiled& node, SValue& r )
{GUCEF_TRACE;

    const CORE::CString& texture = m_nodes[ node.in[ 0 ] ].text;
    const Int32 channel = node.i[ 0 ] < 0 ? 0 : ( node.i[ 0 ] > 3 ? 3 : node.i[ 0 ] );
    const Float32 uv0[ 2 ] = { m_values[ node.in[ 1 ] ].v[ 0 ], m_values[ node.in[ 1 ] ].v[ 1 ] };
    const Float32 heightRatio = m_values[ node.in[ 2 ] ].v[ 0 ];
    const Float32 minSteps = m_values[ node.in[ 3 ] ].v[ 0 ];
    const Float32 maxSteps = m_values[ node.in[ 4 ] ].v[ 0 ];
    const Float32 referencePlane = m_values[ node.in[ 5 ] ].v[ 0 ];

    // the output when nothing can be marched: the uv as it is, no depth offset, no shadow
    r.v[ 0 ] = uv0[ 0 ]; r.v[ 1 ] = uv0[ 1 ];
    if ( 0 == node.i[ 1 ] ) r.w = 2;
    else { r.v[ 0 ] = 0.0f; r.w = 1; }
    if ( 2 == node.i[ 1 ] ) r.v[ 0 ] = 1.0f;

    Float32 n[ 3 ], t[ 3 ], b[ 3 ], view[ 3 ];
    GetPixelNormal( n );
    const Float32 tn = Dot3( m_context->tangent, n );
    const Float32 tg[ 3 ] = { m_context->tangent[ 0 ] - n[ 0 ] * tn, m_context->tangent[ 1 ] - n[ 1 ] * tn, m_context->tangent[ 2 ] - n[ 2 ] * tn };
    Normalise3( tg, t );
    Cross3( n, t, b );
    if ( m_axesDeterminant < 0.0f )
        for ( UInt32 k=0; k<3; ++k )
            b[ k ] = -b[ k ];
    GetCameraVector( view );
    const Float32 vts[ 3 ] = { Dot3( view, t ), Dot3( view, b ), Dot3( view, n ) };
    if ( vts[ 2 ] <= 1e-4f )
        return;

    Int32 steps = (Int32) ( maxSteps + ( minSteps - maxSteps ) * MATH::Clamp01< Float32 >( vts[ 2 ] ) + 0.5f );
    if ( steps < 1 )
        steps = 1;
    const Float32 dir[ 2 ] = { -vts[ 0 ] / vts[ 2 ] * heightRatio, -vts[ 1 ] / vts[ 2 ] * heightRatio };
    const Float32 base = 1.0f - referencePlane;

    // the height of the surface at a uv: the channel of the texture
    Float32 sPrev = 0.0f, hPrev = 0.0f, sHit = 1.0f;
    bool hit = false;
    for ( Int32 i=0; i<=steps; ++i )
    {
        const Float32 s = (Float32) i / (Float32) steps;
        const Float32 uvw[ 3 ] = { uv0[ 0 ] + dir[ 0 ] * ( s - base ), uv0[ 1 ] + dir[ 1 ] * ( s - base ), 0.0f };
        Float32 rgba[ 4 ] = { 0, 0, 0, 0 };
        if ( !m_sampler.Sample( texture, uvw, 2, rgba ) )
        {
            AddProblem( "the texture '" + texture + "' cannot be sampled" );
            return;
        }
        const Float32 h = rgba[ channel ];
        if ( i > 0 && s >= 1.0f - h )
        {
            const Float32 dPrev = sPrev - ( 1.0f - hPrev );
            const Float32 dCur = s - ( 1.0f - h );
            const Float32 denominator = dPrev - dCur;
            const Float32 f = fabsf( denominator ) > 1e-8f ? dPrev / denominator : 1.0f;
            sHit = sPrev + ( s - sPrev ) * f;
            hit = true;
            break;
        }
        sPrev = s;
        hPrev = h;
    }
    if ( !hit )
        sHit = 1.0f;

    const Float32 uvHit[ 2 ] = { uv0[ 0 ] + dir[ 0 ] * ( sHit - base ), uv0[ 1 ] + dir[ 1 ] * ( sHit - base ) };
    if ( 0 == node.i[ 1 ] )
    {
        r.v[ 0 ] = uvHit[ 0 ]; r.v[ 1 ] = uvHit[ 1 ];
        return;
    }
    if ( 1 == node.i[ 1 ] )
    {
        r.v[ 0 ] = ( sHit - base ) * heightRatio / vts[ 2 ];
        return;
    }

    // shadow: march from the hit point towards the light; the surface above the ray occludes
    Float32 l[ 3 ];
    Normalise3( m_context->lightVector, l );
    const Float32 lts[ 3 ] = { Dot3( l, t ), Dot3( l, b ), Dot3( l, n ) };
    if ( lts[ 2 ] <= 1e-4f )
    {
        r.v[ 0 ] = 0.0f;
        return;
    }
    const Float32 hStart = 1.0f - sHit;
    Float32 occlusion = 0.0f;
    for ( Int32 j=1; j<=steps; ++j )
    {
        const Float32 f = (Float32) j / (Float32) steps;
        const Float32 rise = ( 1.0f - hStart ) * f;
        const Float32 uvw[ 3 ] = { uvHit[ 0 ] + lts[ 0 ] / lts[ 2 ] * heightRatio * rise, uvHit[ 1 ] + lts[ 1 ] / lts[ 2 ] * heightRatio * rise, 0.0f };
        Float32 rgba[ 4 ] = { 0, 0, 0, 0 };
        if ( !m_sampler.Sample( texture, uvw, 2, rgba ) )
        {
            AddProblem( "the texture '" + texture + "' cannot be sampled" );
            return;
        }
        const Float32 o = ( rgba[ channel ] - ( hStart + rise ) ) * ( 1.0f - f );
        if ( o > occlusion )
            occlusion = o;
    }
    r.v[ 0 ] = 1.0f - MATH::Clamp01< Float32 >( occlusion * 8.0f );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphEvaluator::EvaluateNode( UInt32 index )
{GUCEF_TRACE;

    const SCompiled& n = m_nodes[ index ];
    const SContext& ctx = *m_context;
    const Float32 upm = m_graph.unitsPerMetre;
    SValue& r = m_values[ index ];
    r.w = n.width;
    r.v[ 0 ] = r.v[ 1 ] = r.v[ 2 ] = r.v[ 3 ] = 0.0f;
    const UInt32 w = n.width;

    #define IN( k ) ( m_values[ n.in[ k ] ] )
    #define EACH( expression ) for ( UInt32 c=0; c<w; ++c ) { expression; }
    #define A( k ) Component( IN( k ).v, IN( k ).w, c )

    switch ( n.op )
    {
        case CMaterialGraph::OP_CONST : EACH( r.v[ c ] = n.f[ c ] ) break;
        case CMaterialGraph::OP_BOOL : r.v[ 0 ] = n.f[ 0 ]; break;
        case CMaterialGraph::OP_PARAM :
            if ( n.i[ 0 ] >= 0 )
                EACH( r.v[ c ] = c < m_parameterValues[ n.i[ 0 ] ].size() ? m_parameterValues[ n.i[ 0 ] ][ c ] : 0.0f )
            break;
        case CMaterialGraph::OP_TEXTUREOBJECT : break;
        case CMaterialGraph::OP_COLLECTIONPARAM :
            if ( n.i[ 0 ] >= 0 && (size_t) n.i[ 0 ] < m_collectionValues.size() )
                EACH( r.v[ c ] = c < m_collectionValues[ n.i[ 0 ] ].size() ? m_collectionValues[ n.i[ 0 ] ][ c ] : 0.0f )
            break;

        case CMaterialGraph::OP_TEXCOORD :
        {
            const Int32 set = n.i[ 0 ] < 0 ? 0 : ( n.i[ 0 ] > 7 ? 7 : n.i[ 0 ] );
            r.v[ 0 ] = ctx.uv[ set ][ 0 ]; r.v[ 1 ] = ctx.uv[ set ][ 1 ];
            break;
        }
        case CMaterialGraph::OP_VERTEXCOLOR : EACH( r.v[ c ] = ctx.vertexColour[ c ] ) break;
        case CMaterialGraph::OP_TIME :
            r.v[ 0 ] = 3 == n.i[ 0 ] ? ctx.gameDelta : ( 1 == n.i[ 0 ] ? ctx.gameTime : ctx.time );
            if ( 2 == n.i[ 0 ] && n.f[ 0 ] > 0.0f )
                r.v[ 0 ] = fmodf( ctx.time, n.f[ 0 ] );
            break;
        case CMaterialGraph::OP_WORLDPOSITION :
        {
            const Float32* p = 1 == n.i[ 0 ] && ctx.hasWorldPositionNoOffsets ? ctx.worldPositionNoOffsets : ctx.worldPosition;
            EACH( r.v[ c ] = ( p[ c ] - ( 2 == n.i[ 0 ] ? ctx.cameraPosition[ c ] : 0.0f ) ) * upm )
            break;
        }
        case CMaterialGraph::OP_OBJECTPOSITION :
        {
            const Float32* p = 1 == n.i[ 0 ] && ctx.hasObjectBoundsCenter ? ctx.objectBoundsCenter : ctx.objectPosition;
            EACH( r.v[ c ] = p[ c ] * upm )
            break;
        }
        case CMaterialGraph::OP_OBJECTBOUNDS : EACH( r.v[ c ] = ctx.objectBounds[ c ] * upm ) break;
        case CMaterialGraph::OP_OBJECTRADIUS : r.v[ 0 ] = ctx.objectRadius * upm; break;
        case CMaterialGraph::OP_OBJECTORIENTATION : EACH( r.v[ c ] = ctx.objectOrientation[ c ] ) break;
        case CMaterialGraph::OP_CAMERAPOSITION : EACH( r.v[ c ] = ctx.cameraPosition[ c ] * upm ) break;
        case CMaterialGraph::OP_CAMERAVECTOR : GetCameraVector( r.v ); break;
        case CMaterialGraph::OP_VERTEXNORMALWS : EACH( r.v[ c ] = ctx.normal[ c ] ) break;
        case CMaterialGraph::OP_VERTEXTANGENTWS : EACH( r.v[ c ] = ctx.tangent[ c ] ) break;
        case CMaterialGraph::OP_PIXELNORMALWS : GetPixelNormal( r.v ); break;
        case CMaterialGraph::OP_REFLECTIONVECTORWS :
        {
            Float32 nrm[ 3 ], view[ 3 ];
            GetPixelNormal( nrm );
            GetCameraVector( view );
            const Float32 d = 2.0f * Dot3( nrm, view );
            EACH( r.v[ c ] = d * nrm[ c ] - view[ c ] )
            break;
        }
        case CMaterialGraph::OP_SCREENPOSITION :
            r.v[ 0 ] = 1 == n.i[ 0 ] ? ctx.pixelPosition[ 0 ] : ctx.screenPosition[ 0 ];
            r.v[ 1 ] = 1 == n.i[ 0 ] ? ctx.pixelPosition[ 1 ] : ctx.screenPosition[ 1 ];
            break;
        case CMaterialGraph::OP_PIXELDEPTH : r.v[ 0 ] = ctx.pixelDepth * upm; break;
        case CMaterialGraph::OP_SCENEDEPTH :
        case CMaterialGraph::OP_SCENECOLOR :
        {
            const bool depth = CMaterialGraph::OP_SCENEDEPTH == n.op;
            Float32 rgba[ 4 ] = { 0, 0, 0, 0 };
            bool sampled = false;
            if ( !n.in.empty() )
            {
                const Float32 uvw[ 3 ] = { IN( 0 ).v[ 0 ], IN( 0 ).v[ 1 ], 0.0f };
                sampled = m_sampler.Sample( depth ? "scene:depth" : "scene:colour", uvw, 2, rgba );
            }
            if ( depth )
                r.v[ 0 ] = ( sampled ? rgba[ 0 ] : ctx.sceneDepth ) * upm;
            else
                EACH( r.v[ c ] = sampled ? rgba[ c ] : ctx.sceneColour[ c ] )
            break;
        }
        case CMaterialGraph::OP_SCENETEXTURE :
        {
            Float32 rgba[ 4 ] = { 0, 0, 0, 0 };
            const Float32 uvw[ 3 ] = { n.in.empty() ? ctx.screenPosition[ 0 ] : IN( 0 ).v[ 0 ], n.in.empty() ? ctx.screenPosition[ 1 ] : IN( 0 ).v[ 1 ], 0.0f };
            if ( !m_sampler.Sample( "scene:" + CORE::ToString( n.i[ 0 ] ), uvw, 2, rgba ) )
                AddProblem( "the scene texture " + CORE::ToString( n.i[ 0 ] ) + " is not available" );
            EACH( r.v[ c ] = rgba[ c ] )
            break;
        }
        case CMaterialGraph::OP_TWOSIDEDSIGN : r.v[ 0 ] = ctx.twoSidedSign; break;
        case CMaterialGraph::OP_PERINSTANCERANDOM : r.v[ 0 ] = ctx.perInstanceRandom; break;
        case CMaterialGraph::OP_PERINSTANCEFADE : r.v[ 0 ] = ctx.perInstanceFade; break;
        case CMaterialGraph::OP_VIEWSIZE : r.v[ 0 ] = ctx.viewSize[ 0 ]; r.v[ 1 ] = ctx.viewSize[ 1 ]; break;
        case CMaterialGraph::OP_EXPOSURE : r.v[ 0 ] = ctx.exposure; break;
        case CMaterialGraph::OP_SUNDIRECTION : EACH( r.v[ c ] = ctx.sunDirection[ c ] ) break;
        case CMaterialGraph::OP_SUNILLUMINANCE : EACH( r.v[ c ] = ctx.sunIlluminance[ c ] ) break;
        case CMaterialGraph::OP_LIGHTVECTOR : EACH( r.v[ c ] = ctx.lightVector[ c ] ) break;
        case CMaterialGraph::OP_DECALPOSITION : EACH( r.v[ c ] = ctx.decalPosition[ c ] * upm ) break;
        case CMaterialGraph::OP_PARTICLECOLOR : EACH( r.v[ c ] = ctx.particleColour[ c ] ) break;
        case CMaterialGraph::OP_PARTICLERANDOM : r.v[ 0 ] = ctx.particleRandom; break;
        case CMaterialGraph::OP_DYNAMICPARAMETER :
        {
            const Int32 group = n.i[ 0 ] < 0 ? 0 : ( n.i[ 0 ] > 3 ? 3 : n.i[ 0 ] );
            EACH( r.v[ c ] = ctx.dynamicParameters[ group ][ c ] )
            break;
        }

        case CMaterialGraph::OP_ADD : EACH( r.v[ c ] = A( 0 ) + A( 1 ) ) break;
        case CMaterialGraph::OP_SUB : EACH( r.v[ c ] = A( 0 ) - A( 1 ) ) break;
        case CMaterialGraph::OP_MUL : EACH( r.v[ c ] = A( 0 ) * A( 1 ) ) break;
        case CMaterialGraph::OP_DIV : EACH( r.v[ c ] = A( 0 ) / A( 1 ) ) break;
        case CMaterialGraph::OP_MIN : EACH( r.v[ c ] = A( 0 ) < A( 1 ) ? A( 0 ) : A( 1 ) ) break;
        case CMaterialGraph::OP_MAX : EACH( r.v[ c ] = A( 0 ) > A( 1 ) ? A( 0 ) : A( 1 ) ) break;
        case CMaterialGraph::OP_POW : EACH( r.v[ c ] = powf( A( 0 ) > 0.0f ? A( 0 ) : 0.0f, A( 1 ) ) ) break;
        case CMaterialGraph::OP_FMOD : EACH( r.v[ c ] = fmodf( A( 0 ), A( 1 ) ) ) break;
        case CMaterialGraph::OP_ATAN2 : EACH( r.v[ c ] = atan2f( A( 0 ), A( 1 ) ) ) break;
        case CMaterialGraph::OP_STEP : EACH( r.v[ c ] = A( 1 ) >= A( 0 ) ? 1.0f : 0.0f ) break;
        case CMaterialGraph::OP_ABS : EACH( r.v[ c ] = fabsf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_SIGN : EACH( r.v[ c ] = A( 0 ) > 0.0f ? 1.0f : ( A( 0 ) < 0.0f ? -1.0f : 0.0f ) ) break;
        case CMaterialGraph::OP_FLOOR : EACH( r.v[ c ] = floorf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_CEIL : EACH( r.v[ c ] = ceilf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_FRAC : EACH( r.v[ c ] = A( 0 ) - floorf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_ROUND : EACH( r.v[ c ] = floorf( A( 0 ) + 0.5f ) ) break;
        case CMaterialGraph::OP_SATURATE : EACH( r.v[ c ] = MATH::Clamp01< Float32 >( A( 0 ) ) ) break;
        case CMaterialGraph::OP_ONEMINUS : EACH( r.v[ c ] = 1.0f - A( 0 ) ) break;
        case CMaterialGraph::OP_NEGATE : EACH( r.v[ c ] = -A( 0 ) ) break;
        case CMaterialGraph::OP_SQRT : EACH( r.v[ c ] = sqrtf( A( 0 ) > 0.0f ? A( 0 ) : 0.0f ) ) break;
        case CMaterialGraph::OP_RSQRT : EACH( r.v[ c ] = 1.0f / sqrtf( A( 0 ) > 0.0f ? A( 0 ) : 0.0f ) ) break;
        case CMaterialGraph::OP_EXP : EACH( r.v[ c ] = expf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_EXP2 : EACH( r.v[ c ] = exp2f( A( 0 ) ) ) break;
        case CMaterialGraph::OP_LOG : EACH( r.v[ c ] = logf( A( 0 ) > 1.17549435e-38f ? A( 0 ) : 1.17549435e-38f ) ) break;
        case CMaterialGraph::OP_LOG2 : EACH( r.v[ c ] = log2f( A( 0 ) > 1.17549435e-38f ? A( 0 ) : 1.17549435e-38f ) ) break;
        case CMaterialGraph::OP_SIN : EACH( r.v[ c ] = sinf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_COS : EACH( r.v[ c ] = cosf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_TAN : EACH( r.v[ c ] = tanf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_ASIN : EACH( r.v[ c ] = asinf( A( 0 ) < -1.0f ? -1.0f : ( A( 0 ) > 1.0f ? 1.0f : A( 0 ) ) ) ) break;
        case CMaterialGraph::OP_ACOS : EACH( r.v[ c ] = acosf( A( 0 ) < -1.0f ? -1.0f : ( A( 0 ) > 1.0f ? 1.0f : A( 0 ) ) ) ) break;
        case CMaterialGraph::OP_ATAN : EACH( r.v[ c ] = atanf( A( 0 ) ) ) break;
        case CMaterialGraph::OP_DDX : AddProblem( "ddx has no neighbouring pixel on the CPU: the value is 0" ); break;
        case CMaterialGraph::OP_DDY : AddProblem( "ddy has no neighbouring pixel on the CPU: the value is 0" ); break;
        case CMaterialGraph::OP_CLAMP :
            EACH( const Float32 x = A( 0 ); const Float32 lo = A( 1 ); const Float32 hi = A( 2 );
                  const Float32 m = x > lo ? x : lo; r.v[ c ] = m < hi ? m : hi )
            break;
        case CMaterialGraph::OP_LERP : EACH( r.v[ c ] = A( 0 ) + ( A( 1 ) - A( 0 ) ) * A( 2 ) ) break;
        case CMaterialGraph::OP_SMOOTHSTEP :
            EACH( const Float32 e0 = A( 0 ); const Float32 e1 = A( 1 ); const Float32 x = A( 2 );
                  if ( e1 == e0 ) r.v[ c ] = x >= e0 ? 1.0f : 0.0f;
                  else { const Float32 t = MATH::Clamp01< Float32 >( ( x - e0 ) / ( e1 - e0 ) ); r.v[ c ] = t * t * ( 3.0f - 2.0f * t ); } )
            break;
        case CMaterialGraph::OP_REMAP :
            EACH( r.v[ c ] = A( 3 ) + ( A( 0 ) - A( 1 ) ) * ( A( 4 ) - A( 3 ) ) / ( A( 2 ) - A( 1 ) ) )
            break;
        case CMaterialGraph::OP_IF :
        {
            const Float32 a = IN( 0 ).v[ 0 ], b = IN( 1 ).v[ 0 ];
            const UInt32 branch = fabsf( a - b ) <= n.f[ 0 ] ? 3 : ( a > b ? 2 : 4 );
            EACH( r.v[ c ] = Component( IN( branch ).v, IN( branch ).w, c ) )
            break;
        }

        case CMaterialGraph::OP_DOT :
        {
            Float32 sum = 0.0f;
            for ( UInt32 c=0; c<IN( 0 ).w; ++c )
                sum += IN( 0 ).v[ c ] * IN( 1 ).v[ c ];
            r.v[ 0 ] = sum;
            break;
        }
        case CMaterialGraph::OP_CROSS : Cross3( IN( 0 ).v, IN( 1 ).v, r.v ); break;
        case CMaterialGraph::OP_LENGTH :
        {
            Float32 sum = 0.0f;
            for ( UInt32 c=0; c<IN( 0 ).w; ++c )
                sum += IN( 0 ).v[ c ] * IN( 0 ).v[ c ];
            r.v[ 0 ] = sqrtf( sum );
            break;
        }
        case CMaterialGraph::OP_DISTANCE :
        {
            Float32 sum = 0.0f;
            for ( UInt32 c=0; c<IN( 0 ).w; ++c )
                sum += ( IN( 0 ).v[ c ] - IN( 1 ).v[ c ] ) * ( IN( 0 ).v[ c ] - IN( 1 ).v[ c ] );
            r.v[ 0 ] = sqrtf( sum );
            break;
        }
        case CMaterialGraph::OP_NORMALIZE :
        {
            Float32 sum = 0.0f;
            for ( UInt32 c=0; c<w; ++c )
                sum += IN( 0 ).v[ c ] * IN( 0 ).v[ c ];
            const Float32 length = sqrtf( sum );
            EACH( r.v[ c ] = length > 0.0f ? IN( 0 ).v[ c ] / length : 0.0f )
            break;
        }
        case CMaterialGraph::OP_SWIZZLE :
            for ( UInt32 c=0; c<n.maskCount; ++c )
                r.v[ c ] = n.mask[ c ] < 4 ? IN( 0 ).v[ n.mask[ c ] ] : ( 4 == n.mask[ c ] ? 0.0f : 1.0f );
            break;
        case CMaterialGraph::OP_APPEND :
        {
            UInt32 at = 0;
            for ( size_t k=0; k<n.in.size(); ++k )
                for ( UInt32 c=0; c<IN( k ).w && at<4; ++c )
                    r.v[ at++ ] = IN( k ).v[ c ];
            break;
        }
        case CMaterialGraph::OP_TRANSFORM : EvaluateTransform( n, r ); break;
        case CMaterialGraph::OP_ROTATEABOUTAXIS :
        {
            Float32 axis[ 3 ];
            Normalise3( IN( 0 ).v, axis );
            TIntrinsics::RotateAboutAxis( axis, IN( 1 ).v[ 0 ], IN( 2 ).v, IN( 3 ).v, r.v );
            break;
        }

        case CMaterialGraph::OP_SAMPLE2D :
        case CMaterialGraph::OP_SAMPLECUBE :
        {
            const CORE::CString& texture = m_nodes[ n.in[ 0 ] ].text;
            const bool cube = CMaterialGraph::OP_SAMPLECUBE == n.op;
            const bool hasSlice = !cube && 3 == m_nodes[ n.in[ 1 ] ].width;
            Float32 uvw[ 3 ] = { IN( 1 ).v[ 0 ], IN( 1 ).v[ 1 ], cube || hasSlice ? IN( 1 ).v[ 2 ] : 0.0f };
            if ( hasSlice )
                uvw[ 2 ] = uvw[ 2 ] > 0.0f ? floorf( uvw[ 2 ] + 0.5f ) : 0.0f;
            Float32 rgba[ 4 ] = { 0, 0, 0, 0 };
            if ( !m_sampler.Sample( texture, uvw, cube || hasSlice ? 3 : 2, rgba ) )
                AddProblem( "the texture '" + texture + "' cannot be sampled" );
            EACH( r.v[ c ] = rgba[ c ] )
            break;
        }
        case CMaterialGraph::OP_TEXTURESIZE :
        {
            UInt32 size[ 3 ] = { 1, 1, 1 };
            const CORE::CString& texture = m_nodes[ n.in[ 0 ] ].text;
            if ( !m_sampler.GetSize( texture, size ) )
                AddProblem( "the size of the texture '" + texture + "' is not known: 1 x 1" );
            r.v[ 0 ] = (Float32) size[ 0 ]; r.v[ 1 ] = (Float32) size[ 1 ];
            break;
        }

        case CMaterialGraph::OP_NOISE :
        {
            TIntrinsics::SNoiseParameters p;
            p.function = (TIntrinsics::ENoiseFunction) n.i[ 0 ];
            p.quality = n.i[ 1 ] < 0 ? 0 : (UInt32) n.i[ 1 ];
            p.levels = n.i[ 2 ] < 1 ? 1 : (UInt32) n.i[ 2 ];
            p.turbulence = n.flag;
            p.scale = n.f[ 0 ]; p.outputMin = n.f[ 1 ]; p.outputMax = n.f[ 2 ]; p.levelScale = n.f[ 3 ];
            p.tiling = n.f[ 4 ] != 0.0f; p.repeatSize = n.f[ 5 ];
            r.v[ 0 ] = TIntrinsics::Noise( IN( 0 ).v, p );
            break;
        }
        case CMaterialGraph::OP_UNITYGRADIENTNOISE :
            r.v[ 0 ] = n.flag ? TIntrinsics::UnityGradientNoiseDeterministic( IN( 0 ).v[ 0 ], IN( 0 ).v[ 1 ], IN( 1 ).v[ 0 ] )
                              : TIntrinsics::UnityGradientNoise( IN( 0 ).v[ 0 ], IN( 0 ).v[ 1 ], IN( 1 ).v[ 0 ] );
            break;
        case CMaterialGraph::OP_UNITYSIMPLENOISE :
            r.v[ 0 ] = n.flag ? TIntrinsics::UnitySimpleNoiseDeterministic( IN( 0 ).v[ 0 ], IN( 0 ).v[ 1 ], IN( 1 ).v[ 0 ] )
                              : TIntrinsics::UnitySimpleNoise( IN( 0 ).v[ 0 ], IN( 0 ).v[ 1 ], IN( 1 ).v[ 0 ] );
            break;
        case CMaterialGraph::OP_UNITYVORONOI :
            TIntrinsics::UnityVoronoi( IN( 0 ).v[ 0 ], IN( 0 ).v[ 1 ], IN( 1 ).v[ 0 ], IN( 2 ).v[ 0 ], r.v[ 0 ], r.v[ 1 ] );
            break;
        case CMaterialGraph::OP_DITHER :
        {
            const Float32 threshold = TIntrinsics::DitherThreshold( IN( 1 ).v[ 0 ], IN( 1 ).v[ 1 ] );
            EACH( r.v[ c ] = IN( 0 ).v[ c ] - threshold )
            break;
        }
        case CMaterialGraph::OP_BLACKBODY : TIntrinsics::BlackBody( IN( 0 ).v[ 0 ], r.v ); break;
        case CMaterialGraph::OP_SPHEREMASK :
            r.v[ 0 ] = TIntrinsics::SphereMask( IN( 0 ).v, IN( 1 ).v, IN( 0 ).w, IN( 2 ).v[ 0 ], IN( 3 ).v[ 0 ] );
            break;
        case CMaterialGraph::OP_FRESNEL :
        {
            Float32 nrm[ 3 ], view[ 3 ];
            if ( n.in.size() > 2 )
                Normalise3( IN( 2 ).v, nrm );
            else
                GetPixelNormal( nrm );
            GetCameraVector( view );
            r.v[ 0 ] = TIntrinsics::Fresnel( IN( 0 ).v[ 0 ], IN( 1 ).v[ 0 ], nrm, view );
            break;
        }
        case CMaterialGraph::OP_DEPTHFADE :
        {
            const Float32 distance = IN( 1 ).v[ 0 ] > 1e-5f ? IN( 1 ).v[ 0 ] : 1e-5f;
            r.v[ 0 ] = MATH::Clamp01< Float32 >( ( ctx.sceneDepth - ctx.pixelDepth ) * upm / distance ) * IN( 0 ).v[ 0 ];
            break;
        }
        case CMaterialGraph::OP_POM : EvaluatePom( n, r ); break;
        case CMaterialGraph::OP_CUSTOM :
            AddProblem( "a 'custom' node cannot be run, the value is 0: " + m_customCode.GetProblem() );
            break;
        case CMaterialGraph::OP_HUESHIFT : TIntrinsics::HueShift( IN( 0 ).v, IN( 1 ).v[ 0 ], r.v ); break;
        case CMaterialGraph::OP_COLOURSPACE :
            TIntrinsics::ConvertColourSpace( IN( 0 ).v, (TIntrinsics::EColourSpace) n.i[ 0 ], (TIntrinsics::EColourSpace) n.i[ 1 ], r.v );
            break;
        case CMaterialGraph::OP_SPEEDTREEWIND :
        {
            Float32 blocks[ TIntrinsics::MaxTreeWindBlocks ][ 4 ];
            memset( blocks, 0, sizeof( blocks ) );
            for ( size_t k=4; k<n.in.size() && k<4 + (size_t) TIntrinsics::MaxTreeWindBlocks; ++k )
                for ( UInt32 c=0; c<4; ++c )
                    blocks[ k - 4 ][ c ] = IN( k ).v[ c ];
            TIntrinsics::TreeWind( IN( 0 ).v, IN( 1 ).v, IN( 2 ).v, IN( 3 ).v[ 0 ], blocks, r.v );
            break;
        }
        default :
            AddProblem( "the op '" + CORE::CString( CMaterialGraph::GetOpName( n.op ) ) + "' is not known: the value is 0" );
            break;
    }

    #undef A
    #undef EACH
    #undef IN
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
