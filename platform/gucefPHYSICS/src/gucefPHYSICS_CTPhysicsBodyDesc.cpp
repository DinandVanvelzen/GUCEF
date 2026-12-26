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

#ifndef GUCEF_MATH_COMPONENTFUNCTIONS_H
#include "gucefMATH_ComponentFunctions.h"
#define GUCEF_MATH_COMPONENTFUNCTIONS_H
#endif /* GUCEF_MATH_COMPONENTFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsBodyDesc.h"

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

template < typename T, typename TPosition >
CTPhysicsBodyDesc< T, TPosition >::CTPhysicsBodyDesc( void )
    : m_bodyType( PHYSICSBODYTYPE_DYNAMIC )
    , m_initialTransform()
    , m_useNodeTransform( false )
    , m_linearVelocity()
    , m_angularVelocity()
    , m_linearDamping( TMathTraits::Zero() )
    , m_angularDamping( TMathTraits::Zero() )
    , m_gravityScale( TMathTraits::One() )
    , m_dofMask( PHYSICSDOF_ALL )
    , m_motionQuality( PHYSICSMOTION_DISCRETE )
    , m_flags( PHYSICSBODY_ENABLE_SLEEP )
    , m_authority( PHYSICSAUTHORITY_LOCAL_SIMULATED )
    , m_overrideMassProperties( false )
    , m_massProperties()
    , m_userId( 0 )
    , m_colliders()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsBodyDesc< T, TPosition >::CTPhysicsBodyDesc( TPhysicsBodyType bodyType )
    : m_bodyType( bodyType )
    , m_initialTransform()
    , m_useNodeTransform( false )
    , m_linearVelocity()
    , m_angularVelocity()
    , m_linearDamping( TMathTraits::Zero() )
    , m_angularDamping( TMathTraits::Zero() )
    , m_gravityScale( TMathTraits::One() )
    , m_dofMask( PHYSICSDOF_ALL )
    , m_motionQuality( PHYSICSMOTION_DISCRETE )
    , m_flags( PHYSICSBODY_ENABLE_SLEEP )
    , m_authority( PHYSICSAUTHORITY_LOCAL_SIMULATED )
    , m_overrideMassProperties( false )
    , m_massProperties()
    , m_userId( 0 )
    , m_colliders()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsBodyDesc< T, TPosition >::CTPhysicsBodyDesc( const CTPhysicsBodyDesc& src )
    : m_bodyType( src.m_bodyType )
    , m_initialTransform( src.m_initialTransform )
    , m_useNodeTransform( src.m_useNodeTransform )
    , m_linearVelocity( src.m_linearVelocity )
    , m_angularVelocity( src.m_angularVelocity )
    , m_linearDamping( src.m_linearDamping )
    , m_angularDamping( src.m_angularDamping )
    , m_gravityScale( src.m_gravityScale )
    , m_dofMask( src.m_dofMask )
    , m_motionQuality( src.m_motionQuality )
    , m_flags( src.m_flags )
    , m_authority( src.m_authority )
    , m_overrideMassProperties( src.m_overrideMassProperties )
    , m_massProperties( src.m_massProperties )
    , m_userId( src.m_userId )
    , m_colliders( src.m_colliders )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsBodyDesc< T, TPosition >::~CTPhysicsBodyDesc()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsBodyDesc< T, TPosition >&
