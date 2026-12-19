/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_TOUCHTYPES_H
#define GUCEF_INPUT_TOUCHTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The contacts a touch frame holds; further contacts of a frame are dropped */
#define GUCEF_INPUT_MAX_TOUCH_POINTS    10

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The phase of a contact in a touch frame. The numbers are part of the plugin API */
enum ETouchPhase
{
    TOUCHPHASE_BEGAN = 0    ,
    TOUCHPHASE_MOVED        ,
    TOUCHPHASE_STATIONARY   ,
    TOUCHPHASE_ENDED        ,
    TOUCHPHASE_CANCELLED    ,   /**< the system took the contact (a palm, a system gesture) */

    TOUCHPHASE_COUNT
};
typedef enum ETouchPhase ETouchPhase;

/** What touches. The numbers are part of the plugin API */
enum ETouchToolType
{
    TOUCHTOOLTYPE_UNKNOWN = 0   ,
    TOUCHTOOLTYPE_FINGER        ,
    TOUCHTOOLTYPE_STYLUS        ,
    TOUCHTOOLTYPE_ERASER        ,
    TOUCHTOOLTYPE_PALM          ,

    TOUCHTOOLTYPE_COUNT
};
typedef enum ETouchToolType ETouchToolType;

/** Flags of a contact. The numbers are part of the plugin API */
enum ETouchPointFlag
{
    TOUCHPOINTFLAG_CANCELLED_BY_SYSTEM  = 0x01 ,
    TOUCHPOINTFLAG_HOVERING             = 0x02     /**< a stylus in proximity, not touching */
};
typedef enum ETouchPointFlag ETouchPointFlag;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** "began", "moved", "stationary", "ended", "cancelled" */
GUCEF_INPUT_PUBLIC_CPP const char* TouchPhaseToString( ETouchPhase phase );

GUCEF_INPUT_PUBLIC_CPP bool StringToTouchPhase( const CString& name, ETouchPhase& phase );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_TOUCHTYPES_H ? */
