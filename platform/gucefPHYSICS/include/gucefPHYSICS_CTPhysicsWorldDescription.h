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

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLDDESCRIPTION_H
#define GUCEF_PHYSICS_CTPHYSICSWORLDDESCRIPTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#include "gucefPHYSICS_CTPhysicsWorldSettings.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBODYDESC_H
#include "gucefPHYSICS_CTPhysicsBodyDesc.h"
#define GUCEF_PHYSICS_CTPHYSICSBODYDESC_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBODYDESC_H ? */

#ifndef GUCEF_PHYSICS_CTJOINTDESCS_H
#include "gucefPHYSICS_CTJointDescs.h"
#define GUCEF_PHYSICS_CTJOINTDESCS_H
#endif /* GUCEF_PHYSICS_CTJOINTDESCS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsBody;
template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Application binder interface used by CTPhysicsWorldDescription::Instantiate
 *  to resolve caller-owned CTPhysicsBody nodes by userId (design §14.1).
 */
template < typename T, typename TPosition = T >
class CTPhysicsBodyBinder
{
    public:

    typedef CTPhysicsBody< T, TPosition > TBody;
    typedef CTPhysicsBodyDesc< T, TPosition > TBodyDesc;

    virtual ~CTPhysicsBodyBinder() {}

    /** Returns an unattached caller-owned body node for the described body (or NULL to skip/fail) */
    virtual TBody* BindBody( UInt64 userId, const TBodyDesc& desc ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Full serializable description of a physics joint record across all 10 joint types.
 */
template < typename T >
// GUCEF_STRUCT_JUSTIFIED: flat POD snapshot of any joint description for DataNode world serialization
struct SPhysicsSerializedJointDesc
{
    TPhysicsJointType jointType;
    UInt64 userId;
    UInt64 bodyUserIdA;      /**< 0 means invalid/world anchor when hasBodyA is false */
    UInt64 bodyUserIdB;
    bool hasBodyA;
    bool hasBodyB;
    bool collideConnected;
    bool enabled;
    MATH::CTVector3D< T > localAnchorA;
    MATH::CTVector3D< T > localAnchorB;
    MATH::CTQuaternion< T > localBasisA;
    MATH::CTQuaternion< T > localBasisB;
    T breakForce;
    T breakTorque;
    T hertz;
    T dampingRatio;
    T linearHertz;
    T linearDampingRatio;
    T angularHertz;
    T angularDampingRatio;
    T minLength;
    T maxLength;
    T swingLimitY;
    T swingLimitZ;
    T twistMin;
    T twistMax;
    T angularFriction;
    bool enableSwingLimit;
    bool enableTwistLimit;
    MATH::CTVector3D< T > linearOffset;
    MATH::CTQuaternion< T > angularOffset;
    T motorMaxForce;
    T motorMaxTorque;
    T correctionFactor;
    T steeringAngle;
    bool enableSteering;
    MATH::CTVector3D< T > targetPosition;
    TPhysicsJointAxisMode linearModes[ 3 ];
    TPhysicsJointAxisMode angularModes[ 3 ];
    CTJointLimit< T > linearLimits[ 3 ];
    CTJointLimit< T > angularLimits[ 3 ];
    CTJointMotor< T > linearMotors[ 3 ];
    CTJointMotor< T > angularMotors[ 3 ];
    CTJointSpring< T > linearSprings[ 3 ];
    CTJointSpring< T > angularSprings[ 3 ];

    SPhysicsSerializedJointDesc( void )
        : jointType( PHYSICSJOINT_UNKNOWN )
        , userId( 0ULL )
        , bodyUserIdA( 0ULL )
        , bodyUserIdB( 0ULL )
        , hasBodyA( false )
        , hasBodyB( false )
        , collideConnected( false )
        , enabled( true )
        , localAnchorA()
        , localAnchorB()
        , localBasisA( MATH::CTQuaternion< T >::Identity() )
        , localBasisB( MATH::CTQuaternion< T >::Identity() )
        , breakForce( MATH::CTNumericTraits< T >::Zero() )
        , breakTorque( MATH::CTNumericTraits< T >::Zero() )
        , hertz( MATH::CTNumericTraits< T >::Zero() )
        , dampingRatio( MATH::CTNumericTraits< T >::Zero() )
        , linearHertz( MATH::CTNumericTraits< T >::Zero() )
        , linearDampingRatio( MATH::CTNumericTraits< T >::Zero() )
        , angularHertz( MATH::CTNumericTraits< T >::Zero() )
        , angularDampingRatio( MATH::CTNumericTraits< T >::Zero() )
        , minLength( MATH::CTNumericTraits< T >::Zero() )
        , maxLength( MATH::CTNumericTraits< T >::Zero() )
        , swingLimitY( MATH::CTNumericTraits< T >::Zero() )
        , swingLimitZ( MATH::CTNumericTraits< T >::Zero() )
        , twistMin( MATH::CTNumericTraits< T >::Zero() )
        , twistMax( MATH::CTNumericTraits< T >::Zero() )
        , angularFriction( MATH::CTNumericTraits< T >::Zero() )
        , enableSwingLimit( false )
        , enableTwistLimit( false )
        , linearOffset()
        , angularOffset( MATH::CTQuaternion< T >::Identity() )
        , motorMaxForce( MATH::CTNumericTraits< T >::Zero() )
        , motorMaxTorque( MATH::CTNumericTraits< T >::Zero() )
        , correctionFactor( MATH::CTNumericTraits< T >::Zero() )
        , steeringAngle( MATH::CTNumericTraits< T >::Zero() )
        , enableSteering( false )
        , targetPosition()
    {
        for ( UInt32 i = 0; i < 3U; ++i )
        {
            linearModes[ i ] = PHYSICSJOINTAXIS_FREE;
            angularModes[ i ] = PHYSICSJOINTAXIS_FREE;
        }
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Serializable description of a physics world (settings, bodies/colliders, and all 10 live joint types).
 *  Supports Capture( world ), Instantiate( world, binder ), and DataNode / JSON round-tripping with
 *  lossless string encoding for fixed-point scalars (design §4.10, §14.1).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsWorldDescription : public CORE::CIDataNodeSerializable
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef CTPhysicsBody< T, TPosition > TBody;
    typedef CTPhysicsBodyDesc< T, TPosition > TBodyDesc;
    typedef CTPhysicsWorldSettings< T > TSettings;
    typedef CTPhysicsBodyBinder< T, TPosition > TBodyBinder;
    typedef SPhysicsSerializedJointDesc< T > TJointEntry;

    static const char* ClassTypeName;

    CTPhysicsWorldDescription( void );
    CTPhysicsWorldDescription( const CTPhysicsWorldDescription& src );
    virtual ~CTPhysicsWorldDescription() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsWorldDescription& operator=( const CTPhysicsWorldDescription& src );

    void Clear( void );

    /** Captures settings, all live bodies/colliders, and all live non-broken joints from world */
    TPhysicsResult Capture( const TWorld& world );

    /**
     *  Instantiates settings, bodies (via binder), and joints into world.
     *  Each body entry must have a distinct non-zero userId when referenced by joints.
     */
    TPhysicsResult Instantiate( TWorld& world, TBodyBinder& binder ) const;

    const TSettings& GetSettings( void ) const { return m_settings; }
    TSettings& GetSettingsMutable( void ) { return m_settings; }

    UInt32 GetBodyCount( void ) const { return static_cast< UInt32 >( m_bodies.size() ); }
    const GUCEF::vector< TBodyDesc >& GetBodies( void ) const { return m_bodies; }
    GUCEF::vector< TBodyDesc >& GetBodiesMutable( void ) { return m_bodies; }

    UInt32 GetJointCount( void ) const { return static_cast< UInt32 >( m_joints.size() ); }
    const GUCEF::vector< TJointEntry >& GetJoints( void ) const { return m_joints; }
    GUCEF::vector< TJointEntry >& GetJointsMutable( void ) { return m_joints; }

    bool Serialize( CORE::CDataNode& domRootNode ) const;
    bool Deserialize( const CORE::CDataNode& domRootNode );

    virtual bool Serialize( CORE::CDataNode& domRootNode,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Deserialize( const CORE::CDataNode& domRootNode,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    static bool WriteScalar( CORE::CDataNode& node, const char* name, const T& value );
    static bool ReadScalar( const CORE::CDataNode& node, const char* name, T& outValue );
    static bool WriteVec3( CORE::CDataNode& node, const char* prefix, const MATH::CTVector3D< T >& v );
    static bool ReadVec3( const CORE::CDataNode& node, const char* prefix, MATH::CTVector3D< T >& outV );
    static bool WriteQuat( CORE::CDataNode& node, const char* prefix, const MATH::CTQuaternion< T >& q );
    static bool ReadQuat( const CORE::CDataNode& node, const char* prefix, MATH::CTQuaternion< T >& outQ );
    static bool WriteLimit( CORE::CDataNode& node, const char* prefix, const CTJointLimit< T >& lim );
    static bool ReadLimit( const CORE::CDataNode& node, const char* prefix, CTJointLimit< T >& outLim );
    static bool WriteMotor( CORE::CDataNode& node, const char* prefix, const CTJointMotor< T >& mot );
    static bool ReadMotor( const CORE::CDataNode& node, const char* prefix, CTJointMotor< T >& outMot );
    static bool WriteSpring( CORE::CDataNode& node, const char* prefix, const CTJointSpring< T >& spr );
    static bool ReadSpring( const CORE::CDataNode& node, const char* prefix, CTJointSpring< T >& outSpr );
    static bool SerializeJointEntry( CORE::CDataNode& node, const TJointEntry& entry );
    static bool DeserializeJointEntry( const CORE::CDataNode& node, TJointEntry& outEntry );
    static TPhysicsResult AddJointFromEntry( TWorld& world,
                                             const TJointEntry& entry,
                                             const SPhysicsObjectId& idA,
                                             const SPhysicsObjectId& idB );

    TSettings m_settings;
    GUCEF::vector< TBodyDesc > m_bodies;
    GUCEF::vector< TJointEntry > m_joints;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorldDescription< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorldDescription< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorldDescription< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsWorldDescription< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSWORLDDESCRIPTION_H ? */
