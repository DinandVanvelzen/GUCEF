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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CBoneMaskDefinition.h"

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

const char* const CBoneMaskDefinition::FormatName = "bonemask";
const UInt32 CBoneMaskDefinition::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBoneMaskDefinition::CBoneMaskDefinition( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , profileId()
    , include()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoneMaskDefinition::CBoneMaskDefinition( const CBoneMaskDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , profileId( src.profileId )
    , include( src.include )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoneMaskDefinition::~CBoneMaskDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoneMaskDefinition&
CBoneMaskDefinition::operator=( const CBoneMaskDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        profileId = src.profileId;
        include = src.include;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CBoneMaskDefinition::AddRole( const CORE::CString& role, Float32 weight, bool subtree, UInt32 falloff )
{GUCEF_TRACE;

    SEntry entry;
    entry.role = role;
    entry.weight = weight;
    entry.subtree = subtree;
    entry.falloff = falloff;
    include.push_back( entry );
}

/*-------------------------------------------------------------------------*/

void
CBoneMaskDefinition::AddBone( const CORE::CString& bone, Float32 weight, bool subtree, UInt32 falloff )
{GUCEF_TRACE;

    SEntry entry;
    entry.bone = bone;
    entry.weight = weight;
    entry.subtree = subtree;
    entry.falloff = falloff;
    include.push_back( entry );
}

/*-------------------------------------------------------------------------*/

bool
CBoneMaskDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<include.size(); ++i )
    {
        const SEntry& entry = include[ i ];
        if ( entry.role.IsNULLOrEmpty() == entry.bone.IsNULLOrEmpty() )
        {
            problem = CORE::CString( "mask \"" ) + id + "\": an entry must name either a role or a bone";
            return false;
        }
        if ( !( entry.weight >= 0.0f && entry.weight <= 1.0f ) )
        {
            problem = CORE::CString( "mask \"" ) + id + "\": a weight is outside [0, 1]";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoneMaskDefinition::SerializeEntries( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNode* includeNode = node.AddChild( "include", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == includeNode )
        return false;
    for ( size_t i=0; i<include.size(); ++i )
    {
        const SEntry& entry = include[ i ];
        CORE::CDataNode* entryNode = includeNode->AddChild( "entry", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == entryNode )
            return false;
        if ( !entry.role.IsNULLOrEmpty() ? !entryNode->SetAttribute( "role", entry.role ) : !entryNode->SetAttribute( "bone", entry.bone ) )
            return false;
        if ( !entryNode->SetAttribute( "weight", entry.weight ) )
            return false;
        if ( entry.subtree && !entryNode->SetAttribute( "subtree", true ) )
            return false;
        if ( entry.falloff > 0 && !entryNode->SetAttribute( "falloff", entry.falloff ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoneMaskDefinition::DeserializeEntries( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CDataNode* includeNode = node.FindChild( "include" );
    if ( GUCEF_NULL == includeNode )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BoneMaskDefinition: Mask \"" << id << "\" has no include member" );
        return false;
    }

    CBoneMaskDefinition parsed( *this );
    parsed.include.clear();
    CORE::CDataNode::const_iterator i = includeNode->ConstBegin();
    while ( i != includeNode->ConstEnd() )
    {
        const CORE::CDataNode& entryNode = *(*i);
        SEntry entry;
        entry.role = ReadStringMember( entryNode, "role" );
        entry.bone = ReadStringMember( entryNode, "bone" );
        entry.weight = entryNode.GetAttributeValueOrChildValueByName( "weight" ).AsFloat32( 1.0f, true );
        entry.subtree = entryNode.GetAttributeValueOrChildValueByName( "subtree" ).AsBool( false, true );
        entry.falloff = entryNode.GetAttributeValueOrChildValueByName( "falloff" ).AsUInt32( 0, true );
        parsed.include.push_back( entry );
        ++i;
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BoneMaskDefinition: Invalid " << problem );
        return false;
    }
    include = parsed.include;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoneMaskDefinition::Serialize( CORE::CDataNode& domRootNode                            ,
                                const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BoneMaskDefinition: Cannot write an invalid " << problem );
        return false;
    }
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "id", id ) )
        return false;
    if ( !profileId.IsNULLOrEmpty() && !domRootNode.SetAttribute( "profile", profileId ) )
        return false;
    return SerializeEntries( domRootNode );
}

/*-------------------------------------------------------------------------*/

bool
CBoneMaskDefinition::Deserialize( const CORE::CDataNode& domRootNode                      ,
                                  const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;
    CBoneMaskDefinition parsed;
    parsed.id = ReadStringMember( domRootNode, "id" );
    parsed.profileId = ReadStringMember( domRootNode, "profile" );
    if ( !parsed.DeserializeEntries( domRootNode ) )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CBoneMaskDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CBoneMaskDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBoneMaskDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CBoneMaskDefinition";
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
