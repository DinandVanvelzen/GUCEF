/*
 *  assetpluginUNREAL: The landscape layer mode of the lowering of Unreal materials to the material graph IR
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#include "assetpluginUNREAL_CUnrealMaterialLowering.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H ? */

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

namespace {

typedef CUnrealMaterialGraph::SNode TNode;

/** The inputs of the material that the terrain layer has no output for: the name of the input of the material, and whether a link of the visibility mask alone is the holes of the terrain */
struct SDroppedInput
{
    const char* input;
    bool isHoleMask;
};

const SDroppedInput DroppedInputs[] = {
    { "EmissiveColor", false }, { "Specular", false }, { "Opacity", false }, { "OpacityMask", true }, { "SubsurfaceColor", false },
    { "WorldPositionOffset", false }, { "Anisotropy", false }, { "Tangent", false }, { "Refraction", false }, { "PixelDepthOffset", false },
    { "CustomizedUVs0", false }, { "CustomizedUVs1", false }, { "CustomizedUVs2", false }, { "CustomizedUVs3", false },
    { "CustomizedUVs4", false }, { "CustomizedUVs5", false }, { "CustomizedUVs6", false }, { "CustomizedUVs7", false },
    { GUCEF_NULL, false } };

/*-------------------------------------------------------------------------*/

Float32
FloatProperty( const TNode& node, const char* name, Float32 fallback )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    return GUCEF_NULL == child ? fallback : child->GetValue().AsFloat32( fallback );
}

/*-------------------------------------------------------------------------*/

CORE::CString
TextOfProperty( const TNode& node, const char* name, const char* fallback )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    return GUCEF_NULL == child ? CORE::CString( fallback ) : child->GetValue().AsString();
}

/*-------------------------------------------------------------------------*/

bool
NearlyEqual( Float32 a, Float32 b )
{GUCEF_TRACE;

    const Float32 scale = fabsf( a ) > fabsf( b ) ? fabsf( a ) : fabsf( b );
    return fabsf( a - b ) <= 1.0e-4f * ( scale > 1.0f ? scale : 1.0f );
}

/*-------------------------------------------------------------------------*/

