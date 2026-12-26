/*
 *  assetpluginUNREAL: Lowers the expression graph of an Unreal material to the material graph IR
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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H
#include "assetpluginUNREAL_CUnrealEngineFunctionLibrary.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#include "assetpluginUNREAL_CUnrealMaterialAttributes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H ? */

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CUnrealMaterialGraph::SNode N;

/** Nested function calls deeper than this are a loop */
static const UInt32 MaxDepth = 256;

/** The output and attribute name of the world position offset */
static const char* const OffsetName = "WorldPositionOffset";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float32
Property( const N& node, const char* name, Float32 fallback )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    return GUCEF_NULL == child ? fallback : child->GetValue().AsFloat32( fallback );
}

/*-------------------------------------------------------------------------*/

static bool
BoolProperty( const N& node, const char* name, bool fallback )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    return GUCEF_NULL == child ? fallback : child->GetValue().AsBool( fallback );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
TextProperty( const N& node, const char* name, const char* fallback )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    return GUCEF_NULL == child ? CORE::CString( fallback ) : child->GetValue().AsString();
}

/*-------------------------------------------------------------------------*/

static CORE::CString
PathProperty( const N& node, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    return GUCEF_NULL == child ? CORE::CString() : child->GetAttributeValue( "path" ).AsString();
}

/*-------------------------------------------------------------------------*/

/** The members of a FLinearColor property as CUnrealNativeStructs names them; members that are not there keep 'values' */
static void
ColourProperty( const N& node, const char* name, Float32 values[ 4 ] )
{GUCEF_TRACE;

    const CORE::CDataNode* child = node.properties.FindChild( name );
    if ( GUCEF_NULL == child )
        return;
    static const char* const rgba[] = { "r", "g", "b", "a" };
    for ( UInt32 c=0; c<4; ++c )
        values[ c ] = child->GetAttributeValue( rgba[ c ] ).AsFloat32( values[ c ] );
}

/*-------------------------------------------------------------------------*/

/** The object name of an object path: what follows the last '.' */
static CORE::CString
ObjectName( const CORE::CString& path )
{GUCEF_TRACE;

    const Int32 dot = path.HasChar( '.', false );
    return dot >= 0 ? path.SubstrFromRange( (UInt32) dot + 1, path.Length() ) : path;
}

/*-------------------------------------------------------------------------*/

/**
 *  The link a FeatureLevelSwitch gives for the feature level SM5 of the desktop runtime: its override input of that level when it
 *  is connected, else the Default input (the Epic API page: "Default connection, used when a certain feature level doesn't have an
 *  override"). The override inputs are indexed by ERHIFeatureLevel, SM5 is 3. Null when the input that applies is not connected.
 */
static const CUnrealMaterialGraph::SLink*
FeatureLevelLink( const N& node )
{GUCEF_TRACE;

    CUnrealMaterialGraph::TLinkMap::const_iterator i = node.inputs.find( "Inputs[3]" );
    if ( i != node.inputs.end() && (*i).second.IsConnected() )
        return &(*i).second;
    i = node.inputs.find( "Default" );
    return i != node.inputs.end() && (*i).second.IsConnected() ? &(*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealMaterialLowering::CUnrealMaterialLowering( const CUnrealResolvedMaterial& material )
    : m_material( material )
    , m_graph( GUCEF_NULL )
    , m_frames()
    , m_cache()
    , m_depth( 0 )
    , m_isPixelStage( false )
    , m_attributeSet( false )
    , m_parameterValues()
    , m_textures()
    , m_unsupported()
    , m_stacks()
    , m_stackCache()
    , m_landscapeLayer( GUCEF_NULL )
    , m_landscapeDropped()
    , m_customizedUVs()
{GUCEF_TRACE;

    m_quadSize[ 0 ] = m_quadSize[ 1 ] = 1.0f;

}

/*-------------------------------------------------------------------------*/

CUnrealMaterialLowering::CFrame::CFrame( void )
    : graph( GUCEF_NULL )
    , call( GUCEF_NULL )
    , caller( -1 )
    , callNode( -1 )
    , kind( 0 )
    , index( -1 )
    , level( 0 )
    , stack( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialLowering::GetSourceAxes( Float32 axes[ 9 ] )
{GUCEF_TRACE;

    Int32 permutation[ 9 ];
    CUnrealStaticMeshConverter::GetCoordinateSystem().GetConversionPermutation( MATH::CCoordinateSystem::GucefDefault(), permutation );
    for ( UInt32 i=0; i<9; ++i )
        axes[ i ] = (Float32) permutation[ i ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CUnrealMaterialLowering::GetUnsupported( void ) const
{GUCEF_TRACE;

    return m_unsupported;
}

/*-------------------------------------------------------------------------*/

const CUnrealMaterialLowering::TValueMap&
CUnrealMaterialLowering::GetParameterValues( void ) const
{GUCEF_TRACE;

    return m_parameterValues;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringMap&
CUnrealMaterialLowering::GetTextures( void ) const
{GUCEF_TRACE;

    return m_textures;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::Unsupported( const CORE::CString& what )
{GUCEF_TRACE;

    m_unsupported.insert( what );
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealMaterialLowering::WidthOf( Int32 node ) const
{GUCEF_TRACE;

    return node >= 0 && (size_t) node < m_graph->nodes.size() ? m_graph->nodes[ node ].width : 0;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::Constant( Float32 value )
{GUCEF_TRACE;

    return m_graph->AddConstant( &value, 1 );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::Constant( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    return m_graph->AddConstant( values, count );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::Op( const char* op, Int32 a, Int32 b, Int32 c, Int32 d, const CORE::CDataNode* attributes )
{GUCEF_TRACE;

    const Int32 all[ 4 ] = { a, b, c, d };
    GUCEF::vector< Int32 > operands;
    GUCEF::vector< UInt32 > widths;
    const UInt32 count = d != NoOperand ? 4 : ( c != NoOperand ? 3 : ( b != NoOperand ? 2 : 1 ) );
    for ( UInt32 i=0; i<count; ++i )
    {
        // an operand that failed has been named already
        if ( all[ i ] < 0 )
            return -1;
        operands.push_back( all[ i ] );
        widths.push_back( WidthOf( all[ i ] ) );
    }
    const CORE::CDataNode empty;
    const UInt32 width = MATERIAL::CMaterialGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : empty );
    if ( 0 == width )
    {
        CORE::CString counts;
        for ( size_t w=0; w<widths.size(); ++w )
            counts += ( w > 0 ? ", " : "" ) + CORE::UInt32ToString( widths[ w ] );
        Unsupported( CORE::CString( "operands with component counts that do not match (" ) + op + ": " + counts + ")" );
        return -1;
    }
    return m_graph->AddNode( op, operands, width, attributes );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::ApplyMask( Int32 node, const CUnrealMaterialGraph::SLink& link )
{GUCEF_TRACE;

    if ( node < 0 || !link.masked )
        return node;
    static const char* const xyzw[] = { "x", "y", "z", "w" };
    const UInt32 width = WidthOf( node );
    CORE::CString mask;
    for ( UInt32 c=0; c<4; ++c )
    {
        if ( !link.components[ c ] )
            continue;
        if ( c >= width && 1 != width )
        {
            Unsupported( "a mask that takes a component the value does not have" );
            return -1;
        }
        // a scalar answers every component
        mask += 1 == width ? "x" : xyzw[ c ];
    }
    CORE::CString identity;
    for ( UInt32 c=0; c<width && c<4; ++c )
        identity += xyzw[ c ];
    if ( mask.IsNULLOrEmpty() || identity == mask )
        return node;
    if ( 1 == width && 1 == mask.Length() )
        return node;
    CORE::CDataNode attributes;
    attributes.SetAttribute( "mask", mask );
    return Op( "swizzle", node, NoOperand, NoOperand, NoOperand, &attributes );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::LinkNode( Int32 frame, const CUnrealMaterialGraph::SLink& link )
{GUCEF_TRACE;

    return ApplyMask( Node( frame, link.node, link.outputIndex ), link );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::IsConnected( const N& node, const char* input ) const
{GUCEF_TRACE;

    CUnrealMaterialGraph::TLinkMap::const_iterator i = node.inputs.find( input );
    return i != node.inputs.end() && (*i).second.IsConnected();
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::Input( Int32 frame, const N& node, const char* input, Int32 fallback )
{GUCEF_TRACE;

    CUnrealMaterialGraph::TLinkMap::const_iterator i = node.inputs.find( input );
    if ( i == node.inputs.end() || !(*i).second.IsConnected() )
        return fallback;
    return LinkNode( frame, (*i).second );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::InputOrConstant( Int32 frame, const N& node, const char* input, const char* constant, Float32 value )
{GUCEF_TRACE;

    if ( IsConnected( node, input ) )
        return Input( frame, node, input, -1 );
    return Constant( GUCEF_NULL != constant ? Property( node, constant, value ) : value );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::Node( Int32 frame, Int32 exportIndex, Int32 outputIndex )
{GUCEF_TRACE;

    const N* node = m_frames[ frame ].graph->FindNode( exportIndex );
    if ( GUCEF_NULL == node )
    {
        Unsupported( "a link to an expression that is not there" );
        return -1;
    }
    const CORE::CString key = CORE::CString( m_isPixelStage ? "p:" : "v:" ) + CORE::Int32ToString( frame ) + ":" + CORE::Int32ToString( exportIndex ) + ":" + CORE::Int32ToString( outputIndex );
    TNodeCache::const_iterator cached = m_cache.find( key );
    if ( cached != m_cache.end() )
        return (*cached).second;
    if ( ++m_depth > MaxDepth )
    {
        --m_depth;
        Unsupported( "a graph that loops" );
        return -1;
    }
    const Int32 result = Expression( frame, *node, outputIndex );
    --m_depth;
    if ( result >= 0 )
        m_cache[ key ] = result;
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialLowering::ParameterKey( Int32 frame, const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( Int32 f = frame; f >= 0; f = m_frames[ f ].caller )
    {
        if ( 1 == m_frames[ f ].kind )
            return CUnrealResolvedMaterial::ParameterKey( name, "LayerParameter", m_frames[ f ].index );
        if ( 2 == m_frames[ f ].kind )
            return CUnrealResolvedMaterial::ParameterKey( name, "BlendParameter", m_frames[ f ].index );
    }
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::SwitchValue( const N& node, Int32 frame ) const
{GUCEF_TRACE;

    bool value = BoolProperty( node, "DefaultValue", false );
    const CORE::CDataNode* name = node.properties.FindChild( "ParameterName" );
    if ( GUCEF_NULL != name )
    {
        CUnrealResolvedMaterial::TSwitchMap::const_iterator i = m_material.switches.find( ParameterKey( frame, name->GetValue().AsString() ) );
        if ( i != m_material.switches.end() )
            value = (*i).second;
    }
    return value;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::StaticValue( Int32 frame, const N& node, const char* input, bool& value )
{GUCEF_TRACE;

    // the input of a static switch must come from a static bool (through reroutes and function inputs)
    CUnrealMaterialGraph::TLinkMap::const_iterator i = node.inputs.find( input );
    if ( i == node.inputs.end() || !(*i).second.IsConnected() )
    {
        value = BoolProperty( node, "DefaultValue", false );
        return true;
    }
    const N* source = m_frames[ frame ].graph->FindNode( (*i).second.node );
    UInt32 hops = 0;
    while ( GUCEF_NULL != source && ++hops < MaxDepth )
    {
        const CORE::CString& c = source->className;
        if ( "StaticBool" == c || "StaticBoolParameter" == c )
        {
            value = SwitchValue( *source, frame );
            return true;
        }
        if ( "NamedRerouteUsage" == c )
        {
            source = m_frames[ frame ].graph->FindNode( m_frames[ frame ].graph->FindNamedReroute( *source ) );
            continue;
        }
        if ( "Reroute" == c || "NamedRerouteDeclaration" == c )
        {
            CUnrealMaterialGraph::TLinkMap::const_iterator next = source->inputs.find( "Input" );
            source = next != source->inputs.end() && (*next).second.IsConnected() ? m_frames[ frame ].graph->FindNode( (*next).second.node ) : GUCEF_NULL;
            continue;
        }
        if ( "FunctionInput" == c && GUCEF_NULL != m_frames[ frame ].call )
        {
            // the static bool the call gives
            const CORE::CString name = TextProperty( *source, "InputName", "In" );
            const N& call = *m_frames[ frame ].call;
            for ( CUnrealMaterialGraph::TLinkMap::const_iterator l = call.inputs.begin(); l != call.inputs.end(); ++l )
                if ( (*l).second.inputName == name && (*l).second.IsConnected() )
                {
                    N proxy;
                    proxy.inputs[ "Value" ] = (*l).second;
                    return StaticValue( m_frames[ frame ].caller, proxy, "Value", value );
                }
            value = false;
            const CORE::CDataNode* preview = source->properties.FindChild( "PreviewValue" );
            if ( GUCEF_NULL != preview )
                value = preview->GetAttributeValue( "x" ).AsFloat32( 0.0f ) > 0.5f;
            return true;
        }
        break;
    }
    return Unsupported( "a static switch whose value is not a static bool" );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::Parameter( Int32 frame, const N& node )
{GUCEF_TRACE;

    const CORE::CString& c = node.className;
    const CORE::CString name = TextProperty( node, "ParameterName", "" );
    if ( name.IsNULLOrEmpty() )
    {
        Unsupported( "a parameter without a name" );
        return -1;
    }
    // a parameter of a layer or blend is a parameter of that layer: its values are those of its association only
    const CORE::CString key = ParameterKey( frame, name );
    const bool isAssociated = key != name;
    Float32 defaults[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    UInt32 width = 1;
    if ( "ScalarParameter" == c )
    {
        defaults[ 0 ] = values[ 0 ] = Property( node, "DefaultValue", 0.0f );
        const CUnrealMaterialGraph::TFloatVector* functionValue = OverrideOf( frame, name );
        if ( isAssociated && GUCEF_NULL != functionValue && !functionValue->empty() )
            values[ 0 ] = (*functionValue)[ 0 ];
        CUnrealResolvedMaterial::TScalarMap::const_iterator i = m_material.scalars.find( key );
        if ( i != m_material.scalars.end() )
            values[ 0 ] = (Float32) (*i).second;
        if ( !isAssociated && GUCEF_NULL != functionValue && !functionValue->empty() )
            values[ 0 ] = (*functionValue)[ 0 ];
    }
    else
    {
        width = 4;
        ColourProperty( node, "DefaultValue", defaults );
        for ( UInt32 v=0; v<4; ++v )
            values[ v ] = defaults[ v ];
        const CUnrealMaterialGraph::TFloatVector* functionValue = OverrideOf( frame, name );
        if ( isAssociated && GUCEF_NULL != functionValue && 4 == functionValue->size() )
            for ( UInt32 v=0; v<4; ++v )
                values[ v ] = (*functionValue)[ v ];
        CUnrealResolvedMaterial::TColourMap::const_iterator i = m_material.colours.find( key );
        if ( i != m_material.colours.end() )
        {
            values[ 0 ] = (Float32) (*i).second.r; values[ 1 ] = (Float32) (*i).second.g;
            values[ 2 ] = (Float32) (*i).second.b; values[ 3 ] = (Float32) (*i).second.a;
        }
        if ( !isAssociated && GUCEF_NULL != functionValue && 4 == functionValue->size() )
            for ( UInt32 v=0; v<4; ++v )
                values[ v ] = (*functionValue)[ v ];
    }
    const UInt32 known = m_graph->GetParameterWidth( key );
    if ( 0 == known )
        m_graph->AddParameter( key, 1 == width ? "float" : "float4", defaults, width );
    else
    if ( known != width )
    {
        Unsupported( "the parameter " + key + " with two types" );
        return -1;
    }
    // the value of a material function instance is the value of the material: one value per name
    const TFloatVector value( values, values + width );
    TValueMap::const_iterator given = m_parameterValues.find( key );
    if ( given != m_parameterValues.end() && (*given).second != value )
    {
        Unsupported( "the parameter " + key + " with two values (material function instances)" );
        return -1;
    }
    m_parameterValues[ key ] = value;
    return m_graph->AddParameterNode( key );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::CollectionParameter( const N& node )
{GUCEF_TRACE;

    const CORE::CString collection = PathProperty( node, "Collection" );
    const CORE::CString name = TextProperty( node, "ParameterName", "" );
    if ( collection.IsNULLOrEmpty() || name.IsNULLOrEmpty() )
    {
        Unsupported( "a collection parameter without its collection" );
        return -1;
    }
    const CORE::CString key = CUnrealResolvedMaterial::CollectionKey( collection, name );
    CORE::CDataNode::TVariantVector defaults;
    CORE::CString type = "float";
    CUnrealResolvedMaterial::TScalarMap::const_iterator s = m_material.collectionScalars.find( key );
    CUnrealResolvedMaterial::TColourMap::const_iterator v = m_material.collectionColours.find( key );
    if ( s != m_material.collectionScalars.end() )
        defaults.push_back( CORE::CVariant( (Float32) (*s).second ) );
    else
    if ( v != m_material.collectionColours.end() )
    {
        type = "float4";
        defaults.push_back( CORE::CVariant( (Float32) (*v).second.r ) ); defaults.push_back( CORE::CVariant( (Float32) (*v).second.g ) );
        defaults.push_back( CORE::CVariant( (Float32) (*v).second.b ) ); defaults.push_back( CORE::CVariant( (Float32) (*v).second.a ) );
    }
    else
    {
        // the collection is not in the pack: its value comes from the game; the type is not known, a vector is the wider one
        Unsupported( "the collection parameter " + name + " of " + collection + " (the collection is not in the pack: its type is not known)" );
        return -1;
    }
    UInt32 index = 0;
    bool found = false;
    for ( UInt32 i=0; i<m_graph->collections.GetNrOfDirectChildNodes(); ++i )
    {
        const CORE::CDataNode* entry = m_graph->collections.GetChildAtIndex( i );
        if ( entry->GetAttributeValue( "collection" ).AsString() == collection && entry->GetAttributeValue( "parameter" ).AsString() == name )
        {
            index = i;
            found = true;
            break;
        }
    }
    if ( !found )
    {
        index = m_graph->AddCollection( collection, name, type );
        m_graph->collections.GetChildAtIndex( index )->SetValuesOfChildByName( "default", defaults );
    }
    return m_graph->AddCollectionNode( index );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::TextureObject( Int32 frame, const N& node, const char* address )
{GUCEF_TRACE;

    // the texture a material function instance gives a texture parameter, else the instance chain, else the expression
    const CORE::CString baseName = TextProperty( node, "ParameterName", "" );
    const CORE::CString parameter = baseName.IsNULLOrEmpty() ? baseName : ParameterKey( frame, baseName );
    CORE::CString path;
    if ( !parameter.IsNULLOrEmpty() && parameter != baseName )
    {
        CUnrealResolvedMaterial::TTextureMap::const_iterator associated = m_material.textures.find( parameter );
        if ( associated != m_material.textures.end() )
            path = (*associated).second;
    }
    for ( Int32 f = frame; !baseName.IsNULLOrEmpty() && path.IsNULLOrEmpty() && f >= 0; f = m_frames[ f ].caller )
    {
        CORE::CString::StringMap::const_iterator i = m_frames[ f ].graph->textureOverrides.find( baseName );
        if ( i != m_frames[ f ].graph->textureOverrides.end() )
            path = (*i).second;
    }
    if ( !parameter.IsNULLOrEmpty() && path.IsNULLOrEmpty() && parameter == baseName )
    {
        CUnrealResolvedMaterial::TTextureMap::const_iterator i = m_material.textures.find( parameter );
        if ( i != m_material.textures.end() )
            path = (*i).second;
    }
    if ( path.IsNULLOrEmpty() )
        path = PathProperty( node, "Texture" );
    if ( path.IsNULLOrEmpty() )
    {
        // a master material that names no default texture for a texture parameter and that no instance of the chain gives one: the engine cannot compile it either
        Unsupported( "a texture sample without a texture" + ( baseName.IsNULLOrEmpty() ? CORE::CString() : " (the texture parameter " + baseName + " has no texture in the material and in its instances)" ) );
        return -1;
    }
    const CORE::CString samplerType = TextProperty( node, "SamplerType", "SAMPLERTYPE_Color" );
    bool srgb = true;
    if ( "SAMPLERTYPE_LinearColor" == samplerType || "SAMPLERTYPE_LinearGrayscale" == samplerType || "SAMPLERTYPE_Masks" == samplerType ||
         "SAMPLERTYPE_Alpha" == samplerType || "SAMPLERTYPE_Data" == samplerType || "SAMPLERTYPE_Normal" == samplerType )
        srgb = false;       // a normal map holds vectors: linear; the unpacking is that of TextureSample()
    else
    if ( "SAMPLERTYPE_Color" != samplerType && "SAMPLERTYPE_Grayscale" != samplerType )
    {
        Unsupported( "the texture sampler type " + samplerType );
        return -1;
    }
    // the graph is shared by the instances of the master: the texture is bound per material (GetTextures())
    const CORE::CString name = parameter.IsNULLOrEmpty() ? node.name : parameter;
    CORE::CString::StringMap::const_iterator known = m_textures.find( name );
    if ( known != m_textures.end() && (*known).second != path )
    {
        Unsupported( "the texture parameter " + name + " with two textures (material function instances)" );
        return -1;
    }
    m_textures[ name ] = path;
    if ( GUCEF_NULL != address )
        return AddressedTexture( name, address, srgb );     // the sampler of the sample names the address: only that texture is defined
    if ( !m_graph->HasTexture( name ) )
        m_graph->AddTexture( name, "2d", srgb );
    return m_graph->AddTextureNode( name );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::SamplerTexture( const N& node, Int32 texture )
{GUCEF_TRACE;

    const char* address = GUCEF_NULL;
    if ( texture < 0 || !SamplerAddress( node, address ) || GUCEF_NULL == address )
        return GUCEF_NULL == address ? texture : -1;
    if ( (size_t) texture >= m_graph->nodes.size() || "textureObject" != m_graph->nodes[ (size_t) texture ].op )
    {
        Unsupported( "the texture sampler source " + TextProperty( node, "SamplerSource", "" ) + " of a texture that is not a texture object" );
        return -1;
    }
    const CORE::CString name = m_graph->nodes[ (size_t) texture ].attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString();
    bool srgb = true;
    for ( const CORE::CDataNode* t = m_graph->textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
        if ( t->GetAttributeValueOrChildValueByName( "name" ).AsString() == name )
            srgb = t->GetAttributeValueOrChildValueByName( "srgb" ).AsBool( true );
    return AddressedTexture( name, address, srgb );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::SamplerAddress( const N& node, const char*& address )
{GUCEF_TRACE;

    // UMaterialExpressionTextureBase::SamplerSource: the sampler state of the asset, or the shared sampler of the World
    // texture group with the address the source names
    address = GUCEF_NULL;
    const CORE::CString source = TextProperty( node, "SamplerSource", "SSM_FromTextureAsset" );
    if ( "SSM_FromTextureAsset" == source )
        return true;
    if ( "SSM_Wrap_WorldGroupSettings" == source )
        address = "wrap";
    else
    if ( "SSM_Clamp_WorldGroupSettings" == source )
        address = "clamp";
    else
    {
        Unsupported( "the texture sampler source " + source );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::AddressedTexture( const CORE::CString& name, const char* address, bool srgb )
{GUCEF_TRACE;

    const CORE::CString variant = name + "#" + address;
    if ( !m_graph->HasTexture( variant ) )
    {
        m_graph->AddTexture( variant, "2d", srgb );
        CORE::CString::StringVector modes;
        modes.push_back( address );
        modes.push_back( address );
        m_graph->textures.GetLastChild()->SetValuesOfChildByName( "address", modes );
    }
    CORE::CString::StringMap::const_iterator path = m_textures.find( name );
    if ( path != m_textures.end() )
        m_textures[ variant ] = (*path).second;
    return m_graph->AddTextureNode( variant );
}

/*-------------------------------------------------------------------------*/

/**
 *  How an IR value depends on what the vertex stage interpolates: 0 does not depend on a per vertex attribute, 1 is an affine
 *  function of the texture coordinates and vertex colours, 2 is anything else. An affine function of an interpolated attribute
 *  has the same value whether it is computed per vertex and interpolated or per pixel.
 */
static UInt32
InterpolationClass( const MATERIAL::CMaterialGraph& graph, Int32 node, GUCEF::map< Int32, UInt32 >& memo )
{GUCEF_TRACE;

    GUCEF::map< Int32, UInt32 >::const_iterator known = memo.find( node );
    if ( known != memo.end() )
        return (*known).second;
    const MATERIAL::CMaterialGraph::SNode& n = graph.nodes[ (size_t) node ];
    UInt32 result = 2;
    static const char* const uniform[] = { "const", "bool", "param", "textureObject", "collectionParam", "time", "objectPosition", "objectBounds",
                                           "objectRadius", "objectOrientation", "cameraPosition", "perInstanceRandom", "perInstanceFade",
                                           "viewSize", "exposure", "sunDirection", "sunIlluminance", GUCEF_NULL };
    static const char* const pure[] = { "add", "sub", "mul", "div", "min", "max", "pow", "fmod", "atan2", "step", "abs", "sign", "floor", "ceil", "frac",
                                        "round", "saturate", "oneMinus", "negate", "sqrt", "rsqrt", "exp", "exp2", "log", "log2", "sin", "cos", "tan",
                                        "asin", "acos", "atan", "clamp", "lerp", "smoothstep", "remap", "if", "dot", "cross", "length", "distance",
                                        "normalize", "swizzle", "append", "transform", "rotateAboutAxis", "sample2d", "sampleCube", "textureSize", "noise", GUCEF_NULL };
    bool isUniform = false, isPure = false;
    for ( const char* const* u = uniform; GUCEF_NULL != *u; ++u )
        isUniform = isUniform || n.op == *u;
    for ( const char* const* p = pure; GUCEF_NULL != *p; ++p )
        isPure = isPure || n.op == *p;
    if ( isUniform )
        result = 0;
    else
    if ( "texCoord" == n.op || "vertexColor" == n.op )
        result = 1;
    else
    if ( isPure )
    {
        GUCEF::vector< UInt32 > c;
        for ( size_t i=0; i<n.in.size(); ++i )
            c.push_back( InterpolationClass( graph, n.in[ i ], memo ) );
        UInt32 worst = 0;
        for ( size_t i=0; i<c.size(); ++i )
            worst = c[ i ] > worst ? c[ i ] : worst;
        if ( 0 == worst )
            result = 0;                                     // a function of values that are the same for every vertex and pixel
        else
        if ( 2 != worst )
        {
            // an affine function of the attributes stays affine through these ops, under the conditions on the operands
            const CORE::CString& op = n.op;
            if ( "add" == op || "sub" == op || "negate" == op || "oneMinus" == op || "swizzle" == op || "append" == op )
                result = 1;
            else
            if ( "mul" == op )
                result = 0 == c[ 0 ] || 0 == c[ 1 ] ? 1 : 2;
            else
            if ( "div" == op )
                result = 0 == c[ 1 ] ? 1 : 2;
            else
            if ( "dot" == op )
                result = 0 == c[ 0 ] || 0 == c[ 1 ] ? 1 : 2;
            else
            if ( "lerp" == op )
                result = 0 == c[ 2 ] ? 1 : 2;
        }
    }
    memo[ node ] = result;
    return result;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::TexCoord( UInt32 set )
{GUCEF_TRACE;

    // a texture coordinate of the pixel stage that the material customises (UMaterial::NumCustomizedUVs, the input CustomizedUVs<set>):
    // the engine computes it per vertex and interpolates it. It is lowered here as the expression itself with the mesh coordinates
    // as its input, evaluated per pixel, which is the same value when the expression is affine in the mesh coordinates and
    // vertex colours; any other expression is refused by name.
    if ( m_isPixelStage && set < m_material.numCustomizedUVs && set < 8 )
    {
        const CORE::CString input = "CustomizedUVs" + CORE::UInt32ToString( set );
        const CORE::CString key = CORE::UInt32ToString( set );
        TNodeCache::const_iterator cached = m_customizedUVs.find( key );
        if ( cached != m_customizedUVs.end() )
        {
            if ( (*cached).second != -2 )
                return (*cached).second;
        }
        else
        {
            const bool outerSet = m_attributeSet;
            m_isPixelStage = false;
            const Int32 customized = MaterialInput( input );
            m_isPixelStage = true;
            m_attributeSet = outerSet;
            Int32 result = customized;
            if ( customized >= 0 )
            {
                GUCEF::map< Int32, UInt32 > memo;
                if ( 2 == InterpolationClass( *m_graph, customized, memo ) )
                {
                    Unsupported( "the customized texture coordinate " + CORE::UInt32ToString( set ) + " (" + input + " is not an affine function of the mesh texture coordinates: the engine interpolates the value of the vertices, which is not the value of the pixel)" );
                    result = -1;
                }
                else
                if ( 2 != WidthOf( customized ) )
                {
                    Unsupported( "the customized texture coordinate " + CORE::UInt32ToString( set ) + " of " + CORE::UInt32ToString( WidthOf( customized ) ) + " components" );
                    result = -1;
                }
            }
            m_customizedUVs[ key ] = result;
            if ( result != -2 )
                return result;
        }
    }
    CORE::CDataNode attributes;
    attributes.SetAttribute( "set", (Int32) set );
    return m_graph->AddNode( "texCoord", GUCEF::vector< Int32 >(), 2, &attributes );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::TexelSample( Int32 frame, const N& node )
{GUCEF_TRACE;

    Int32 texture = Input( frame, node, "TextureObject", -2 );
    if ( -2 == texture )
    {
        const char* address = GUCEF_NULL;
        texture = SamplerAddress( node, address ) ? TextureObject( frame, node, address ) : -1;
    }
    else
        texture = SamplerTexture( node, texture );
    Int32 uv = IsConnected( node, "Coordinates" ) ? Input( frame, node, "Coordinates", -1 ) : TexCoord( (UInt32) Property( node, "ConstCoordinate", 0.0f ) );
    if ( texture < 0 || uv < 0 )
        return -1;
    if ( 1 == WidthOf( uv ) )
    {
        // a scalar on a coordinate input is replicated to both components (the engine casts a float1 to a wider type by replication)
        uv = Op( "append", uv, uv );
        if ( uv < 0 )
            return -1;
    }
    const CORE::CString mode = TextProperty( node, "MipValueMode", "TMVM_None" );
    CORE::CDataNode attributes;
    if ( m_isPixelStage )
    {
        // the pixel stage samples as the expression says
        if ( "TMVM_None" == mode )
        {
            attributes.SetAttribute( "mip", "default" );
            return Op( "sample2d", texture, uv, NoOperand, NoOperand, &attributes );
        }
        if ( "TMVM_MipBias" == mode || "TMVM_MipLevel" == mode )
        {
            attributes.SetAttribute( "mip", "TMVM_MipBias" == mode ? "bias" : "level" );
            return Op( "sample2d", texture, uv, InputOrConstant( frame, node, "MipValue", "ConstMipValue", 0.0f ), NoOperand, &attributes );
        }
        if ( "TMVM_Derivative" == mode && IsConnected( node, "CoordinatesDX" ) && IsConnected( node, "CoordinatesDY" ) )
        {
            attributes.SetAttribute( "mip", "grad" );
            return Op( "sample2d", texture, uv, Input( frame, node, "CoordinatesDX", -1 ), Input( frame, node, "CoordinatesDY", -1 ), &attributes );
        }
        Unsupported( "the texture sample mip mode " + mode );
        return -1;
    }
    Int32 level = -1;
    if ( "TMVM_MipLevel" == mode )
        level = InputOrConstant( frame, node, "MipValue", "ConstMipValue", 0.0f );
    else
    if ( "TMVM_None" == mode || "TMVM_MipBias" == mode )
        level = Constant( 0.0f );      // the vertex stage has no derivatives: the engine samples level 0 there
    else
    {
        Unsupported( "the texture sample mip mode " + mode );
        return -1;
    }
    attributes.SetAttribute( "mip", "level" );
    return Op( "sample2d", texture, uv, level, NoOperand, &attributes );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::UnpackNormalTexel( Int32 texel )
{GUCEF_TRACE;

    // the unpacking of the engine for a normal map (BC5 holds two channels, z is rebuilt): xy = 2 rg - 1, z = sqrt( saturate( 1 - xy . xy ) )
    CORE::CDataNode rg;
    rg.SetAttribute( "mask", "xy" );
    const Int32 packed = Op( "swizzle", texel, NoOperand, NoOperand, NoOperand, &rg );
    const Int32 xy = Op( "sub", Op( "mul", packed, Constant( 2.0f ) ), Constant( 1.0f ) );
    const Int32 z = Op( "sqrt", Op( "saturate", Op( "sub", Constant( 1.0f ), Op( "dot", xy, xy ) ) ) );
    return Op( "append", xy, z, Constant( 1.0f ) );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::TextureSample( Int32 frame, const N& node, Int32 outputIndex )
{GUCEF_TRACE;

    const Int32 texel = TexelSample( frame, node );
    if ( texel < 0 || "SAMPLERTYPE_Normal" != TextProperty( node, "SamplerType", "SAMPLERTYPE_Color" ) )
        return texel;
    if ( 4 == outputIndex )
    {
        Unsupported( "the alpha output of a texture sample of the sampler type SAMPLERTYPE_Normal (a normal map has no alpha: the engine unpacks two channels)" );
        return -1;
    }
    return UnpackNormalTexel( texel );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::Transform( Int32 frame, const N& node )
{GUCEF_TRACE;

    const bool position = "TransformPosition" == node.className;
    const CORE::CString source = TextProperty( node, "TransformSourceType", position ? "TRANSFORMPOSSOURCE_Local" : "TRANSFORMSOURCE_Tangent" );
    const CORE::CString target = TextProperty( node, "TransformType", position ? "TRANSFORMPOSSOURCE_World" : "TRANSFORM_World" );
    struct SSpace { const char* suffix; const char* space; };
    static const SSpace spaces[] = { { "_Tangent", "tangent" }, { "_Local", "local" }, { "_World", "world" }, { "_View", "view" },
                                     { "_Camera", "camera" }, { "_Instance", "instance" }, { GUCEF_NULL, GUCEF_NULL } };
    const char* from = GUCEF_NULL;
    const char* to = GUCEF_NULL;
    for ( const SSpace* s = spaces; GUCEF_NULL != s->suffix; ++s )
    {
        const CORE::CString suffix( s->suffix );
        if ( source.Length() > suffix.Length() && source.SubstrFromRange( source.Length() - suffix.Length(), source.Length() ) == suffix )
            from = s->space;
        if ( target.Length() > suffix.Length() && target.SubstrFromRange( target.Length() - suffix.Length(), target.Length() ) == suffix )
            to = s->space;
    }
    if ( GUCEF_NULL == from || GUCEF_NULL == to || ( position && ( CORE::CString( "tangent" ) == from || CORE::CString( "tangent" ) == to ) ) )
    {
        Unsupported( "the transform from " + source + " to " + target );
        return -1;
    }
    const Int32 input = Input( frame, node, "Input", -2 );
    if ( -2 == input )
    {
        Unsupported( "a transform without an input" );
        return -1;
    }
    CORE::CDataNode attributes;
    attributes.SetAttribute( "from", from );
    attributes.SetAttribute( "to", to );
    attributes.SetAttribute( "kind", position ? "position" : "vector" );
    return Op( "transform", input, NoOperand, NoOperand, NoOperand, &attributes );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::SceneInput( const N& node, bool& handled )
{GUCEF_TRACE;

    handled = true;
    const CORE::CString& c = node.className;
    CORE::CDataNode attributes;
    const GUCEF::vector< Int32 > none;
    if ( "WorldPosition" == c )
    {
        const CORE::CString offsets = TextProperty( node, "WorldPositionShaderOffset", "WPT_Default" );
        if ( "WPT_Default" == offsets ) attributes.SetAttribute( "kind", "absolute" );
        else if ( "WPT_ExcludeAllShaderOffsets" == offsets ) attributes.SetAttribute( "kind", "noOffsets" );
        else if ( "WPT_CameraRelative" == offsets ) attributes.SetAttribute( "kind", "cameraRelative" );
        else
        {
            Unsupported( "the world position kind " + offsets );
            return -1;
        }
        return m_graph->AddNode( "worldPosition", none, 3, &attributes );
    }
    if ( "ObjectPositionWS" == c || "ActorPositionWS" == c )
    {
        attributes.SetAttribute( "kind", "ObjectPositionWS" == c ? "boundsCenter" : "pivot" );
        return m_graph->AddNode( "objectPosition", none, 3, &attributes );
    }
    if ( "VertexColor" == c )
        return m_graph->AddNode( "vertexColor", none, 4 );
    if ( "ParticleColor" == c )
        return m_graph->AddNode( "particleColor", none, 4 );
    if ( "DynamicParameter" == c )
    {
        attributes.SetAttribute( "group", (Int32) Property( node, "ParameterIndex", 0.0f ) );
        return m_graph->AddNode( "dynamicParameter", none, 4, &attributes );
    }
    struct SInput { const char* className; const char* op; UInt32 width; };
    static const SInput inputs[] = {
        { "CameraPositionWS", "cameraPosition", 3 }, { "CameraVectorWS", "cameraVector", 3 }, { "VertexNormalWS", "vertexNormalWS", 3 },
        { "VertexTangentWS", "vertexTangentWS", 3 }, { "ObjectBounds", "objectBounds", 3 }, { "ObjectRadius", "objectRadius", 1 },
        { "ObjectOrientation", "objectOrientation", 3 }, { "PerInstanceRandom", "perInstanceRandom", 1 },
        { "PerInstanceFadeAmount", "perInstanceFade", 1 }, { "ParticleRandom", "particleRandom", 1 }, { GUCEF_NULL, GUCEF_NULL, 0 } };
    for ( const SInput* i = inputs; GUCEF_NULL != i->className; ++i )
        if ( c == i->className )
            return m_graph->AddNode( i->op, none, i->width );
    handled = false;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::FunctionInput( Int32 frame, const N& node )
{GUCEF_TRACE;

    const CORE::CString name = TextProperty( node, "InputName", "In" );
    const CFrame& f = m_frames[ frame ];

    // the value the call gives, in the frame of the caller
    if ( GUCEF_NULL != f.call && f.caller >= 0 )
        for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = f.call->inputs.begin(); i != f.call->inputs.end(); ++i )
            if ( (*i).second.inputName == name && (*i).second.IsConnected() )
                return LinkNode( f.caller, (*i).second );

    // else the preview: its link, else the preview value with the width of the input type
    if ( IsConnected( node, "Preview" ) )
        return Input( frame, node, "Preview", -1 );
    const CORE::CString inputType = TextProperty( node, "InputType", "FunctionInput_Vector3" );
    UInt32 count = 3;
    if ( inputType.HasSubstr( "Scalar" ) >= 0 || inputType.HasSubstr( "StaticBool" ) >= 0 ) count = 1;
    else if ( inputType.HasSubstr( "Vector2" ) >= 0 ) count = 2;
    else if ( inputType.HasSubstr( "Vector4" ) >= 0 ) count = 4;
    else if ( inputType.HasSubstr( "Vector3" ) < 0 )
    {
        Unsupported( "the function input type " + inputType + " without a value" );
        return -1;
    }
    Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    const CORE::CDataNode* preview = node.properties.FindChild( "PreviewValue" );
    if ( GUCEF_NULL != preview )
    {
        static const char* const xyzw[] = { "x", "y", "z", "w" };
        for ( UInt32 c=0; c<4; ++c )
            values[ c ] = preview->GetAttributeValue( xyzw[ c ] ).AsFloat32( 0.0f );
    }
    return Constant( values, count );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialLowering::CallOutputName( const N& node, Int32 outputIndex )
{GUCEF_TRACE;

    const CORE::CDataNode* outputs = node.properties.FindChild( "FunctionOutputs" );
    if ( GUCEF_NULL != outputs && outputIndex >= 0 && (UInt32) outputIndex < outputs->GetNrOfDirectChildNodes() )
    {
        const CORE::CDataNode* output = outputs->GetChildAtIndex( (UInt32) outputIndex )->FindChild( "Output" );
        const CORE::CDataNode* name = GUCEF_NULL != output ? output->FindChild( "OutputName" ) : GUCEF_NULL;
        if ( GUCEF_NULL != name )
            return name->GetValue().AsString();
    }
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::FrameOfCall( Int32 frame, Int32 exportIndex, const N& node, const CUnrealMaterialGraph& function )
{GUCEF_TRACE;

    for ( size_t f=0; f<m_frames.size(); ++f )
        if ( m_frames[ f ].caller == frame && m_frames[ f ].callNode == exportIndex )
            return (Int32) f;
    CFrame newFrame;
    newFrame.graph = &function;
    newFrame.call = &node;
    newFrame.caller = frame;
    newFrame.callNode = exportIndex;
    m_frames.push_back( newFrame );
    return (Int32) m_frames.size() - 1;
}

/*-------------------------------------------------------------------------*/

const CUnrealMaterialGraph::TFloatVector*
CUnrealMaterialLowering::OverrideOf( Int32 frame, const CORE::CString& parameter ) const
{GUCEF_TRACE;

    // the innermost material function instance first, as CUnrealMaterialGraphEvaluator does
    for ( Int32 f = frame; f >= 0; f = m_frames[ f ].caller )
    {
        CUnrealMaterialGraph::TOverrideMap::const_iterator i = m_frames[ f ].graph->overrides.find( parameter );
        if ( i != m_frames[ f ].graph->overrides.end() )
            return &(*i).second;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::FunctionCall( Int32 frame, Int32 exportIndex, const N& node, Int32 outputIndex )
{GUCEF_TRACE;

    const CORE::CString path = PathProperty( node, "MaterialFunction" );
    const CORE::CString outputName = CallOutputName( node, outputIndex );

    CUnrealMaterialGraph::TFunctionMap::const_iterator graph = m_material.graph.functions.find( path );
    if ( graph == m_material.graph.functions.end() )
    {
        // a function of the engine: built from the library with the inputs of the call
        const CORE::CString function = ObjectName( path );
        if ( !CUnrealEngineFunctionLibrary::IsKnown( function ) )
        {
            Unsupported( "the engine function " + function );
            return -1;
        }
        CUnrealEngineFunctionLibrary::TInputMap inputs;
        for ( CUnrealMaterialGraph::TLinkMap::const_iterator i = node.inputs.begin(); i != node.inputs.end(); ++i )
            if ( (*i).second.IsConnected() )
            {
                const Int32 value = LinkNode( frame, (*i).second );
                if ( value < 0 )
                    return -1;
                inputs[ (*i).second.inputName.Lowercase() ] = value;
            }
        Int32 result = -1;
        if ( !CUnrealEngineFunctionLibrary::Build( function, inputs, outputName, *m_graph, result ) )
        {
            Unsupported( "the engine function " + function + " with these inputs or the output " + outputName );
            return -1;
        }
        return result;
    }

    // a function of the pack: its output of that name, lowered in the frame of this call
    const CUnrealMaterialGraph& functionGraph = (*graph).second;
    const Int32 inner = FrameOfCall( frame, exportIndex, node, functionGraph );
    for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = functionGraph.nodes.begin(); n != functionGraph.nodes.end(); ++n )
    {
        if ( "FunctionOutput" != (*n).second.className )
            continue;
        const CORE::CString thisName = TextProperty( (*n).second, "OutputName", "Result" );
        if ( !outputName.IsNULLOrEmpty() && thisName != outputName )
            continue;
        return Node( inner, (*n).first, 0 );
    }
    Unsupported( "the output " + outputName + " of the function " + path );
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::Expression( Int32 frame, const N& node, Int32 outputIndex )
{GUCEF_TRACE;

    const CORE::CString& c = node.className;
    if ( GUCEF_NULL != m_landscapeLayer )
    {
        bool isLandscape = false;
        const Int32 landscape = LandscapeExpression( frame, node, isLandscape );
        if ( isLandscape )
            return landscape;
    }
    const Float32 twoPi = 2.0f * MATH::CTMathConstants< Float32 >::Pi();

    // arithmetic with the constants of the expression for inputs that are not connected
    struct SBinary { const char* name; const char* op; Float32 constA; Float32 constB; };
    static const SBinary binaries[] = {
        { "Add", "add", 0.0f, 1.0f }, { "Subtract", "sub", 1.0f, 1.0f }, { "Multiply", "mul", 0.0f, 1.0f },
        { "Divide", "div", 1.0f, 2.0f }, { "Min", "min", 0.0f, 1.0f }, { "Max", "max", 0.0f, 1.0f }, { GUCEF_NULL, GUCEF_NULL, 0.0f, 0.0f } };
    for ( const SBinary* op = binaries; GUCEF_NULL != op->name; ++op )
        if ( c == op->name )
            return Op( op->op, InputOrConstant( frame, node, "A", "ConstA", op->constA ), InputOrConstant( frame, node, "B", "ConstB", op->constB ) );
    struct SUnary { const char* name; const char* op; };
    static const SUnary unaries[] = {
        { "OneMinus", "oneMinus" }, { "Saturate", "saturate" }, { "Abs", "abs" }, { "Frac", "frac" }, { "Floor", "floor" },
        { "Ceil", "ceil" }, { "Round", "round" }, { "SquareRoot", "sqrt" }, { "Sign", "sign" }, { "Exponential", "exp" },
        { "Exponential2", "exp2" }, { "Logarithm2", "log2" }, { "Arcsine", "asin" }, { "Arccosine", "acos" }, { "Arctangent", "atan" },
        { "ArcsineFast", "asin" }, { "ArccosineFast", "acos" }, { "ArctangentFast", "atan" }, { GUCEF_NULL, GUCEF_NULL } };
    for ( const SUnary* op = unaries; GUCEF_NULL != op->name; ++op )
        if ( c == op->name )
            return Op( op->op, InputOrConstant( frame, node, "Input", GUCEF_NULL, 0.0f ) );

    if ( "Power" == c )
        return Op( "pow", InputOrConstant( frame, node, "Base", GUCEF_NULL, 0.0f ), InputOrConstant( frame, node, "Exponent", "ConstExponent", 2.0f ) );
    if ( "Fmod" == c )
        return Op( "fmod", InputOrConstant( frame, node, "A", GUCEF_NULL, 0.0f ), InputOrConstant( frame, node, "B", GUCEF_NULL, 1.0f ) );
    if ( "Arctangent2" == c || "Arctangent2Fast" == c )
        return Op( "atan2", InputOrConstant( frame, node, "Y", GUCEF_NULL, 0.0f ), InputOrConstant( frame, node, "X", GUCEF_NULL, 1.0f ) );
    if ( "Step" == c )
        return Op( "step", InputOrConstant( frame, node, "Y", "ConstY", 0.0f ), InputOrConstant( frame, node, "X", "ConstX", 1.0f ) );
    if ( "LinearInterpolate" == c )
        return Op( "lerp", InputOrConstant( frame, node, "A", "ConstA", 0.0f ), InputOrConstant( frame, node, "B", "ConstB", 1.0f ),
                   InputOrConstant( frame, node, "Alpha", "ConstAlpha", 0.5f ) );
    if ( "SmoothStep" == c )
        return Op( "smoothstep", InputOrConstant( frame, node, "Min", "ConstMin", 0.0f ), InputOrConstant( frame, node, "Max", "ConstMax", 1.0f ),
                   InputOrConstant( frame, node, "Value", "ConstValue", 0.0f ) );
    if ( "Clamp" == c )
    {
        const Int32 input = InputOrConstant( frame, node, "Input", GUCEF_NULL, 0.0f );
        const Int32 low = InputOrConstant( frame, node, "Min", "MinDefault", 0.0f );
        const Int32 high = InputOrConstant( frame, node, "Max", "MaxDefault", 1.0f );
        const CORE::CString mode = TextProperty( node, "ClampMode", "CMODE_Clamp" );
        if ( "CMODE_ClampMin" == mode )
            return Op( "max", input, low );
        if ( "CMODE_ClampMax" == mode )
            return Op( "min", input, high );
        return Op( "clamp", input, low, high );
    }
    if ( "AppendVector" == c )
        return Op( "append", InputOrConstant( frame, node, "A", GUCEF_NULL, 0.0f ), InputOrConstant( frame, node, "B", GUCEF_NULL, 0.0f ) );
    if ( "ComponentMask" == c )
    {
        CUnrealMaterialGraph::SLink mask;
        mask.masked = true;
        static const char* const flags[] = { "R", "G", "B", "A" };
        for ( UInt32 i=0; i<4; ++i )
            mask.components[ i ] = BoolProperty( node, flags[ i ], false );
        return ApplyMask( InputOrConstant( frame, node, "Input", GUCEF_NULL, 0.0f ), mask );
    }
    if ( "DotProduct" == c )
        return Op( "dot", InputOrConstant( frame, node, "A", GUCEF_NULL, 0.0f ), InputOrConstant( frame, node, "B", GUCEF_NULL, 0.0f ) );
    if ( "CrossProduct" == c )
        return Op( "cross", InputOrConstant( frame, node, "A", GUCEF_NULL, 0.0f ), InputOrConstant( frame, node, "B", GUCEF_NULL, 0.0f ) );
    if ( "Distance" == c )
        return Op( "distance", InputOrConstant( frame, node, "A", GUCEF_NULL, 0.0f ), InputOrConstant( frame, node, "B", GUCEF_NULL, 0.0f ) );
    if ( "Length" == c || "Normalize" == c )
    {
        const char* input = node.inputs.find( "VectorInput" ) != node.inputs.end() ? "VectorInput" : "Input";
        return Op( "Length" == c ? "length" : "normalize", InputOrConstant( frame, node, input, GUCEF_NULL, 0.0f ) );
    }
    if ( "Sine" == c || "Cosine" == c )
    {
        Int32 input = InputOrConstant( frame, node, "Input", GUCEF_NULL, 0.0f );
        const Float32 period = Property( node, "Period", 1.0f );
        if ( period > 0.0f )
            input = Op( "mul", input, Constant( twoPi / period ) );
        return Op( "Sine" == c ? "sin" : "cos", input );
    }
    if ( "If" == c )
    {
        if ( !IsConnected( node, "AGreaterThanB" ) || !IsConnected( node, "ALessThanB" ) )
        {
            Unsupported( "an If expression whose results are not connected" );
            return -1;
        }
        const Int32 greater = Input( frame, node, "AGreaterThanB", -1 );
        const Int32 less = Input( frame, node, "ALessThanB", -1 );
        // without AEqualsB the engine picks AGreaterThanB for A >= B: the equal branch is the greater one, threshold 0
        const bool hasEquals = IsConnected( node, "AEqualsB" );
        const Int32 equal = hasEquals ? Input( frame, node, "AEqualsB", -1 ) : greater;
        CORE::CDataNode attributes;
        attributes.SetAttribute( "threshold", hasEquals ? Property( node, "EqualsThreshold", 0.00001f ) : 0.0f );
        const Int32 a = InputOrConstant( frame, node, "A", GUCEF_NULL, 0.0f );
        const Int32 b = InputOrConstant( frame, node, "B", "ConstB", 0.0f );
        if ( a < 0 || b < 0 || greater < 0 || equal < 0 || less < 0 )
            return -1;
        GUCEF::vector< Int32 > operands;
        operands.push_back( a ); operands.push_back( b ); operands.push_back( greater ); operands.push_back( equal ); operands.push_back( less );
        GUCEF::vector< UInt32 > widths;
        for ( size_t i=0; i<operands.size(); ++i )
            widths.push_back( WidthOf( operands[ i ] ) );
        const UInt32 width = MATERIAL::CMaterialGraph::WidthOf( "if", widths, attributes );
        if ( 0 == width )
        {
            Unsupported( "operands with component counts that do not match (if)" );
            return -1;
        }
        return m_graph->AddNode( "if", operands, width, &attributes );
    }

    // constants and parameters
    if ( "Constant" == c )
        return Constant( Property( node, "R", 0.0f ) );
    if ( "Constant2Vector" == c )
    {
        const Float32 values[ 2 ] = { Property( node, "R", 0.0f ), Property( node, "G", 0.0f ) };
        return Constant( values, 2 );
    }
    if ( "Constant3Vector" == c || "Constant4Vector" == c )
    {
        Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        ColourProperty( node, "Constant", values );
        return Constant( values, "Constant3Vector" == c ? 3 : 4 );
    }
    if ( "ScalarParameter" == c || "VectorParameter" == c )
        return Parameter( frame, node );
    if ( "CollectionParameter" == c )
        return CollectionParameter( node );
    if ( "StaticBool" == c || "StaticBoolParameter" == c )
        return Constant( SwitchValue( node, frame ) ? 1.0f : 0.0f );
    if ( "StaticSwitchParameter" == c || "StaticSwitch" == c )
    {
        bool value = false;
        if ( "StaticSwitch" == c )
        {
            if ( !StaticValue( frame, node, "Value", value ) )
                return -1;
        }
        else
            value = SwitchValue( node, frame );
        const char* input = value ? "A" : "B";
        if ( !IsConnected( node, input ) )
        {
            Unsupported( "a static switch whose chosen input is not connected" );
            return -1;
        }
        return Input( frame, node, input, -1 );
    }
    if ( "FeatureLevelSwitch" == c )
    {
        const CUnrealMaterialGraph::SLink* chosen = FeatureLevelLink( node );
        if ( GUCEF_NULL == chosen )
        {
            Unsupported( "a feature level switch whose input for SM5 and whose Default input are not connected" );
            return -1;
        }
        return LinkNode( frame, *chosen );
    }
    if ( "Reroute" == c || "NamedRerouteDeclaration" == c )
        return Input( frame, node, "Input", -1 );
    if ( "NamedRerouteUsage" == c )
    {
        const Int32 declaration = m_frames[ frame ].graph->FindNamedReroute( node );
        if ( declaration >= 0 )
            return Node( frame, declaration, 0 );
        Unsupported( "a named reroute without its declaration" );
        return -1;
    }

    // the scene, the vertex and time
    bool handled = false;
    const Int32 scene = SceneInput( node, handled );
    if ( handled )
        return scene;
    if ( "Time" == c )
    {
        CORE::CDataNode attributes;
        attributes.SetAttribute( "kind", BoolProperty( node, "bIgnorePause", false ) ? "real" : "game" );
        Int32 time = m_graph->AddNode( "time", GUCEF::vector< Int32 >(), 1, &attributes );
        const Float32 period = Property( node, "Period", 0.0f );
        if ( BoolProperty( node, "bOverride_Period", false ) && period > 0.0f )
            time = Op( "fmod", time, Constant( period ) );
        return time;
    }
    if ( "TextureCoordinate" == c )
    {
        if ( BoolProperty( node, "UnMirrorU", false ) || BoolProperty( node, "UnMirrorV", false ) )
        {
            Unsupported( "the unmirrored texture coordinate" );
            return -1;
        }
        const Int32 uv = TexCoord( (UInt32) Property( node, "CoordinateIndex", 0.0f ) );
        if ( uv < 0 )
            return -1;
        const Float32 tiling[ 2 ] = { Property( node, "UTiling", 1.0f ), Property( node, "VTiling", 1.0f ) };
        if ( 1.0f == tiling[ 0 ] && 1.0f == tiling[ 1 ] )
            return uv;
        return Op( "mul", uv, Constant( tiling, 2 ) );
    }
    if ( "Panner" == c )
    {
        const Int32 uv = IsConnected( node, "Coordinate" ) ? Input( frame, node, "Coordinate", -1 ) : TexCoord( (UInt32) Property( node, "ConstCoordinate", 0.0f ) );
        CORE::CDataNode gameTime;
        gameTime.SetAttribute( "kind", "game" );
        const Int32 time = IsConnected( node, "Time" ) ? Input( frame, node, "Time", -1 ) : m_graph->AddNode( "time", GUCEF::vector< Int32 >(), 1, &gameTime );
        const Float32 speedValues[ 2 ] = { Property( node, "SpeedX", 0.0f ), Property( node, "SpeedY", 0.0f ) };
        const Int32 speed = IsConnected( node, "Speed" ) ? Input( frame, node, "Speed", -1 ) : Constant( speedValues, 2 );
        Int32 panned = Op( "add", uv, Op( "mul", speed, time ) );
        if ( BoolProperty( node, "bFractionalPart", false ) )
            panned = Op( "frac", panned );
        return panned;
    }
    if ( "RotateAboutAxis" == c )
    {
        // the angle input is in turns of Period: angle * 2 pi / Period radians
        const Float32 period = Property( node, "Period", 1.0f );
        if ( !( period > 0.0f ) )
        {
            Unsupported( "a RotateAboutAxis with a period that is not positive" );
            return -1;
        }
        const Int32 angle = Op( "mul", InputOrConstant( frame, node, "RotationAngle", GUCEF_NULL, 0.0f ), Constant( twoPi / period ) );
        return Op( "rotateAboutAxis", InputOrConstant( frame, node, "NormalizedRotationAxis", GUCEF_NULL, 0.0f ), angle,
                   InputOrConstant( frame, node, "PivotPoint", GUCEF_NULL, 0.0f ), InputOrConstant( frame, node, "Position", GUCEF_NULL, 0.0f ) );
    }
    if ( "Transform" == c || "TransformPosition" == c )
        return Transform( frame, node );
    if ( "SphereMask" == c )
    {
        // saturate( ( 1 - distance( A, B ) / max( Radius, 0.00001 ) ) / max( 1 - Hardness * 0.01, 0.00001 ) ): the op takes the hardness in 0..1
        if ( !IsConnected( node, "A" ) || !IsConnected( node, "B" ) )
        {
            Unsupported( "a SphereMask without its inputs A and B" );
            return -1;
        }
        const Int32 radius = Op( "max", InputOrConstant( frame, node, "Radius", "AttenuationRadius", 256.0f ), Constant( 0.00001f ) );
        const Int32 hardness = Op( "mul", InputOrConstant( frame, node, "Hardness", "HardnessPercent", 100.0f ), Constant( 0.01f ) );
        return Op( "sphereMask", Input( frame, node, "A", -1 ), Input( frame, node, "B", -1 ), radius, hardness );
    }
    if ( "BumpOffset" == c )
    {
        // UMaterialExpressionBumpOffset (class documentation): Coordinate + Eye.xy * ( Height - ReferencePlane ) * HeightRatio, Eye the
        // camera vector in tangent space (the offset is added to texture coordinates, whose axes are the tangent and bitangent).
        // HeightRatioInput supersedes the HeightRatio property. The documented default of the reference plane is 0.5. A package
        // stores a property only when it differs from the engine default and no public page states the default of HeightRatio
        // (the material expression page names 0.02 to 0.1 as typical values only): without a stored HeightRatio or an input the
        // ratio is unknown and the expression is refused by name.
        if ( !IsConnected( node, "Height" ) )
        {
            Unsupported( "a BumpOffset without its Height input" );
            return -1;
        }
        if ( GUCEF_NULL == node.properties.FindChild( "HeightRatio" ) && !IsConnected( node, "HeightRatioInput" ) )
        {
            Unsupported( "a BumpOffset without a stored HeightRatio and without a HeightRatioInput (the package omits the engine default of the ratio and no public Epic documentation states it)" );
            return -1;
        }
        const Int32 coordinate = IsConnected( node, "Coordinate" ) ? Input( frame, node, "Coordinate", -1 ) : TexCoord( (UInt32) Property( node, "ConstCoordinate", 0.0f ) );
        Int32 height = Input( frame, node, "Height", -1 );
        if ( coordinate < 0 || height < 0 )
            return -1;
        if ( WidthOf( height ) > 1 )
        {
            // the height is a scalar: the first component of a colour
            CORE::CDataNode first;
            first.SetAttribute( "mask", "x" );
            height = Op( "swizzle", height, NoOperand, NoOperand, NoOperand, &first );
        }
        const GUCEF::vector< Int32 > none;
        CORE::CDataNode toTangent;
        toTangent.SetAttribute( "from", "world" );
        toTangent.SetAttribute( "to", "tangent" );
        toTangent.SetAttribute( "kind", "vector" );
        const Int32 eye = Op( "transform", m_graph->AddNode( "cameraVector", none, 3 ), NoOperand, NoOperand, NoOperand, &toTangent );
        CORE::CDataNode xy;
        xy.SetAttribute( "mask", "xy" );
        const Int32 eyeXY = Op( "swizzle", eye, NoOperand, NoOperand, NoOperand, &xy );
        const Int32 offset = Op( "mul", Op( "sub", height, Constant( Property( node, "ReferencePlane", 0.5f ) ) ), InputOrConstant( frame, node, "HeightRatioInput", "HeightRatio", 0.0f ) );
        return Op( "add", coordinate, Op( "mul", eyeXY, offset ) );
    }
    if ( "Fresnel" == c )
    {
        // UMaterialExpressionFresnel (class documentation: the output is pow( 1 - max( Normal dot Camera, 0 ), Exponent ); a base
        // reflect fraction of 1 disables the effect): BaseReflectFraction + ( 1 - BaseReflectFraction ) * pow( 1 - max( 0, dot( Normal, CameraVector ) ), Exponent ).
        // ExponentIn and BaseReflectFractionIn supersede the properties. A package stores the exponent and the base only when
        // they differ from the engine default, 5.0 and 0.04: the stored exponents of real packages never hold 5 and the
        // stored bases never hold 0.04.
        // The normal is the pixel normal when it is not connected, which the runtime pixel stage does not have (named by Finish()).
        const GUCEF::vector< Int32 > none;
        const Int32 normal = IsConnected( node, "Normal" ) ? Input( frame, node, "Normal", -1 ) : m_graph->AddNode( "pixelNormalWS", none, 3 );
        const Int32 camera = m_graph->AddNode( "cameraVector", none, 3 );
        const Int32 facing = Op( "max", Op( "dot", normal, camera ), Constant( 0.0f ) );
        const Int32 exponent = InputOrConstant( frame, node, "ExponentIn", "Exponent", 5.0f );
        const Int32 base = InputOrConstant( frame, node, "BaseReflectFractionIn", "BaseReflectFraction", 0.04f );
        const Int32 power = Op( "pow", Op( "sub", Constant( 1.0f ), facing ), exponent );
        return Op( "add", Op( "mul", power, Op( "sub", Constant( 1.0f ), base ) ), base );
    }
    if ( "Desaturation" == c )
    {
        // lerp( colour, dot( colour, LuminanceFactors ), Fraction )
        const Int32 colour = InputOrConstant( frame, node, "Input", GUCEF_NULL, 0.0f );
        if ( colour >= 0 && 3 != WidthOf( colour ) )
        {
            Unsupported( "a Desaturation of a value that is not a colour of three components" );
            return -1;
        }
        Float32 factors[ 4 ] = { 0.3f, 0.59f, 0.11f, 0.0f };
        ColourProperty( node, "LuminanceFactors", factors );
        return Op( "lerp", colour, Op( "dot", colour, Constant( factors, 3 ) ), InputOrConstant( frame, node, "Fraction", GUCEF_NULL, 1.0f ) );
    }
    if ( "DDX" == c || "DDY" == c )
    {
        if ( !m_isPixelStage )
        {
            Unsupported( "the expression " + c + " in the world position offset (the vertex stage has no derivatives)" );
            return -1;
        }
        return Op( "DDX" == c ? "ddx" : "ddy", InputOrConstant( frame, node, "Value", GUCEF_NULL, 0.0f ) );
    }
    if ( "TwoSidedSign" == c )
    {
        if ( !m_isPixelStage )
        {
            Unsupported( "the expression TwoSidedSign in the world position offset (the side of a face is known per pixel)" );
            return -1;
        }
        return m_graph->AddNode( "twoSidedSign", GUCEF::vector< Int32 >(), 1 );
    }

    // the opaque scene seen by a translucent surface: PixelDepth and SceneDepth are the distance along the view axis (the w of the clip position) in
    // the unit of the world, DepthFade is Opacity * saturate( ( SceneDepth - PixelDepth ) / FadeDistance ), SceneColor is the colour of the scene
    // without the exposure of the camera; the UVs of SceneDepth and SceneColor are viewport UVs, the origin at the upper left corner
    if ( "PixelDepth" == c || "SceneDepth" == c || "SceneColor" == c || "DepthFade" == c )
    {
        if ( !m_isPixelStage )
        {
            Unsupported( "the expression " + c + " in the world position offset (the scene is read per pixel)" );
            return -1;
        }
        if ( "PixelDepth" == c )
            return m_graph->AddNode( "pixelDepth", GUCEF::vector< Int32 >(), 1 );
        if ( "DepthFade" == c )
            return Op( "depthFade", InputOrConstant( frame, node, "InOpacity", "OpacityDefault", 1.0f ), InputOrConstant( frame, node, "FadeDistance", "FadeDistanceDefault", 100.0f ) );
        const CORE::CString inputMode = TextProperty( node, "InputMode", "Coordinates" );
        if ( inputMode.HasSubstr( "OffsetFraction" ) >= 0 || "1" == inputMode )
        {
            Unsupported( "the expression " + c + " with the input mode OffsetFraction (the offset as a fraction of the viewport is relative to the pixel, the runtime reads the scene at coordinates)" );
            return -1;
        }
        GUCEF::vector< Int32 > noOperands;
        if ( !IsConnected( node, "Input" ) )
            return m_graph->AddNode( "SceneDepth" == c ? "sceneDepth" : "sceneColor", noOperands, "SceneDepth" == c ? 1 : 3 );
        const Int32 viewportUv = Input( frame, node, "Input", -1 );
        if ( viewportUv < 0 )
            return -1;
        if ( WidthOf( viewportUv ) < 2 )
        {
            Unsupported( "the expression " + c + " with a UV of one component" );
            return -1;
        }
        // the runtime reads the scene at the position of the viewport with the origin at the lower left corner: v = 1 - v
        CORE::CDataNode maskX, maskY;
        maskX.SetAttribute( "mask", "x" );
        maskY.SetAttribute( "mask", "y" );
        const Int32 u = Op( "swizzle", viewportUv, NoOperand, NoOperand, NoOperand, &maskX );
        const Int32 v = Op( "oneMinus", Op( "swizzle", viewportUv, NoOperand, NoOperand, NoOperand, &maskY ) );
        const Int32 uv = Op( "append", u, v );
        if ( uv < 0 )
            return -1;
        GUCEF::vector< Int32 > uvOperand;
        uvOperand.push_back( uv );
        return m_graph->AddNode( "SceneDepth" == c ? "sceneDepth" : "sceneColor", uvOperand, "SceneDepth" == c ? 1 : 3 );
    }

    // the inputs the pixel stage of the runtime does not have: named, never replaced
    static const char* const sceneInputs[] = { "PixelNormalWS", "ReflectionVectorWS", "SceneTexture",
                                               "ScreenPosition", "DitherTemporalAA", "ViewSize", "EyeAdaptation", "EyeAdaptationInverse",
                                               "SkyAtmosphereLightDirection", "SkyAtmosphereLightIlluminance", "DistanceToNearestSurface",
                                               "DistanceFieldGradient", "PreSkinnedPosition", "PreSkinnedNormal", GUCEF_NULL };
    for ( const char* const* i = sceneInputs; GUCEF_NULL != *i; ++i )
        if ( c == *i )
        {
            Unsupported( "the expression " + c + " (the material graph state of the runtime does not have this input)" );
            return -1;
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
        {
            Unsupported( "the output " + CORE::Int32ToString( outputIndex ) + " of the expression " + c );
            return -1;
        }
        CUnrealMaterialGraph::TLinkMap::const_iterator bundle = node.inputs.find( "MaterialAttributes" );
        if ( bundle == node.inputs.end() )
            return AttributeDefault( attribute );
        return AttributeOf( frame, (*bundle).second, attribute );
    }

    // textures
    if ( "TextureObject" == c || "TextureObjectParameter" == c )
        return TextureObject( frame, node );
    if ( "TextureSample" == c || "TextureSampleParameter2D" == c )
        return TextureSample( frame, node, outputIndex );

    // functions and attribute bundles
    if ( "MaterialFunctionCall" == c )
    {
        Int32 exportIndex = -1;
        for ( CUnrealMaterialGraph::TNodeMap::const_iterator i = m_frames[ frame ].graph->nodes.begin(); i != m_frames[ frame ].graph->nodes.end(); ++i )
            if ( &(*i).second == &node )
                exportIndex = (*i).first;
        return FunctionCall( frame, exportIndex, node, outputIndex );
    }
    if ( "FunctionInput" == c )
        return FunctionInput( frame, node );
    if ( "FunctionOutput" == c )
        return Input( frame, node, "A", Constant( 0.0f ) );

    if ( "CurveAtlasRowParameter" == c )
    {
        // the atlas texture sampled at ( InputTime, v of the row of the curve ), as the evaluator does; the atlas is a half float texture
        // (the importer writes every value of the RGBA16F source, the cooker keeps them) and the row is a parameter of its own: the
        // graph is shared by the instances of the master and each instance picks a row
        const CORE::CString baseName = TextProperty( node, "ParameterName", "" );
        if ( baseName.IsNULLOrEmpty() )
        {
            Unsupported( "a curve atlas row parameter without a name" );
            return -1;
        }
        const CORE::CString key = ParameterKey( frame, baseName );
        CUnrealResolvedMaterial::TScalarMap::const_iterator row = m_material.atlasRows.find( key );
        CUnrealResolvedMaterial::TTextureMap::const_iterator atlas = m_material.atlasPaths.find( key );
        if ( row == m_material.atlasRows.end() || atlas == m_material.atlasPaths.end() )
        {
            Unsupported( "the curve atlas row parameter " + key + " without the row of its curve in its atlas" );
            return -1;
        }
        CORE::CString::StringMap::const_iterator known = m_textures.find( key );
        if ( known != m_textures.end() && (*known).second != (*atlas).second )
        {
            Unsupported( "the curve atlas row parameter " + key + " with two atlases" );
            return -1;
        }
        m_textures[ key ] = (*atlas).second;
        if ( !m_graph->HasTexture( key ) )
            m_graph->AddTexture( key, "2d", false );
        const Int32 texture = m_graph->AddTextureNode( key );
        const CORE::CString rowKey = key + "@row";
        const Float32 rowDefault = (Float32) (*row).second;
        if ( 0 == m_graph->GetParameterWidth( rowKey ) )
            m_graph->AddParameter( rowKey, "float", &rowDefault, 1 );
        const TFloatVector rowValue( &rowDefault, &rowDefault + 1 );
        TValueMap::const_iterator given = m_parameterValues.find( rowKey );
        if ( given != m_parameterValues.end() && (*given).second != rowValue )
        {
            Unsupported( "the curve atlas row parameter " + key + " with two rows (material function instances)" );
            return -1;
        }
        m_parameterValues[ rowKey ] = rowValue;
        Int32 time = InputOrConstant( frame, node, "InputTime", GUCEF_NULL, 0.0f );
        if ( time < 0 )
            return -1;
        if ( WidthOf( time ) > 1 )
        {
            CORE::CDataNode first;
            first.SetAttribute( "mask", "x" );
            time = Op( "swizzle", time, NoOperand, NoOperand, NoOperand, &first );
        }
        const Int32 uv = Op( "append", time, m_graph->AddParameterNode( rowKey ) );
        CORE::CDataNode attributes;
        if ( m_isPixelStage )
        {
            attributes.SetAttribute( "mip", "default" );
            return Op( "sample2d", texture, uv, NoOperand, NoOperand, &attributes );
        }
        attributes.SetAttribute( "mip", "level" );
        return Op( "sample2d", texture, uv, Constant( 0.0f ), NoOperand, &attributes );
    }

    // expressions whose engine code is not verifiable here: named with the reason
    struct SRefused { const char* className; const char* reason; };
    static const SRefused refused[] = {
        { "Rotator", "the Epic documentation gives its Speed as the clockwise rotation speed without a unit (radians or turns per second)" },
        { "BlackBody", "no public documentation states the intensity scale of its colour; the IR black body is the Planckian chromaticity at luminance 1" },
        { "Noise", "the Epic documentation lists the properties of the noise but not its algorithm (hash and gradient tables, filter width fade); the IR noise is not bit exact to it" },
        { "Custom", "its Code property is HLSL source: the runtime shades in GLSL and has no HLSL front end, so the code is not translated; a faithful translation needs the types, intrinsics and semantics of HLSL, which are not approximated" },
        { GUCEF_NULL, GUCEF_NULL } };
    for ( const SRefused* r = refused; GUCEF_NULL != r->className; ++r )
        if ( c == r->className )
        {
            Unsupported( "the expression " + c + " (" + r->reason + ")" );
            return -1;
        }
    Unsupported( "the expression " + c );
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The layers of a stack in order: the first, then every visible one */
static void
VisibleLayers( const CUnrealResolvedMaterial::SLayerStack& stack, GUCEF::vector< UInt32 >& order )
{GUCEF_TRACE;

    order.clear();
    for ( UInt32 i=0; i<(UInt32) stack.layers.size(); ++i )
        if ( stack.IsVisible( i ) )
            order.push_back( i );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::OutputLinkOf( const CUnrealMaterialGraph& function, const CORE::CString& path, CUnrealMaterialGraph::SLink& link )
{GUCEF_TRACE;

    Int32 found = -1;
    for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = function.nodes.begin(); n != function.nodes.end(); ++n )
        if ( "FunctionOutput" == (*n).second.className )
        {
            if ( found >= 0 )
                return Unsupported( "the layer or blend function " + ObjectName( path ) + " with several outputs (the engine output of a layer function is not verified)" );
            found = (*n).first;
        }
    if ( found < 0 )
        return Unsupported( "the layer or blend function " + ObjectName( path ) + " without an output" );
    link = CUnrealMaterialGraph::SLink();
    link.node = found;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::FrameOfStack( Int32 caller, Int32 exportIndex, Int32 kind, Int32 index, UInt32 level, const CUnrealResolvedMaterial::SLayerStack& stack, const CUnrealMaterialGraph& function )
{GUCEF_TRACE;

    for ( size_t f=0; f<m_frames.size(); ++f )
        if ( m_frames[ f ].caller == caller && m_frames[ f ].callNode == exportIndex && m_frames[ f ].kind == kind && m_frames[ f ].index == index )
            return (Int32) f;
    CFrame frame;
    frame.graph = &function;
    frame.caller = caller;
    frame.callNode = exportIndex;
    frame.kind = kind;
    frame.index = index;
    frame.level = level;
    frame.stack = &stack;
    m_frames.push_back( frame );
    return (Int32) m_frames.size() - 1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::LayerStackAttribute( Int32 frame, Int32 exportIndex, const N& node, const CORE::CString& attribute )
{GUCEF_TRACE;

    const CORE::CString key = CORE::Int32ToString( frame ) + ":" + CORE::Int32ToString( exportIndex );
    TStackMap::const_iterator known = m_stacks.find( key );
    if ( known == m_stacks.end() )
    {
        // the stack of the instance chain, else the default stack of the expression
        CUnrealResolvedMaterial::SLayerStack stack = m_material.layerStack;
        if ( stack.IsEmpty() )
        {
            const CORE::CDataNode* defaults = node.properties.FindChild( "DefaultLayers" );
            if ( GUCEF_NULL == defaults || !CUnrealResolvedMaterial::ReadLayerStack( *defaults, stack ) )
            {
                Unsupported( "a material layer stack without layers (no instance of the chain sets one and the expression holds none)" );
                return -1;
            }
        }
        known = m_stacks.insert( TStackMap::value_type( key, stack ) ).first;
    }
    const CUnrealResolvedMaterial::SLayerStack& stack = (*known).second;
    GUCEF::vector< UInt32 > order;
    VisibleLayers( stack, order );
    for ( size_t o=0; o<order.size(); ++o )
    {
        const CORE::CString& layer = stack.layers[ order[ o ] ];
        const CORE::CString* blend = o > 0 && order[ o ] - 1 < stack.blends.size() ? &stack.blends[ order[ o ] - 1 ] : GUCEF_NULL;
        if ( layer.IsNULLOrEmpty() || m_material.graph.functions.find( layer ) == m_material.graph.functions.end() )
        {
            Unsupported( "the layer " + CORE::UInt32ToString( order[ o ] ) + " of the material layer stack (" + ( layer.IsNULLOrEmpty() ? CORE::CString( "no function" ) : ObjectName( layer ) + " is not in the pack" ) + ")" );
            return -1;
        }
        if ( o > 0 && ( GUCEF_NULL == blend || blend->IsNULLOrEmpty() || m_material.graph.functions.find( *blend ) == m_material.graph.functions.end() ) )
        {
            Unsupported( "the blend of layer " + CORE::UInt32ToString( order[ o ] ) + " of the material layer stack (" + ( GUCEF_NULL == blend || blend->IsNULLOrEmpty() ? CORE::CString( "no function" ) : ObjectName( *blend ) + " is not in the pack" ) + ")" );
            return -1;
        }
    }
    return StackAttribute( frame, exportIndex, stack, (UInt32) order.size() - 1, attribute );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::StackAttribute( Int32 frame, Int32 exportIndex, const CUnrealResolvedMaterial::SLayerStack& stack, UInt32 level, const CORE::CString& attribute )
{GUCEF_TRACE;

    const CORE::CString key = CORE::CString( m_isPixelStage ? "p:" : "v:" ) + CORE::Int32ToString( frame ) + ":" + CORE::Int32ToString( exportIndex ) + ":" + CORE::UInt32ToString( level ) + ":" + attribute;
    TStackCache::const_iterator cached = m_stackCache.find( key );
    if ( cached != m_stackCache.end() )
    {
        if ( (*cached).second.isSet )
            m_attributeSet = true;
        return (*cached).second.node;
    }
    GUCEF::vector< UInt32 > order;
    VisibleLayers( stack, order );
    const bool outerSet = m_attributeSet;
    m_attributeSet = false;
    Int32 result = -1;
    if ( 0 == level )
        result = LayerAttribute( frame, exportIndex, stack, order[ 0 ], 0, attribute );
    else
    {
        // the blend function of the layer over the stack below it: its bottom input is that stack, its top input the layer
        const CORE::CString& path = stack.blends[ order[ level ] - 1 ];
        const CUnrealMaterialGraph& function = m_material.graph.functions.find( path )->second;
        CUnrealMaterialGraph::SLink output;
        if ( OutputLinkOf( function, path, output ) )
        {
            const Int32 inner = FrameOfStack( frame, exportIndex, 2, (Int32) order[ level ] - 1, level, stack, function );
            result = AttributeOf( inner, output, attribute );
        }
    }
    const bool isSet = m_attributeSet;
    m_attributeSet = outerSet || isSet;
    if ( result >= 0 )
    {
        SStackResult entry = { result, isSet };
        m_stackCache[ key ] = entry;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::LayerAttribute( Int32 frame, Int32 exportIndex, const CUnrealResolvedMaterial::SLayerStack& stack, UInt32 layer, UInt32 level, const CORE::CString& attribute )
{GUCEF_TRACE;

    const CORE::CString& path = stack.layers[ layer ];
    const CUnrealMaterialGraph& function = m_material.graph.functions.find( path )->second;
    CUnrealMaterialGraph::SLink output;
    if ( !OutputLinkOf( function, path, output ) )
        return -1;
    const Int32 inner = FrameOfStack( frame, exportIndex, 1, (Int32) layer, level, stack, function );

    return AttributeOf( inner, output, attribute );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::AttributeDefault( const CORE::CString& attribute )
{GUCEF_TRACE;

    Float32 values[ 4 ];
    const UInt32 count = CUnrealMaterialAttributes::DefaultOf( attribute, values );
    if ( count > 0 )
        return Constant( values, count );
    if ( 0 == attribute.HasSubstr( "CustomizedUVs" ) )
    {
        // a customized coordinate that is not set is the texture coordinate of its index
        CORE::CDataNode attributes;
        attributes.SetAttribute( "set", (Int32) CORE::StringToUInt32( attribute.SubstrFromRange( 13, attribute.Length() ), 0 ) );
        return m_graph->AddNode( "texCoord", GUCEF::vector< Int32 >(), 2, &attributes );
    }
    Unsupported( "the material attribute " + attribute );
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::AttributeOf( Int32 frame, const CUnrealMaterialGraph::SLink& link, const CORE::CString& attribute )
{GUCEF_TRACE;

    // the walk of CUnrealMaterialGraphEvaluator::AttributeOf, emitting nodes
    if ( !link.IsConnected() )
        return AttributeDefault( attribute );
    const N* node = m_frames[ frame ].graph->FindNode( link.node );
    if ( GUCEF_NULL == node )
    {
        Unsupported( "a link to an expression that is not there" );
        return -1;
    }
    if ( ++m_depth > MaxDepth )
    {
        --m_depth;
        Unsupported( "a graph that loops" );
        return -1;
    }
    Int32 result = -1;
    const CORE::CString& c = node->className;
    CUnrealMaterialGraph::TLinkMap::const_iterator i;
    if ( "MakeMaterialAttributes" == c )
    {
        i = node->inputs.find( attribute );
        if ( i != node->inputs.end() && (*i).second.IsConnected() )
        {
            m_attributeSet = true;
            result = LinkNode( frame, (*i).second );
        }
        else
            result = AttributeDefault( attribute );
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
            result = LinkNode( frame, *set );
        }
        else
        {
            i = node->inputs.find( "Inputs[0]" );
            result = i != node->inputs.end() ? AttributeOf( frame, (*i).second, attribute ) : AttributeDefault( attribute );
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
        if ( blend.HasSubstr( "UseA" ) >= 0 )
            result = AttributeOf( frame, linkA, attribute );
        else
        if ( blend.HasSubstr( "UseB" ) >= 0 )
            result = AttributeOf( frame, linkB, attribute );
        else
        {
            const Int32 a = AttributeOf( frame, linkA, attribute );
            const Int32 b = AttributeOf( frame, linkB, attribute );
            result = Op( "lerp", a, b, Input( frame, *node, "Alpha", Constant( 0.0f ) ) );
        }
    }
    else
    if ( "NamedRerouteUsage" == c )
    {
        const Int32 declaration = m_frames[ frame ].graph->FindNamedReroute( *node );
        if ( declaration < 0 )
            Unsupported( "a named reroute without its declaration" );
        else
        {
            CUnrealMaterialGraph::SLink declared;
            declared.node = declaration;
            result = AttributeOf( frame, declared, attribute );
        }
    }
    else
    if ( "Reroute" == c || "NamedRerouteDeclaration" == c || "FunctionOutput" == c || "GetMaterialAttributes" == c )
    {
        i = node->inputs.find( "GetMaterialAttributes" == c ? "MaterialAttributes" : ( "FunctionOutput" == c ? "A" : "Input" ) );
        result = i != node->inputs.end() ? AttributeOf( frame, (*i).second, attribute ) : AttributeDefault( attribute );
    }
    else
    if ( "FunctionInput" == c )
    {
        // the bundle of the call, else the preview; a blend function of a layer stack takes the stack below and the layer
        const CFrame f = m_frames[ frame ];
        bool done = false;
        if ( 2 == f.kind )
        {
            const CORE::CString name = TextProperty( *node, "InputName", "In" ).Lowercase();
            const bool isBottom = name.HasSubstr( "bottom" ) >= 0;
            const bool isTop = name.HasSubstr( "top" ) >= 0;
            if ( isBottom == isTop )
                Unsupported( "the input " + TextProperty( *node, "InputName", "In" ) + " of a blend function of a material layer stack (it names neither the top nor the bottom layer)" );
            else
            if ( isBottom )
                result = StackAttribute( f.caller, f.callNode, *f.stack, f.level - 1, attribute );
            else
                result = LayerAttribute( f.caller, f.callNode, *f.stack, (UInt32) f.index + 1, f.level, attribute );
            done = true;
        }
        if ( !done && GUCEF_NULL != f.call && f.caller >= 0 )
        {
            const CORE::CString name = TextProperty( *node, "InputName", "In" );
            for ( i = f.call->inputs.begin(); i != f.call->inputs.end() && !done; ++i )
                if ( (*i).second.inputName == name && (*i).second.IsConnected() )
                {
                    result = AttributeOf( f.caller, (*i).second, attribute );
                    done = true;
                }
        }
        if ( !done && 1 == f.kind && f.caller >= 0 )
        {
            // the input of a layer function is the Input pin of the stack expression, which the engine pipes to every layer
            CUnrealMaterialGraph::TNodeMap::const_iterator stackNode = m_frames[ f.caller ].graph->nodes.find( f.callNode );
            if ( stackNode != m_frames[ f.caller ].graph->nodes.end() )
            {
                i = (*stackNode).second.inputs.find( "Input" );
                if ( i != (*stackNode).second.inputs.end() && (*i).second.IsConnected() )
                {
                    result = AttributeOf( f.caller, (*i).second, attribute );
                    done = true;
                }
            }
        }
        if ( !done )
        {
            i = node->inputs.find( "Preview" );
            result = i != node->inputs.end() ? AttributeOf( frame, (*i).second, attribute ) : AttributeDefault( attribute );
        }
    }
    else
    if ( "MaterialFunctionCall" == c )
    {
        // the bundle of the output of the function of the pack that the link takes
        const CORE::CString path = PathProperty( *node, "MaterialFunction" );
        const CORE::CString outputName = CallOutputName( *node, link.outputIndex );
        CUnrealMaterialGraph::TFunctionMap::const_iterator graph = m_material.graph.functions.find( path );
        if ( graph == m_material.graph.functions.end() )
            Unsupported( "the material attributes of the engine function " + ObjectName( path ) );
        else
        {
            const Int32 inner = FrameOfCall( frame, link.node, *node, (*graph).second );
            bool hasOutput = false;
            for ( CUnrealMaterialGraph::TNodeMap::const_iterator n = (*graph).second.nodes.begin(); n != (*graph).second.nodes.end() && !hasOutput; ++n )
            {
                if ( "FunctionOutput" != (*n).second.className )
                    continue;
                const CORE::CString thisName = TextProperty( (*n).second, "OutputName", "Result" );
                if ( !outputName.IsNULLOrEmpty() && thisName != outputName )
                    continue;
                CUnrealMaterialGraph::SLink outputLink;
                outputLink.node = (*n).first;
                result = AttributeOf( inner, outputLink, attribute );
                hasOutput = true;
            }
            if ( !hasOutput )
                Unsupported( "the output " + outputName + " of the function " + path );
        }
    }
    else
    if ( "StaticSwitchParameter" == c || "StaticSwitch" == c )
    {
        // a compile time choice between two bundles: the bundle of the chosen input; the switch value is the value of the parameter
        // of the instance chain (SwitchValue), or the static bool the input of a StaticSwitch gives
        bool value = false;
        const bool known = "StaticSwitch" == c ? StaticValue( frame, *node, "Value", value ) : ( value = SwitchValue( *node, frame ), true );
        if ( known )
        {
            i = node->inputs.find( value ? "A" : "B" );
            if ( i == node->inputs.end() || !(*i).second.IsConnected() )
                Unsupported( "a static switch whose chosen input is not connected" );
            else
                result = AttributeOf( frame, (*i).second, attribute );
        }
    }
    else
    if ( "FeatureLevelSwitch" == c )
    {
        const CUnrealMaterialGraph::SLink* chosen = FeatureLevelLink( *node );
        if ( GUCEF_NULL == chosen )
            Unsupported( "a feature level switch whose input for SM5 and whose Default input are not connected" );
        else
            result = AttributeOf( frame, *chosen, attribute );
    }
    else
    if ( "MaterialAttributeLayers" == c )
        result = LayerStackAttribute( frame, link.node, *node, attribute );
    else
        Unsupported( "the material attributes of the expression " + c );
    --m_depth;
    return ApplyMask( result, link );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialLowering::MaterialInput( const CORE::CString& input )
{GUCEF_TRACE;

    // the pin, else the attribute of the bundle of the MaterialAttributes output (as CUnrealMaterialGraphEvaluator::Evaluate)
    const CUnrealMaterialGraph& graph = m_material.graph;
    CUnrealMaterialGraph::TLinkMap::const_iterator pin = graph.outputs.find( input );
    if ( pin != graph.outputs.end() && (*pin).second.IsConnected() )
        return LinkNode( 0, (*pin).second );
    if ( pin != graph.outputs.end() && (*pin).second.useConstant && (*pin).second.constantCount > 0 )
        return Constant( (*pin).second.constant, (*pin).second.constantCount );
    CUnrealMaterialGraph::TLinkMap::const_iterator bundle = graph.outputs.find( "MaterialAttributes" );
    if ( bundle == graph.outputs.end() || !(*bundle).second.IsConnected() )
        return -2;

    // an attribute no bundle sets is not given: what the walk added for it goes
    const size_t nodeCount = m_graph->nodes.size();
    m_attributeSet = false;
    const Int32 result = AttributeOf( 0, (*bundle).second, input );
    if ( result < 0 || m_attributeSet )
        return result;
    m_graph->nodes.resize( nodeCount );
    for ( TNodeCache::iterator c = m_cache.begin(); c != m_cache.end(); )
    {
        if ( (*c).second >= (Int32) nodeCount )
            m_cache.erase( c++ );
        else
            ++c;
    }
    for ( TStackCache::iterator c = m_stackCache.begin(); c != m_stackCache.end(); )
    {
        if ( (*c).second.node >= (Int32) nodeCount )
            m_stackCache.erase( c++ );
        else
            ++c;
    }
    for ( TNodeCache::iterator c = m_customizedUVs.begin(); c != m_customizedUVs.end(); )
    {
        if ( (*c).second >= (Int32) nodeCount )
            m_customizedUVs.erase( c++ );
        else
            ++c;
    }
    return -2;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::LowerOutput( const char* input, const char* output, UInt32 width, bool withDefault )
{GUCEF_TRACE;

    Int32 node = MaterialInput( input );
    if ( -2 == node )
    {
        if ( !withDefault )
            return true;
        node = AttributeDefault( input );
    }
    if ( node < 0 )
        return false;

    // a scalar is every component; a wider value gives its first components (the cast of the engine)
    const UInt32 nodeWidth = WidthOf( node );
    if ( nodeWidth != width )
    {
        static const char* const masks[] = { "x", "xy", "xyz", "xyzw" };
        static const char* const spread[] = { "x", "xx", "xxx", "xxxx" };
        if ( nodeWidth < width && 1 != nodeWidth )
            return Unsupported( CORE::CString( "the material input " ) + input + " of " + CORE::UInt32ToString( nodeWidth ) + " components" );
        CORE::CDataNode attributes;
        attributes.SetAttribute( "mask", 1 == nodeWidth ? spread[ width - 1 ] : masks[ width - 1 ] );
        node = Op( "swizzle", node, NoOperand, NoOperand, NoOperand, &attributes );
        if ( node < 0 )
            return false;
    }
    m_graph->outputs[ output ] = node;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::DecalAffects( const CORE::CString& mode, UInt32& affects )
{GUCEF_TRACE;

    typedef MATERIAL::CMaterialGraph TGraph;
    affects = TGraph::DECAL_AFFECTS_ALL;
    if ( mode.IsNULLOrEmpty() || "DBM_Translucent" == mode )
        return true;
    if ( "DBM_Stain" == mode )
        affects = TGraph::DECAL_AFFECTS_BASECOLOUR;
    else
    if ( "DBM_Normal" == mode )
        affects = TGraph::DECAL_AFFECTS_NORMAL;
    else
    if ( "DBM_Emissive" == mode || "DBM_DBuffer_Emissive" == mode )
        affects = TGraph::DECAL_AFFECTS_EMISSIVE;
    else
    if ( "DBM_AmbientOcclusion" == mode )
        affects = TGraph::DECAL_AFFECTS_OCCLUSION;
    else
    if ( "DBM_AlphaComposite" == mode || "DBM_DBuffer_AlphaComposite" == mode )
        affects = TGraph::DECAL_AFFECTS_BASECOLOUR | TGraph::DECAL_AFFECTS_NORMAL | TGraph::DECAL_AFFECTS_ROUGHNESS;
    else
    if ( "DBM_DBuffer_EmissiveAlphaComposite" == mode )
        affects = TGraph::DECAL_AFFECTS_BASECOLOUR | TGraph::DECAL_AFFECTS_EMISSIVE;
    else
    if ( mode.HasSubstr( "DBM_DBuffer_" ) == 0 )
    {
        // Color, Normal and Roughness in the name, in any combination
        const CORE::CString parts = mode.SubstrFromRange( 12, mode.Length() );
        affects = 0;
        if ( parts.HasSubstr( "Color" ) >= 0 ) affects |= TGraph::DECAL_AFFECTS_BASECOLOUR;
        if ( parts.HasSubstr( "Normal" ) >= 0 ) affects |= TGraph::DECAL_AFFECTS_NORMAL;
        if ( parts.HasSubstr( "Roughness" ) >= 0 ) affects |= TGraph::DECAL_AFFECTS_ROUGHNESS;
        return 0 != affects;
    }
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::LowerSettings( void )
{GUCEF_TRACE;

    bool ok = true;
    const CUnrealResolvedMaterial& m = m_material;
    if ( m.materialDomain.IsNULLOrEmpty() || "MD_Surface" == m.materialDomain )
        m_graph->domain = "surface";
    else
    if ( "MD_DeferredDecal" == m.materialDomain )
    {
        // a decal is drawn as projected geometry over the surface with the outputs of the graph (the decal domain of the runtime); the decal blend mode names
        // the properties of the surface the decal changes
        m_graph->domain = "decal";
        UInt32 affects = 0;
        if ( !DecalAffects( m.decalBlendMode, affects ) )
            ok = Unsupported( "the decal blend mode " + m.decalBlendMode + " (the properties of the surface it changes are not published)" );
        else
            m_graph->SetDecalAffects( affects );
    }
    else
    if ( "MD_LightFunction" == m.materialDomain )
        ok = Unsupported( "the material domain MD_LightFunction (a light function multiplies the light of a light source by the emissive colour of the material evaluated in the projection space of the light; "
                          "the lights of the runtime take no material, only a light profile: the per light evaluation of a graph is not part of the lighting state)" );
    else
        ok = Unsupported( "the material domain " + m.materialDomain + " (the runtime has the surface and the decal domain)" );

    // shading models: those the lighting state of the runtime has, the others by their IR name
    struct SName { const char* unreal; const char* ir; };
    static const SName models[] = { { "MSM_DefaultLit", "defaultLit" }, { "MSM_Unlit", "unlit" }, { "MSM_Subsurface", "subsurface" },
                                    { "MSM_TwoSidedFoliage", "twoSidedFoliage" }, { "MSM_Cloth", "cloth" }, { "MSM_SubsurfaceProfile", "subsurfaceProfile" }, { GUCEF_NULL, GUCEF_NULL } };
    static const SName refusedModels[] = { { "MSM_PreintegratedSkin", "preintegratedSkin" },
                                           { "MSM_ClearCoat", "clearCoat" }, { "MSM_Hair", "hair" }, { "MSM_Eye", "eye" },
                                           { "MSM_ThinTranslucent", "thinTranslucent" }, { "MSM_SingleLayerWater", "singleLayerWater" },
                                           { "MSM_FromMaterialExpression", "perPixel" }, { GUCEF_NULL, GUCEF_NULL } };
    const CORE::CString model = m.shadingModel.IsNULLOrEmpty() ? CORE::CString( "MSM_DefaultLit" ) : m.shadingModel;
    CORE::CString irModel;
    for ( const SName* s = models; GUCEF_NULL != s->unreal; ++s )
        if ( model == s->unreal )
            irModel = s->ir;
    m_graph->shadingModel = irModel;
    if ( irModel.IsNULLOrEmpty() )
    {
        CORE::CString name = model;
        for ( const SName* s = refusedModels; GUCEF_NULL != s->unreal; ++s )
            if ( model == s->unreal )
                name = s->ir;
        CORE::CString reason = "the lighting state of the runtime does not have it";
        if ( "hair" == name )
            reason = "the lighting state of the runtime has the model hair (its graph outputs are baseColor, roughness, specular, metallic as the scatter and customData0 as the backlit), "
                     "but the engine's assignment of the hair inputs (Scatter, Backlit, Tangent) to the material inputs is not verified against the engine source, so the hair material is not lowered";
        ok = Unsupported( "the shading model " + name + " (" + model + ": " + reason + ")" );
    }

    // the profile of the shading model subsurfaceProfile: the asset the material (or the instance that overrides it) names
    if ( "subsurfaceProfile" == irModel )
    {
        if ( m.subsurfaceProfile.IsNULLOrEmpty() )
            ok = Unsupported( "the shading model subsurfaceProfile without a subsurface profile (the material names none: what the engine renders then is not verified)" );
        else
            m_graph->subsurfaceProfile = m.subsurfaceProfile;
    }

    static const SName blends[] = { { "BLEND_Opaque", "opaque" }, { "BLEND_Masked", "masked" }, { "BLEND_Translucent", "translucent" },
                                    { "BLEND_Additive", "additive" }, { "BLEND_Modulate", "modulate" }, { "BLEND_AlphaComposite", "alphaComposite" },
                                    { "BLEND_AlphaHoldout", "alphaHoldout" }, { GUCEF_NULL, GUCEF_NULL } };
    const CORE::CString blend = m.blendMode.IsNULLOrEmpty() ? CORE::CString( "BLEND_Opaque" ) : m.blendMode;
    CORE::CString irBlend;
    for ( const SName* s = blends; GUCEF_NULL != s->unreal; ++s )
        if ( blend == s->unreal )
            irBlend = s->ir;
    m_graph->blend = irBlend;
    if ( irBlend.IsNULLOrEmpty() )
        ok = Unsupported( "the blend mode " + blend );

    m_graph->twoSided = m.twoSided;
    m_graph->opacityMaskClip = (Float32) m.opacityMaskClipValue;
    m_graph->tangentSpaceNormal = m.tangentSpaceNormal;
    if ( m.ditherOpacityMask && "masked" == m_graph->blend )
        ok = Unsupported( "the dithered opacity mask (the pixel stage of the runtime has no dither)" );
    if ( m.fullyRough && "unlit" != m_graph->shadingModel )
        ok = Unsupported( "the fully rough material (bFullyRough: the engine replaces the specular of the lighting)" );

    // lit translucency: the runtime lights a translucent surface per pixel, as TLM_SurfacePerPixelLighting
    const bool translucent = "opaque" != m_graph->blend && "masked" != m_graph->blend && !m_graph->blend.IsNULLOrEmpty();
    if ( translucent && "subsurfaceProfile" == m_graph->shadingModel )
        ok = Unsupported( "the shading model subsurfaceProfile with the blend mode " + blend + " (the engine applies the profile to opaque and masked surfaces; the translucent case is not verified)" );
    if ( translucent && "unlit" != m_graph->shadingModel && "decal" == m_graph->domain )
        m_graph->translucencyLighting = "surfacePerPixel";      // the translucency lighting mode is a setting of surfaces: a decal is drawn over the surface it covers
    else
    if ( translucent && "unlit" != m_graph->shadingModel )
    {
        const CORE::CString mode = m.translucencyLightingMode.IsNULLOrEmpty() ? CORE::CString( "TLM_VolumetricNonDirectional" ) : m.translucencyLightingMode;
        if ( "TLM_SurfacePerPixelLighting" == mode )
            m_graph->translucencyLighting = "surfacePerPixel";
        else
            ok = Unsupported( "the translucency lighting mode " + mode + " (the runtime lights translucent surfaces per pixel: TLM_SurfacePerPixelLighting; the Epic documentation describes the other modes as lighting accumulated in a volume, a blurry result of limited distance, which per pixel lighting does not reproduce)" );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CUnrealMaterialLowering::Begin( MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    graph = MATERIAL::CMaterialGraph();
    m_graph = &graph;
    m_frames.clear();
    m_cache.clear();
    m_depth = 0;
    m_isPixelStage = false;
    m_attributeSet = false;
    m_parameterValues.clear();
    m_textures.clear();
    m_unsupported.clear();
    m_stacks.clear();
    m_stackCache.clear();
    m_customizedUVs.clear();

    CFrame material;
    material.graph = &m_material.graph;
    material.call = GUCEF_NULL;
    material.caller = -1;
    material.callNode = -1;
    m_frames.push_back( material );

    graph.name = m_material.name;
    graph.source = "unreal";
    graph.unitsPerMetre = 100.0f;
    Float32 axes[ 9 ];
    GetSourceAxes( axes );
    graph.SetSourceAxes( axes );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::Finish( MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    m_graph = GUCEF_NULL;

    // the inputs the material graph state of the runtime does not have (CMaterialGraphCompiler): named, no graph
    static const char* const refused[] = { "particleColor", "particleRandom", "dynamicParameter", "pixelNormalWS", "reflectionVectorWS",
                                           "screenPosition", "dither", "sceneTexture", "pom", "viewSize",
                                           "exposure", "sunDirection", "sunIlluminance", "lightVector", "decalPosition", "custom", GUCEF_NULL };
    for ( size_t n=0; n<graph.nodes.size(); ++n )
        for ( const char* const* r = refused; GUCEF_NULL != *r; ++r )
            if ( graph.nodes[ n ].op == *r )
                Unsupported( "the input " + graph.nodes[ n ].op + " (the material graph state of the runtime does not have it)" );
    if ( !m_unsupported.empty() )
        return false;

    // the textures no node names go (the textures of an attribute no bundle sets: its nodes are rolled back)
    CORE::CString::StringSet sampled;
    for ( size_t n=0; n<graph.nodes.size(); ++n )
        if ( "textureObject" == graph.nodes[ n ].op )
            sampled.insert( graph.nodes[ n ].attributes.GetAttributeValueOrChildValueByName( "texture" ).AsString() );
    CORE::CDataNode::TDataNodeVector unsampled;
    for ( CORE::CDataNode* t = graph.textures.GetFirstChild(); GUCEF_NULL != t; t = t->GetNext() )
    {
        const CORE::CString name = t->GetAttributeValueOrChildValueByName( "name" ).AsString();
        if ( sampled.end() == sampled.find( name ) )
        {
            unsampled.push_back( t );
            m_textures.erase( name );
        }
    }
    for ( size_t u=0; u<unsampled.size(); ++u )
        GUCEF_DELETE unsampled[ u ];        // the destructor detaches the entry from the list
    // the importer binds what GetTextures() gives: only the textures the graph defines
    for ( CORE::CString::StringMap::iterator t = m_textures.begin(); t != m_textures.end(); )
    {
        if ( graph.HasTexture( (*t).first ) )
            ++t;
        else
            m_textures.erase( t++ );
    }

    CORE::CString problem;
    if ( !graph.Validate( problem ) )
        return Unsupported( "a graph the IR refuses: " + problem );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::HasWorldPositionOffset( void ) const
{GUCEF_TRACE;

    CUnrealMaterialLowering probe( m_material );
    MATERIAL::CMaterialGraph graph;
    probe.Begin( graph );
    const bool given = -2 != probe.MaterialInput( OffsetName );
    probe.m_graph = GUCEF_NULL;
    return given;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::LowerWorldPositionOffset( MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    Begin( graph );
    const Int32 offset = MaterialInput( OffsetName );
    if ( -2 == offset || offset < 0 )
    {
        Finish( graph );
        return false;
    }
    const UInt32 width = graph.nodes[ offset ].width;
    if ( 1 != width && 3 != width )
        Unsupported( "a world position offset of " + CORE::UInt32ToString( width ) + " components" );
    graph.outputs[ "worldPositionOffset" ] = offset;
    return Finish( graph );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialLowering::Lower( MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    Begin( graph );
    LowerSettings();

    // the vertex stage
    const Int32 offset = MaterialInput( OffsetName );
    if ( offset >= 0 )
    {
        const UInt32 width = graph.nodes[ offset ].width;
        if ( 1 != width && 3 != width )
            Unsupported( "a world position offset of " + CORE::UInt32ToString( width ) + " components" );
        graph.outputs[ "worldPositionOffset" ] = offset;
    }

    // the pixel stage: the inputs the engine uses with this shading model and blend mode (UMaterial::IsPropertyActive)
    m_isPixelStage = true;
    const CORE::CString& model = graph.shadingModel;
    const bool lit = "unlit" != model;
    const bool masked = "masked" == graph.blend;
    const bool translucent = !masked && "opaque" != graph.blend;
    const bool subsurfaceLike = "subsurface" == model || "twoSidedFoliage" == model || "cloth" == model;
    if ( lit )
    {
        LowerOutput( "BaseColor", "baseColor", 3, true );
        LowerOutput( "Metallic", "metallic", 1, true );
        LowerOutput( "Specular", "specular", 1, true );
        LowerOutput( "Roughness", "roughness", 1, true );
        LowerOutput( "Normal", "normal", 3, false );
        LowerOutput( "AmbientOcclusion", "ambientOcclusion", 1, true );
    }
    LowerOutput( "EmissiveColor", "emissive", 3, true );
    if ( "subsurfaceProfile" == model )
    {
        // the opacity of this model masks the scattering of the profile; the pixel stage of the runtime lights the profile without a mask
        if ( -2 != MaterialInput( "Opacity" ) )
            Unsupported( "the material input Opacity of the shading model subsurfaceProfile (it masks the scattering of the profile in the engine; the runtime has no scattering mask)" );
    }
    else
    if ( translucent || subsurfaceLike )
        LowerOutput( "Opacity", "opacity", 1, true );
    if ( masked )
        LowerOutput( "OpacityMask", "opacityMask", 1, true );
    if ( subsurfaceLike )
        LowerOutput( "SubsurfaceColor", "subsurfaceColor", 3, true );
    if ( "cloth" == model )
        LowerOutput( "ClearCoat", "customData0", 1, true );

    // the anisotropy of the lit default model (and its tangent, which only matters with an anisotropy): the pixel stage has both
    const bool isAnisotropic = "defaultLit" == model && LowerOutput( "Anisotropy", "anisotropy", 1, false ) && graph.outputs.end() != graph.outputs.find( "anisotropy" );
    if ( isAnisotropic )
        LowerOutput( "Tangent", "tangent", 3, false );

    // inputs the engine uses that the runtime does not have
    // (the customised texture coordinates are lowered where a texture coordinate reads them: TexCoord())
    static const char* const missing[] = { "Anisotropy", "Tangent", "PixelDepthOffset", GUCEF_NULL };
    for ( const char* const* i = missing; GUCEF_NULL != *i; ++i )
    {
        if ( "defaultLit" == model && ( CORE::CString( "Anisotropy" ) == *i || CORE::CString( "Tangent" ) == *i ) )
            continue;       // lowered above
        if ( -2 != MaterialInput( *i ) )
            Unsupported( CORE::CString( "the material input " ) + *i + " (the material graph state of the runtime does not have it)" );
    }
    if ( translucent && -2 != MaterialInput( "Refraction" ) )
        Unsupported( "the material input Refraction (the offset of the scene colour behind the surface that Unreal Engine computes from this pin, in the mode IOR and in the mode PixelNormalOffset, is not published; "
                     "the runtime refracts with Snell's law at the pixel normal, which is not claimed to be the same picture)" );
    return Finish( graph );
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
