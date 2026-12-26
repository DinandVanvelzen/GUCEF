/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CPOINTERMOTIONMODEL_H
#define GUCEF_GUI_CPOINTERMOTIONMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Abstract base class for computing synthetic pointer trajectories and durations.
 */
class GUCEF_GUI_PUBLIC_CPP CPointerMotionModel
{
    public:

    // GUCEF_STRUCT_JUSTIFIED: Simple timed sample value record akin to std::pair
    struct SMotionSample
    {
        Int32 x;
        Int32 y;
        UInt32 timeMs;

        SMotionSample( void ) : x( 0 ), y( 0 ), timeMs( 0 ) {}
        SMotionSample( Int32 sx, Int32 sy, UInt32 st ) : x( sx ), y( sy ), timeMs( st ) {}

        bool operator==( const SMotionSample& other ) const
        {
            return x == other.x && y == other.y && timeMs == other.timeMs;
        }

        bool operator!=( const SMotionSample& other ) const
        {
            return !( *this == other );
        }
    };
    typedef struct SMotionSample TMotionSample;
    typedef GUCEF::vector< SMotionSample > TMotionSampleVector;

    virtual ~CPointerMotionModel();

    /** Computes the expected move duration in milliseconds */
    virtual UInt32 ComputeDurationMs( Int32 fromX              ,
                                      Int32 fromY              ,
                                      Int32 toX                ,
                                      Int32 toY                ,
                                      UInt32 targetWidth       ,
                                      Float32 speedMultiplier  ,
                                      bool skipPresentation    ) const = 0;

    /** Generates an ordered list of timed pointer samples ending at (toX, toY) */
    virtual void PlanPath( Int32 fromX                     ,
                           Int32 fromY                     ,
                           Int32 toX                       ,
                           Int32 toY                       ,
                           UInt32 targetWidth              ,
                           UInt32 seed                     ,
                           Float32 speedMultiplier         ,
                           bool skipPresentation           ,
                           TMotionSampleVector& samplesOut ) const = 0;

    protected:

    static Float32 SanitizeSpeed( Float32 speedMultiplier );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CPOINTERMOTIONMODEL_H ? */
