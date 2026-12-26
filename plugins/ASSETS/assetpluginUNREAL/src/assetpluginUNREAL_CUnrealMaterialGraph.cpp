/*
 *  assetpluginUNREAL: The expression graph of an Unreal material or material function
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#include "assetpluginUNREAL_CUnrealMaterialGraph.h"

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#include "assetpluginUNREAL_CUnrealResolvedMaterial.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H ? */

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

static const UInt32 MaxFunctionDepth = 8;          /**< functions calling functions, deeper is a loop or not worth it */
static const UInt32 MaxInstanceDepth = 16;         /**< function instances of function instances, deeper is a loop */
static const char* const ExpressionPrefix = "MaterialExpression";

/*-------------------------------------------------------------------------*/

/** The parameter values of a material function instance; a value already in the maps (of a child instance) stays */
static void
ReadOverrides( const CORE::CDataNode& root, CUnrealMaterialGraph::TOverrideMap& overrides, CORE::CString::StringMap& textures )
{
    static const char* const arrays[] = { "ScalarParameterValues", "VectorParameterValues", "TextureParameterValues" };
    for ( UInt32 a=0; a<3; ++a )
    {
        const CORE::CDataNode* values = root.FindChild( arrays[ a ] );
        for ( UInt32 i=0; GUCEF_NULL != values && i<values->GetNrOfDirectChildNodes(); ++i )
        {
            const CORE::CDataNode* entry = values->GetChildAtIndex( i );
            const CORE::CDataNode* info = entry->FindChild( "ParameterInfo" );
            const CORE::CDataNode* nameNode = GUCEF_NULL != info ? info->FindChild( "Name" ) : entry->FindChild( "ParameterName" );
            const CORE::CDataNode* value = entry->FindChild( "ParameterValue" );
            if ( GUCEF_NULL == nameNode || GUCEF_NULL == value )
                continue;
            const CORE::CString name = nameNode->GetValue().AsString();
            if ( 2 == a )
            {
                if ( textures.find( name ) == textures.end() )
                    textures[ name ] = value->GetAttributeValue( "path" ).AsString();
                continue;
            }
            if ( overrides.find( name ) != overrides.end() )
                continue;
            CUnrealMaterialGraph::TFloatVector& out = overrides[ name ];
            if ( 0 == a )
                out.push_back( value->GetValue().AsFloat32( 0.0f ) );
            else
            {
                static const char* const rgba[] = { "r", "g", "b", "a" };
                for ( UInt32 c=0; c<4; ++c )
                    out.push_back( value->GetAttributeValue( rgba[ c ] ).AsFloat32( 3 == c ? 1.0f : 0.0f ) );
            }
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Adds the links of the decoded input structs below 'node' to 'links', arrays as "Name[i]" */
static void
CollectLinks( const CORE::CDataNode& node, const CORE::CString& prefix, CUnrealMaterialGraph::TLinkMap& links )
{
    for ( UInt32 i=0; i<node.GetNrOfDirectChildNodes(); ++i )
    {
        const CORE::CDataNode* child = node.GetChildAtIndex( i );
        CUnrealMaterialGraph::SLink link;
        CORE::CString name = child->GetName();
        if ( GUCEF_DATATYPE_ARRAY == node.GetNodeType() || node.GetAttributeValue( "type" ).AsString().HasSubstr( "ArrayProperty" ) == 0 )
            name = ( prefix.IsNULLOrEmpty() ? prefix : prefix.SubstrFromRange( 0, prefix.Length() - 1 ) ) + "[" + child->GetName() + "]";
        else
            name = prefix + child->GetName();
        if ( CUnrealMaterialGraph::LinkOf( *child, link ) )
        {
            links[ name ] = link;
            continue;
        }
        // the structs that hold an input (FunctionInputs[i].Input, Inputs[i].Input of a custom expression, ...)
        if ( child->GetNrOfDirectChildNodes() > 0 )
            CollectLinks( *child, name + ".", links );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealMaterialGraph::SLink::SLink( void )
    : node( -1 )
    , outputIndex( 0 )
    , inputName()
    , masked( false )
    , useConstant( false )
    , constantCount( 0 )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
    {
        components[ c ] = false;
        constant[ c ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraph::SLink::IsConnected( void ) const
{GUCEF_TRACE;

    return node >= 0;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialGraph::SNode::SNode( void )
    : className()
    , name()
    , properties( "properties", GUCEF_DATATYPE_OBJECT )
    , inputs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealMaterialGraph::CUnrealMaterialGraph( void )
    : path()
    , nodes()
    , outputs()
    , functions()
    , basePath()
    , overrides()
    , textureOverrides()
    , problems()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraph::IsEmpty( void ) const
{GUCEF_TRACE;

    return nodes.empty();
}

/*-------------------------------------------------------------------------*/

const CUnrealMaterialGraph::SNode*
CUnrealMaterialGraph::FindNode( Int32 exportIndex ) const
{GUCEF_TRACE;

    TNodeMap::const_iterator i = nodes.find( exportIndex );
    return i == nodes.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealMaterialGraph::FindNamedReroute( const SNode& usage ) const
{GUCEF_TRACE;

    const CORE::CDataNode* declaration = usage.properties.FindChild( "Declaration" );
    if ( GUCEF_NULL == declaration )
        return -1;
    // the object name is what follows the last separator of the path: ..._1 is not ..._10
    CORE::CString name = declaration->GetAttributeValue( "path" ).AsString();
    for ( UInt32 i=name.Length(); i>0; --i )
        if ( ':' == name[ i-1 ] || '.' == name[ i-1 ] || '/' == name[ i-1 ] )
        {
            name = name.SubstrFromRange( i, name.Length() );
            break;
        }
    for ( TNodeMap::const_iterator n = nodes.begin(); n != nodes.end(); ++n )
        if ( "NamedRerouteDeclaration" == (*n).second.className && (*n).second.name == name )
            return (*n).first;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraph::LinkOf( const CORE::CDataNode& input, SLink& link )
{GUCEF_TRACE;

    const CORE::CVariant& expression = input.GetAttributeValue( "expression" );
    const CORE::CVariant& masks = input.GetAttributeValue( "mask" );
    if ( expression.IsNULLOrEmpty() || masks.IsNULLOrEmpty() )
        return false;

    // a package index: an export is index + 1, 0 is no expression
    const Int32 index = expression.AsInt32( 0 );
    link = SLink();
    link.node = index > 0 ? index - 1 : -1;
    link.outputIndex = input.GetAttributeValue( "outputIndex" ).AsInt32( 0 );
    link.inputName = input.GetAttributeValue( "inputName" ).AsString();
    if ( "None" == link.inputName )
        link.inputName.Clear();
    link.masked = 0 != masks.AsInt32( 0 );
    static const char* const names[] = { "maskR", "maskG", "maskB", "maskA" };
    for ( UInt32 c=0; c<4; ++c )
        link.components[ c ] = 0 != input.GetAttributeValue( names[ c ] ).AsInt32( 0 );
    link.useConstant = input.GetAttributeValue( "useConstant" ).AsBool( false );
    const CORE::CString structName = input.GetAttributeValue( "struct" ).AsString();
    if ( "ColorMaterialInput" == structName )
    {
        static const char* const rgba[] = { "r", "g", "b", "a" };
        for ( UInt32 c=0; c<4; ++c )
            link.constant[ c ] = input.GetAttributeValue( rgba[ c ] ).AsFloat32( 0.0f );
        link.constantCount = 4;
    }
    else
    if ( "ScalarMaterialInput" == structName )
    {
        link.constant[ 0 ] = input.GetAttributeValue( "constant" ).AsFloat32( 0.0f );
        link.constantCount = 1;
    }
    else
    if ( "VectorMaterialInput" == structName || "Vector2MaterialInput" == structName )
    {
        static const char* const xyz[] = { "x", "y", "z" };
        link.constantCount = "VectorMaterialInput" == structName ? 3 : 2;
        for ( UInt32 c=0; c<link.constantCount; ++c )
            link.constant[ c ] = input.GetAttributeValue( xyz[ c ] ).AsFloat32( 0.0f );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraph::Read( CUnrealPackage& package, UInt32 objectExport, const CORE::CDataNode* materialRoot, const CUnrealObjectPathResolver* resolver )
{GUCEF_TRACE;

    return ReadAt( package, objectExport, materialRoot, resolver, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraph::ReadAt( CUnrealPackage& package, UInt32 objectExport, const CORE::CDataNode* materialRoot, const CUnrealObjectPathResolver* resolver, UInt32 depth )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( objectExport >= exports.size() )
        return false;
    path = package.GetExportPath( objectExport );

    // the outputs of the material
    if ( GUCEF_NULL != materialRoot )
    {
        for ( UInt32 i=0; i<materialRoot->GetNrOfDirectChildNodes(); ++i )
        {
            const CORE::CDataNode* child = materialRoot->GetChildAtIndex( i );
            SLink link;
            if ( LinkOf( *child, link ) )
            {
                // CustomizedUVs is a fixed array of 8 inputs: the elements are repeated properties, element n has the attribute "index" n (0 has none)
                CORE::CString name = child->GetName();
                if ( "CustomizedUVs" == name )
                    name += CORE::UInt32ToString( child->GetAttributeValue( "index" ).AsUInt32( 0 ) );
                outputs[ name ] = link;
            }
        }
    }

    // the expressions
    const CORE::CString prefix = ExpressionPrefix;
    for ( size_t e=0; e<exports.size(); ++e )
    {
        const CORE::CString className = package.GetClassName( exports[ e ] );
        if ( className.HasSubstr( prefix ) != 0 || "MaterialExpressionComment" == className )
            continue;
        CUnrealArchiveReader reader;
        CUnrealPropertyReader properties( package );
        SNode node;
        node.className = className.SubstrFromRange( prefix.Length(), className.Length() );
        node.name = exports[ e ].objectName;
        // the output of a material layer or layer blend function: its class derives from the function output unchanged
        if ( "MaterialLayerOutput" == node.className )
            node.className = "FunctionOutput";
        if ( !package.OpenExportRange( (UInt32) e, reader ) || !properties.ReadExport( reader, node.properties, className ) )
        {
            problems.push_back( "The expression " + node.name + " of " + path + " cannot be read" );
            continue;
        }
        CollectLinks( node.properties, CORE::CString(), node.inputs );
        nodes[ (Int32) e ] = node;
    }

    if ( GUCEF_NULL != resolver )
        ReadFunctions( *resolver, depth );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraph::ReadFunctions( const CUnrealObjectPathResolver& resolver, UInt32 depth )
{GUCEF_TRACE;

    if ( depth >= MaxFunctionDepth )
    {
        problems.push_back( "The material functions of " + path + " nest deeper than " + CORE::UInt32ToString( MaxFunctionDepth ) + " levels" );
        return false;
    }
    for ( TNodeMap::const_iterator n = nodes.begin(); n != nodes.end(); ++n )
    {
        if ( "MaterialAttributeLayers" == (*n).second.className )
        {
            // the functions of the default stack of a layer stack expression
            const CORE::CDataNode* defaults = (*n).second.properties.FindChild( "DefaultLayers" );
            CUnrealResolvedMaterial::SLayerStack stack;
            if ( GUCEF_NULL != defaults && CUnrealResolvedMaterial::ReadLayerStack( *defaults, stack ) )
            {
                for ( size_t l=0; l<stack.layers.size(); ++l )
                    AddFunction( stack.layers[ l ], resolver, depth );
                for ( size_t b=0; b<stack.blends.size(); ++b )
                    AddFunction( stack.blends[ b ], resolver, depth );
            }
            continue;
        }
        if ( "MaterialFunctionCall" != (*n).second.className )
            continue;
        const CORE::CDataNode* function = (*n).second.properties.FindChild( "MaterialFunction" );
        AddFunction( GUCEF_NULL != function ? function->GetAttributeValue( "path" ).AsString() : CORE::CString(), resolver, depth );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialGraph::AddFunction( const CORE::CString& functionPath, const CUnrealObjectPathResolver& resolver, UInt32 depth )
{GUCEF_TRACE;

    if ( functionPath.IsNULLOrEmpty() || functions.find( functionPath ) != functions.end() || functionPath.HasSubstr( "/Engine/" ) == 0 )
        return true;
    // a function instance names its parent; the expressions are those of the function at the end of the chain
    CUnrealMaterialGraph::TOverrideMap overrides;
    CORE::CString::StringMap textureOverrides;
    CORE::CString instancePath = functionPath;
    CUnrealMaterialGraph graph;
    Int32 functionExport = -1;
    bool inPack = false;
    for ( UInt32 hop=0; functionExport < 0; ++hop )
    {
        CORE::CString vfsPath;
        if ( hop >= MaxInstanceDepth || !resolver.ResolveReference( instancePath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
            break;
        inPack = true;
        CUnrealPackage package;
        if ( !package.Open( vfsPath ) )
        {
            problems.push_back( "The material function " + instancePath + " cannot be read: " + package.GetError() );
            break;
        }
        Int32 instanceExport = -1;
        for ( size_t e=0; e<package.GetExports().size() && functionExport < 0 && instanceExport < 0; ++e )
        {
            if ( !package.GetExports()[ e ].outerIndex.IsNull() )
                continue;
            const CORE::CString className = package.GetClassName( package.GetExports()[ e ] );
            if ( "MaterialFunction" == className || "MaterialFunctionMaterialLayer" == className || "MaterialFunctionMaterialLayerBlend" == className )
                functionExport = (Int32) e;
            else
            if ( "MaterialFunctionInstance" == className || "MaterialFunctionMaterialLayerInstance" == className || "MaterialFunctionMaterialLayerBlendInstance" == className )
                instanceExport = (Int32) e;
        }
        if ( functionExport >= 0 )
        {
            graph.ReadAt( package, (UInt32) functionExport, GUCEF_NULL, &resolver, depth + 1 );
            break;
        }
        if ( instanceExport < 0 )
            break;
        CUnrealArchiveReader reader;
        CORE::CDataNode root( "root" );
        CUnrealPropertyReader properties( package );
        const CORE::CString className = package.GetClassName( package.GetExports()[ (size_t) instanceExport ] );
        if ( !package.OpenExportRange( (UInt32) instanceExport, reader ) || !properties.ReadExport( reader, root, className ) )
        {
            problems.push_back( "The material function instance " + instancePath + " cannot be read" );
            break;
        }
        ReadOverrides( root, overrides, textureOverrides );
        const CORE::CDataNode* parent = root.FindChild( "Parent" );
        instancePath = GUCEF_NULL != parent ? parent->GetAttributeValue( "path" ).AsString() : CORE::CString();
        if ( instancePath.IsNULLOrEmpty() || instancePath.HasSubstr( "/Engine/" ) == 0 )
        {
            problems.push_back( "The parent of the material function instance " + functionPath + " is not in the pack" );
            break;
        }
    }
    if ( functionExport < 0 )
    {
        if ( inPack )
            problems.push_back( "The package of " + functionPath + " holds no material function" );
        return true;
    }
    // the functions of the function are known by their path at this level too
    for ( TFunctionMap::const_iterator f = graph.functions.begin(); f != graph.functions.end(); ++f )
        functions[ (*f).first ] = (*f).second;
    problems.insert( problems.end(), graph.problems.begin(), graph.problems.end() );
    if ( instancePath != functionPath )
    {
        graph.basePath = graph.path;
        graph.path = functionPath;
        graph.overrides = overrides;
        graph.textureOverrides = textureOverrides;
    }
    functions[ functionPath ] = graph;
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
