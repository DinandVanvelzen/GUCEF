/*
 *  assetcookerOGRECOMMON: the keys of a bone in a clip of the plan of a skeleton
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANTRACK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANTRACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The keys of one bone in one clip of a CSkeletonPlan, in the order of their times. A key holds the offset from the binding
 *  pose of the bone: the translation to add, the rotation and the scale to multiply by
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CSkeletonPlanTrack
{
    public:

    CSkeletonPlanTrack( UInt32 bone = 0 );

    /** The index of the bone in the plan */
    UInt32 GetBone( void ) const;

    UInt32 GetKeyCount( void ) const;

    Float32 GetKeyTime( UInt32 key ) const;

    const MATH::TFloat32Transform3D& GetKey( UInt32 key ) const;

    /** Adds a key behind the others */
    void AddKey( Float32 time, const MATH::TFloat32Transform3D& offset );

    /** Keeps the keys whose number is in 'keys', which rises */
    void KeepKeys( const GUCEF::vector< UInt32 >& keys );

    private:

    UInt32 m_bone;
    GUCEF::vector< Float32 > m_times;
    GUCEF::vector< MATH::TFloat32Transform3D > m_offsets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANTRACK_H ? */
