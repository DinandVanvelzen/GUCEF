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

#ifndef GUCEF_GUI_CSYNTHETICPOINTER_H
#define GUCEF_GUI_CSYNTHETICPOINTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFITTSBEZIERMOTIONMODEL_H
#include "gucefGUI_CFittsBezierMotionModel.h"
#define GUCEF_GUI_CFITTSBEZIERMOTIONMODEL_H
#endif /* GUCEF_GUI_CFITTSBEZIERMOTIONMODEL_H ? */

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
 *  Tracks a synthetic logical pointer and advances along planned motion samples
 *  without depending on CGUIContext.
 */
class GUCEF_GUI_PUBLIC_CPP CSyntheticPointer
{
    public:

    CSyntheticPointer( void );

    virtual ~CSyntheticPointer();

    /** Sets the motion model (not owned; NULL reverts to the built-in CFittsBezierMotionModel) */
    void SetMotionModel( CPointerMotionModel* model );

    CPointerMotionModel* GetMotionModel( void ) const;

    void SetPosition( Int32 x, Int32 y );

    Int32 GetX( void ) const;

    Int32 GetY( void ) const;

    void PlanMoveTo( Int32 toX               ,
                     Int32 toY               ,
                     UInt32 targetWidth      ,
                     UInt32 seed             ,
                     Float32 speedMultiplier ,
                     bool skipPresentation   );

    /**
     *  Advances the active move by deltaMs, dynamically scaling elapsed time against
     *  currentSpeedMultiplier so speed changes take effect on the next sample.
     *  Returns true when a new sample position was reached.
     */
    bool Advance( UInt32 deltaMs                 ,
                  Float32 currentSpeedMultiplier ,
                  bool skipPresentation          ,
                  Int32& outX                    ,
                  Int32& outY                    );

    bool IsMoving( void ) const;

    void CancelMove( void );

    const CPointerMotionModel::TMotionSampleVector& GetPlannedSamples( void ) const;

    private:

    CFittsBezierMotionModel m_defaultModel;
    CPointerMotionModel* m_motionModel;
    Int32 m_x;
    Int32 m_y;
    CPointerMotionModel::TMotionSampleVector m_samples;
    UInt32 m_nextSampleIndex;
    Float32 m_plannedSpeed;
    Float64 m_elapsedMs;
    bool m_moving;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSYNTHETICPOINTER_H ? */
