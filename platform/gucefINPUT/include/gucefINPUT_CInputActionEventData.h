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

#ifndef GUCEF_INPUT_CINPUTACTIONEVENTDATA_H
#define GUCEF_INPUT_CINPUTACTIONEVENTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_INPUT_CINPUTVALUE_H
#include "gucefINPUT_CInputValue.h"
#define GUCEF_INPUT_CINPUTVALUE_H
#endif /* GUCEF_INPUT_CINPUTVALUE_H ? */

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What happened to an action in an update */
enum EInputTriggerEvent
{
    INPUTTRIGGEREVENT_NONE = 0  ,   /**< nothing happened */
    INPUTTRIGGEREVENT_TRIGGERED ,   /**< the triggers fired, every update the action stays triggered */
    INPUTTRIGGEREVENT_STARTED   ,   /**< the triggers started to be met */
    INPUTTRIGGEREVENT_ONGOING   ,   /**< the triggers are being met but have not fired */
    INPUTTRIGGEREVENT_COMPLETED ,   /**< the action stopped being triggered */
    INPUTTRIGGEREVENT_CANCELED      /**< the action stopped being ongoing without having triggered */
};
typedef enum EInputTriggerEvent TInputTriggerEvent;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The data of the events of the action evaluator
 */
class GUCEF_INPUT_PUBLIC_CPP CInputActionEventData : public CORE::CICloneable
{
    public:

    CInputActionEventData( const CString& actionName       ,
                           const TInputTriggerEvent event  ,
                           const CInputValue& value        ,
                           const Float64 elapsedSeconds    ,
                           const Float64 triggeredSeconds  ,
                           const Float32 holdProgress = -1.0f );

    CInputActionEventData( const CInputActionEventData& src );

    virtual ~CInputActionEventData();

    const CString& GetActionName( void ) const;

    TInputTriggerEvent GetEvent( void ) const;

    /** The value of the action in the update of the event */
    const CInputValue& GetValue( void ) const;

    /** The seconds since the action left the none state */
    Float64 GetElapsedSeconds( void ) const;

    /** The seconds the action has been triggered */
    Float64 GetTriggeredSeconds( void ) const;

    /** How far a hold trigger of the action is, 0 to 1, -1 when the action has no hold trigger */
    Float32 GetHoldProgress( void ) const;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name of an event: none, triggered, started, ongoing, completed, canceled */
    static CString EventToString( const TInputTriggerEvent event );

    private:

    CInputActionEventData& operator=( const CInputActionEventData& src );  /**< not implemented, no need */

    friend class CInputActionEvaluator;    /**< links the name to the action instead of copying it; a clone copies it */

    private:

    CString m_actionName;
    TInputTriggerEvent m_event;
    CInputValue m_value;
    Float64 m_elapsedSeconds;
    Float64 m_triggeredSeconds;
    Float32 m_holdProgress;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTACTIONEVENTDATA_H ? */
