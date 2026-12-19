/*
 *  assetpluginUNITY: the text forms of the numbers in the UI layouts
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The text forms the layout files hold numbers in: shortest decimal text for floats, whole pixels, colours as "r,g,b,a" of 0 to 255.
 *  The same value always gives the same text, so the layouts are deterministic.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiNumbers
{
    public:

    /** The value with at most 6 decimals and no trailing zeros ("0.5", "1", "-0.333333") */
    static CORE::CString FormatFloat( Float64 value );

    /** The value rounded to whole pixels; 'rounded' is set to true when rounding moved it by more than 0.01 */
    static Int32 RoundPixels( Float64 value, bool* rounded = GUCEF_NULL );

    /** A colour of the components 0 to 1 as "r,g,b,a" with whole numbers of 0 to 255 */
    static CORE::CString FormatColour( Float32 r, Float32 g, Float32 b, Float32 a );

    /** The 0 to 255 value of a component 0 to 1, clamped */
    static Int32 ToByte( Float32 component );

    /** "a,b" */
    static CORE::CString FormatPair( Float64 first, Float64 second );

    private:

    CUnityUiNumbers( void );    /**< not implemented */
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */
