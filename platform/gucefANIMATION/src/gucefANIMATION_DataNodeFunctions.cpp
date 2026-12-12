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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefANIMATION_DataNodeFunctions.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
WriteFloat32ArrayMember( CORE::CDataNode& node, const char* name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    CORE::CDataNode* arrayNode = node.FindOrAddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == arrayNode )
        return false;
    arrayNode->Clear();
    arrayNode->SetName( name );
    arrayNode->SetNodeType( GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CDataNode* element = arrayNode->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 );
        if ( GUCEF_NULL == element )
            return false;
        element->SetValue( CORE::CVariant( values[ i ] ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadFloat32Array( const CORE::CDataNode& arrayNode, Float32* values, UInt32 count )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > parsed;
    CORE::CDataNode::const_iterator i = arrayNode.ConstBegin();
    while ( i != arrayNode.ConstEnd() )
    {
        const Float64 value = (*i)->GetValue().AsFloat64( 1.0e300, true );
        // refuses NaN, infinities and values outside the range of Float32
        if ( !( fabs( value ) <= 3.0e38 ) || parsed.size() >= count )
            return false;
        parsed.push_back( static_cast< Float32 >( value ) );
        ++i;
    }
    if ( parsed.size() != count )
        return false;
    for ( UInt32 n=0; n<count; ++n )
        values[ n ] = parsed[ n ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
WriteStringListMember( CORE::CDataNode& node, const char* name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return true;
    return node.SetValuesOfChildByName( CORE::CString( name ), values );
}

/*-------------------------------------------------------------------------*/

void
ReadStringListMember( const CORE::CDataNode& node, const char* name, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    values.clear();
    node.GetValuesOfChildByName( CORE::CString( name ), values );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadStringMember( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( CORE::CString( name ) ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

bool
WriteStringMapMember( CORE::CDataNode& node, const char* name, const CORE::CString::StringMap& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return true;
    CORE::CDataNode* objectNode = node.FindOrAddChild( name, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == objectNode )
        return false;
    CORE::CString::StringMap::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        if ( !objectNode->SetAttribute( (*i).first, (*i).second ) )
            return false;
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
ReadStringMapMember( const CORE::CDataNode& node, const char* name, CORE::CString::StringMap& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* objectNode = node.FindChild( name );
    if ( GUCEF_NULL == objectNode )
        return;
    CORE::CDataNode::TAttributeMap::const_iterator a = objectNode->AttributeBegin();
    while ( a != objectNode->AttributeEnd() )
    {
        values[ (*a).first ] = (*a).second.AsString();
        ++a;
    }
    CORE::CDataNode::const_iterator i = objectNode->ConstBegin();
    while ( i != objectNode->ConstEnd() )
    {
        if ( !(*i)->GetName().IsNULLOrEmpty() )
            values[ (*i)->GetName() ] = (*i)->GetValue().AsString( CORE::CString::Empty, true );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
WriteStringListMapMember( CORE::CDataNode& node, const char* name, const GUCEF::map< CORE::CString, CORE::CString::StringVector >& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return true;
    CORE::CDataNode* objectNode = node.FindOrAddChild( name, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == objectNode )
        return false;
    GUCEF::map< CORE::CString, CORE::CString::StringVector >::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        if ( !objectNode->SetValuesOfChildByName( (*i).first, (*i).second ) )
            return false;
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
ReadStringListMapMember( const CORE::CDataNode& node, const char* name, GUCEF::map< CORE::CString, CORE::CString::StringVector >& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* objectNode = node.FindChild( name );
    if ( GUCEF_NULL == objectNode )
        return;
    CORE::CDataNode::TAttributeMap::const_iterator a = objectNode->AttributeBegin();
    while ( a != objectNode->AttributeEnd() )
    {
        values[ (*a).first ].push_back( (*a).second.AsString() );
        ++a;
    }
    CORE::CDataNode::const_iterator i = objectNode->ConstBegin();
    while ( i != objectNode->ConstEnd() )
    {
        const CORE::CString& key = (*i)->GetName();
        if ( !key.IsNULLOrEmpty() )
        {
            CORE::CString::StringVector list;
            objectNode->GetValuesOfChildByName( key, list );
            values[ key ] = list;
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
ReadTransformTolerant( const CORE::CDataNode& node, MATH::TFloat32Transform3D& transform )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    MATH::TFloat32Transform3D parsed;
    const CORE::CDataNode* positionNode = node.FindChild( "position" );
    if ( GUCEF_NULL != positionNode && !parsed.position.Deserialize( *positionNode, settings ) )
        return false;
    const CORE::CDataNode* rotationNode = node.FindChild( "rotation" );
    if ( GUCEF_NULL != rotationNode && !parsed.rotation.Deserialize( *rotationNode, settings ) )
        return false;
    const CORE::CDataNode* scaleNode = node.FindChild( "scale" );
    if ( GUCEF_NULL != scaleNode && !parsed.scale.Deserialize( *scaleNode, settings ) )
        return false;
    transform = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CheckDocumentFormat( const CORE::CDataNode& node, const char* format, UInt32 highestVersion )
{GUCEF_TRACE;

    const CORE::CString actual = ReadStringMember( node, "format" );
    const UInt32 version = node.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );
    if ( actual == CORE::CString( format ) && version >= 1 && version <= highestVersion )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Animation: Not a document of format \"" << format << "\" up to version " << highestVersion <<
                                            ": format \"" << actual << "\" version " << version );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
