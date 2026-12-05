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

#include <math.h>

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

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#include "gucefANIMATION_CRigMapping.h"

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

const char* const CRigMapping::FormatName = "rigmap";
const UInt32 CRigMapping::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
HashToText( UInt64 hash )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    char text[ 17 ];
    for ( Int32 i=15; i>=0; --i )
    {
        text[ i ] = digits[ static_cast< UInt32 >( hash & 15 ) ];
        hash >>= 4;
    }
    text[ 16 ] = '\0';
    return CORE::CString( text );
}

/*-------------------------------------------------------------------------*/

/** Up to 16 hexadecimal digits; an empty text is 0 */
static bool
TextToHash( const CORE::CString& text, UInt64& hash )
{GUCEF_TRACE;

    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( size > 16 )
        return false;
    UInt64 value = 0;
    for ( UInt32 i=0; i<size; ++i )
    {
        const char c = text.C_String()[ i ];
        UInt32 digit = 0;
        if ( c >= '0' && c <= '9' )
            digit = c - '0';
        else
        if ( c >= 'a' && c <= 'f' )
            digit = c - 'a' + 10;
        else
        if ( c >= 'A' && c <= 'F' )
            digit = c - 'A' + 10;
        else
            return false;
        value = ( value << 4 ) | digit;
    }
    hash = value;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigMapping::CRigMapping( void )
    : CORE::CIDataNodeSerializable()
    , skeletonPath()
    , skeletonHash( 0 )
    , bindings()
    , referenceCorrections()
    , unmappedBones( UNMAPPEDBONEMODE_REFERENCE )
    , rootMotionBone()
    , footIkFixup( false )
    , rootScaleHorizontal( 1.0f )
    , rootScaleVertical( 1.0f )
    , limits( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigMapping::CRigMapping( const CRigMapping& src )
    : CORE::CIDataNodeSerializable( src )
    , skeletonPath( src.skeletonPath )
    , skeletonHash( src.skeletonHash )
    , bindings( src.bindings )
    , referenceCorrections( src.referenceCorrections )
    , unmappedBones( src.unmappedBones )
    , rootMotionBone( src.rootMotionBone )
    , footIkFixup( src.footIkFixup )
    , rootScaleHorizontal( src.rootScaleHorizontal )
    , rootScaleVertical( src.rootScaleVertical )
    , limits( src.limits )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigMapping::~CRigMapping()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigMapping&
CRigMapping::operator=( const CRigMapping& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        skeletonPath = src.skeletonPath;
        skeletonHash = src.skeletonHash;
        bindings = src.bindings;
        referenceCorrections = src.referenceCorrections;
        unmappedBones = src.unmappedBones;
        rootMotionBone = src.rootMotionBone;
        footIkFixup = src.footIkFixup;
        rootScaleHorizontal = src.rootScaleHorizontal;
        rootScaleVertical = src.rootScaleVertical;
        limits = src.limits;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CRigMapping::Clear( void )
{GUCEF_TRACE;

    *this = CRigMapping();
}

/*-------------------------------------------------------------------------*/

void
CRigMapping::SetSkeleton( const CSkeletonDefinition& skeleton )
{GUCEF_TRACE;

    skeletonPath = skeleton.GetId();
    skeletonHash = skeleton.GetContentHash();
}

/*-------------------------------------------------------------------------*/

bool
CRigMapping::IsForSkeleton( const CSkeletonDefinition& skeleton ) const
{GUCEF_TRACE;

    return skeletonHash == skeleton.GetContentHash();
}

/*-------------------------------------------------------------------------*/

CRigMapping::SBinding&
CRigMapping::GetOrAddBinding( const CORE::CString& profileId )
{GUCEF_TRACE;

    for ( size_t i=0; i<bindings.size(); ++i )
    {
        if ( bindings[ i ].profileId == profileId )
            return bindings[ i ];
    }
    SBinding binding;
    binding.profileId = profileId;
    bindings.push_back( binding );
    return bindings.back();
}

/*-------------------------------------------------------------------------*/

const CRigMapping::SBinding*
CRigMapping::FindBinding( const CORE::CString& profileId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<bindings.size(); ++i )
    {
        if ( bindings[ i ].profileId == profileId )
            return &bindings[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRigMapping::GetBonesOfRole( const CORE::CString& profileId, const CORE::CString& role, TStringVector& bones ) const
{GUCEF_TRACE;

    bones.clear();
    for ( size_t i=0; i<bindings.size(); ++i )
    {
        const SBinding& binding = bindings[ i ];
        if ( !profileId.IsNULLOrEmpty() && !( binding.profileId == profileId ) )
            continue;
        TRoleToBoneMap::const_iterator r = binding.roles.find( role );
        if ( r != binding.roles.end() )
        {
            bones.push_back( (*r).second );
            return true;
        }
        TChainMap::const_iterator c = binding.chains.find( role );
        if ( c != binding.chains.end() )
        {
            bones = (*c).second;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigMapping::FindRoleOfBone( const CORE::CString& bone, CORE::CString& profileId, CORE::CString& role, Int32& chainIndex ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<bindings.size(); ++i )
    {
        const SBinding& binding = bindings[ i ];
        TRoleToBoneMap::const_iterator r = binding.roles.begin();
        while ( r != binding.roles.end() )
        {
            if ( (*r).second == bone )
            {
                profileId = binding.profileId;
                role = (*r).first;
                chainIndex = -1;
                return true;
            }
            ++r;
        }
        TChainMap::const_iterator c = binding.chains.begin();
        while ( c != binding.chains.end() )
        {
            for ( size_t n=0; n<(*c).second.size(); ++n )
            {
                if ( (*c).second[ n ] == bone )
                {
                    profileId = binding.profileId;
                    role = (*c).first;
                    chainIndex = static_cast< Int32 >( n );
                    return true;
                }
            }
            ++c;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRigMapping::CollectProblems( TStringVector& found ) const
{GUCEF_TRACE;

    GUCEF::set< CORE::CString > used;
    GUCEF::set< CORE::CString > profiles;
    for ( size_t i=0; i<bindings.size(); ++i )
    {
        const SBinding& binding = bindings[ i ];
        if ( binding.profileId.IsNULLOrEmpty() )
            found.push_back( "a binding names no profile" );
        else
        if ( !profiles.insert( binding.profileId ).second )
            found.push_back( CORE::CString( "profile \"" ) + binding.profileId + "\" is bound twice" );

        TStringVector bones;
        TRoleToBoneMap::const_iterator r = binding.roles.begin();
        while ( r != binding.roles.end() )
        {
            if ( (*r).first.IsNULLOrEmpty() || (*r).second.IsNULLOrEmpty() )
                found.push_back( CORE::CString( "profile \"" ) + binding.profileId + "\": an empty role or bone name" );
            else
                bones.push_back( (*r).second );
            ++r;
        }
        TChainMap::const_iterator c = binding.chains.begin();
        while ( c != binding.chains.end() )
        {
            if ( (*c).first.IsNULLOrEmpty() || (*c).second.empty() )
                found.push_back( CORE::CString( "profile \"" ) + binding.profileId + "\": a chain without a role or without bones" );
            if ( binding.roles.find( (*c).first ) != binding.roles.end() )
                found.push_back( CORE::CString( "role \"" ) + (*c).first + "\" is mapped as a bone and as a chain" );
            for ( size_t n=0; n<(*c).second.size(); ++n )
            {
                if ( (*c).second[ n ].IsNULLOrEmpty() )
                    found.push_back( CORE::CString( "chain \"" ) + (*c).first + "\": an empty bone name" );
                else
                    bones.push_back( (*c).second[ n ] );
            }
            ++c;
        }
        for ( size_t n=0; n<bones.size(); ++n )
        {
            if ( !used.insert( bones[ n ] ).second )
                found.push_back( CORE::CString( "bone \"" ) + bones[ n ] + "\" has more than one role" );
        }
    }

    TCorrectionMap::const_iterator q = referenceCorrections.begin();
    while ( q != referenceCorrections.end() )
    {
        const MATH::TFloat32Quaternion& value = (*q).second;
        const Float64 length = sqrt( static_cast< Float64 >( value.x ) * value.x + static_cast< Float64 >( value.y ) * value.y +
                                     static_cast< Float64 >( value.z ) * value.z + static_cast< Float64 >( value.w ) * value.w );
        if ( (*q).first.IsNULLOrEmpty() || !( fabs( length - 1.0 ) <= 1.0e-3 ) )
            found.push_back( CORE::CString( "reference correction of \"" ) + (*q).first + "\": no bone name or not a unit quaternion" );
        ++q;
    }

    if ( !( rootScaleHorizontal > 0.0f && rootScaleHorizontal <= 1.0e6f ) || !( rootScaleVertical > 0.0f && rootScaleVertical <= 1.0e6f ) )
        found.push_back( "the root scales must be positive finite numbers" );
}

/*-------------------------------------------------------------------------*/

bool
CRigMapping::Report( const CORE::CString& skeleton, const TStringVector& found, TStringVector* problems )
{GUCEF_TRACE;

    for ( size_t i=0; i<found.size(); ++i )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigMapping: \"" << skeleton << "\": " << found[ i ] );
    if ( GUCEF_NULL != problems )
        problems->insert( problems->end(), found.begin(), found.end() );
    return found.empty();
}

/*-------------------------------------------------------------------------*/

bool
CRigMapping::Validate( TStringVector* problems ) const
{GUCEF_TRACE;

    TStringVector found;
    CollectProblems( found );
    return Report( skeletonPath, found, problems );
}

/*-------------------------------------------------------------------------*/

bool
CRigMapping::ValidateAgainst( const CRigProfileRegistry& profiles, const CSkeletonDefinition& skeleton, TStringVector* problems ) const
{GUCEF_TRACE;

    TStringVector found;
    CollectProblems( found );

    GUCEF::vector< TRigProfilePtr > earlier;
    for ( size_t i=0; i<bindings.size(); ++i )
    {
        const SBinding& binding = bindings[ i ];
        TRigProfilePtr profile;
        if ( !profiles.TryGetProfile( binding.profileId, profile ) )
        {
            found.push_back( CORE::CString( "profile \"" ) + binding.profileId + "\" is not registered" );
            continue;
        }

        TRoleToBoneMap::const_iterator r = binding.roles.begin();
        while ( r != binding.roles.end() )
        {
            const Int32 role = profile->FindRole( (*r).first );
            if ( role < 0 )
                found.push_back( CORE::CString( "role \"" ) + (*r).first + "\" is not a role of \"" + binding.profileId + "\"" );
            else
            if ( ROLEKIND_CHAIN == profile->GetRole( static_cast< UInt32 >( role ) ).kind )
                found.push_back( CORE::CString( "role \"" ) + (*r).first + "\" is a chain and is mapped as a bone" );
            if ( skeleton.FindBone( (*r).second ) < 0 )
                found.push_back( CORE::CString( "bone \"" ) + (*r).second + "\" is not in the skeleton" );
            ++r;
        }

        TChainMap::const_iterator c = binding.chains.begin();
        while ( c != binding.chains.end() )
        {
            const Int32 role = profile->FindRole( (*c).first );
            if ( role < 0 || ROLEKIND_CHAIN != profile->GetRole( static_cast< UInt32 >( role ) ).kind )
                found.push_back( CORE::CString( "role \"" ) + (*c).first + "\" is not a chain role of \"" + binding.profileId + "\"" );
            else
            {
                const CRigRole& chain = profile->GetRole( static_cast< UInt32 >( role ) );
                const size_t count = (*c).second.size();
                if ( count < chain.chainMinimum || count > chain.chainMaximum )
                    found.push_back( CORE::CString( "chain \"" ) + (*c).first + "\": the number of bones is outside the range of the role" );
            }
            Int32 previous = -1;
            for ( size_t n=0; n<(*c).second.size(); ++n )
            {
                const Int32 bone = skeleton.FindBone( (*c).second[ n ] );
                if ( bone < 0 )
                {
                    found.push_back( CORE::CString( "bone \"" ) + (*c).second[ n ] + "\" is not in the skeleton" );
                    previous = -1;
                    continue;
                }
                if ( previous >= 0 )
                {
                    Int32 ancestor = skeleton.GetParentArray()[ bone ];
                    while ( ancestor > previous )
                        ancestor = skeleton.GetParentArray()[ ancestor ];
                    if ( ancestor != previous )
                        found.push_back( CORE::CString( "chain \"" ) + (*c).first + "\": bone \"" + (*c).second[ n ] + "\" does not descend from the bone before it" );
                }
                previous = bone;
            }
            ++c;
        }

        if ( !binding.partial )
        {
            for ( UInt32 n=0; n<profile->GetRoleCount(); ++n )
            {
                const CRigRole& role = profile->GetRole( n );
                if ( role.required && binding.roles.find( role.id ) == binding.roles.end() && binding.chains.find( role.id ) == binding.chains.end() )
                    found.push_back( CORE::CString( "required role \"" ) + role.id + "\" of \"" + binding.profileId + "\" has no bone" );
            }
        }

        if ( !binding.attach.IsNULLOrEmpty() )
        {
            bool known = false;
            for ( size_t n=0; n<earlier.size(); ++n )
                known = known || earlier[ n ]->FindRole( binding.attach ) >= 0;
            if ( !known )
                found.push_back( CORE::CString( "attach role \"" ) + binding.attach + "\" is not a role of an earlier binding" );
        }
        earlier.push_back( profile );
    }

    TCorrectionMap::const_iterator q = referenceCorrections.begin();
    while ( q != referenceCorrections.end() )
    {
        if ( skeleton.FindBone( (*q).first ) < 0 )
            found.push_back( CORE::CString( "reference correction: bone \"" ) + (*q).first + "\" is not in the skeleton" );
        ++q;
    }
    if ( !rootMotionBone.IsNULLOrEmpty() && skeleton.FindBone( rootMotionBone ) < 0 )
        found.push_back( CORE::CString( "root motion bone \"" ) + rootMotionBone + "\" is not in the skeleton" );
    return Report( skeletonPath, found, problems );
}

/*-------------------------------------------------------------------------*/

bool
CRigMapping::Serialize( CORE::CDataNode& domRootNode                            ,
                        const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    if ( !Validate() )
        return false;
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "skeleton", skeletonPath )               ||
         !domRootNode.SetAttribute( "skeletonHash", HashToText( skeletonHash ) ) )
        return false;

    CORE::CDataNode* bindingsNode = domRootNode.AddChild( "bindings", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == bindingsNode )
        return false;
    for ( size_t i=0; i<bindings.size(); ++i )
    {
        const SBinding& binding = bindings[ i ];
        CORE::CDataNode* node = bindingsNode->AddChild( "binding", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node                                  ||
             !node->SetAttribute( "profile", binding.profileId ) ||
             !node->SetAttribute( "partial", binding.partial ) )
            return false;
        if ( !binding.attach.IsNULLOrEmpty() && !node->SetAttribute( "attach", binding.attach ) )
            return false;
        if ( !WriteStringMapMember( *node, "roles", binding.roles ) ||
             !WriteStringListMapMember( *node, "chains", binding.chains ) )
            return false;
    }

    if ( !referenceCorrections.empty() )
    {
        CORE::CDataNode* correctionsNode = domRootNode.AddChild( "referenceCorrections", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == correctionsNode )
            return false;
        TCorrectionMap::const_iterator q = referenceCorrections.begin();
        while ( q != referenceCorrections.end() )
        {
            const Float32 values[ 4 ] = { (*q).second.x, (*q).second.y, (*q).second.z, (*q).second.w };
            if ( !WriteFloat32ArrayMember( *correctionsNode, (*q).first.C_String(), values, 4 ) )
                return false;
            ++q;
        }
    }

    CORE::CDataNode* optionsNode = domRootNode.AddChild( "options", GUCEF_DATATYPE_OBJECT );
    return GUCEF_NULL != optionsNode                                                       &&
           optionsNode->SetAttribute( "unmappedBones", CORE::CString( ToString( unmappedBones ) ) ) &&
           optionsNode->SetAttribute( "rootMotionBone", rootMotionBone )                   &&
           optionsNode->SetAttribute( "footIkFixup", footIkFixup )                         &&
           optionsNode->SetAttribute( "rootScaleHorizontal", rootScaleHorizontal )         &&
           optionsNode->SetAttribute( "rootScaleVertical", rootScaleVertical )             &&
           optionsNode->SetAttribute( "limits", limits );
}

/*-------------------------------------------------------------------------*/

bool
CRigMapping::Deserialize( const CORE::CDataNode& domRootNode                      ,
                          const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;

    CRigMapping parsed;
    parsed.skeletonPath = ReadStringMember( domRootNode, "skeleton" );
    if ( !TextToHash( ReadStringMember( domRootNode, "skeletonHash" ), parsed.skeletonHash ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigMapping: \"" << parsed.skeletonPath << "\": the skeleton hash is not a hexadecimal number" );
        return false;
    }

    const CORE::CDataNode* bindingsNode = domRootNode.FindChild( "bindings" );
    if ( GUCEF_NULL == bindingsNode )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigMapping: \"" << parsed.skeletonPath << "\": there is no bindings member" );
        return false;
    }
    CORE::CDataNode::const_iterator i = bindingsNode->ConstBegin();
    while ( i != bindingsNode->ConstEnd() )
    {
        const CORE::CDataNode& node = *(*i);
        SBinding binding;
        binding.profileId = ReadStringMember( node, "profile" );
        binding.attach = ReadStringMember( node, "attach" );
        binding.partial = node.GetAttributeValueOrChildValueByName( "partial" ).AsBool( false, true );
        ReadStringMapMember( node, "roles", binding.roles );
        ReadStringListMapMember( node, "chains", binding.chains );
        parsed.bindings.push_back( binding );
        ++i;
    }

    const CORE::CDataNode* correctionsNode = domRootNode.FindChild( "referenceCorrections" );
    if ( GUCEF_NULL != correctionsNode )
    {
        CORE::CDataNode::const_iterator c = correctionsNode->ConstBegin();
        while ( c != correctionsNode->ConstEnd() )
        {
            Float32 values[ 4 ];
            if ( !ReadFloat32Array( *(*c), values, 4 ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigMapping: \"" << parsed.skeletonPath << "\": the correction of \"" << (*c)->GetName() << "\" is not four numbers" );
                return false;
            }
            parsed.referenceCorrections[ (*c)->GetName() ] = MATH::TFloat32Quaternion::FromXYZW( values[ 0 ], values[ 1 ], values[ 2 ], values[ 3 ] );
            ++c;
        }
    }

    const CORE::CDataNode* optionsNode = domRootNode.FindChild( "options" );
    if ( GUCEF_NULL != optionsNode )
    {
        const CORE::CString mode = ReadStringMember( *optionsNode, "unmappedBones" );
        if ( !mode.IsNULLOrEmpty() && !FromString( mode, parsed.unmappedBones ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigMapping: \"" << parsed.skeletonPath << "\": unknown unmappedBones value \"" << mode << "\"" );
            return false;
        }
        parsed.rootMotionBone = ReadStringMember( *optionsNode, "rootMotionBone" );
        parsed.footIkFixup = optionsNode->GetAttributeValueOrChildValueByName( "footIkFixup" ).AsBool( false, true );
        parsed.rootScaleHorizontal = optionsNode->GetAttributeValueOrChildValueByName( "rootScaleHorizontal" ).AsFloat32( 1.0f, true );
        parsed.rootScaleVertical = optionsNode->GetAttributeValueOrChildValueByName( "rootScaleVertical" ).AsFloat32( 1.0f, true );
        parsed.limits = optionsNode->GetAttributeValueOrChildValueByName( "limits" ).AsBool( false, true );
    }

    if ( !parsed.Validate() )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CRigMapping::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CRigMapping( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigMapping::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CRigMapping";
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
