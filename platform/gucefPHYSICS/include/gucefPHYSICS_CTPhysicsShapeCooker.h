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

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H
#define GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H
#include "gucefPHYSICS_CTPhysicsShapeDesc.h"
#define GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPEDESC_H ? */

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
 *  Synchronous and asynchronous cooker producing immutable CTPhysicsShape instances
 *  from portable CTPhysicsShapeDesc descriptions (design §5.2).
 *
 *  - Rejects non-uniform scale on analytic shapes (sphere, capsule, box, cylinder, cone, plane).
 *  - Bakes arbitrary (including non-uniform/mirrored) scale into convex hull and mesh vertices.
 *  - Uses GEOMETRY::CQuickHull3DCore to build convex hull faces when only points are provided.
 *  - Builds mesh BVHs and active-edge flags via CTPhysicsMeshShape / CTPhysicsHeightFieldShape.
 *  - Detects stale cookedFormatVersion entries in descriptions and re-cooks with a log line.
 */
template < typename T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsShapeCooker
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef CTPhysicsKindTraits< T > TKindTraits;
    typedef MATH::CTPoint3D< T > TPoint3;
    typedef MATH::CTVector3D< T > TVector3;
    typedef CTPhysicsShapeDesc< T > TShapeDesc;
    typedef CTPhysicsShape< T > TShape;
    typedef typename TShape::TPhysicsShapePtr TPhysicsShapePtr;

    /** Synchronously cooks 'desc' into 'outShape' on the calling thread */
    static TPhysicsResult Cook( const TShapeDesc& desc, TPhysicsShapePtr& outShape );

    /**
     *  Asynchronously cooks 'desc' on 'threadPool' (uses default PhysicsWorkers pool when null).
     *  The returned future completes with the cooked TPhysicsShapePtr stored as CICloneable
     *  task data (accessible via future.GetResult()->GetTaskData()).
     */
    static CORE::CFutureResult CookAsync( const TShapeDesc& desc, CORE::ThreadPoolPtr threadPool = CORE::ThreadPoolPtr() );

    /** Returns a short human-readable string for a TPhysicsResult */
    static const char* ResultToString( TPhysicsResult result );

    private:

    static TPhysicsResult CookConvexHull( const TShapeDesc& desc, TPhysicsShapePtr& outShape );
    static TPhysicsResult CookMesh( const TShapeDesc& desc, TPhysicsShapePtr& outShape );
    static TPhysicsResult CookHeightField( const TShapeDesc& desc, TPhysicsShapePtr& outShape );
    static TPhysicsResult CookCompound( const TShapeDesc& desc, TPhysicsShapePtr& outShape );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeCooker< Float32 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeCooker< Float64 > )
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( CTPhysicsShapeCooker< MATH::TFixed32_32 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSHAPECOOKER_H ? */
