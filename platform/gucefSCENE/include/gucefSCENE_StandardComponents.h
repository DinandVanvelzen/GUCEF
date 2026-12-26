/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#ifndef GUCEF_SCENE_STANDARDCOMPONENTS_H
#define GUCEF_SCENE_STANDARDCOMPONENTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <new>

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_SCENE_SENTITYID_H
#include "gucefSCENE_SEntityId.h"
#define GUCEF_SCENE_SENTITYID_H
#endif /* GUCEF_SCENE_SENTITYID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      STANDARD COMPONENT STRUCTS                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: revision-pinned asset reference matching gucefASSETSTORE semantics
struct SAssetReference
{
    CORE::CString assetId;
    UInt32 revision;

    SAssetReference( void ) : assetId(), revision( 0U ) {}
    SAssetReference( const CORE::CString& id, UInt32 rev ) : assetId( id ), revision( rev ) {}
};

// GUCEF_STRUCT_JUSTIFIED: optional human-readable name & tag sparse component
struct SNameTagComponent
{
    CORE::CString name;
    CORE::CString tag;

    SNameTagComponent( void ) : name(), tag() {}

    static void Construct( void* mem ) { new ( mem ) SNameTagComponent(); }
    static void Destruct( void* mem )  { static_cast< SNameTagComponent* >( mem )->~SNameTagComponent(); }
    static void Copy( void* dst, const void* src ) { *static_cast< SNameTagComponent* >( dst ) = *static_cast< const SNameTagComponent* >( src ); }
};

// GUCEF_STRUCT_JUSTIFIED: contiguous hot bounding volume component
struct SBoundsComponent
{
    Float32 localMin[ 3 ];
    Float32 localMax[ 3 ];
    Float32 radius;

    SBoundsComponent( void ) : radius( 0.5f )
    {
        localMin[ 0 ] = localMin[ 1 ] = localMin[ 2 ] = -0.5f;
        localMax[ 0 ] = localMax[ 1 ] = localMax[ 2 ] =  0.5f;
    }
};

// GUCEF_STRUCT_JUSTIFIED: contiguous hot linear/angular velocity component
struct SVelocityComponent
{
    Float32 linear[ 3 ];
    Float32 angular[ 3 ];

    SVelocityComponent( void )
    {
        linear[ 0 ] = linear[ 1 ] = linear[ 2 ] = 0.0f;
        angular[ 0 ] = angular[ 1 ] = angular[ 2 ] = 0.0f;
    }
};

// GUCEF_STRUCT_JUSTIFIED: optional camera sparse component
struct SCameraComponent
{
    Float32 fovYDeg;
    Float32 nearPlane;
    Float32 farPlane;
    Float32 aspectRatio;
    Float32 orthoWidth;
    bool isPrimary;
    bool isOrthographic;

