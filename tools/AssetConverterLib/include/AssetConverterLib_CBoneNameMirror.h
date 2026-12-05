/*
 *  AssetConverterLib: swaps the side markers of bone names (left and right) for the mirroring of rigs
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

#ifndef ASSETCONVERTERLIB_CBONENAMEMIRROR_H
#define ASSETCONVERTERLIB_CBONENAMEMIRROR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The naming convention that tells the side of a bone */
enum EBoneNameRule
{
    BONENAMERULE_AUTO = 0      ,   /**< "auto": every convention below, the words first, then separated letters, then joined letters */
    BONENAMERULE_LETTER        ,   /**< "L/R": the letter as a part of its own next to any separator (Bip01 L Thigh, R-Hand), or joined in camel case (LArm, ArmL) */
    BONENAMERULE_WORD          ,   /**< "Left/Right": the words, in lower, capitalised or upper case (LeftArm, arm_left, HAND_RIGHT, leftLeg) */
    BONENAMERULE_UNDERSCORE    ,   /**< "_l/_r": the letter next to an underscore (arm_l, R_hand, thigh_l_01) */
    BONENAMERULE_DOT               /**< ".L/.R": the letter next to a dot (hand.L, shin.R.001) */
};
typedef enum EBoneNameRule TBoneNameRule;

/*-------------------------------------------------------------------------*/

/**
 *  The name of the bone on the other side: left markers become right ones and the reverse, keeping their case, so that
 *  mirroring a mirrored name gives the name back.
 *
 *  A marker only counts where it stands for itself: "Upright", "Bright" and "Leftover" name no side, nor does the L of
 *  "LOD". A name with markers of both sides is ambiguous and is not swapped. For a name that is not swapped the caller
 *  decides: a bone on the mirror plane is its own mirror image, any other gets GetFallbackName().
 *  Names are UTF-8; the markers are ASCII, every other byte is kept as it is.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CBoneNameMirror
{
    public:

    static const CORE::CString FallbackSuffix;      /**< "_mirror" */

    /** The rule of the text ("auto" or empty, "L/R", "Left/Right", "_l/_r", ".L/.R"); false for another text */
    static bool ParseRule( const CORE::CString& text, TBoneNameRule& rule );

    /** The name of the other side; false (and 'mirrored' unchanged) when the name names no side by the rule, or both */
    static bool Mirror( const CORE::CString& name, TBoneNameRule rule, CORE::CString& mirrored );

    /** The name of the mirror image of a bone whose name names no side: the name plus FallbackSuffix, never numbered */
    static CORE::CString GetFallbackName( const CORE::CString& name );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CBONENAMEMIRROR_H ? */
