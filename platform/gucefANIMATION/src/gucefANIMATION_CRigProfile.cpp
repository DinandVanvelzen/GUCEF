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

#include "gucefANIMATION_CRigProfile.h"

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

const char* const CRigProfile::FormatName = "rigprofile";
const UInt32 CRigProfile::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
ReadRoleList( const CORE::CDataNode& root                          ,
              const char* member                                   ,
              bool areChains                                       ,
              CRigProfile& profile                                 ,
              const CORE::CDataNodeSerializableSettings& settings  )
{GUCEF_TRACE;

    const CORE::CDataNode* listNode = root.FindChild( member );
    if ( GUCEF_NULL == listNode )
        return true;
    CORE::CDataNode::const_iterator i = listNode->ConstBegin();
    while ( i != listNode->ConstEnd() )
    {
        CRigRole role;
        if ( !role.Deserialize( *(*i), settings ) )
            return false;
        if ( areChains )
            role.kind = ROLEKIND_CHAIN;
        profile.AddRole( role );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigProfile::CRigProfile( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , displayName()
    , spaceUp( "+Y" )
    , spaceForward( "+Z" )
    , spaceLeft( "+X" )
    , spaceUnits( "m" )
    , referencePose()
    , heightRole()
    , rootRole()
    , masks()
    , aliasTableIds()
    , muscleTableId()
    , m_roles()
    , m_nameToIndex()
    , m_parents()
    , m_mirrors()
    , m_finalized( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProfile::CRigProfile( const CRigProfile& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , displayName( src.displayName )
    , spaceUp( src.spaceUp )
    , spaceForward( src.spaceForward )
    , spaceLeft( src.spaceLeft )
    , spaceUnits( src.spaceUnits )
    , referencePose( src.referencePose )
    , heightRole( src.heightRole )
    , rootRole( src.rootRole )
    , masks( src.masks )
    , aliasTableIds( src.aliasTableIds )
    , muscleTableId( src.muscleTableId )
    , m_roles( src.m_roles )
    , m_nameToIndex( src.m_nameToIndex )
    , m_parents( src.m_parents )
    , m_mirrors( src.m_mirrors )
    , m_finalized( src.m_finalized )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProfile::~CRigProfile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigProfile&
CRigProfile::operator=( const CRigProfile& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        displayName = src.displayName;
        spaceUp = src.spaceUp;
        spaceForward = src.spaceForward;
        spaceLeft = src.spaceLeft;
        spaceUnits = src.spaceUnits;
        referencePose = src.referencePose;
        heightRole = src.heightRole;
        rootRole = src.rootRole;
        masks = src.masks;
        aliasTableIds = src.aliasTableIds;
        muscleTableId = src.muscleTableId;
        m_roles = src.m_roles;
        m_nameToIndex = src.m_nameToIndex;
        m_parents = src.m_parents;
        m_mirrors = src.m_mirrors;
        m_finalized = src.m_finalized;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CRigProfile::Clear( void )
{GUCEF_TRACE;

    *this = CRigProfile();
}

/*-------------------------------------------------------------------------*/

void
CRigProfile::AddRole( const CRigRole& role )
{GUCEF_TRACE;

    m_roles.push_back( role );
    m_nameToIndex.clear();
    m_parents.clear();
    m_mirrors.clear();
    m_finalized = false;
}

/*-------------------------------------------------------------------------*/

void
CRigProfile::AddMask( const CORE::CString& name, const CBoneMaskDefinition& mask )
{GUCEF_TRACE;

    CBoneMaskDefinition& stored = masks[ name ];
    stored = mask;
    stored.id = name;
    stored.profileId = id;
    m_finalized = false;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfile::Finalize( TStringVector* problems )
{GUCEF_TRACE;

    TStringVector found;
    if ( id.IsNULLOrEmpty() )
        found.push_back( "the profile has no id" );

    const UInt32 count = static_cast< UInt32 >( m_roles.size() );
    TNameToIndexMap names;
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CString problem;
        if ( !m_roles[ i ].Validate( problem ) )
            found.push_back( problem );
        if ( names.find( m_roles[ i ].id ) != names.end() )
            found.push_back( CORE::CString( "role \"" ) + m_roles[ i ].id + "\" occurs more than once" );
        names[ m_roles[ i ].id ] = i;
    }

    for ( UInt32 i=0; i<count; ++i )
    {
        const CRigRole& role = m_roles[ i ];
        if ( !role.parent.IsNULLOrEmpty() && names.find( role.parent ) == names.end() )
            found.push_back( CORE::CString( "role \"" ) + role.id + "\": parent \"" + role.parent + "\" does not exist" );
        if ( ROLEKIND_DERIVED == role.kind && !role.deriveFrom.IsNULLOrEmpty() && names.find( role.deriveFrom ) == names.end() )
            found.push_back( CORE::CString( "role \"" ) + role.id + "\": derives from \"" + role.deriveFrom + "\" which does not exist" );
        if ( role.mirror.IsNULLOrEmpty() )
            continue;
        TNameToIndexMap::const_iterator m = names.find( role.mirror );
        if ( m == names.end() )
        {
            found.push_back( CORE::CString( "role \"" ) + role.id + "\": mirror \"" + role.mirror + "\" does not exist" );
            continue;
        }
        const CRigRole& other = m_roles[ (*m).second ];
        const bool oppositeSides = ( ROLESIDE_LEFT == role.side && ROLESIDE_RIGHT == other.side ) ||
                                   ( ROLESIDE_RIGHT == role.side && ROLESIDE_LEFT == other.side );
        if ( !( other.mirror == role.id ) || !oppositeSides || other.kind != role.kind )
            found.push_back( CORE::CString( "role \"" ) + role.id + "\": the mirror pair with \"" + role.mirror + "\" is not symmetric" );
    }

    if ( !heightRole.IsNULLOrEmpty() && names.find( heightRole ) == names.end() )
        found.push_back( CORE::CString( "the height role \"" ) + heightRole + "\" does not exist" );
    if ( !rootRole.IsNULLOrEmpty() && names.find( rootRole ) == names.end() )
        found.push_back( CORE::CString( "the root role \"" ) + rootRole + "\" does not exist" );

    TMaskMap::const_iterator m = masks.begin();
    while ( m != masks.end() )
    {
        CORE::CString problem;
        if ( !(*m).second.Validate( problem ) )
            found.push_back( problem );
        for ( size_t i=0; i<(*m).second.include.size(); ++i )
        {
            const CORE::CString& role = (*m).second.include[ i ].role;
            if ( !role.IsNULLOrEmpty() && names.find( role ) == names.end() )
                found.push_back( CORE::CString( "mask \"" ) + (*m).first + "\": role \"" + role + "\" does not exist" );
        }
        ++m;
    }

    // parent-first order: always place the earliest role whose parent is placed; what is left over is on a cycle
    TUInt32Vector order;
    if ( found.empty() )
    {
        GUCEF::vector< UInt8 > placed( count, 0 );
        UInt32 next = 0;
        while ( next < count )
        {
            if ( 0 == placed[ next ] && ( m_roles[ next ].parent.IsNULLOrEmpty() || 0 != placed[ names[ m_roles[ next ].parent ] ] ) )
            {
                placed[ next ] = 1;
                order.push_back( next );
                next = 0;
            }
            else
                ++next;
        }
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( 0 == placed[ i ] )
                found.push_back( CORE::CString( "role \"" ) + m_roles[ i ].id + "\" is on a parent cycle or below one" );
        }
    }

    if ( !found.empty() )
    {
        for ( size_t i=0; i<found.size(); ++i )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigProfile: \"" << id << "\": " << found[ i ] );
        if ( GUCEF_NULL != problems )
            problems->insert( problems->end(), found.begin(), found.end() );
        return false;
    }

    TRoleVector ordered;
    ordered.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
        ordered.push_back( m_roles[ order[ i ] ] );
    m_roles.swap( ordered );

    m_nameToIndex.clear();
    for ( UInt32 i=0; i<count; ++i )
        m_nameToIndex[ m_roles[ i ].id ] = i;
    m_parents.assign( count, -1 );
    m_mirrors.assign( count, -1 );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !m_roles[ i ].parent.IsNULLOrEmpty() )
            m_parents[ i ] = static_cast< Int32 >( m_nameToIndex[ m_roles[ i ].parent ] );
        if ( !m_roles[ i ].mirror.IsNULLOrEmpty() )
            m_mirrors[ i ] = static_cast< Int32 >( m_nameToIndex[ m_roles[ i ].mirror ] );
    }
    TMaskMap::iterator mask = masks.begin();
    while ( mask != masks.end() )
    {
        (*mask).second.id = (*mask).first;
        (*mask).second.profileId = id;
        ++mask;
    }
    m_finalized = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfile::IsFinalized( void ) const
{GUCEF_TRACE;

    return m_finalized;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigProfile::GetRoleCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_roles.size() );
}

/*-------------------------------------------------------------------------*/

const CRigRole&
CRigProfile::GetRole( UInt32 index ) const
{GUCEF_TRACE;

    GUCEF_ANIMATION_ASSERT( index < GetRoleCount() );
    return m_roles[ index ];
}

/*-------------------------------------------------------------------------*/

Int32
CRigProfile::FindRole( const CORE::CString& roleId ) const
{GUCEF_TRACE;

    TNameToIndexMap::const_iterator i = m_nameToIndex.find( roleId );
    return i != m_nameToIndex.end() ? static_cast< Int32 >( (*i).second ) : -1;
}

/*-------------------------------------------------------------------------*/

Int32
CRigProfile::GetParentIndex( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_parents.size() ? m_parents[ index ] : -1;
}

/*-------------------------------------------------------------------------*/

Int32
CRigProfile::GetMirrorIndex( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_mirrors.size() ? m_mirrors[ index ] : -1;
}

/*-------------------------------------------------------------------------*/

void
CRigProfile::GetChildRoles( UInt32 index, TUInt32Vector& out ) const
{GUCEF_TRACE;

    out.clear();
    for ( size_t i=0; i<m_parents.size(); ++i )
    {
        if ( m_parents[ i ] == static_cast< Int32 >( index ) )
            out.push_back( static_cast< UInt32 >( i ) );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CRigProfile::GetRequiredRoleCount( void ) const
{GUCEF_TRACE;

    UInt32 required = 0;
    for ( size_t i=0; i<m_roles.size(); ++i )
    {
        if ( m_roles[ i ].required )
            ++required;
    }
    return required;
}

/*-------------------------------------------------------------------------*/

const CBoneMaskDefinition*
CRigProfile::FindMask( const CORE::CString& name ) const
{GUCEF_TRACE;

    TMaskMap::const_iterator i = masks.find( name );
    return i != masks.end() ? &(*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRigProfile::Serialize( CORE::CDataNode& domRootNode                        ,
                        const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_finalized )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigProfile: Cannot write profile \"" << id << "\" before it is finalised" );
        return false;
    }
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "id", id )                               ||
         !domRootNode.SetAttribute( "displayName", displayName )             ||
         !domRootNode.SetAttribute( "referencePose", referencePose )         ||
         !domRootNode.SetAttribute( "heightRole", heightRole )               ||
         !domRootNode.SetAttribute( "rootRole", rootRole ) )
        return false;
    if ( !muscleTableId.IsNULLOrEmpty() && !domRootNode.SetAttribute( "muscles", muscleTableId ) )
        return false;

    CORE::CDataNode* spaceNode = domRootNode.AddChild( "space", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == spaceNode                           ||
         !spaceNode->SetAttribute( "up", spaceUp )         ||
         !spaceNode->SetAttribute( "forward", spaceForward ) ||
         !spaceNode->SetAttribute( "left", spaceLeft )     ||
         !spaceNode->SetAttribute( "units", spaceUnits ) )
        return false;

    CORE::CDataNode* rolesNode = domRootNode.AddChild( "roles", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == rolesNode )
        return false;
    for ( size_t i=0; i<m_roles.size(); ++i )
    {
        CORE::CDataNode* roleNode = rolesNode->AddChild( "role", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == roleNode || !m_roles[ i ].Serialize( *roleNode, settings ) )
            return false;
    }

    if ( !masks.empty() )
    {
        CORE::CDataNode* masksNode = domRootNode.AddChild( "masks", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == masksNode )
            return false;
        TMaskMap::const_iterator i = masks.begin();
        while ( i != masks.end() )
        {
            CORE::CDataNode* maskNode = masksNode->AddChild( (*i).first, GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == maskNode || !(*i).second.SerializeEntries( *maskNode ) )
                return false;
            ++i;
        }
    }
    return WriteStringListMember( domRootNode, "aliases", aliasTableIds );
}

/*-------------------------------------------------------------------------*/

bool
CRigProfile::Deserialize( const CORE::CDataNode& domRootNode                  ,
                          const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;

    CRigProfile parsed;
    parsed.id = ReadStringMember( domRootNode, "id" );
    parsed.displayName = ReadStringMember( domRootNode, "displayName" );
    parsed.referencePose = ReadStringMember( domRootNode, "referencePose" );
    parsed.heightRole = ReadStringMember( domRootNode, "heightRole" );
    parsed.rootRole = ReadStringMember( domRootNode, "rootRole" );
    parsed.muscleTableId = ReadStringMember( domRootNode, "muscles" );

    const CORE::CDataNode* spaceNode = domRootNode.FindChild( "space" );
    if ( GUCEF_NULL != spaceNode )
    {
        parsed.spaceUp = ReadStringMember( *spaceNode, "up" );
        parsed.spaceForward = ReadStringMember( *spaceNode, "forward" );
        parsed.spaceLeft = ReadStringMember( *spaceNode, "left" );
        parsed.spaceUnits = ReadStringMember( *spaceNode, "units" );
        if ( !( parsed.spaceUp == "+Y" ) || !( parsed.spaceForward == "+Z" ) || !( parsed.spaceLeft == "+X" ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigProfile: \"" << parsed.id << "\": only the space +Y up, +Z forward, +X left is supported" );
            return false;
        }
    }

    if ( !ReadRoleList( domRootNode, "roles", false, parsed, settings ) ||
         !ReadRoleList( domRootNode, "chains", true, parsed, settings ) )
        return false;

    const CORE::CDataNode* masksNode = domRootNode.FindChild( "masks" );
    if ( GUCEF_NULL != masksNode )
    {
        CORE::CDataNode::const_iterator i = masksNode->ConstBegin();
        while ( i != masksNode->ConstEnd() )
        {
            CBoneMaskDefinition mask;
            mask.id = (*i)->GetName();
            if ( !mask.DeserializeEntries( *(*i) ) )
                return false;
            parsed.AddMask( mask.id, mask );
            ++i;
        }
    }
    ReadStringListMember( domRootNode, "aliases", parsed.aliasTableIds );

    if ( !parsed.Finalize() )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CRigProfile::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CRigProfile( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigProfile::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CRigProfile";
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
