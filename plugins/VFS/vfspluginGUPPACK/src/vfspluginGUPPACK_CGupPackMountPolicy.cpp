/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#include "gucefGUPPACK_CGupPackKeyProviderRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#include "gucefGUPPACK_CGupPackPolicyRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKPOLICYREGISTRY_H ? */

#include "vfspluginGUPPACK_CGupPackMountPolicy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CGupPackMountPolicy::SettingRequiredProfile = "guppack.requiredProfile";
const char* const CGupPackMountPolicy::SettingTrustAnchors = "guppack.trustAnchors";
const char* const CGupPackMountPolicy::SettingTitleId = "guppack.titleId";
const char* const CGupPackMountPolicy::SettingPackId = "guppack.packId";
const char* const CGupPackMountPolicy::SettingMinimumGeneration = "guppack.minimumGeneration";
const char* const CGupPackMountPolicy::SettingKeyProvider = "guppack.keyProvider";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** reads exactly 'size' bytes from twice as many hexadecimal digits */
static bool
ReadHex( const CORE::CString& text, UInt8* bytes, UInt32 size )
{GUCEF_TRACE;

    if ( PACKLIB::CGupPackFormat::ByteLength( text ) != 2 * size )
        return false;
    const char* c = text.C_String();
    for ( UInt32 i = 0; i < 2 * size; ++i )
    {
        UInt8 digit = 0;
        if ( c[ i ] >= '0' && c[ i ] <= '9' )
            digit = (UInt8) ( c[ i ] - '0' );
        else
        if ( c[ i ] >= 'a' && c[ i ] <= 'f' )
            digit = (UInt8) ( c[ i ] - 'a' + 10 );
        else
        if ( c[ i ] >= 'A' && c[ i ] <= 'F' )
            digit = (UInt8) ( c[ i ] - 'A' + 10 );
        else
            return false;
        if ( 0 == ( i & 1 ) )
            bytes[ i / 2 ] = (UInt8) ( digit << 4 );
        else
            bytes[ i / 2 ] = (UInt8) ( bytes[ i / 2 ] | digit );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** reads a decimal number that is not larger than 'maximum' */
static bool
ReadNumber( const CORE::CString& text, UInt64 maximum, UInt64& value )
{GUCEF_TRACE;

    const UInt32 size = PACKLIB::CGupPackFormat::ByteLength( text );
    if ( 0 == size )
        return false;
    value = 0;
    for ( UInt32 i = 0; i < size; ++i )
    {
        const char c = text.C_String()[ i ];
        if ( c < '0' || c > '9' )
            return false;
        const UInt64 digit = (UInt64) ( c - '0' );
        if ( value > ( maximum - digit ) / 10 )
            return false;
        value = value * 10 + digit;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** the text of a setting; the values of a list that was given in parts are one list, any other setting has one value */
static bool
GetText( const CORE::CValueList& list, const char* key, bool isList, CORE::CString& text, CORE::CString& error )
{GUCEF_TRACE;

    const CORE::CValueList::TVariantVector& values = list.GetValueVector( key );
    text.Clear();
    for ( size_t i = 0; i < values.size(); ++i )
    {
        const CORE::CString value = values[ i ].AsString().Trim( true ).Trim( false );
        if ( i > 0 && !isList )
        {
            if ( value == text )
                continue;
            error = CORE::CString( "The mount setting " ) + key + " has more than one value";
            return false;
        }
        text += i > 0 ? "," + value : value;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
CopySetting( const CORE::CValueList& source, const char* key, CORE::CValueList& destination )
{GUCEF_TRACE;

    if ( !source.HasKey( key ) || destination.HasKey( key ) )
        return;
    const CORE::CValueList::TVariantVector& values = source.GetValueVector( key );
    for ( size_t i = 0; i < values.size(); ++i )
        destination.Set( key, values[ i ] );
}

/*-------------------------------------------------------------------------*/

/** the policy that the settings alone describe */
static bool
ReadSettings( const CORE::CValueList& list, PACKLIB::CGupPackTrustPolicy& demands, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CString text;
    if ( list.HasKey( CGupPackMountPolicy::SettingTrustAnchors ) )
    {
        if ( !GetText( list, CGupPackMountPolicy::SettingTrustAnchors, true, text, error ) )
            return false;
        const CORE::CString::StringVector anchors = text.ParseElements( ',', true );
        for ( size_t i = 0; i < anchors.size(); ++i )
        {
            const CORE::CString anchor = anchors[ i ].Trim( true ).Trim( false );
            const Int32 separator = anchor.HasChar( '@' );
            UInt64 channel = PACKLIB::CGupPackTrustPolicy::AnyChannel;
            UInt8 key[ 32 ];
            if ( !ReadHex( separator < 0 ? anchor : anchor.SubstrToIndex( (UInt32) separator, true ), key, 32 ) ||
                 ( separator >= 0 && !ReadNumber( anchor.SubstrToIndex( (UInt32) separator + 1, false ), PACKLIB::CGupPackTrustPolicy::AnyChannel - 1, channel ) ) )
            {
                error = CORE::CString( "The mount setting " ) + CGupPackMountPolicy::SettingTrustAnchors + " is not a list of public keys of 64 hexadecimal digits, each with \"@\" and a channel or without";
                return false;
            }
            demands.AddTrustAnchor( key, (UInt32) channel );
        }
        if ( 0 == demands.GetTrustAnchorCount() )
        {
            error = CORE::CString( "The mount setting " ) + CGupPackMountPolicy::SettingTrustAnchors + " has no public key";
            return false;
        }
        demands.SetRequiredProfile( 1 );
    }
    if ( list.HasKey( CGupPackMountPolicy::SettingRequiredProfile ) )
    {
        static const char* const profiles[] = { "open", "signed", "protected", "protectedhidden" };
        if ( !GetText( list, CGupPackMountPolicy::SettingRequiredProfile, false, text, error ) )
            return false;
        const CORE::CString name = text;
        const CORE::CString lowerName = name.Lowercase();
        UInt32 profile = 0;
        while ( profile < 4 && lowerName != profiles[ profile ] )
            ++profile;
        if ( 4 == profile )
        {
            error = CORE::CString( "The mount setting " ) + CGupPackMountPolicy::SettingRequiredProfile + " is not open, signed, protected or protectedHidden: \"" + name + "\"";
            return false;
        }
        demands.SetRequiredProfile( profile );
    }
    UInt8 id[ 16 ];
    if ( list.HasKey( CGupPackMountPolicy::SettingTitleId ) )
    {
        if ( !GetText( list, CGupPackMountPolicy::SettingTitleId, false, text, error ) )
            return false;
        if ( !ReadHex( text, id, 16 ) )
        {
            error = CORE::CString( "The mount setting " ) + CGupPackMountPolicy::SettingTitleId + " is not an id of 32 hexadecimal digits";
            return false;
        }
        demands.RestrictToTitle( id );
    }
    if ( list.HasKey( CGupPackMountPolicy::SettingPackId ) )
    {
        if ( !GetText( list, CGupPackMountPolicy::SettingPackId, true, text, error ) )
            return false;
        const CORE::CString::StringVector ids = text.ParseElements( ',', true );
        bool valid = !ids.empty();
        for ( size_t i = 0; i < ids.size() && valid; ++i )
        {
            valid = ReadHex( ids[ i ].Trim( true ).Trim( false ), id, 16 );
            if ( valid )
                demands.AddAllowedPackId( id );
        }
        if ( !valid )
        {
            error = CORE::CString( "The mount setting " ) + CGupPackMountPolicy::SettingPackId + " is not a list of ids of 32 hexadecimal digits";
            return false;
        }
    }
    if ( list.HasKey( CGupPackMountPolicy::SettingMinimumGeneration ) )
    {
        UInt64 generation = 0;
        if ( !GetText( list, CGupPackMountPolicy::SettingMinimumGeneration, false, text, error ) )
            return false;
        if ( !ReadNumber( text, GUCEF_UINT64MAX, generation ) )
        {
            error = CORE::CString( "The mount setting " ) + CGupPackMountPolicy::SettingMinimumGeneration + " is not a number";
            return false;
        }
        demands.SetMinimumGeneration( generation );
    }
    if ( list.HasKey( CGupPackMountPolicy::SettingKeyProvider ) )
    {
        if ( !GetText( list, CGupPackMountPolicy::SettingKeyProvider, false, text, error ) )
            return false;
        const CORE::CString name = text;
        PACKLIB::IGupPackKeyProvider* provider = PACKLIB::CGupPackKeyProviderRegistry::Instance().Find( name );
        if ( GUCEF_NULL == provider )
        {
            error = "No key provider is registered with the name \"" + name + "\"";
            return false;
        }
        demands.SetKeyProvider( provider );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CGupPackMountPolicy::HasSettings( const CORE::CValueList& archiveSpecificSettings )
{GUCEF_TRACE;

    return archiveSpecificSettings.HasKey( SettingRequiredProfile )   ||
           archiveSpecificSettings.HasKey( SettingTrustAnchors )      ||
           archiveSpecificSettings.HasKey( SettingTitleId )           ||
           archiveSpecificSettings.HasKey( SettingPackId )            ||
           archiveSpecificSettings.HasKey( SettingMinimumGeneration ) ||
           archiveSpecificSettings.HasKey( SettingKeyProvider );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackMountPolicy::Combine( const CORE::CValueList& archiveSpecificSettings ,
                              const PACKLIB::CGupPackTrustPolicy* codePolicy  ,
                              PACKLIB::CGupPackTrustPolicy& policy            ,
                              CORE::CString& error                            )
{GUCEF_TRACE;

    if ( !HasSettings( archiveSpecificSettings ) )
    {
        policy = GUCEF_NULL != codePolicy ? *codePolicy : PACKLIB::CGupPackTrustPolicy();
        return true;
    }
    PACKLIB::CGupPackTrustPolicy demands;
    if ( !ReadSettings( archiveSpecificSettings, demands, error ) )
        return false;
    if ( GUCEF_NULL == codePolicy )
    {
        policy = demands;
        return true;
    }
    PACKLIB::CGupPackTrustPolicy combined( *codePolicy );
    if ( !combined.Restrict( demands, error ) )
    {
        error = "The settings of the mount do not fit the policy that the application set for it: " + error;
        return false;
    }
    policy = combined;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackMountPolicy::GetPolicyPath( const VFS::CString& archiveName, const VFS::CArchiveSettings* settings )
{GUCEF_TRACE;

    return GUCEF_NULL != settings && !settings->GetMountPath().IsNULLOrEmpty() ? settings->GetMountPath() : archiveName;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackMountPolicy::Resolve( const VFS::CString& archiveName      ,
                              const VFS::CArchiveSettings* settings ,
                              PACKLIB::CGupPackTrustPolicy& policy  ,
                              bool& havePolicy                      ,
                              CORE::CString& error                  )
{GUCEF_TRACE;

    PACKLIB::CGupPackTrustPolicy codePolicy;
    const bool haveCodePolicy = PACKLIB::CGupPackPolicyRegistry::Instance().FindPolicy( GetPolicyPath( archiveName, settings ), codePolicy );
    if ( GUCEF_NULL == settings || !HasSettings( settings->GetArchiveSpecificSettings() ) )
    {
        policy = codePolicy;
        havePolicy = haveCodePolicy;
        return true;
    }
    havePolicy = true;
    return Combine( settings->GetArchiveSpecificSettings(), haveCodePolicy ? &codePolicy : GUCEF_NULL, policy, error );
}

/*-------------------------------------------------------------------------*/

void
CGupPackMountPolicy::Inherit( const CORE::CValueList& outerSettings, CORE::CValueList& nestedSettings )
{GUCEF_TRACE;

    CopySetting( outerSettings, SettingRequiredProfile, nestedSettings );
    CopySetting( outerSettings, SettingTrustAnchors, nestedSettings );
    CopySetting( outerSettings, SettingTitleId, nestedSettings );
    CopySetting( outerSettings, SettingKeyProvider, nestedSettings );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
