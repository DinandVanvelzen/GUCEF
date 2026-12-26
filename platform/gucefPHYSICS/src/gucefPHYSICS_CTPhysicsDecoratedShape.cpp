/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#include "gucefPHYSICS_MassPropertiesFunctions.h"
#define GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H
#endif /* GUCEF_PHYSICS_MASSPROPERTIESFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsDecoratedShape.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsDecoratedShape< T >::CTPhysicsDecoratedShape( void )
    : TBase( PHYSICSSHAPE_DECORATED )
    , m_innerShape()
    , m_localOffset()
    , m_localRotation()
    , m_uniformScale( TBase::TMathTraits::One() )
    , m_comOffset()
    , m_hasComOffset( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsDecoratedShape< T >::CTPhysicsDecoratedShape( const TPhysicsShapePtr& innerShape,
                                                       const TVector3& localOffset,
                                                       const TQuat& localRotation,
                                                       const T& uniformScale,
                                                       const TVector3& comOffset,
                                                       bool hasComOffset )
    : TBase( PHYSICSSHAPE_DECORATED )
    , m_innerShape()
    , m_localOffset()
    , m_localRotation()
    , m_uniformScale( TBase::TMathTraits::One() )
    , m_comOffset()
    , m_hasComOffset( false )
{GUCEF_TRACE;

    Configure( innerShape, localOffset, localRotation, uniformScale, comOffset, hasComOffset );
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsDecoratedShape< T >::CTPhysicsDecoratedShape( const CTPhysicsDecoratedShape& src )
    : TBase( src )
    , m_innerShape( src.m_innerShape )
    , m_localOffset( src.m_localOffset )
    , m_localRotation( src.m_localRotation )
    , m_uniformScale( src.m_uniformScale )
    , m_comOffset( src.m_comOffset )
    , m_hasComOffset( src.m_hasComOffset )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsDecoratedShape< T >::~CTPhysicsDecoratedShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsDecoratedShape< T >&
CTPhysicsDecoratedShape< T >::operator=( const CTPhysicsDecoratedShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        TBase::operator=( src );
        m_innerShape = src.m_innerShape;
        m_localOffset = src.m_localOffset;
        m_localRotation = src.m_localRotation;
        m_uniformScale = src.m_uniformScale;
        m_comOffset = src.m_comOffset;
        m_hasComOffset = src.m_hasComOffset;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsDecoratedShape< T >::Configure( const TPhysicsShapePtr& innerShape,
                                         const TVector3& localOffset,
                                         const TQuat& localRotation,
                                         const T& uniformScale,
                                         const TVector3& comOffset,
                                         bool hasComOffset )
{GUCEF_TRACE;

    const T zero = TBase::TMathTraits::Zero();
    if ( innerShape.IsNULL() || !( uniformScale > zero ) )
        return false;

    m_innerShape = innerShape;
    m_localOffset = localOffset;
    m_localRotation = localRotation.Normalized();
    m_uniformScale = uniformScale;
    m_comOffset = comOffset;
    m_hasComOffset = hasComOffset;
    RecomputeDerived();
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTPhysicsDecoratedShape< T >::TTransform3
CTPhysicsDecoratedShape< T >::GetLocalTransform( void ) const
{
    return TTransform3( m_localOffset, m_localRotation, TVector3( m_uniformScale, m_uniformScale, m_uniformScale ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsDecoratedShape< T >::RecomputeDerived( void )
{GUCEF_TRACE;

    if ( m_innerShape.IsNULL() )
    {
        TBase::SetLocalBounds( TAabb3() );
        TBase::SetFlags( PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK );
        return;
    }

    const TTransform3 xf = GetLocalTransform();
    const TAabb3& innerBounds = m_innerShape->GetLocalBounds();
    TAabb3 transformedBounds;
    if ( !innerBounds.IsEmpty() )
    {
        for ( UInt32 c = 0; c < 8; ++c )
            transformedBounds = transformedBounds.ExpandedToInclude( xf.TransformPoint( innerBounds.GetCorner( c ) ) );
    }

    TBase::SetLocalBounds( transformedBounds );
    TBase::SetConvexRadius( m_innerShape->GetConvexRadius() * m_uniformScale );

    /* Scale mass (s^3) and inertia (s^5) in Float64 using exact IEEE ops, then shift COM via parallel-axis theorem */
    const TMassProps& innerMass = m_innerShape->GetUnitMassProperties();
    const Float64 s = TBase::TKindTraits::ToFloat64( m_uniformScale );
    const Float64 s3 = s * s * s;
    const Float64 s5 = s3 * s * s;

    CTMassProperties< Float64 > scaled64;
    const Float64 mass64 = TBase::TKindTraits::ToFloat64( innerMass.m_mass ) * s3;
    const MATH::CTVector3D< Float64 > innerCom64(
        TBase::TKindTraits::ToFloat64( innerMass.m_centreOfMass.x ) * s,
        TBase::TKindTraits::ToFloat64( innerMass.m_centreOfMass.y ) * s,
        TBase::TKindTraits::ToFloat64( innerMass.m_centreOfMass.z ) * s );

    const MATH::CTQuaternion< Float64 > rot64 = MATH::CTQuaternion< Float64 >::FromXYZW(
        TBase::TKindTraits::ToFloat64( m_localRotation.x ),
        TBase::TKindTraits::ToFloat64( m_localRotation.y ),
        TBase::TKindTraits::ToFloat64( m_localRotation.z ),
        TBase::TKindTraits::ToFloat64( m_localRotation.w ) );
    const MATH::CTMatrix3D< Float64 > rotMat64 = MATH::CTMatrix3D< Float64 >::FromQuaternion( rot64 );

    MATH::CTMatrix3D< Float64 > inertia64;
    for ( UInt32 r = 0; r < 3; ++r )
    {
        for ( UInt32 c = 0; c < 3; ++c )
            inertia64( r, c ) = TBase::TKindTraits::ToFloat64( innerMass.m_inertia( r, c ) ) * s5;
    }
    inertia64 = CMassPropertiesFunctions::RotateInertiaFloat64( inertia64, rotMat64 );

    const MATH::CTVector3D< Float64 > offset64(
        TBase::TKindTraits::ToFloat64( m_localOffset.x ),
        TBase::TKindTraits::ToFloat64( m_localOffset.y ),
        TBase::TKindTraits::ToFloat64( m_localOffset.z ) );
    const MATH::CTVector3D< Float64 > naturalCom64 = offset64 + ( rotMat64 * innerCom64 );

    MATH::CTVector3D< Float64 > finalCom64 = naturalCom64;
    if ( m_hasComOffset )
    {
        const MATH::CTVector3D< Float64 > comShift64(
            TBase::TKindTraits::ToFloat64( m_comOffset.x ),
            TBase::TKindTraits::ToFloat64( m_comOffset.y ),
            TBase::TKindTraits::ToFloat64( m_comOffset.z ) );
        finalCom64 = naturalCom64 + comShift64;
        /* Shift inertia from natural COM to the decorated COM (parallel-axis theorem) */
        inertia64 = CMassPropertiesFunctions::ShiftInertiaFloat64( inertia64, mass64, comShift64 );
    }

    MATH::CTVector3D< Float64 > principalDiag64;
    MATH::CTQuaternion< Float64 > principalRot64;
    CMassPropertiesFunctions::ComputePrincipalFrameFloat64( inertia64, principalDiag64, principalRot64 );

    scaled64.m_mass = mass64;
    scaled64.m_centreOfMass = finalCom64;
    scaled64.m_inertia = inertia64;
    scaled64.m_principalInertia = principalDiag64;
    scaled64.m_principalRotation = principalRot64;

    TMassProps converted;
    CMassPropertiesFunctions::ConvertMassProperties( scaled64, converted );
    TBase::SetUnitMassProperties( converted );

    TBase::SetCookedFormatVersion( TBase::CurrentCookedFormatVersion );
    UInt32 flags = PHYSICSSHAPEFLAG_HAS_COOKED_DATA;
    if ( m_innerShape->IsDegenerateFallback() )
        flags |= PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK;
    TBase::SetFlags( flags );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsDecoratedShape< T >::IsConvex( void ) const
{
    return !m_innerShape.IsNULL() && m_innerShape->IsConvex();
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsDecoratedShape< T >::SupportsDynamicBody( void ) const
{
    return !m_innerShape.IsNULL() && m_innerShape->SupportsDynamicBody();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CORE::CICloneable*
CTPhysicsDecoratedShape< T >::Clone( void ) const
{GUCEF_TRACE;

    // GUCEF_ALLOC_JUSTIFIED: CICloneable::Clone contract
    return GUCEF_NEW CTPhysicsDecoratedShape< T >( *this );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const CORE::CString&
CTPhysicsDecoratedShape< T >::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName( CORE::CString( "GUCEF::PHYSICS::CTPhysicsDecoratedShape<" ) + TBase::TKindTraits::GetKindName() + ">" );
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsDecoratedShape< T >::Serialize( CORE::CDataNode& domRootNode,
                                          const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( m_innerShape.IsNULL() || !TBase::SerializeBase( domRootNode, settings ) )
        return false;

    if ( !TBase::WriteScalar( domRootNode, "uniformScale", m_uniformScale ) ||
         !domRootNode.SetAttribute( CORE::CString( "hasComOffset" ), m_hasComOffset ) )
    {
        return false;
    }

    CORE::CDataNode* offsetNode = domRootNode.FindOrAddChild( "localOffset", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* rotNode = domRootNode.FindOrAddChild( "localRotation", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* comNode = domRootNode.FindOrAddChild( "comOffset", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* innerNode = domRootNode.FindOrAddChild( "innerShape", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == offsetNode || GUCEF_NULL == rotNode || GUCEF_NULL == comNode || GUCEF_NULL == innerNode )
        return false;

    offsetNode->SetName( "localOffset" );
    rotNode->SetName( "localRotation" );
    comNode->SetName( "comOffset" );
    innerNode->SetName( "innerShape" );

    return m_localOffset.Serialize( *offsetNode, settings ) &&
           m_localRotation.Serialize( *rotNode, settings ) &&
           m_comOffset.Serialize( *comNode, settings ) &&
           m_innerShape->Serialize( *innerNode, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsDecoratedShape< T >::Deserialize( const CORE::CDataNode& domRootNode,
                                            const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    T parsedScale = TBase::TMathTraits::One();
    if ( !TBase::ReadScalar( domRootNode, "uniformScale", parsedScale ) || !( parsedScale > TBase::TMathTraits::Zero() ) )
        return false;

    bool parsedHasComOffset = false;
    const CORE::CDataNode::TKeyValuePair* hasComAttr = domRootNode.GetAttribute( "hasComOffset" );
    if ( GUCEF_NULL != hasComAttr )
        parsedHasComOffset = hasComAttr->second.AsBool( false );

    const CORE::CDataNode* offsetNode = domRootNode.FindChild( "localOffset" );
    const CORE::CDataNode* rotNode = domRootNode.FindChild( "localRotation" );
    const CORE::CDataNode* comNode = domRootNode.FindChild( "comOffset" );
    const CORE::CDataNode* innerNode = domRootNode.FindChild( "innerShape" );
    if ( GUCEF_NULL == offsetNode || GUCEF_NULL == rotNode || GUCEF_NULL == comNode || GUCEF_NULL == innerNode )
        return false;

    TVector3 parsedOffset;
    TQuat parsedRot;
    TVector3 parsedComOffset;
    if ( !parsedOffset.Deserialize( *offsetNode, settings ) ||
         !parsedRot.Deserialize( *rotNode, settings ) ||
         !parsedComOffset.Deserialize( *comNode, settings ) )
    {
        return false;
    }

    TPhysicsShapePtr parsedInner = TBase::CreateFromDataNode( *innerNode, settings );
    if ( parsedInner.IsNULL() )
        return false;

    if ( !TBase::DeserializeBase( domRootNode, settings ) )
        return false;

    m_innerShape = parsedInner;
    m_localOffset = parsedOffset;
    m_localRotation = parsedRot.Normalized();
    m_uniformScale = parsedScale;
    m_comOffset = parsedComOffset;
    m_hasComOffset = parsedHasComOffset;

    if ( !TBase::IsCookedDataCurrent() )
        RecomputeDerived();

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsDecoratedShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsDecoratedShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsDecoratedShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
