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

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#include "gucefPHYSICS_CPhysicsStateHasher.h"
#define GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H
#endif /* GUCEF_PHYSICS_CPHYSICSSTATEHASHER_H ? */

#include "gucefPHYSICS_CTPhysicsArticulation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL SPATIAL HELPERS                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsArticulation< T, TPosition >::CTPhysicsArticulation( void )
    : m_baseTransform()
    , m_links()
    , m_q()
    , m_qd()
    , m_qdd()
    , m_tau()
    , m_driveTargetPos()
    , m_driveTargetVel()
    , m_totalDofs( 0U )
{
}

template < typename T, typename TPosition >
CTPhysicsArticulation< T, TPosition >::~CTPhysicsArticulation()
{
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::Clear( void )
{
    m_links.clear();
    m_q.clear();
    m_qd.clear();
    m_qdd.clear();
    m_tau.clear();
    m_driveTargetPos.clear();
    m_driveTargetVel.clear();
    m_totalDofs = 0U;
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::SetBaseTransform( const TTransform& worldTransform )
{
    m_baseTransform = worldTransform;
    UpdateKinematics();
}

template < typename T, typename TPosition >
T
CTPhysicsArticulation< T, TPosition >::GetDofCountForType( TPhysicsArticulationJointType type )
{
    switch ( type )
    {
        case ARTICULATIONJOINT_FIXED:     return TMathTraits::FromInt32( 0 );
        case ARTICULATIONJOINT_REVOLUTE:  return TMathTraits::FromInt32( 1 );
        case ARTICULATIONJOINT_PRISMATIC: return TMathTraits::FromInt32( 1 );
        case ARTICULATIONJOINT_SPHERICAL: return TMathTraits::FromInt32( 3 );
        default:                          return TMathTraits::FromInt32( 0 );
    }
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::BuildRigidInertia( const TLinkDesc& desc, SSpatialMat& outI )
{
    outI.SetZero();
    const T m = desc.m_mass;
    const TVector3& c = desc.m_centerOfMass;
    const T cSq = c.Dot( c );
    const T* Ic = desc.m_inertiaAtCom.GetData();

    /* Io = I_com + m * ( (c.c) I_3 - c c^T ) */
    T Io[ 9 ];
    Io[ 0 ] = Ic[ 0 ] + m * ( cSq - c.x * c.x );
    Io[ 1 ] = Ic[ 1 ] - m * ( c.y * c.x );
    Io[ 2 ] = Ic[ 2 ] - m * ( c.z * c.x );
    Io[ 3 ] = Ic[ 3 ] - m * ( c.x * c.y );
    Io[ 4 ] = Ic[ 4 ] + m * ( cSq - c.y * c.y );
    Io[ 5 ] = Ic[ 5 ] - m * ( c.z * c.y );
    Io[ 6 ] = Ic[ 6 ] - m * ( c.x * c.z );
    Io[ 7 ] = Ic[ 7 ] - m * ( c.y * c.z );
    Io[ 8 ] = Ic[ 8 ] + m * ( cSq - c.z * c.z );

    /* Upper-left 3x3: Io (column-major stored as row-major in 6x6 outI) */
    for ( UInt32 r = 0; r < 3U; ++r )
        for ( UInt32 col = 0; col < 3U; ++col )
            outI.m[ r * 6U + col ] = Io[ col * 3U + r ];

    /* Upper-right 3x3: m * [c]_x */
    const T z = TMathTraits::Zero();
    outI.m[ 0 * 6U + 3 ] = z;        outI.m[ 0 * 6U + 4 ] = -m * c.z; outI.m[ 0 * 6U + 5 ] = m * c.y;
    outI.m[ 1 * 6U + 3 ] = m * c.z;  outI.m[ 1 * 6U + 4 ] = z;        outI.m[ 1 * 6U + 5 ] = -m * c.x;
    outI.m[ 2 * 6U + 3 ] = -m * c.y; outI.m[ 2 * 6U + 4 ] = m * c.x;  outI.m[ 2 * 6U + 5 ] = z;

    /* Lower-left 3x3: -m * [c]_x = (m * [c]_x)^T */
    for ( UInt32 r = 0; r < 3U; ++r )
        for ( UInt32 col = 0; col < 3U; ++col )
            outI.m[ ( r + 3U ) * 6U + col ] = outI.m[ col * 6U + ( r + 3U ) ];

    /* Lower-right 3x3: m * I_3 */
    outI.m[ 3 * 6U + 3 ] = m;
    outI.m[ 4 * 6U + 4 ] = m;
    outI.m[ 5 * 6U + 5 ] = m;
}

template < typename T, typename TPosition >
typename CTPhysicsArticulation< T, TPosition >::SSpatialVec
CTPhysicsArticulation< T, TPosition >::CrossMotion( const SSpatialVec& a, const SSpatialVec& b )
{
    return SSpatialVec( a.ang.Cross( b.ang ), a.ang.Cross( b.lin ) + a.lin.Cross( b.ang ) );
}

template < typename T, typename TPosition >
typename CTPhysicsArticulation< T, TPosition >::SSpatialVec
CTPhysicsArticulation< T, TPosition >::CrossForce( const SSpatialVec& a, const SSpatialVec& f )
{
    return SSpatialVec( a.ang.Cross( f.ang ) + a.lin.Cross( f.lin ), a.ang.Cross( f.lin ) );
}

template < typename T, typename TPosition >
typename CTPhysicsArticulation< T, TPosition >::SSpatialVec
CTPhysicsArticulation< T, TPosition >::MulMatVec( const SSpatialMat& M, const SSpatialVec& x )
{
    const T v[ 6 ] = { x.ang.x, x.ang.y, x.ang.z, x.lin.x, x.lin.y, x.lin.z };
    T r[ 6 ];
    for ( UInt32 row = 0; row < 6U; ++row )
    {
        T s = TMathTraits::Zero();
        const UInt32 base = row * 6U;
        for ( UInt32 col = 0; col < 6U; ++col )
            s += M.m[ base + col ] * v[ col ];
        r[ row ] = s;
    }
    return SSpatialVec( TVector3( r[ 0 ], r[ 1 ], r[ 2 ] ), TVector3( r[ 3 ], r[ 4 ], r[ 5 ] ) );
}

template < typename T, typename TPosition >
typename CTPhysicsArticulation< T, TPosition >::SSpatialVec
CTPhysicsArticulation< T, TPosition >::TransformMotion( const TMatrix3& E, const TVector3& r, const SSpatialVec& x )
{
    /* X * [w; v] = [ E*w ; E*(v - r x w) ] */
    return SSpatialVec( E * x.ang, E * ( x.lin - r.Cross( x.ang ) ) );
}

template < typename T, typename TPosition >
typename CTPhysicsArticulation< T, TPosition >::SSpatialVec
CTPhysicsArticulation< T, TPosition >::TransformForceTranspose( const TMatrix3& E, const TVector3& r, const SSpatialVec& f )
{
    /* X^T * [tau; force] = [ E^T*tau + r x (E^T*force) ; E^T*force ] */
    const TMatrix3 Et = E.Transposed();
    const TVector3 fp = Et * f.lin;
    const TVector3 tp = Et * f.ang + r.Cross( fp );
    return SSpatialVec( tp, fp );
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::TransformInertiaTranspose( const TMatrix3& E, const TVector3& r, const SSpatialMat& Ia, SSpatialMat& outParentI )
{
    /* Compute X^T * Ia * X by applying operator to the 6 standard basis vectors */
    for ( UInt32 col = 0; col < 6U; ++col )
    {
        T e[ 6 ];
        for ( UInt32 k = 0; k < 6U; ++k ) e[ k ] = ( k == col ) ? TMathTraits::One() : TMathTraits::Zero();
        const SSpatialVec basis( TVector3( e[ 0 ], e[ 1 ], e[ 2 ] ), TVector3( e[ 3 ], e[ 4 ], e[ 5 ] ) );
        const SSpatialVec childM = TransformMotion( E, r, basis );
        const SSpatialVec childF = MulMatVec( Ia, childM );
        const SSpatialVec parentF = TransformForceTranspose( E, r, childF );
        outParentI.m[ 0 * 6U + col ] += parentF.ang.x;
        outParentI.m[ 1 * 6U + col ] += parentF.ang.y;
        outParentI.m[ 2 * 6U + col ] += parentF.ang.z;
        outParentI.m[ 3 * 6U + col ] += parentF.lin.x;
        outParentI.m[ 4 * 6U + col ] += parentF.lin.y;
        outParentI.m[ 5 * 6U + col ] += parentF.lin.z;
    }
}

template < typename T, typename TPosition >
bool
CTPhysicsArticulation< T, TPosition >::InvertSmallMatrix( const T* mat, UInt32 n, T* outInv )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T eps = CTPhysicsKindTraits< T >::FromFloat64( 1e-12 );

    if ( n == 1U )
    {
        const T d = mat[ 0 ];
        const T absD = ( d < zero ) ? -d : d;
        if ( absD <= eps )
        {
            outInv[ 0 ] = zero;
            return false;
        }
        outInv[ 0 ] = one / d;
        return true;
    }

    if ( n == 3U )
    {
        const T a00 = mat[ 0 ], a01 = mat[ 1 ], a02 = mat[ 2 ];
        const T a10 = mat[ 3 ], a11 = mat[ 4 ], a12 = mat[ 5 ];
        const T a20 = mat[ 6 ], a21 = mat[ 7 ], a22 = mat[ 8 ];

        const T c00 = a11 * a22 - a12 * a21;
        const T c01 = a12 * a20 - a10 * a22;
        const T c02 = a10 * a21 - a11 * a20;
        const T det = a00 * c00 + a01 * c01 + a02 * c02;
        const T absDet = ( det < zero ) ? -det : det;
        if ( absDet <= eps )
        {
            for ( UInt32 k = 0; k < 9U; ++k ) outInv[ k ] = zero;
            return false;
        }
        const T invDet = one / det;
        outInv[ 0 ] = c00 * invDet;
        outInv[ 1 ] = ( a02 * a21 - a01 * a22 ) * invDet;
        outInv[ 2 ] = ( a01 * a12 - a02 * a11 ) * invDet;
        outInv[ 3 ] = c01 * invDet;
        outInv[ 4 ] = ( a00 * a22 - a02 * a20 ) * invDet;
        outInv[ 5 ] = ( a02 * a10 - a00 * a12 ) * invDet;
        outInv[ 6 ] = c02 * invDet;
        outInv[ 7 ] = ( a01 * a20 - a00 * a21 ) * invDet;
        outInv[ 8 ] = ( a00 * a11 - a01 * a10 ) * invDet;
        return true;
    }

    return false;
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::UpdateJointAxesAndTransform( SLinkData& link, const T* q )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    TVector3 axis = link.desc.m_joint.m_axis;
    const T lenSq = axis.GetSquaredLength();
    if ( lenSq > zero )
        axis = axis * ( one / TMathTraits::Sqrt( lenSq ) );
    else
        axis = TVector3( zero, zero, one );

    MATH::CTDirectionVector3D< T > axisDir = MATH::CTDirectionVector3D< T >::FromNormalized( axis );
    TQuat qJoint = TQuat::Identity();
    link.transP2C = link.desc.m_joint.m_parentOffset;

    for ( UInt32 k = 0; k < 3U; ++k )
    {
        link.S[ k ] = TVector3();
        link.Slin[ k ] = TVector3();
    }

    switch ( link.desc.m_joint.m_type )
    {
        case ARTICULATIONJOINT_FIXED:
            break;

        case ARTICULATIONJOINT_REVOLUTE:
            qJoint = TQuat::FromAxisAngle( axisDir, MATH::CTRadian< T >( q[ 0 ] ) );
            link.S[ 0 ] = axis;
            break;

        case ARTICULATIONJOINT_PRISMATIC:
            link.transP2C = link.desc.m_joint.m_parentOffset + link.desc.m_joint.m_parentRotation.Rotate( axis * q[ 0 ] );
            link.Slin[ 0 ] = axis;
            break;

        case ARTICULATIONJOINT_SPHERICAL:
            qJoint = link.jointQuat;
            link.S[ 0 ] = TVector3( one, zero, zero );
            link.S[ 1 ] = TVector3( zero, one, zero );
            link.S[ 2 ] = TVector3( zero, zero, one );
            break;

        default:
            break;
    }

    /* Rotation from child frame to parent frame: R_c2p = R_parentJoint * R_joint */
    const TQuat qC2P = link.desc.m_joint.m_parentRotation * qJoint;
    /* E = R_p2c = R_c2p^T maps parent vectors to child vectors */
    link.rotP2C = TMatrix3::FromQuaternion( qC2P.Conjugate() );
}

template < typename T, typename TPosition >
Int32
CTPhysicsArticulation< T, TPosition >::AddLink( const TLinkDesc& desc )
{
    const Int32 idx = static_cast< Int32 >( m_links.size() );
    if ( desc.m_parentIndex < -1 || desc.m_parentIndex >= idx )
        return -1;

    SLinkData link;
    link.desc = desc;
    link.dofOffset = m_totalDofs;
    switch ( desc.m_joint.m_type )
    {
        case ARTICULATIONJOINT_FIXED:     link.dofCount = 0U; break;
        case ARTICULATIONJOINT_REVOLUTE:  link.dofCount = 1U; break;
        case ARTICULATIONJOINT_PRISMATIC: link.dofCount = 1U; break;
        case ARTICULATIONJOINT_SPHERICAL: link.dofCount = 3U; break;
        default:                          link.dofCount = 0U; break;
    }
    link.jointQuat = TQuat::Identity();
    BuildRigidInertia( desc, link.I0 );
    link.IA.SetZero();
    for ( UInt32 k = 0; k < 9U; ++k ) link.Dinv[ k ] = TMathTraits::Zero();
    for ( UInt32 k = 0; k < 3U; ++k ) link.u[ k ] = TMathTraits::Zero();

    m_links.push_back( link );
    m_totalDofs += link.dofCount;
    m_q.resize( static_cast< size_t >( m_totalDofs ), TMathTraits::Zero() );
    m_qd.resize( static_cast< size_t >( m_totalDofs ), TMathTraits::Zero() );
    m_qdd.resize( static_cast< size_t >( m_totalDofs ), TMathTraits::Zero() );
    m_tau.resize( static_cast< size_t >( m_totalDofs ), TMathTraits::Zero() );
    m_driveTargetPos.resize( static_cast< size_t >( m_totalDofs ), TMathTraits::Zero() );
    m_driveTargetVel.resize( static_cast< size_t >( m_totalDofs ), TMathTraits::Zero() );

    UpdateKinematics();
    return idx;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsArticulation< T, TPosition >::GetLinkDofOffset( UInt32 linkIndex ) const
{
    return ( linkIndex < GetLinkCount() ) ? m_links[ linkIndex ].dofOffset : 0U;
}

template < typename T, typename TPosition >
UInt32
CTPhysicsArticulation< T, TPosition >::GetLinkDofCount( UInt32 linkIndex ) const
{
    return ( linkIndex < GetLinkCount() ) ? m_links[ linkIndex ].dofCount : 0U;
}

template < typename T, typename TPosition >
T
CTPhysicsArticulation< T, TPosition >::GetJointPosition( UInt32 linkIndex, UInt32 dof ) const
{
    if ( linkIndex >= GetLinkCount() || dof >= m_links[ linkIndex ].dofCount )
        return TMathTraits::Zero();
    return m_q[ m_links[ linkIndex ].dofOffset + dof ];
}

template < typename T, typename TPosition >
T
CTPhysicsArticulation< T, TPosition >::GetJointVelocity( UInt32 linkIndex, UInt32 dof ) const
{
    if ( linkIndex >= GetLinkCount() || dof >= m_links[ linkIndex ].dofCount )
        return TMathTraits::Zero();
    return m_qd[ m_links[ linkIndex ].dofOffset + dof ];
}

template < typename T, typename TPosition >
T
CTPhysicsArticulation< T, TPosition >::GetJointAcceleration( UInt32 linkIndex, UInt32 dof ) const
{
    if ( linkIndex >= GetLinkCount() || dof >= m_links[ linkIndex ].dofCount )
        return TMathTraits::Zero();
    return m_qdd[ m_links[ linkIndex ].dofOffset + dof ];
}

template < typename T, typename TPosition >
typename CTPhysicsArticulation< T, TPosition >::TQuat
CTPhysicsArticulation< T, TPosition >::GetLinkLocalRotation( UInt32 linkIndex ) const
{
    if ( linkIndex >= GetLinkCount() )
        return TQuat::Identity();
    const SLinkData& link = m_links[ linkIndex ];
    if ( ARTICULATIONJOINT_SPHERICAL == link.desc.m_joint.m_type )
        return link.jointQuat;
    if ( ARTICULATIONJOINT_REVOLUTE == link.desc.m_joint.m_type )
    {
        const T zero = TMathTraits::Zero();
        const T one = TMathTraits::One();
        TVector3 axis = link.desc.m_joint.m_axis;
        const T lenSq = axis.GetSquaredLength();
        axis = ( lenSq > zero ) ? ( axis * ( one / TMathTraits::Sqrt( lenSq ) ) ) : TVector3( zero, zero, one );
        return TQuat::FromAxisAngle( MATH::CTDirectionVector3D< T >::FromNormalized( axis ), MATH::CTRadian< T >( m_q[ link.dofOffset ] ) );
    }
    return TQuat::Identity();
}

template < typename T, typename TPosition >
const typename CTPhysicsArticulation< T, TPosition >::TTransform&
CTPhysicsArticulation< T, TPosition >::GetLinkWorldTransform( UInt32 linkIndex ) const
{
    if ( linkIndex < GetLinkCount() )
        return m_links[ linkIndex ].worldTransform;
    return m_baseTransform;
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::SetJointPosition( UInt32 linkIndex, const T& value, UInt32 dof )
{
    if ( linkIndex >= GetLinkCount() || dof >= m_links[ linkIndex ].dofCount )
        return;
    SLinkData& link = m_links[ linkIndex ];
    m_q[ link.dofOffset + dof ] = value;
    if ( ARTICULATIONJOINT_SPHERICAL == link.desc.m_joint.m_type )
    {
        const T rx = m_q[ link.dofOffset + 0U ];
        const T ry = m_q[ link.dofOffset + 1U ];
        const T rz = m_q[ link.dofOffset + 2U ];
        const TVector3 rv( rx, ry, rz );
        const T ang = rv.GetLength();
        if ( ang > CTPhysicsKindTraits< T >::FromFloat64( 1e-8 ) )
            link.jointQuat = TQuat::FromAxisAngle( MATH::CTDirectionVector3D< T >::FromNormalized( rv * ( TMathTraits::One() / ang ) ), MATH::CTRadian< T >( ang ) );
        else
            link.jointQuat = TQuat::Identity();
    }
    UpdateKinematics();
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::SetJointVelocity( UInt32 linkIndex, const T& value, UInt32 dof )
{
    if ( linkIndex >= GetLinkCount() || dof >= m_links[ linkIndex ].dofCount )
        return;
    m_qd[ m_links[ linkIndex ].dofOffset + dof ] = value;
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::SetJointTorque( UInt32 linkIndex, const T& torque, UInt32 dof )
{
    if ( linkIndex >= GetLinkCount() || dof >= m_links[ linkIndex ].dofCount )
        return;
    m_tau[ m_links[ linkIndex ].dofOffset + dof ] = torque;
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::SetJointDriveTarget( UInt32 linkIndex, const T& targetPos, const T& targetVel, UInt32 dof )
{
    if ( linkIndex >= GetLinkCount() || dof >= m_links[ linkIndex ].dofCount )
        return;
    const UInt32 off = m_links[ linkIndex ].dofOffset + dof;
    m_driveTargetPos[ off ] = targetPos;
    m_driveTargetVel[ off ] = targetVel;
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::SetJointDriveGains( UInt32 linkIndex, const T& stiffness, const T& damping, const T& maxForce, UInt32 dof )
{
    if ( linkIndex >= GetLinkCount() || dof >= 3U )
        return;
    m_links[ linkIndex ].desc.m_joint.m_stiffness[ dof ] = stiffness;
    m_links[ linkIndex ].desc.m_joint.m_damping[ dof ] = damping;
    m_links[ linkIndex ].desc.m_joint.m_maxForce[ dof ] = maxForce;
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::SetLinkExternalWrench( UInt32 linkIndex, const TVector3& torqueWorld, const TVector3& forceWorld )
{
    if ( linkIndex >= GetLinkCount() )
        return;
    m_links[ linkIndex ].extWrench = SSpatialVec( torqueWorld, forceWorld );
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::ClearExternalWrenches( void )
{
    for ( size_t i = 0; i < m_links.size(); ++i )
        m_links[ i ].extWrench = SSpatialVec();
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::ClearJointTorques( void )
{
    const T z = TMathTraits::Zero();
    for ( size_t i = 0; i < m_tau.size(); ++i )
        m_tau[ i ] = z;
}

template < typename T, typename TPosition >
void
CTPhysicsArticulation< T, TPosition >::UpdateKinematics( void )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    for ( size_t i = 0; i < m_links.size(); ++i )
    {
        SLinkData& link = m_links[ i ];
        const T* qPtr = ( link.dofCount > 0U ) ? &m_q[ link.dofOffset ] : GUCEF_NULL;
        UpdateJointAxesAndTransform( link, qPtr );

        const TTransform& parentXf = ( link.desc.m_parentIndex >= 0 )
            ? m_links[ static_cast< size_t >( link.desc.m_parentIndex ) ].worldTransform
            : m_baseTransform;

        TQuat qLocal = TQuat::Identity();
        if ( ARTICULATIONJOINT_SPHERICAL == link.desc.m_joint.m_type )
        {
            qLocal = link.jointQuat;
        }
        else if ( ARTICULATIONJOINT_REVOLUTE == link.desc.m_joint.m_type && link.dofCount > 0U )
        {
            TVector3 axis = link.desc.m_joint.m_axis;
            const T lenSq = axis.GetSquaredLength();
            axis = ( lenSq > zero ) ? ( axis * ( one / TMathTraits::Sqrt( lenSq ) ) ) : TVector3( zero, zero, one );
            qLocal = TQuat::FromAxisAngle( MATH::CTDirectionVector3D< T >::FromNormalized( axis ), MATH::CTRadian< T >( m_q[ link.dofOffset ] ) );
        }

        const TQuat qRel = link.desc.m_joint.m_parentRotation * qLocal;
        const MATH::CTVector3D< TPosition > pOff(
            static_cast< TPosition >( link.transP2C.x ),
            static_cast< TPosition >( link.transP2C.y ),
            static_cast< TPosition >( link.transP2C.z ) );
        const MATH::CTQuaternion< TPosition > parentQPos = MATH::CTQuaternion< TPosition >::FromXYZW(
            static_cast< TPosition >( parentXf.rotation.x ),
            static_cast< TPosition >( parentXf.rotation.y ),
            static_cast< TPosition >( parentXf.rotation.z ),
            static_cast< TPosition >( parentXf.rotation.w ) );
        link.worldTransform.position = parentXf.position + parentQPos.Rotate( pOff );
        link.worldTransform.rotation = ( parentXf.rotation * qRel ).Normalized();
    }
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsArticulation< T, TPosition >::Step( const T& dt, const TVector3& gravity )
{
    const T zero = TMathTraits::Zero();
    const T one = TMathTraits::One();
    const T half = one / TMathTraits::FromInt32( 2 );
    if ( dt <= zero )
        return PHYSICSRESULT_SUCCESS;

    const UInt32 n = GetLinkCount();
    if ( 0U == n )
        return PHYSICSRESULT_SUCCESS;

    /* Base spatial acceleration encodes gravity: a_base = [0; -g] */
    const TMatrix3 baseR = TMatrix3::FromQuaternion( m_baseTransform.rotation.Conjugate() );
    const SSpatialVec aBase( TVector3(), baseR * ( -gravity ) );

    /* Pass 1: Outward kinematics, spatial velocity, Coriolis bias, rigid inertia & bias force */
    for ( UInt32 i = 0; i < n; ++i )
    {
        SLinkData& link = m_links[ i ];
        const T* qPtr = ( link.dofCount > 0U ) ? &m_q[ link.dofOffset ] : GUCEF_NULL;
        UpdateJointAxesAndTransform( link, qPtr );

        SSpatialVec vJ;
        for ( UInt32 d = 0; d < link.dofCount; ++d )
        {
            const T qd = m_qd[ link.dofOffset + d ];
            vJ.ang += link.S[ d ] * qd;
            vJ.lin += link.Slin[ d ] * qd;
        }

        if ( link.desc.m_parentIndex < 0 )
        {
            link.v = vJ;
            link.c = SSpatialVec();
        }
        else
        {
            const SLinkData& parent = m_links[ static_cast< size_t >( link.desc.m_parentIndex ) ];
            const SSpatialVec vP = TransformMotion( link.rotP2C, link.transP2C, parent.v );
            link.v = SSpatialVec( vP.ang + vJ.ang, vP.lin + vJ.lin );
            link.c = CrossMotion( link.v, vJ );
        }

        link.IA = link.I0;
        const SSpatialVec Iv = MulMatVec( link.I0, link.v );
        link.pA = CrossForce( link.v, Iv );

        /* Subtract external wrench expressed in link frame */
        const TTransform& parentXf = ( link.desc.m_parentIndex >= 0 )
            ? m_links[ static_cast< size_t >( link.desc.m_parentIndex ) ].worldTransform
            : m_baseTransform;
        const TQuat qRel = link.desc.m_joint.m_parentRotation * GetLinkLocalRotation( i );
        const TQuat qWorld = ( parentXf.rotation * qRel ).Normalized();
        const TMatrix3 Rw2l = TMatrix3::FromQuaternion( qWorld.Conjugate() );
        link.pA.ang -= Rw2l * link.extWrench.ang;
        link.pA.lin -= Rw2l * link.extWrench.lin;
    }

    /* Pass 2: Inward articulated-body inertia and bias-force accumulation */
    for ( Int32 i = static_cast< Int32 >( n ) - 1; i >= 0; --i )
    {
        SLinkData& link = m_links[ static_cast< size_t >( i ) ];
        const UInt32 dof = link.dofCount;

        if ( dof > 0U )
        {
            T Dmat[ 9 ];
            for ( UInt32 k = 0; k < 9U; ++k ) Dmat[ k ] = zero;

            for ( UInt32 d = 0; d < dof; ++d )
            {
                const SSpatialVec sCol( link.S[ d ], link.Slin[ d ] );
                link.U[ d ] = MulMatVec( link.IA, sCol );
            }
            for ( UInt32 r = 0; r < dof; ++r )
            {
                for ( UInt32 c = 0; c < dof; ++c )
                {
                    T val = link.S[ r ].Dot( link.U[ c ].ang ) + link.Slin[ r ].Dot( link.U[ c ].lin );
                    if ( r == c )
                        val += link.desc.m_joint.m_armature[ r ];
                    Dmat[ r * dof + c ] = val;
                }
            }
            InvertSmallMatrix( Dmat, dof, link.Dinv );

            /* Generalized force = explicit tau + PD drive torque - damping/friction - S^T * pA */
            for ( UInt32 d = 0; d < dof; ++d )
            {
                const UInt32 off = link.dofOffset + d;
                T driveTau = zero;
                const T kp = link.desc.m_joint.m_stiffness[ d ];
                const T kd = link.desc.m_joint.m_damping[ d ];
                if ( kp > zero || kd > zero )
                {
                    driveTau = kp * ( m_driveTargetPos[ off ] - m_q[ off ] )
                             + kd * ( m_driveTargetVel[ off ] - m_qd[ off ] );
                    const T maxF = link.desc.m_joint.m_maxForce[ d ];
                    if ( driveTau > maxF ) driveTau = maxF;
                    if ( driveTau < -maxF ) driveTau = -maxF;
                }

                /* Viscous joint friction */
                const T fricTau = -link.desc.m_joint.m_friction[ d ] * m_qd[ off ];
                const T biasDot = link.S[ d ].Dot( link.pA.ang ) + link.Slin[ d ].Dot( link.pA.lin );
                link.u[ d ] = ( m_tau[ off ] + driveTau + fricTau ) - biasDot;
            }

            if ( link.desc.m_parentIndex >= 0 )
            {
                /* Ia = IA - U * D^-1 * U^T */
                SSpatialMat Ia = link.IA;
                for ( UInt32 r = 0; r < dof; ++r )
                {
                    for ( UInt32 c = 0; c < dof; ++c )
                    {
                        const T dinv = link.Dinv[ r * dof + c ];
                        const T ur[ 6 ] = { link.U[ r ].ang.x, link.U[ r ].ang.y, link.U[ r ].ang.z,
                                            link.U[ r ].lin.x, link.U[ r ].lin.y, link.U[ r ].lin.z };
                        const T uc[ 6 ] = { link.U[ c ].ang.x, link.U[ c ].ang.y, link.U[ c ].ang.z,
                                            link.U[ c ].lin.x, link.U[ c ].lin.y, link.U[ c ].lin.z };
                        for ( UInt32 rr = 0; rr < 6U; ++rr )
                            for ( UInt32 cc = 0; cc < 6U; ++cc )
                                Ia.m[ rr * 6U + cc ] -= ur[ rr ] * dinv * uc[ cc ];
                    }
                }

                /* pa = pA + Ia * c + U * D^-1 * u */
                SSpatialVec pa = link.pA;
                const SSpatialVec Iac = MulMatVec( Ia, link.c );
                pa.ang += Iac.ang;
                pa.lin += Iac.lin;
                for ( UInt32 r = 0; r < dof; ++r )
                {
                    T du = zero;
                    for ( UInt32 c = 0; c < dof; ++c )
                        du += link.Dinv[ r * dof + c ] * link.u[ c ];
                    pa.ang += link.U[ r ].ang * du;
                    pa.lin += link.U[ r ].lin * du;
                }

                SLinkData& parent = m_links[ static_cast< size_t >( link.desc.m_parentIndex ) ];
                TransformInertiaTranspose( link.rotP2C, link.transP2C, Ia, parent.IA );
                const SSpatialVec pf = TransformForceTranspose( link.rotP2C, link.transP2C, pa );
                parent.pA.ang += pf.ang;
                parent.pA.lin += pf.lin;
            }
        }
        else if ( link.desc.m_parentIndex >= 0 )
        {
            SSpatialVec pa = link.pA;
            const SSpatialVec Iac = MulMatVec( link.IA, link.c );
            pa.ang += Iac.ang;
            pa.lin += Iac.lin;
            SLinkData& parent = m_links[ static_cast< size_t >( link.desc.m_parentIndex ) ];
            TransformInertiaTranspose( link.rotP2C, link.transP2C, link.IA, parent.IA );
            const SSpatialVec pf = TransformForceTranspose( link.rotP2C, link.transP2C, pa );
            parent.pA.ang += pf.ang;
            parent.pA.lin += pf.lin;
        }
    }

    /* Pass 3: Outward acceleration solve + semi-implicit integration */
    for ( UInt32 i = 0; i < n; ++i )
    {
        SLinkData& link = m_links[ i ];
        const SSpatialVec parentA = ( link.desc.m_parentIndex >= 0 )
            ? m_links[ static_cast< size_t >( link.desc.m_parentIndex ) ].a
            : aBase;
        const SSpatialVec aPrime = TransformMotion( link.rotP2C, link.transP2C, parentA );
        const SSpatialVec aBias( aPrime.ang + link.c.ang, aPrime.lin + link.c.lin );

        const UInt32 dof = link.dofCount;
        link.a = aBias;

        if ( dof > 0U )
        {
            T rhs[ 3 ] = { zero, zero, zero };
            for ( UInt32 d = 0; d < dof; ++d )
                rhs[ d ] = link.u[ d ] - ( link.U[ d ].ang.Dot( aBias.ang ) + link.U[ d ].lin.Dot( aBias.lin ) );

            for ( UInt32 d = 0; d < dof; ++d )
            {
                T qdd = zero;
                for ( UInt32 c = 0; c < dof; ++c )
                    qdd += link.Dinv[ d * dof + c ] * rhs[ c ];
                const UInt32 off = link.dofOffset + d;
                m_qdd[ off ] = qdd;
                link.a.ang += link.S[ d ] * qdd;
                link.a.lin += link.Slin[ d ] * qdd;

                T qdNew = m_qd[ off ] + qdd * dt;
                T qNew = m_q[ off ] + qdNew * dt;

                if ( link.desc.m_joint.m_hasLimits[ d ] )
                {
                    if ( qNew < link.desc.m_joint.m_lowerLimit[ d ] )
                    {
                        qNew = link.desc.m_joint.m_lowerLimit[ d ];
                        if ( qdNew < zero ) qdNew = zero;
                    }
                    if ( qNew > link.desc.m_joint.m_upperLimit[ d ] )
                    {
                        qNew = link.desc.m_joint.m_upperLimit[ d ];
                        if ( qdNew > zero ) qdNew = zero;
                    }
                }
                m_qd[ off ] = qdNew;
                m_q[ off ] = qNew;
            }

            if ( ARTICULATIONJOINT_SPHERICAL == link.desc.m_joint.m_type )
            {
                const T wx = m_qd[ link.dofOffset + 0U ];
                const T wy = m_qd[ link.dofOffset + 1U ];
                const T wz = m_qd[ link.dofOffset + 2U ];
                const TQuat wq = TQuat::FromXYZW( wx, wy, wz, zero );
                const TQuat prod = wq * link.jointQuat;
                const T sHalf = dt * half;
                const TQuat dq = TQuat::FromXYZW( prod.x * sHalf, prod.y * sHalf, prod.z * sHalf, prod.w * sHalf );
                link.jointQuat = TQuat::FromXYZW( link.jointQuat.x + dq.x,
                                                  link.jointQuat.y + dq.y,
                                                  link.jointQuat.z + dq.z,
                                                  link.jointQuat.w + dq.w ).Normalized();
            }
        }
    }

    UpdateKinematics();
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
TPhysicsResult
CTPhysicsArticulation< T, TPosition >::ComputeInverseDynamics( const GUCEF::vector< T >& q,
                                                               const GUCEF::vector< T >& qd,
                                                               const GUCEF::vector< T >& qdd,
                                                               const TVector3& gravity,
                                                               GUCEF::vector< T >& outTorques ) const
{
    if ( q.size() != m_totalDofs || qd.size() != m_totalDofs || qdd.size() != m_totalDofs )
        return PHYSICSRESULT_INVALID_ARGUMENT;

    const UInt32 n = GetLinkCount();
    outTorques.assign( static_cast< size_t >( m_totalDofs ), TMathTraits::Zero() );
    if ( 0U == n )
        return PHYSICSRESULT_SUCCESS;

    GUCEF::vector< SLinkData > work = m_links;
    GUCEF::vector< SSpatialVec > wrenches( static_cast< size_t >( n ) );

    const TMatrix3 baseR = TMatrix3::FromQuaternion( m_baseTransform.rotation.Conjugate() );
    const SSpatialVec aBase( TVector3(), baseR * ( -gravity ) );

    /* Forward kinematics & accelerations */
    for ( UInt32 i = 0; i < n; ++i )
    {
        SLinkData& link = work[ i ];
        const T* qPtr = ( link.dofCount > 0U ) ? &q[ link.dofOffset ] : GUCEF_NULL;
        UpdateJointAxesAndTransform( link, qPtr );

        SSpatialVec vJ;
        SSpatialVec aJ;
        for ( UInt32 d = 0; d < link.dofCount; ++d )
        {
            const UInt32 off = link.dofOffset + d;
            vJ.ang += link.S[ d ] * qd[ off ];
            vJ.lin += link.Slin[ d ] * qd[ off ];
            aJ.ang += link.S[ d ] * qdd[ off ];
            aJ.lin += link.Slin[ d ] * qdd[ off ];
        }

        if ( link.desc.m_parentIndex < 0 )
        {
            link.v = vJ;
            const SSpatialVec ap = TransformMotion( link.rotP2C, link.transP2C, aBase );
            link.a = SSpatialVec( ap.ang + aJ.ang, ap.lin + aJ.lin );
        }
        else
        {
            const SLinkData& parent = work[ static_cast< size_t >( link.desc.m_parentIndex ) ];
            const SSpatialVec vp = TransformMotion( link.rotP2C, link.transP2C, parent.v );
            link.v = SSpatialVec( vp.ang + vJ.ang, vp.lin + vJ.lin );
            const SSpatialVec ap = TransformMotion( link.rotP2C, link.transP2C, parent.a );
            const SSpatialVec c = CrossMotion( link.v, vJ );
            link.a = SSpatialVec( ap.ang + c.ang + aJ.ang, ap.lin + c.lin + aJ.lin );
        }

        const SSpatialVec Ia = MulMatVec( link.I0, link.a );
        const SSpatialVec Iv = MulMatVec( link.I0, link.v );
        const SSpatialVec bias = CrossForce( link.v, Iv );
        wrenches[ i ] = SSpatialVec( Ia.ang + bias.ang, Ia.lin + bias.lin );
    }

    /* Backward wrench pass */
    for ( Int32 i = static_cast< Int32 >( n ) - 1; i >= 0; --i )
    {
        const SLinkData& link = work[ static_cast< size_t >( i ) ];
        const SSpatialVec& f = wrenches[ static_cast< size_t >( i ) ];
        for ( UInt32 d = 0; d < link.dofCount; ++d )
        {
            const UInt32 off = link.dofOffset + d;
            outTorques[ off ] = link.S[ d ].Dot( f.ang ) + link.Slin[ d ].Dot( f.lin )
                              + link.desc.m_joint.m_armature[ d ] * qdd[ off ];
        }
        if ( link.desc.m_parentIndex >= 0 )
        {
            const SSpatialVec pf = TransformForceTranspose( link.rotP2C, link.transP2C, f );
            wrenches[ static_cast< size_t >( link.desc.m_parentIndex ) ].ang += pf.ang;
            wrenches[ static_cast< size_t >( link.desc.m_parentIndex ) ].lin += pf.lin;
        }
    }
    return PHYSICSRESULT_SUCCESS;
}

template < typename T, typename TPosition >
T
CTPhysicsArticulation< T, TPosition >::ComputeTotalEnergy( const TVector3& gravity ) const
{
    const T half = TMathTraits::One() / TMathTraits::FromInt32( 2 );
    T total = TMathTraits::Zero();
    for ( size_t i = 0; i < m_links.size(); ++i )
    {
        const SLinkData& link = m_links[ i ];
        const SSpatialVec Iv = MulMatVec( link.I0, link.v );
        const T ke = ( link.v.ang.Dot( Iv.ang ) + link.v.lin.Dot( Iv.lin ) ) * half;
        const TVector3 comWorld = TVector3(
            static_cast< T >( link.worldTransform.position.x ),
            static_cast< T >( link.worldTransform.position.y ),
            static_cast< T >( link.worldTransform.position.z ) ) + link.worldTransform.rotation.Rotate( link.desc.m_centerOfMass );
        const T pe = -link.desc.m_mass * gravity.Dot( comWorld );
        total += ke + pe;
    }
    return total;
}

template < typename T, typename TPosition >
UInt64
CTPhysicsArticulation< T, TPosition >::ComputeStateHash( void ) const
{
    CPhysicsStateHasher hasher;
    hasher.UpdateUInt32( GetLinkCount() );
    hasher.UpdateUInt32( m_totalDofs );
    for ( size_t i = 0; i < m_q.size(); ++i )
        hasher.UpdateScalar( m_q[ i ] );
    for ( size_t i = 0; i < m_qd.size(); ++i )
        hasher.UpdateScalar( m_qd[ i ] );
    for ( size_t i = 0; i < m_links.size(); ++i )
    {
        const TTransform& xf = m_links[ i ].worldTransform;
        hasher.UpdateScalar( xf.position.x );
        hasher.UpdateScalar( xf.position.y );
        hasher.UpdateScalar( xf.position.z );
        hasher.UpdateScalar( xf.rotation.x );
        hasher.UpdateScalar( xf.rotation.y );
        hasher.UpdateScalar( xf.rotation.z );
        hasher.UpdateScalar( xf.rotation.w );
    }
    return hasher.GetHash();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsArticulation< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsArticulation< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsArticulation< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsArticulation< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
