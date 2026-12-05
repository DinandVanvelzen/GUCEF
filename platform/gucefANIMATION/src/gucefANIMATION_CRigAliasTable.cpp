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

#include "gucefANIMATION_CRigAliasTable.h"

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

const char* const CRigAliasTable::FormatName = "rigaliases";
const UInt32 CRigAliasTable::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
AppendNames( CRigAliasTable::TStringVector& list, const CORE::CString& names )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = names.ParseElements( '|', false );
    list.insert( list.end(), parts.begin(), parts.end() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigAliasTable::CRigAliasTable( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , profileId()
    , prefixes()
    , aliases()
    , ignore()
    , derived()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigAliasTable::CRigAliasTable( const CRigAliasTable& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , profileId( src.profileId )
    , prefixes( src.prefixes )
    , aliases( src.aliases )
    , ignore( src.ignore )
    , derived( src.derived )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigAliasTable::~CRigAliasTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigAliasTable&
CRigAliasTable::operator=( const CRigAliasTable& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        profileId = src.profileId;
        prefixes = src.prefixes;
        aliases = src.aliases;
        ignore = src.ignore;
        derived = src.derived;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CRigAliasTable::AddAliases( const CORE::CString& role, const CORE::CString& names )
{GUCEF_TRACE;

    AppendNames( aliases[ role ], names );
}

/*-------------------------------------------------------------------------*/

void
CRigAliasTable::AddDerivedAliases( const CORE::CString& role, const CORE::CString& names )
{GUCEF_TRACE;

    AppendNames( derived[ role ], names );
}

/*-------------------------------------------------------------------------*/

void
CRigAliasTable::CollectProblems( const CRigProfile* profile, TStringVector& found ) const
{GUCEF_TRACE;

    if ( id.IsNULLOrEmpty() )
        found.push_back( "the alias table has no id" );
    if ( profileId.IsNULLOrEmpty() )
        found.push_back( "the alias table names no profile" );
    if ( GUCEF_NULL != profile && !( profile->id == profileId ) )
        found.push_back( CORE::CString( "the alias table belongs to profile \"" ) + profileId + "\", not \"" + profile->id + "\"" );

    const TRoleAliasMap* const maps[ 2 ] = { &aliases, &derived };
    for ( UInt32 m=0; m<2; ++m )
    {
        TRoleAliasMap::const_iterator i = maps[ m ]->begin();
        while ( i != maps[ m ]->end() )
        {
            if ( GUCEF_NULL != profile )
            {
                const Int32 role = profile->FindRole( (*i).first );
                if ( role < 0 )
                    found.push_back( CORE::CString( "role \"" ) + (*i).first + "\" does not exist in the profile" );
                else
                if ( 1 == m && ROLEKIND_DERIVED != profile->GetRole( static_cast< UInt32 >( role ) ).kind )
                    found.push_back( CORE::CString( "role \"" ) + (*i).first + "\" is listed as derived and is not a derived role" );
            }
            for ( size_t n=0; n<(*i).second.size(); ++n )
            {
                if ( (*i).second[ n ].IsNULLOrEmpty() )
                    found.push_back( CORE::CString( "role \"" ) + (*i).first + "\" has an empty name" );
            }
            ++i;
        }
    }
    for ( size_t n=0; n<ignore.size(); ++n )
    {
        if ( ignore[ n ].IsNULLOrEmpty() )
            found.push_back( "an ignore pattern is empty" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigAliasTable::Validate( TStringVector* problems ) const
{GUCEF_TRACE;

    TStringVector found;
    CollectProblems( GUCEF_NULL, found );
    for ( size_t i=0; i<found.size(); ++i )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigAliasTable: \"" << id << "\": " << found[ i ] );
    if ( GUCEF_NULL != problems )
        problems->insert( problems->end(), found.begin(), found.end() );
    return found.empty();
}

/*-------------------------------------------------------------------------*/

bool
CRigAliasTable::ValidateAgainst( const CRigProfile& profile, TStringVector* problems ) const
{GUCEF_TRACE;

    TStringVector found;
    CollectProblems( &profile, found );
    for ( size_t i=0; i<found.size(); ++i )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigAliasTable: \"" << id << "\": " << found[ i ] );
    if ( GUCEF_NULL != problems )
        problems->insert( problems->end(), found.begin(), found.end() );
    return found.empty();
}

/*-------------------------------------------------------------------------*/

bool
CRigAliasTable::Serialize( CORE::CDataNode& domRootNode                            ,
                           const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    if ( !Validate() )
        return false;
    return domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) &&
           domRootNode.SetAttribute( "version", FormatVersion )              &&
           domRootNode.SetAttribute( "id", id )                              &&
           domRootNode.SetAttribute( "profile", profileId )                  &&
           WriteStringListMember( domRootNode, "prefixes", prefixes )        &&
           WriteStringListMapMember( domRootNode, "aliases", aliases )       &&
           WriteStringListMember( domRootNode, "ignore", ignore )            &&
           WriteStringListMapMember( domRootNode, "derived", derived );
}

/*-------------------------------------------------------------------------*/

bool
CRigAliasTable::Deserialize( const CORE::CDataNode& domRootNode                      ,
                             const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;
    CRigAliasTable parsed;
    parsed.id = ReadStringMember( domRootNode, "id" );
    parsed.profileId = ReadStringMember( domRootNode, "profile" );
    ReadStringListMember( domRootNode, "prefixes", parsed.prefixes );
    ReadStringListMapMember( domRootNode, "aliases", parsed.aliases );
    ReadStringListMember( domRootNode, "ignore", parsed.ignore );
    ReadStringListMapMember( domRootNode, "derived", parsed.derived );

    // an empty prefix is how a family states that it has none
    TStringVector given;
    given.swap( parsed.prefixes );
    for ( size_t i=0; i<given.size(); ++i )
    {
        if ( !given[ i ].IsNULLOrEmpty() )
            parsed.prefixes.push_back( given[ i ] );
    }

    if ( !parsed.Validate() )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CRigAliasTable::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CRigAliasTable( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigAliasTable::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CRigAliasTable";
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
