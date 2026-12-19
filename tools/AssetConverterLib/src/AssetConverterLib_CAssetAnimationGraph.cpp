/*
 *  AssetConverterLib: an animation graph of an asset, in the form gucefANIMATION reads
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

#include <string.h>

#include "AssetConverterLib_CAssetAnimationGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Number of components of a parameter type name; 0 for a type that has no default array */
UInt32
VectorComponentCount( const CORE::CString& type )
{GUCEF_TRACE;

    if ( type == "vector2" )
        return 2;
    if ( type == "vector3" )
        return 3;
    return 0;
}

/*-------------------------------------------------------------------------*/

/** The path a token stands for: the clip or program path of its index; false, with the reason, for a token out of range */
bool
ReplaceToken( const CORE::CVariant& value, const CORE::CString::StringVector& clipPaths, const CORE::CString::StringVector& programPaths, CORE::CString& replacement, bool& isToken, CORE::CString& problem )
{GUCEF_TRACE;

    isToken = false;
    if ( !value.IsString() )
        return true;
    UInt32 index = 0;
    if ( CAssetAnimationGraph::ParseClipToken( value.AsString(), index ) )
    {
        isToken = true;
        if ( index >= clipPaths.size() )
        {
            problem = "the clip token \"" + value.AsString() + "\" is outside the " + CORE::UInt32ToString( (UInt32) clipPaths.size() ) + " clip path(s)";
            return false;
        }
        replacement = clipPaths[ index ];
        return true;
    }
    if ( CAssetAnimationGraph::ParseProgramToken( value.AsString(), index ) )
    {
        isToken = true;
        if ( index >= programPaths.size() )
        {
            problem = "the program token \"" + value.AsString() + "\" is outside the " + CORE::UInt32ToString( (UInt32) programPaths.size() ) + " program path(s)";
            return false;
        }
        replacement = programPaths[ index ];
        return true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Replaces the clip and program tokens of the attributes and the values of 'node' and of everything below it */
bool
ReplaceClipTokens( CORE::CDataNode& node, const CORE::CString::StringVector& clipPaths, const CORE::CString::StringVector& programPaths, CORE::CString& problem )
{GUCEF_TRACE;

    // attributes: collect the names first, the map changes when a value is set
    CORE::CString::StringVector names;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = node.AttributeBegin(); a != node.AttributeEnd(); ++a )
        names.push_back( (*a).first );
    for ( size_t n=0; n<names.size(); ++n )
    {
        CORE::CString replacement;
        bool isToken = false;
        if ( !ReplaceToken( node.GetAttributeValue( names[ n ] ), clipPaths, programPaths, replacement, isToken, problem ) )
            return false;
        if ( isToken )
            node.SetAttribute( names[ n ], replacement );
    }

    if ( node.HasValue() )
    {
        CORE::CString replacement;
        bool isToken = false;
        if ( !ReplaceToken( node.GetValue(), clipPaths, programPaths, replacement, isToken, problem ) )
            return false;
        if ( isToken )
            node.SetValue( CORE::CVariant( replacement ) );
    }

    for ( CORE::CDataNode::iterator c = node.Begin(); c != node.End(); ++c )
        if ( !ReplaceClipTokens( *(*c), clipPaths, programPaths, problem ) )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CAssetAnimationGraph::ClipTokenPrefix = "@clip:";
const char* const CAssetAnimationGraph::ProgramTokenPrefix = "@program:";

/*-------------------------------------------------------------------------*/

CAssetAnimationGraph::SParameter::SParameter( void )
    : name()
    , type( "float" )
    , hasRange( false )
    , minimum( 0.0f )
    , maximum( 0.0f )
    , origin()
{GUCEF_TRACE;

    defaultValue[ 0 ] = defaultValue[ 1 ] = defaultValue[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CAssetAnimationGraph::SClipReference::SClipReference( void )
    : assetPath()
    , animationName()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CAssetAnimationGraph::SProgramReference::SProgramReference( void )
    : assetPath()
    , programName()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CAssetAnimationGraph::CAssetAnimationGraph( void )
    : name()
    , profile()
    , root()
    , parameters()
    , nodes()
    , clips()
    , programs()
    , drivenByGameLogic()
    , units()
    , exportedPath()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetAnimationGraph::FindParameter( const CORE::CString& parameterName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<parameters.size(); ++i )
        if ( parameters[ i ].name == parameterName )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetAnimationGraph::AddParameter( const SParameter& parameter )
{GUCEF_TRACE;

    const Int32 existing = FindParameter( parameter.name );
    if ( existing >= 0 )
        return parameters[ existing ].type == parameter.type ? existing : -1;
    parameters.push_back( parameter );
    return (Int32) parameters.size() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetAnimationGraph::AddClip( const CORE::CString& assetPath, const CORE::CString& animationName )
{GUCEF_TRACE;

    for ( size_t i=0; i<clips.size(); ++i )
        if ( clips[ i ].assetPath == assetPath && clips[ i ].animationName == animationName )
            return (UInt32) i;
    SClipReference reference;
    reference.assetPath = assetPath;
    reference.animationName = animationName;
    clips.push_back( reference );
    return (UInt32) clips.size() - 1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetAnimationGraph::ClipToken( UInt32 clipIndex )
{GUCEF_TRACE;

    return CORE::CString( ClipTokenPrefix ) + CORE::UInt32ToString( clipIndex );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationGraph::ParseClipToken( const CORE::CString& value, UInt32& clipIndex )
{GUCEF_TRACE;

    const size_t prefixLength = strlen( ClipTokenPrefix );
    const char* text = value.C_String();
    if ( GUCEF_NULL == text || value.Length() <= prefixLength || 0 != strncmp( text, ClipTokenPrefix, prefixLength ) )
        return false;

    UInt64 index = 0;
    for ( const char* digit = text + prefixLength; '\0' != *digit; ++digit )
    {
        if ( *digit < '0' || *digit > '9' )
            return false;
        index = index * 10 + (UInt64) ( *digit - '0' );
        if ( index > 0xFFFFFFFFULL )
            return false;
    }
    clipIndex = (UInt32) index;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetAnimationGraph::AddProgram( const CORE::CString& assetPath, const CORE::CString& programName )
{GUCEF_TRACE;

    for ( size_t i=0; i<programs.size(); ++i )
        if ( programs[ i ].assetPath == assetPath && programs[ i ].programName == programName )
            return (UInt32) i;
    SProgramReference reference;
    reference.assetPath = assetPath;
    reference.programName = programName;
    programs.push_back( reference );
    return (UInt32) programs.size() - 1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetAnimationGraph::ProgramToken( UInt32 programIndex )
{GUCEF_TRACE;

    return CORE::CString( ProgramTokenPrefix ) + CORE::UInt32ToString( programIndex );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationGraph::ParseProgramToken( const CORE::CString& value, UInt32& programIndex )
{GUCEF_TRACE;

    const size_t prefixLength = strlen( ProgramTokenPrefix );
    const char* text = value.C_String();
    if ( GUCEF_NULL == text || value.Length() <= prefixLength || 0 != strncmp( text, ProgramTokenPrefix, prefixLength ) )
        return false;

    UInt64 index = 0;
    for ( const char* digit = text + prefixLength; '\0' != *digit; ++digit )
    {
        if ( *digit < '0' || *digit > '9' )
            return false;
        index = index * 10 + (UInt64) ( *digit - '0' );
        if ( index > 0xFFFFFFFFULL )
            return false;
    }
    programIndex = (UInt32) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CAssetAnimationGraph::AddNode( const CORE::CString& id, const CORE::CString& kind )
{GUCEF_TRACE;

    if ( id.IsNULLOrEmpty() || GUCEF_NULL != FindNode( id ) )
        return GUCEF_NULL;
    CORE::CDataNode node( GUCEF_DATATYPE_OBJECT );
    node.SetName( "node" );
    node.SetAttribute( "id", id );
    node.SetAttribute( "kind", kind );
    nodes.push_back( node );
    return &nodes.back();
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CAssetAnimationGraph::FindNode( const CORE::CString& id )
{GUCEF_TRACE;

    for ( size_t i=0; i<nodes.size(); ++i )
        if ( nodes[ i ].GetAttributeValue( "id" ).AsString() == id )
            return &nodes[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CAssetAnimationGraph::FindNode( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<nodes.size(); ++i )
        if ( nodes[ i ].GetAttributeValue( "id" ).AsString() == id )
            return &nodes[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetAnimationGraph::MakeUniqueNodeId( const CORE::CString& wanted ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == FindNode( wanted ) )
        return wanted;
    for ( UInt32 suffix = 2; ; ++suffix )
    {
        const CORE::CString candidate = wanted + "#" + CORE::UInt32ToString( suffix );
        if ( GUCEF_NULL == FindNode( candidate ) )
            return candidate;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationGraph::BuildDocument( const CORE::CString::StringVector& clipPaths ,
                                     CORE::CDataNode& document                    ,
                                     CORE::CString& problem                       ) const
{GUCEF_TRACE;

    return BuildDocument( clipPaths, CORE::CString::StringVector(), document, problem );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAnimationGraph::BuildDocument( const CORE::CString::StringVector& clipPaths    ,
                                     const CORE::CString::StringVector& programPaths ,
                                     CORE::CDataNode& document                       ,
                                     CORE::CString& problem                          ) const
{GUCEF_TRACE;

    CORE::CDataNode built( GUCEF_DATATYPE_OBJECT );
    built.SetAttribute( "format", "animgraph" );
    built.SetAttribute( "version", (Int32) 1 );
    if ( !profile.IsNULLOrEmpty() )
        built.SetAttribute( "profile", profile );

    CORE::CDataNode* parameterArray = built.AddChild( "parameters", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<parameters.size(); ++p )
    {
        const SParameter& parameter = parameters[ p ];
        CORE::CDataNode* entry = parameterArray->AddChild( "parameter", GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", parameter.name );
        entry->SetAttribute( "type", parameter.type );
        const UInt32 components = VectorComponentCount( parameter.type );
        if ( components > 0 )
        {
            CORE::CDataNode* values = entry->AddChild( "default", GUCEF_DATATYPE_ARRAY );
            for ( UInt32 c=0; c<components; ++c )
                values->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( parameter.defaultValue[ c ] ) );
        }
        else if ( parameter.type == "int" )
            entry->SetAttribute( "default", (Int32) parameter.defaultValue[ 0 ] );
        else if ( parameter.type == "bool" )
            entry->SetAttribute( "default", 0.0f != parameter.defaultValue[ 0 ] );
        else if ( parameter.type == "float" )
            entry->SetAttribute( "default", parameter.defaultValue[ 0 ] );
        if ( parameter.hasRange )
        {
            entry->SetAttribute( "min", parameter.minimum );
            entry->SetAttribute( "max", parameter.maximum );
        }
    }

    built.SetAttribute( "root", root );

    CORE::CDataNode* nodeArray = built.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        CORE::CDataNode* copy = nodeArray->AddChild( nodes[ n ] );
        if ( GUCEF_NULL == copy )
        {
            problem = "a node cannot be added to the document";
            return false;
        }
        copy->SetName( "node" );
        if ( !ReplaceClipTokens( *copy, clipPaths, programPaths, problem ) )
            return false;
    }

    document = built;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetAnimationGraph::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    if ( !profile.IsNULLOrEmpty() )
        node.SetAttribute( "profile", profile );
    node.SetAttribute( "root", root );
    if ( !exportedPath.IsNULLOrEmpty() )
        node.SetAttribute( "file", exportedPath );
    if ( !units.IsNULLOrEmpty() )
        node.SetAttribute( "units", units );
    node.SetAttribute( "nodeCount", (UInt32) nodes.size() );

    CORE::CDataNode* parameterArray = node.AddChild( "parameters", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<parameters.size(); ++p )
    {
        const SParameter& parameter = parameters[ p ];
        CORE::CDataNode* entry = parameterArray->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", parameter.name );
        entry->SetAttribute( "type", parameter.type );
        entry->SetAttribute( "default", parameter.defaultValue[ 0 ] );
        if ( VectorComponentCount( parameter.type ) > 1 )
        {
            entry->SetAttribute( "default1", parameter.defaultValue[ 1 ] );
            if ( VectorComponentCount( parameter.type ) > 2 )
                entry->SetAttribute( "default2", parameter.defaultValue[ 2 ] );
        }
        if ( parameter.hasRange )
        {
            entry->SetAttribute( "min", parameter.minimum );
            entry->SetAttribute( "max", parameter.maximum );
        }
        if ( !parameter.origin.IsNULLOrEmpty() )
            entry->SetAttribute( "origin", parameter.origin );
    }

    CORE::CDataNode* clipArray = node.AddChild( "clips", GUCEF_DATATYPE_ARRAY );
    for ( size_t c=0; c<clips.size(); ++c )
    {
        CORE::CDataNode* entry = clipArray->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "asset", clips[ c ].assetPath );
        entry->SetAttribute( "animation", clips[ c ].animationName );
    }

    if ( !programs.empty() )
    {
        CORE::CDataNode* programArray = node.AddChild( "programs", GUCEF_DATATYPE_ARRAY );
        for ( size_t p=0; p<programs.size(); ++p )
        {
            CORE::CDataNode* entry = programArray->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "asset", programs[ p ].assetPath );
            entry->SetAttribute( "program", programs[ p ].programName );
        }
    }

    if ( !drivenByGameLogic.empty() )
    {
        CORE::CDataNode* driven = node.AddChild( "drivenByGameLogic", GUCEF_DATATYPE_ARRAY );
        for ( size_t d=0; d<drivenByGameLogic.size(); ++d )
            driven->AddValueAsChild( drivenByGameLogic[ d ].C_String() );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
