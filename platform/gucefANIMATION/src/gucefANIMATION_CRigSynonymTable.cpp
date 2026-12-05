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

#include <algorithm>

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

#include "gucefANIMATION_CRigSynonymTable.h"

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

const char* const CRigSynonymTable::FormatName = "rigsynonyms";
const UInt32 CRigSynonymTable::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
WithoutBlanks( const CORE::CString& text )
{GUCEF_TRACE;

    return text.RemoveChar( ' ' ).Lowercase();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigSynonymTable::CRigSynonymTable( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , m_synonymsOfWord()
    , m_wordOfSynonym()
    , m_noise()
    , m_exclusions()
    , m_noiseSet()
    , m_exclusionSet()
    , m_series()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigSynonymTable::CRigSynonymTable( const CRigSynonymTable& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , m_synonymsOfWord( src.m_synonymsOfWord )
    , m_wordOfSynonym( src.m_wordOfSynonym )
    , m_noise( src.m_noise )
    , m_exclusions( src.m_exclusions )
    , m_noiseSet( src.m_noiseSet )
    , m_exclusionSet( src.m_exclusionSet )
    , m_series( src.m_series )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigSynonymTable::~CRigSynonymTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigSynonymTable&
CRigSynonymTable::operator=( const CRigSynonymTable& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        m_synonymsOfWord = src.m_synonymsOfWord;
        m_wordOfSynonym = src.m_wordOfSynonym;
        m_noise = src.m_noise;
        m_exclusions = src.m_exclusions;
        m_noiseSet = src.m_noiseSet;
        m_exclusionSet = src.m_exclusionSet;
        m_series = src.m_series;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CRigSynonymTable::AddSynonym( const CORE::CString& word, const CORE::CString& synonym )
{GUCEF_TRACE;

    const CORE::CString key = WithoutBlanks( word );
    const CORE::CString other = WithoutBlanks( synonym );
    if ( key.IsNULLOrEmpty() || other.IsNULLOrEmpty() )
        return;
    m_wordOfSynonym[ key ] = key;
    m_wordOfSynonym[ other ] = key;
    TStringVector& list = m_synonymsOfWord[ key ];
    if ( !( other == key ) && std::find( list.begin(), list.end(), other ) == list.end() )
        list.push_back( other );
}

/*-------------------------------------------------------------------------*/

void
CRigSynonymTable::AddSynonyms( const CORE::CString& word, const CORE::CString& synonyms )
{GUCEF_TRACE;

    const TStringVector parts = synonyms.ParseElements( '|', false );
    for ( size_t i=0; i<parts.size(); ++i )
        AddSynonym( word, parts[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CRigSynonymTable::AddNoiseWords( const CORE::CString& words )
{GUCEF_TRACE;

    const TStringVector parts = words.ParseElements( '|', false );
    for ( size_t i=0; i<parts.size(); ++i )
    {
        const CORE::CString word = parts[ i ].Lowercase();
        if ( m_noiseSet.insert( word ).second )
            m_noise.push_back( word );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigSynonymTable::AddExclusionWords( const CORE::CString& words )
{GUCEF_TRACE;

    const TStringVector parts = words.ParseElements( '|', false );
    for ( size_t i=0; i<parts.size(); ++i )
    {
        const CORE::CString word = parts[ i ].Lowercase();
        if ( m_exclusionSet.insert( word ).second )
            m_exclusions.push_back( word );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigSynonymTable::AddSeries( const CORE::CString& base, const CORE::CString& roles )
{GUCEF_TRACE;

    const TStringVector parts = roles.ParseElements( '|', false );
    if ( !base.IsNULLOrEmpty() && !parts.empty() )
        m_series[ base.Lowercase() ] = parts;
}

/*-------------------------------------------------------------------------*/

void
CRigSynonymTable::Canonicalize( const TStringVector& words, TStringVector& canonical ) const
{GUCEF_TRACE;

    TStringVector meaningful;
    for ( size_t i=0; i<words.size(); ++i )
    {
        if ( m_noiseSet.find( words[ i ] ) == m_noiseSet.end() )
            meaningful.push_back( words[ i ] );
    }

    canonical.clear();
    size_t start = 0;
    while ( start < meaningful.size() )
    {
        // the longest run from here that is a synonym
        size_t end = meaningful.size();
        for ( ; end>start; --end )
        {
            CORE::CString joined;
            for ( size_t i=start; i<end; ++i )
                joined += meaningful[ i ];
            TStringToStringMap::const_iterator found = m_wordOfSynonym.find( joined );
            if ( found != m_wordOfSynonym.end() )
            {
                canonical.push_back( (*found).second );
                break;
            }
        }
        if ( end == start )
        {
            canonical.push_back( meaningful[ start ] );
            ++start;
        }
        else
            start = end;
    }
    std::sort( canonical.begin(), canonical.end() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigSynonymTable::JoinWords( const TStringVector& words )
{GUCEF_TRACE;

    CORE::CString joined;
    for ( size_t i=0; i<words.size(); ++i )
    {
        if ( i > 0 )
            joined += ' ';
        joined += words[ i ];
    }
    return joined;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigSynonymTable::GetKey( const TStringVector& words ) const
{GUCEF_TRACE;

    TStringVector canonical;
    Canonicalize( words, canonical );
    return JoinWords( canonical );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigSynonymTable::GetKeyOfText( const CORE::CString& text ) const
{GUCEF_TRACE;

    return GetKey( text.Lowercase().ParseElements( ' ', false ) );
}

/*-------------------------------------------------------------------------*/

bool
CRigSynonymTable::IsExclusionWord( const CORE::CString& word ) const
{GUCEF_TRACE;

    return m_exclusionSet.find( word ) != m_exclusionSet.end();
}

/*-------------------------------------------------------------------------*/

bool
CRigSynonymTable::FindSeries( const CORE::CString& baseKey, TStringVector& roleKeys ) const
{GUCEF_TRACE;

    roleKeys.clear();
    TStringListMap::const_iterator i = m_series.begin();
    while ( i != m_series.end() )
    {
        if ( GetKeyOfText( (*i).first ) == baseKey )
        {
            for ( size_t n=0; n<(*i).second.size(); ++n )
                roleKeys.push_back( GetKeyOfText( (*i).second[ n ] ) );
            return true;
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigSynonymTable::Serialize( CORE::CDataNode& domRootNode                            ,
                             const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    if ( id.IsNULLOrEmpty() )
        return false;
    return domRootNode.SetAttribute( "format", CORE::CString( FormatName ) )  &&
           domRootNode.SetAttribute( "version", FormatVersion )               &&
           domRootNode.SetAttribute( "id", id )                               &&
           WriteStringListMapMember( domRootNode, "words", m_synonymsOfWord ) &&
           WriteStringListMember( domRootNode, "noise", m_noise )             &&
           WriteStringListMember( domRootNode, "partialExclusions", m_exclusions ) &&
           WriteStringListMapMember( domRootNode, "series", m_series );
}

/*-------------------------------------------------------------------------*/

bool
CRigSynonymTable::Deserialize( const CORE::CDataNode& domRootNode                      ,
                               const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;
    CRigSynonymTable parsed;
    parsed.id = ReadStringMember( domRootNode, "id" );
    if ( parsed.id.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigSynonymTable: The table has no id" );
        return false;
    }

    TStringListMap words;
    ReadStringListMapMember( domRootNode, "words", words );
    TStringListMap::const_iterator i = words.begin();
    while ( i != words.end() )
    {
        parsed.AddSynonym( (*i).first, (*i).first );
        for ( size_t n=0; n<(*i).second.size(); ++n )
            parsed.AddSynonym( (*i).first, (*i).second[ n ] );
        ++i;
    }
    TStringVector list;
    ReadStringListMember( domRootNode, "noise", list );
    for ( size_t n=0; n<list.size(); ++n )
        parsed.AddNoiseWords( list[ n ] );
    ReadStringListMember( domRootNode, "partialExclusions", list );
    for ( size_t n=0; n<list.size(); ++n )
        parsed.AddExclusionWords( list[ n ] );
    ReadStringListMapMember( domRootNode, "series", parsed.m_series );

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CRigSynonymTable::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CRigSynonymTable( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigSynonymTable::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CRigSynonymTable";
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
