/*
 *  assetpluginUNREAL: Reads the layer surfaces of a landscape material: textures, tints and tiling per layer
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#include "assetpluginUNREAL_CUnrealLandscapeMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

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
typedef CUnrealMaterialGraph::SLink TLink;

const UInt32 MaxDepth = 32;                 /**< expressions between a layer input and its texture */
const UInt32 MaxSteps = 4096;               /**< expressions visited in one walk: the guard against loops through functions and reroutes */
const Float32 UnknownTiling = 0.125f;       /**< repeats per quad for coordinates that are not understood */
const Float32 CentimetresPerQuad = 100.0f;

struct SFrame
{
    const CUnrealMaterialGraph* graph;
    const TNode* call;                      /**< the function call that entered 'graph', NULL for the material */
    const SFrame* caller;
};

struct SCoords
{
    Float32 u;
    Float32 v;
    Float32 rotation;
    Float32 pan[ 2 ];                   /**< MappingPanU, MappingPanV of the layer coordinates, scaled by the multiplications after them: an offset in texture coordinate units that the graph evaluator does not apply */
    Float32 addPan[ 2 ];                /**< constants that the graph adds to the coordinates, scaled by the multiplications after them: the graph evaluator applies these */

    SCoords( void ) : u( 1.0f ), v( 1.0f ), rotation( 0.0f ) { pan[ 0 ] = pan[ 1 ] = 0.0f; addPan[ 0 ] = addPan[ 1 ] = 0.0f; }
};

/** What the walk from a layer input to its texture found */
struct SFound
{
    bool texture;                           /**< a texture sample was reached */
    CORE::CString path;
    UInt32 mask;
    Float32 tint[ 3 ];
    bool hasConstant;                       /**< the walk ended in a constant or a parameter instead of a texture */
    Float32 constant;
    SCoords coords;

    SFound( void ) : texture( false ), path(), mask( 0 ), hasConstant( false ), constant( 0.0f ), coords()
    {
        tint[ 0 ] = tint[ 1 ] = tint[ 2 ] = 1.0f;
    }
};

class CWalker
{
    public:

    CWalker( const CUnrealResolvedMaterial& material, CORE::CString::StringVector& notes )
        : m_material( material ), m_notes( notes ), m_steps( 0 )
    {
    }

    /** Starts a new walk: the step budget counts per walk */
    void Reset( void ) { m_steps = 0; }

    /** The blend node that feeds the attribute of the material: through MakeMaterialAttributes and the pass through expressions */
    const TNode* FindBlend( const CORE::CString& attribute, const SFrame& root )
    {GUCEF_TRACE;

        CUnrealMaterialGraph::TLinkMap::const_iterator i = m_material.graph.outputs.find( attribute );
        if ( i == m_material.graph.outputs.end() || !(*i).second.IsConnected() )
            i = m_material.graph.outputs.find( "MaterialAttributes" );
        if ( i == m_material.graph.outputs.end() || !(*i).second.IsConnected() )
            return GUCEF_NULL;
        m_steps = 0;
        return BlendOf( root, (*i).second, attribute, 0 );
    }

