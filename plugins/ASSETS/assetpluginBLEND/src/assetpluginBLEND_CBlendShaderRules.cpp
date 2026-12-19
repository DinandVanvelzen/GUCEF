/*
 *  assetpluginBLEND: The rules from shader nodes to the slots of a material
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

#include "assetpluginBLEND_CBlendShaderRules.h"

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

/** The sockets of the Principled BSDF of every generation, per slot: the generation before 4.0 and the one from 4.0 */
class CSocketNames
{
    public:

    CSocketNames( CBlendShaderResult::ESlot slot, const char* version1, const char* version2 ) : m_slot( slot ), m_version1( version1 ), m_version2( version2 ) {}

    CBlendShaderResult::ESlot GetSlot( void ) const { return m_slot; }
    const char* GetName( bool isVersion2 ) const { return isVersion2 ? m_version2 : m_version1; }

    private:

    CBlendShaderResult::ESlot m_slot;
    const char* m_version1;
    const char* m_version2;
};

static const CSocketNames SocketNames[] =
{
    CSocketNames( CBlendShaderResult::SLOT_BASECOLOR, "Base Color", "Base Color" ),
    CSocketNames( CBlendShaderResult::SLOT_ALPHA, "Alpha", "Alpha" ),
    CSocketNames( CBlendShaderResult::SLOT_METALLIC, "Metallic", "Metallic" ),
    CSocketNames( CBlendShaderResult::SLOT_ROUGHNESS, "Roughness", "Roughness" ),
    CSocketNames( CBlendShaderResult::SLOT_EMISSIONCOLOR, "Emission", "Emission Color" ),
    CSocketNames( CBlendShaderResult::SLOT_EMISSIONSTRENGTH, "Emission Strength", "Emission Strength" ),
    CSocketNames( CBlendShaderResult::SLOT_IOR, "IOR", "IOR" ),
    CSocketNames( CBlendShaderResult::SLOT_SPECULAR, "Specular", "Specular IOR Level" ),
    CSocketNames( CBlendShaderResult::SLOT_SPECULARTINT, GUCEF_NULL, "Specular Tint" ),
    CSocketNames( CBlendShaderResult::SLOT_TRANSMISSION, "Transmission", "Transmission Weight" ),
    CSocketNames( CBlendShaderResult::SLOT_COAT, "Clearcoat", "Coat Weight" ),
    CSocketNames( CBlendShaderResult::SLOT_COATROUGHNESS, "Clearcoat Roughness", "Coat Roughness" ),
    CSocketNames( CBlendShaderResult::SLOT_SHEEN, "Sheen", "Sheen Weight" ),
    CSocketNames( CBlendShaderResult::SLOT_SHEENROUGHNESS, GUCEF_NULL, "Sheen Roughness" ),
    CSocketNames( CBlendShaderResult::SLOT_SHEENTINT, "Sheen Tint", "Sheen Tint" ),
    CSocketNames( CBlendShaderResult::SLOT_ANISOTROPIC, "Anisotropic", "Anisotropic" ),
    CSocketNames( CBlendShaderResult::SLOT_ANISOTROPICROTATION, "Anisotropic Rotation", "Anisotropic Rotation" ),
    CSocketNames( CBlendShaderResult::SLOT_SUBSURFACE, "Subsurface", "Subsurface Weight" )
};

/** The slots a Principled BSDF fills from its sockets, in the order they are read */
static const CBlendShaderResult::ESlot PrincipledSlots[] =
{
    CBlendShaderResult::SLOT_BASECOLOR, CBlendShaderResult::SLOT_ALPHA, CBlendShaderResult::SLOT_METALLIC, CBlendShaderResult::SLOT_ROUGHNESS,
    CBlendShaderResult::SLOT_EMISSIONCOLOR, CBlendShaderResult::SLOT_EMISSIONSTRENGTH, CBlendShaderResult::SLOT_IOR, CBlendShaderResult::SLOT_SPECULAR,
    CBlendShaderResult::SLOT_SPECULARTINT, CBlendShaderResult::SLOT_TRANSMISSION, CBlendShaderResult::SLOT_COAT, CBlendShaderResult::SLOT_COATROUGHNESS,
    CBlendShaderResult::SLOT_SHEEN, CBlendShaderResult::SLOT_SHEENROUGHNESS, CBlendShaderResult::SLOT_SHEENTINT, CBlendShaderResult::SLOT_ANISOTROPIC,
    CBlendShaderResult::SLOT_ANISOTROPICROTATION, CBlendShaderResult::SLOT_SUBSURFACE
};