    SCameraComponent( void )
        : fovYDeg( 60.0f )
        , nearPlane( 0.1f )
        , farPlane( 5000.0f )
        , aspectRatio( 0.0f )
        , orthoWidth( 10.0f )
        , isPrimary( false )
        , isOrthographic( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: optional light sparse component
struct SLightComponent
{
    UInt32 lightType; /**< 0 = directional, 1 = point, 2 = spot, 3 = area/rect */
    Float32 color[ 3 ];
    Float32 intensity;
    Float32 range;
    Float32 innerAngleDeg;
    Float32 outerAngleDeg;
    Float32 attenuationConst;
    Float32 attenuationLinear;
    Float32 attenuationQuad;
    Float32 rectSize[ 2 ];
    bool castShadows;
    CORE::CString lightProfile; /**< resource name of .gupies light profile */

    SLightComponent( void )
        : lightType( 1U )
        , intensity( 1.0f )
        , range( 25.0f )
        , innerAngleDeg( 30.0f )
        , outerAngleDeg( 45.0f )
        , attenuationConst( 0.0001f )
        , attenuationLinear( 0.0f )
        , attenuationQuad( 1.0f )
        , castShadows( true )
        , lightProfile()
    {
        color[ 0 ] = color[ 1 ] = color[ 2 ] = 1.0f;
        rectSize[ 0 ] = rectSize[ 1 ] = 1.0f;
    }

    static void Construct( void* mem ) { new ( mem ) SLightComponent(); }
    static void Destruct( void* mem )  { static_cast< SLightComponent* >( mem )->~SLightComponent(); }
    static void Copy( void* dst, const void* src ) { *static_cast< SLightComponent* >( dst ) = *static_cast< const SLightComponent* >( src ); }
};

// GUCEF_STRUCT_JUSTIFIED: replication metadata component
struct SReplicationComponent
{
    UInt32 netEntityId;
    UInt32 ownerPeerId;
    TEntityAuthorityMode authorityMode;
    Float32 sendRateHz;
    UInt32 lastAckedStep;
    bool dirty;

    SReplicationComponent( void )
        : netEntityId( 0U )
        , ownerPeerId( 0U )
        , authorityMode( ENTITYAUTH_LOCAL_ONLY )
        , sendRateHz( 30.0f )
        , lastAckedStep( 0U )
        , dirty( true )
    {
    }

    static void Construct( void* mem ) { new ( mem ) SReplicationComponent(); }
};

// GUCEF_STRUCT_JUSTIFIED: opaque binding ref to a physics body owned by scenebridgePHYSICS
struct SPhysicsBodyRefComponent
{
    UInt64 backendBodyHandle;
    UInt8 motionMode;     /**< 0 = static, 1 = kinematic, 2 = dynamic */
    bool syncTransformOut;

    SPhysicsBodyRefComponent( void ) : backendBodyHandle( 0ULL ), motionMode( 2U ), syncTransformOut( true ) {}
};

// GUCEF_STRUCT_JUSTIFIED: opaque binding ref to an animation rig owned by scenebridgeANIMATION
struct SAnimationRefComponent
{
    UInt64 rigHandle;
    CORE::CString clipName;
    Float32 playbackRate;
    bool applyRootMotion;

    SAnimationRefComponent( void ) : rigHandle( 0ULL ), clipName(), playbackRate( 1.0f ), applyRootMotion( false ) {}

    static void Construct( void* mem ) { new ( mem ) SAnimationRefComponent(); }
    static void Destruct( void* mem )  { static_cast< SAnimationRefComponent* >( mem )->~SAnimationRefComponent(); }
    static void Copy( void* dst, const void* src ) { *static_cast< SAnimationRefComponent* >( dst ) = *static_cast< const SAnimationRefComponent* >( src ); }
};

// GUCEF_STRUCT_JUSTIFIED: opaque binding ref to an audio emitter owned by scenebridgeAUDIO
struct SAudioEmitterRefComponent
{
    UInt64 emitterHandle;
    Float32 gain;
    Float32 maxDistance;
    bool enableDoppler;

    SAudioEmitterRefComponent( void ) : emitterHandle( 0ULL ), gain( 1.0f ), maxDistance( 100.0f ), enableDoppler( true ) {}

    static void Construct( void* mem ) { new ( mem ) SAudioEmitterRefComponent(); }
};

// GUCEF_STRUCT_JUSTIFIED: audio listener tag component
struct SAudioListenerComponent
{
    bool isActive;
    Float32 masterGain;

    SAudioListenerComponent( void ) : isActive( true ), masterGain( 1.0f ) {}
};

// GUCEF_STRUCT_JUSTIFIED: opaque binding ref to a renderable mesh/item owned by ISceneRenderBridge
struct SRenderableRefComponent
{
    UInt64 renderHandle;
    SAssetReference meshAsset;
    GUCEF::vector< CORE::CString > materialOverrides;
    Float32 renderingDistance;
    bool visible;
    bool castShadows;
    bool isSkinned;
    bool isStatic;
    bool receivesDecals;

    SRenderableRefComponent( void )
        : renderHandle( 0ULL )
        , meshAsset()
        , materialOverrides()
        , renderingDistance( 0.0f )
        , visible( true )
        , castShadows( true )
        , isSkinned( false )
        , isStatic( false )
        , receivesDecals( true )
    {
    }

    static void Construct( void* mem ) { new ( mem ) SRenderableRefComponent(); }
    static void Destruct( void* mem )  { static_cast< SRenderableRefComponent* >( mem )->~SRenderableRefComponent(); }
    static void Copy( void* dst, const void* src ) { *static_cast< SRenderableRefComponent* >( dst ) = *static_cast< const SRenderableRefComponent* >( src ); }
};

// GUCEF_STRUCT_JUSTIFIED: typed key/value metadata entry for .gupscene documents and nodes
struct SScenePropertyEntry
{
    CORE::CString name;
    CORE::CString type;  /**< "str", "int", "float", "bool" */
    CORE::CString value;

    SScenePropertyEntry( void ) : name(), type( "str" ), value() {}
    SScenePropertyEntry( const CORE::CString& n, const CORE::CString& t, const CORE::CString& v )
        : name( n ), type( t ), value( v ) {}
};

// GUCEF_STRUCT_JUSTIFIED: sparse per-entity typed property bag preserving cooker/runtime metadata in .gupscene
struct SPropertyBagComponent
{
    GUCEF::vector< SScenePropertyEntry > entries;

    SPropertyBagComponent( void ) : entries() {}

    void SetProperty( const CORE::CString& name, const CORE::CString& value, const CORE::CString& type = "str" )
    {
        for ( size_t i = 0U; i < entries.size(); ++i )
        {
            if ( entries[ i ].name == name )
            {
                entries[ i ].type = type;
                entries[ i ].value = value;
                return;
            }
        }
        entries.push_back( SScenePropertyEntry( name, type, value ) );
    }

    bool TryGetProperty( const CORE::CString& name, CORE::CString& outValue ) const
    {
        for ( size_t i = 0U; i < entries.size(); ++i )
        {
            if ( entries[ i ].name == name )
            {
                outValue = entries[ i ].value;
                return true;
            }
        }
        return false;
    }

    bool TryGetPropertyEntry( const CORE::CString& name, SScenePropertyEntry& outEntry ) const
    {
        for ( size_t i = 0U; i < entries.size(); ++i )
        {
            if ( entries[ i ].name == name )
            {
                outEntry = entries[ i ];
                return true;
            }
        }
        return false;
    }

    bool HasProperty( const CORE::CString& name ) const
    {
        for ( size_t i = 0U; i < entries.size(); ++i )
        {
            if ( entries[ i ].name == name )
                return true;
        }
        return false;
    }

    static void Construct( void* mem ) { new ( mem ) SPropertyBagComponent(); }
    static void Destruct( void* mem )  { static_cast< SPropertyBagComponent* >( mem )->~SPropertyBagComponent(); }
    static void Copy( void* dst, const void* src ) { *static_cast< SPropertyBagComponent* >( dst ) = *static_cast< const SPropertyBagComponent* >( src ); }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_STANDARDCOMPONENTS_H ? */
