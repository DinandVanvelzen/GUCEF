/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefCOM_CMcpToolDescriptor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsRequiredMember( const CORE::CDataNode& objectSchema, const CORE::CString& member )
{GUCEF_TRACE;

    const CORE::CDataNode* required = objectSchema.FindChild( "required" );
    if ( GUCEF_NULL == required )
        return false;
    for ( CORE::CDataNode::const_iterator i = required->ConstBegin(); i != required->ConstEnd(); ++i )
        if ( (*i)->GetValue().AsString() == member )
            return true;
    return false;
}

CORE::CString
AttributeText( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* attribute = node.GetAttribute( name );
    return GUCEF_NULL != attribute ? (*attribute).second.AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
}

void
CompactSchema( const CORE::CDataNode& source, bool keepDescription, CORE::CDataNode& target );

/**
 *  The member that tells the object alternatives apart: one with a constant in every alternative. Empty when the
 *  alternatives are not such objects
 */
CORE::CString
FindDiscriminator( const CORE::CDataNode& alternatives )
{GUCEF_TRACE;

    if ( 0 == alternatives.GetNrOfDirectChildNodes() )
        return CORE::CString::Empty;
    const CORE::CDataNode* first = (*alternatives.ConstBegin())->FindChild( "properties" );
    if ( GUCEF_NULL == first )
        return CORE::CString::Empty;
    for ( CORE::CDataNode::const_iterator m = first->ConstBegin(); m != first->ConstEnd(); ++m )
    {
        const CORE::CString member = (*m)->GetName();
        bool everywhere = true;
        for ( CORE::CDataNode::const_iterator a = alternatives.ConstBegin(); everywhere && a != alternatives.ConstEnd(); ++a )
        {
            const CORE::CDataNode* properties = (*a)->FindChild( "properties" );
            const CORE::CDataNode* property = GUCEF_NULL != properties ? properties->FindChild( member ) : GUCEF_NULL;
            everywhere = GUCEF_NULL != property && GUCEF_NULL != property->GetAttribute( "const" );
        }
        if ( everywhere )
            return member;
    }
    return CORE::CString::Empty;
}

/** One object schema for object alternatives told apart by 'discriminator' */
void
MergeAlternatives( const CORE::CDataNode& alternatives, const CORE::CString& discriminator, CORE::CDataNode& target )
{GUCEF_TRACE;

    target.SetAttribute( "type", "object" );
    CORE::CDataNode properties( GUCEF_DATATYPE_OBJECT );
    properties.SetName( "properties" );
    CORE::CDataNode* kind = properties.AddChild( discriminator, GUCEF_DATATYPE_OBJECT );
    kind->SetAttribute( "type", "string" );
    CORE::CDataNode* values = kind->AddChild( "enum", GUCEF_DATATYPE_ARRAY );
    CORE::CString::StringSet mixed;
    CORE::CString needs;
    for ( CORE::CDataNode::const_iterator a = alternatives.ConstBegin(); a != alternatives.ConstEnd(); ++a )
    {
        const CORE::CDataNode* members = (*a)->FindChild( "properties" );
        const CORE::CString value = AttributeText( *members->FindChild( discriminator ), "const" );
        values->AddValueAsChild( CORE::CVariant( value ) );
        CORE::CString list;
        for ( CORE::CDataNode::const_iterator m = members->ConstBegin(); m != members->ConstEnd(); ++m )
        {
            const CORE::CString member = (*m)->GetName();
            if ( member == discriminator )
                continue;
            if ( IsRequiredMember( **a, member ) )
                list += ( list.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( "," ) ) + member;
            CORE::CDataNode compact( GUCEF_DATATYPE_OBJECT );
            CompactSchema( **m, false, compact );
            compact.SetName( member );
            CORE::CDataNode* known = properties.FindChild( member );
            if ( GUCEF_NULL == known )
            {
                properties.AddChild( compact );
            }
            else
            if ( AttributeText( *known, "type" ) != AttributeText( compact, "type" ) )
            {
                mixed.insert( member );
            }
        }
        if ( !list.IsNULLOrEmpty() )
            needs += " " + value + "(" + list + ")";
    }
    // a member whose type differs between the alternatives is told without one
    for ( CORE::CString::StringSet::const_iterator m = mixed.begin(); m != mixed.end(); ++m )
    {
        properties.DelChild( (*m) );
        properties.AddChild( (*m), GUCEF_DATATYPE_OBJECT );
    }
    if ( !needs.IsNULLOrEmpty() )
        target.SetAttribute( "description", "Required with each " + discriminator + ":" + needs );
    target.AddChild( properties );
    CORE::CDataNode* required = target.AddChild( "required", GUCEF_DATATYPE_ARRAY );
    required->AddValueAsChild( CORE::CVariant( discriminator ) );
}

