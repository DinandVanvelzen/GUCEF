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

#ifndef GUCEF_PHYSICS_CTPHYSICSPOSEADAPTER_H
#define GUCEF_PHYSICS_CTPHYSICSPOSEADAPTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Pure value-buffer pose adapter decoupling active ragdolls from any animation module
 *  (zero dependency on gucefANIMATION; design §21.3).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsPoseAdapter
{
    public:

    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTQuaternion< T > TQuat;

    CTPhysicsPoseAdapter( void )
        : m_targetPositions()
        , m_targetRotations()
        , m_targetLinearVelocities()
        , m_targetAngularVelocities()
        , m_blendWeights()
    {
    }

    void Resize( UInt32 boneCount )
    {
        const TQuat identity = TQuat::Identity();
        const TVector3 zeroVec;
        const T one = TMathTraits::One();
        m_targetPositions.resize( static_cast< size_t >( boneCount ), zeroVec );
        m_targetRotations.resize( static_cast< size_t >( boneCount ), identity );
        m_targetLinearVelocities.resize( static_cast< size_t >( boneCount ), zeroVec );
        m_targetAngularVelocities.resize( static_cast< size_t >( boneCount ), zeroVec );
        m_blendWeights.resize( static_cast< size_t >( boneCount ), one );
    }

    UInt32 GetBoneCount( void ) const
    {
        return static_cast< UInt32 >( m_targetRotations.size() );
    }

    void Clear( void )
    {
        m_targetPositions.clear();
        m_targetRotations.clear();
        m_targetLinearVelocities.clear();
        m_targetAngularVelocities.clear();
        m_blendWeights.clear();
    }

    void SetBoneTarget( UInt32 boneIndex, const TVector3& pos, const TQuat& rot, const T& blendWeight )
    {
        if ( boneIndex >= GetBoneCount() )
            return;
        m_targetPositions[ boneIndex ] = pos;
        m_targetRotations[ boneIndex ] = rot;
        const T zero = TMathTraits::Zero();
        const T one = TMathTraits::One();
        T w = blendWeight;
        if ( w < zero ) w = zero;
        if ( w > one ) w = one;
        m_blendWeights[ boneIndex ] = w;
    }

    void SetBoneVelocityTarget( UInt32 boneIndex, const TVector3& linVel, const TVector3& angVel )
    {
        if ( boneIndex >= GetBoneCount() )
            return;
        m_targetLinearVelocities[ boneIndex ] = linVel;
        m_targetAngularVelocities[ boneIndex ] = angVel;
    }

    void SetAllBlendWeights( const T& weight )
    {
        const T zero = TMathTraits::Zero();
        const T one = TMathTraits::One();
        T w = weight;
        if ( w < zero ) w = zero;
        if ( w > one ) w = one;
        for ( size_t i = 0; i < m_blendWeights.size(); ++i )
            m_blendWeights[ i ] = w;
    }

    const TVector3& GetTargetPosition( UInt32 boneIndex ) const { return m_targetPositions[ boneIndex ]; }
    const TQuat& GetTargetRotation( UInt32 boneIndex ) const { return m_targetRotations[ boneIndex ]; }
    const TVector3& GetTargetLinearVelocity( UInt32 boneIndex ) const { return m_targetLinearVelocities[ boneIndex ]; }
    const TVector3& GetTargetAngularVelocity( UInt32 boneIndex ) const { return m_targetAngularVelocities[ boneIndex ]; }
    const T& GetBlendWeight( UInt32 boneIndex ) const { return m_blendWeights[ boneIndex ]; }

    private:

    GUCEF::vector< TVector3 > m_targetPositions;
    GUCEF::vector< TQuat > m_targetRotations;
    GUCEF::vector< TVector3 > m_targetLinearVelocities;
    GUCEF::vector< TVector3 > m_targetAngularVelocities;
    GUCEF::vector< T > m_blendWeights;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSPOSEADAPTER_H ? */
