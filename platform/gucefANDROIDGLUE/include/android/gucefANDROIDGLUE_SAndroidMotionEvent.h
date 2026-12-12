/*
 *  gucefANDROIDGLUE: GUCEF module that runs GUCEF applications in an Android activity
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

#ifndef GUCEF_ANDROIDGLUE_SANDROIDMOTIONEVENT_H
#define GUCEF_ANDROIDGLUE_SANDROIDMOTIONEVENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_ANDROIDGLUE_SANDROIDPOINTER_H
#include "gucefANDROIDGLUE_SAndroidPointer.h"
#define GUCEF_ANDROIDGLUE_SANDROIDPOINTER_H
#endif /* GUCEF_ANDROIDGLUE_SANDROIDPOINTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANDROIDGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#define GUCEF_ANDROIDGLUE_MAX_POINTERS 8

struct SAndroidMotionEvent
{
    CORE::Int32 action;                 /**< AMOTION_EVENT_ACTION_*, without the pointer index */
    CORE::UInt32 actionIndex;           /**< the pointer (index in pointers) that goes down or up for the pointer down and up actions */
    CORE::Int32 source;                 /**< AINPUT_SOURCE_* */
    CORE::Int32 buttonState;            /**< AMOTION_EVENT_BUTTON_* */
    CORE::Int32 metaState;              /**< AMETA_* */
    CORE::Int64 eventTimeNs;
    CORE::UInt32 pointerCount;
    SAndroidPointer pointers[ GUCEF_ANDROIDGLUE_MAX_POINTERS ];
};

typedef CORE::CTCloneableObj< SAndroidMotionEvent >  TMotionEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANDROIDGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANDROIDGLUE_SANDROIDMOTIONEVENT_H ? */
