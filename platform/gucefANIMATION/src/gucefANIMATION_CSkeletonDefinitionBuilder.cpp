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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefANIMATION_CSkeletonDefinitionBuilder.h"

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

/** A rotation whose squared length differs more than this from 1 is normalised */
static const Float32 UnitRotationSlack = 1.0e-5f;

/** A rotation with a smaller squared length has no direction */
static const Float32 MinimumRotationSquaredLength = 1.0e-12f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonDefinitionBuilder::CSkeletonDefinitionBuilder( void )
    : m_bones()
    , m_id()
    , m_inverseBindTolerance( 1.0e-4f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSkeletonDefinitionBuilder::Clear( void )
{GUCEF_TRACE;

    m_bones.clear();
    m_id = CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonDefinitionBuilder::SetId( const CORE::CString& id )
{GUCEF_TRACE;

    m_id = id;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSkeletonDefinitionBuilder::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonDefinitionBuilder::SetInverseBindTolerance( Float32 tolerance )
{GUCEF_TRACE;

    m_inverseBindTolerance = tolerance;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonDefinitionBuilder::AddBone( const CORE::CString& name, Int32 parent, const MATH::TFloat32Transform3D& bindLocal )
{GUCEF_TRACE;

    SInputBone input;
    input.bone.name = name;
    input.bone.parent = parent;
    input.bone.bindLocal = bindLocal;
    m_bones.push_back( input );
    return static_cast< UInt32 >( m_bones.size() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinitionBuilder::SetBones( const TStringVector& names, const TInt32Vector& parents, const TTransformVector& bindLocals )
{GUCEF_TRACE;

    if ( names.size() != parents.size() || names.size() != bindLocals.size() )
        return false;
    m_bones.clear();
    m_bones.reserve( names.size() );
    for ( UInt32 i=0; i<static_cast< UInt32 >( names.size() ); ++i )
        AddBone( names[ i ], parents[ i ], bindLocals[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinitionBuilder::SetInverseBind( UInt32 inputIndex, const MATH::TFloat32Matrix4D& inverseBind )
{GUCEF_TRACE;

    if ( inputIndex >= m_bones.size() )
        return false;
    m_bones[ inputIndex ].bone.inverseBind = inverseBind;
    m_bones[ inputIndex ].hasInverseBind = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinitionBuilder::SetRoleHint( UInt32 inputIndex, const CORE::CString& roleHint )
{GUCEF_TRACE;

    if ( inputIndex >= m_bones.size() )
        return false;
    m_bones[ inputIndex ].bone.roleHint = roleHint;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonDefinitionBuilder::GetBoneCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_bones.size() );
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinitionBuilder::DetermineOrder( TUInt32Vector& newToOld, CORE::CString& error ) const
{GUCEF_TRACE;

    const UInt32 count = GetBoneCount();
    bool isParentFirst = true;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Int32 parent = m_bones[ i ].bone.parent;
        if ( parent < -1 || parent >= static_cast< Int32 >( count ) || parent == static_cast< Int32 >( i ) )
        {
            error = "Bone \"" + m_bones[ i ].bone.name + "\" has an invalid parent index";
            return false;
        }
        if ( parent > static_cast< Int32 >( i ) )
            isParentFirst = false;
    }

    newToOld.clear();
    newToOld.reserve( count );
    if ( isParentFirst )
    {
        for ( UInt32 i=0; i<count; ++i )
            newToOld.push_back( i );
        return true;
    }

    // child lists as linked lists in input order, then a depth-first walk with an explicit stack
    TInt32Vector firstChild( count, -1 );
    TInt32Vector nextSibling( count, -1 );
    TInt32Vector pending;
    pending.reserve( count );
    for ( UInt32 n=count; n>0; --n )
    {
        const UInt32 i = n-1;
        const Int32 parent = m_bones[ i ].bone.parent;
        if ( parent >= 0 )
        {
            nextSibling[ i ] = firstChild[ parent ];
            firstChild[ parent ] = static_cast< Int32 >( i );
        }
        else
        {
            pending.push_back( static_cast< Int32 >( i ) );
        }
    }

    TInt32Vector children;
    children.reserve( count );
    while ( !pending.empty() )
    {
        const Int32 bone = pending.back();
        pending.pop_back();
        newToOld.push_back( static_cast< UInt32 >( bone ) );

        children.clear();
        for ( Int32 child = firstChild[ bone ]; child >= 0; child = nextSibling[ child ] )
            children.push_back( child );
        while ( !children.empty() )
        {
            pending.push_back( children.back() );
            children.pop_back();
        }
    }

    // bones on a cycle, and their descendants, cannot be reached from a root
    if ( newToOld.size() != count )
    {
        error = "The parent indices form a cycle";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinitionBuilder::Fail( const CORE::CString& error, SBuildReport* report ) const
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SkeletonDefinitionBuilder: Skeleton \"" << m_id << "\": " << error );
    if ( GUCEF_NULL != report )
        report->error = error;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinitionBuilder::Build( CSkeletonDefinition& out, TUInt32Vector& oldToNew, SBuildReport* report ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != report )
        report->Clear();

    TUInt32Vector newToOld;
    CORE::CString error;
    if ( !DetermineOrder( newToOld, error ) )
        return Fail( error, report );

    const UInt32 count = GetBoneCount();
    TUInt32Vector permutation( count, 0 );
    for ( UInt32 i=0; i<count; ++i )
        permutation[ newToOld[ i ] ] = i;

    CSkeletonDefinition::TBoneVector bones;
    bones.reserve( count );
    GUCEF::set< CORE::CString > names;
    GUCEF::vector< MATH::TFloat32Matrix4D > modelBind;
    modelBind.reserve( count );
    TUInt32Vector mismatches;
    bool reordered = false;

    for ( UInt32 i=0; i<count; ++i )
    {
        const SInputBone& input = m_bones[ newToOld[ i ] ];
        reordered = reordered || newToOld[ i ] != i;

        CSkeletonDefinition::SBone bone = input.bone;
        if ( bone.name.IsNULLOrEmpty() )
            return Fail( "A bone has no name", report );
        if ( !names.insert( bone.name ).second )
            return Fail( "The bone name \"" + bone.name + "\" is used more than once", report );
        if ( bone.parent >= 0 )
            bone.parent = static_cast< Int32 >( permutation[ bone.parent ] );

        MATH::TFloat32Transform3D& bind = bone.bindLocal;
        if ( !bind.position.IsFinite() || !bind.rotation.IsFinite() || !bind.scale.IsFinite() )
            return Fail( "The bind transform of bone \"" + bone.name + "\" is not finite", report );
        const Float32 squaredLength = bind.rotation.Dot( bind.rotation );
        if ( !( squaredLength > MinimumRotationSquaredLength ) )
            return Fail( "The bind rotation of bone \"" + bone.name + "\" has no length", report );
        if ( fabsf( squaredLength - 1.0f ) > UnitRotationSlack )
            bind.rotation = bind.rotation.Normalized();

        // composed as matrices: a chain with non-uniform scale shears, which a TRS transform cannot hold
        const MATH::TFloat32Matrix4D local = bind.ToMatrix();
        modelBind.push_back( bone.parent >= 0 ? modelBind[ bone.parent ] * local : local );

        MATH::TFloat32Matrix4D computed;
        const bool invertible = modelBind[ i ].TryInverse( computed, 0.0f );
        if ( !input.hasInverseBind )
        {
            if ( invertible )
            {
                bone.inverseBind = computed;
            }
            else
            {
                bone.inverseBind = MATH::TFloat32Matrix4D::Identity();
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SkeletonDefinitionBuilder: Skeleton \"" << m_id << "\": The bind pose of bone \"" << bone.name <<
                                                          "\" cannot be inverted (zero scale), its inverse bind matrix is the identity" );
            }
        }
        else if ( invertible && !bone.inverseBind.Equals( computed, m_inverseBindTolerance, m_inverseBindTolerance ) )
        {
            mismatches.push_back( i );
        }
        bones.push_back( bone );
    }

    if ( !mismatches.empty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SkeletonDefinitionBuilder: Skeleton \"" << m_id << "\": " << (UInt32) mismatches.size() <<
                                                  " supplied inverse bind matrices differ from the bind pose, the supplied ones are kept. The first is of bone \"" <<
                                                  bones[ mismatches[ 0 ] ].name << "\"" );
    }

    out.Assign( bones, m_id );
    oldToNew.swap( permutation );
    if ( GUCEF_NULL != report )
    {
        report->reordered = reordered;
        report->newToOld.swap( newToOld );
        report->inverseBindMismatches.swap( mismatches );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonDefinitionBuilder::Build( CSkeletonDefinition& out ) const
{GUCEF_TRACE;

    TUInt32Vector oldToNew;
    return Build( out, oldToNew );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
