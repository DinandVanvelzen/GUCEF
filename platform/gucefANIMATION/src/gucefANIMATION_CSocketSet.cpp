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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#include "gucefANIMATION_CSocketSet.h"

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

const char* const CSocketSet::FormatName = "gucsockets";
const UInt32 CSocketSet::FormatVersion;

const char* const CSocketSet::HandLeft = "hand_l";
const char* const CSocketSet::HandRight = "hand_r";
const char* const CSocketSet::Head = "head";
const char* const CSocketSet::Overhead = "overhead";
const char* const CSocketSet::Chest = "chest";
const char* const CSocketSet::Root = "root";
const char* const CSocketSet::Feet = "feet";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Reads the members of an offset that are present; false when one that is present is invalid */
static bool
ReadOffsetTolerant( const CORE::CDataNode& node, MATH::TFloat32Transform3D& offset )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    MATH::TFloat32Transform3D parsed;
    const CORE::CDataNode* positionNode = node.FindChild( "position" );
    if ( GUCEF_NULL != positionNode && !parsed.position.Deserialize( *positionNode, settings ) )
        return false;
    const CORE::CDataNode* rotationNode = node.FindChild( "rotation" );
    if ( GUCEF_NULL != rotationNode && !parsed.rotation.Deserialize( *rotationNode, settings ) )
        return false;
    const CORE::CDataNode* scaleNode = node.FindChild( "scale" );
    if ( GUCEF_NULL != scaleNode && !parsed.scale.Deserialize( *scaleNode, settings ) )
        return false;
    offset = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

