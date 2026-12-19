/*
 *  assetpluginUNITY: the built-in sprites of the Unity UI skin and their declared equivalents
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a built-in sprite of the UI skin of the editor looks like */
enum EUnityUiBuiltinShape
{
    UNITYUI_SHAPE_UNKNOWN = 0 ,
    UNITYUI_SHAPE_ROUNDEDBOX  ,   /**< a rounded rectangle that stretches in nine parts */
    UNITYUI_SHAPE_CIRCLE      ,   /**< a disc (the knob of a slider) */
    UNITYUI_SHAPE_CHECKMARK   ,   /**< the mark of a toggle: drawn by the check box of the layout */
    UNITYUI_SHAPE_ARROW           /**< the arrow of a drop down: drawn by the combo box of the layout */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The sprites of the built-in UI skin of the editor (the GUID 0000000000000000f000000000000000, "unity_builtin_extra"). They are not
 *  in any pack, so the converter names a declared equivalent for each: a vector rounded box with a corner radius, a disc, or the
 *  mark and the arrow the check box and the combo box of the layout draw themselves. The radii here are declared, not measured
 *  from the editor's images; the substitution is reported for every layout that uses one.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiBuiltinSprites
{
    public:

    class SInfo
    {
        public:

        Int64 fileId;
        const char* name;               /**< the name of the sprite in the editor */
        EUnityUiBuiltinShape shape;
        Int32 cornerRadius;             /**< ROUNDEDBOX: the radius of the corners in pixels of the 32 pixel sprite */
        Int32 border;                   /**< ROUNDEDBOX: the 9-slice border of the sprite in pixels */
    };

    /** The sprite with the file ID in the built-in extra resources; false for an ID the table does not have */
    static bool Find( Int64 fileId, SInfo& info );

    /** Whether the GUID is that of the built-in extra resources */
    static bool IsBuiltinGuid( const CORE::CString& guid );

    private:

    CUnityUiBuiltinSprites( void ); /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILTINSPRITES_H ? */
