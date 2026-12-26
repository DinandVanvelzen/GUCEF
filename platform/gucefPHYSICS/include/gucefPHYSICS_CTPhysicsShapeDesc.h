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

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H
#define GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#include "gucefPHYSICS_CTPhysicsShape.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {
class CDataNode;
class CDataNodeSerializableSettings;
}
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Portable description of any of the 10 supported physics shape types (design §5.2).
 *  Input to CTPhysicsShapeCooker::Cook / CookAsync and backend plugins.
 *  Supports optional embedded cooked shape serialization with format-version tracking.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsShapeDesc
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTPoint3D< T > TPoint3;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTTransform3D< T > TTransform3;
    typedef CTPhysicsShape< T > TShape;
    typedef typename TShape::TPhysicsShapePtr TPhysicsShapePtr;

    /** Child entry for compound shape descriptions */
    class GUCEF_PHYSICS_TEMPLATE_PUBLIC CChildDesc
    {
        public:

        GUCEF::vector< CTPhysicsShapeDesc< T > > m_desc;   /**< 0 or 1 element (avoids incomplete value member in C++98) */
        TTransform3 m_localTransform;

        CChildDesc( void ) : m_desc(), m_localTransform() {}
        CChildDesc( const CTPhysicsShapeDesc< T >& childDesc, const TTransform3& localTransform )
            : m_desc( 1, childDesc )
            , m_localTransform( localTransform )
        {
        }

        bool IsValid( void ) const { return !m_desc.empty(); }
        const CTPhysicsShapeDesc< T >& GetDesc( void ) const { return m_desc[ 0 ]; }
        CTPhysicsShapeDesc< T >& GetDesc( void ) { return m_desc[ 0 ]; }
    };

    CTPhysicsShapeDesc( void );
    CTPhysicsShapeDesc( const CTPhysicsShapeDesc& src );
    ~CTPhysicsShapeDesc();

    CTPhysicsShapeDesc& operator=( const CTPhysicsShapeDesc& src );

    /*---- Named factories ----*/

    static CTPhysicsShapeDesc Sphere( const T& radius );
    static CTPhysicsShapeDesc Capsule( const T& radius, const T& halfHeight );
    static CTPhysicsShapeDesc Box( const TVector3& halfExtents, const T& convexRadius = TMathTraits::Zero() );
    static CTPhysicsShapeDesc Cylinder( const T& radius, const T& halfHeight, const T& convexRadius = TMathTraits::Zero() );
    static CTPhysicsShapeDesc Cone( const T& radius, const T& height, const T& convexRadius = TMathTraits::Zero() );
    static CTPhysicsShapeDesc ConvexHullPoints( const GUCEF::vector< TPoint3 >& points,
                                                const T& convexRadius = TMathTraits::Zero(),
                                                Float64 mergeToleranceFactor = 3.0 );
    static CTPhysicsShapeDesc ConvexHull( const GUCEF::vector< TPoint3 >& vertices,
                                          const GUCEF::vector< UInt32 >& faceIndices,
                                          const GUCEF::vector< UInt32 >& faceSizes,
                                          const T& convexRadius = TMathTraits::Zero() );
    static CTPhysicsShapeDesc Mesh( const GUCEF::vector< TPoint3 >& vertices,
                                    const GUCEF::vector< UInt32 >& indices );
    static CTPhysicsShapeDesc HeightField( const GUCEF::vector< T >& heights,
                                           UInt32 width,
                                           UInt32 depth,
                                           const TPoint3& origin,
                                           const T& cellSizeX,
                                           const T& cellSizeZ );
    static CTPhysicsShapeDesc Plane( const TVector3& normal, const T& offset );
    static CTPhysicsShapeDesc Compound( void );

    /** Appends a child shape description with local transform to a compound description */
    void AddChild( const CTPhysicsShapeDesc& childDesc, const TTransform3& localTransform = TTransform3::Identity() );

    /** True when scale components are equal within kind tolerance (analytic shapes require uniform scale) */
    bool HasUniformScale( void ) const;

    /** Resets to empty unknown description */
    void Clear( void );

    /** Attaches or clears an optional pre-cooked shape cache entry */
    void AttachCookedShape( const TPhysicsShapePtr& shape );
    void ClearCookedData( void );

    /*---- DataNode serialization (with optional embedded cooked shape) ----*/

    bool Serialize( CORE::CDataNode& node, bool includeCookedData = false ) const;
    bool Deserialize( const CORE::CDataNode& node );

    bool Serialize( CORE::CDataNode& node,
                    const CORE::CDataNodeSerializableSettings& settings,
                    bool includeCookedData = false ) const;
    bool Deserialize( const CORE::CDataNode& node,
                      const CORE::CDataNodeSerializableSettings& settings );

    /*---- Accessors ----*/

    TPhysicsShapeType GetShapeType( void ) const { return m_shapeType; }
    void SetShapeType( TPhysicsShapeType shapeType ) { m_shapeType = shapeType; }

    const TVector3& GetScale( void ) const { return m_scale; }
    void SetScale( const TVector3& scale ) { m_scale = scale; }

    const T& GetConvexRadius( void ) const { return m_convexRadius; }
    void SetConvexRadius( const T& convexRadius ) { m_convexRadius = convexRadius; }

    const T& GetRadius( void ) const { return m_radius; }
    void SetRadius( const T& radius ) { m_radius = radius; }

    const T& GetHalfHeight( void ) const { return m_halfHeight; }
    void SetHalfHeight( const T& halfHeight ) { m_halfHeight = halfHeight; }

    const T& GetHeight( void ) const { return m_height; }
    void SetHeight( const T& height ) { m_height = height; }

    const TVector3& GetHalfExtents( void ) const { return m_halfExtents; }
    void SetHalfExtents( const TVector3& halfExtents ) { m_halfExtents = halfExtents; }

    const TVector3& GetPlaneNormal( void ) const { return m_planeNormal; }
    void SetPlaneNormal( const TVector3& normal ) { m_planeNormal = normal; }

    const T& GetPlaneOffset( void ) const { return m_planeOffset; }
    void SetPlaneOffset( const T& offset ) { m_planeOffset = offset; }

    const GUCEF::vector< TPoint3 >& GetVertices( void ) const { return m_vertices; }
    GUCEF::vector< TPoint3 >& GetVertices( void ) { return m_vertices; }

    const GUCEF::vector< UInt32 >& GetIndices( void ) const { return m_indices; }
    GUCEF::vector< UInt32 >& GetIndices( void ) { return m_indices; }

    const GUCEF::vector< UInt32 >& GetFaceSizes( void ) const { return m_faceSizes; }
    GUCEF::vector< UInt32 >& GetFaceSizes( void ) { return m_faceSizes; }

    Float64 GetQuickHullToleranceFactor( void ) const { return m_quickHullToleranceFactor; }
    void SetQuickHullToleranceFactor( Float64 factor ) { m_quickHullToleranceFactor = factor; }

    const GUCEF::vector< T >& GetHeights( void ) const { return m_heights; }
    GUCEF::vector< T >& GetHeights( void ) { return m_heights; }

    UInt32 GetHeightFieldWidth( void ) const { return m_hfWidth; }
    UInt32 GetHeightFieldDepth( void ) const { return m_hfDepth; }
    const TPoint3& GetHeightFieldOrigin( void ) const { return m_hfOrigin; }
    const T& GetHeightFieldCellSizeX( void ) const { return m_hfCellSizeX; }
    const T& GetHeightFieldCellSizeZ( void ) const { return m_hfCellSizeZ; }

    const GUCEF::vector< CChildDesc >& GetChildren( void ) const { return m_children; }
    GUCEF::vector< CChildDesc >& GetChildren( void ) { return m_children; }

    bool HasCookedData( void ) const { return m_hasCookedData; }
    UInt32 GetCookedFormatVersion( void ) const { return m_cookedFormatVersion; }
    void SetCookedFormatVersion( UInt32 version ) { m_cookedFormatVersion = version; m_hasCookedData = true; }
    const TPhysicsShapePtr& GetCookedShape( void ) const { return m_cookedShape; }

    private:

    static bool WriteScalar( CORE::CDataNode& node, const char* name, const T& value );
    static bool ReadScalar( const CORE::CDataNode& node, const char* name, T& outValue );
    static bool ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32& outValue );

    TPhysicsShapeType m_shapeType;
    TVector3 m_scale;
    T m_convexRadius;

    /* Analytic & plane parameters */
    T m_radius;
    T m_halfHeight;
    T m_height;
    TVector3 m_halfExtents;
    TVector3 m_planeNormal;
    T m_planeOffset;

    /* Convex hull / mesh geometry */
    GUCEF::vector< TPoint3 > m_vertices;
    GUCEF::vector< UInt32 > m_indices;
    GUCEF::vector< UInt32 > m_faceSizes;
    Float64 m_quickHullToleranceFactor;

    /* Heightfield parameters */
    GUCEF::vector< T > m_heights;
    UInt32 m_hfWidth;
    UInt32 m_hfDepth;
    TPoint3 m_hfOrigin;
    T m_hfCellSizeX;
    T m_hfCellSizeZ;

    /* Compound children */
    GUCEF::vector< CChildDesc > m_children;

    /* Optional embedded cooked data cache & version guard */
    bool m_hasCookedData;
    UInt32 m_cookedFormatVersion;
    TPhysicsShapePtr m_cookedShape;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeDesc< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeDesc< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeDesc< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H ? */
