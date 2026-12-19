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

#ifndef GUCEF_ANIMATION_CRIGUNITPINS_H
#define GUCEF_ANIMATION_CRIGUNITPINS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  The pins of one unit, bound from a text that lists them: the input pins as "Name:type[:kind][=default]" and the
 *  output pins as "Name:type", separated by ';'. The types are bool, int, float, name, vector, quat, transform, item
 *  and items; the kind is "len" for lengths and positions or "dir" for directions (see CRigProgramInstance::ELiteralKind).
 *  A pin with '=' has the text after it as its default (empty: the default of the type), a pin without '=' is required.
 *  Bind() resolves every input through CRigProgramInstance::ResolveInput() and makes every output through ResolveOutput();
 *  Execute() reads In( i ) and writes Out( i ) with the index of the pin in the text.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitPins
{
    public:

    CRigUnitPins( void );

    ~CRigUnitPins();

    /** Resolves the inputs of 'node' as the text lists them; false, with the reason, for a pin that cannot be read or a text that cannot be parsed */
    bool BindInputs( CRigProgramInstance& program, const CRigProgramDefinition::SNode& node, const char* inputs, CORE::CString& problem );

    /** Makes the output values of 'node' as the text lists them */
    bool BindOutputs( CRigProgramInstance& program, const CRigProgramDefinition::SNode& node, const char* outputs, CORE::CString& problem );

    UInt32 GetInputCount( void ) const;

    UInt32 GetOutputCount( void ) const;

    const CRigValue& In( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    CRigValue& Out( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The type that the name of a dispatch unit gives a pin: "DISPATCH_RigVMDispatch_CoreEquals::A:int32,B:int32,Result:bool"
     *  gives int for "A". 'elementType' is the element type of an array type. False when the name has no such pin.
     */
    static bool FindSignatureType( const CORE::CString& unitText, const char* pin, TRigValueType& type, TRigValueType& elementType );

    /** The type of a type token of the text; false for an unknown token */
    static bool FindType( const CORE::CString& token, TRigValueType& type );

    private:

    CRigUnitPins( const CRigUnitPins& src );              /**< not implemented */
    CRigUnitPins& operator=( const CRigUnitPins& src );   /**< not implemented */

    private:

    GUCEF::vector< const CRigValue* > m_inputs;
    GUCEF::vector< CRigValue* > m_outputs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITPINS_H ? */