CBlendNodeValue
ConstantOf( Float32 value )
{
    CBlendNodeValue constant;
    constant.SetConstant( value );
    return constant;
}

CBlendNodeValue
ColourOf( Float32 r, Float32 g, Float32 b )
{
    CBlendNodeValue constant;
    const Float32 rgba[ 4 ] = { r, g, b, 1.0f };
    constant.SetConstant( rgba, 4 );
    return constant;
}

/** 1 - value, for a value that is a constant or the texels of an image */
CBlendNodeValue
OneMinus( const CBlendNodeValue& value )
{
    CBlendNodeValue result = value;
    if ( value.IsConstant() )
        result.SetConstant( 1.0f - value.GetConstant( 0 ) );
    else
    if ( value.IsImage() )
        result.SetScaleBias( -value.GetScale(), 1.0f - value.GetBias() );
    return result;
}

}

/*-------------------------------------------------------------------------*/

CBlendShaderRules::CBlendShaderRules( const CBlendNodeGraph& graph, const CBlendNodeEvaluator& evaluator )
    : m_graph( graph )
    , m_evaluator( evaluator )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CBlendShaderRules::GetSocketName( CBlendShaderResult::ESlot slot, bool isVersion2 )
{GUCEF_TRACE;

    for ( size_t i=0; i<sizeof( SocketNames ) / sizeof( SocketNames[ 0 ] ); ++i )
        if ( SocketNames[ i ].GetSlot() == slot )
            return SocketNames[ i ].GetName( isVersion2 );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBlendShaderRules::IsPrincipledVersion2( const CBlendStructView& node )
{GUCEF_TRACE;

    CBlendStructView socket;
    return CBlendNodeGraph::FindSocket( node, true, "Coat Weight", socket ) || CBlendNodeGraph::FindSocket( node, true, "Specular IOR Level", socket );
}

/*-------------------------------------------------------------------------*/

void
CBlendShaderRules::ReadInput( CBlendShaderResult& result, const CBlendStructView& node, const char* inputName, const CBlendNodeGraph::TViewVector& groups, CBlendShaderResult::ESlot slot ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == inputName )
        return;
    CBlendStructView socket;
    if ( !CBlendNodeGraph::FindSocket( node, true, inputName, socket ) )
        return;
    CBlendNodeValue value = m_evaluator.EvaluateSource( m_graph.TraceSocket( socket, groups ) );
    if ( value.IsUnsupported() )
    {
        const CORE::CString unsupportedNode = value.GetUnsupportedNode();
        result.AddUnsupported( unsupportedNode );
        // the value of the socket itself stands in for what the nodes make
        Float32 numbers[ 4 ] = { 0, 0, 0, 0 };
        const UInt32 count = CBlendNodeGraph::ReadSocketValue( socket, numbers );
        value = CBlendNodeValue();
        if ( count > 0 )
            value.SetConstant( numbers, count );
        result.AddApproximation( CORE::CString( inputName ) + " of " + node.GetString( "idname" ) + " is driven by " + unsupportedNode + ", a node that is not carried over: the value of the socket is used" );
    }
    if ( !value.GetApproximation().IsNULLOrEmpty() )
        result.AddApproximation( CORE::CString( inputName ) + ": " + value.GetApproximation() );
    if ( value.IsImage() && value.HasOtherCoordinates() )
        result.AddApproximation( CORE::CString( inputName ) + ": the image is read with coordinates that are not a UV map: the UV map is used" );
    result.SetSlot( slot, value );
}

