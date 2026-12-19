/*
 *  assetcookerOGRECOMMON: a bone of the plan of a skeleton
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANBONE_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANBONE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** A bone of a CSkeletonPlan */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CSkeletonPlanBone
{
    public:

    CSkeletonPlanBone( void );

    /** The name of the bone, unique in the skeleton */
    const CORE::CString& GetName( void ) const;

    void SetName( const CORE::CString& name );

    /** The index of the parent bone, -1 for a root */
    Int32 GetParent( void ) const;

    void SetParent( Int32 parent );

    /** The transform relative to the parent bone (or to the scene) that the vertices are bound in */
    const MATH::TFloat32Transform3D& GetBindingPose( void ) const;

    void SetBindingPose( const MATH::TFloat32Transform3D& pose );

    private:

    CORE::CString m_name;
    Int32 m_parent;
    MATH::TFloat32Transform3D m_bindingPose;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLANBONE_H ? */
