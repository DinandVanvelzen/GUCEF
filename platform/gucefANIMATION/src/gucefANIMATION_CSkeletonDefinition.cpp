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

#include <string.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#include "gucefANIMATION_CSkeletonDefinitionBuilder.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#include "gucefANIMATION_CSkeletonDefinition.h"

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

const char* const CSkeletonDefinition::FormatName = "gucskel";
const UInt32 CSkeletonDefinition::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** FNV-1a, 64 bit */
static void
HashBytes( UInt64& hash, const void* data, UInt32 size )
{
    const UInt8* bytes = static_cast< const UInt8* >( data );
    const UInt64 prime = ( static_cast< UInt64 >( 0x00000100U ) << 32 ) | 0x000001B3U;
    for ( UInt32 i=0; i<size; ++i )
    {
        hash ^= bytes[ i ];
        hash *= prime;
    }
}

/*-------------------------------------------------------------------------*/

/** In little endian byte order, whatever the platform */
static void
HashUInt32( UInt64& hash, UInt32 value )
{
    const UInt8 bytes[ 4 ] = { static_cast< UInt8 >( value ), static_cast< UInt8 >( value >> 8 ),
                               static_cast< UInt8 >( value >> 16 ), static_cast< UInt8 >( value >> 24 ) };
    HashBytes( hash, bytes, 4 );
}

/*-------------------------------------------------------------------------*/

