/*
 *  AssetConverterLib: the effective values of a platform profile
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H
#include "AssetConverterLib_CPackProjectPlacement.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPLACEMENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#include "AssetConverterLib_CPackProjectVariant.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#include "AssetConverterLib_CPlatformProfileResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxParents = 32;

/** A block format with its rate. A struct as the rows of a constant table that the compiler initialises as an aggregate */
struct SBlockFormat
{
    const char* family;
    const char* format;
    Float64 bitsPerPixel;
    bool hasAlpha;
    bool isForColour;
    bool isForNormals;
};

/** The better pictures first: the first of two formats that are as near to a rate is taken */
const SBlockFormat BlockFormats[] =
{
    { "bptc", "dds:bc7",           8.0,           true,  true,  false } ,
    { "bptc", "dds:bc5",           8.0,           false, false, true  } ,
    { "astc", "ktx:astc_4x4",      8.0,           true,  true,  true  } ,
    { "astc", "ktx:astc_5x4",      128.0 / 20.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_5x5",      128.0 / 25.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_6x5",      128.0 / 30.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_6x6",      128.0 / 36.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_8x5",      128.0 / 40.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_8x6",      128.0 / 48.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_10x5",     128.0 / 50.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_10x6",     128.0 / 60.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_8x8",      128.0 / 64.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_10x8",     128.0 / 80.0,  true,  true,  true  } ,
    { "astc", "ktx:astc_10x10",    128.0 / 100.0, true,  true,  true  } ,
    { "astc", "ktx:astc_12x10",    128.0 / 120.0, true,  true,  true  } ,
    { "astc", "ktx:astc_12x12",    128.0 / 144.0, true,  true,  true  } ,
    { "etc2", "ktx:eac_rg11",      8.0,           false, false, true  } ,
    { "s3tc", "dds:bc3",           8.0,           true,  true,  true  } ,
    { "s3tc", "dds:bc1",           4.0,           false, true,  false } ,
    { "etc2", "ktx:etc2_rgba",     8.0,           true,  true,  false } ,
    { "etc2", "ktx:etc2_rgb",      4.0,           false, true,  false }
};
const size_t BlockFormatCount = sizeof( BlockFormats ) / sizeof( BlockFormats[ 0 ] );

typedef GUCEF::map< CORE::CString, CPlatformProfileValue > TValueMap;

/*-------------------------------------------------------------------------*/

bool
IsList( const CORE::CDataNode& node )
{GUCEF_TRACE;

    return GUCEF_DATATYPE_ARRAY == node.GetNodeType();
}

/*-------------------------------------------------------------------------*/

/** Whether the node stands for a single value rather than for an object or a list */
bool
IsSingleValue( const CORE::CDataNode& node )
{GUCEF_TRACE;

    return !IsList( node ) && !CPackProject::HasMembers( node ) && node.GetValue().IsInitialized() && !node.GetValue().IsNULL();
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakePath( const CORE::CString& prefix, const CORE::CString& name )
{GUCEF_TRACE;

    return prefix.IsNULLOrEmpty() ? name : prefix + "." + name;
}

/*-------------------------------------------------------------------------*/

/** The node of an object or a list by member names with "." between them; NULL when there is none */
const CORE::CDataNode*
FindNode( const CORE::CDataNode& document, const CORE::CString::StringVector& names, size_t count )
{GUCEF_TRACE;

    const CORE::CDataNode* node = &document;
    for ( size_t i=0; i<count && GUCEF_NULL != node; ++i )
        node = node->FindChild( names[ i ] );
    return node;
}

/*-------------------------------------------------------------------------*/

/** Removes the values below a path, and those that stand where an object of the path has to be */
void
DropValues( TValueMap& values, const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString below = path + ".";
    TValueMap::iterator i = values.begin();
    while ( i != values.end() )
    {
        if ( (*i).first == path || 0 == (*i).first.HasSubstr( below, true ) || 0 == path.HasSubstr( (*i).first + ".", true ) )
            values.erase( i++ );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

/** Lays the single values and the lists of a document over those that are there */
void
LayValues( TValueMap& values, const CORE::CDataNode& document, const CORE::CString& prefix, TPackValueLayer layer, const CORE::CString& origin )
{GUCEF_TRACE;

    CPlatformProfileValue entry;
    entry.SetLayer( layer );
    entry.SetOrigin( origin );

    CORE::CDataNode::TAttributeMap::const_iterator a = document.AttributeBegin();
    while ( a != document.AttributeEnd() )
    {
        entry.SetPath( MakePath( prefix, (*a).first ) );
        entry.SetValue( (*a).second );
        DropValues( values, entry.GetPath() );
        values[ entry.GetPath() ] = entry;
        ++a;
    }
    CORE::CDataNode::const_iterator c = document.ConstBegin();
    while ( c != document.ConstEnd() )
    {
        const CORE::CDataNode& child = *(*c);
        const CORE::CString path = MakePath( prefix, child.GetName() );
        if ( IsList( child ) || IsSingleValue( child ) )
        {
            entry.SetPath( path );
            if ( IsList( child ) )
                entry.SetValue( CORE::CVariant( CCanonicalJson::ToJson( child ) ) );
            else
                entry.SetValue( child.GetValue() );
            DropValues( values, path );
            values[ path ] = entry;
        }
        else
            LayValues( values, child, path, layer, origin );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

/** The mark for a value: the entry of its path, or else of the nearest object around it */
void
FindMark( const CORE::CDataNode& sources, const CORE::CString& valuePath, TPlatformValueSource& source, CORE::CString& reference )
{GUCEF_TRACE;

    source = PLATFORMVALUESOURCE_ESTIMATE;
    reference.Clear();
    CORE::CString::StringVector names = valuePath.ParseElements( '.', false );
    while ( !names.empty() )
    {
        CORE::CString path;
        for ( size_t i=0; i<names.size(); ++i )
            path = MakePath( path, names[ i ] );
        CORE::CDataNode::const_iterator c = sources.ConstBegin();
        while ( c != sources.ConstEnd() )
        {
            if ( (*c)->GetName() == path )
            {
                PlatformValueSourceFromString( CPackProject::ReadText( *(*c), "kind" ), source );
                reference = CPackProject::ReadText( *(*c), "ref" );
                return;
            }
            ++c;
        }
        names.pop_back();
    }
}

/*-------------------------------------------------------------------------*/

/** The values of a profile over those that are there, each with the mark this profile gives it */
void
LayProfile( TValueMap& values, const CPlatformProfile& profile, TPackValueLayer layer )
{GUCEF_TRACE;

    TValueMap own;
    LayValues( own, profile.GetFacts(), "facts", layer, profile.GetId() );
    LayValues( own, profile.GetDefaults(), "defaults", layer, profile.GetId() );
    LayValues( own, profile.GetRatios(), "ratios", layer, profile.GetId() );
    TValueMap::iterator i = own.begin();
    while ( i != own.end() )
    {
        TPlatformValueSource source = PLATFORMVALUESOURCE_ESTIMATE;
        FindMark( profile.GetSources(), (*i).first, source, (*i).second.GetReference() );
        (*i).second.SetSource( source );
        DropValues( values, (*i).first );
        values[ (*i).first ] = (*i).second;
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

/** The profile and its parents, the furthest parent first */
bool
FindChain( const CPlatformProfileRegistry& registry, const CORE::CString& profileId, GUCEF::vector< const CPlatformProfile* >& chain, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    chain.clear();
    CORE::CString id = profileId;
    CORE::CString route;
    CORE::CString child;
    while ( !id.IsNULLOrEmpty() )
    {
        route += route.IsNULLOrEmpty() ? id : " -> " + id;
        const CPlatformProfile* profile = registry.Find( id );
        if ( GUCEF_NULL == profile )
        {
            problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeProfile, child.IsNULLOrEmpty() ?
                                                           "There is no platform profile \"" + id + "\"" :
                                                           "The platform profile \"" + child + "\" extends \"" + id + "\", which does not exist" ) );
            return false;
        }
        for ( size_t i=0; i<chain.size(); ++i )
        {
            if ( chain[ i ] == profile )
            {
                problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeProfile, "The parents of the platform profile \"" + profileId + "\" form a cycle: " + route ) );
                return false;
            }
        }
        if ( chain.size() >= MaxParents )
        {
            problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeProfile, "The platform profile \"" + profileId + "\" has more than " + CORE::ToString( MaxParents ) + " parents" ) );
            return false;
        }
        chain.insert( chain.begin(), profile );
        child = id;
        id = profile->GetExtends();
    }
    if ( chain.empty() )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeProfile, "No platform profile is chosen" ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** What a pack can depend on */
CORE::CString
MakeDigest( const CPlatformProfile& profile )
{GUCEF_TRACE;

    CORE::CDataNode document;
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "id", profile.GetId() );
    CPackProject::WriteText( document, "class", profile.GetDeviceClass() );
    CPackProject::WriteTextList( document, "platforms", profile.GetPlatforms() );
    CPackProject::WriteTextList( document, "architectures", profile.GetArchitectures() );
    CPackProject::WriteObject( document, "facts", profile.GetFacts() );
    CPackProject::WriteObject( document, "defaults", profile.GetDefaults() );
    CPackProject::WriteObject( document, "ratios", profile.GetRatios() );
    return CCanonicalJson::Hash( document );
}

/*-------------------------------------------------------------------------*/

bool
CheckSelectable( const CPlatformProfileRegistry& registry, const CPackProjectVariant& variant, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CPlatformProfile* profile = registry.Find( variant.GetProfileId() );
    if ( GUCEF_NULL == profile || !profile->IsBase() )
        return true;
    problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeProfile, "The variant \"" + variant.GetId() + "\" uses \"" + variant.GetProfileId() + "\", which is a base for other profiles" ) );
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPlatformProfileResolver::CPlatformProfileResolver( const CPlatformProfileRegistry& registry )
    : m_registry( &registry )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPlatformProfileResolver::~CPlatformProfileResolver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPlatformProfileResolver::Merge( CORE::CDataNode& document, const CORE::CDataNode& overrides )
{GUCEF_TRACE;

    CORE::CDataNode::TAttributeMap::const_iterator a = overrides.AttributeBegin();
    while ( a != overrides.AttributeEnd() )
    {
        document.DelChild( (*a).first );
        document.SetAttribute( (*a).first, (*a).second );
        ++a;
    }
    CORE::CDataNode::const_iterator c = overrides.ConstBegin();
    while ( c != overrides.ConstEnd() )
    {
        const CORE::CDataNode& child = *(*c);
        CORE::CDataNode* present = document.FindChild( child.GetName() );
        if ( IsSingleValue( child ) )
        {
            document.DelChild( child.GetName() );
            document.SetAttribute( child.GetName(), child.GetValue() );
        }
        else
        if ( IsList( child ) || GUCEF_NULL == present || IsList( *present ) || IsSingleValue( *present ) )
        {
            document.DelAttribute( child.GetName() );
            document.DelChild( child.GetName() );
            document.AddChild( child );
        }
        else
            Merge( *present, child );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfileResolver::Resolve( const CORE::CString& profileId, CPlatformProfile& resolved, CORE::CString& digest, TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    digest.Clear();
    GUCEF::vector< const CPlatformProfile* > chain;
    if ( !FindChain( *m_registry, profileId, chain, problems ) )
        return false;

    CPlatformProfile result;
    TValueMap values;
    for ( size_t i=0; i<chain.size(); ++i )
    {
        const CPlatformProfile& profile = *chain[ i ];
        if ( !profile.GetDeviceClass().IsNULLOrEmpty() )
            result.SetDeviceClass( profile.GetDeviceClass() );
        if ( !profile.GetTier().IsNULLOrEmpty() )
            result.SetTier( profile.GetTier() );
        if ( 0 != profile.GetYear() )
            result.SetYear( profile.GetYear() );
        if ( !profile.GetPlatforms().empty() )
            result.SetPlatforms( profile.GetPlatforms() );
        if ( !profile.GetArchitectures().empty() )
            result.SetArchitectures( profile.GetArchitectures() );
        result.SetIsAuthoringOnly( result.IsAuthoringOnly() || profile.IsAuthoringOnly() );
        Merge( result.GetFacts(), profile.GetFacts() );
        Merge( result.GetDefaults(), profile.GetDefaults() );
        Merge( result.GetRatios(), profile.GetRatios() );
        Merge( result.GetUnknownMembers(), profile.GetUnknownMembers() );
        LayProfile( values, profile, i + 1 == chain.size() ? PACKVALUELAYER_PROFILE : PACKVALUELAYER_PROFILE_BASE );
    }
    const CPlatformProfile& own = *chain.back();
    result.SetId( own.GetId() );
    result.SetExtends( own.GetExtends() );
    result.SetDisplayName( own.GetDisplayName() );
    result.SetIsBase( own.IsBase() );
    result.SetFile( own.GetFile() );

    result.GetSources().SetNodeType( GUCEF_DATATYPE_OBJECT );
    TValueMap::const_iterator v = values.begin();
    while ( v != values.end() )
    {
        if ( PLATFORMVALUESOURCE_ESTIMATE != (*v).second.GetSource() )
        {
            CORE::CDataNode* mark = result.GetSources().AddChild( (*v).first );
            mark->SetAttribute( "kind", PlatformValueSourceToString( (*v).second.GetSource() ) );
            CPackProject::WriteText( *mark, "ref", (*v).second.GetReference() );
        }
        ++v;
    }

    digest = MakeDigest( result );
    resolved = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfileResolver::ResolveVariant( const CPackProjectVariant& variant, CPlatformProfile& resolved, CORE::CString& digest, TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    if ( !CheckSelectable( *m_registry, variant, problems ) || !Resolve( variant.GetProfileId(), resolved, digest, problems ) )
        return false;
    Merge( resolved.GetDefaults(), variant.GetOverrides() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfileResolver::GetEffectiveValues( const CPackProjectVariant& variant, const CORE::CDataNode* packRules, const CPackProjectPlacement* placement, TPlatformProfileValueVector& values, TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    values.clear();
    GUCEF::vector< const CPlatformProfile* > chain;
    if ( !CheckSelectable( *m_registry, variant, problems ) || !FindChain( *m_registry, variant.GetProfileId(), chain, problems ) )
        return false;

    TValueMap byPath;
    for ( size_t i=0; i<chain.size(); ++i )
        LayProfile( byPath, *chain[ i ], i + 1 == chain.size() ? PACKVALUELAYER_PROFILE : PACKVALUELAYER_PROFILE_BASE );
    LayValues( byPath, variant.GetOverrides(), "defaults", PACKVALUELAYER_VARIANT, variant.GetId() );
    if ( GUCEF_NULL != packRules )
        LayValues( byPath, *packRules, "defaults", PACKVALUELAYER_PACK, GUCEF_NULL != placement ? placement->GetPackId() : CORE::CString::Empty );
    if ( GUCEF_NULL != placement && !placement->GetFormat().IsNULLOrEmpty() && placement->GetFormat() != CPackProjectPlacement::FormatAuto )
    {
        CPlatformProfileValue format;
        format.SetPath( "format" );
        format.SetValue( CORE::CVariant( placement->GetFormat() ) );
        format.SetLayer( PACKVALUELAYER_ITEM );
        format.SetOrigin( placement->GetPath() );
        byPath[ format.GetPath() ] = format;
    }

    values.reserve( byPath.size() );
    TValueMap::const_iterator v = byPath.begin();
    while ( v != byPath.end() )
    {
        values.push_back( (*v).second );
        ++v;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfileResolver::FindValue( const CORE::CDataNode& document, const CORE::CString& path, CORE::CVariant& value )
{GUCEF_TRACE;

    const CORE::CString::StringVector names = path.ParseElements( '.', false );
    if ( names.empty() )
        return false;
    const CORE::CDataNode* object = FindNode( document, names, names.size() - 1 );
    if ( GUCEF_NULL == object )
        return false;
    const CORE::CDataNode::TKeyValuePair* attribute = object->GetAttribute( names.back() );
    if ( GUCEF_NULL != attribute )
    {
        value = attribute->second;
        return true;
    }
    const CORE::CDataNode* child = object->FindChild( names.back() );
    if ( GUCEF_NULL == child || !IsSingleValue( *child ) )
        return false;
    value = child->GetValue();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfileResolver::FindList( const CORE::CDataNode& document, const CORE::CString& path, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CString::StringVector names = path.ParseElements( '.', false );
    if ( names.empty() )
        return false;
    const CORE::CDataNode* object = FindNode( document, names, names.size() - 1 );
    if ( GUCEF_NULL == object || GUCEF_NULL == object->FindChild( names.back() ) )
        return false;
    CPackProject::ReadTextList( *object, names.back(), values );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPlatformProfileResolver::SelectTextureFormat( Float64 bitsPerPixel, const CORE::CString::StringVector& families, bool withAlpha, bool isNormalMap )
{GUCEF_TRACE;

    // the comparison also turns away what is not a number
    if ( !( bitsPerPixel > 0.0 && bitsPerPixel < 1000.0 ) )
        return CORE::CString::Empty;

    const SBlockFormat* best = GUCEF_NULL;
    Float64 bestDistance = 0.0;
    for ( size_t i=0; i<BlockFormatCount; ++i )
    {
        const SBlockFormat& format = BlockFormats[ i ];
        if ( isNormalMap ? !format.isForNormals : ( !format.isForColour || ( withAlpha && !format.hasAlpha ) ) )
            continue;
        bool isSupported = false;
        for ( size_t f=0; f<families.size() && !isSupported; ++f )
            isSupported = families[ f ].Equals( format.family, false );
        if ( !isSupported )
            continue;
        const Float64 distance = format.bitsPerPixel > bitsPerPixel ? format.bitsPerPixel - bitsPerPixel : bitsPerPixel - format.bitsPerPixel;
        if ( GUCEF_NULL == best || distance < bestDistance - 1e-9 )
        {
            best = &format;
            bestDistance = distance;
        }
    }
    return GUCEF_NULL != best ? CORE::CString( best->format ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
