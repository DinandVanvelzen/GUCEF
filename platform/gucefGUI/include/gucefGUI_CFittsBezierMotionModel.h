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

#ifndef GUCEF_GUI_CFITTSBEZIERMOTIONMODEL_H
#define GUCEF_GUI_CFITTSBEZIERMOTIONMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CPOINTERMOTIONMODEL_H
#include "gucefGUI_CPointerMotionModel.h"
#define GUCEF_GUI_CPOINTERMOTIONMODEL_H
#endif /* GUCEF_GUI_CPOINTERMOTIONMODEL_H ? */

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
 *  Pointer motion model using Fitts's law for duration (a + b * log2(1 + D / W))
 *  and a deterministically seeded cubic Bezier path with optional overshoot and settle
 *  for long moves.
 */
class GUCEF_GUI_PUBLIC_CPP CFittsBezierMotionModel : public CPointerMotionModel
{
    public:

    CFittsBezierMotionModel( void );

    CFittsBezierMotionModel( Float32 baseMs         ,
                             Float32 slopeMs        ,
                             UInt32 minDurationMs   ,
                             UInt32 maxDurationMs   ,
                             Float32 overshootDist  );

    virtual ~CFittsBezierMotionModel();

    void SetFittsParameters( Float32 baseMs, Float32 slopeMs );

    Float32 GetBaseMs( void ) const;

    Float32 GetSlopeMs( void ) const;

    void SetDurationBounds( UInt32 minDurationMs, UInt32 maxDurationMs );

    UInt32 GetMinDurationMs( void ) const;

    UInt32 GetMaxDurationMs( void ) const;

    void SetOvershootThreshold( Float32 distancePx );

    Float32 GetOvershootThreshold( void ) const;

    virtual UInt32 ComputeDurationMs( Int32 fromX              ,
                                      Int32 fromY              ,
                                      Int32 toX                ,
                                      Int32 toY                ,
                                      UInt32 targetWidth       ,
                                      Float32 speedMultiplier  ,
                                      bool skipPresentation    ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void PlanPath( Int32 fromX                     ,
                           Int32 fromY                     ,
                           Int32 toX                       ,
                           Int32 toY                       ,
                           UInt32 targetWidth              ,
                           UInt32 seed                     ,
                           Float32 speedMultiplier         ,
                           bool skipPresentation           ,
                           TMotionSampleVector& samplesOut ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Float32 m_baseMs;
    Float32 m_slopeMs;
    UInt32 m_minDurationMs;
    UInt32 m_maxDurationMs;
    Float32 m_overshootThreshold;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CFITTSBEZIERMOTIONMODEL_H ? */
