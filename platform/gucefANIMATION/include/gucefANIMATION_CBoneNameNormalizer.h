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

#ifndef GUCEF_ANIMATION_CBONENAMENORMALIZER_H
#define GUCEF_ANIMATION_CBONENAMENORMALIZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/**
 *  Takes a bone name apart so names of different naming conventions can be compared:
 *    - a namespace up to the last ':' or '|' and the tool prefixes "mixamorig", "DEF-", "ORG-", "MCH-", "Bip01" and
 *      "J_Bip_" are cut off
 *    - the rest is split at separators, at changes of case and between letters and digits, and lower cased
 *    - the side is taken from the words "left", "right" and "center", else from a single letter "l" or "r" at the
 *      start or the end
 *    - the numbers are separated from the words
 *
 *  Bytes outside ASCII count as letters, so names in other scripts stay whole words. The normaliser has no state
 *  besides the added prefixes; Normalize() may be called from several threads.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBoneNameNormalizer
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef GUCEF::vector< UInt32 > TNumberVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SBoneName
    {
        CORE::CString original;
        CORE::CString strippedName;     /**< the name without namespace and tool prefix */
        CORE::CString removedPrefix;    /**< what was cut off, empty when nothing */
        TStringVector words;            /**< lower case, without the side and the numbers */
        CORE::CString key;              /**< the words written together: "upper_arm", "UpperArm" and "upperarm" are one */
        TNumberVector numbers;          /**< in the order of the name */
        TNumberVector paddedWidths;     /**< per number its digit count when written with leading zeros ("01", "001"), else 0 */
        TRoleSide side;
        TBoneSideSource sideSource;     /**< what decided the side */
        bool isGeneric;                 /**< the name says nothing about the body: "Bone_012", "joint3", "42" */

        SBoneName( void ) : original(), strippedName(), removedPrefix(), words(), key(), numbers(), paddedWidths(), side( ROLESIDE_CENTER ), sideSource( BONESIDESOURCE_NONE ), isGeneric( true ) {}

        /** The last number of the name, -1 when it has none */
        Int32 GetIndex( void ) const;
    };

    CBoneNameNormalizer( void );

    /** A further prefix to cut off, compared without regard to case */
    void AddPrefix( const CORE::CString& prefix );

    void Normalize( const CORE::CString& name, SBoneName& result ) const;

    /** The lower case words and numbers of a text, each number a token of its own */
    static void Tokenize( const CORE::CString& text, TStringVector& tokens );

    private:

    TStringVector m_prefixes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBONENAMENORMALIZER_H ? */