static void
HashFloat32( UInt64& hash, Float32 value )
{
    // negative zero hashes as zero
    const Float32 canonical = 0.0f == value ? 0.0f : value;
    UInt32 bits = 0;
    memcpy( &bits, &canonical, sizeof( bits ) );
    HashUInt32( hash, bits );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonDefinition::CSkeletonDefinition( void )
    : CORE::CIDataNodeSerializable()
    , m_bones()
    , m_parents()
    , m_nameToIndex()
    , m_id()
    , m_contentHash( 0 )
{GUCEF_TRACE;

    TBoneVector none;
    Assign( none, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

CSkeletonDefinition::CSkeletonDefinition( const CSkeletonDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , m_bones( src.m_bones )
    , m_parents( src.m_parents )
    , m_nameToIndex( src.m_nameToIndex )
    , m_id( src.m_id )
    , m_contentHash( src.m_contentHash )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonDefinition::~CSkeletonDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonDefinition&
CSkeletonDefinition::operator=( const CSkeletonDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_bones = src.m_bones;
        m_parents = src.m_parents;
        m_nameToIndex = src.m_nameToIndex;
        m_id = src.m_id;
        m_contentHash = src.m_contentHash;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonDefinition::Assign( TBoneVector& parentFirstBones, const CORE::CString& id )
{GUCEF_TRACE;

    m_bones.swap( parentFirstBones );
    parentFirstBones.clear();
    m_id = id;
    m_parents.clear();
    m_parents.reserve( m_bones.size() );
    m_nameToIndex.clear();

    UInt64 hash = ( static_cast< UInt64 >( 0xCBF29CE4U ) << 32 ) | 0x84222325U;
    const UInt32 count = static_cast< UInt32 >( m_bones.size() );
    HashUInt32( hash, count );
    for ( UInt32 i=0; i<count; ++i )
    {
        const SBone& bone = m_bones[ i ];
        GUCEF_ANIMATION_ASSERT( bone.parent < static_cast< Int32 >( i ) );
        m_parents.push_back( bone.parent );
        m_nameToIndex[ bone.name ] = i;

        // the terminator is part of the hash, it separates the name from what follows
        HashBytes( hash, bone.name.C_String(), bone.name.ByteSize() > 0 ? bone.name.ByteSize() - 1 : 0 );
        const UInt8 terminator = 0;
        HashBytes( hash, &terminator, 1 );
        HashUInt32( hash, static_cast< UInt32 >( bone.parent ) );
        const MATH::TFloat32Transform3D& bind = bone.bindLocal;
        HashFloat32( hash, bind.position.x );
        HashFloat32( hash, bind.position.y );
        HashFloat32( hash, bind.position.z );
        HashFloat32( hash, bind.rotation.x );
        HashFloat32( hash, bind.rotation.y );
        HashFloat32( hash, bind.rotation.z );
        HashFloat32( hash, bind.rotation.w );
        HashFloat32( hash, bind.scale.x );
        HashFloat32( hash, bind.scale.y );
        HashFloat32( hash, bind.scale.z );
    }
    m_contentHash = hash;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonDefinition::GetBoneCount( void ) const
{
    return static_cast< UInt32 >( m_bones.size() );
}

/*-------------------------------------------------------------------------*/

const CSkeletonDefinition::SBone&
CSkeletonDefinition::GetBone( UInt32 index ) const
{
    GUCEF_ANIMATION_ASSERT( index < GetBoneCount() );
    return m_bones[ index ];
}

/*-------------------------------------------------------------------------*/

Int32
CSkeletonDefinition::FindBone( const CORE::CString& name ) const
{GUCEF_TRACE;

    TNameToIndexMap::const_iterator i = m_nameToIndex.find( name );
    return i != m_nameToIndex.end() ? static_cast< Int32 >( (*i).second ) : -1;
}

/*-------------------------------------------------------------------------*/

const Int32*
CSkeletonDefinition::GetParentArray( void ) const
{
    return m_parents.empty() ? GUCEF_NULL : &m_parents[ 0 ];
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSkeletonDefinition::GetId( void ) const
{
    return m_id;
}

/*-------------------------------------------------------------------------*/

UInt64
CSkeletonDefinition::GetContentHash( void ) const
{
    return m_contentHash;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonDefinition::GetSubtree( UInt32 bone, TUInt32Vector& out ) const
{GUCEF_TRACE;

    out.clear();
    const UInt32 count = GetBoneCount();
    if ( bone >= count )
        return;

    // parent-first order: one pass over the bones after the root of the subtree finds all descendants
    GUCEF::vector< UInt8 > isInSubtree( count, 0 );
    isInSubtree[ bone ] = 1;
    out.push_back( bone );
    for ( UInt32 i=bone+1; i<count; ++i )
    {
        const Int32 parent = m_parents[ i ];
        if ( parent >= 0 && 0 != isInSubtree[ parent ] )
        {
            isInSubtree[ i ] = 1;
            out.push_back( i );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSkeletonDefinition::GetBindPose( CPose& pose ) const
{
    const UInt32 count = GetBoneCount();
    if ( pose.GetBoneCount() != count )
        pose.Reserve( count );
    for ( UInt32 i=0; i<count; ++i )
        pose.SetTransform( i, m_bones[ i ].bindLocal );
    pose.ClearFlags();
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinition::Serialize( CORE::CDataNode& domRootNode                        ,
                                const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "id", m_id ) )
        return false;

    CORE::CDataNode* bonesNode = domRootNode.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == bonesNode )
        return false;

    TBoneVector::const_iterator i = m_bones.begin();
    while ( i != m_bones.end() )
    {
        const SBone& bone = (*i);
        CORE::CDataNode* boneNode = bonesNode->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == boneNode )
            return false;
        if ( !boneNode->SetAttribute( "name", bone.name )     ||
             !boneNode->SetAttribute( "parent", bone.parent ) ||
             !bone.bindLocal.Serialize( *boneNode, settings ) )
            return false;
        CORE::CDataNode* inverseBindNode = boneNode->AddChild( "inverseBind", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == inverseBindNode || !bone.inverseBind.Serialize( *inverseBindNode, settings ) )
            return false;
        if ( !bone.roleHint.IsNULLOrEmpty() && !boneNode->SetAttribute( "roleHint", bone.roleHint ) )
            return false;
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                  const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CString format = domRootNode.GetAttributeValueOrChildValueByName( "format" ).AsString( CORE::CString::Empty, true );
    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );
    if ( format != CORE::CString( FormatName ) || version < 1 || version > FormatVersion )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SkeletonDefinition: Not a skeleton of a known version, format \"" << format << "\" version " << version );
        return false;
    }

    const CORE::CDataNode* bonesNode = domRootNode.FindChild( "bones" );
    if ( GUCEF_NULL == bonesNode )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SkeletonDefinition: The skeleton has no bones member" );
        return false;
    }

    CSkeletonDefinitionBuilder builder;
    builder.SetId( domRootNode.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true ) );

    CORE::CDataNode::const_iterator i = bonesNode->ConstBegin();
    while ( i != bonesNode->ConstEnd() )
    {
        const CORE::CDataNode& boneNode = *(*i);
        const CORE::CString name = boneNode.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
        const Int32 invalidParent = -2;
        const Int32 parent = boneNode.GetAttributeValueOrChildValueByName( "parent" ).AsInt32( invalidParent, true );
        MATH::TFloat32Transform3D bindLocal;
        if ( invalidParent == parent || !bindLocal.Deserialize( boneNode, settings ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SkeletonDefinition: Bone " << builder.GetBoneCount() << " \"" << name <<
                                                    "\" lacks a valid parent, position, rotation or scale" );
            return false;
        }
        const UInt32 index = builder.AddBone( name, parent, bindLocal );

        const CORE::CDataNode* inverseBindNode = boneNode.FindChild( "inverseBind" );
        if ( GUCEF_NULL != inverseBindNode )
        {
            MATH::TFloat32Matrix4D inverseBind;
            if ( !inverseBind.Deserialize( *inverseBindNode, settings ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SkeletonDefinition: Bone \"" << name << "\" has an invalid inverseBind" );
                return false;
            }
            builder.SetInverseBind( index, inverseBind );
        }
        builder.SetRoleHint( index, boneNode.GetAttributeValueOrChildValueByName( "roleHint" ).AsString( CORE::CString::Empty, true ) );
        ++i;
    }

    CSkeletonDefinition parsed;
    if ( !builder.Build( parsed ) )
        return false;
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CSkeletonDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CSkeletonDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSkeletonDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CSkeletonDefinition";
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