/*-------------------------------------------------------------------------*/

void
CBlendShaderRules::ReadNormal( CBlendShaderResult& result, const CBlendStructView& node, const CBlendNodeGraph::TViewVector& groups ) const
{GUCEF_TRACE;

    const CBlendNodeGraph::CSource source = m_graph.Trace( node, "Normal", groups );
    if ( !source.IsLinked() )
        return;
    const CBlendStructView normalNode = source.GetNode();
    const CORE::CString type = normalNode.GetString( "idname" );
    if ( "ShaderNodeNormalMap" == type )
    {
        const CBlendStructView storage = normalNode.Deref( "storage" );
        result.SetNormalSpace( (Int32) storage.GetInt( "space", 0 ) );
        result.SetNormalUvMap( storage.GetString( "uv_map" ) );
        CBlendNodeValue color = m_evaluator.Evaluate( normalNode, "Color", source.GetGroups() );
        if ( color.IsUnsupported() )
        {
            result.AddUnsupported( color.GetUnsupportedNode() );
            color = CBlendNodeValue();
        }
        result.SetSlot( CBlendShaderResult::SLOT_NORMALMAP, color );
        const CBlendNodeValue strength = m_evaluator.Evaluate( normalNode, "Strength", source.GetGroups() );
        if ( strength.IsConstant() )
            result.SetSlot( CBlendShaderResult::SLOT_NORMALSTRENGTH, strength );
        else
        if ( !strength.IsNone() )
            result.AddApproximation( "the strength of the normal map is driven by a node: a strength of 1 is used" );
        return;
    }
    if ( "ShaderNodeBump" == type )
    {
        result.AddUnsupported( "ShaderNodeBump (a height map as a bump: there is no baker that turns heights into a normal map)" );
        return;
    }
    result.AddUnsupported( type );
}

/*-------------------------------------------------------------------------*/

void
CBlendShaderRules::ReadPrincipled( const CBlendNodeGraph::CSource& surface, CBlendShaderResult& result ) const
{GUCEF_TRACE;

    const CBlendStructView& node = surface.GetNode();
    const bool isVersion2 = IsPrincipledVersion2( node );
    for ( size_t s=0; s<sizeof( PrincipledSlots ) / sizeof( PrincipledSlots[ 0 ] ); ++s )
        ReadInput( result, node, GetSocketName( PrincipledSlots[ s ], isVersion2 ), surface.GetGroups(), PrincipledSlots[ s ] );
    ReadNormal( result, node, surface.GetGroups() );
}

/*-------------------------------------------------------------------------*/