void
CompactSchema( const CORE::CDataNode& source, bool keepDescription, CORE::CDataNode& target )
{GUCEF_TRACE;

    const CORE::CDataNode* alternatives = source.FindChild( "oneOf" );
    if ( GUCEF_NULL != alternatives )
    {
        const CORE::CString discriminator = FindDiscriminator( *alternatives );
        if ( !discriminator.IsNULLOrEmpty() )
        {
            MergeAlternatives( *alternatives, discriminator, target );
            return;
        }
    }

    const bool fixedCount = !AttributeText( source, "minItems" ).IsNULLOrEmpty() && AttributeText( source, "minItems" ) == AttributeText( source, "maxItems" );
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = source.AttributeBegin(); a != source.AttributeEnd(); ++a )
    {
        const CORE::CString& key = (*a).first;
        if ( "additionalProperties" == key || "title" == key || "default" == key || "minimum" == key || "maximum" == key ||
             "minLength" == key || "maxLength" == key || ( ( "minItems" == key || "maxItems" == key ) && !fixedCount ) ||
             ( "description" == key && !keepDescription ) )
            continue;
        target.SetAttribute( key, (*a).second );
    }
    for ( CORE::CDataNode::const_iterator c = source.ConstBegin(); c != source.ConstEnd(); ++c )
    {
        const CORE::CString childName = (*c)->GetName();
        if ( "properties" == childName )
        {
            CORE::CDataNode* properties = target.AddChild( "properties", GUCEF_DATATYPE_OBJECT );
            for ( CORE::CDataNode::const_iterator p = (*c)->ConstBegin(); p != (*c)->ConstEnd(); ++p )
            {
                CORE::CDataNode property( GUCEF_DATATYPE_OBJECT );
                CompactSchema( **p, IsRequiredMember( source, (*p)->GetName() ), property );
                property.SetName( (*p)->GetName() );
                properties->AddChild( property );
            }
        }
        else
        if ( "items" == childName )
        {
            CORE::CDataNode items( GUCEF_DATATYPE_OBJECT );
            CompactSchema( **c, false, items );
            items.SetName( "items" );
            target.AddChild( items );
        }
        else
        {
            // enum, required, anyOf, oneOf of other shapes, $defs: as they are
            target.AddChild( **c );
        }
    }
}

