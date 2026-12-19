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

#ifndef GUCEF_INPUT_CINPUTACTIONDEFINITION_H
#define GUCEF_INPUT_CINPUTACTIONDEFINITION_H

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

#ifndef GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H
#include "gucefINPUT_CInputModifierDefinition.h"
#define GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H
#endif /* GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H ? */

#ifndef GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H
#include "gucefINPUT_CInputTriggerDefinition.h"
#define GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H
#endif /* GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H ? */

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

/** How the values of several mappings of one action combine into one value */
enum EInputAccumulationBehavior
{
    INPUTACCUMULATION_HIGHEST_ABSOLUTE = 0 ,    /**< per axis, the value with the highest absolute value wins */
    INPUTACCUMULATION_CUMULATIVE                /**< the values add up */
};
typedef enum EInputAccumulationBehavior TInputAccumulationBehavior;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a game can ask about: a named action with the shape of its value, and the modifiers and triggers
 *  that apply to the value after the mappings of the action have combined.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputActionDefinition
{
    public:

    typedef GUCEF::vector< CInputModifierDefinition >   TModifierVector;
    typedef GUCEF::vector< CInputTriggerDefinition >    TTriggerVector;

    CInputActionDefinition( void );

    explicit CInputActionDefinition( const CString& name, const TInputValueType valueType = INPUTVALUETYPE_BOOL );

    bool Deserialize( const CORE::CDataNode& node );

    bool Serialize( CORE::CDataNode& node ) const;

    static CString ValueTypeToString( const TInputValueType valueType );

    static bool StringToValueType( const CString& text, TInputValueType& valueType );

    static CString AccumulationToString( const TInputAccumulationBehavior accumulation );

    static bool StringToAccumulation( const CString& text, TInputAccumulationBehavior& accumulation );

    bool operator==( const CInputActionDefinition& other ) const;

    bool operator!=( const CInputActionDefinition& other ) const;

    CString name;
    TInputValueType valueType;                  /**< bool */
    bool consumeInput;                          /**< whether the controls of the action are not passed on to mappings of lower priority, true */
    bool triggerWhenPaused;                     /**< whether the action is evaluated while the evaluator is paused, false */
    bool reserveAllMappings;                    /**< whether the controls are consumed even when they are not actuated, false */
    TInputAccumulationBehavior accumulation;    /**< highest absolute */
    CString description;
    TModifierVector modifiers;                  /**< applied in order to the combined value of the mappings */
    TTriggerVector triggers;
    bool isRemappable;                          /**< whether a player may rebind the action on the input page, true */
    bool isConsequential;                       /**< whether the action does something that cannot be undone easily: the input page warns before binding it to a bare press, false */
    bool isHidden;                              /**< whether the input page leaves the action out, false */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTACTIONDEFINITION_H ? */
