/*
 *  AssetConverterLib: the form of the references in an index file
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

#include "AssetConverterLib_CPackBuildReferenceForm.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H
#include "AssetConverterLib_CIPackBuildReferenceCodec.h"
#define ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H ? */

/*-------------------------------------------------------------------------//

//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** literal text or a placeholder of a form */
class CFormToken
{
    public:

    bool IsPlaceholder( void ) const { return m_isPlaceholder; }
    void SetIsPlaceholder( bool value ) { m_isPlaceholder = value; }

    /** The literal, or the name of the placeholder */
    const CORE::CString& GetText( void ) const { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    /** Of the optional part it stands in, -1 for none */
    Int32 GetGroup( void ) const { return m_group; }
    void SetGroup( Int32 value ) { m_group = value; }

    CFormToken( void )
        : m_isPlaceholder( false ), m_text(), m_group( -1 )
    {
    }

    private:

    bool m_isPlaceholder;
    CORE::CString m_text;
    Int32 m_group;
};

typedef GUCEF::vector< CFormToken > TFormTokenVector;

/*-------------------------------------------------------------------------*/

bool
ReadFormTokens( const CORE::CString& form, TFormTokenVector& tokens, Int32& groups, CORE::CString& reason )
{GUCEF_TRACE;

    const char* text = form.C_String();
    const size_t length = form.ByteSize() > 0 ? form.ByteSize() - 1 : 0;
    CORE::CString::StringVector names;
    Int32 group = -1;
    groups = 0;
    size_t i = 0;
    while ( i < length )
    {
        CFormToken token;
        token.SetGroup( group );
        if ( '[' == text[ i ] )
        {
            if ( group >= 0 )
            {
                reason = "Optional parts cannot stand within each other in the form " + form;
                return false;
            }
            group = groups++;
            ++i;
            continue;
        }
        if ( ']' == text[ i ] )
        {
            if ( group < 0 )
            {
                reason = "A \"]\" without a \"[\" in the form " + form;
                return false;
            }
            group = -1;
            ++i;
            continue;
        }
        if ( '{' == text[ i ] )
        {
            const size_t start = ++i;
            while ( i < length && '}' != text[ i ] )
                ++i;
            if ( i >= length || i == start )
            {
                reason = "A placeholder is not closed or has no name in the form " + form;
                return false;
            }
            token.SetIsPlaceholder( true );
            token.SetText( CIPackBuildReferenceCodec::ToText( text + start, i - start ) );
            ++i;
            for ( size_t n=0; n<names.size(); ++n )
            {
                if ( names[ n ] == token.GetText() )
                {
                    reason = "The placeholder " + token.GetText() + " stands twice in the form " + form;
                    return false;
                }
            }
            names.push_back( token.GetText() );
            if ( !tokens.empty() && tokens.back().IsPlaceholder() )
            {
                reason = "Two placeholders stand side by side in the form " + form;
                return false;
            }
            tokens.push_back( token );
            continue;
        }
        const size_t start = i;
        while ( i < length && '[' != text[ i ] && ']' != text[ i ] && '{' != text[ i ] )
            ++i;
        token.SetText( CIPackBuildReferenceCodec::ToText( text + start, i - start ) );
        tokens.push_back( token );
    }
    if ( group >= 0 )
    {
        reason = "A \"[\" without a \"]\" in the form " + form;
        return false;
    }
    for ( size_t t=0; t<tokens.size(); ++t )
        if ( tokens[ t ].IsPlaceholder() && tokens[ t ].GetText() == "path" && tokens[ t ].GetGroup() < 0 )
            return true;
    reason = "The form " + form + " needs one {path} outside of optional parts";
    return false;
}

/*-------------------------------------------------------------------------*/

/** a placeholder takes the shortest text, at least one byte, that lets the rest fit */
bool
MatchFormTokens( const TFormTokenVector& tokens, size_t token, const char* value, size_t length, size_t pos, GUCEF::vector< CORE::CString >& found )
{GUCEF_TRACE;

    if ( token == tokens.size() )
        return pos == length;

    const CFormToken& current = tokens[ token ];
    if ( !current.IsPlaceholder() )
    {
        const size_t size = current.GetText().ByteSize() - 1;
        return pos + size <= length && 0 == memcmp( value + pos, current.GetText().C_String(), size ) &&
               MatchFormTokens( tokens, token+1, value, length, pos + size, found );
    }

    const bool isLast = token + 1 == tokens.size();
    for ( size_t end = isLast ? length : pos + 1; end <= length; ++end )
    {
        if ( end > pos && MatchFormTokens( tokens, token+1, value, length, end, found ) )
        {
            found[ token ] = CIPackBuildReferenceCodec::ToText( value + pos, end - pos );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** the name under which the parts note that an optional part without a placeholder was there */
CORE::CString
MakeGroupMark( Int32 group )
{GUCEF_TRACE;

    return "#" + CORE::ToString( (UInt32) group );
}

}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceForm::CPackBuildReferenceForm( void )
    : m_form()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceForm::~CPackBuildReferenceForm()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceForm::Parse( const CORE::CString& form, CORE::CString& reason )
{GUCEF_TRACE;

    TFormTokenVector tokens;
    Int32 groups = 0;
    if ( !ReadFormTokens( form, tokens, groups, reason ) )
        return false;
    if ( groups > 8 )
    {
        reason = "More than 8 optional parts in the form " + form;
        return false;
    }
    m_form = form;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceForm::Split( const CORE::CString& value, CORE::CDataNode& parts ) const
{GUCEF_TRACE;

    TFormTokenVector tokens;
    Int32 groups = 0;
    CORE::CString reason;
    if ( !ReadFormTokens( m_form, tokens, groups, reason ) || value.IsNULLOrEmpty() )
        return false;

    // every choice of optional parts, the fullest first
    for ( UInt32 left=0; left < ( 1u << groups ); ++left )
    {
        const UInt32 present = ( ( 1u << groups ) - 1 ) & ~left;
        TFormTokenVector used;
        for ( size_t t=0; t<tokens.size(); ++t )
            if ( tokens[ t ].GetGroup() < 0 || 0 != ( present & ( 1u << tokens[ t ].GetGroup() ) ) )
                used.push_back( tokens[ t ] );

        GUCEF::vector< CORE::CString > found( used.size() );
        if ( !MatchFormTokens( used, 0, value.C_String(), value.ByteSize() - 1, 0, found ) )
            continue;

        parts.Clear();
        for ( size_t t=0; t<used.size(); ++t )
            if ( used[ t ].IsPlaceholder() )
                parts.SetAttribute( used[ t ].GetText(), CORE::CVariant( found[ t ] ) );
        for ( Int32 g=0; g<groups; ++g )
            if ( 0 != ( present & ( 1u << g ) ) )
                parts.SetAttribute( MakeGroupMark( g ), CORE::CVariant( CORE::CString( "1" ) ) );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceForm::Join( const CORE::CDataNode& parts, CORE::CString& value ) const
{GUCEF_TRACE;

    TFormTokenVector tokens;
    Int32 groups = 0;
    CORE::CString reason;
    if ( !ReadFormTokens( m_form, tokens, groups, reason ) )
        return false;

    // an optional part is written when its placeholders are there, one without any when it was found
    GUCEF::vector< bool > present( (size_t) groups, false );
    for ( Int32 g=0; g<groups; ++g )
    {
        bool hasPlaceholder = false;
        bool complete = true;
        for ( size_t t=0; t<tokens.size(); ++t )
        {
            if ( tokens[ t ].GetGroup() != g || !tokens[ t ].IsPlaceholder() )
                continue;
            hasPlaceholder = true;
            complete = complete && parts.IsAttribute( tokens[ t ].GetText() );
        }
        present[ g ] = hasPlaceholder ? complete : parts.IsAttribute( MakeGroupMark( g ) );
    }

    CORE::CString result;
    for ( size_t t=0; t<tokens.size(); ++t )
    {
        if ( tokens[ t ].GetGroup() >= 0 && !present[ tokens[ t ].GetGroup() ] )
            continue;
        if ( !tokens[ t ].IsPlaceholder() )
            result += tokens[ t ].GetText();
        else if ( parts.IsAttribute( tokens[ t ].GetText() ) )
            result += parts.GetAttributeValue( tokens[ t ].GetText() ).AsString();
        else
            return false;
    }
    value = result;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
