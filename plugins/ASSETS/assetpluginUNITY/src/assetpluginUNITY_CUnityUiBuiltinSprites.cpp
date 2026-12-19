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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#include "assetpluginUNITY_CUnityUiBuiltinSprites.h"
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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The file IDs of the sprites of the default UI skin; the ids and the radii are declared (see the class) and to be checked against an editor */
const CUnityUiBuiltinSprites::SInfo Sprites[] =
{
    { 10905, "UISprite", UNITYUI_SHAPE_ROUNDEDBOX, 8, 10 },
    { 10907, "Background", UNITYUI_SHAPE_ROUNDEDBOX, 4, 4 },
    { 10911, "InputFieldBackground", UNITYUI_SHAPE_ROUNDEDBOX, 4, 4 },
    { 10913, "Knob", UNITYUI_SHAPE_CIRCLE, 0, 0 },
    { 10915, "Checkmark", UNITYUI_SHAPE_CHECKMARK, 0, 0 },
    { 10917, "DropdownArrow", UNITYUI_SHAPE_ARROW, 0, 0 }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnityUiBuiltinSprites::Find( Int64 fileId, SInfo& info )
{GUCEF_TRACE;

    for ( size_t s=0; s<sizeof( Sprites ) / sizeof( Sprites[ 0 ] ); ++s )
    {
        if ( Sprites[ s ].fileId == fileId )
        {
            info = Sprites[ s ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiBuiltinSprites::IsBuiltinGuid( const CORE::CString& guid )
{GUCEF_TRACE;

    return CUnityReference::BuiltinExtraGuid == guid.Lowercase();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