/** Takes the optional member at 'path' out of a compact schema; a '.' goes into an object, or into the entries of an array */
void
OmitMember( const CORE::CString& path, CORE::CDataNode& schema )
{GUCEF_TRACE;

    CORE::CDataNode* properties = schema.FindChild( "properties" );
    if ( GUCEF_NULL == properties )
        return;
    const CORE::CString member = path.SubstrToChar( '.', true );
    if ( member == path )
    {
        if ( !IsRequiredMember( schema, member ) )
            properties->DelChild( member );
        return;
    }
    CORE::CDataNode* inner = properties->FindChild( member );
    CORE::CDataNode* items = GUCEF_NULL != inner ? inner->FindChild( "items" ) : GUCEF_NULL;
    if ( GUCEF_NULL != items )
        inner = items;
    if ( GUCEF_NULL != inner )
        OmitMember( path.CutChars( member.Length() + 1, true ), *inner );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpToolDescriptor::CMcpToolDescriptor( void )
    : name()
    , title()
    , description()
    , icons( GUCEF_DATATYPE_ARRAY )
    , inputSchema( GUCEF_DATATYPE_OBJECT )
    , outputSchema( GUCEF_DATATYPE_OBJECT )
    , hasOutputSchema( false )
    , effect( MCP_TOOLEFFECT_READ_ONLY )
    , idempotent( false )
    , openWorld( false )
    , maxDurationMs( 0 )
    , validateOutput( true )
    , secretArguments()
    , compactOmitArguments()
    , meta( GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    inputSchema.SetAttribute( "type", CORE::CVariant( "object" ) );
}

/*-------------------------------------------------------------------------*/

CMcpToolDescriptor&
CMcpToolDescriptor::SetNoArguments( void )
{GUCEF_TRACE;

    inputSchema = CORE::CDataNode( GUCEF_DATATYPE_OBJECT );
    inputSchema.SetAttribute( "type", CORE::CVariant( "object" ) );
    inputSchema.SetAttribute( "additionalProperties", false );
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolDescriptor::GetReadOnlyHint( void ) const
{GUCEF_TRACE;

    return MCP_TOOLEFFECT_READ_ONLY == effect;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolDescriptor::GetDestructiveHint( void ) const
{GUCEF_TRACE;

    return MCP_TOOLEFFECT_DESTRUCTIVE == effect;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolDescriptor::ToCompactDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.Clear();
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "name", CORE::CVariant( name ) );
    if ( !description.IsNULLOrEmpty() )
        node.SetAttribute( "description", CORE::CVariant( description ) );

    CORE::CDataNode schema( GUCEF_DATATYPE_OBJECT );
    CompactSchema( inputSchema, true, schema );
    for ( CORE::CString::StringSet::const_iterator o = compactOmitArguments.begin(); o != compactOmitArguments.end(); ++o )
        OmitMember( (*o), schema );
    CJsonRpcEndpoint::AddJsonMember( node, "inputSchema", schema );

    if ( MCP_TOOLEFFECT_DESTRUCTIVE != effect )
    {
        CORE::CDataNode* annotations = node.AddChild( "annotations", GUCEF_DATATYPE_OBJECT );
        if ( GetReadOnlyHint() )
            annotations->SetAttribute( "readOnlyHint", true );
        else
            annotations->SetAttribute( "destructiveHint", false );
    }
    if ( meta.GetAttCount() > 0 || meta.HasChildren() )
        CJsonRpcEndpoint::AddJsonMember( node, "_meta", meta );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpToolDescriptor::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.Clear();
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "name", CORE::CVariant( name ) );
    if ( !title.IsNULLOrEmpty() )
        node.SetAttribute( "title", CORE::CVariant( title ) );
    if ( !description.IsNULLOrEmpty() )
        node.SetAttribute( "description", CORE::CVariant( description ) );
    if ( GUCEF_DATATYPE_ARRAY == icons.GetNodeType() && icons.HasChildren() )
        CJsonRpcEndpoint::AddJsonMember( node, "icons", icons );
    CJsonRpcEndpoint::AddJsonMember( node, "inputSchema", inputSchema );
    if ( hasOutputSchema )
        CJsonRpcEndpoint::AddJsonMember( node, "outputSchema", outputSchema );

    // All four hints are written: the defaults of the schema (destructiveHint and openWorldHint true) must not apply
    CORE::CDataNode* annotations = node.AddChild( "annotations", GUCEF_DATATYPE_OBJECT );
    annotations->SetAttribute( "readOnlyHint", GetReadOnlyHint() );
    annotations->SetAttribute( "destructiveHint", GetDestructiveHint() );
    annotations->SetAttribute( "idempotentHint", idempotent );
    annotations->SetAttribute( "openWorldHint", openWorld );

    if ( meta.GetAttCount() > 0 || meta.HasChildren() )
        CJsonRpcEndpoint::AddJsonMember( node, "_meta", meta );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
