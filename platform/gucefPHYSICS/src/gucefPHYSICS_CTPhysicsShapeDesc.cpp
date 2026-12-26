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

#ifndef GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#include "gucefCORE_CDataNodeSerializableSettings.h"
#define GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#endif /* GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_COMPONENTFUNCTIONS_H
#include "gucefMATH_ComponentFunctions.h"
#define GUCEF_MATH_COMPONENTFUNCTIONS_H
#endif /* GUCEF_MATH_COMPONENTFUNCTIONS_H ? */

#include "gucefPHYSICS_CTPhysicsShapeDesc.h"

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
CTPhysicsShapeDesc< T >::CTPhysicsShapeDesc( void )
    : m_shapeType( PHYSICSSHAPE_UNKNOWN )
    , m_scale( TVector3::One() )
    , m_convexRadius( TMathTraits::Zero() )
    , m_radius( TMathTraits::Zero() )
    , m_halfHeight( TMathTraits::Zero() )
    , m_height( TMathTraits::Zero() )
    , m_halfExtents()
    , m_planeNormal( TMathTraits::Zero(), TMathTraits::One(), TMathTraits::Zero() )
    , m_planeOffset( TMathTraits::Zero() )
    , m_vertices()
    , m_indices()
    , m_faceSizes()
    , m_quickHullToleranceFactor( 3.0 )
    , m_heights()
    , m_hfWidth( 0 )
    , m_hfDepth( 0 )
    , m_hfOrigin()
    , m_hfCellSizeX( TMathTraits::One() )
    , m_hfCellSizeZ( TMathTraits::One() )
    , m_children()
    , m_hasCookedData( false )
    , m_cookedFormatVersion( TShape::CurrentCookedFormatVersion )
    , m_cookedShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >::CTPhysicsShapeDesc( const CTPhysicsShapeDesc& src )
    : m_shapeType( src.m_shapeType )
    , m_scale( src.m_scale )
    , m_convexRadius( src.m_convexRadius )
    , m_radius( src.m_radius )
    , m_halfHeight( src.m_halfHeight )
    , m_height( src.m_height )
    , m_halfExtents( src.m_halfExtents )
    , m_planeNormal( src.m_planeNormal )
    , m_planeOffset( src.m_planeOffset )
    , m_vertices( src.m_vertices )
    , m_indices( src.m_indices )
    , m_faceSizes( src.m_faceSizes )
    , m_quickHullToleranceFactor( src.m_quickHullToleranceFactor )
    , m_heights( src.m_heights )
    , m_hfWidth( src.m_hfWidth )
    , m_hfDepth( src.m_hfDepth )
    , m_hfOrigin( src.m_hfOrigin )
    , m_hfCellSizeX( src.m_hfCellSizeX )
    , m_hfCellSizeZ( src.m_hfCellSizeZ )
    , m_children( src.m_children )
    , m_hasCookedData( src.m_hasCookedData )
    , m_cookedFormatVersion( src.m_cookedFormatVersion )
    , m_cookedShape( src.m_cookedShape )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >::~CTPhysicsShapeDesc()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >&
CTPhysicsShapeDesc< T >::operator=( const CTPhysicsShapeDesc& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_shapeType = src.m_shapeType;
        m_scale = src.m_scale;
        m_convexRadius = src.m_convexRadius;
        m_radius = src.m_radius;
        m_halfHeight = src.m_halfHeight;
        m_height = src.m_height;
        m_halfExtents = src.m_halfExtents;
        m_planeNormal = src.m_planeNormal;
        m_planeOffset = src.m_planeOffset;
        m_vertices = src.m_vertices;
        m_indices = src.m_indices;
        m_faceSizes = src.m_faceSizes;
        m_quickHullToleranceFactor = src.m_quickHullToleranceFactor;
        m_heights = src.m_heights;
        m_hfWidth = src.m_hfWidth;
        m_hfDepth = src.m_hfDepth;
        m_hfOrigin = src.m_hfOrigin;
        m_hfCellSizeX = src.m_hfCellSizeX;
        m_hfCellSizeZ = src.m_hfCellSizeZ;
        m_children = src.m_children;
        m_hasCookedData = src.m_hasCookedData;
        m_cookedFormatVersion = src.m_cookedFormatVersion;
        m_cookedShape = src.m_cookedShape;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsShapeDesc< T >::Clear( void )
{GUCEF_TRACE;

    *this = CTPhysicsShapeDesc();
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::Sphere( const T& radius )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_SPHERE;
    desc.m_radius = radius;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::Capsule( const T& radius, const T& halfHeight )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_CAPSULE;
    desc.m_radius = radius;
    desc.m_halfHeight = halfHeight;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::Box( const TVector3& halfExtents, const T& convexRadius )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_BOX;
    desc.m_halfExtents = halfExtents;
    desc.m_convexRadius = convexRadius;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::Cylinder( const T& radius, const T& halfHeight, const T& convexRadius )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_CYLINDER;
    desc.m_radius = radius;
    desc.m_halfHeight = halfHeight;
    desc.m_convexRadius = convexRadius;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::Cone( const T& radius, const T& height, const T& convexRadius )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_CONE;
    desc.m_radius = radius;
    desc.m_height = height;
    desc.m_convexRadius = convexRadius;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::ConvexHullPoints( const GUCEF::vector< TPoint3 >& points,
                                           const T& convexRadius,
                                           Float64 mergeToleranceFactor )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_CONVEX_HULL;
    desc.m_vertices = points;
    desc.m_convexRadius = convexRadius;
    desc.m_quickHullToleranceFactor = mergeToleranceFactor;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::ConvexHull( const GUCEF::vector< TPoint3 >& vertices,
                                     const GUCEF::vector< UInt32 >& faceIndices,
                                     const GUCEF::vector< UInt32 >& faceSizes,
                                     const T& convexRadius )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_CONVEX_HULL;
    desc.m_vertices = vertices;
    desc.m_indices = faceIndices;
    desc.m_faceSizes = faceSizes;
    desc.m_convexRadius = convexRadius;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::Mesh( const GUCEF::vector< TPoint3 >& vertices,
                               const GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_MESH;
    desc.m_vertices = vertices;
    desc.m_indices = indices;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::HeightField( const GUCEF::vector< T >& heights,
                                      UInt32 width,
                                      UInt32 depth,
                                      const TPoint3& origin,
                                      const T& cellSizeX,
                                      const T& cellSizeZ )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_HEIGHTFIELD;
    desc.m_heights = heights;
    desc.m_hfWidth = width;
    desc.m_hfDepth = depth;
    desc.m_hfOrigin = origin;
    desc.m_hfCellSizeX = cellSizeX;
    desc.m_hfCellSizeZ = cellSizeZ;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::Plane( const TVector3& normal, const T& offset )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_PLANE;
    desc.m_planeNormal = normal;
    desc.m_planeOffset = offset;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShapeDesc< T >
CTPhysicsShapeDesc< T >::Compound( void )
{GUCEF_TRACE;

    CTPhysicsShapeDesc desc;
    desc.m_shapeType = PHYSICSSHAPE_COMPOUND;
    return desc;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsShapeDesc< T >::AddChild( const CTPhysicsShapeDesc& childDesc, const TTransform3& localTransform )
{GUCEF_TRACE;

    m_shapeType = PHYSICSSHAPE_COMPOUND;
    m_children.push_back( CChildDesc( childDesc, localTransform ) );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeDesc< T >::HasUniformScale( void ) const
{GUCEF_TRACE;

    const T ax = TMathTraits::Abs( m_scale.x );
    const T ay = TMathTraits::Abs( m_scale.y );
    const T az = TMathTraits::Abs( m_scale.z );
    const T largest = TMathTraits::Max( ax, TMathTraits::Max( ay, az ) );
    const T tol = TMathTraits::DefaultRelativeTolerance() * largest + TMathTraits::DefaultAbsoluteTolerance();
    return !( largest - ax > tol ) && !( largest - ay > tol ) && !( largest - az > tol );
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsShapeDesc< T >::AttachCookedShape( const TPhysicsShapePtr& shape )
{GUCEF_TRACE;

    m_cookedShape = shape;
    if ( !shape.IsNULL() )
    {
        m_hasCookedData = true;
        m_cookedFormatVersion = shape->GetCookedFormatVersion();
    }
    else
    {
        m_hasCookedData = false;
        m_cookedFormatVersion = TShape::CurrentCookedFormatVersion;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTPhysicsShapeDesc< T >::ClearCookedData( void )
{GUCEF_TRACE;

    m_hasCookedData = false;
    m_cookedFormatVersion = TShape::CurrentCookedFormatVersion;
    m_cookedShape.Unlink();
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeDesc< T >::WriteScalar( CORE::CDataNode& node, const char* name, const T& value )
{
    return node.SetAttribute( CORE::CString( name ), MATH::ComponentToVariant( value ), false );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeDesc< T >::ReadScalar( const CORE::CDataNode& node, const char* name, T& outValue )
{
    const CORE::CDataNode::TKeyValuePair* attr = node.GetAttribute( name );
    if ( GUCEF_NULL == attr )
        return false;
    return MATH::ComponentFromVariant( attr->second, outValue );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeDesc< T >::ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32& outValue )
{
    const CORE::CDataNode::TKeyValuePair* attr = node.GetAttribute( name );
    if ( GUCEF_NULL == attr || !attr->second.IsInitialized() )
        return false;
    const UInt64 parsed = attr->second.AsUInt64( GUCEF_UINT64MAX );
    if ( parsed > GUCEF_UINT32MAX )
        return false;
    outValue = static_cast< UInt32 >( parsed );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeDesc< T >::Serialize( CORE::CDataNode& node, bool includeCookedData ) const
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Serialize( node, settings, includeCookedData );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeDesc< T >::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Deserialize( node, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeDesc< T >::Serialize( CORE::CDataNode& node,
                                    const CORE::CDataNodeSerializableSettings& settings,
                                    bool includeCookedData ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !node.SetAttribute( CORE::CString( "shapeType" ), CORE::CString( TShape::ShapeTypeToString( m_shapeType ) ) ) ||
         !WriteScalar( node, "convexRadius", m_convexRadius ) ||
         !node.SetAttribute( CORE::CString( "cookedFormatVersion" ), m_cookedFormatVersion ) )
    {
        return false;
    }

    CORE::CDataNode* scaleNode = node.FindOrAddChild( "scale", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == scaleNode )
        return false;
    scaleNode->SetName( "scale" );
    if ( !m_scale.Serialize( *scaleNode, settings ) )
        return false;

    switch ( m_shapeType )
    {
        case PHYSICSSHAPE_SPHERE:
            if ( !WriteScalar( node, "radius", m_radius ) )
                return false;
            break;
        case PHYSICSSHAPE_CAPSULE:
        case PHYSICSSHAPE_CYLINDER:
            if ( !WriteScalar( node, "radius", m_radius ) || !WriteScalar( node, "halfHeight", m_halfHeight ) )
                return false;
            break;
        case PHYSICSSHAPE_CONE:
            if ( !WriteScalar( node, "radius", m_radius ) || !WriteScalar( node, "height", m_height ) )
                return false;
            break;
        case PHYSICSSHAPE_BOX:
        {
            CORE::CDataNode* heNode = node.FindOrAddChild( "halfExtents", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == heNode )
                return false;
            heNode->SetName( "halfExtents" );
            if ( !m_halfExtents.Serialize( *heNode, settings ) )
                return false;
            break;
        }
        case PHYSICSSHAPE_PLANE:
        {
            CORE::CDataNode* nNode = node.FindOrAddChild( "normal", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == nNode )
                return false;
            nNode->SetName( "normal" );
            if ( !m_planeNormal.Serialize( *nNode, settings ) || !WriteScalar( node, "offset", m_planeOffset ) )
                return false;
            break;
        }
        case PHYSICSSHAPE_CONVEX_HULL:
        case PHYSICSSHAPE_MESH:
        {
            CORE::CDataNode* vertsNode = node.FindOrAddChild( "vertices", GUCEF_DATATYPE_ARRAY );
            if ( GUCEF_NULL == vertsNode )
                return false;
            vertsNode->SetName( "vertices" );
            for ( size_t i = 0; i < m_vertices.size(); ++i )
            {
                CORE::CDataNode* ptNode = vertsNode->AddChild( "point", GUCEF_DATATYPE_OBJECT );
                if ( GUCEF_NULL == ptNode || !m_vertices[ i ].Serialize( *ptNode, settings ) )
                    return false;
            }
            if ( !m_indices.empty() )
            {
                CORE::CString idxText;
                for ( size_t i = 0; i < m_indices.size(); ++i )
                {
                    if ( i > 0 )
                        idxText += ",";
                    idxText += CORE::UInt32ToString( m_indices[ i ] );
                }
                if ( !node.SetAttribute( CORE::CString( "indices" ), idxText ) )
                    return false;
            }
            if ( PHYSICSSHAPE_CONVEX_HULL == m_shapeType )
            {
                if ( !node.SetAttribute( CORE::CString( "quickHullToleranceFactor" ), CORE::CVariant( m_quickHullToleranceFactor ), false ) )
                    return false;
                if ( !m_faceSizes.empty() )
                {
                    CORE::CString szText;
                    for ( size_t i = 0; i < m_faceSizes.size(); ++i )
                    {
                        if ( i > 0 )
                            szText += ",";
                        szText += CORE::UInt32ToString( m_faceSizes[ i ] );
                    }
                    if ( !node.SetAttribute( CORE::CString( "faceSizes" ), szText ) )
                        return false;
                }
            }
            break;
        }
        case PHYSICSSHAPE_HEIGHTFIELD:
        {
            if ( !node.SetAttribute( CORE::CString( "width" ), m_hfWidth ) ||
                 !node.SetAttribute( CORE::CString( "depth" ), m_hfDepth ) ||
                 !WriteScalar( node, "cellSizeX", m_hfCellSizeX ) ||
                 !WriteScalar( node, "cellSizeZ", m_hfCellSizeZ ) )
            {
                return false;
            }
            CORE::CDataNode* oNode = node.FindOrAddChild( "origin", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == oNode )
                return false;
            oNode->SetName( "origin" );
            if ( !m_hfOrigin.Serialize( *oNode, settings ) )
                return false;
            CORE::CString hText;
            for ( size_t i = 0; i < m_heights.size(); ++i )
            {
                if ( i > 0 )
                    hText += ",";
                hText += TMathTraits::ToString( m_heights[ i ] );
            }
            if ( !node.SetAttribute( CORE::CString( "heights" ), hText ) )
                return false;
            break;
        }
        case PHYSICSSHAPE_COMPOUND:
        case PHYSICSSHAPE_MUTABLE_COMPOUND:
        case PHYSICSSHAPE_DECORATED:
        {
            CORE::CDataNode* childrenNode = node.FindOrAddChild( "children", GUCEF_DATATYPE_ARRAY );
            if ( GUCEF_NULL == childrenNode )
                return false;
            childrenNode->SetName( "children" );
            for ( size_t i = 0; i < m_children.size(); ++i )
            {
                if ( !m_children[ i ].IsValid() )
                    return false;
                CORE::CDataNode* childNode = childrenNode->AddChild( "child", GUCEF_DATATYPE_OBJECT );
                if ( GUCEF_NULL == childNode )
                    return false;
                CORE::CDataNode* xfNode = childNode->FindOrAddChild( "localTransform", GUCEF_DATATYPE_OBJECT );
                CORE::CDataNode* descNode = childNode->FindOrAddChild( "desc", GUCEF_DATATYPE_OBJECT );
                if ( GUCEF_NULL == xfNode || GUCEF_NULL == descNode )
                    return false;
                xfNode->SetName( "localTransform" );
                descNode->SetName( "desc" );
                if ( !m_children[ i ].m_localTransform.Serialize( *xfNode, settings ) ||
                     !m_children[ i ].GetDesc().Serialize( *descNode, settings, includeCookedData ) )
                {
                    return false;
                }
            }
            break;
        }
        default:
            break;
    }

    if ( includeCookedData && m_hasCookedData && !m_cookedShape.IsNULL() )
    {
        CORE::CDataNode* cookedNode = node.FindOrAddChild( "cooked", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == cookedNode )
            return false;
        cookedNode->SetName( "cooked" );
        if ( !m_cookedShape->Serialize( *cookedNode, settings ) )
            return false;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShapeDesc< T >::Deserialize( const CORE::CDataNode& node,
                                      const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* typeAttr = node.GetAttribute( "shapeType" );
    if ( GUCEF_NULL == typeAttr )
        return false;

    CTPhysicsShapeDesc parsed;
    parsed.m_shapeType = TShape::StringToShapeType( typeAttr->second.AsString() );
    if ( PHYSICSSHAPE_UNKNOWN == parsed.m_shapeType )
        return false;

    if ( node.IsAttribute( "convexRadius" ) && !ReadScalar( node, "convexRadius", parsed.m_convexRadius ) )
        return false;
    if ( node.IsAttribute( "cookedFormatVersion" ) && !ReadUInt32( node, "cookedFormatVersion", parsed.m_cookedFormatVersion ) )
        return false;

    const CORE::CDataNode* scaleNode = node.FindChild( "scale" );
    if ( GUCEF_NULL != scaleNode && !parsed.m_scale.Deserialize( *scaleNode, settings ) )
        return false;

    switch ( parsed.m_shapeType )
    {
        case PHYSICSSHAPE_SPHERE:
            if ( !ReadScalar( node, "radius", parsed.m_radius ) )
                return false;
            break;
        case PHYSICSSHAPE_CAPSULE:
        case PHYSICSSHAPE_CYLINDER:
            if ( !ReadScalar( node, "radius", parsed.m_radius ) ||
                 !ReadScalar( node, "halfHeight", parsed.m_halfHeight ) )
            {
                return false;
            }
            break;
        case PHYSICSSHAPE_CONE:
            if ( !ReadScalar( node, "radius", parsed.m_radius ) ||
                 !ReadScalar( node, "height", parsed.m_height ) )
            {
                return false;
            }
            break;
        case PHYSICSSHAPE_BOX:
        {
            const CORE::CDataNode* heNode = node.FindChild( "halfExtents" );
            if ( GUCEF_NULL == heNode || !parsed.m_halfExtents.Deserialize( *heNode, settings ) )
                return false;
            break;
        }
        case PHYSICSSHAPE_PLANE:
        {
            const CORE::CDataNode* nNode = node.FindChild( "normal" );
            if ( GUCEF_NULL == nNode ||
                 !parsed.m_planeNormal.Deserialize( *nNode, settings ) ||
                 !ReadScalar( node, "offset", parsed.m_planeOffset ) )
            {
                return false;
            }
            break;
        }
        case PHYSICSSHAPE_CONVEX_HULL:
        case PHYSICSSHAPE_MESH:
        {
            const CORE::CDataNode* vertsNode = node.FindChild( "vertices" );
            if ( GUCEF_NULL != vertsNode )
            {
                CORE::CDataNode::const_iterator it = vertsNode->ConstBegin();
                while ( it != vertsNode->ConstEnd() )
                {
                    TPoint3 pt;
                    if ( !pt.Deserialize( *( *it ), settings ) )
                        return false;
                    parsed.m_vertices.push_back( pt );
                    ++it;
                }
            }
            const CORE::CDataNode::TKeyValuePair* idxAttr = node.GetAttribute( "indices" );
            if ( GUCEF_NULL != idxAttr && !idxAttr->second.AsString().IsNULLOrEmpty() )
            {
                const CORE::CString::StringVector parts = idxAttr->second.AsString().ParseElements( ',', false );
                parsed.m_indices.reserve( parts.size() );
                for ( size_t i = 0; i < parts.size(); ++i )
                    parsed.m_indices.push_back( CORE::StringToUInt32( parts[ i ], 0 ) );
            }
            if ( PHYSICSSHAPE_CONVEX_HULL == parsed.m_shapeType )
            {
                const CORE::CDataNode::TKeyValuePair* tolAttr = node.GetAttribute( "quickHullToleranceFactor" );
                if ( GUCEF_NULL != tolAttr && tolAttr->second.IsInitialized() )
                    parsed.m_quickHullToleranceFactor = tolAttr->second.AsFloat64( 3.0 );
                const CORE::CDataNode::TKeyValuePair* szAttr = node.GetAttribute( "faceSizes" );
                if ( GUCEF_NULL != szAttr && !szAttr->second.AsString().IsNULLOrEmpty() )
                {
                    const CORE::CString::StringVector parts = szAttr->second.AsString().ParseElements( ',', false );
                    parsed.m_faceSizes.reserve( parts.size() );
                    for ( size_t i = 0; i < parts.size(); ++i )
                        parsed.m_faceSizes.push_back( CORE::StringToUInt32( parts[ i ], 0 ) );
                }
            }
            break;
        }
        case PHYSICSSHAPE_HEIGHTFIELD:
        {
            if ( !ReadUInt32( node, "width", parsed.m_hfWidth ) ||
                 !ReadUInt32( node, "depth", parsed.m_hfDepth ) ||
                 !ReadScalar( node, "cellSizeX", parsed.m_hfCellSizeX ) ||
                 !ReadScalar( node, "cellSizeZ", parsed.m_hfCellSizeZ ) )
            {
                return false;
            }
            const CORE::CDataNode* oNode = node.FindChild( "origin" );
            const CORE::CDataNode::TKeyValuePair* hAttr = node.GetAttribute( "heights" );
            if ( GUCEF_NULL == oNode || GUCEF_NULL == hAttr || !parsed.m_hfOrigin.Deserialize( *oNode, settings ) )
                return false;
            const CORE::CString hStr = hAttr->second.AsString();
            if ( !hStr.IsNULLOrEmpty() )
            {
                const CORE::CString::StringVector parts = hStr.ParseElements( ',', false );
                parsed.m_heights.reserve( parts.size() );
                for ( size_t i = 0; i < parts.size(); ++i )
                {
                    T hVal = TMathTraits::Zero();
                    if ( !TMathTraits::FromString( parts[ i ], hVal ) )
                        return false;
                    parsed.m_heights.push_back( hVal );
                }
            }
            break;
        }
        case PHYSICSSHAPE_COMPOUND:
        case PHYSICSSHAPE_MUTABLE_COMPOUND:
        case PHYSICSSHAPE_DECORATED:
        {
            const CORE::CDataNode* childrenNode = node.FindChild( "children" );
            if ( GUCEF_NULL != childrenNode )
            {
                CORE::CDataNode::const_iterator it = childrenNode->ConstBegin();
                while ( it != childrenNode->ConstEnd() )
                {
                    const CORE::CDataNode* childNode = ( *it );
                    const CORE::CDataNode* xfNode = childNode->FindChild( "localTransform" );
                    const CORE::CDataNode* descNode = childNode->FindChild( "desc" );
                    if ( GUCEF_NULL == xfNode || GUCEF_NULL == descNode )
                        return false;
                    TTransform3 xf;
                    CTPhysicsShapeDesc childDesc;
                    if ( !xf.Deserialize( *xfNode, settings ) || !childDesc.Deserialize( *descNode, settings ) )
                        return false;
                    parsed.AddChild( childDesc, xf );
                    ++it;
                }
            }
            break;
        }
        default:
            return false;
    }

    const CORE::CDataNode* cookedNode = node.FindChild( "cooked" );
    if ( GUCEF_NULL != cookedNode )
    {
        parsed.m_hasCookedData = true;
        UInt32 cookedVer = 0;
        if ( ReadUInt32( *cookedNode, "cookedFormatVersion", cookedVer ) )
            parsed.m_cookedFormatVersion = cookedVer;
        else
            parsed.m_cookedFormatVersion = 0;

        if ( parsed.m_cookedFormatVersion == TShape::CurrentCookedFormatVersion )
            parsed.m_cookedShape = TShape::CreateFromDataNode( *cookedNode, settings );
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShapeDesc< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShapeDesc< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShapeDesc< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
