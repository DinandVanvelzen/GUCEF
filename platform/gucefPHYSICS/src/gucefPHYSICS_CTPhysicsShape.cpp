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

#ifndef GUCEF_MATH_COMPONENTFUNCTIONS_H
#include "gucefMATH_ComponentFunctions.h"
#define GUCEF_MATH_COMPONENTFUNCTIONS_H
#endif /* GUCEF_MATH_COMPONENTFUNCTIONS_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H
#include "gucefPHYSICS_CTPhysicsSphereShape.h"
#define GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSPHERESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H
#include "gucefPHYSICS_CTPhysicsCapsuleShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCAPSULESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H
#include "gucefPHYSICS_CTPhysicsBoxShape.h"
#define GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSBOXSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H
#include "gucefPHYSICS_CTPhysicsCylinderShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCYLINDERSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H
#include "gucefPHYSICS_CTPhysicsConeShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCONESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H
#include "gucefPHYSICS_CTPhysicsConvexHullShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCONVEXHULLSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H
#include "gucefPHYSICS_CTPhysicsMeshShape.h"
#define GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMESHSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H
#include "gucefPHYSICS_CTPhysicsHeightFieldShape.h"
#define GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H
#include "gucefPHYSICS_CTPhysicsPlaneShape.h"
#define GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSPLANESHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#include "gucefPHYSICS_CTPhysicsCompoundShape.h"
#define GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSCOMPOUNDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#include "gucefPHYSICS_CTPhysicsMutableCompoundShape.h"
#define GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSMUTABLECOMPOUNDSHAPE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H
#include "gucefPHYSICS_CTPhysicsDecoratedShape.h"
#define GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H ? */

