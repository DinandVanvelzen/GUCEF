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


#ifndef GUCEF_ANIMATION_CRIGUNITSELEMENT_H
#define GUCEF_ANIMATION_CRIGUNITSELEMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIRIGUNIT_H
#include "gucefANIMATION_CIRigUnit.h"
#define GUCEF_ANIMATION_CIRIGUNIT_H
#endif /* GUCEF_ANIMATION_CIRIGUNIT_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITPINS_H
#include "gucefANIMATION_CRigUnitPins.h"
#define GUCEF_ANIMATION_CRIGUNITPINS_H
#endif /* GUCEF_ANIMATION_CRIGUNITPINS_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H
#include "gucefANIMATION_CRigProgramInstance.h"
#define GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H
#endif /* GUCEF_ANIMATION_CRIGPROGRAMINSTANCE_H ? */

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
 *  The units on the controls and the metadata of the items, and the units that only talk to the editor:
 *  - GetControlBool, GetControlFloat, GetBoolAnimationChannel and GetFloatAnimationChannel (Control, Channel; the value):
 *    the value that the game or the animation graph set for the control (CRigProgramInstance::SetControlValue() with the
 *    name "Control" or "Control.Channel"); until it is set, the initial value of the control in the hierarchy of the
 *    program (the translation along its primary axis), 0 for a control the hierarchy lacks;
 *  - GetMetadata (Item, Name, Default; Value, Found) and SetMetadata (Item, Name, Value; Success): values kept per item and
 *    name for the life of the instance (these two build a key of text per run: they are not realtime-safe); the type
 *    comes from the signature in the name of the unit;
 *  - SetControlVisibility (Item, Pattern, bVisible): shows or hides the shape of the control, or of every control whose
 *    name holds the pattern when the item is none (CRigProgramInstance::IsItemVisible());
 *  - SetControlOffset (Control, Offset, Space): sets the offset transform of the control in the current hierarchy, in
 *    global space or local to the parent of the control;
 *  - IsInteracting: always false with an empty item list. A program runs without a user interface, so no control is
 *    ever being dragged, translated, rotated or scaled; this is not an approximation;
 *  - SendEvent: the events (such as RequestAutoKey) go to the editor or sequencer that hosts a rig; a program has none,
 *    so the unit does nothing and the bind says so in its warnings;
 *  - SequenceAggregate: control flow; the program lists the nodes of the sequence in their order, the unit does nothing.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsElement : public CIRigUnit
{
    public:

    CRigUnitsElement( void );

    virtual ~CRigUnitsElement() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsElement( const CRigUnitsElement& src );              /**< not implemented */
    CRigUnitsElement& operator=( const CRigUnitsElement& src );   /**< not implemented */

    private:

    Int32 m_op;
    CRigUnitPins m_pins;
    Float64* m_control;
    const CRigValue* m_item;
    const CRigValue* m_metaName;
    const CRigValue* m_value;
    CRigValue* m_out;
    CRigValue* m_found;
    const CRigValue* m_visible;
    const CRigValue* m_offset;
    const CRigValue* m_controlName;
    bool m_isGlobal;
    GUCEF::vector< Int32 > m_targets;           /**< SetControlVisibility: the controls the pattern names */
    Int32 m_target;                             /**< SetControlOffset: the control */
    CORE::CString m_targetName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSELEMENT_H ? */
