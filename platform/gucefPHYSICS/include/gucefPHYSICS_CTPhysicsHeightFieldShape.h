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

#ifndef GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H
#define GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Immutable cooked static heightfield shape matching GEOMETRY::CTHeightField layout:
 *  width columns (X) by depth rows (Z), height along +Y, cell (i, j) split along
 *  diagonal (i, j) -> (i + 1, j + 1):
 *      triangle 0: (i, j), (i, j + 1), (i + 1, j + 1)
 *      triangle 1: (i, j), (i + 1, j + 1), (i + 1, j)
 *  Carries per-triangle active-edge flags to suppress ghost collisions on smooth/concave edges.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsHeightFieldShape : public CTPhysicsShape< T >
{
    public:

    typedef CTPhysicsShape< T > TBase;
    typedef typename TBase::TPoint3 TPoint3;
    typedef typename TBase::TVector3 TVector3;
    typedef typename TBase::TAabb3 TAabb3;

    enum
    {
        EDGEFLAG_01 = 1 << 0,
        EDGEFLAG_12 = 1 << 1,
        EDGEFLAG_20 = 1 << 2,
        EDGEFLAG_ALL = EDGEFLAG_01 | EDGEFLAG_12 | EDGEFLAG_20
    };

    CTPhysicsHeightFieldShape( void );
    CTPhysicsHeightFieldShape( const GUCEF::vector< T >& heights,
                               UInt32 width,
                               UInt32 depth,
                               const TPoint3& origin,
                               const T& cellSizeX,
                               const T& cellSizeZ );
    CTPhysicsHeightFieldShape( const CTPhysicsHeightFieldShape& src );
    virtual ~CTPhysicsHeightFieldShape() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsHeightFieldShape& operator=( const CTPhysicsHeightFieldShape& src );

    bool SetHeightData( const GUCEF::vector< T >& heights,
                        UInt32 width,
                        UInt32 depth,
                        const TPoint3& origin,
                        const T& cellSizeX,
                        const T& cellSizeZ );

    const GUCEF::vector< T >& GetHeights( void ) const { return m_heights; }
    UInt32 GetWidth( void ) const { return m_width; }
    UInt32 GetDepth( void ) const { return m_depth; }
    const TPoint3& GetOrigin( void ) const { return m_origin; }
    const T& GetCellSizeX( void ) const { return m_cellSizeX; }
    const T& GetCellSizeZ( void ) const { return m_cellSizeZ; }
    const T& GetMinHeight( void ) const { return m_minHeight; }
    const T& GetMaxHeight( void ) const { return m_maxHeight; }
    const GUCEF::vector< UInt8 >& GetActiveEdgeFlags( void ) const { return m_activeEdgeFlags; }

    UInt32 GetTriangleCount( void ) const;
    UInt8 GetTriangleActiveEdgeFlags( UInt32 triangleIndex ) const;
    bool IsEdgeActive( UInt32 triangleIndex, UInt32 edgeIndex ) const;

    /** Recomputes min/max height, local bounds, active-edge flags and cooked flags */
    void RecomputeDerived( void );

    virtual bool IsConvex( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SupportsDynamicBody( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Serialize( CORE::CDataNode& domRootNode,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Deserialize( const CORE::CDataNode& domRootNode,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    void ComputeActiveEdgeFlags( void );
    MATH::CTVector3D< Float64 > ComputeCellTriangleNormalFloat64( UInt32 i, UInt32 j, UInt32 triInCell ) const;
    MATH::CTPoint3D< Float64 > ComputeVertexFloat64( UInt32 i, UInt32 j ) const;
    static bool IsInteriorEdgeActiveFloat64( const MATH::CTVector3D< Float64 >& nA,
                                            const MATH::CTVector3D< Float64 >& nB,
                                            const MATH::CTPoint3D< Float64 >& edgePoint,
                                            const MATH::CTPoint3D< Float64 >& oppositeB );

    GUCEF::vector< T > m_heights;
    UInt32 m_width;
    UInt32 m_depth;
    TPoint3 m_origin;
    T m_cellSizeX;
    T m_cellSizeZ;
    T m_minHeight;
    T m_maxHeight;
    GUCEF::vector< UInt8 > m_activeEdgeFlags;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsHeightFieldShape< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsHeightFieldShape< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsHeightFieldShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSHEIGHTFIELDSHAPE_H ? */
