/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#include "gucefANIMATION_CClothColliderSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClothColliderSet::CClothColliderSet( void )
    : m_shapes()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CClothColliderSet::Bind( const CClothDefinition& definition, const CSkeletonDefinition& skeleton, CORE::CString& problem )
{GUCEF_TRACE;
    // the shapes of earlier calls to Bind() go, those added in world space stay
    TShapeVector fixedShapes;
    for ( size_t s=0; s<m_shapes.size(); ++s )
        if ( m_shapes[ s ].bone < 0 )
            fixedShapes.push_back( m_shapes[ s ] );

    const CClothDefinition::SContent& content = definition.GetContent();
    TShapeVector bound;
    for ( size_t k=0; k<content.colliders.size(); ++k )
    {
        const CClothDefinition::SCollider& collider = content.colliders[ k ];
        SShape shape;
        shape.bone = skeleton.FindBone( collider.boneName );
        if ( shape.bone < 0 )
        {
            problem = "the collider bone \"" + collider.boneName + "\" is not in the skeleton";
            return false;
        }
        shape.shape = collider.shape;
        shape.position = TVector( collider.position[ 0 ], collider.position[ 1 ], collider.position[ 2 ] );
        shape.rotation.x = collider.rotation[ 0 ];
        shape.rotation.y = collider.rotation[ 1 ];
        shape.rotation.z = collider.rotation[ 2 ];
        shape.rotation.w = collider.rotation[ 3 ];
        shape.rotation = shape.rotation.Normalized();
        shape.radius = collider.radius;
        shape.halfHeight = collider.halfHeight;
        shape.halfExtents = TVector( collider.halfExtents[ 0 ], collider.halfExtents[ 1 ], collider.halfExtents[ 2 ] );
        shape.worldPosition = shape.position;
        shape.worldRotation = shape.rotation;
        shape.worldScale = 1.0f;
        bound.push_back( shape );
    }
    m_shapes = bound;
    m_shapes.insert( m_shapes.end(), fixedShapes.begin(), fixedShapes.end() );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CClothColliderSet::AddSphere( const TVector& center, Float32 radius )
{GUCEF_TRACE;
    return AddCapsule( center, TQuaternion(), radius, -1.0f );
}

/*-------------------------------------------------------------------------*/

UInt32
CClothColliderSet::AddCapsule( const TVector& center, const TQuaternion& rotation, Float32 radius, Float32 halfHeight )
{GUCEF_TRACE;
    SShape shape;
    shape.shape = halfHeight < 0.0f ? CClothDefinition::COLLIDERSHAPE_SPHERE : CClothDefinition::COLLIDERSHAPE_CAPSULE;
    shape.bone = -1;
    shape.position = center;
    shape.rotation = rotation;
    shape.radius = radius;
    shape.halfHeight = halfHeight < 0.0f ? 0.0f : halfHeight;
    shape.halfExtents = TVector( 0.0f, 0.0f, 0.0f );
    shape.worldPosition = center;
    shape.worldRotation = rotation;
    shape.worldScale = 1.0f;
    m_shapes.push_back( shape );
    return static_cast< UInt32 >( m_shapes.size() - 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
CClothColliderSet::AddBox( const TVector& center, const TQuaternion& rotation, const TVector& halfExtents )
{GUCEF_TRACE;
    SShape shape;
    shape.shape = CClothDefinition::COLLIDERSHAPE_BOX;
    shape.bone = -1;
    shape.position = center;
    shape.rotation = rotation;
    shape.radius = 0.0f;
    shape.halfHeight = 0.0f;
    shape.halfExtents = halfExtents;
    shape.worldPosition = center;
    shape.worldRotation = rotation;
    shape.worldScale = 1.0f;
    m_shapes.push_back( shape );
    return static_cast< UInt32 >( m_shapes.size() - 1 );
}

/*-------------------------------------------------------------------------*/

void
CClothColliderSet::Clear( void )
{GUCEF_TRACE;
    m_shapes.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CClothColliderSet::GetColliderCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_shapes.size() );
}

/*-------------------------------------------------------------------------*/

void
CClothColliderSet::Update( const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t s=0; s<m_shapes.size(); ++s )
    {
        SShape& shape = m_shapes[ s ];
        if ( shape.bone < 0 || static_cast< UInt32 >( shape.bone ) >= pose.GetBoneCount() )
            continue;
        const UInt32 bone = static_cast< UInt32 >( shape.bone );
        const TVector boneScale = pose.GetScale( bone );
        const TVector scaled( shape.position.x * boneScale.x, shape.position.y * boneScale.y, shape.position.z * boneScale.z );
        const TVector modelPosition = pose.GetTranslation( bone ) + pose.GetRotation( bone ).Rotate( scaled );
        const TQuaternion modelRotation = ( pose.GetRotation( bone ) * shape.rotation ).Normalized();
        const TVector worldScale = world.scale;
        const TVector scaledModel( modelPosition.x * worldScale.x, modelPosition.y * worldScale.y, modelPosition.z * worldScale.z );
        shape.worldPosition = world.position + world.rotation.Rotate( scaledModel );
        shape.worldRotation = ( world.rotation * modelRotation ).Normalized();
        shape.worldScale = boneScale.x * worldScale.x;
    }
}

/*-------------------------------------------------------------------------*/

bool
CClothColliderSet::PushOutOfShape( const SShape& shape, TVector& position, Float32 thickness, TVector& normal ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float32 radius = shape.radius * shape.worldScale + thickness;
    if ( CClothDefinition::COLLIDERSHAPE_BOX != shape.shape )
    {
        // the centre point of the sphere, or the nearest point of the axis segment of the capsule
        TVector center = shape.worldPosition;
        if ( CClothDefinition::COLLIDERSHAPE_CAPSULE == shape.shape )
        {
            const TVector axis = shape.worldRotation.Rotate( TVector( 0.0f, 1.0f, 0.0f ) );
            const Float32 half = shape.halfHeight * shape.worldScale;
            Float32 along = ( position - shape.worldPosition ).Dot( axis );
            along = along < -half ? -half : ( along > half ? half : along );
            center = shape.worldPosition + axis * along;
        }
        const TVector offset = position - center;
        const Float32 distance = offset.GetLength();
        if ( distance >= radius )
            return false;
        normal = distance > 1.0e-9f ? offset * ( 1.0f / distance ) : TVector( 0.0f, 1.0f, 0.0f );
        position = center + normal * radius;
        return true;
    }

    // a box: the point in its own frame, the nearest point of the box, pushed out to the thickness
    const Float32 scale = shape.worldScale;
    const TQuaternion inverse = shape.worldRotation.Conjugate();
    const TVector local = inverse.Rotate( position - shape.worldPosition );
    const TVector half = shape.halfExtents * scale;
    const TVector nearest( local.x < -half.x ? -half.x : ( local.x > half.x ? half.x : local.x ),
                           local.y < -half.y ? -half.y : ( local.y > half.y ? half.y : local.y ),
                           local.z < -half.z ? -half.z : ( local.z > half.z ? half.z : local.z ) );
    TVector localNormal;
    TVector surface;
    const TVector offset = local - nearest;
    const Float32 distance = offset.GetLength();
    if ( distance > 1.0e-9f )
    {
        if ( distance >= thickness )
            return false;
        localNormal = offset * ( 1.0f / distance );
        surface = nearest + localNormal * thickness;
    }
    else
    {
        // inside the box: out through the nearest face
        const Float32 gaps[ 3 ] = { half.x - fabsf( local.x ), half.y - fabsf( local.y ), half.z - fabsf( local.z ) };
        UInt32 axis = 0;
        if ( gaps[ 1 ] < gaps[ axis ] )
            axis = 1;
        if ( gaps[ 2 ] < gaps[ axis ] )
            axis = 2;
        const Float32 values[ 3 ] = { local.x, local.y, local.z };
        const Float32 halves[ 3 ] = { half.x, half.y, half.z };
        const Float32 sign = values[ axis ] < 0.0f ? -1.0f : 1.0f;
        localNormal = TVector( 0.0f, 0.0f, 0.0f );
        if ( 0 == axis ) localNormal.x = sign;
        if ( 1 == axis ) localNormal.y = sign;
        if ( 2 == axis ) localNormal.z = sign;
        surface = local;
        const Float32 outside = sign * halves[ axis ] + sign * thickness;
        if ( 0 == axis ) surface.x = outside;
        if ( 1 == axis ) surface.y = outside;
        if ( 2 == axis ) surface.z = outside;
    }
    normal = shape.worldRotation.Rotate( localNormal );
    position = shape.worldPosition + shape.worldRotation.Rotate( surface );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClothColliderSet::PushOut( TVector& position, Float32 thickness, TVector& normal ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    bool moved = false;
    for ( size_t s=0; s<m_shapes.size(); ++s )
        moved = PushOutOfShape( m_shapes[ s ], position, thickness, normal ) || moved;
    return moved;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