void
CBlendShaderRules::ReadMix( const CBlendNodeGraph::CSource& surface, CBlendShaderResult& result ) const
{GUCEF_TRACE;

    const CBlendStructView& node = surface.GetNode();
    CBlendShaderResult first, second;
    Read( m_graph.Trace( node, "Shader", surface.GetGroups() ), first );
    Read( m_graph.Trace( node, "Shader_001", surface.GetGroups() ), second );
    CBlendNodeValue factor = m_evaluator.Evaluate( node, "Fac", surface.GetGroups() );
    if ( factor.IsUnsupported() )
    {
        result.AddUnsupported( factor.GetUnsupportedNode() );
        factor = ConstantOf( 0.5f );
    }

    CBlendShaderResult::ESlot slot;
    if ( first.IsTransparentOnly() != second.IsTransparentOnly() )
    {
        // a see-through shader mixed with a surface: the factor is how much of the surface shows
        result = first.IsTransparentOnly() ? second : first;
        CBlendNodeValue alpha = factor;
        if ( !first.IsTransparentOnly() )
            alpha = OneMinus( factor );
        if ( result.HasSlot( CBlendShaderResult::SLOT_ALPHA ) && result.GetSlot( CBlendShaderResult::SLOT_ALPHA ).IsConstant() && 1.0f != result.GetSlot( CBlendShaderResult::SLOT_ALPHA ).GetConstant( 0 ) && alpha.IsConstant() )
            alpha = ConstantOf( alpha.GetConstant( 0 ) * result.GetSlot( CBlendShaderResult::SLOT_ALPHA ).GetConstant( 0 ) );
        result.SetSlot( CBlendShaderResult::SLOT_ALPHA, alpha );
        result.SetTransparentOnly( false );
        return;
    }

    // two surfaces: constants mix, else the surface that has most of the weight is taken
    const bool isConstantFactor = factor.IsConstant();
    const Float32 f = isConstantFactor ? factor.GetConstant( 0 ) : 0.5f;
    result = f >= 0.5f ? second : first;
    result.SetTransparentOnly( first.IsTransparentOnly() && second.IsTransparentOnly() );
    bool isApproximate = !isConstantFactor;
    for ( UInt32 s=0; s<CBlendShaderResult::SLOT_COUNT; ++s )
    {
        slot = (CBlendShaderResult::ESlot) s;
        const CBlendNodeValue& a = first.GetSlot( slot );
        const CBlendNodeValue& b = second.GetSlot( slot );
        if ( a.IsConstant() && b.IsConstant() && isConstantFactor )
        {
            Float32 mixed[ 4 ] = { 0, 0, 0, 1 };
            const UInt32 count = a.GetConstantCount() > b.GetConstantCount() ? a.GetConstantCount() : b.GetConstantCount();
            for ( UInt32 i=0; i<count; ++i )
                mixed[ i ] = MATH::Lerp< Float32 >( a.GetConstant( i ), b.GetConstant( i ), f );
            CBlendNodeValue value;
            value.SetConstant( mixed, count );
            result.SetSlot( slot, value );
        }
        else
        if ( a.IsConstant() != b.IsConstant() || a.IsImage() || b.IsImage() )
            isApproximate = isApproximate || ( !a.IsNone() && !b.IsNone() );
    }
    for ( size_t u=0; u<first.GetUnsupported().size(); ++u )
        result.AddUnsupported( first.GetUnsupported()[ u ] );
    for ( size_t u=0; u<second.GetUnsupported().size(); ++u )
        result.AddUnsupported( second.GetUnsupported()[ u ] );
    for ( size_t u=0; u<first.GetApproximations().size(); ++u )
        result.AddApproximation( first.GetApproximations()[ u ] );
    for ( size_t u=0; u<second.GetApproximations().size(); ++u )
        result.AddApproximation( second.GetApproximations()[ u ] );
    if ( isApproximate )
        result.AddApproximation( "ShaderNodeMixShader of two surfaces with a factor that is not a constant, or with textures: the surface with most of the weight is taken" );
}

/*-------------------------------------------------------------------------*/

