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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stddef.h>

#include "gucefSCENE_StandardComponents.h"
#include "gucefSCENE_CSceneGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSceneGlobal                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneGlobal* CSceneGlobal::g_instance = GUCEF_NULL;

CSceneGlobal*
CSceneGlobal::Instance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        // GUCEF_ALLOC_JUSTIFIED: module singleton managed by CModule::Load/Unload
        g_instance = GUCEF_NEW CSceneGlobal();
    }
    return g_instance;
}

void
CSceneGlobal::Deinstance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_instance )
    {
        // GUCEF_ALLOC_JUSTIFIED: module singleton teardown
        GUCEF_DELETE g_instance;
        g_instance = GUCEF_NULL;
    }
}

CSceneGlobal::CSceneGlobal( void )
    : m_registry()
{
    RegisterStandardComponents();
}

CSceneGlobal::~CSceneGlobal()
{
}

void
CSceneGlobal::RegisterStandardComponents( void )
{
    /* Register built-in standard component schemas for reflection/prefabs/serialization */
    SComponentTypeDesc d;

    d = SComponentTypeDesc();
    d.name = "NameTag";
    d.byteSize = sizeof( SNameTagComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    d.constructFn = &SNameTagComponent::Construct;
    d.destructFn = &SNameTagComponent::Destruct;
    d.copyFn = &SNameTagComponent::Copy;
    {
        SComponentFieldDesc f;
        f.name = "name";
        f.fieldType = SCENEFIELD_STRING;
        f.byteOffset = static_cast< UInt32 >( offsetof( SNameTagComponent, name ) );
        f.byteSize = sizeof( CORE::CString );
        d.fields.push_back( f );
        f.name = "tag";
        f.byteOffset = static_cast< UInt32 >( offsetof( SNameTagComponent, tag ) );
        d.fields.push_back( f );
    }
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "Bounds";
    d.byteSize = sizeof( SBoundsComponent );
    d.storageKind = COMPONENTSTORAGE_ARCHETYPE_HOT;
    d.flags = COMPONENTFLAG_SERIALIZABLE | COMPONENTFLAG_HASHABLE;
    {
        SComponentFieldDesc f;
        f.name = "localMin"; f.fieldType = SCENEFIELD_VEC3_F32; f.byteOffset = static_cast< UInt32 >( offsetof( SBoundsComponent, localMin ) ); f.byteSize = 12U; d.fields.push_back( f );
        f.name = "localMax"; f.fieldType = SCENEFIELD_VEC3_F32; f.byteOffset = static_cast< UInt32 >( offsetof( SBoundsComponent, localMax ) ); f.byteSize = 12U; d.fields.push_back( f );
        f.name = "radius";   f.fieldType = SCENEFIELD_FLOAT32;  f.byteOffset = static_cast< UInt32 >( offsetof( SBoundsComponent, radius ) );   f.byteSize = 4U;  d.fields.push_back( f );
    }
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "Velocity";
    d.byteSize = sizeof( SVelocityComponent );
    d.storageKind = COMPONENTSTORAGE_ARCHETYPE_HOT;
    d.flags = COMPONENTFLAG_SERIALIZABLE | COMPONENTFLAG_REPLICATED | COMPONENTFLAG_HASHABLE;
    {
        SComponentFieldDesc f;
        f.name = "linear";  f.fieldType = SCENEFIELD_VEC3_F32; f.byteOffset = static_cast< UInt32 >( offsetof( SVelocityComponent, linear ) );  f.byteSize = 12U; d.fields.push_back( f );
        f.name = "angular"; f.fieldType = SCENEFIELD_VEC3_F32; f.byteOffset = static_cast< UInt32 >( offsetof( SVelocityComponent, angular ) ); f.byteSize = 12U; d.fields.push_back( f );
    }
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "Camera";
    d.byteSize = sizeof( SCameraComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    {
        SComponentFieldDesc f;
        f.name = "fovYDeg";        f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SCameraComponent, fovYDeg ) );        f.byteSize = 4U; d.fields.push_back( f );
        f.name = "nearPlane";      f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SCameraComponent, nearPlane ) );      f.byteSize = 4U; d.fields.push_back( f );
        f.name = "farPlane";       f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SCameraComponent, farPlane ) );       f.byteSize = 4U; d.fields.push_back( f );
        f.name = "aspectRatio";    f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SCameraComponent, aspectRatio ) );    f.byteSize = 4U; d.fields.push_back( f );
        f.name = "orthoWidth";     f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SCameraComponent, orthoWidth ) );     f.byteSize = 4U; d.fields.push_back( f );
        f.name = "isPrimary";      f.fieldType = SCENEFIELD_BOOL;    f.byteOffset = static_cast< UInt32 >( offsetof( SCameraComponent, isPrimary ) );      f.byteSize = 1U; d.fields.push_back( f );
        f.name = "isOrthographic"; f.fieldType = SCENEFIELD_BOOL;    f.byteOffset = static_cast< UInt32 >( offsetof( SCameraComponent, isOrthographic ) ); f.byteSize = 1U; d.fields.push_back( f );
    }
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "Light";
    d.byteSize = sizeof( SLightComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    d.constructFn = &SLightComponent::Construct;
    d.destructFn = &SLightComponent::Destruct;
    d.copyFn = &SLightComponent::Copy;
    {
        SComponentFieldDesc f;
        f.name = "lightType";         f.fieldType = SCENEFIELD_UINT32;  f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, lightType ) );         f.byteSize = 4U; d.fields.push_back( f );
        f.name = "intensity";         f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, intensity ) );         f.byteSize = 4U; d.fields.push_back( f );
        f.name = "range";             f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, range ) );             f.byteSize = 4U; d.fields.push_back( f );
        f.name = "innerAngleDeg";     f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, innerAngleDeg ) );     f.byteSize = 4U; d.fields.push_back( f );
        f.name = "outerAngleDeg";     f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, outerAngleDeg ) );     f.byteSize = 4U; d.fields.push_back( f );
        f.name = "attenuationConst";  f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, attenuationConst ) );  f.byteSize = 4U; d.fields.push_back( f );
        f.name = "attenuationLinear"; f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, attenuationLinear ) ); f.byteSize = 4U; d.fields.push_back( f );
        f.name = "attenuationQuad";   f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, attenuationQuad ) );   f.byteSize = 4U; d.fields.push_back( f );
        f.name = "castShadows";       f.fieldType = SCENEFIELD_BOOL;    f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, castShadows ) );       f.byteSize = 1U; d.fields.push_back( f );
        f.name = "lightProfile";      f.fieldType = SCENEFIELD_STRING;  f.byteOffset = static_cast< UInt32 >( offsetof( SLightComponent, lightProfile ) );      f.byteSize = sizeof( CORE::CString ); d.fields.push_back( f );
    }
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "Replication";
    d.byteSize = sizeof( SReplicationComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    d.constructFn = &SReplicationComponent::Construct;
    {
        SComponentFieldDesc f;
        f.name = "netEntityId"; f.fieldType = SCENEFIELD_UINT32; f.byteOffset = static_cast< UInt32 >( offsetof( SReplicationComponent, netEntityId ) ); f.byteSize = 4U; d.fields.push_back( f );
        f.name = "ownerPeerId"; f.fieldType = SCENEFIELD_UINT32; f.byteOffset = static_cast< UInt32 >( offsetof( SReplicationComponent, ownerPeerId ) ); f.byteSize = 4U; d.fields.push_back( f );
        f.name = "sendRateHz";  f.fieldType = SCENEFIELD_FLOAT32; f.byteOffset = static_cast< UInt32 >( offsetof( SReplicationComponent, sendRateHz ) ); f.byteSize = 4U; d.fields.push_back( f );
    }
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "PhysicsBodyRef";
    d.byteSize = sizeof( SPhysicsBodyRefComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "AnimationRef";
    d.byteSize = sizeof( SAnimationRefComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    d.constructFn = &SAnimationRefComponent::Construct;
    d.destructFn = &SAnimationRefComponent::Destruct;
    d.copyFn = &SAnimationRefComponent::Copy;
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "AudioEmitterRef";
    d.byteSize = sizeof( SAudioEmitterRefComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    d.constructFn = &SAudioEmitterRefComponent::Construct;
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "AudioListener";
    d.byteSize = sizeof( SAudioListenerComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "RenderableRef";
    d.byteSize = sizeof( SRenderableRefComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    d.constructFn = &SRenderableRefComponent::Construct;
    d.destructFn = &SRenderableRefComponent::Destruct;
    d.copyFn = &SRenderableRefComponent::Copy;
    m_registry.RegisterType( d );

    d = SComponentTypeDesc();
    d.name = "PropertyBag";
    d.byteSize = sizeof( SPropertyBagComponent );
    d.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    d.flags = COMPONENTFLAG_SERIALIZABLE;
    d.constructFn = &SPropertyBagComponent::Construct;
    d.destructFn = &SPropertyBagComponent::Destruct;
    d.copyFn = &SPropertyBagComponent::Copy;
    m_registry.RegisterType( d );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */
