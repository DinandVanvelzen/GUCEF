/*
 *  assetpluginBLEND: The name of the other side of a left or right name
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The naming convention of Blender for the two sides of a rig: a side marker at the start or the end of the name, behind or
 *  before a separator (". _ -"): "arm.L" and "arm.R", "L_hand" and "R_hand", and the words left and right in the casings
 *  "left", "Left" and "LEFT" ("LeftArm", "arm_left"). A numbering suffix (".001") stays where it is.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendSideName
{
    public:

    /** The name of the other side; false (and 'flipped' the name itself) for a name without a side marker */
    static bool Flip( const CORE::CString& name, CORE::CString& flipped );

    /** The name of the other side, or the name itself for a name without a side marker */
    static CORE::CString Flipped( const CORE::CString& name );

    private:

    CBlendSideName( void );                                         /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSIDENAME_H ? */
