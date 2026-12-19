/*
 *  assetpluginBLEND: The evaluation of the sockets of a node tree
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginBLEND_CBlendNodeEvaluator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The blend types of the mix nodes (the MA_RAMP numbers of Blender) that are carried over */
static const Int64 BlendMix = 0;
static const Int64 BlendMultiply = 2;

/** The operations of the math node that are carried over */
static const Int64 MathAdd = 0;
static const Int64 MathSubtract = 1;
static const Int64 MathMultiply = 2;
static const Int64 MathDivide = 3;

Int32
ChannelOfOutput( const CORE::CString& identifier )
{
    if ( identifier.IsNULLOrEmpty() )
        return -1;
    switch ( identifier.C_String()[ 0 ] )
    {
        case 'R': case 'X': return 0;
        case 'G': case 'Y': return 1;
        case 'B': case 'Z': return 2;
        default: return -1;
    }
}

/** The value of an image after the value is changed by 'scale' and 'bias': (texel * scale + bias) */
void
Fold( CBlendNodeValue& value, Float32 scale, Float32 bias )
{
    value.SetScaleBias( value.GetScale() * scale, value.GetBias() * scale + bias );
}

}

/*-------------------------------------------------------------------------*/

CBlendNodeEvaluator::CBlendNodeEvaluator( const CBlendNodeGraph& graph )
    : m_graph( graph )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendNodeEvaluator::Evaluate( const CBlendStructView& node, const CORE::CString& inputName, const CBlendNodeGraph::TViewVector& groups ) const
{GUCEF_TRACE;

    return EvaluateSource( m_graph.Trace( node, inputName, groups ) );
}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendNodeEvaluator::EvaluateSource( const CBlendNodeGraph::CSource& source ) const
{GUCEF_TRACE;

    CBlendNodeValue value;
    if ( !source.IsLinked() )
    {
        Float32 numbers[ 4 ] = { 0, 0, 0, 0 };
        const UInt32 count = CBlendNodeGraph::ReadSocketValue( source.GetInputSocket(), numbers );
        if ( count > 0 )
            value.SetConstant( numbers, count );
        return value;
    }

    const CORE::CString type = source.GetNode().GetString( "idname" );
    if ( "ShaderNodeTexImage" == type )
        return EvaluateImage( source );
    if ( "ShaderNodeSeparateColor" == type || "ShaderNodeSeparateRGB" == type || "ShaderNodeSeparateXYZ" == type )
        return EvaluateSeparate( source );
    if ( "ShaderNodeCombineColor" == type || "ShaderNodeCombineRGB" == type || "ShaderNodeCombineXYZ" == type )
        return EvaluateCombine( source );
    if ( "ShaderNodeMath" == type )
        return EvaluateMath( source );
    if ( "ShaderNodeInvert" == type )
        return EvaluateInvert( source );
    if ( "ShaderNodeMixRGB" == type || "ShaderNodeMix" == type )
        return EvaluateMix( source );
    if ( "ShaderNodeValue" == type || "ShaderNodeRGB" == type )
    {
        Float32 numbers[ 4 ] = { 0, 0, 0, 0 };
        const UInt32 count = CBlendNodeGraph::ReadSocketValue( source.GetOutputSocket(), numbers );
        if ( count > 0 )
            value.SetConstant( numbers, count );
        else
            value.SetUnsupported( type );
        return value;
    }
    value.SetUnsupported( type );
    return value;
}

/*-------------------------------------------------------------------------*/

