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

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H
#include "gucefPHYSICS_CTPhysicsForceField.h"
#define GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H
#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class CTPhysicsWorld;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Deterministic spatial force field & area override manager (design §22.1).
 *  Evaluates fields in strict (priority, fieldId) order, tracks body overlaps
 *  to emit canonical ENTER/EXIT events, and applies forces, torques, gravity
 *  and damping overrides, wake/sleep commands, and strain accumulation.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsForceFieldManager
{
    public:

    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef SPhysicsForceFieldDesc< T, TPosition > TDesc;
    typedef SPhysicsForceFieldSample< T > TSample;
    typedef CTPhysicsForceField< T, TPosition > TField;
    typedef CTPhysicsWorld< T, TPosition > TWorld;

    CTPhysicsForceFieldManager( void );
    ~CTPhysicsForceFieldManager();

    void Clear( void );

    UInt32 AddField( const TDesc& desc );
    bool RemoveField( UInt32 fieldId );
    TField* FindField( UInt32 fieldId );
    const TField* FindField( UInt32 fieldId ) const;
    UInt32 GetFieldCount( void ) const { return static_cast< UInt32 >( m_fields.size() ); }

    /** Evaluates all active fields matching layerMask in deterministic (priority, fieldId) order */
    void EvaluateAtPoint( const TPosVector3& worldPos,
                          const TVector3& bodyVelocity,
                          UInt64 layerMask,
                          TSample& outSample ) const;

    /** Applies fields to the given world bodies and emits canonical area enter/exit events */
    void ApplyToWorld( TWorld& world,
                       const GUCEF::vector< SPhysicsObjectId >& bodyIds,
                       UInt64 defaultLayerMask,
                       GUCEF::vector< SPhysicsAreaEventRecord >& outEvents,
                       GUCEF::vector< T >* outBodyStrains = GUCEF_NULL );

    private:

    void RebuildSortOrder( void );

    GUCEF::vector< TField > m_fields;
    GUCEF::vector< UInt32 > m_sortedIndices;
    GUCEF::vector< UInt64 > m_prevOverlaps;     /**< packed (fieldId << 32) | bodyIndex, sorted */
    GUCEF::vector< UInt64 > m_currOverlaps;
    UInt32 m_nextFieldId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsForceFieldManager< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsForceFieldManager< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsForceFieldManager< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsForceFieldManager< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSFORCEFIELDMANAGER_H ? */
