/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#include <string.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H
#include "gucefASSETSTORE_CAssetRevisionEntry.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H ? */

#include "gucefASSETSTORE_CAssetAdjustmentKind.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char StemToken[] = "{stem}";
const char NameToken[] = "{name}";
const UInt32 TokenBytes = 6;

/** Whether text[ t.. ] matches the template from p on: literal bytes and "{name}" for one or more bytes without a '/' */
bool
MatchTemplateAt( const char* text, UInt32 textLength, UInt32 t, const char* tmpl, UInt32 tmplLength, UInt32 p )
{
    while ( p < tmplLength )
    {
        if ( p + TokenBytes <= tmplLength && 0 == memcmp( tmpl + p, NameToken, TokenBytes ) )
        {
            for ( UInt32 end=t+1; end<=textLength && '/' != text[ end-1 ]; ++end )
                if ( MatchTemplateAt( text, textLength, end, tmpl, tmplLength, p + TokenBytes ) )
                    return true;
            return false;
        }
        if ( t >= textLength || text[ t ] != tmpl[ p ] )
            return false;
        ++t;
        ++p;
    }
    return t == textLength;
}

bool
MatchGlobAt( const char* text, UInt32 textLength, UInt32 t, const char* glob, UInt32 globLength, UInt32 g )
{
    while ( g < globLength )
    {
        if ( '*' == glob[ g ] )
        {
            for ( UInt32 skip=t; skip<=textLength; ++skip )
                if ( MatchGlobAt( text, textLength, skip, glob, globLength, g+1 ) )
                    return true;
            return false;
        }
        if ( t >= textLength || ( '?' != glob[ g ] && text[ t ] != glob[ g ] ) )
            return false;
        ++t;
        ++g;
    }
    return t == textLength;
}

CORE::CString
LastPartOf( const CORE::CString& path )
{
    const CORE::CString normalized = path.ReplaceChar( '\\', '/' );
    const Int32 slash = normalized.HasChar( '/', false );
    return slash >= 0 ? normalized.CutChars( (UInt32) slash + 1, true ) : normalized;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetAdjustmentKind::EffectReimport = "reimport";
const CORE::CString CAssetAdjustmentKind::EffectRecook = "recook";
const CORE::CString CAssetAdjustmentKind::EffectOverlay = "overlay";

/*-------------------------------------------------------------------------*/

CAssetAdjustmentKind::CAssetAdjustmentKind( void )
    : CORE::CIDataNodeSerializable()
    , kind()
    , tier()
    , targets()
    , placement()
    , patterns()
    , maxBytes( 0 )
    , consumer()
    , effect()
    , authoredInput( false )
    , addsFiles( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetAdjustmentKind::~CAssetAdjustmentKind()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetAdjustmentKind::Clear( void )
{GUCEF_TRACE;

    *this = CAssetAdjustmentKind();
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKind::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( kind.IsNULLOrEmpty() )
        problem = "the kind has no name";
    else
    if ( CAssetRevisionEntry::TierIntermediate != tier && CAssetRevisionEntry::TierTarget != tier )
        problem = "the kind " + kind + " has the unknown tier '" + tier + "'";
    else
    if ( CAssetRevisionEntry::TierTarget == tier && targets.empty() )
        problem = "the kind " + kind + " of the target tier names no target";
    else
    if ( EffectReimport != effect && EffectRecook != effect && EffectOverlay != effect )
        problem = "the kind " + kind + " has the unknown effect '" + effect + "'";
    else
    if ( placement.IsNULLOrEmpty() || placement.HasSubstr( "..", true ) >= 0 || '/' == placement.C_String()[ 0 ] || placement.HasChar( '\\' ) >= 0 )
        problem = "the kind " + kind + " has no relative placement";
    else
    {
        // "{stem}" only at the start: the placement then ends in a fixed suffix the authored input check can use
        const char* chars = placement.C_String();
        const UInt32 length = CAssetStoreSafeNames::ByteLengthOf( placement );
        for ( UInt32 i=1; i+TokenBytes<=length; ++i )
            if ( 0 == memcmp( chars + i, StemToken, TokenBytes ) )
                problem = "the kind " + kind + " has \"{stem}\" elsewhere than at the start of its placement";
    }
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKind::MatchesPlacement( const CORE::CString& relativePath, const CORE::CString& assetStem ) const
{GUCEF_TRACE;

    if ( assetStem.IsNULLOrEmpty() )
        return false;
    const CORE::CString tmpl = placement.ReplaceSubstr( StemToken, assetStem );
    return MatchTemplateAt( relativePath.C_String(), CAssetStoreSafeNames::ByteLengthOf( relativePath ), 0, tmpl.C_String(), CAssetStoreSafeNames::ByteLengthOf( tmpl ), 0 );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKind::MatchesPlacementOfAnyAsset( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CORE::CString normalized = path.ReplaceChar( '\\', '/' );
    const char* text = normalized.C_String();
    const UInt32 textLength = CAssetStoreSafeNames::ByteLengthOf( normalized );
    const UInt32 tmplLength = CAssetStoreSafeNames::ByteLengthOf( placement );
    if ( tmplLength < TokenBytes || 0 != memcmp( placement.C_String(), StemToken, TokenBytes ) )
    {
        // a placement without a stem: the whole last parts of the path
        for ( UInt32 start=0; start<textLength; ++start )
            if ( ( 0 == start || '/' == text[ start-1 ] ) && MatchTemplateAt( text, textLength, start, placement.C_String(), tmplLength, 0 ) )
                return true;
        return false;
    }

    // the stem is the rest of the path in front of the part the template fixes; its last part may not be empty
    for ( UInt32 start=1; start<textLength; ++start )
    {
        if ( '/' == text[ start-1 ] )
            continue;
        if ( MatchTemplateAt( text, textLength, start, placement.C_String(), tmplLength, TokenBytes ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKind::MatchesGlob( const CORE::CString& text, const CORE::CString& glob )
{GUCEF_TRACE;

    return MatchGlobAt( text.C_String(), CAssetStoreSafeNames::ByteLengthOf( text ), 0, glob.C_String(), CAssetStoreSafeNames::ByteLengthOf( glob ), 0 );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKind::MatchesPattern( const CORE::CString& path ) const
{GUCEF_TRACE;

    if ( patterns.empty() )
        return true;
    const CORE::CString name = LastPartOf( path );
    for ( size_t p=0; p<patterns.size(); ++p )
        if ( MatchesGlob( name, patterns[ p ] ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKind::Serialize( CORE::CDataNode& domRootNode                        ,
                                 const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "kind", kind ) && success;
    success = domRootNode.SetAttribute( "tier", tier ) && success;
    success = domRootNode.SetValuesOfChildByName( "targets", targets ) && success;
    success = domRootNode.SetAttribute( "placement", placement ) && success;
    success = domRootNode.SetValuesOfChildByName( "patterns", patterns ) && success;
    success = domRootNode.SetAttribute( "maxBytes", maxBytes ) && success;
    success = domRootNode.SetAttribute( "consumer", consumer ) && success;
    success = domRootNode.SetAttribute( "effect", effect ) && success;
    success = domRootNode.SetAttribute( "authoredInput", authoredInput ) && success;
    success = domRootNode.SetAttribute( "addsFiles", addsFiles ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKind::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                   const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetAdjustmentKind defaults;
    kind = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( defaults.kind );
    tier = domRootNode.GetAttributeValueOrChildValueByName( "tier" ).AsString( defaults.tier );
    targets.clear();
    domRootNode.GetValuesOfChildByName( "targets", targets );
    placement = domRootNode.GetAttributeValueOrChildValueByName( "placement" ).AsString( defaults.placement );
    patterns.clear();
    domRootNode.GetValuesOfChildByName( "patterns", patterns );
    maxBytes = domRootNode.GetAttributeValueOrChildValueByName( "maxBytes" ).AsUInt64( defaults.maxBytes, true );
    consumer = domRootNode.GetAttributeValueOrChildValueByName( "consumer" ).AsString( defaults.consumer );
    effect = domRootNode.GetAttributeValueOrChildValueByName( "effect" ).AsString( defaults.effect );
    authoredInput = domRootNode.GetAttributeValueOrChildValueByName( "authoredInput" ).AsBool( defaults.authoredInput, true );
    addsFiles = domRootNode.GetAttributeValueOrChildValueByName( "addsFiles" ).AsBool( defaults.addsFiles, true );
    return !kind.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetAdjustmentKind::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetAdjustmentKind( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetAdjustmentKind::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetAdjustmentKind";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
