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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#include "gucefANIMATION_CProceduralSetup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/*-------------------------------------------------------------------------*/

static bool
ToFloat32( const CORE::CVariant& value, Float32& out )
{
    const Float64 number = value.AsFloat64( 1.0e300, true );
    if ( !( fabs( number ) <= 3.0e38 ) )
        return false;
    out = static_cast< Float32 >( number );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Splits "profile.Role" into its parts; a name without '.' is a role of any profile */
static void
SplitRoleName( const CORE::CString& name, CORE::CString& profile, CORE::CString& role )
{
    if ( name.HasChar( '.' ) > 0 )
    {
        profile = name.SubstrToChar( '.', true );
        role = name.SubstrToChar( '.', false );
    }
    else
    {
        profile.Clear();
        role = name;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CProceduralSetup::ReadNumber( const CORE::CDataNode& settings, const char* name, Float32 fallback, Float32& value )
{GUCEF_TRACE;

    const CORE::CVariant& member = settings.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    if ( member.IsNULLOrEmpty() )
    {
        value = fallback;
        return true;
    }
    return ToFloat32( member, value );
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::HasSetting( const CORE::CDataNode& settings, const char* name )
{GUCEF_TRACE;

    if ( !settings.GetAttributeValueOrChildValueByName( CORE::CString( name ) ).IsNULLOrEmpty() )
        return true;
    const CORE::CDataNode* child = settings.FindChild( CORE::CString( name ) );
    return GUCEF_NULL != child && child->GetNrOfChildNodes() > 0;
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::ReadBool( const CORE::CDataNode& settings, const char* name, bool fallback )
{GUCEF_TRACE;

    const CORE::CVariant& member = settings.GetAttributeValueOrChildValueByName( CORE::CString( name ) );
    return member.IsNULLOrEmpty() ? fallback : member.AsBool( fallback, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProceduralSetup::ReadText( const CORE::CDataNode& settings, const char* name )
{GUCEF_TRACE;

    return settings.GetAttributeValueOrChildValueByName( CORE::CString( name ) ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::ReadNumberList( const CORE::CDataNode& settings, const char* name, TFloat32Vector& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* list = settings.FindChild( CORE::CString( name ) );
    if ( GUCEF_NULL == list )
        return true;
    if ( list->ConstBegin() == list->ConstEnd() )
    {
        // a single number given without brackets
        Float32 single = 0.0f;
        if ( list->GetValue().IsNULLOrEmpty() )
            return true;
        if ( !ToFloat32( list->GetValue(), single ) )
            return false;
        values.push_back( single );
        return true;
    }
    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() )
    {
        Float32 value = 0.0f;
        if ( !ToFloat32( (*i)->GetValue(), value ) )
            return false;
        values.push_back( value );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::ReadVector3( const CORE::CDataNode& settings, const char* name, const TVector& fallback, TVector& value )
{GUCEF_TRACE;

    TFloat32Vector values;
    if ( !ReadNumberList( settings, name, values ) )
        return false;
    if ( values.empty() )
    {
        value = fallback;
        return true;
    }
    if ( 3 != values.size() )
        return false;
    value = TVector( values[ 0 ], values[ 1 ], values[ 2 ] );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProceduralSetup::ReadTextList( const CORE::CDataNode& settings, const char* name, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    values.clear();
    const CORE::CDataNode* list = settings.FindChild( CORE::CString( name ) );
    if ( GUCEF_NULL != list && list->ConstBegin() != list->ConstEnd() )
    {
        settings.GetValuesOfChildByName( CORE::CString( name ), values );
        return;
    }
    const CORE::CString single = ReadText( settings, name );
    if ( !single.IsNULLOrEmpty() )
        values.push_back( single );
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::ResolveParameter( const CAnimationParameterBlock& parameters ,
                                    const CORE::CString& name                 ,
                                    TAnimationParameterType type              ,
                                    UInt32& index                             ,
                                    CORE::CString& problem                    )
{GUCEF_TRACE;

    index = CAnimationParameterBlock::InvalidIndex;
    if ( name.IsNULLOrEmpty() )
        return true;
    index = parameters.GetParameterIndex( name );
    if ( CAnimationParameterBlock::InvalidIndex == index )
    {
        problem = "the parameter \"" + name + "\" does not exist";
        return false;
    }
    if ( parameters.GetType( index ) != type )
    {
        problem = "the parameter \"" + name + "\" is not of the expected type";
        index = CAnimationParameterBlock::InvalidIndex;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::ResolveBones( const CORE::CString& name, const CSkeletonDefinition& skeleton, const CRigMapping* mapping, TUInt32Vector& bones )
{GUCEF_TRACE;

    bones.clear();
    if ( name.IsNULLOrEmpty() )
        return false;
    const Int32 bone = skeleton.FindBone( name );
    if ( bone >= 0 )
    {
        bones.push_back( static_cast< UInt32 >( bone ) );
        return true;
    }
    if ( GUCEF_NULL == mapping )
        return false;
    CORE::CString profile;
    CORE::CString role;
    SplitRoleName( name, profile, role );
    CRigMapping::TStringVector names;
    if ( !mapping->GetBonesOfRole( profile, role, names ) || names.empty() )
        return false;
    for ( size_t i=0; i<names.size(); ++i )
    {
        const Int32 b = skeleton.FindBone( names[ i ] );
        if ( b < 0 )
        {
            bones.clear();
            return false;
        }
        bones.push_back( static_cast< UInt32 >( b ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CProceduralSetup::ResolveBone( const CORE::CString& name, const CSkeletonDefinition& skeleton, const CRigMapping* mapping )
{GUCEF_TRACE;

    TUInt32Vector bones;
    if ( !ResolveBones( name, skeleton, mapping, bones ) )
        return -1;
    return static_cast< Int32 >( bones[ 0 ] );
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::ResolveBoneList( const CORE::CString::StringVector& names ,
                                   const CSkeletonDefinition& skeleton      ,
                                   const CRigMapping* mapping               ,
                                   TUInt32Vector& bones                     ,
                                   CORE::CString& problem                   )
{GUCEF_TRACE;

    bones.clear();
    for ( size_t n=0; n<names.size(); ++n )
    {
        TUInt32Vector more;
        if ( !ResolveBones( names[ n ], skeleton, mapping, more ) )
        {
            problem = "\"" + names[ n ] + "\" is neither a bone of the skeleton nor a mapped role";
            bones.clear();
            return false;
        }
        bones.insert( bones.end(), more.begin(), more.end() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::IsParentChain( const CSkeletonDefinition& skeleton, const TUInt32Vector& bones )
{GUCEF_TRACE;

    for ( size_t i=1; i<bones.size(); ++i )
    {
        if ( skeleton.GetBone( bones[ i ] ).parent != static_cast< Int32 >( bones[ i - 1 ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProceduralSetup::GetBindModelPose( const CSkeletonDefinition& skeleton, CModelSpacePose& model )
{GUCEF_TRACE;

    CPose bind;
    skeleton.GetBindPose( bind );
    if ( model.GetBoneCount() != skeleton.GetBoneCount() )
        model.Reserve( skeleton.GetBoneCount() );
    return CTransformHierarchySolver::LocalToModel( skeleton, bind, model );
}

/*-------------------------------------------------------------------------*/

Float32
CProceduralSetup::SampleCurve( const TFloat32Vector& samples, Float32 s ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const size_t count = samples.size();
    if ( 0 == count )
        return 1.0f;
    if ( 1 == count )
        return samples[ 0 ];
    if ( !( s > 0.0f ) )
        return samples[ 0 ];
    if ( s >= 1.0f )
        return samples[ count - 1 ];
    const Float32 position = s * static_cast< Float32 >( count - 1 );
    const size_t index = static_cast< size_t >( position );
    const Float32 f = position - static_cast< Float32 >( index );
    return samples[ index ] + ( samples[ index + 1 ] - samples[ index ] ) * f;
}

/*-------------------------------------------------------------------------*/

TQuaternion
CProceduralSetup::AxisAngle( const TVector& unitAxis, Float32 radians ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 half = 0.5f * radians;
    const Float32 s = sinf( half );
    return TQuaternion::FromXYZW( unitAxis.x * s, unitAxis.y * s, unitAxis.z * s, cosf( half ) );
}

/*-------------------------------------------------------------------------*/

TQuaternion
CProceduralSetup::FromTo( const TVector& from, const TVector& to ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 dot = from.Dot( to );
    if ( dot < -0.999999f )
    {
        // opposite: a half turn about any perpendicular
        TVector axis = TVector( 1.0f, 0.0f, 0.0f ).Cross( from );
        if ( axis.GetSquaredLength() < 1.0e-6f )
            axis = TVector( 0.0f, 1.0f, 0.0f ).Cross( from );
        axis = axis.Normalized();
        return TQuaternion::FromXYZW( axis.x, axis.y, axis.z, 0.0f );
    }
    const TVector c = from.Cross( to );
    return TQuaternion::FromXYZW( c.x, c.y, c.z, 1.0f + dot ).Normalized();
}

/*-------------------------------------------------------------------------*/

Float32
CProceduralSetup::GetAngle( const TQuaternion& rotation ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 w = fabsf( rotation.w );
    return 2.0f * acosf( w < 1.0f ? w : 1.0f );
}

/*-------------------------------------------------------------------------*/

TQuaternion
CProceduralSetup::ClampAngle( const TQuaternion& rotation, Float32 maxRadians ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 angle = GetAngle( rotation );
    if ( angle <= maxRadians || !( angle > 0.0f ) )
        return rotation;
    return Scale( rotation, maxRadians / angle );
}

/*-------------------------------------------------------------------------*/

TQuaternion
CProceduralSetup::Nlerp( const TQuaternion& a, const TQuaternion& b, Float32 t ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 sign = ( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w ) < 0.0f ? -1.0f : 1.0f;
    const Float32 s = 1.0f - t;
    const Float32 u = t * sign;
    return TQuaternion::FromXYZW( a.x * s + b.x * u, a.y * s + b.y * u, a.z * s + b.z * u, a.w * s + b.w * u ).Normalized();
}

/*-------------------------------------------------------------------------*/

TQuaternion
CProceduralSetup::Scale( const TQuaternion& rotation, Float32 t ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    TQuaternion q = rotation;
    if ( q.w < 0.0f )
        q = TQuaternion::FromXYZW( -q.x, -q.y, -q.z, -q.w );
    const Float32 w = q.w < 1.0f ? q.w : 1.0f;
    const Float32 angle = 2.0f * acosf( w );
    const Float32 s = sqrtf( q.x * q.x + q.y * q.y + q.z * q.z );
    if ( s < 1.0e-8f )
        return TQuaternion();
    return AxisAngle( TVector( q.x / s, q.y / s, q.z / s ), angle * t );
}

/*-------------------------------------------------------------------------*/

TVector
CProceduralSetup::Unit( const TVector& v, const TVector& fallback ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 length = sqrtf( v.x * v.x + v.y * v.y + v.z * v.z );
    if ( length < 1.0e-8f )
        return fallback;
    return TVector( v.x / length, v.y / length, v.z / length );
}

/*-------------------------------------------------------------------------*/

void
CProceduralSetup::SetModelRotation( const CSkeletonDefinition& skeleton  ,
                                    UInt32 bone                          ,
                                    const TQuaternion& modelRotation     ,
                                    CPose& local                         ,
                                    CModelSpacePose& model               ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Int32 parent = skeleton.GetParentArray()[ bone ];
    const TQuaternion parentRotation = parent >= 0 ? model.GetRotation( static_cast< UInt32 >( parent ) ) : TQuaternion();
    local.SetRotation( bone, ( parentRotation.Conjugate() * modelRotation ).Normalized() );
    model.SetRotation( bone, modelRotation );
}

/*-------------------------------------------------------------------------*/

void
CProceduralSetup::UpdateModel( const CSkeletonDefinition& skeleton ,
                               const UInt32* bones                 ,
                               UInt32 count                        ,
                               const CPose& local                  ,
                               CModelSpacePose& model              ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Int32* parents = skeleton.GetParentArray();
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt32 bone = bones[ i ];
        const Int32 parent = parents[ bone ];
        if ( parent < 0 )
        {
            model.SetRotation( bone, local.GetRotation( bone ) );
            model.SetTranslation( bone, local.GetTranslation( bone ) );
            model.SetScale( bone, local.GetScale( bone ) );
            continue;
        }
        const UInt32 p = static_cast< UInt32 >( parent );
        const TQuaternion parentRotation = model.GetRotation( p );
        const TVector parentScale = model.GetScale( p );
        const TVector t = local.GetTranslation( bone );
        const TVector scaled( t.x * parentScale.x, t.y * parentScale.y, t.z * parentScale.z );
        model.SetTranslation( bone, model.GetTranslation( p ) + parentRotation.Rotate( scaled ) );
        model.SetRotation( bone, ( parentRotation * local.GetRotation( bone ) ).Normalized() );
        const TVector s = local.GetScale( bone );
        model.SetScale( bone, TVector( s.x * parentScale.x, s.y * parentScale.y, s.z * parentScale.z ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