static void
AddProblem( CORE::CString* problems, const CORE::CString& socket, const CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == problems )
        return;
    if ( !problems->IsNULLOrEmpty() )
        *problems += "\n";
    *problems += CORE::CString( "socket '" ) + socket + "': " + reason;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSocketSet::SSocket::SSocket( void )
    : name()
    , bone()
    , role()
    , profileId()
    , offset()
    , scaleByBounds( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSocketSet::SSocket::IsOnOrigin( void ) const
{GUCEF_TRACE;

    return bone.IsNULLOrEmpty() && role.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CSocketSet::SResolvedSocket::SResolvedSocket( void )
    : name()
    , boneIndex( -1 )
    , offset()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSocketSet::CSocketSet( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , profileId()
    , sockets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSocketSet::CSocketSet( const CSocketSet& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , profileId( src.profileId )
    , sockets( src.sockets )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSocketSet::~CSocketSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSocketSet&
CSocketSet::operator=( const CSocketSet& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        profileId = src.profileId;
        sockets = src.sockets;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CSocketSet::SetSocket( const SSocket& socket )
{GUCEF_TRACE;

    for ( size_t i=0; i<sockets.size(); ++i )
    {
        if ( sockets[ i ].name == socket.name )
        {
            sockets[ i ] = socket;
            return;
        }
    }
    sockets.push_back( socket );
}

/*-------------------------------------------------------------------------*/

bool
CSocketSet::RemoveSocket( const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<sockets.size(); ++i )
    {
        if ( sockets[ i ].name == name )
        {
            sockets.erase( sockets.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CSocketSet::SSocket*
CSocketSet::FindSocket( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<sockets.size(); ++i )
    {
        if ( sockets[ i ].name == name )
            return &sockets[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSocketSet::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<sockets.size(); ++i )
    {
        const SSocket& socket = sockets[ i ];
        if ( socket.name.IsNULLOrEmpty() )
        {
            problem = CORE::CString( "socket set \"" ) + id + "\": a socket has no name";
            return false;
        }
        if ( !socket.bone.IsNULLOrEmpty() && !socket.role.IsNULLOrEmpty() )
        {
            problem = CORE::CString( "socket set \"" ) + id + "\": socket \"" + socket.name + "\" names both a bone and a role";
            return false;
        }
        for ( size_t j=0; j<i; ++j )
        {
            if ( sockets[ j ].name == socket.name )
            {
                problem = CORE::CString( "socket set \"" ) + id + "\": the socket name \"" + socket.name + "\" is used twice";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketSet::Resolve( const CSkeletonDefinition& skeleton  ,
                     const CRigMapping* mapping           ,
                     Float32 boundingRadius               ,
                     TResolvedSocketVector& resolved      ,
                     CORE::CString* problems              ) const
{GUCEF_TRACE;

    resolved.clear();
    if ( GUCEF_NULL != problems )
        *problems = CORE::CString::Empty;

    bool allResolved = true;
    for ( size_t i=0; i<sockets.size(); ++i )
    {
        const SSocket& socket = sockets[ i ];
        SResolvedSocket out;
        out.name = socket.name;
        out.offset = socket.offset;
        if ( socket.scaleByBounds )
        {
            out.offset.position.x *= boundingRadius;
            out.offset.position.y *= boundingRadius;
            out.offset.position.z *= boundingRadius;
        }

        if ( !socket.bone.IsNULLOrEmpty() )
        {
            out.boneIndex = skeleton.FindBone( socket.bone );
            if ( out.boneIndex < 0 )
            {
                AddProblem( problems, socket.name, CORE::CString( "the skeleton has no bone \"" ) + socket.bone + "\"" );
                allResolved = false;
                continue;
            }
        }
        else
        if ( !socket.role.IsNULLOrEmpty() )
        {
            if ( GUCEF_NULL == mapping )
            {
                AddProblem( problems, socket.name, CORE::CString( "the role \"" ) + socket.role + "\" needs a rig mapping" );
                allResolved = false;
                continue;
            }
            const CORE::CString& profile = socket.profileId.IsNULLOrEmpty() ? profileId : socket.profileId;
            CRigMapping::TStringVector bones;
            if ( !mapping->GetBonesOfRole( profile, socket.role, bones ) || bones.empty() )
            {
                AddProblem( problems, socket.name, CORE::CString( "the mapping has no bone for the role \"" ) + socket.role + "\"" );
                allResolved = false;
                continue;
            }
            out.boneIndex = skeleton.FindBone( bones[ 0 ] );
            if ( out.boneIndex < 0 )
            {
                AddProblem( problems, socket.name, CORE::CString( "the skeleton has no bone \"" ) + bones[ 0 ] + "\" of the role \"" + socket.role + "\"" );
                allResolved = false;
                continue;
            }
        }
        else
        {
            out.boneIndex = -1;
        }
        resolved.push_back( out );
    }
    return allResolved;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Transform3D
CSocketSet::GetModelTransform( const CModelSpacePose& modelPose ,
                               const SResolvedSocket& socket    ) GUCEF_ANIMATION_REALTIME_CONTEXT
{GUCEF_TRACE;

    if ( socket.boneIndex < 0 )
        return socket.offset;
    return MATH::TFloat32Transform3D::Combine( modelPose.GetTransform( static_cast< UInt32 >( socket.boneIndex ) ), socket.offset );
}

/*-------------------------------------------------------------------------*/

static void
AddHumanoidSocket( CSocketSet& set, const char* name, const char* role, Float32 up )
{GUCEF_TRACE;

    CSocketSet::SSocket socket;
    socket.name = name;
    if ( GUCEF_NULL != role )
        socket.role = role;
    socket.offset.position.y = up;
    set.sockets.push_back( socket );
}

/*-------------------------------------------------------------------------*/

void
CSocketSet::CreateHumanoidDefaults( CSocketSet& set )
{GUCEF_TRACE;

    set.sockets.clear();
    set.id = "humanoid.default";
    set.profileId = "humanoid";
    AddHumanoidSocket( set, HandLeft, "LeftHand", 0.08f );
    AddHumanoidSocket( set, HandRight, "RightHand", 0.08f );
    AddHumanoidSocket( set, Head, "Head", 0.0f );
    AddHumanoidSocket( set, Overhead, "Head", 0.35f );
    AddHumanoidSocket( set, Chest, "Chest", 0.0f );
    AddHumanoidSocket( set, Root, "Hips", 0.0f );
    AddHumanoidSocket( set, Feet, GUCEF_NULL, 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CSocketSet::Serialize( CORE::CDataNode& domRootNode                        ,
                       const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SocketSet: Cannot write an invalid " << problem );
        return false;
    }
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "id", id ) )
        return false;
    if ( !profileId.IsNULLOrEmpty() && !domRootNode.SetAttribute( "profileId", profileId ) )
        return false;

    CORE::CDataNode* socketsNode = domRootNode.AddChild( "sockets", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == socketsNode )
        return false;
    for ( size_t i=0; i<sockets.size(); ++i )
    {
        const SSocket& socket = sockets[ i ];
        CORE::CDataNode* socketNode = socketsNode->AddChild( "socket", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == socketNode || !socketNode->SetAttribute( "name", socket.name ) )
            return false;
        if ( !socket.bone.IsNULLOrEmpty() && !socketNode->SetAttribute( "bone", socket.bone ) )
            return false;
        if ( !socket.role.IsNULLOrEmpty() && !socketNode->SetAttribute( "role", socket.role ) )
            return false;
        if ( !socket.profileId.IsNULLOrEmpty() && !socketNode->SetAttribute( "profileId", socket.profileId ) )
            return false;
        if ( !( socket.offset == MATH::TFloat32Transform3D::Identity() ) )
        {
            CORE::CDataNode* offsetNode = socketNode->AddChild( "offset", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == offsetNode || !socket.offset.Serialize( *offsetNode, settings ) )
                return false;
        }
        if ( socket.scaleByBounds && !socketNode->SetAttribute( "scaleByBounds", true ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSocketSet::Deserialize( const CORE::CDataNode& domRootNode                      ,
                         const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;

    CSocketSet parsed;
    parsed.id = ReadStringMember( domRootNode, "id" );
    parsed.profileId = ReadStringMember( domRootNode, "profileId" );

    const CORE::CDataNode* socketsNode = domRootNode.FindChild( "sockets" );
    if ( GUCEF_NULL != socketsNode )
    {
        CORE::CDataNode::const_iterator i = socketsNode->ConstBegin();
        while ( i != socketsNode->ConstEnd() )
        {
            const CORE::CDataNode& socketNode = *(*i);
            SSocket socket;
            socket.name = ReadStringMember( socketNode, "name" );
            socket.bone = ReadStringMember( socketNode, "bone" );
            socket.role = ReadStringMember( socketNode, "role" );
            socket.profileId = ReadStringMember( socketNode, "profileId" );
            socket.scaleByBounds = socketNode.GetAttributeValueOrChildValueByName( "scaleByBounds" ).AsBool( false, true );
            const CORE::CDataNode* offsetNode = socketNode.FindChild( "offset" );
            if ( GUCEF_NULL != offsetNode && !ReadOffsetTolerant( *offsetNode, socket.offset ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SocketSet: Socket \"" << socket.name << "\" has an invalid offset" );
                return false;
            }
            parsed.sockets.push_back( socket );
            ++i;
        }
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SocketSet: Invalid " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CSocketSet::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CSocketSet( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSocketSet::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CSocketSet";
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
