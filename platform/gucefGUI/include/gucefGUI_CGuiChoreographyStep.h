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

#ifndef GUCEF_GUI_CGUICHOREOGRAPHYSTEP_H
#define GUCEF_GUI_CGUICHOREOGRAPHYSTEP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#ifndef GUCEF_GUI_CGUITARGET_H
#include "gucefGUI_CGuiTarget.h"
#define GUCEF_GUI_CGUITARGET_H
#endif /* GUCEF_GUI_CGUITARGET_H ? */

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
 *  Describes a single action within a CGuiChoreography sequence.
 */
class GUCEF_GUI_PUBLIC_CPP CGuiChoreographyStep : public CORE::CIDataNodeSerializable
{
    public:

    enum EStepType
    {
        STEP_NONE = 0,
        STEP_MOVE_TO,
        STEP_CLICK,
        STEP_DOUBLE_CLICK,
        STEP_RIGHT_CLICK,
        STEP_DRAG,
        STEP_WHEEL,
        STEP_TYPE_TEXT,
        STEP_SET_VALUE,
        STEP_KEY_PRESS,
        STEP_WAIT_FOR,
        STEP_PAUSE,
        STEP_ANNOTATE,
        STEP_INVOKE
    };
    typedef enum EStepType TStepType;

    enum EWaitCondition
    {
        WAITCOND_TARGET_VISIBLE = 0,
        WAITCOND_FORM_OPEN,
        WAITCOND_CUSTOM
    };
    typedef enum EWaitCondition TWaitCondition;

    CGuiChoreographyStep( void );

    explicit CGuiChoreographyStep( TStepType type );

    CGuiChoreographyStep( const CGuiChoreographyStep& src );

    virtual ~CGuiChoreographyStep();

    CGuiChoreographyStep& operator=( const CGuiChoreographyStep& src );

    bool operator==( const CGuiChoreographyStep& other ) const;

    bool operator!=( const CGuiChoreographyStep& other ) const;

    static CString StepTypeToString( TStepType type );

    static TStepType StringToStepType( const CString& text );

    static CString WaitConditionToString( TWaitCondition condition );

    static TWaitCondition StringToWaitCondition( const CString& text );

    void SetType( TStepType type );

    TStepType GetType( void ) const;

    void SetTarget( const CGuiTarget& target );

    const CGuiTarget& GetTarget( void ) const;

    void SetSecondaryTarget( const CGuiTarget& target );

    const CGuiTarget& GetSecondaryTarget( void ) const;

    void SetText( const CString& text );

    const CString& GetText( void ) const;

    void SetValue( const CString& value );

    const CString& GetValue( void ) const;

    void SetDelta( Int32 delta );

    Int32 GetDelta( void ) const;

    void SetKeyCode( INPUT::KeyCode keyCode );

    INPUT::KeyCode GetKeyCode( void ) const;

    void SetModifiers( UInt32 modifiers );

    UInt32 GetModifiers( void ) const;

    void SetReplaceExisting( bool replaceExisting );

    bool GetReplaceExisting( void ) const;

    void SetDurationMs( UInt32 durationMs );

    UInt32 GetDurationMs( void ) const;

    void SetTimeoutMs( UInt32 timeoutMs );

    UInt32 GetTimeoutMs( void ) const;

    void SetCallbackId( const CString& callbackId );

    const CString& GetCallbackId( void ) const;

    void SetConditionKind( TWaitCondition conditionKind );

    TWaitCondition GetConditionKind( void ) const;

    void SetConditionParam( const CString& conditionParam );

    const CString& GetConditionParam( void ) const;

    void Clear( void );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    TStepType m_type;
    CGuiTarget m_target;
    CGuiTarget m_secondaryTarget;
    CString m_text;
    CString m_value;
    Int32 m_delta;
    INPUT::KeyCode m_keyCode;
    UInt32 m_modifiers;
    bool m_replaceExisting;
    UInt32 m_durationMs;
    UInt32 m_timeoutMs;
    CString m_callbackId;
    TWaitCondition m_conditionKind;
    CString m_conditionParam;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CGUICHOREOGRAPHYSTEP_H ? */