void
CBlendNodeEvaluator::ReadCoordinates( const CBlendNodeGraph::CSource& source, CBlendNodeValue& value ) const
{GUCEF_TRACE;

    // the coordinates of an image: a UV map by default, through a mapping node
    CBlendNodeGraph::CSource coordinates = m_graph.Trace( source.GetNode(), "Vector", source.GetGroups() );
    if ( coordinates.IsLinked() && "ShaderNodeMapping" == coordinates.GetNode().GetString( "idname" ) )
    {
        value.SetMappingNode( coordinates.GetNode() );
        coordinates = m_graph.Trace( coordinates.GetNode(), "Vector", coordinates.GetGroups() );
    }
    if ( !coordinates.IsLinked() )
        return;
    const CORE::CString type = coordinates.GetNode().GetString( "idname" );
    if ( "ShaderNodeTexCoord" == type )
    {
        if ( "UV" != coordinates.GetOutputSocket().GetString( "identifier" ) )
            value.SetHasOtherCoordinates( true );
    }
    else
    if ( "ShaderNodeUVMap" == type )
        value.SetUvMapName( coordinates.GetNode().Deref( "storage" ).GetString( "uv_map" ) );
    else
        value.SetHasOtherCoordinates( true );
}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendNodeEvaluator::EvaluateImage( const CBlendNodeGraph::CSource& source ) const
{GUCEF_TRACE;

    CBlendNodeValue value;
    if ( !source.GetNode().Deref( "id" ).IsValid() )
    {
        value.SetUnsupported( "ShaderNodeTexImage without an image" );
        return value;
    }
    const bool isAlpha = "Alpha" == source.GetOutputSocket().GetString( "identifier" );
    value.SetImage( source.GetNode(), isAlpha ? 3 : -1 );
    ReadCoordinates( source, value );
    return value;
}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendNodeEvaluator::EvaluateSeparate( const CBlendNodeGraph::CSource& source ) const
{GUCEF_TRACE;

    CBlendNodeValue value;
    const CORE::CString type = source.GetNode().GetString( "idname" );
    if ( "ShaderNodeSeparateColor" == type && 0 != source.GetNode().GetInt( "custom1" ) )
    {
        value.SetUnsupported( "ShaderNodeSeparateColor in a mode other than RGB" );
        return value;
    }
    const Int32 channel = ChannelOfOutput( source.GetOutputSocket().GetString( "identifier" ) );
    const char* inputNames[ 3 ] = { "Color", "Image", "Vector" };
    CBlendNodeValue input;
    for ( UInt32 i=0; i<3 && input.IsNone(); ++i )
        input = Evaluate( source.GetNode(), inputNames[ i ], source.GetGroups() );
    if ( channel < 0 )
    {
        value.SetUnsupported( type );
        return value;
    }
    if ( input.IsConstant() )
    {
        value.SetConstant( input.GetConstant( (UInt32) channel ) );
        return value;
    }
    if ( input.IsImage() && -1 == input.GetImageChannel() )
    {
        input.SetImageChannel( channel );
        return input;
    }
    value.SetUnsupported( input.IsUnsupported() ? input.GetUnsupportedNode() : type );
    return value;
}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendNodeEvaluator::EvaluateCombine( const CBlendNodeGraph::CSource& source ) const
{GUCEF_TRACE;

    CBlendNodeValue value;
    const CORE::CString type = source.GetNode().GetString( "idname" );
    const char* const names[ 3 ][ 3 ] = { { "Red", "Green", "Blue" }, { "R", "G", "B" }, { "X", "Y", "Z" } };
    CBlendNodeValue parts[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        for ( UInt32 n=0; n<3 && parts[ c ].IsNone(); ++n )
            parts[ c ] = Evaluate( source.GetNode(), names[ n ][ c ], source.GetGroups() );

    if ( parts[ 0 ].IsConstant() && parts[ 1 ].IsConstant() && parts[ 2 ].IsConstant() )
    {
        const Float32 rgba[ 4 ] = { parts[ 0 ].GetConstant( 0 ), parts[ 1 ].GetConstant( 0 ), parts[ 2 ].GetConstant( 0 ), 1.0f };
        value.SetConstant( rgba, 4 );
        return value;
    }
    // the three channels of one image in their own places are the image
    bool isIdentity = parts[ 0 ].IsImage() && parts[ 1 ].IsImage() && parts[ 2 ].IsImage();
    for ( UInt32 c=0; c<3 && isIdentity; ++c )
        isIdentity = c == (UInt32) parts[ c ].GetImageChannel() && parts[ c ].IsIdentityScaleBias() &&
                     parts[ c ].GetImageNode().GetOffset() == parts[ 0 ].GetImageNode().GetOffset();
    if ( isIdentity )
    {
        parts[ 0 ].SetImageChannel( -1 );
        return parts[ 0 ];
    }
    value.SetUnsupported( type );
    return value;
}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendNodeEvaluator::EvaluateMath( const CBlendNodeGraph::CSource& source ) const
{GUCEF_TRACE;

    CBlendNodeValue value;
    const Int64 operation = source.GetNode().GetInt( "custom1" );
    CBlendNodeValue a = Evaluate( source.GetNode(), "Value", source.GetGroups() );
    CBlendNodeValue b = Evaluate( source.GetNode(), "Value_001", source.GetGroups() );
    const CORE::CString description = "ShaderNodeMath, operation " + CORE::Int64ToString( operation );
    if ( operation < MathAdd || operation > MathDivide || a.IsUnsupported() || b.IsUnsupported() )
    {
        value.SetUnsupported( a.IsUnsupported() ? a.GetUnsupportedNode() : ( b.IsUnsupported() ? b.GetUnsupportedNode() : description ) );
        return value;
    }
    if ( a.IsConstant() && b.IsConstant() )
    {
        const Float32 x = a.GetConstant( 0 ), y = b.GetConstant( 0 );
        Float32 result = 0.0f;
        switch ( operation )
        {
            case MathAdd: result = x + y; break;
            case MathSubtract: result = x - y; break;
            case MathMultiply: result = x * y; break;
            default: result = 0.0f != y ? x / y : 0.0f; break;
        }
        value.SetConstant( result );
        return value;
    }
    const bool isImageFirst = a.IsImage();
    CBlendNodeValue& image = isImageFirst ? a : b;
    const CBlendNodeValue& other = isImageFirst ? b : a;
    if ( !image.IsImage() || !other.IsConstant() )
    {
        value.SetUnsupported( description + " of two images" );
        return value;
    }
    const Float32 c = other.GetConstant( 0 );
    switch ( operation )
    {
        case MathAdd: Fold( image, 1.0f, c ); break;
        case MathSubtract:
            if ( isImageFirst )
                Fold( image, 1.0f, -c );
            else
                Fold( image, -1.0f, c );
            break;
        case MathMultiply: Fold( image, c, 0.0f ); break;
        default:
            if ( !isImageFirst || 0.0f == c )
            {
                value.SetUnsupported( description + " with the image as the divisor" );
                return value;
            }
            Fold( image, 1.0f / c, 0.0f );
            break;
    }
    return image;
}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendNodeEvaluator::EvaluateInvert( const CBlendNodeGraph::CSource& source ) const
{GUCEF_TRACE;

    CBlendNodeValue value;
    const CBlendNodeValue factor = Evaluate( source.GetNode(), "Fac", source.GetGroups() );
    CBlendNodeValue color = Evaluate( source.GetNode(), "Color", source.GetGroups() );
    if ( !factor.IsConstant() || color.IsUnsupported() || color.IsNone() )
    {
        value.SetUnsupported( color.IsUnsupported() ? color.GetUnsupportedNode() : CORE::CString( "ShaderNodeInvert with a factor that is not a constant" ) );
        return value;
    }
    const Float32 f = factor.GetConstant( 0 );
    if ( 0.0f == f )
        return color;
    if ( 1.0f != f && color.IsImage() )
    {
        value.SetUnsupported( "ShaderNodeInvert with a partial factor on an image" );
        return value;
    }
    if ( color.IsConstant() )
    {
        Float32 inverted[ 4 ] = { 0, 0, 0, 1 };
        for ( UInt32 i=0; i<color.GetConstantCount(); ++i )
            inverted[ i ] = MATH::Lerp< Float32 >( color.GetConstant( i ), 1.0f - color.GetConstant( i ), f );
        if ( 4 == color.GetConstantCount() )
            inverted[ 3 ] = color.GetConstant( 3 );
        value.SetConstant( inverted, color.GetConstantCount() );
        return value;
    }
    Fold( color, -1.0f, 1.0f );
    return color;
}

/*-------------------------------------------------------------------------*/

CBlendNodeValue
CBlendNodeEvaluator::EvaluateMix( const CBlendNodeGraph::CSource& source ) const
{GUCEF_TRACE;

    CBlendNodeValue value;
    const CBlendStructView& node = source.GetNode();
    const CORE::CString type = node.GetString( "idname" );
    CORE::CString factorName = "Fac", firstName = "Color1", secondName = "Color2";
    Int64 blendType = node.GetInt( "custom1" );
    if ( "ShaderNodeMix" == type )
    {
        const CBlendStructView storage = node.Deref( "storage" );
        const Int64 dataType = storage.GetInt( "data_type", 2 );
        blendType = storage.GetInt( "blend_type", 0 );
        factorName = 1 == dataType ? "Factor_Vector" : "Factor_Float";
        firstName = 0 == dataType ? "A_Float" : ( 1 == dataType ? "A_Vector" : "A_Color" );
        secondName = 0 == dataType ? "B_Float" : ( 1 == dataType ? "B_Vector" : "B_Color" );
    }
    const CBlendNodeValue factor = Evaluate( node, factorName, source.GetGroups() );
    CBlendNodeValue first = Evaluate( node, firstName, source.GetGroups() );
    CBlendNodeValue second = Evaluate( node, secondName, source.GetGroups() );
    if ( !factor.IsConstant() )
    {
        value.SetUnsupported( factor.IsUnsupported() ? factor.GetUnsupportedNode() : type + " with a factor that is not a constant" );
        return value;
    }
    if ( first.IsUnsupported() || second.IsUnsupported() )
    {
        value.SetUnsupported( first.IsUnsupported() ? first.GetUnsupportedNode() : second.GetUnsupportedNode() );
        return value;
    }
    const Float32 f = factor.GetConstant( 0 );

    if ( BlendMix == blendType )
    {
        if ( f <= 0.0f )
            return first;
        if ( f >= 1.0f )
            return second;
        if ( first.IsConstant() && second.IsConstant() )
        {
            Float32 mixed[ 4 ] = { 0, 0, 0, 1 };
            const UInt32 count = first.GetConstantCount() > second.GetConstantCount() ? first.GetConstantCount() : second.GetConstantCount();
            for ( UInt32 i=0; i<count; ++i )
                mixed[ i ] = MATH::Lerp< Float32 >( first.GetConstant( i ), second.GetConstant( i ), f );
            value.SetConstant( mixed, count );
            return value;
        }
        CBlendNodeValue taken = f >= 0.5f ? second : first;
        taken.SetApproximation( "a mix of an image and another input with the factor " + CORE::FloatToString( f ) + ": the " + ( f >= 0.5f ? "second" : "first" ) + " input is taken" );
        return taken;
    }
    if ( BlendMultiply == blendType && f >= 1.0f )
    {
        if ( first.IsConstant() && second.IsConstant() )
        {
            Float32 product[ 4 ] = { 1, 1, 1, 1 };
            const UInt32 count = first.GetConstantCount() > second.GetConstantCount() ? first.GetConstantCount() : second.GetConstantCount();
            for ( UInt32 i=0; i<count; ++i )
                product[ i ] = first.GetConstant( i ) * second.GetConstant( i );
            value.SetConstant( product, count );
            return value;
        }
        const bool isFirstImage = first.IsImage();
        CBlendNodeValue& image = isFirstImage ? first : second;
        const CBlendNodeValue& constant = isFirstImage ? second : first;
        if ( image.IsImage() && constant.IsConstant() )
        {
            if ( -1 == image.GetImageChannel() )
            {
                Float32 tint[ 4 ] = { constant.GetConstant( 0 ) * image.GetTint( 0 ), constant.GetConstant( 1 ) * image.GetTint( 1 ), constant.GetConstant( 2 ) * image.GetTint( 2 ), image.GetTint( 3 ) };
                image.SetTint( tint );
            }
            else
                Fold( image, constant.GetConstant( 0 ), 0.0f );
            return image;
        }
        if ( first.IsImage() && second.IsImage() )
        {
            value.SetUnsupported( type + " that multiplies two images" );
            return value;
        }
    }
    value.SetUnsupported( type + ", blend type " + CORE::Int64ToString( blendType ) );
    return value;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