void
CBlendShaderRules::ReadLegacy( const CBlendNodeGraph::CSource& surface, CBlendShaderResult& result ) const
{GUCEF_TRACE;

    const CBlendStructView& node = surface.GetNode();
    const CORE::CString type = node.GetString( "idname" );
    const CBlendNodeGraph::TViewVector& groups = surface.GetGroups();

    if ( "ShaderNodeBsdfDiffuse" == type )
    {
        ReadInput( result, node, "Color", groups, CBlendShaderResult::SLOT_BASECOLOR );
        result.SetSlot( CBlendShaderResult::SLOT_METALLIC, ConstantOf( 0.0f ) );
        result.SetSlot( CBlendShaderResult::SLOT_ROUGHNESS, ConstantOf( 1.0f ) );
        ReadNormal( result, node, groups );
    }
    else
    if ( "ShaderNodeBsdfGlossy" == type || "ShaderNodeBsdfAnisotropic" == type )
    {
        ReadInput( result, node, "Color", groups, CBlendShaderResult::SLOT_BASECOLOR );
        result.SetSlot( CBlendShaderResult::SLOT_METALLIC, ConstantOf( 1.0f ) );
        ReadInput( result, node, "Roughness", groups, CBlendShaderResult::SLOT_ROUGHNESS );
        ReadNormal( result, node, groups );
    }
    else
    if ( "ShaderNodeEmission" == type )
    {
        result.SetSlot( CBlendShaderResult::SLOT_BASECOLOR, ColourOf( 0.0f, 0.0f, 0.0f ) );
        result.SetSlot( CBlendShaderResult::SLOT_METALLIC, ConstantOf( 0.0f ) );
        result.SetSlot( CBlendShaderResult::SLOT_ROUGHNESS, ConstantOf( 1.0f ) );
        ReadInput( result, node, "Color", groups, CBlendShaderResult::SLOT_EMISSIONCOLOR );
        ReadInput( result, node, "Strength", groups, CBlendShaderResult::SLOT_EMISSIONSTRENGTH );
    }
    else
    if ( "ShaderNodeBsdfTransparent" == type )
    {
        result.SetSlot( CBlendShaderResult::SLOT_ALPHA, ConstantOf( 0.0f ) );
        result.SetTransparentOnly( true );
    }
    else
    if ( "ShaderNodeBsdfGlass" == type )
    {
        ReadInput( result, node, "Color", groups, CBlendShaderResult::SLOT_BASECOLOR );
        ReadInput( result, node, "Roughness", groups, CBlendShaderResult::SLOT_ROUGHNESS );
        ReadInput( result, node, "IOR", groups, CBlendShaderResult::SLOT_IOR );
        result.SetSlot( CBlendShaderResult::SLOT_METALLIC, ConstantOf( 0.0f ) );
        result.SetSlot( CBlendShaderResult::SLOT_TRANSMISSION, ConstantOf( 1.0f ) );
        ReadNormal( result, node, groups );
    }
    else
    if ( "ShaderNodeEeveeSpecular" == type )
    {
        ReadInput( result, node, "Base Color", groups, CBlendShaderResult::SLOT_BASECOLOR );
        ReadInput( result, node, "Roughness", groups, CBlendShaderResult::SLOT_ROUGHNESS );
        ReadInput( result, node, "Emissive Color", groups, CBlendShaderResult::SLOT_EMISSIONCOLOR );
        result.SetSlot( CBlendShaderResult::SLOT_METALLIC, ConstantOf( 0.0f ) );
        CBlendShaderResult transparency;
        ReadInput( transparency, node, "Transparency", groups, CBlendShaderResult::SLOT_ALPHA );
        if ( transparency.HasSlot( CBlendShaderResult::SLOT_ALPHA ) )
            result.SetSlot( CBlendShaderResult::SLOT_ALPHA, OneMinus( transparency.GetSlot( CBlendShaderResult::SLOT_ALPHA ) ) );
        ReadNormal( result, node, groups );
    }
    else
    if ( "ShaderNodeAddShader" == type )
    {
        // light that two shaders add: the first one stands for both
        Read( m_graph.Trace( node, "Shader", groups ), result );
        result.AddApproximation( "ShaderNodeAddShader adds two shaders: the first one is taken" );
    }
    else
    {
        result.AddUnsupported( type );
        // the colour of a shader that has one, so the surface is not black
        CBlendStructView color;
        if ( CBlendNodeGraph::FindSocket( node, true, "Color", color ) )
            ReadInput( result, node, "Color", groups, CBlendShaderResult::SLOT_BASECOLOR );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendShaderRules::Read( const CBlendNodeGraph::CSource& surface, CBlendShaderResult& result ) const
{GUCEF_TRACE;

    if ( !surface.IsLinked() )
        return;
    const CORE::CString type = surface.GetNode().GetString( "idname" );
    result.SetShaderName( type );
    if ( "ShaderNodeBsdfPrincipled" == type )
        ReadPrincipled( surface, result );
    else
    if ( "ShaderNodeMixShader" == type )
        ReadMix( surface, result );
    else
        ReadLegacy( surface, result );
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
