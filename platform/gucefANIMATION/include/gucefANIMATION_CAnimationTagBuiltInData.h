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

#ifndef GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H
#define GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#include "gucefANIMATION_CAnimationTagVocabulary.h"
#define GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#endif /* GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H ? */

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
 *  The delivered tag vocabularies, compiled in so the module works without a data mount: those of the profiles
 *  "humanoid", "quadruped", "bird" and "serpent". The files in the data folder of the module (tagvocabularies) hold
 *  the same vocabularies.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationTagBuiltInData
{
    public:

    static void ObtainProfileIds( CORE::CString::StringVector& profileIds );

    /** False, leaving 'vocabulary' without tags, for a profile without a delivered vocabulary */
    static bool CreateVocabulary( const CORE::CString& profileId, CAnimationTagVocabulary& vocabulary );

    private:

    CAnimationTagBuiltInData( void );    /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONTAGBUILTINDATA_H ? */
