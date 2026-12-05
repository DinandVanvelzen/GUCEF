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

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CAnimationTagVocabulary.h"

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

const char* const CAnimationTagVocabulary::FormatName = "tagvocabulary";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAnimationTagVocabulary::TStringVector TStrings;

bool
IsAsciiUpper( UInt32 c )
{
    return c >= 'A' && c <= 'Z';
}

bool
IsAsciiLower( UInt32 c )
{
    return c >= 'a' && c <= 'z';
}

bool
IsAsciiDigit( UInt32 c )
{
    return c >= '0' && c <= '9';
}

/** Letters and digits of ASCII, and every code point beyond it */
bool
IsWordChar( UInt32 c )
{
    return IsAsciiUpper( c ) || IsAsciiLower( c ) || IsAsciiDigit( c ) || c >= 128;
}

CORE::CString
Joined( const TStrings& parts, char separator )
{
    CORE::CString text;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        if ( i > 0 )
            text += separator;
        text += parts[ i ];
    }
    return text;
}

/** A segment in its normal form: lower case, the words joined by '-' */
CORE::CString
NormalizeSegment( const CORE::CString& segment )
{
    const CORE::CString lower = segment.Lowercase();
    TStrings words;
    CORE::CString word;
    for ( UInt32 i=0; i<lower.Length(); ++i )
    {
        const UInt32 c = lower[ i ];
        if ( '-' == c || '_' == c || ' ' == c || '.' == c || '\t' == c )
        {
            if ( !word.IsNULLOrEmpty() )
                words.push_back( word );
            word.Clear();
        }
        else
            word += lower.SubstrFromRange( i, i+1 );
    }
    if ( !word.IsNULLOrEmpty() )
        words.push_back( word );
    return Joined( words, '-' );
}

struct SMatch
{
    CORE::CString tag;
    size_t first;
    size_t count;
};

struct SLongerMatch
{
    bool operator()( const SMatch& a, const SMatch& b ) const
    {
        if ( a.count != b.count )
            return a.count > b.count;
        if ( a.first != b.first )
            return a.first < b.first;
        return a.tag < b.tag;
    }
};

