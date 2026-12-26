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

#include "gucefPHYSICS_CTPhysicsColliderDesc.h"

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
CTPhysicsColliderDesc< T >::CTPhysicsColliderDesc( void )
    : m_shape()
    , m_localTransform()
    , m_material()
    , m_filter( SPhysicsCollisionFilter::Default() )
    , m_flags( PHYSICSCOLLIDER_NONE )
    , m_userId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsColliderDesc< T >::CTPhysicsColliderDesc( const TPhysicsShapePtr& shape,
                                                   const TTransform3& localTransform )
    : m_shape( shape )
    , m_localTransform( localTransform )
    , m_material()
    , m_filter( SPhysicsCollisionFilter::Default() )
    , m_flags( PHYSICSCOLLIDER_NONE )
    , m_userId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsColliderDesc< T >::CTPhysicsColliderDesc( const CTPhysicsColliderDesc& src )
    : m_shape( src.m_shape )
    , m_localTransform( src.m_localTransform )
    , m_material( src.m_material )
    , m_filter( src.m_filter )
    , m_flags( src.m_flags )
    , m_userId( src.m_userId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsColliderDesc< T >::~CTPhysicsColliderDesc()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsColliderDesc< T >&
CTPhysicsColliderDesc< T >::operator=( const CTPhysicsColliderDesc& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_shape = src.m_shape;
        m_localTransform = src.m_localTransform;
        m_material = src.m_material;
        m_filter = src.m_filter;
        m_flags = src.m_flags;
        m_userId = src.m_userId;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsColliderDesc< T >::operator==( const CTPhysicsColliderDesc& other ) const
{
    return m_shape == other.m_shape &&
           m_localTransform == other.m_localTransform &&
           m_material == other.m_material &&
           m_filter == other.m_filter &&
           m_flags == other.m_flags &&
           m_userId == other.m_userId;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsColliderDesc< T >::operator!=( const CTPhysicsColliderDesc& other ) const
{
    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsColliderDesc< T >::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Serialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsColliderDesc< T >::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Deserialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsColliderDesc< T >::Serialize( CORE::CDataNode& node,
                                       const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !node.SetAttribute( CORE::CString( "flags" ), m_flags ) ||
         !node.SetAttribute( CORE::CString( "userId" ), m_userId ) ||
         !node.SetAttribute( CORE::CString( "filterLayer" ), m_filter.layer ) ||
         !node.SetAttribute( CORE::CString( "filterGroup" ), m_filter.group ) ||
         !node.SetAttribute( CORE::CString( "filterFlags" ), m_filter.flags ) )
    {
        return false;
    }

    CORE::CDataNode* xfNode = node.FindOrAddChild( "localTransform", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* matNode = node.FindOrAddChild( "material", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == xfNode || GUCEF_NULL == matNode )
        return false;
    xfNode->SetName( "localTransform" );
    matNode->SetName( "material" );
    if ( !m_localTransform.Serialize( *xfNode, settings ) ||
         !m_material.Serialize( *matNode, settings ) )
    {
        return false;
    }

    if ( !m_shape.IsNULL() )
    {
        CORE::CDataNode* shapeNode = node.FindOrAddChild( "shape", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == shapeNode )
            return false;
        shapeNode->SetName( "shape" );
        if ( !m_shape->Serialize( *shapeNode, settings ) )
            return false;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsColliderDesc< T >::Deserialize( const CORE::CDataNode& node,
                                         const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CTPhysicsColliderDesc parsed;
    if ( node.IsAttribute( "flags" ) )
        parsed.m_flags = node.GetAttributeValue( "flags" ).AsUInt32( 0 );
    if ( node.IsAttribute( "userId" ) )
        parsed.m_userId = node.GetAttributeValue( "userId" ).AsUInt64( 0 );
    if ( node.IsAttribute( "filterLayer" ) )
        parsed.m_filter.layer = node.GetAttributeValue( "filterLayer" ).AsUInt32( 0 );
    if ( node.IsAttribute( "filterGroup" ) )
        parsed.m_filter.group = node.GetAttributeValue( "filterGroup" ).AsUInt32( 0 );
    if ( node.IsAttribute( "filterFlags" ) )
        parsed.m_filter.flags = node.GetAttributeValue( "filterFlags" ).AsUInt32( 0 );

    const CORE::CDataNode* xfNode = node.FindChild( "localTransform" );
    if ( GUCEF_NULL != xfNode && !parsed.m_localTransform.Deserialize( *xfNode, settings ) )
        return false;

    const CORE::CDataNode* matNode = node.FindChild( "material" );
    if ( GUCEF_NULL != matNode && !parsed.m_material.Deserialize( *matNode, settings ) )
        return false;

    const CORE::CDataNode* shapeNode = node.FindChild( "shape" );
    if ( GUCEF_NULL != shapeNode )
    {
        parsed.m_shape = TShape::CreateFromDataNode( *shapeNode, settings );
        if ( parsed.m_shape.IsNULL() )
            return false;
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsColliderDesc< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsColliderDesc< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsColliderDesc< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
