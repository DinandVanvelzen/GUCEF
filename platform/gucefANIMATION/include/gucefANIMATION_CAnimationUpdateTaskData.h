/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H
#define GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAnimationUpdateBatch;

/** What CAnimationUpdateBatch::BeginUpdateAsync() asks the update task to do, and what came of it */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationUpdateTaskData : public CORE::CICloneable
{
    public:

    CAnimationUpdateBatch* batch;       /**< not owned; the batch waits for the task before it goes */
    Float32 dt;
    bool ran;                           /**< set by the task: the update ran */
    bool success;                       /**< set by the task: every instance evaluated and no chunk failed */

    CAnimationUpdateTaskData( void );

    CAnimationUpdateTaskData( CAnimationUpdateBatch* updateBatch, Float32 deltaTime );

    CAnimationUpdateTaskData( const CAnimationUpdateTaskData& src );

    virtual ~CAnimationUpdateTaskData() GUCEF_VIRTUAL_OVERRIDE;

    CAnimationUpdateTaskData& operator=( const CAnimationUpdateTaskData& src );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONUPDATETASKDATA_H ? */
