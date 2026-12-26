/*
 *  assetpluginUNREAL: The simple collision of a body setup as the source states it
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The collision of a BodySetup or SkeletalBodySetup export (the AggGeom of the engine): the simple shapes in the space of the body,
 *  in the axes of Unreal and centimetres. A shape has its centre and rotation (x, y, z, w); sphere: radius; box: half extents
 *  (the engine stores the full lengths X, Y, Z of the box, they are halved here); capsule (sphyl): radius and the length of the
 *  cylinder part along the local Z axis of the shape without the caps; tapered capsule: radius, radius1 and length; convex: the
 *  vertices (3 per vertex) and triangle indices of the hull, with the transform of the element (convexTranslation, convexQuat,
 *  convexScale).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBodySetup
{
    public:

    enum EShapeKind
    {
        SHAPE_SPHERE = 0,
        SHAPE_BOX,
        SHAPE_CAPSULE,
        SHAPE_TAPEREDCAPSULE,
        SHAPE_CONVEX
    };

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SShape
    {
        public:

        EShapeKind kind;
        Float64 center[ 3 ];
        Float64 quat[ 4 ];
        Float64 halfExtents[ 3 ];
        Float64 radius;
        Float64 radius1;
        Float64 length;
        GUCEF::vector< Float64 > vertices;
        GUCEF::vector< UInt32 > indices;
        Float64 convexTranslation[ 3 ];
        Float64 convexQuat[ 4 ];
        Float64 convexScale[ 3 ];
        CORE::CString name;                     /**< the name of the element, empty when it has none */
        Int32 collisionEnabled;                 /**< ECollisionEnabled of the element: 0 none, 1 query only, 2 physics only, 3 query and physics; -1 when not stated */

        SShape( void );
    };

    typedef GUCEF::vector< SShape > TShapeVector;

    TShapeVector shapes;
    CORE::CString boneName;                     /**< the bone of a SkeletalBodySetup, empty for a static mesh */
    Int32 collisionTraceFlag;                   /**< ECollisionTraceFlag: 0 default, 1 simple and complex, 2 use simple as complex, 3 use complex as simple */
    Int32 physicsType;                          /**< EPhysicsType of a skeletal body: 0 default, 1 kinematic, 2 simulated */
    CORE::CString collisionProfile;             /**< the name of the collision profile of the body */
    CORE::CString physMaterial;                 /**< the object path of the physical material of the body (the override of the body instance, else the PhysMaterial of the setup); empty when the body names none */

    CUnrealBodySetup( void );

    void Clear( void );
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H ? */