#include "gucefPHYSICS_CTPhysicsShape.h"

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
CTPhysicsShape< T >::CTPhysicsShape( TPhysicsShapeType shapeType )
    : CORE::CTSharedObjCreator< CTPhysicsShape< T >, MT::CMutex >( this )
    , CORE::CIDataNodeSerializable()
    , m_shapeType( shapeType )
    , m_localBounds()
    , m_unitMassProperties()
    , m_convexRadius( TMathTraits::Zero() )
    , m_cookedFormatVersion( CurrentCookedFormatVersion )
    , m_flags( PHYSICSSHAPEFLAG_NONE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShape< T >::CTPhysicsShape( const CTPhysicsShape& src )
    : CORE::CTSharedObjCreator< CTPhysicsShape< T >, MT::CMutex >( src, this )
    , CORE::CIDataNodeSerializable( src )
    , m_shapeType( src.m_shapeType )
    , m_localBounds( src.m_localBounds )
    , m_unitMassProperties( src.m_unitMassProperties )
    , m_convexRadius( src.m_convexRadius )
    , m_cookedFormatVersion( src.m_cookedFormatVersion )
    , m_flags( src.m_flags )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShape< T >::~CTPhysicsShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T >
CTPhysicsShape< T >&
CTPhysicsShape< T >::operator=( const CTPhysicsShape& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_shapeType = src.m_shapeType;
        m_localBounds = src.m_localBounds;
        m_unitMassProperties = src.m_unitMassProperties;
        m_convexRadius = src.m_convexRadius;
        m_cookedFormatVersion = src.m_cookedFormatVersion;
        m_flags = src.m_flags;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShape< T >::IsCookedDataCurrent( void ) const
{GUCEF_TRACE;

    return m_cookedFormatVersion == CurrentCookedFormatVersion &&
           0 != ( m_flags & PHYSICSSHAPEFLAG_HAS_COOKED_DATA );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShape< T >::Serialize( CORE::CDataNode& domRootNode ) const
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Serialize( domRootNode, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShape< T >::Deserialize( const CORE::CDataNode& domRootNode )
{GUCEF_TRACE;

    CORE::CDataNodeSerializableSettings settings;
    return Deserialize( domRootNode, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
const char*
CTPhysicsShape< T >::ShapeTypeToString( TPhysicsShapeType shapeType )
{GUCEF_TRACE;

    switch ( shapeType )
    {
        case PHYSICSSHAPE_SPHERE:      return "sphere";
        case PHYSICSSHAPE_CAPSULE:     return "capsule";
        case PHYSICSSHAPE_BOX:         return "box";
        case PHYSICSSHAPE_CYLINDER:    return "cylinder";
        case PHYSICSSHAPE_CONE:        return "cone";
        case PHYSICSSHAPE_CONVEX_HULL: return "convexHull";
        case PHYSICSSHAPE_MESH:        return "mesh";
        case PHYSICSSHAPE_HEIGHTFIELD: return "heightField";
        case PHYSICSSHAPE_PLANE:            return "plane";
        case PHYSICSSHAPE_COMPOUND:         return "compound";
        case PHYSICSSHAPE_MUTABLE_COMPOUND: return "mutableCompound";
        case PHYSICSSHAPE_DECORATED:        return "decorated";
        default:                            return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
TPhysicsShapeType
CTPhysicsShape< T >::StringToShapeType( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text == "sphere" )      return PHYSICSSHAPE_SPHERE;
    if ( text == "capsule" )     return PHYSICSSHAPE_CAPSULE;
    if ( text == "box" )         return PHYSICSSHAPE_BOX;
    if ( text == "cylinder" )    return PHYSICSSHAPE_CYLINDER;
    if ( text == "cone" )        return PHYSICSSHAPE_CONE;
    if ( text == "convexHull" )  return PHYSICSSHAPE_CONVEX_HULL;
    if ( text == "mesh" )        return PHYSICSSHAPE_MESH;
    if ( text == "heightField" ) return PHYSICSSHAPE_HEIGHTFIELD;
    if ( text == "plane" )           return PHYSICSSHAPE_PLANE;
    if ( text == "compound" )        return PHYSICSSHAPE_COMPOUND;
    if ( text == "mutableCompound" ) return PHYSICSSHAPE_MUTABLE_COMPOUND;
    if ( text == "decorated" )       return PHYSICSSHAPE_DECORATED;
    return PHYSICSSHAPE_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShape< T >::WriteScalar( CORE::CDataNode& node, const char* name, const T& value )
{
    return node.SetAttribute( CORE::CString( name ), MATH::ComponentToVariant( value ), false );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShape< T >::ReadScalar( const CORE::CDataNode& node, const char* name, T& outValue )
{
    const CORE::CDataNode::TKeyValuePair* attr = node.GetAttribute( name );
    if ( GUCEF_NULL == attr )
        return false;
    return MATH::ComponentFromVariant( attr->second, outValue );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShape< T >::ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32& outValue )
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
CTPhysicsShape< T >::SerializeBase( CORE::CDataNode& domRootNode,
                                    const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( !domRootNode.SetAttribute( CORE::CString( "shapeType" ), CORE::CString( ShapeTypeToString( m_shapeType ) ) ) ||
         !domRootNode.SetAttribute( CORE::CString( "cookedFormatVersion" ), m_cookedFormatVersion ) ||
         !domRootNode.SetAttribute( CORE::CString( "flags" ), m_flags ) ||
         !WriteScalar( domRootNode, "convexRadius", m_convexRadius ) )
    {
        return false;
    }

    CORE::CDataNode* boundsNode = domRootNode.FindOrAddChild( "localBounds", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == boundsNode )
        return false;
    boundsNode->SetName( "localBounds" );
    CORE::CDataNode* minNode = boundsNode->FindOrAddChild( "min", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* maxNode = boundsNode->FindOrAddChild( "max", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == minNode || GUCEF_NULL == maxNode )
        return false;
    minNode->SetName( "min" );
    maxNode->SetName( "max" );
    if ( !m_localBounds.min.Serialize( *minNode, settings ) || !m_localBounds.max.Serialize( *maxNode, settings ) )
        return false;

    CORE::CDataNode* massNode = domRootNode.FindOrAddChild( "unitMassProperties", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == massNode )
        return false;
    massNode->SetName( "unitMassProperties" );
    return m_unitMassProperties.Serialize( *massNode, settings );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTPhysicsShape< T >::DeserializeBase( const CORE::CDataNode& domRootNode,
                                      const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* typeAttr = domRootNode.GetAttribute( "shapeType" );
    if ( GUCEF_NULL == typeAttr )
        return false;
    const TPhysicsShapeType parsedType = StringToShapeType( typeAttr->second.AsString() );
    if ( parsedType != m_shapeType )
        return false;

    UInt32 parsedVersion = 0;
    if ( domRootNode.IsAttribute( "cookedFormatVersion" ) && !ReadUInt32( domRootNode, "cookedFormatVersion", parsedVersion ) )
        return false;

    UInt32 parsedFlags = PHYSICSSHAPEFLAG_NONE;
    if ( domRootNode.IsAttribute( "flags" ) && !ReadUInt32( domRootNode, "flags", parsedFlags ) )
        return false;

    T parsedConvexRadius = TMathTraits::Zero();
    if ( domRootNode.IsAttribute( "convexRadius" ) && !ReadScalar( domRootNode, "convexRadius", parsedConvexRadius ) )
        return false;

    TAabb3 parsedBounds;
    const CORE::CDataNode* boundsNode = domRootNode.FindChild( "localBounds" );
    if ( GUCEF_NULL != boundsNode )
    {
        const CORE::CDataNode* minNode = boundsNode->FindChild( "min" );
        const CORE::CDataNode* maxNode = boundsNode->FindChild( "max" );
        if ( GUCEF_NULL == minNode || GUCEF_NULL == maxNode ||
             !parsedBounds.min.Deserialize( *minNode, settings ) ||
             !parsedBounds.max.Deserialize( *maxNode, settings ) )
        {
            return false;
        }
    }

    TMassProps parsedMass;
    const CORE::CDataNode* massNode = domRootNode.FindChild( "unitMassProperties" );
    if ( GUCEF_NULL != massNode )
    {
        if ( !parsedMass.Deserialize( *massNode, settings ) )
            return false;
    }

    m_cookedFormatVersion = parsedVersion;
    m_flags = parsedFlags;
    m_convexRadius = parsedConvexRadius;
    m_localBounds = parsedBounds;
    m_unitMassProperties = parsedMass;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTPhysicsShape< T >::TPhysicsShapePtr
CTPhysicsShape< T >::CreateFromDataNode( const CORE::CDataNode& domRootNode,
                                         const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CDataNode::TKeyValuePair* typeAttr = domRootNode.GetAttribute( "shapeType" );
    if ( GUCEF_NULL == typeAttr )
        return TPhysicsShapePtr();

    const TPhysicsShapeType shapeType = StringToShapeType( typeAttr->second.AsString() );
    CTPhysicsShape< T >* rawShape = GUCEF_NULL;

    switch ( shapeType )
    {
        case PHYSICSSHAPE_SPHERE:      rawShape = GUCEF_NEW CTPhysicsSphereShape< T >(); break;       // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_CAPSULE:     rawShape = GUCEF_NEW CTPhysicsCapsuleShape< T >(); break;      // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_BOX:         rawShape = GUCEF_NEW CTPhysicsBoxShape< T >(); break;          // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_CYLINDER:    rawShape = GUCEF_NEW CTPhysicsCylinderShape< T >(); break;     // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_CONE:        rawShape = GUCEF_NEW CTPhysicsConeShape< T >(); break;         // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_CONVEX_HULL: rawShape = GUCEF_NEW CTPhysicsConvexHullShape< T >(); break;   // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_MESH:        rawShape = GUCEF_NEW CTPhysicsMeshShape< T >(); break;         // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_HEIGHTFIELD: rawShape = GUCEF_NEW CTPhysicsHeightFieldShape< T >(); break;  // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_PLANE:       rawShape = GUCEF_NEW CTPhysicsPlaneShape< T >(); break;        // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_COMPOUND:         rawShape = GUCEF_NEW CTPhysicsCompoundShape< T >(); break;         // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_MUTABLE_COMPOUND: rawShape = GUCEF_NEW CTPhysicsMutableCompoundShape< T >(); break;  // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        case PHYSICSSHAPE_DECORATED:        rawShape = GUCEF_NEW CTPhysicsDecoratedShape< T >(); break;        // GUCEF_ALLOC_JUSTIFIED: polymorphic shape factory returning shared ownership via CTSharedPtr
        default:                            return TPhysicsShapePtr();
    }

    TPhysicsShapePtr shapePtr = rawShape->CreateSharedPtr();
    if ( !shapePtr->Deserialize( domRootNode, settings ) )
        return TPhysicsShapePtr();
    return shapePtr;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShape< Float32 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShape< Float64 > )
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( CTPhysicsShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