CTPhysicsBodyDesc< T, TPosition >::operator=( const CTPhysicsBodyDesc& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_bodyType = src.m_bodyType;
        m_initialTransform = src.m_initialTransform;
        m_useNodeTransform = src.m_useNodeTransform;
        m_linearVelocity = src.m_linearVelocity;
        m_angularVelocity = src.m_angularVelocity;
        m_linearDamping = src.m_linearDamping;
        m_angularDamping = src.m_angularDamping;
        m_gravityScale = src.m_gravityScale;
        m_dofMask = src.m_dofMask;
        m_motionQuality = src.m_motionQuality;
        m_flags = src.m_flags;
        m_authority = src.m_authority;
        m_overrideMassProperties = src.m_overrideMassProperties;
        m_massProperties = src.m_massProperties;
        m_userId = src.m_userId;
        m_colliders = src.m_colliders;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsBodyDesc< T, TPosition >::AddCollider( const TColliderDesc& colliderDesc )
{GUCEF_TRACE;

    m_colliders.push_back( colliderDesc );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
void
CTPhysicsBodyDesc< T, TPosition >::ResetToDefaults( void )
{GUCEF_TRACE;

    *this = CTPhysicsBodyDesc();
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsBodyDesc< T, TPosition >::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Serialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsBodyDesc< T, TPosition >::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Deserialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsBodyDesc< T, TPosition >::Serialize( CORE::CDataNode& node,
                                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !node.SetAttribute( CORE::CString( "bodyType" ), static_cast< UInt32 >( m_bodyType ) ) ||
         !node.SetAttribute( CORE::CString( "useNodeTransform" ), m_useNodeTransform ) ||
         !node.SetAttribute( CORE::CString( "linearDamping" ), MATH::ComponentToVariant( m_linearDamping ), false ) ||
         !node.SetAttribute( CORE::CString( "angularDamping" ), MATH::ComponentToVariant( m_angularDamping ), false ) ||
         !node.SetAttribute( CORE::CString( "gravityScale" ), MATH::ComponentToVariant( m_gravityScale ), false ) ||
         !node.SetAttribute( CORE::CString( "dofMask" ), m_dofMask ) ||
         !node.SetAttribute( CORE::CString( "motionQuality" ), static_cast< UInt32 >( m_motionQuality ) ) ||
         !node.SetAttribute( CORE::CString( "flags" ), m_flags ) ||
         !node.SetAttribute( CORE::CString( "authority" ), static_cast< UInt32 >( m_authority ) ) ||
         !node.SetAttribute( CORE::CString( "overrideMassProperties" ), m_overrideMassProperties ) ||
         !node.SetAttribute( CORE::CString( "userId" ), m_userId ) )
    {
        return false;
    }

    CORE::CDataNode* xfNode = node.FindOrAddChild( "initialTransform", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* lvNode = node.FindOrAddChild( "linearVelocity", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* avNode = node.FindOrAddChild( "angularVelocity", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == xfNode || GUCEF_NULL == lvNode || GUCEF_NULL == avNode )
        return false;
    xfNode->SetName( "initialTransform" );
    lvNode->SetName( "linearVelocity" );
    avNode->SetName( "angularVelocity" );
    if ( !m_initialTransform.Serialize( *xfNode, settings ) ||
         !m_linearVelocity.Serialize( *lvNode, settings ) ||
         !m_angularVelocity.Serialize( *avNode, settings ) )
    {
        return false;
    }

    if ( m_overrideMassProperties )
    {
        CORE::CDataNode* massNode = node.FindOrAddChild( "massProperties", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == massNode )
            return false;
        massNode->SetName( "massProperties" );
        if ( !m_massProperties.Serialize( *massNode, settings ) )
            return false;
    }

    CORE::CDataNode* collidersNode = node.FindOrAddChild( "colliders", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == collidersNode )
        return false;
    collidersNode->SetName( "colliders" );
    for ( size_t i = 0; i < m_colliders.size(); ++i )
    {
        CORE::CDataNode* colNode = collidersNode->AddChild( "collider", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == colNode || !m_colliders[ i ].Serialize( *colNode, settings ) )
            return false;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
bool
CTPhysicsBodyDesc< T, TPosition >::Deserialize( const CORE::CDataNode& node,
                                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CTPhysicsBodyDesc parsed;
    if ( node.IsAttribute( "bodyType" ) )
    {
        const UInt32 bt = node.GetAttributeValue( "bodyType" ).AsUInt32( 0 );
        if ( bt > static_cast< UInt32 >( PHYSICSBODYTYPE_DYNAMIC ) )
            return false;
        parsed.m_bodyType = static_cast< TPhysicsBodyType >( bt );
    }
    if ( node.IsAttribute( "useNodeTransform" ) )
        parsed.m_useNodeTransform = node.GetAttributeValue( "useNodeTransform" ).AsBool( false );

    const CORE::CDataNode::TKeyValuePair* ldAttr = node.GetAttribute( "linearDamping" );
    if ( GUCEF_NULL != ldAttr && !MATH::ComponentFromVariant( ldAttr->second, parsed.m_linearDamping ) )
        return false;
    const CORE::CDataNode::TKeyValuePair* adAttr = node.GetAttribute( "angularDamping" );
    if ( GUCEF_NULL != adAttr && !MATH::ComponentFromVariant( adAttr->second, parsed.m_angularDamping ) )
        return false;
    const CORE::CDataNode::TKeyValuePair* gsAttr = node.GetAttribute( "gravityScale" );
    if ( GUCEF_NULL != gsAttr && !MATH::ComponentFromVariant( gsAttr->second, parsed.m_gravityScale ) )
        return false;

    if ( node.IsAttribute( "dofMask" ) )
        parsed.m_dofMask = node.GetAttributeValue( "dofMask" ).AsUInt32( PHYSICSDOF_ALL );
    if ( node.IsAttribute( "motionQuality" ) )
    {
        const UInt32 mq = node.GetAttributeValue( "motionQuality" ).AsUInt32( 0 );
        if ( mq > static_cast< UInt32 >( PHYSICSMOTION_LINEAR_CAST ) )
            return false;
        parsed.m_motionQuality = static_cast< TPhysicsMotionQuality >( mq );
    }
    if ( node.IsAttribute( "flags" ) )
        parsed.m_flags = node.GetAttributeValue( "flags" ).AsUInt32( PHYSICSBODY_ENABLE_SLEEP );
    if ( node.IsAttribute( "authority" ) )
    {
        const UInt32 auth = node.GetAttributeValue( "authority" ).AsUInt32( 0 );
        if ( auth > static_cast< UInt32 >( PHYSICSAUTHORITY_REMOTE_PROXY ) )
            return false;
        parsed.m_authority = static_cast< TPhysicsAuthority >( auth );
    }
    if ( node.IsAttribute( "overrideMassProperties" ) )
        parsed.m_overrideMassProperties = node.GetAttributeValue( "overrideMassProperties" ).AsBool( false );
    if ( node.IsAttribute( "userId" ) )
        parsed.m_userId = node.GetAttributeValue( "userId" ).AsUInt64( 0 );

    const CORE::CDataNode* xfNode = node.FindChild( "initialTransform" );
    if ( GUCEF_NULL != xfNode && !parsed.m_initialTransform.Deserialize( *xfNode, settings ) )
        return false;
    const CORE::CDataNode* lvNode = node.FindChild( "linearVelocity" );
    if ( GUCEF_NULL != lvNode && !parsed.m_linearVelocity.Deserialize( *lvNode, settings ) )
        return false;
    const CORE::CDataNode* avNode = node.FindChild( "angularVelocity" );
    if ( GUCEF_NULL != avNode && !parsed.m_angularVelocity.Deserialize( *avNode, settings ) )
        return false;
    const CORE::CDataNode* massNode = node.FindChild( "massProperties" );
    if ( GUCEF_NULL != massNode && !parsed.m_massProperties.Deserialize( *massNode, settings ) )
        return false;

    const CORE::CDataNode* collidersNode = node.FindChild( "colliders" );
    if ( GUCEF_NULL != collidersNode )
    {
        CORE::CDataNode::const_iterator it = collidersNode->ConstBegin();
        while ( it != collidersNode->ConstEnd() )
        {
            TColliderDesc cdesc;
            if ( !cdesc.Deserialize( **( it ), settings ) )
                return false;
            parsed.m_colliders.push_back( cdesc );
            ++it;
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBodyDesc< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBodyDesc< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBodyDesc< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsBodyDesc< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
