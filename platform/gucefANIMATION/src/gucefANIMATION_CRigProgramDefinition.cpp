/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CRigProgramDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CRigProgramDefinition::FormatName = "rigprogram";
const UInt32 CRigProgramDefinition::FormatVersion;

const char* const CRigProgramDefinition::EventForward = "forward";
const char* const CRigProgramDefinition::EventBackward = "backward";
const char* const CRigProgramDefinition::EventConstruction = "construction";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CRigProgramDefinition::SInput::IsLink( void ) const
{
    return !node.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const CRigProgramDefinition::SInput*
CRigProgramDefinition::SNode::FindInput( const CORE::CString& pin ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<inputs.size(); ++i )
    {
        if ( inputs[ i ].pin == pin )
            return &inputs[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CRigProgramDefinition::SHierarchyItem::SHierarchyItem( void )
    : name()
    , type()
    , parentType()
    , parent()
    , otherParents()
    , initial()
    , isInitialGlobal( false )
    , offset()
    , controlType()
    , animationType()
    , primaryAxis()
    , isShapeVisible( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProgramDefinition::CRigProgramDefinition( void )
    : CORE::CIDataNodeSerializable()
    , units()
    , axes()
    , variables()
    , hierarchy()
    , nodes()
    , events()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProgramDefinition::CRigProgramDefinition( const CRigProgramDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , units( src.units )
    , axes( src.axes )
    , variables( src.variables )
    , hierarchy( src.hierarchy )
    , nodes( src.nodes )
    , events( src.events )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProgramDefinition::~CRigProgramDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProgramDefinition&
CRigProgramDefinition::operator=( const CRigProgramDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        units = src.units;
        axes = src.axes;
        variables = src.variables;
        hierarchy = src.hierarchy;
        nodes = src.nodes;
        events = src.events;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CRigProgramDefinition::SNode*
CRigProgramDefinition::FindNode( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<nodes.size(); ++i )
    {
        if ( nodes[ i ].id == id )
            return &nodes[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CRigProgramDefinition::SVariable*
CRigProgramDefinition::FindVariable( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<variables.size(); ++i )
    {
        if ( variables[ i ].name == name )
            return &variables[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CRigProgramDefinition::SHierarchyItem*
CRigProgramDefinition::FindHierarchyItem( const CORE::CString& type, const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<hierarchy.size(); ++i )
    {
        if ( hierarchy[ i ].name == name && hierarchy[ i ].type == type )
            return &hierarchy[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector*
CRigProgramDefinition::FindEvent( const CORE::CString& eventName ) const
{GUCEF_TRACE;

    TEventMap::const_iterator i = events.find( eventName );
    return i != events.end() ? &(*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<variables.size(); ++i )
    {
        if ( variables[ i ].name.IsNULLOrEmpty() || variables[ i ].type.IsNULLOrEmpty() )
        {
            problem = "variable " + CORE::ToString( static_cast< UInt32 >( i ) ) + " lacks a name or type";
            return false;
        }
        for ( size_t other=0; other<i; ++other )
        {
            if ( variables[ other ].name == variables[ i ].name )
            {
                problem = "the variable name \"" + variables[ i ].name + "\" is used twice";
                return false;
            }
        }
    }

    for ( size_t h=0; h<hierarchy.size(); ++h )
    {
        const SHierarchyItem& item = hierarchy[ h ];
        if ( item.name.IsNULLOrEmpty() || item.type.IsNULLOrEmpty() )
        {
            problem = "a hierarchy item without a name or a type";
            return false;
        }
        for ( size_t other=0; other<h; ++other )
        {
            if ( hierarchy[ other ].name == item.name && hierarchy[ other ].type == item.type )
            {
                problem = "the hierarchy item " + item.type + " \"" + item.name + "\" is listed twice";
                return false;
            }
        }
        if ( !item.parent.IsNULLOrEmpty() )
        {
            bool isEarlier = false;
            for ( size_t other=0; other<h && !isEarlier; ++other )
                isEarlier = hierarchy[ other ].name == item.parent && hierarchy[ other ].type == item.parentType;
            if ( !isEarlier )
            {
                problem = "the parent " + item.parentType + " \"" + item.parent + "\" of the hierarchy item \"" + item.name + "\" is not an earlier item";
                return false;
            }
        }
    }
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const SNode& node = nodes[ n ];
        if ( node.id.IsNULLOrEmpty() || node.unit.IsNULLOrEmpty() )
        {
            problem = "node " + CORE::ToString( static_cast< UInt32 >( n ) ) + " lacks an id or unit";
            return false;
        }
        for ( size_t other=0; other<n; ++other )
        {
            if ( nodes[ other ].id == node.id )
            {
                problem = "the node id \"" + node.id + "\" is used twice";
                return false;
            }
        }
        for ( size_t i=0; i<node.inputs.size(); ++i )
        {
            const SInput& input = node.inputs[ i ];
            if ( input.pin.IsNULLOrEmpty() )
            {
                problem = "node \"" + node.id + "\" has an input without a pin name";
                return false;
            }
            for ( size_t other=0; other<i; ++other )
            {
                if ( node.inputs[ other ].pin == input.pin )
                {
                    problem = "node \"" + node.id + "\" has the input pin \"" + input.pin + "\" twice";
                    return false;
                }
            }
        }
    }

    // links are checked after all ids are known: a link may point to a node that comes later in the list
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const SNode& node = nodes[ n ];
        for ( size_t i=0; i<node.inputs.size(); ++i )
        {
            const SInput& input = node.inputs[ i ];
            if ( !input.IsLink() )
                continue;
            const SNode* source = FindNode( input.node );
            if ( GUCEF_NULL == source )
            {
                problem = "input \"" + input.pin + "\" of node \"" + node.id + "\" links to the node \"" + input.node + "\", which does not exist";
                return false;
            }
            if ( !source->outputs.empty() )
            {
                bool found = false;
                for ( size_t o=0; o<source->outputs.size(); ++o )
                    found = found || source->outputs[ o ] == input.outputPin;
                if ( !found )
                {
                    problem = "input \"" + input.pin + "\" of node \"" + node.id + "\" links to the output \"" + input.outputPin + "\", which node \"" + source->id + "\" does not have";
                    return false;
                }
            }
        }
    }

    TEventMap::const_iterator e = events.begin();
    while ( e != events.end() )
    {
        const CORE::CString::StringVector& order = (*e).second;
        for ( size_t i=0; i<order.size(); ++i )
        {
            if ( GUCEF_NULL == FindNode( order[ i ] ) )
            {
                problem = "event \"" + (*e).first + "\" lists the node \"" + order[ i ] + "\", which does not exist";
                return false;
            }
            for ( size_t other=0; other<i; ++other )
            {
                if ( order[ other ] == order[ i ] )
                {
                    problem = "event \"" + (*e).first + "\" lists the node \"" + order[ i ] + "\" twice";
                    return false;
                }
            }
        }
        ++e;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramDefinition::Serialize( CORE::CDataNode& domRootNode                        ,
                                  const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigProgramDefinition: Cannot write an invalid program: " << problem );
        return false;
    }
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "units", units )                         ||
         !domRootNode.SetAttribute( "axes", axes )                           )
        return false;

    CORE::CDataNode* variablesNode = domRootNode.AddChild( "variables", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == variablesNode )
        return false;
    for ( size_t i=0; i<variables.size(); ++i )
    {
        CORE::CDataNode* variableNode = variablesNode->AddChild( "variable", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == variableNode                                          ||
             !variableNode->SetAttribute( "name", variables[ i ].name )          ||
             !variableNode->SetAttribute( "type", variables[ i ].type )          ||
             !variableNode->SetAttribute( "default", variables[ i ].defaultValue ) )
            return false;
    }

    if ( !hierarchy.empty() )
    {
        CORE::CDataNode* hierarchyNode = domRootNode.AddChild( "hierarchy", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == hierarchyNode )
            return false;
        for ( size_t h=0; h<hierarchy.size(); ++h )
        {
            const SHierarchyItem& item = hierarchy[ h ];
            CORE::CDataNode* itemNode = hierarchyNode->AddChild( "item", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == itemNode                                 ||
                 !itemNode->SetAttribute( "name", item.name )           ||
                 !itemNode->SetAttribute( "type", item.type )           )
                return false;
            if ( !item.parent.IsNULLOrEmpty() && ( !itemNode->SetAttribute( "parentType", item.parentType ) || !itemNode->SetAttribute( "parent", item.parent ) ) )
                return false;
            if ( !item.initial.IsNULLOrEmpty() && !itemNode->SetAttribute( "initial", item.initial ) )
                return false;
            if ( item.isInitialGlobal && !itemNode->SetAttribute( "initialSpace", "global" ) )
                return false;
            if ( !item.offset.IsNULLOrEmpty() && !itemNode->SetAttribute( "offset", item.offset ) )
                return false;
            if ( !item.controlType.IsNULLOrEmpty() )
            {
                if ( !itemNode->SetAttribute( "controlType", item.controlType )        ||
                     !itemNode->SetAttribute( "animationType", item.animationType )    ||
                     !itemNode->SetAttribute( "primaryAxis", item.primaryAxis )        ||
                     !itemNode->SetAttribute( "shapeVisible", item.isShapeVisible ? "true" : "false" ) )
                    return false;
            }
            if ( !item.otherParents.empty() )
            {
                CORE::CDataNode* parentsNode = itemNode->AddChild( "otherParents", GUCEF_DATATYPE_ARRAY );
                if ( GUCEF_NULL == parentsNode )
                    return false;
                for ( size_t p=0; p<item.otherParents.size(); ++p )
                    if ( GUCEF_NULL == parentsNode->AddValueAsChild( item.otherParents[ p ] ) )
                        return false;
            }
        }
    }

    CORE::CDataNode* nodesNode = domRootNode.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == nodesNode )
        return false;
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const SNode& node = nodes[ n ];
        CORE::CDataNode* nodeNode = nodesNode->AddChild( "node", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == nodeNode || !nodeNode->SetAttribute( "id", node.id ) || !nodeNode->SetAttribute( "unit", node.unit ) )
            return false;
        CORE::CDataNode* inputsNode = nodeNode->AddChild( "inputs", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == inputsNode )
            return false;
        for ( size_t i=0; i<node.inputs.size(); ++i )
        {
            const SInput& input = node.inputs[ i ];
            if ( input.IsLink() )
            {
                CORE::CDataNode* linkNode = inputsNode->AddChild( input.pin, GUCEF_DATATYPE_OBJECT );
                if ( GUCEF_NULL == linkNode || !linkNode->SetAttribute( "node", input.node ) || !linkNode->SetAttribute( "pin", input.outputPin ) )
                    return false;
            }
            else
            if ( !inputsNode->SetAttribute( input.pin, input.literal ) )
                return false;
        }
        if ( !node.outputs.empty() && !nodeNode->SetValuesOfChildByName( "outputs", node.outputs ) )
            return false;
    }

    CORE::CDataNode* eventsNode = domRootNode.AddChild( "events", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == eventsNode )
        return false;
    TEventMap::const_iterator e = events.begin();
    while ( e != events.end() )
    {
        if ( !(*e).second.empty() )
        {
            if ( !eventsNode->SetValuesOfChildByName( (*e).first, (*e).second ) )
                return false;
        }
        else
        if ( GUCEF_NULL == eventsNode->AddChild( (*e).first, GUCEF_DATATYPE_ARRAY ) )
            return false;
        ++e;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProgramDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                    const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;

    CRigProgramDefinition parsed;
    parsed.units = ReadStringMember( domRootNode, "units" );
    parsed.axes = ReadStringMember( domRootNode, "axes" );

    const CORE::CDataNode* variablesNode = domRootNode.FindChild( "variables" );
    if ( GUCEF_NULL != variablesNode )
    {
        CORE::CDataNode::const_iterator i = variablesNode->ConstBegin();
        while ( i != variablesNode->ConstEnd() )
        {
            SVariable variable;
            variable.name = ReadStringMember( *(*i), "name" );
            variable.type = ReadStringMember( *(*i), "type" );
            variable.defaultValue = ReadStringMember( *(*i), "default" );
            parsed.variables.push_back( variable );
            ++i;
        }
    }

    const CORE::CDataNode* hierarchyNode = domRootNode.FindChild( "hierarchy" );
    if ( GUCEF_NULL != hierarchyNode )
    {
        CORE::CDataNode::const_iterator i = hierarchyNode->ConstBegin();
        while ( i != hierarchyNode->ConstEnd() )
        {
            const CORE::CDataNode& itemNode = *(*i);
            SHierarchyItem item;
            item.name = ReadStringMember( itemNode, "name" );
            item.type = ReadStringMember( itemNode, "type" );
            item.parentType = ReadStringMember( itemNode, "parentType" );
            item.parent = ReadStringMember( itemNode, "parent" );
            item.initial = ReadStringMember( itemNode, "initial" );
            item.isInitialGlobal = "global" == ReadStringMember( itemNode, "initialSpace" );
            item.offset = ReadStringMember( itemNode, "offset" );
            item.controlType = ReadStringMember( itemNode, "controlType" );
            item.animationType = ReadStringMember( itemNode, "animationType" );
            item.primaryAxis = ReadStringMember( itemNode, "primaryAxis" );
            item.isShapeVisible = "false" != ReadStringMember( itemNode, "shapeVisible" );
            const CORE::CDataNode* parentsNode = itemNode.FindChild( "otherParents" );
            if ( GUCEF_NULL != parentsNode )
            {
                CORE::CDataNode::const_iterator p = parentsNode->ConstBegin();
                while ( p != parentsNode->ConstEnd() )
                {
                    item.otherParents.push_back( (*p)->GetValue().AsString() );
                    ++p;
                }
            }
            parsed.hierarchy.push_back( item );
            ++i;
        }
    }

    const CORE::CDataNode* nodesNode = domRootNode.FindChild( "nodes" );
    if ( GUCEF_NULL != nodesNode )
    {
        CORE::CDataNode::const_iterator i = nodesNode->ConstBegin();
        while ( i != nodesNode->ConstEnd() )
        {
            const CORE::CDataNode& nodeNode = *(*i);
            SNode node;
            node.id = ReadStringMember( nodeNode, "id" );
            node.unit = ReadStringMember( nodeNode, "unit" );
            ReadStringListMember( nodeNode, "outputs", node.outputs );

            const CORE::CDataNode* inputsNode = nodeNode.FindChild( "inputs" );
            if ( GUCEF_NULL != inputsNode )
            {
                // a member of the inputs object is a literal (an attribute, or a child with a value) or a link (an object { node, pin })
                CORE::CDataNode::TAttributeMap::const_iterator a = inputsNode->AttributeBegin();
                while ( a != inputsNode->AttributeEnd() )
                {
                    SInput input;
                    input.pin = (*a).first;
                    input.literal = (*a).second.AsString();
                    node.inputs.push_back( input );
                    ++a;
                }
                CORE::CDataNode::const_iterator c = inputsNode->ConstBegin();
                while ( c != inputsNode->ConstEnd() )
                {
                    SInput input;
                    input.pin = (*c)->GetName();
                    if ( GUCEF_NULL != (*c)->GetAttribute( "node" ) || GUCEF_NULL != (*c)->FindChild( "node" ) )
                    {
                        input.node = ReadStringMember( *(*c), "node" );
                        input.outputPin = ReadStringMember( *(*c), "pin" );
                    }
                    else
                        input.literal = (*c)->GetValue().AsString( CORE::CString::Empty, true );
                    node.inputs.push_back( input );
                    ++c;
                }
            }
            parsed.nodes.push_back( node );
            ++i;
        }
    }

    const CORE::CDataNode* eventsNode = domRootNode.FindChild( "events" );
    if ( GUCEF_NULL != eventsNode )
    {
        CORE::CDataNode::const_iterator i = eventsNode->ConstBegin();
        while ( i != eventsNode->ConstEnd() )
        {
            CORE::CString::StringVector order;
            ReadStringListMember( *eventsNode, (*i)->GetName().C_String(), order );
            parsed.events[ (*i)->GetName() ] = order;
            ++i;
        }
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigProgramDefinition: Invalid program: " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CRigProgramDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CRigProgramDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigProgramDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CRigProgramDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
