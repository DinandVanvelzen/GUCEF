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

#include "gucefANIMATION_CIkRigDefinition.h"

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

const char* const CIkRigDefinition::FormatName = "ikrig";
const UInt32 CIkRigDefinition::FormatVersion;
const char* const CIkRigDefinition::FullBodyIkSolverType = "fullBodyIK";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIkRigDefinition::SBone::SBone( void )
    : name()
    , parent( -1 )
    , refGlobal()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIkRigDefinition::CIkRigDefinition( void )
    : CORE::CIDataNodeSerializable()
    , bones()
    , retargetRoot()
    , chains()
    , goals()
    , solvers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIkRigDefinition::CIkRigDefinition( const CIkRigDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , bones( src.bones )
    , retargetRoot( src.retargetRoot )
    , chains( src.chains )
    , goals( src.goals )
    , solvers( src.solvers )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIkRigDefinition::~CIkRigDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIkRigDefinition&
CIkRigDefinition::operator=( const CIkRigDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        bones = src.bones;
        retargetRoot = src.retargetRoot;
        chains = src.chains;
        goals = src.goals;
        solvers = src.solvers;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

Int32
CIkRigDefinition::FindBone( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<bones.size(); ++i )
    {
        if ( bones[ i ].name == name )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

const CIkRigDefinition::SChain*
CIkRigDefinition::FindChain( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<chains.size(); ++i )
    {
        if ( chains[ i ].name == name )
            return &chains[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CIkRigDefinition::SGoal*
CIkRigDefinition::FindGoal( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<goals.size(); ++i )
    {
        if ( goals[ i ].name == name )
            return &goals[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CIkRigDefinition::IsBoneBelowOrEqual( Int32 bone, Int32 ancestor ) const
{GUCEF_TRACE;

    const Int32 count = static_cast< Int32 >( bones.size() );
    if ( bone < 0 || bone >= count || ancestor < 0 || ancestor >= count )
        return false;
    // parents have lower indices than their bones, so the walk up ends
    while ( bone > ancestor )
        bone = bones[ bone ].parent;
    return bone == ancestor;
}

/*-------------------------------------------------------------------------*/

bool
CIkRigDefinition::GetChainBones( const SChain& chain, TUInt32Vector& indices ) const
{GUCEF_TRACE;

    indices.clear();
    const Int32 start = FindBone( chain.start );
    const Int32 end = FindBone( chain.end );
    if ( start < 0 || end < 0 || !IsBoneBelowOrEqual( end, start ) )
        return false;
    for ( Int32 bone = end; bone != start; bone = bones[ bone ].parent )
        indices.push_back( static_cast< UInt32 >( bone ) );
    indices.push_back( static_cast< UInt32 >( start ) );
    TUInt32Vector reversed( indices.rbegin(), indices.rend() );
    indices.swap( reversed );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIkRigDefinition::IsSolverEnabled( const CORE::CDataNode& solver )
{GUCEF_TRACE;

    return solver.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( true, true );
}

/*-------------------------------------------------------------------------*/

bool
CIkRigDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    const Int32 boneCount = static_cast< Int32 >( bones.size() );
    for ( Int32 i=0; i<boneCount; ++i )
    {
        const SBone& bone = bones[ i ];
        if ( bone.name.IsNULLOrEmpty() )
        {
            problem = "bone " + CORE::ToString( i ) + " has no name";
            return false;
        }
        if ( bone.parent < -1 || bone.parent >= i )
        {
            problem = "bone \"" + bone.name + "\" has the parent index " + CORE::ToString( bone.parent ) + ", which is not -1 or below its own index";
            return false;
        }
        for ( Int32 other=0; other<i; ++other )
        {
            if ( bones[ other ].name == bone.name )
            {
                problem = "the bone name \"" + bone.name + "\" is used twice";
                return false;
            }
        }
    }
    if ( !retargetRoot.IsNULLOrEmpty() && FindBone( retargetRoot ) < 0 )
    {
        problem = "the retarget root \"" + retargetRoot + "\" is not a bone";
        return false;
    }

    for ( size_t g=0; g<goals.size(); ++g )
    {
        const SGoal& goal = goals[ g ];
        if ( goal.name.IsNULLOrEmpty() )
        {
            problem = "goal " + CORE::ToString( static_cast< UInt32 >( g ) ) + " has no name";
            return false;
        }
        if ( FindBone( goal.bone ) < 0 )
        {
            problem = "goal \"" + goal.name + "\" drives \"" + goal.bone + "\", which is not a bone";
            return false;
        }
        for ( size_t other=0; other<g; ++other )
        {
            if ( goals[ other ].name == goal.name )
            {
                problem = "the goal name \"" + goal.name + "\" is used twice";
                return false;
            }
        }
    }

    for ( size_t c=0; c<chains.size(); ++c )
    {
        const SChain& chain = chains[ c ];
        if ( chain.name.IsNULLOrEmpty() )
        {
            problem = "chain " + CORE::ToString( static_cast< UInt32 >( c ) ) + " has no name";
            return false;
        }
        for ( size_t other=0; other<c; ++other )
        {
            if ( chains[ other ].name == chain.name )
            {
                problem = "the chain name \"" + chain.name + "\" is used twice";
                return false;
            }
        }
        const Int32 start = FindBone( chain.start );
        const Int32 end = FindBone( chain.end );
        if ( start < 0 || end < 0 )
        {
            problem = "chain \"" + chain.name + "\" has the start \"" + chain.start + "\" and end \"" + chain.end + "\", which are not both bones";
            return false;
        }
        if ( !IsBoneBelowOrEqual( end, start ) )
        {
            problem = "chain \"" + chain.name + "\" ends at \"" + chain.end + "\", which is not below its start \"" + chain.start + "\"";
            return false;
        }
        if ( !chain.goal.IsNULLOrEmpty() && GUCEF_NULL == FindGoal( chain.goal ) )
        {
            problem = "chain \"" + chain.name + "\" names the goal \"" + chain.goal + "\", which does not exist";
            return false;
        }
    }

    for ( size_t s=0; s<solvers.size(); ++s )
    {
        if ( solvers[ s ].GetAttributeValueOrChildValueByName( "type" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() )
        {
            problem = "solver " + CORE::ToString( static_cast< UInt32 >( s ) ) + " has no type";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIkRigDefinition::MapToSkeleton( const CSkeletonDefinition& skeleton, TInt32Vector& skeletonIndices, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    skeletonIndices.clear();
    problems.clear();
    for ( size_t i=0; i<bones.size(); ++i )
    {
        const Int32 index = skeleton.FindBone( bones[ i ].name );
        skeletonIndices.push_back( index );
        if ( index < 0 )
            problems.push_back( "bone \"" + bones[ i ].name + "\" of the IK rig is not a bone of the skeleton" );
    }
    return problems.empty();
}

/*-------------------------------------------------------------------------*/

bool
CIkRigDefinition::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "IkRigDefinition: Cannot write an invalid rig: " << problem );
        return false;
    }
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               )
        return false;

    CORE::CDataNode* skeletonNode = domRootNode.AddChild( "skeleton", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* bonesNode = GUCEF_NULL == skeletonNode ? GUCEF_NULL : skeletonNode->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == bonesNode )
        return false;
    for ( size_t i=0; i<bones.size(); ++i )
    {
        CORE::CDataNode* boneNode = bonesNode->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == boneNode                                       ||
             !boneNode->SetAttribute( "name", bones[ i ].name )           ||
             !boneNode->SetAttribute( "parent", bones[ i ].parent )       )
            return false;
        CORE::CDataNode* refNode = boneNode->AddChild( "refGlobal", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == refNode || !bones[ i ].refGlobal.Serialize( *refNode, settings ) )
            return false;
    }

    if ( !retargetRoot.IsNULLOrEmpty() && !domRootNode.SetAttribute( "retargetRoot", retargetRoot ) )
        return false;

    CORE::CDataNode* chainsNode = domRootNode.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == chainsNode )
        return false;
    for ( size_t i=0; i<chains.size(); ++i )
    {
        CORE::CDataNode* chainNode = chainsNode->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == chainNode                              ||
             !chainNode->SetAttribute( "name", chains[ i ].name ) ||
             !chainNode->SetAttribute( "start", chains[ i ].start ) ||
             !chainNode->SetAttribute( "end", chains[ i ].end )   ||
             !chainNode->SetAttribute( "goal", chains[ i ].goal ) )
            return false;
    }

    CORE::CDataNode* goalsNode = domRootNode.AddChild( "goals", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == goalsNode )
        return false;
    for ( size_t i=0; i<goals.size(); ++i )
    {
        CORE::CDataNode* goalNode = goalsNode->AddChild( "goal", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == goalNode                              ||
             !goalNode->SetAttribute( "name", goals[ i ].name )  ||
             !goalNode->SetAttribute( "bone", goals[ i ].bone )  )
            return false;
    }

    CORE::CDataNode* solversNode = domRootNode.AddChild( "solvers", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == solversNode )
        return false;
    for ( size_t i=0; i<solvers.size(); ++i )
    {
        CORE::CDataNode* solverNode = solversNode->AddChild( solvers[ i ] );
        if ( GUCEF_NULL == solverNode )
            return false;
        solverNode->SetName( "solver" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIkRigDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;

    CIkRigDefinition parsed;
    const CORE::CDataNode* skeletonNode = domRootNode.FindChild( "skeleton" );
    const CORE::CDataNode* bonesNode = GUCEF_NULL == skeletonNode ? GUCEF_NULL : skeletonNode->FindChild( "bones" );
    if ( GUCEF_NULL != bonesNode )
    {
        CORE::CDataNode::const_iterator i = bonesNode->ConstBegin();
        while ( i != bonesNode->ConstEnd() )
        {
            const CORE::CDataNode& boneNode = *(*i);
            SBone bone;
            bone.name = ReadStringMember( boneNode, "name" );
            bone.parent = boneNode.GetAttributeValueOrChildValueByName( "parent" ).AsInt32( -1, true );
            const CORE::CDataNode* refNode = boneNode.FindChild( "refGlobal" );
            if ( GUCEF_NULL != refNode && !ReadTransformTolerant( *refNode, bone.refGlobal ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "IkRigDefinition: Bone \"" << bone.name << "\" has an invalid refGlobal" );
                return false;
            }
            parsed.bones.push_back( bone );
            ++i;
        }
    }

    parsed.retargetRoot = ReadStringMember( domRootNode, "retargetRoot" );

    const CORE::CDataNode* chainsNode = domRootNode.FindChild( "chains" );
    if ( GUCEF_NULL != chainsNode )
    {
        CORE::CDataNode::const_iterator i = chainsNode->ConstBegin();
        while ( i != chainsNode->ConstEnd() )
        {
            SChain chain;
            chain.name = ReadStringMember( *(*i), "name" );
            chain.start = ReadStringMember( *(*i), "start" );
            chain.end = ReadStringMember( *(*i), "end" );
            chain.goal = ReadStringMember( *(*i), "goal" );
            parsed.chains.push_back( chain );
            ++i;
        }
    }

    const CORE::CDataNode* goalsNode = domRootNode.FindChild( "goals" );
    if ( GUCEF_NULL != goalsNode )
    {
        CORE::CDataNode::const_iterator i = goalsNode->ConstBegin();
        while ( i != goalsNode->ConstEnd() )
        {
            SGoal goal;
            goal.name = ReadStringMember( *(*i), "name" );
            goal.bone = ReadStringMember( *(*i), "bone" );
            parsed.goals.push_back( goal );
            ++i;
        }
    }

    const CORE::CDataNode* solversNode = domRootNode.FindChild( "solvers" );
    if ( GUCEF_NULL != solversNode )
    {
        CORE::CDataNode::const_iterator i = solversNode->ConstBegin();
        while ( i != solversNode->ConstEnd() )
        {
            parsed.solvers.push_back( *(*i) );
            ++i;
        }
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "IkRigDefinition: Invalid rig: " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CIkRigDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CIkRigDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CIkRigDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CIkRigDefinition";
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