    /** From the link of a layer input to the texture, the tint and the tiling */
    bool Walk( const SFrame& frame, const TLink& link, const CORE::CString& attribute, SFound& found, UInt32 depth )
    {GUCEF_TRACE;

        if ( !link.IsConnected() || depth > MaxDepth || ++m_steps > MaxSteps )
            return false;
        const TNode* node = frame.graph->FindNode( link.node );
        if ( GUCEF_NULL == node )
            return false;
        if ( link.masked && 0 == found.mask )
            found.mask = MaskOf( link );
        const CORE::CString& c = node->className;

        if ( c.HasSubstr( "TextureSample" ) == 0 )
        {
            found.path = TextureOf( *node );
            if ( found.path.IsNULLOrEmpty() )
                return false;
            found.texture = true;
            const CUnrealMaterialGraph::TLinkMap::const_iterator coordinates = node->inputs.find( "Coordinates" );
            if ( coordinates != node->inputs.end() && (*coordinates).second.IsConnected() )
                Coordinates( frame, (*coordinates).second, found.coords, 0 );
            return true;
        }
        if ( "Multiply" == c )
        {
            const TLink* a = Input( *node, "A" );
            const TLink* b = Input( *node, "B" );
            Float32 value[ 4 ]; UInt32 count = 0;
            if ( GUCEF_NULL != a && GUCEF_NULL == b && node->properties.FindChild( "ConstB" ) != GUCEF_NULL )
            {
                // the unconnected side is a constant of the expression
                value[ 0 ] = node->properties.FindChild( "ConstB" )->GetValue().AsFloat32( 1.0f );
                ApplyTint( attribute, value, 1, found );
                return Walk( frame, *a, attribute, found, depth + 1 );
            }
            if ( GUCEF_NULL != b && GUCEF_NULL == a && node->properties.FindChild( "ConstA" ) != GUCEF_NULL )
            {
                value[ 0 ] = node->properties.FindChild( "ConstA" )->GetValue().AsFloat32( 1.0f );
                ApplyTint( attribute, value, 1, found );
                return Walk( frame, *b, attribute, found, depth + 1 );
            }
            if ( GUCEF_NULL == a || GUCEF_NULL == b )
                return false;
            if ( Constant( frame, *a, value, count ) )
            {
                ApplyTint( attribute, value, count, found );
                return Walk( frame, *b, attribute, found, depth + 1 );
            }
            if ( Constant( frame, *b, value, count ) )
            {
                ApplyTint( attribute, value, count, found );
                return Walk( frame, *a, attribute, found, depth + 1 );
            }
            return Walk( frame, *a, attribute, found, depth + 1 ) || Walk( frame, *b, attribute, found, depth + 1 );
        }
        if ( "Lerp" == c || "LinearInterpolate" == c )
            return WalkInput( frame, *node, "A", attribute, found, depth ) || WalkInput( frame, *node, "B", attribute, found, depth );
        if ( "Add" == c )
            return WalkInput( frame, *node, "A", attribute, found, depth ) || WalkInput( frame, *node, "B", attribute, found, depth );
        if ( "Reroute" == c || "NamedRerouteDeclaration" == c )
            return WalkInput( frame, *node, "Input", attribute, found, depth );
        if ( "NamedRerouteUsage" == c )
        {
            const TNode* declaration = DeclarationOf( frame, *node );
            if ( GUCEF_NULL == declaration )
                return false;
            return WalkInput( frame, *declaration, "Input", attribute, found, depth );
        }
        if ( "ComponentMask" == c )
        {
            if ( 0 == found.mask )
            {
                static const char* const flags[] = { "R", "G", "B", "A" };
                for ( UInt32 f=0; f<4; ++f )
                {
                    const CORE::CDataNode* flag = node->properties.FindChild( flags[ f ] );
                    if ( GUCEF_NULL != flag && flag->GetValue().AsBool( false ) )
                        found.mask |= 1 << f;
                }
            }
            return WalkInput( frame, *node, "Input", attribute, found, depth );
        }
        if ( "MakeMaterialAttributes" == c )
            return WalkInput( frame, *node, attribute, attribute, found, depth );
        if ( "StaticSwitch" == c || "StaticSwitchParameter" == c )
            return WalkInput( frame, *node, StaticValue( *node ) ? "A" : "B", attribute, found, depth );
        if ( "MaterialFunctionCall" == c )
        {
            const CUnrealMaterialGraph* function = FunctionOf( frame, *node );
            if ( GUCEF_NULL == function )
                return false;
            for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = function->nodes.begin(); n != function->nodes.end(); ++n )
            {
                if ( "FunctionOutput" != (*n).second.className )
                    continue;
                SFrame inner = { function, node, &frame };
                TLink output;
                output.node = (*n).first;
                output.masked = link.masked;
                for ( UInt32 k=0; k<4; ++k ) output.components[ k ] = link.components[ k ];
                return Walk( inner, output, attribute, found, depth + 1 );
            }
            return false;
        }
        if ( "FunctionOutput" == c )
            return WalkInput( frame, *node, "A", attribute, found, depth ) || WalkInput( frame, *node, "Output", attribute, found, depth );
        if ( "FunctionInput" == c )
        {
            const CORE::CDataNode* name = node->properties.FindChild( "InputName" );
            const CORE::CString inputName = GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString( "In" );
            if ( GUCEF_NULL != frame.call && GUCEF_NULL != frame.caller )
                for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = frame.call->inputs.begin(); i != frame.call->inputs.end(); ++i )
                    if ( (*i).second.inputName == inputName && (*i).second.IsConnected() )
                        return Walk( *frame.caller, (*i).second, attribute, found, depth + 1 );
            return WalkInput( frame, *node, "Preview", attribute, found, depth );
        }

        // a constant or a parameter instead of a texture
        Float32 value[ 4 ]; UInt32 count = 0;
        if ( Constant( frame, link, value, count ) )
        {
            found.hasConstant = true;
            found.constant = value[ 0 ];
            return false;
        }
        return false;
    }

    /** The layer input link of a blend node: "Layers[i].LayerInput" */
    static const TLink* LayerInput( const TNode& blend, UInt32 index )
    {
        CUnrealMaterialGraph::TLinkMap::const_iterator i = blend.inputs.find( "Layers[" + CORE::UInt32ToString( index ) + "].LayerInput" );
        return i == blend.inputs.end() ? GUCEF_NULL : &(*i).second;
    }

    private:

    static UInt32 MaskOf( const TLink& link )
    {
        UInt32 mask = 0;
        for ( UInt32 k=0; k<4; ++k )
            if ( link.components[ k ] )
                mask |= 1 << k;
        return mask;
    }

    static const TLink* Input( const TNode& node, const CORE::CString& name )
    {
        CUnrealMaterialGraph::TLinkMap::const_iterator i = node.inputs.find( name );
        return ( i == node.inputs.end() || !(*i).second.IsConnected() ) ? GUCEF_NULL : &(*i).second;
    }

    bool WalkInput( const SFrame& frame, const TNode& node, const CORE::CString& input, const CORE::CString& attribute, SFound& found, UInt32 depth )
    {
        CUnrealMaterialGraph::TLinkMap::const_iterator i = node.inputs.find( input );
        return i != node.inputs.end() && Walk( frame, (*i).second, attribute, found, depth + 1 );
    }

    static void ApplyTint( const CORE::CString& attribute, const Float32* value, UInt32 count, SFound& found )
    {
        if ( "BaseColor" != attribute )
            return;
        for ( UInt32 k=0; k<3; ++k )
            found.tint[ k ] *= value[ count > 1 ? ( k < count ? k : count - 1 ) : 0 ];
    }

    CORE::CString TextureOf( const TNode& node ) const
    {
        const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
        if ( GUCEF_NULL != name )
        {
            CUnrealResolvedMaterial::TTextureMap::const_iterator i = m_material.textures.find( name->GetValue().AsString() );
            if ( i != m_material.textures.end() && !(*i).second.IsNULLOrEmpty() )
                return (*i).second;
        }
        const CORE::CDataNode* texture = node.properties.FindChild( "Texture" );
        if ( GUCEF_NULL != texture && !texture->GetAttributeValue( "path" ).AsString().IsNULLOrEmpty() )
            return texture->GetAttributeValue( "path" ).AsString();
        CUnrealResolvedMaterial::TTextureMap::const_iterator s = m_material.sampledTextures.find( node.name );
        return s == m_material.sampledTextures.end() ? CORE::CString() : (*s).second;
    }

    bool StaticValue( const TNode& node ) const
    {
        bool value = false;
        const CORE::CDataNode* def = node.properties.FindChild( "DefaultValue" );
        if ( GUCEF_NULL != def )
            value = def->GetValue().AsBool( false );
        const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
        if ( GUCEF_NULL != name )
        {
            CUnrealResolvedMaterial::TSwitchMap::const_iterator i = m_material.switches.find( name->GetValue().AsString() );
            if ( i != m_material.switches.end() )
                value = (*i).second;
        }
        return value;
    }

    const TNode* DeclarationOf( const SFrame& frame, const TNode& usage ) const
    {
        const CORE::CDataNode* declaration = usage.properties.FindChild( "Declaration" );
        const CORE::CString path = GUCEF_NULL != declaration ? declaration->GetAttributeValue( "path" ).AsString() : CORE::CString();
        for ( CUnrealMaterialGraph::TNodeMap::const_iterator i = frame.graph->nodes.begin(); i != frame.graph->nodes.end(); ++i )
            if ( "NamedRerouteDeclaration" == (*i).second.className && path.HasSubstr( (*i).second.name ) >= 0 )
                return &(*i).second;
        return GUCEF_NULL;
    }

    const CUnrealMaterialGraph* FunctionOf( const SFrame& frame, const TNode& call ) const
    {
        const CORE::CDataNode* function = call.properties.FindChild( "MaterialFunction" );
        if ( GUCEF_NULL == function )
            return GUCEF_NULL;
        CUnrealMaterialGraph::TFunctionMap::const_iterator i = m_material.graph.functions.find( function->GetAttributeValue( "path" ).AsString() );
        return i == m_material.graph.functions.end() ? GUCEF_NULL : &(*i).second;
    }

    /** The value of a constant or parameter expression; false for anything else */
    bool Constant( const SFrame& frame, const TLink& link, Float32* value, UInt32& count ) const
    {
        const TNode* node = frame.graph->FindNode( link.node );
        if ( GUCEF_NULL == node )
            return false;
        const CORE::CString& c = node->className;
        count = 0;
        if ( "ScalarParameter" == c || "Constant" == c )
        {
            const CORE::CDataNode* def = node->properties.FindChild( "Constant" == c ? "R" : "DefaultValue" );
            value[ 0 ] = GUCEF_NULL != def ? def->GetValue().AsFloat32( 0.0f ) : 0.0f;
            const CORE::CDataNode* name = node->properties.FindChild( "ParameterName" );
            if ( "ScalarParameter" == c && GUCEF_NULL != name )
            {
                CUnrealResolvedMaterial::TScalarMap::const_iterator i = m_material.scalars.find( name->GetValue().AsString() );
                if ( i != m_material.scalars.end() )
                    value[ 0 ] = (Float32) (*i).second;
            }
            count = 1;
            return true;
        }
        if ( "VectorParameter" == c || "Constant3Vector" == c || "Constant4Vector" == c )
        {
            const CORE::CDataNode* def = node->properties.FindChild( "VectorParameter" == c ? "DefaultValue" : "Constant" );
            static const char* const rgba[] = { "r", "g", "b", "a" };
            for ( UInt32 k=0; k<4; ++k )
                value[ k ] = GUCEF_NULL != def ? def->GetAttributeValue( rgba[ k ] ).AsFloat32( 0.0f ) : 0.0f;
            const CORE::CDataNode* name = node->properties.FindChild( "ParameterName" );
            if ( "VectorParameter" == c && GUCEF_NULL != name )
            {
                CUnrealResolvedMaterial::TColourMap::const_iterator i = m_material.colours.find( name->GetValue().AsString() );
                if ( i != m_material.colours.end() )
                {
                    value[ 0 ] = (Float32) (*i).second.r; value[ 1 ] = (Float32) (*i).second.g;
                    value[ 2 ] = (Float32) (*i).second.b; value[ 3 ] = (Float32) (*i).second.a;
                }
            }
            count = 3;
            if ( link.masked )
            {
                for ( UInt32 k=0; k<4; ++k )
                    if ( link.components[ k ] ) { value[ 0 ] = value[ k ]; break; }
                count = 1;
            }
            return true;
        }
        return false;
    }

    void Note( const CORE::CString& message )
    {
        for ( size_t i=0; i<m_notes.size(); ++i )
            if ( m_notes[ i ] == message )
                return;
        m_notes.push_back( message );
    }

    /** The repeats per quad the coordinates give */
    void Coordinates( const SFrame& frame, const TLink& link, SCoords& out, UInt32 depth )
    {
        if ( depth > MaxDepth || ++m_steps > MaxSteps )
            return;
        const TNode* node = frame.graph->FindNode( link.node );
        if ( GUCEF_NULL == node )
            return;
        const CORE::CString& c = node->className;
        if ( "TextureCoordinate" == c )
        {
            const CORE::CDataNode* u = node->properties.FindChild( "UTiling" );
            const CORE::CDataNode* v = node->properties.FindChild( "VTiling" );
            out.u = GUCEF_NULL != u ? u->GetValue().AsFloat32( 1.0f ) : 1.0f;
            out.v = GUCEF_NULL != v ? v->GetValue().AsFloat32( 1.0f ) : 1.0f;
            return;
        }
        if ( "LandscapeLayerCoords" == c )
        {
            const CORE::CDataNode* scale = node->properties.FindChild( "MappingScale" );
            const CORE::CDataNode* rotation = node->properties.FindChild( "MappingRotation" );
            const Float32 s = GUCEF_NULL != scale ? scale->GetValue().AsFloat32( 1.0f ) : 1.0f;
            out.u = out.v = s > 0.0f ? 1.0f / s : 1.0f;
            out.rotation = GUCEF_NULL != rotation ? rotation->GetValue().AsFloat32( 0.0f ) : 0.0f;
            const CORE::CDataNode* panU = node->properties.FindChild( "MappingPanU" );
            const CORE::CDataNode* panV = node->properties.FindChild( "MappingPanV" );
            out.pan[ 0 ] = GUCEF_NULL != panU ? panU->GetValue().AsFloat32( 0.0f ) : 0.0f;
            out.pan[ 1 ] = GUCEF_NULL != panV ? panV->GetValue().AsFloat32( 0.0f ) : 0.0f;
            return;
        }
        if ( c.HasSubstr( "WorldPosition" ) >= 0 )
        {
            out.u = out.v = CentimetresPerQuad;
            Note( "texture coordinates from the world position are converted with 100 centimetres per quad" );
            return;
        }
        if ( "Multiply" == c || "Divide" == c )
        {
            const TLink* a = Input( *node, "A" );
            const TLink* b = Input( *node, "B" );
            Float32 value[ 4 ]; UInt32 count = 0;
            const TLink* other = GUCEF_NULL;
            if ( GUCEF_NULL != a && GUCEF_NULL != b )
            {
                if ( Constant( frame, *b, value, count ) )
                    other = a;
                else if ( "Multiply" == c && Constant( frame, *a, value, count ) )
                    other = b;
            }
            else if ( GUCEF_NULL != a && node->properties.FindChild( "ConstB" ) != GUCEF_NULL )
            {
                value[ 0 ] = node->properties.FindChild( "ConstB" )->GetValue().AsFloat32( 1.0f ); count = 1; other = a;
            }
            else if ( GUCEF_NULL != b && "Multiply" == c && node->properties.FindChild( "ConstA" ) != GUCEF_NULL )
            {
                value[ 0 ] = node->properties.FindChild( "ConstA" )->GetValue().AsFloat32( 1.0f ); count = 1; other = b;
            }
            if ( GUCEF_NULL == other || 0 == count )
            {
                out.u = out.v = UnknownTiling;
                Note( "texture coordinates that are not understood tile 1/8 per quad" );
                return;
            }
            Coordinates( frame, *other, out, depth + 1 );
            const Float32 fu = value[ 0 ];
            const Float32 fv = count > 1 ? value[ 1 ] : value[ 0 ];
            if ( "Multiply" == c ) { out.u *= fu; out.v *= fv; out.pan[ 0 ] *= fu; out.pan[ 1 ] *= fv; out.addPan[ 0 ] *= fu; out.addPan[ 1 ] *= fv; }
            else if ( 0.0f != fu && 0.0f != fv ) { out.u /= fu; out.v /= fv; out.pan[ 0 ] /= fu; out.pan[ 1 ] /= fv; out.addPan[ 0 ] /= fu; out.addPan[ 1 ] /= fv; }
            return;
        }
        if ( "ComponentMask" == c || "Reroute" == c )
        {
            const TLink* input = Input( *node, "Input" );
            if ( GUCEF_NULL != input )
            {
                Coordinates( frame, *input, out, depth + 1 );
                return;
            }
        }
        if ( "Add" == c )
        {
            // coordinates plus a constant: the constant pans the coordinates
            const TLink* a = Input( *node, "A" );
            const TLink* b = Input( *node, "B" );
            Float32 value[ 4 ]; UInt32 count = 0;
            const TLink* other = GUCEF_NULL;
            if ( GUCEF_NULL != a && GUCEF_NULL != b )
            {
                if ( Constant( frame, *b, value, count ) )
                    other = a;
                else if ( Constant( frame, *a, value, count ) )
                    other = b;
            }
            else if ( GUCEF_NULL != a && node->properties.FindChild( "ConstB" ) != GUCEF_NULL )
            {
                value[ 0 ] = node->properties.FindChild( "ConstB" )->GetValue().AsFloat32( 0.0f ); count = 1; other = a;
            }
            else if ( GUCEF_NULL != b && node->properties.FindChild( "ConstA" ) != GUCEF_NULL )
            {
                value[ 0 ] = node->properties.FindChild( "ConstA" )->GetValue().AsFloat32( 0.0f ); count = 1; other = b;
            }
            if ( GUCEF_NULL != other && count > 0 )
            {
                Coordinates( frame, *other, out, depth + 1 );
                out.addPan[ 0 ] += value[ 0 ];
                out.addPan[ 1 ] += count > 1 ? value[ 1 ] : value[ 0 ];
                return;
            }
            if ( GUCEF_NULL != a )
            {
                Coordinates( frame, *a, out, depth + 1 );
                Note( "texture coordinates plus a value that is not a constant: the added value is not applied to the pictures of the layer" );
                return;
            }
        }
        out.u = out.v = UnknownTiling;
        Note( "texture coordinates that are not understood tile 1/8 per quad" );
    }

    const TNode* BlendOf( const SFrame& frame, const TLink& link, const CORE::CString& attribute, UInt32 depth )
    {
        if ( depth > MaxDepth || ++m_steps > MaxSteps || !link.IsConnected() )
            return GUCEF_NULL;
        const TNode* node = frame.graph->FindNode( link.node );
        if ( GUCEF_NULL == node )
            return GUCEF_NULL;
        if ( node->className.HasSubstr( "LandscapeLayerBlend" ) == 0 )
            return node;
        if ( "MakeMaterialAttributes" == node->className )
        {
            const TLink* input = Input( *node, attribute );
            return GUCEF_NULL == input ? GUCEF_NULL : BlendOf( frame, *input, attribute, depth + 1 );
        }
        for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = node->inputs.begin(); i != node->inputs.end(); ++i )
        {
            const TNode* found = BlendOf( frame, (*i).second, attribute, depth + 1 );
            if ( GUCEF_NULL != found )
                return found;
        }
        return GUCEF_NULL;
    }

    const CUnrealResolvedMaterial& m_material;
    CORE::CString::StringVector& m_notes;
    UInt32 m_steps;
};

