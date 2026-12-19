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

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H
#define GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLE_H
#include "gucefINPUT_CInputAxisSample.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLE_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLE_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CInputActionEvaluator;

/**
 *  Builds the CInputAxisSample of a 2D action once per input pulse for a consumer that follows a stick, such as a
 *  radial menu: the processed vector is the value of the action, the raw vector the value of the control, the dead
 *  zones those of the stick response or dead zone modifier of the action or of its mapping of the control, and the
 *  sample is releasing while the raw magnitude falls faster than the release speed.
 *
 *  The sample has y positive downwards (screen convention); control paths have y positive upwards, so y is flipped.
 *  One builder per action that is followed: it remembers the previous raw vector.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputAxisSampleBuilder
{
    public:

    static const Float32 DefaultNoiseFloor;     /**< 0.02 */
    static const Float32 DefaultReleaseSpeed;   /**< 6 throws per second */

    CInputAxisSampleBuilder( void );

    /**
     *  Fills the sample from the evaluator after its update.
     *  @return whether the sample is to be delivered: the raw magnitude is above the noise floor, or it is the first
     *          sample at rest after one that was not
     */
    bool Build( const CInputActionEvaluator& evaluator     ,
                const CString& actionName                  ,
                const CInputControlPath& controlPath       ,
                const UInt64 timeInMicroseconds            ,
                const UInt64 frameSerial                   ,
                CInputAxisSample& sample                   );

    void SetNoiseFloor( const Float32 noiseFloor );
    Float32 GetNoiseFloor( void ) const;

    void SetReleaseSpeed( const Float32 throwsPerSecond );
    Float32 GetReleaseSpeed( void ) const;

    /** Forgets the previous sample */
    void Reset( void );

    private:

    Float32 m_noiseFloor;
    Float32 m_releaseSpeed;
    Float32 m_lastRawMagnitude;
    UInt64 m_lastTime;
    bool m_hasLast;
    bool m_wasAtRest;
    bool m_isReleasing;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H ? */
