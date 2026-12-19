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

#ifndef GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H
#define GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_INPUT_CINPUTVALUE_H
#include "gucefINPUT_CInputValue.h"
#define GUCEF_INPUT_CINPUTVALUE_H
#endif /* GUCEF_INPUT_CINPUTVALUE_H ? */

#ifndef GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H
#include "gucefINPUT_CIInputActionStateProvider.h"
#define GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H
#endif /* GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H ? */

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

/** The stock triggers, they decide when an action is active */
enum EInputTriggerType
{
    INPUTTRIGGER_DOWN = 0       ,   /**< "down": triggered every update the value is actuated */
    INPUTTRIGGER_PRESSED        ,   /**< "pressed": triggered in the update the value becomes actuated */
    INPUTTRIGGER_RELEASED       ,   /**< "released": ongoing while actuated, triggered in the update the value stops being actuated */
    INPUTTRIGGER_HOLD           ,   /**< "hold": ongoing while held, triggered once it is held for the hold time */
    INPUTTRIGGER_HOLD_AND_RELEASE , /**< "holdAndRelease": ongoing while held, triggered at the release when it was held for the hold time */
    INPUTTRIGGER_TAP            ,   /**< "tap": triggered at the release when the hold was within the tap time */
    INPUTTRIGGER_PULSE          ,   /**< "pulse": triggered at an interval while actuated */
    INPUTTRIGGER_CHORD_ACTION   ,   /**< "chordAction": triggered while another action is triggered and the value is actuated */
    INPUTTRIGGER_COMBO          ,   /**< "combo": triggered when other actions were triggered in order within their times and the value is actuated */
    INPUTTRIGGER_DOUBLE_PRESS   ,   /**< "doublePress": triggered at the second actuation within the double press time, ongoing in between */

    INPUTTRIGGER_COUNT              /**< not a trigger, the number of entries */
};
typedef enum EInputTriggerType TInputTriggerType;

/** How the result of a trigger counts towards the state of the action */
enum EInputTriggerKind
{
    INPUTTRIGGERKIND_EXPLICIT = 0 , /**< one of the explicit triggers has to trigger */
    INPUTTRIGGERKIND_IMPLICIT     , /**< all implicit triggers have to trigger */
    INPUTTRIGGERKIND_BLOCKER        /**< when a blocker triggers the action cannot */
};
typedef enum EInputTriggerKind TInputTriggerKind;

/** The result of a trigger or of the triggers of an action in one update */
enum EInputTriggerState
{
    INPUTTRIGGERSTATE_NONE = 0  ,
    INPUTTRIGGERSTATE_ONGOING   ,
    INPUTTRIGGERSTATE_TRIGGERED
};
typedef enum EInputTriggerState TInputTriggerState;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One trigger of an action or of a mapping: its type and the parameters of that type.
 *  Whether a value is actuated is decided by its magnitude against the actuation threshold.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputTriggerDefinition
{
    public:

    /** A step of a combo: the action that has to be triggered and the time it may take after the previous step */
    struct GUCEF_INPUT_PUBLIC_CPP SComboStep
    {
        CString actionName;
        Float32 timeToPress;        /**< seconds, 0.5 */

        SComboStep( void );
        SComboStep( const CString& actionName, const Float32 timeToPress );
    };

    typedef GUCEF::vector< SComboStep > TComboSteps;
    typedef GUCEF::vector< CString >    TStringVector;

    /** What a trigger remembers between updates */
    struct GUCEF_INPUT_PUBLIC_CPP SState
    {
        Float64 heldTime;
        bool wasActuated;
        bool hasTriggeredWhileHeld;
        UInt32 pulseCount;
        Float64 pulseTimer;
        UInt32 comboStep;
        Float64 comboTimer;
        UInt32 pressCount;          /**< double press and press-twice: the presses counted */
        Float64 pressTimer;         /**< double press and press-twice: the seconds since the first press */

        SState( void );
    };

    /** The parameters of the type get the defaults of that type, hold and release use half a second where hold uses one */
    explicit CInputTriggerDefinition( const TInputTriggerType type = INPUTTRIGGER_DOWN );

    /** The parameters that apply to the type are read from the node, the others keep their default */
    bool Deserialize( const CORE::CDataNode& node );

    /** Writes the type and the parameters that differ from their default into the node */
    bool Serialize( CORE::CDataNode& node ) const;

    /**
     *  Evaluates the trigger for one update.
     *  The provider is asked for the state of other actions by the chord and combo triggers, it may be null for the others.
     */
    TInputTriggerState Update( const CInputValue& value, const Float64 deltaSeconds, const CIInputActionStateProvider* provider, SState& state ) const;

    /** Whether the magnitude of the value reaches the actuation threshold, a threshold of zero asks for a value that is not zero */
    bool IsActuated( const CInputValue& value ) const;

    /** As IsActuated(), with the release threshold for a value that was actuated */
    bool IsActuated( const CInputValue& value, const bool wasActuated ) const;

    static CString TypeToString( const TInputTriggerType type );

    static bool StringToType( const CString& text, TInputTriggerType& type );

    static CString KindToString( const TInputTriggerKind kind );

    static bool StringToKind( const CString& text, TInputTriggerKind& kind );

    /** Whether the trigger reads the state of other actions */
    bool DependsOnOtherActions( void ) const;

    bool operator==( const CInputTriggerDefinition& other ) const;

    bool operator!=( const CInputTriggerDefinition& other ) const;

    TInputTriggerType type;
    TInputTriggerKind kind;             /**< explicit, implicit for the chord action */
    Float32 actuationThreshold;         /**< 0.5 */
    Float32 holdTimeThreshold;          /**< hold, hold and release: seconds; 1.0 and 0.5 */
    bool isOneShot;                     /**< hold: triggers once per hold, false */
    Float32 tapReleaseTimeThreshold;    /**< tap: seconds, 0.2 */
    bool triggerOnStart;                /**< pulse: also triggers when the actuation starts, true */
    Float32 interval;                   /**< pulse: seconds between triggers, 1.0 */
    UInt32 triggerLimit;                /**< pulse: the most triggers per actuation, 0 for no limit */
    CString chordAction;                /**< chord action: the action that has to be triggered */
    TComboSteps comboSteps;             /**< combo: the actions that have to be triggered in order */
    TStringVector comboCancelActions;   /**< combo: actions that reset the progress when they start */
    Float32 releaseThreshold;           /**< an actuated value stays actuated down to this magnitude, 0 for the actuation threshold */
    Float32 doublePressTime;            /**< double press: seconds between the two presses, 0.3 */
    bool holdTimeFromPlayer;            /**< hold, hold and release: holdTimeThreshold is a factor of the player's hold seconds, written by the player profile, false */
    bool pressTwiceInsteadOfHold;       /**< hold: two presses within pressTwiceTime take the place of the hold, false */
    Float32 pressTwiceTime;             /**< hold: seconds for the second press, 1.5 */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H ? */