UInt32
FirstChannel( UInt32 mask )
{
    for ( UInt32 k=0; k<4; ++k )
        if ( 0 != ( mask & ( 1 << k ) ) )
            return k;
    return 0;
}

CORE::CString
StripBlendPrefix( const CORE::CString& blend )
{
    return blend.HasSubstr( "LB_" ) == 0 ? blend.SubstrFromRange( 3, blend.Length() ) : blend;
}

/** The index of the layer of that name in the Layers property of a blend node, -1 when it has none */
Int32
FindLayer( const TNode& blend, const CORE::CString& name )
{
    const CORE::CDataNode* layers = blend.properties.FindChild( "Layers" );
    if ( GUCEF_NULL == layers )
        return -1;
    for ( UInt32 i=0; i<layers->GetNrOfDirectChildNodes(); ++i )
    {
        const CORE::CDataNode* layerName = layers->GetChildAtIndex( i )->FindChild( "LayerName" );
        if ( GUCEF_NULL != layerName && layerName->GetValue().AsString() == name )
            return (Int32) i;
    }
    return -1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealLandscapeMaterialReader::SLayerSurface::SLayerSurface( void )
    : layerName()
    , blendType()
    , baseColorTexture()
    , baseColorChannels( 0 )
    , normalTexture()
    , roughnessTexture()
    , roughnessChannel( 0 )
    , roughnessValue( -1.0f )
    , occlusionTexture()
    , occlusionChannel( 0 )
    , rotation( 0.0f )
    , blendNode( -1 )
    , layerIndex( 0 )
    , heightConnected( false )
    , heightConstant( 0.0f )
{GUCEF_TRACE;

    tint[ 0 ] = tint[ 1 ] = tint[ 2 ] = 1.0f;
    uvPerQuad[ 0 ] = uvPerQuad[ 1 ] = 1.0f;
    pan[ 0 ] = pan[ 1 ] = 0.0f;
    addPan[ 0 ] = addPan[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnrealLandscapeMaterialReader::SGrassOutput::SGrassOutput( void )
    : grassType()
    , input()
    , node( -1 )
    , entry( 0 )
    , isConnected( false )
    , layer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealLandscapeMaterialReader::Read( const CUnrealObjectPathResolver& resolver ,
                                      const CORE::CString& materialPath         ,
                                      TLayerSurfaceVector& layers               ,
                                      CORE::CString::StringVector& notes        ,
                                      CORE::CString& error                      ,
                                      TGrassOutputVector* grassOutputs          )
{GUCEF_TRACE;

    CUnrealResolvedMaterial material;
    if ( !CUnrealMaterialInstanceReader::Resolve( materialPath, resolver, material ) )
    {
        error = "the landscape material " + materialPath + " cannot be resolved";
        return false;
    }
    for ( size_t i=0; i<material.problems.size(); ++i )
        notes.push_back( material.problems[ i ] );
    return ReadGraph( material, layers, notes, error, grassOutputs );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLandscapeMaterialReader::ReadGraph( const CUnrealResolvedMaterial& material ,
                                           TLayerSurfaceVector& layers             ,
                                           CORE::CString::StringVector& notes      ,
                                           CORE::CString& error                    ,
                                           TGrassOutputVector* grassOutputs        )
{GUCEF_TRACE;

    layers.clear();
    if ( GUCEF_NULL != grassOutputs )
    {
        grassOutputs->clear();
        for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = material.graph.nodes.begin(); n != material.graph.nodes.end(); ++n )
        {
            if ( "LandscapeGrassOutput" != (*n).second.className )
                continue;
            const CORE::CDataNode* types = (*n).second.properties.FindChild( "GrassTypes" );
            for ( UInt32 i=0; GUCEF_NULL != types && i<types->GetNrOfDirectChildNodes(); ++i )
            {
                const CORE::CDataNode* entry = types->GetChildAtIndex( i );
                const CORE::CDataNode* name = entry->FindChild( "Name" );
                const CORE::CDataNode* grass = entry->FindChild( "GrassType" );
                SGrassOutput output;
                output.input = GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString();
                output.grassType = GUCEF_NULL != grass ? grass->GetAttributeValue( "path" ).AsString() : CORE::CString();
                output.node = (*n).first;
                output.entry = i;
                CUnrealMaterialGraph::TLinkMap::const_iterator link = (*n).second.inputs.find( "GrassTypes[" + CORE::UInt32ToString( i ) + "].Input" );
                output.isConnected = link != (*n).second.inputs.end() && (*link).second.IsConnected();
                const CUnrealMaterialGraph::SNode* source = output.isConnected ? material.graph.FindNode( (*link).second.node ) : GUCEF_NULL;
                if ( GUCEF_NULL != source && "LandscapeLayerSample" == source->className && GUCEF_NULL != source->properties.FindChild( "ParameterName" ) )
                    output.layer = source->properties.FindChild( "ParameterName" )->GetValue().AsString();
                if ( !output.grassType.IsNULLOrEmpty() )
                    grassOutputs->push_back( output );
            }
        }
    }
    if ( material.graph.IsEmpty() )
    {
        error = "the landscape material has no expressions";
        return false;
    }
    CWalker walker( material, notes );
    const SFrame root = { &material.graph, GUCEF_NULL, GUCEF_NULL };
    const TNode* colourBlend = walker.FindBlend( "BaseColor", root );
    if ( GUCEF_NULL == colourBlend )
    {
        error = "the base colour of the landscape material has no landscape layer blend";
        return false;
    }
    const CORE::CDataNode* blendLayers = colourBlend->properties.FindChild( "Layers" );
    if ( GUCEF_NULL == blendLayers )
    {
        error = "the landscape layer blend has no layers";
        return false;
    }
    const TNode* normalBlend = walker.FindBlend( "Normal", root );
    const TNode* roughnessBlend = walker.FindBlend( "Roughness", root );
    const TNode* occlusionBlend = walker.FindBlend( "AmbientOcclusion", root );

    for ( UInt32 i=0; i<blendLayers->GetNrOfDirectChildNodes(); ++i )
    {
        const CORE::CDataNode* layer = blendLayers->GetChildAtIndex( i );
        const CORE::CDataNode* name = layer->FindChild( "LayerName" );
        const CORE::CDataNode* blendType = layer->FindChild( "BlendType" );
        SLayerSurface surface;
        surface.layerName = GUCEF_NULL != name ? name->GetValue().AsString() : CORE::CString();
        surface.blendType = GUCEF_NULL != blendType ? StripBlendPrefix( blendType->GetValue().AsString() ) : CORE::CString( "WeightBlend" );
        surface.layerIndex = i;
        for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = material.graph.nodes.begin(); n != material.graph.nodes.end(); ++n )
            if ( &(*n).second == colourBlend )
                surface.blendNode = (*n).first;
        const CORE::CDataNode* constHeight = layer->FindChild( "ConstHeightInput" );
        if ( GUCEF_NULL != constHeight )
            surface.heightConstant = constHeight->GetValue().AsFloat32( 0.0f );
        CUnrealMaterialGraph::TLinkMap::const_iterator heightLink = colourBlend->inputs.find( "Layers[" + CORE::UInt32ToString( i ) + "].HeightInput" );
        surface.heightConnected = heightLink != colourBlend->inputs.end() && (*heightLink).second.IsConnected();

        SFound colour;
        const TLink* input = CWalker::LayerInput( *colourBlend, i );
        walker.Reset();
        if ( GUCEF_NULL != input && walker.Walk( root, *input, "BaseColor", colour, 0 ) && colour.texture )
        {
            surface.baseColorTexture = colour.path;
            surface.baseColorChannels = colour.mask;
            for ( UInt32 k=0; k<3; ++k ) surface.tint[ k ] = colour.tint[ k ];
            surface.uvPerQuad[ 0 ] = colour.coords.u;
            surface.uvPerQuad[ 1 ] = colour.coords.v;
            surface.rotation = colour.coords.rotation;
            surface.pan[ 0 ] = colour.coords.pan[ 0 ];
            surface.pan[ 1 ] = colour.coords.pan[ 1 ];
            surface.addPan[ 0 ] = colour.coords.addPan[ 0 ];
            surface.addPan[ 1 ] = colour.coords.addPan[ 1 ];
        }
        else
            notes.push_back( "layer " + surface.layerName + ": no base colour texture found, the layer stays grey" );

        struct SAttribute { const TNode* blend; const char* attribute; };
        const SAttribute attributes[] = { { normalBlend, "Normal" }, { roughnessBlend, "Roughness" }, { occlusionBlend, "AmbientOcclusion" } };
        for ( UInt32 a=0; a<3; ++a )
        {
            if ( GUCEF_NULL == attributes[ a ].blend )
                continue;
            const Int32 at = FindLayer( *attributes[ a ].blend, surface.layerName );
            if ( at < 0 )
                continue;
            const TLink* link = CWalker::LayerInput( *attributes[ a ].blend, (UInt32) at );
            SFound found;
            if ( GUCEF_NULL == link )
                continue;
            walker.Reset();
            walker.Walk( root, *link, attributes[ a ].attribute, found, 0 );
            if ( 0 == a && found.texture )
                surface.normalTexture = found.path;
            else if ( 1 == a )
            {
                if ( found.texture ) { surface.roughnessTexture = found.path; surface.roughnessChannel = FirstChannel( found.mask ); }
                else if ( found.hasConstant ) surface.roughnessValue = found.constant;
            }
            else if ( 2 == a && found.texture )
            {
                surface.occlusionTexture = found.path;
                surface.occlusionChannel = FirstChannel( found.mask );
            }
        }
        layers.push_back( surface );
    }
    if ( layers.empty() )
    {
        error = "the landscape layer blend has no layers";
        return false;
    }
    return true;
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
