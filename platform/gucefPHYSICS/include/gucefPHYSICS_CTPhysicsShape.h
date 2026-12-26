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

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPE_H
#define GUCEF_PHYSICS_CTPHYSICSSHAPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef GUCEF_PHYSICS_CTMASSPROPERTIES_H
#include "gucefPHYSICS_CTMassProperties.h"
#define GUCEF_PHYSICS_CTMASSPROPERTIES_H
#endif /* GUCEF_PHYSICS_CTMASSPROPERTIES_H ? */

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
 *  Abstract immutable base class for all cooked physics shapes (design §5.1).
 *  Owned and shared via CORE::CTSharedPtr< CTPhysicsShape< T >, MT::CMutex >.
 *  Carries type tag, local bounds, unit-density mass properties, convex radius,
 *  and cooked format version for stale-cache detection on DataNode load.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsShape
    : public CORE::CTSharedObjCreator< CTPhysicsShape< T >, MT::CMutex >
    , public CORE::CIDataNodeSerializable
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTPoint3D< T > TPoint3;
    typedef MATH::CTVector3D< T > TVector3;
    typedef GEOMETRY::CTAxisAlignedBox3D< T > TAabb3;
    typedef CTMassProperties< T > TMassProps;
    typedef CORE::CTSharedPtr< CTPhysicsShape< T >, MT::CMutex > TPhysicsShapePtr;

    enum { CurrentCookedFormatVersion = 1 };

    virtual ~CTPhysicsShape() GUCEF_VIRTUAL_OVERRIDE;

    TPhysicsShapeType GetShapeType( void ) const { return m_shapeType; }
    const TAabb3& GetLocalBounds( void ) const { return m_localBounds; }
    const TMassProps& GetUnitMassProperties( void ) const { return m_unitMassProperties; }
    const T& GetConvexRadius( void ) const { return m_convexRadius; }
    UInt32 GetCookedFormatVersion( void ) const { return m_cookedFormatVersion; }
    UInt32 GetFlags( void ) const { return m_flags; }

    /** True when cooked data is present and matches CurrentCookedFormatVersion */
    bool IsCookedDataCurrent( void ) const;

    /** True when the shape experienced degenerate input and used a fallback */
    bool IsDegenerateFallback( void ) const { return 0 != ( m_flags & PHYSICSSHAPEFLAG_DEGENERATE_FALLBACK ); }

    /** True for convex shapes that support dynamic bodies directly */
    virtual bool IsConvex( void ) const = 0;

    /** True for shapes allowed on dynamic bodies (false for mesh, heightfield, plane) */
    virtual bool SupportsDynamicBody( void ) const { return true; }

    /** Convenience DataNode serialization with default settings */
    bool Serialize( CORE::CDataNode& domRootNode ) const;
    bool Deserialize( const CORE::CDataNode& domRootNode );

    virtual bool Serialize( CORE::CDataNode& domRootNode,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE = 0;
    virtual bool Deserialize( const CORE::CDataNode& domRootNode,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE = 0;

    /** Instantiates and deserializes a concrete cooked shape from a DataNode (returns empty ptr on failure) */
    static TPhysicsShapePtr CreateFromDataNode( const CORE::CDataNode& domRootNode,
                                                const CORE::CDataNodeSerializableSettings& settings );

    /** Returns a human-readable ASCII name for a shape type */
    static const char* ShapeTypeToString( TPhysicsShapeType shapeType );

    /** Parses a shape type name; returns PHYSICSSHAPE_UNKNOWN if unrecognized */
    static TPhysicsShapeType StringToShapeType( const CORE::CString& text );

    protected:

    explicit CTPhysicsShape( TPhysicsShapeType shapeType );
    CTPhysicsShape( const CTPhysicsShape& src );
    CTPhysicsShape& operator=( const CTPhysicsShape& src );

    bool SerializeBase( CORE::CDataNode& domRootNode,
                        const CORE::CDataNodeSerializableSettings& settings ) const;
    bool DeserializeBase( const CORE::CDataNode& domRootNode,
                          const CORE::CDataNodeSerializableSettings& settings );

    void SetLocalBounds( const TAabb3& bounds ) { m_localBounds = bounds; }
    void SetUnitMassProperties( const TMassProps& props ) { m_unitMassProperties = props; }
    void SetConvexRadius( const T& convexRadius ) { m_convexRadius = convexRadius; }
    void SetCookedFormatVersion( UInt32 version ) { m_cookedFormatVersion = version; }
    void SetFlags( UInt32 flags ) { m_flags = flags; }
    void AddFlags( UInt32 flags ) { m_flags |= flags; }

    static bool WriteScalar( CORE::CDataNode& node, const char* name, const T& value );
    static bool ReadScalar( const CORE::CDataNode& node, const char* name, T& outValue );
    static bool ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32& outValue );

    TPhysicsShapeType m_shapeType;
    TAabb3 m_localBounds;
    TMassProps m_unitMassProperties;
    T m_convexRadius;
    UInt32 m_cookedFormatVersion;
    UInt32 m_flags;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShape< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShape< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPE_H ? */
