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

#ifndef GUCEF_ASSETCONVERTER_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define GUCEF_ASSETCONVERTER_CASSETREFERENCE_H
#endif /* GUCEF_ASSETCONVERTER_CASSETREFERENCE_H ? */

#include "assetpluginUNREAL_CUnrealMaterialGraph.h"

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
static const char* const ExpressionPrefix = "MaterialExpression";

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
                outputs[ child->GetName() ] = link;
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
        if ( "MaterialFunctionCall" != (*n).second.className )
            continue;
        const CORE::CDataNode* function = (*n).second.properties.FindChild( "MaterialFunction" );
        const CORE::CString functionPath = GUCEF_NULL != function ? function->GetAttributeValue( "path" ).AsString() : CORE::CString();
        if ( functionPath.IsNULLOrEmpty() || functions.find( functionPath ) != functions.end() || functionPath.HasSubstr( "/Engine/" ) == 0 )
            continue;
        CORE::CString vfsPath;
        if ( !resolver.ResolveReference( functionPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
            continue;
        CUnrealPackage package;
        if ( !package.Open( vfsPath ) )
        {
            problems.push_back( "The material function " + functionPath + " cannot be read: " + package.GetError() );
            continue;
        }
        Int32 functionExport = -1;
        for ( size_t e=0; e<package.GetExports().size() && functionExport < 0; ++e )
        {
            const CORE::CString className = package.GetClassName( package.GetExports()[ e ] );
            if ( package.GetExports()[ e ].outerIndex.IsNull() && ( "MaterialFunction" == className || "MaterialFunctionMaterialLayer" == className || "MaterialFunctionMaterialLayerBlend" == className ) )
                functionExport = (Int32) e;
        }
        if ( functionExport < 0 )
        {
            problems.push_back( "The package of " + functionPath + " holds no material function" );
            continue;
        }
        CUnrealMaterialGraph graph;
        graph.ReadAt( package, (UInt32) functionExport, GUCEF_NULL, &resolver, depth + 1 );
        // the functions of the function are known by their path at this level too
        for ( TFunctionMap::const_iterator f = graph.functions.begin(); f != graph.functions.end(); ++f )
            functions[ (*f).first ] = (*f).second;
        problems.insert( problems.end(), graph.problems.begin(), graph.problems.end() );
        functions[ functionPath ] = graph;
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
