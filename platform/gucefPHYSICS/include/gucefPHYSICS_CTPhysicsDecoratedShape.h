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

#ifndef GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H
#define GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H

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
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Decorator shape wrapping any inner cooked shape with a local offset, rotation,
 *  uniform scale, and optional explicit centre-of-mass shift without duplicating
 *  the inner shape's cooked data (design §5.1).
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsDecoratedShape : public CTPhysicsShape< T >
{
    public:

    typedef CTPhysicsShape< T > TBase;
    typedef typename TBase::TPoint3 TPoint3;
    typedef typename TBase::TVector3 TVector3;
    typedef typename TBase::TAabb3 TAabb3;
    typedef typename TBase::TMassProps TMassProps;
    typedef typename TBase::TPhysicsShapePtr TPhysicsShapePtr;
    typedef MATH::CTQuaternion< T > TQuat;
    typedef MATH::CTTransform3D< T > TTransform3;

    CTPhysicsDecoratedShape( void );
    CTPhysicsDecoratedShape( const TPhysicsShapePtr& innerShape,
                             const TVector3& localOffset = TVector3(),
                             const TQuat& localRotation = TQuat(),
                             const T& uniformScale = TBase::TMathTraits::One(),
                             const TVector3& comOffset = TVector3(),
                             bool hasComOffset = false );
    CTPhysicsDecoratedShape( const CTPhysicsDecoratedShape& src );
    virtual ~CTPhysicsDecoratedShape() GUCEF_VIRTUAL_OVERRIDE;

    CTPhysicsDecoratedShape& operator=( const CTPhysicsDecoratedShape& src );

    bool Configure( const TPhysicsShapePtr& innerShape,
                    const TVector3& localOffset,
                    const TQuat& localRotation,
                    const T& uniformScale,
                    const TVector3& comOffset,
                    bool hasComOffset );

    const TPhysicsShapePtr& GetInnerShape( void ) const { return m_innerShape; }
    const TVector3& GetLocalOffset( void ) const { return m_localOffset; }
    const TQuat& GetLocalRotation( void ) const { return m_localRotation; }
    const T& GetUniformScale( void ) const { return m_uniformScale; }
    const TVector3& GetCenterOfMassOffset( void ) const { return m_comOffset; }
    bool HasCenterOfMassOffset( void ) const { return m_hasComOffset; }

    /** Returns the composed local transform (localOffset, localRotation, uniformScale) */
    TTransform3 GetLocalTransform( void ) const;

    /** Recomputes transformed local bounds and shifted/scaled mass properties */
    void RecomputeDerived( void );

    virtual bool IsConvex( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SupportsDynamicBody( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Serialize( CORE::CDataNode& domRootNode,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Deserialize( const CORE::CDataNode& domRootNode,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    TPhysicsShapePtr m_innerShape;
    TVector3 m_localOffset;
    TQuat m_localRotation;
    T m_uniformScale;
    TVector3 m_comOffset;
    bool m_hasComOffset;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsDecoratedShape< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsDecoratedShape< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsDecoratedShape< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSDECORATEDSHAPE_H ? */
