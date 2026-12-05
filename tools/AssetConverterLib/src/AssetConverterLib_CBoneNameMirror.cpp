/*
 *  AssetConverterLib: swaps the side markers of bone names (left and right) for the mirroring of rigs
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

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

#include "AssetConverterLib_CBoneNameMirror.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CBoneNameMirror::FallbackSuffix = "_mirror";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The places in a name where a side marker can stand, in the order they are looked for */
enum EMarkerKind
{
    MARKERKIND_WORD = 0     ,
    MARKERKIND_SEPARATED    ,
    MARKERKIND_JOINED       ,

    MARKERKIND_COUNT
};

bool IsUpper( char c ) { return c >= 'A' && c <= 'Z'; }
bool IsLower( char c ) { return c >= 'a' && c <= 'z'; }
bool IsDigit( char c ) { return c >= '0' && c <= '9'; }
/** Bytes of characters outside ASCII count as letters: they never separate */
bool IsLetter( char c ) { return IsUpper( c ) || IsLower( c ) || 0 != ( (unsigned char) c & 0x80 ); }
bool IsSeparator( char c ) { return !IsLetter( c ) && !IsDigit( c ); }
char ToLowerAscii( char c ) { return IsUpper( c ) ? (char) ( c - 'A' + 'a' ) : c; }

/**
 *  A side word ("left" or "right") that stands for itself at 'at': its length, whether it says left and its
 *  replacement; 0 when there is none
 */
UInt32
MatchWord( const char* text, UInt32 size, UInt32 at, bool& isLeft, const char*& replacement )
{
    static const char* const words[ 2 ] = { "left", "right" };
    static const char* const forms[ 2 ][ 3 ] = { { "right", "Right", "RIGHT" }, { "left", "Left", "LEFT" } };
    for ( UInt32 w=0; w<2; ++w )
    {
        UInt32 n = 0;
        while ( '\0' != words[ w ][ n ] && at + n < size && ToLowerAscii( text[ at + n ] ) == words[ w ][ n ] )
            ++n;
        if ( '\0' != words[ w ][ n ] )
            continue;
        UInt32 upper = 0;
        for ( UInt32 i=0; i<n; ++i )
            if ( IsUpper( text[ at + i ] ) )
                ++upper;
        Int32 form = -1;
        if ( 0 == upper )
            form = 0;
        else if ( 1 == upper && IsUpper( text[ at ] ) )
            form = 1;
        else if ( upper == n )
            form = 2;
        if ( form < 0 )
            continue;
        // it starts a part: at the start, after a non-letter, or where camel case begins a new word
        if ( at > 0 && IsLetter( text[ at-1 ] ) && !( 0 != form && IsLower( text[ at-1 ] ) ) )
            continue;
        // and it ends one
        if ( at + n < size && IsLetter( text[ at+n ] ) && !( 2 != form && IsUpper( text[ at+n ] ) ) )
            continue;
        isLeft = 0 == w;
        replacement = forms[ w ][ form ];
        return n;
    }
    return 0;
}

/** A single side letter at 'at' of the kind the rule takes */
bool
MatchLetter( const char* text, UInt32 size, UInt32 at, TBoneNameRule rule, EMarkerKind kind, bool& isLeft, const char*& replacement )
{
    const char c = text[ at ];
    if ( 'l' != ToLowerAscii( c ) && 'r' != ToLowerAscii( c ) )
        return false;
    const bool startsPart = 0 == at || IsSeparator( text[ at-1 ] );
    const bool endsPart = at + 1 == size || IsSeparator( text[ at+1 ] );
    if ( MARKERKIND_SEPARATED == kind )
    {
        if ( size < 2 || !startsPart || !endsPart )
            return false;
        if ( BONENAMERULE_UNDERSCORE == rule || BONENAMERULE_DOT == rule )
        {
            const char wanted = BONENAMERULE_UNDERSCORE == rule ? '_' : '.';
            if ( !( ( at > 0 && wanted == text[ at-1 ] ) || ( at + 1 < size && wanted == text[ at+1 ] ) ) )
                return false;
        }
    }
    else
    {
        if ( !IsUpper( c ) )
            return false;
        const bool prefix = startsPart && at + 2 < size && IsUpper( text[ at+1 ] ) && IsLower( text[ at+2 ] );
        const bool suffix = endsPart && at > 0 && IsLower( text[ at-1 ] );
        if ( !prefix && !suffix )
            return false;
    }
    isLeft = 'l' == ToLowerAscii( c );
    if ( isLeft )
        replacement = IsUpper( c ) ? "R" : "r";
    else
        replacement = IsUpper( c ) ? "L" : "l";
    return true;
}

bool
KindApplies( TBoneNameRule rule, EMarkerKind kind )
{
    switch ( rule )
    {
        case BONENAMERULE_AUTO:         return true;
        case BONENAMERULE_LETTER:       return MARKERKIND_WORD != kind;
        case BONENAMERULE_WORD:         return MARKERKIND_WORD == kind;
        case BONENAMERULE_UNDERSCORE:
        case BONENAMERULE_DOT:          return MARKERKIND_SEPARATED == kind;
        default:                        return false;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/


bool
CBoneNameMirror::ParseRule( const CORE::CString& text, TBoneNameRule& rule )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || text == "auto" )
        rule = BONENAMERULE_AUTO;
    else if ( text == "L/R" )
        rule = BONENAMERULE_LETTER;
    else if ( text == "Left/Right" )
        rule = BONENAMERULE_WORD;
    else if ( text == "_l/_r" )
        rule = BONENAMERULE_UNDERSCORE;
    else if ( text == ".L/.R" )
        rule = BONENAMERULE_DOT;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoneNameMirror::Mirror( const CORE::CString& name, TBoneNameRule rule, CORE::CString& mirrored )
{GUCEF_TRACE;

    const char* text = name.C_String();
    const UInt32 size = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    for ( UInt32 k=0; k<(UInt32) MARKERKIND_COUNT; ++k )
    {
        const EMarkerKind kind = (EMarkerKind) k;
        if ( !KindApplies( rule, kind ) )
            continue;
        CORE::CString result;
        UInt32 copied = 0;
        bool left = false;
        bool right = false;
        UInt32 at = 0;
        while ( at < size )
        {
            bool isLeft = false;
            const char* replacement = GUCEF_NULL;
            UInt32 length = 0;
            if ( MARKERKIND_WORD == kind )
                length = MatchWord( text, size, at, isLeft, replacement );
            else if ( MatchLetter( text, size, at, rule, kind, isLeft, replacement ) )
                length = 1;
            if ( 0 == length )
            {
                ++at;
                continue;
            }
            if ( at > copied )
                result.Append( text + copied, at - copied );
            result.Append( replacement );
            at += length;
            copied = at;
            if ( isLeft )
                left = true;
            else
                right = true;
        }
        if ( !left && !right )
            continue;
        if ( left && right )
            return false;
        if ( size > copied )
            result.Append( text + copied, size - copied );
        mirrored = result;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoneNameMirror::GetFallbackName( const CORE::CString& name )
{GUCEF_TRACE;

    return name + FallbackSuffix;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