/** A tag ahead of those below it: the paths compared segment by segment */
struct SPathOrder
{
    bool operator()( const CORE::CString& a, const CORE::CString& b ) const
    {
        const TStrings x = a.ParseElements( '/', false );
        const TStrings y = b.ParseElements( '/', false );
        return std::lexicographical_compare( x.begin(), x.end(), y.begin(), y.end() );
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationTagVocabulary::CAnimationTagVocabulary( void )
    : CORE::CIDataNodeSerializable()
    , m_profileId()
    , m_tags()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationTagVocabulary::CAnimationTagVocabulary( const CORE::CString& profileId )
    : CORE::CIDataNodeSerializable()
    , m_profileId( NormalizeSegment( profileId ) )
    , m_tags()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationTagVocabulary::~CAnimationTagVocabulary()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationTagVocabulary::Clear( void )
{GUCEF_TRACE;

    m_profileId.Clear();
    m_tags.clear();
}

/*-------------------------------------------------------------------------*/

void
CAnimationTagVocabulary::SetProfileId( const CORE::CString& profileId )
{GUCEF_TRACE;

    m_profileId = NormalizeSegment( profileId );
    m_tags.clear();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationTagVocabulary::GetProfileId( void ) const
{GUCEF_TRACE;

    return m_profileId;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationTagVocabulary::NormalizeTagPath( const CORE::CString& tagPath )
{GUCEF_TRACE;

    const TStringVector segments = tagPath.ReplaceChar( '\\', '/' ).ParseElements( '/', false );
    TStringVector normal;
    for ( size_t i=0; i<segments.size(); ++i )
    {
        const CORE::CString segment = NormalizeSegment( segments[ i ] );
        if ( !segment.IsNULLOrEmpty() )
            normal.push_back( segment );
    }
    return Joined( normal, '/' );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAnimationTagVocabulary::MakeFullPath( const CORE::CString& tagPath ) const
{GUCEF_TRACE;

    const CORE::CString normal = NormalizeTagPath( tagPath );
    if ( normal.IsNULLOrEmpty() || m_profileId.IsNULLOrEmpty() || normal == m_profileId || 0 == normal.HasSubstr( m_profileId + "/", true ) )
        return normal;
    return m_profileId + "/" + normal;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationTagVocabulary::AddTag( const CORE::CString& tagPath, const TStringVector& aliases )
{GUCEF_TRACE;

    const CORE::CString full = MakeFullPath( tagPath );
    if ( m_profileId.IsNULLOrEmpty() || full.IsNULLOrEmpty() || full == m_profileId )
        return false;
    const TStringVector segments = full.ParseElements( '/', false );
    CORE::CString path = segments[ 0 ];
    for ( size_t i=1; i<segments.size(); ++i )
    {
        path += "/" + segments[ i ];
        m_tags[ path ];
    }
    TStringVector& known = m_tags[ full ];
    for ( size_t i=0; i<aliases.size(); ++i )
    {
        const CORE::CString alias = NormalizeSegment( aliases[ i ] );
        if ( !alias.IsNULLOrEmpty() && alias != segments.back() && known.end() == std::find( known.begin(), known.end(), alias ) )
            known.push_back( alias );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationTagVocabulary::AddTag( const CORE::CString& tagPath )
{GUCEF_TRACE;

    return AddTag( tagPath, TStringVector() );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationTagVocabulary::GetTagCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_tags.size() );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationTagVocabulary::Contains( const CORE::CString& tagPath ) const
{GUCEF_TRACE;

    return m_tags.end() != m_tags.find( MakeFullPath( tagPath ) );
}

/*-------------------------------------------------------------------------*/

void
CAnimationTagVocabulary::ObtainTags( TStringVector& tagPaths ) const
{GUCEF_TRACE;

    tagPaths.clear();
    for ( TTagMap::const_iterator i=m_tags.begin(); i!=m_tags.end(); ++i )
        tagPaths.push_back( (*i).first );
    std::sort( tagPaths.begin(), tagPaths.end(), SPathOrder() );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationTagVocabulary::TryGetAliases( const CORE::CString& tagPath, TStringVector& aliases ) const
{GUCEF_TRACE;

    TTagMap::const_iterator i = m_tags.find( MakeFullPath( tagPath ) );
    if ( i == m_tags.end() )
        return false;
    aliases = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationTagVocabulary::Canonicalize( const CORE::CString& tagPath, CORE::CString& canonical ) const
{GUCEF_TRACE;

    canonical = NormalizeTagPath( tagPath );
    const CORE::CString full = MakeFullPath( tagPath );
    if ( m_tags.end() != m_tags.find( full ) )
    {
        canonical = full;
        return true;
    }
    const TStringVector segments = full.ParseElements( '/', false );
    if ( segments.size() < 2 )
        return false;
    CORE::CString path = segments[ 0 ];
    for ( size_t s=1; s<segments.size(); ++s )
    {
        // the child of what was found so far that the segment names
        CORE::CString found;
        const CORE::CString below = path + "/";
        for ( TTagMap::const_iterator i=m_tags.lower_bound( below ); i!=m_tags.end() && 0 == (*i).first.HasSubstr( below, true ); ++i )
        {
            const CORE::CString child = (*i).first.CutChars( below.Length(), true );
            if ( child.HasChar( '/' ) >= 0 )
                continue;
            if ( child == segments[ s ] )
            {
                found = (*i).first;
                break;
            }
            if ( found.IsNULLOrEmpty() && (*i).second.end() != std::find( (*i).second.begin(), (*i).second.end(), segments[ s ] ) )
                found = (*i).first;
        }
        if ( found.IsNULLOrEmpty() )
            return false;
        path = found;
    }
    canonical = path;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationTagVocabulary::SplitWords( const CORE::CString& name, TStringVector& words )
{GUCEF_TRACE;

    words.clear();
    CORE::CString word;
    UInt32 previous = 0;
    for ( UInt32 i=0; i<name.Length(); ++i )
    {
        const UInt32 c = name[ i ];
        if ( !IsWordChar( c ) )
        {
            if ( !word.IsNULLOrEmpty() )
                words.push_back( word.Lowercase() );
            word.Clear();
            previous = 0;
            continue;
        }
        const UInt32 next = i + 1 < name.Length() ? name[ i+1 ] : 0;
        const bool boundary = !word.IsNULLOrEmpty() &&
                              ( ( IsAsciiUpper( c ) && IsAsciiLower( previous ) ) ||                              // runForward
                                ( IsAsciiUpper( c ) && IsAsciiUpper( previous ) && IsAsciiLower( next ) ) ||      // NPCRun
                                ( IsAsciiDigit( c ) != IsAsciiDigit( previous ) ) );                              // run01
        if ( boundary )
        {
            words.push_back( word.Lowercase() );
            word.Clear();
        }
        word += name.SubstrFromRange( i, i+1 );
        previous = c;
    }
    if ( !word.IsNULLOrEmpty() )
        words.push_back( word.Lowercase() );
}

/*-------------------------------------------------------------------------*/

void
CAnimationTagVocabulary::SuggestTags( const CORE::CString& name, TStringVector& tagPaths ) const
{GUCEF_TRACE;

    tagPaths.clear();
    TStringVector words;
    SplitWords( name, words );
    if ( words.empty() )
        return;

    GUCEF::vector< SMatch > matches;
    for ( TTagMap::const_iterator i=m_tags.begin(); i!=m_tags.end(); ++i )
    {
        TStringVector terms = (*i).second;
        terms.push_back( (*i).first.SubstrToChar( '/', false ) );
        for ( size_t t=0; t<terms.size(); ++t )
        {
            const TStringVector term = terms[ t ].ParseElements( '-', false );
            if ( term.empty() )
                continue;
            // the words of the term one after the other, or written as one word
            CORE::CString together;
            for ( size_t w=0; w<term.size(); ++w )
                together += term[ w ];
            for ( size_t first=0; first<words.size(); ++first )
            {
                SMatch match;
                match.tag = (*i).first;
                match.first = first;
                match.count = 0;
                if ( first + term.size() <= words.size() && std::equal( term.begin(), term.end(), words.begin() + first ) )
                    match.count = term.size();
                else
                if ( words[ first ] == together )
                    match.count = 1;
                if ( match.count > 0 )
                    matches.push_back( match );
            }
        }
    }
    std::sort( matches.begin(), matches.end(), SLongerMatch() );

    GUCEF::vector< SMatch > accepted;
    CORE::CString::StringSet found;
    for ( size_t m=0; m<matches.size(); ++m )
    {
        bool shadowed = false;
        for ( size_t a=0; a<accepted.size() && !shadowed; ++a )
        {
            const bool overlap = matches[ m ].first < accepted[ a ].first + accepted[ a ].count && accepted[ a ].first < matches[ m ].first + matches[ m ].count;
            shadowed = overlap && accepted[ a ].count > matches[ m ].count;
        }
        if ( shadowed )
            continue;
        accepted.push_back( matches[ m ] );
        found.insert( matches[ m ].tag );
    }
    for ( CORE::CString::StringSet::const_iterator f=found.begin(); f!=found.end(); ++f )
    {
        const CORE::CString below = (*f) + "/";
        CORE::CString::StringSet::const_iterator next = found.lower_bound( below );
        if ( next == found.end() || 0 != (*next).HasSubstr( below, true ) )
            tagPaths.push_back( *f );
    }
    std::sort( tagPaths.begin(), tagPaths.end(), SPathOrder() );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationTagVocabulary::Serialize( CORE::CDataNode& domRootNode                            ,
                                    const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    if ( m_profileId.IsNULLOrEmpty() )
        return false;
    TTagMap below;
    const UInt32 prefix = m_profileId.Length() + 1;
    for ( TTagMap::const_iterator i=m_tags.begin(); i!=m_tags.end(); ++i )
        below[ (*i).first.CutChars( prefix, true ) ] = (*i).second;
    return domRootNode.SetAttribute( "format", CORE::CString( FormatName ) )  &&
           domRootNode.SetAttribute( "version", FormatVersion )               &&
           domRootNode.SetAttribute( "profile", m_profileId )                 &&
           WriteStringListMapMember( domRootNode, "tags", below );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationTagVocabulary::Deserialize( const CORE::CDataNode& domRootNode                      ,
                                      const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;
    CAnimationTagVocabulary parsed( ReadStringMember( domRootNode, "profile" ) );
    if ( parsed.m_profileId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationTagVocabulary: The vocabulary names no profile" );
        return false;
    }
    TTagMap tags;
    ReadStringListMapMember( domRootNode, "tags", tags );
    for ( TTagMap::const_iterator i=tags.begin(); i!=tags.end(); ++i )
    {
        if ( !parsed.AddTag( (*i).first, (*i).second ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationTagVocabulary: \"" << (*i).first << "\" is no tag path of profile \"" << parsed.m_profileId << "\"" );
            return false;
        }
    }
    m_profileId = parsed.m_profileId;
    m_tags = parsed.m_tags;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAnimationTagVocabulary::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAnimationTagVocabulary( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationTagVocabulary::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CAnimationTagVocabulary";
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