/** The name of the layer at 'index' of the Layers of a layer blend node; empty when it has none */
CORE::CString
LayerNameAt( const TNode& node, UInt32 index )
{GUCEF_TRACE;

    const CORE::CDataNode* layers = node.properties.FindChild( "Layers" );
    if ( GUCEF_NULL == layers || index >= layers->GetNrOfDirectChildNodes() )
        return CORE::CString::Empty;
    const CORE::CDataNode* name = layers->GetChildAtIndex( index )->FindChild( "LayerName" );
    return GUCEF_NULL == name ? CORE::CString::Empty : name->GetValue().AsString();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::LandscapeExpression( Int32 frame, const CUnrealMaterialGraph::SNode& node, bool& handled )
{GUCEF_TRACE;

    handled = true;
    const CORE::CString& c = node.className;
    const CUnrealLandscapeMaterialReader::SLayerSurface& layer = *m_landscapeLayer;

    if ( "LandscapeLayerBlend" == c )
    {
        // the input of the layer: the layer that is lowered gets weight 1 and the others 0, so the blend is that input
        const CORE::CDataNode* layers = node.properties.FindChild( "Layers" );
        for ( UInt32 i=0; GUCEF_NULL != layers && i<layers->GetNrOfDirectChildNodes(); ++i )
        {
            if ( LayerNameAt( node, i ) != layer.layerName )
                continue;
            const CORE::CString input = "Layers[" + CORE::UInt32ToString( i ) + "].LayerInput";
            if ( IsConnected( node, input.C_String() ) )
                return Input( frame, node, input.C_String(), -1 );
            // an input that is not connected is the constant of the layer
            const CORE::CDataNode* constant = layers->GetChildAtIndex( i )->FindChild( "ConstLayerInput" );
            if ( GUCEF_NULL == constant )
                return Constant( 0.0f );
            const Float32 values[ 3 ] = { constant->GetAttributeValue( "x" ).AsFloat32( 0.0f ), constant->GetAttributeValue( "y" ).AsFloat32( 0.0f ),
                                          constant->GetAttributeValue( "z" ).AsFloat32( 0.0f ) };
            return Constant( values, 3 );
        }
        return Constant( 0.0f );
    }

    if ( "LandscapeLayerSample" == c || "LandscapeLayerWeight" == c || "LandscapeLayerSwitch" == c )
    {
        const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
        const bool isUsed = GUCEF_NULL != name && name->GetValue().AsString() == layer.layerName;
        if ( "LandscapeLayerSample" == c )
            return Constant( isUsed ? 1.0f : 0.0f );
        if ( "LandscapeLayerSwitch" == c )
        {
            const char* const input = isUsed ? "LayerUsed" : "LayerNotUsed";
            return IsConnected( node, input ) ? Input( frame, node, input, -1 ) : Constant( 0.0f );
        }
        // base + layer * weight
        Int32 base = IsConnected( node, "Base" ) ? Input( frame, node, "Base", -1 ) : -2;
        if ( -2 == base )
        {
            const CORE::CDataNode* constant = node.properties.FindChild( "ConstBase" );
            if ( GUCEF_NULL == constant )
                base = Constant( 0.0f );
            else
            {
                const Float32 values[ 3 ] = { constant->GetAttributeValue( "x" ).AsFloat32( 0.0f ), constant->GetAttributeValue( "y" ).AsFloat32( 0.0f ),
                                              constant->GetAttributeValue( "z" ).AsFloat32( 0.0f ) };
                base = Constant( values, 3 );
            }
        }
        if ( !isUsed || base < 0 )
            return base;
        const Int32 weighted = IsConnected( node, "Layer" ) ? Input( frame, node, "Layer", -1 ) : Constant( 0.0f );
        return Op( "add", base, weighted );
    }

    if ( "LandscapeVisibilityMask" == c )
        return Constant( 1.0f );        // the holes are cut by the hole pictures of the terrain

    if ( "LandscapeLayerCoords" == c )
    {
        const Float32 scale = FloatProperty( node, "MappingScale", 1.0f );
        const Float32 rotation = FloatProperty( node, "MappingRotation", 0.0f );
        const CORE::CString mapping = TextOfProperty( node, "MappingType", "TCMT_Auto" );
        const CORE::CString custom = TextOfProperty( node, "CustomUVType", "LCCT_None" );
        bool ok = true;
        if ( !( scale > 0.0f ) )
            ok = Unsupported( "LandscapeLayerCoords with a mapping scale that is not positive" );
        const Float32 pan[ 2 ] = { FloatProperty( node, "MappingPanU", 0.0f ), FloatProperty( node, "MappingPanV", 0.0f ) };
        if ( "TCMT_Auto" != mapping && "TCMT_XY" != mapping )
            ok = Unsupported( "LandscapeLayerCoords with the mapping " + mapping + " (the layer coordinates of the terrain lie in the plane of the landscape)" );
        if ( "LCCT_None" != custom )
            ok = Unsupported( "LandscapeLayerCoords with the customized coordinates " + custom );
        if ( !ok )
            return -1;

        CORE::CDataNode attributes;
        const Float32 repeats = 1.0f / scale;
        if ( NearlyEqual( repeats, layer.uvPerQuad[ 0 ] ) && NearlyEqual( repeats, layer.uvPerQuad[ 1 ] ) && NearlyEqual( rotation, layer.rotation ) )
        {
            // the coordinates the layer has: the repeats per quad and the rotation of the layer
            // (the offset of the layer holds the pan of the coordinates of the layer: only a difference is added)
            attributes.SetAttribute( "set", 0 );
            const Int32 coordinates = m_graph->AddNode( "texCoord", GUCEF::vector< Int32 >(), 2, &attributes );
            if ( NearlyEqual( pan[ 0 ], layer.pan[ 0 ] ) && NearlyEqual( pan[ 1 ], layer.pan[ 1 ] ) )
                return coordinates;
            const Float32 difference[ 2 ] = { pan[ 0 ] - layer.pan[ 0 ], pan[ 1 ] - layer.pan[ 1 ] };
            return Op( "add", coordinates, Constant( difference, 2 ) );
        }
        if ( 0.0f != rotation )
        {
            Unsupported( "LandscapeLayerCoords with a mapping rotation of " + CORE::FloatToString( rotation ) + " degrees that is not the rotation of the layer" );
            return -1;
        }
        // the position along the grid in metres, in quads of the landscape, scaled
        attributes.SetAttribute( "set", 1 );
        const Int32 position = m_graph->AddNode( "texCoord", GUCEF::vector< Int32 >(), 2, &attributes );
        const Float32 factors[ 2 ] = { m_graph->unitsPerMetre / m_quadSize[ 0 ] * repeats, m_graph->unitsPerMetre / m_quadSize[ 1 ] * repeats };
        const Int32 scaled = Op( "mul", position, Constant( factors, 2 ) );
        if ( 0.0f == pan[ 0 ] && 0.0f == pan[ 1 ] )
            return scaled;
        return Op( "add", scaled, Constant( pan, 2 ) );
    }

    handled = false;
    return -1;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnrealMaterialLowering::GetLandscapeDropped( void ) const
{GUCEF_TRACE;

    return m_landscapeDropped;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::LowerLandscapeLayer( MATERIAL::CMaterialGraph& graph, const CUnrealLandscapeMaterialReader::SLayerSurface& layer, const Float32 quadSize[ 2 ] )
{GUCEF_TRACE;

    Begin( graph );
    m_landscapeDropped.clear();
    m_landscapeLayer = &layer;
    m_quadSize[ 0 ] = quadSize[ 0 ] > 0.0f ? quadSize[ 0 ] : 1.0f;
    m_quadSize[ 1 ] = quadSize[ 1 ] > 0.0f ? quadSize[ 1 ] : 1.0f;
    LowerSettings();
    m_isPixelStage = true;

    LowerOutput( "BaseColor", "baseColor", 3, true );
    LowerOutput( "Metallic", "metallic", 1, true );
    LowerOutput( "Roughness", "roughness", 1, true );
    LowerOutput( "Normal", "normal", 3, false );
    LowerOutput( "AmbientOcclusion", "ambientOcclusion", 1, true );

    // the height of a layer of a height blend: the height input of the blend node that the layer is in
    if ( "HeightBlend" == layer.blendType && layer.heightConnected )
    {
        const TNode* blend = layer.blendNode >= 0 ? m_material.graph.FindNode( layer.blendNode ) : GUCEF_NULL;
        if ( GUCEF_NULL == blend )
            m_landscapeDropped.insert( "the height input of layer " + layer.layerName + " belongs to a layer blend inside a material function: the layer has no height" );
        else
        {
            const CORE::CString input = "Layers[" + CORE::UInt32ToString( layer.layerIndex ) + "].HeightInput";
            Int32 height = Input( 0, *blend, input.C_String(), -1 );
            if ( height >= 0 && 1 != WidthOf( height ) )
            {
                CORE::CDataNode attributes;
                attributes.SetAttribute( "mask", "x" );
                height = Op( "swizzle", height, NoOperand, NoOperand, NoOperand, &attributes );
            }
            if ( height >= 0 )
                graph.outputs[ "layerHeight" ] = height;
        }
    }

    // the inputs the terrain layer has no output for: named (the nodes the probe adds are rolled back)
    const CUnrealMaterialGraph& source = m_material.graph;
    CUnrealMaterialGraph::TLinkMap::const_iterator bundle = source.outputs.find( "MaterialAttributes" );
    const bool hasBundle = bundle != source.outputs.end() && (*bundle).second.IsConnected();
    for ( const SDroppedInput* dropped = DroppedInputs; GUCEF_NULL != dropped->input; ++dropped )
    {
        bool isGiven = false;
        CUnrealMaterialGraph::TLinkMap::const_iterator pin = source.outputs.find( dropped->input );
        if ( pin != source.outputs.end() && ( (*pin).second.IsConnected() || ( (*pin).second.useConstant && (*pin).second.constantCount > 0 ) ) )
        {
            const TNode* linked = (*pin).second.IsConnected() ? source.FindNode( (*pin).second.node ) : GUCEF_NULL;
            isGiven = !( dropped->isHoleMask && GUCEF_NULL != linked && "LandscapeVisibilityMask" == linked->className );
        }
        else
        if ( hasBundle )
        {
            const size_t nodeCount = m_graph->nodes.size();
            const CORE::CString::StringSet unsupported = m_unsupported;
            isGiven = -2 != MaterialInput( dropped->input );
            m_graph->nodes.resize( nodeCount );
            m_unsupported = unsupported;
            for ( TNodeCache::iterator n = m_cache.begin(); n != m_cache.end(); )
            {
                if ( (*n).second >= (Int32) nodeCount )
                    m_cache.erase( n++ );
                else
                    ++n;
            }
            for ( TStackCache::iterator n = m_stackCache.begin(); n != m_stackCache.end(); )
            {
                if ( (*n).second.node >= (Int32) nodeCount )
                    m_stackCache.erase( n++ );
                else
                    ++n;
            }
        }
        if ( isGiven )
            m_landscapeDropped.insert( CORE::CString( "the material input " ) + dropped->input + " (the terrain layer has no output for it)" );
    }

    const bool lowered = Finish( graph );
    m_landscapeLayer = GUCEF_NULL;
    return lowered;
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
