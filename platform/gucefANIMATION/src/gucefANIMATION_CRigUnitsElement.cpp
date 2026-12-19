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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#ifndef GUCEF_ANIMATION_CRIGLITERALPARSER_H
#include "gucefANIMATION_CRigLiteralParser.h"
#define GUCEF_ANIMATION_CRIGLITERALPARSER_H
#endif /* GUCEF_ANIMATION_CRIGLITERALPARSER_H ? */

#include "gucefANIMATION_CRigUnitsElement.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EElementOp
{
    EOP_NONE = -1, EOP_GETCONTROL = 0, EOP_GETMETADATA, EOP_SETMETADATA, EOP_SENDEVENT, EOP_SEQUENCE, EOP_ISINTERACTING,
    EOP_SETVISIBILITY, EOP_SETOFFSET, EOP_COUNT
};

static const char* const ControlValueUnitNames[] = { "GetControlBool", "GetControlFloat", "GetBoolAnimationChannel", "GetFloatAnimationChannel" };
static const char* const OtherUnitNames[] = { "SetControlVisibility", "SetControlOffset", "SendEvent", "SequenceAggregate" };
static const Int32 OtherUnitOps[] = { EOP_SETVISIBILITY, EOP_SETOFFSET, EOP_SENDEVENT, EOP_SEQUENCE };

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsElement::CRigUnitsElement( void )
    : CIRigUnit()
    , m_op( EOP_NONE )
    , m_pins()
    , m_control( GUCEF_NULL )
    , m_item( GUCEF_NULL )
    , m_metaName( GUCEF_NULL )
    , m_value( GUCEF_NULL )
    , m_out( GUCEF_NULL )
    , m_found( GUCEF_NULL )
    , m_visible( GUCEF_NULL )
    , m_offset( GUCEF_NULL )
    , m_controlName( GUCEF_NULL )
    , m_isGlobal( false )
    , m_targets()
    , m_target( -1 )
    , m_targetName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsElement::~CRigUnitsElement()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsElement::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<sizeof( ControlValueUnitNames ) / sizeof( ControlValueUnitNames[ 0 ] ); ++i )
        names.push_back( ControlValueUnitNames[ i ] );
    for ( UInt32 i=0; i<sizeof( OtherUnitNames ) / sizeof( OtherUnitNames[ 0 ] ); ++i )
        names.push_back( OtherUnitNames[ i ] );
    names.push_back( "GetMetadata" );
    names.push_back( "SetMetadata" );
    names.push_back( "IsInteracting" );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsElement::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString name = CRigUnitRegistry::NormalizeName( node.unit );
    m_op = EOP_NONE;
    for ( UInt32 i=0; i<sizeof( ControlValueUnitNames ) / sizeof( ControlValueUnitNames[ 0 ] ); ++i )
    {
        if ( name.Equals( ControlValueUnitNames[ i ], false ) )
            m_op = EOP_GETCONTROL;
    }
    for ( UInt32 i=0; i<sizeof( OtherUnitNames ) / sizeof( OtherUnitNames[ 0 ] ); ++i )
    {
        if ( name.Equals( OtherUnitNames[ i ], false ) )
            m_op = OtherUnitOps[ i ];
    }
    if ( name.Equals( "GetMetadata", false ) )
        m_op = EOP_GETMETADATA;
    if ( name.Equals( "SetMetadata", false ) )
        m_op = EOP_SETMETADATA;
    if ( name.Equals( "IsInteracting", false ) )
        m_op = EOP_ISINTERACTING;

    switch ( m_op )
    {
        case EOP_GETCONTROL:
        {
            CORE::CString control = CRigLiteralParser::Unquote( CRigProgramInstance::GetLiteral( node, "Control", "" ) );
            const CORE::CString channel = CRigLiteralParser::Unquote( CRigProgramInstance::GetLiteral( node, "Channel", "" ) );
            if ( control.IsNULLOrEmpty() )
            {
                CORE::CString reason;
                const CRigValue* item = GUCEF_NULL;
                if ( program.ResolveInput( node, "Control", RIGVALUE_ITEM, CRigProgramInstance::LITERALKIND_PLAIN, "", item, reason ) && GUCEF_NULL != item )
                    control = program.GetItemName( item->GetItem() );
            }
            const CORE::CString slot = channel.IsNULLOrEmpty() ? control : control + "." + channel;
            const CORE::CString controlName = channel.IsNULLOrEmpty() ? control : channel;
            const bool isKnown = !controlName.IsNULLOrEmpty() && program.FindItem( controlName, "Control" ) >= 0;
            m_control = program.AcquireControlValue( slot );
            const bool isBool = name.Lowercase().HasSubstr( "bool" ) >= 0;
            m_out = program.ResolveOutput( node, isBool && name.Equals( "GetControlBool", false ) ? "BoolValue" : "Value", isBool ? RIGVALUE_BOOL : RIGVALUE_FLOAT );
            if ( name.Equals( "GetControlFloat", false ) )
                program.AliasOutput( node, "FloatValue", m_out );
            if ( !isKnown )
                program.AddBindWarning( "the control \"" + slot + "\" is not in the hierarchy: its value is the one the game sets, 0 until then" );
            return true;
        }
        case EOP_GETMETADATA:
        case EOP_SETMETADATA:
        {
            TRigValueType type = RIGVALUE_NONE;
            TRigValueType elementType = RIGVALUE_NONE;
            if ( !CRigUnitPins::FindSignatureType( node.unit, "Value", type, elementType ) || CRigValue::IsArrayType( type ) )
            {
                problem = "the value type of \"" + node.unit + "\" is not one that metadata holds";
                return false;
            }
            if ( !program.ResolveInput( node, "Item", RIGVALUE_ITEM, CRigProgramInstance::LITERALKIND_PLAIN, "", m_item, problem ) ||
                 !program.ResolveInput( node, "Name", RIGVALUE_NAME, CRigProgramInstance::LITERALKIND_PLAIN, "", m_metaName, problem ) ||
                 !program.ResolveInput( node, EOP_GETMETADATA == m_op ? "Default" : "Value", type, CRigProgramInstance::LITERALKIND_PLAIN, "", m_value, problem ) )
                return false;
            if ( EOP_GETMETADATA == m_op )
            {
                m_out = program.ResolveOutput( node, "Value", type );
                m_found = program.ResolveOutput( node, "Found", RIGVALUE_BOOL );
            }
            else
                m_out = program.ResolveOutput( node, "Success", RIGVALUE_BOOL );
            return true;
        }
        case EOP_ISINTERACTING:
            // a program runs without a user interface: nothing is ever being dragged, so the outputs stay false and empty
            return m_pins.BindOutputs( program, node, "bIsInteracting:bool;bIsTranslating:bool;bIsRotating:bool;bIsScaling:bool;Items:items", problem );
        case EOP_SENDEVENT:
            // the events (such as RequestAutoKey) go to the editor or sequencer that hosts the rig; a program has no such host
            program.AddBindWarning( "SendEvent: a program has no editor or sequencer to send \"" + CRigProgramInstance::GetLiteral( node, "Event", "" ) + "\" to" );
            return true;
        case EOP_SEQUENCE:
            // control flow: the program lists the nodes of the sequence in their order, the unit itself does nothing
            return true;
        case EOP_SETVISIBILITY:
        {
            // UE FRigUnit_SetControlVisibility: the item, or every control whose name holds the pattern when there is no item
            if ( !program.ResolveInput( node, "Item", RIGVALUE_ITEM, CRigProgramInstance::LITERALKIND_PLAIN, "(Type=None,Name=\"None\")", m_item, problem ) ||
                 !program.ResolveInput( node, "bVisible", RIGVALUE_BOOL, CRigProgramInstance::LITERALKIND_PLAIN, "True", m_visible, problem ) )
                return false;
            m_targets.clear();
            const CORE::CString pattern = CRigLiteralParser::Unquote( CRigProgramInstance::GetLiteral( node, "Pattern", "" ) );
            if ( !pattern.IsNULLOrEmpty() )
            {
                for ( UInt32 i=0; i<program.GetItemCount(); ++i )
                {
                    if ( "Control" == program.GetItemType( static_cast< Int32 >( i ) ) && program.GetItemName( static_cast< Int32 >( i ) ).HasSubstr( pattern, true ) >= 0 )
                        m_targets.push_back( static_cast< Int32 >( i ) );
                }
            }
            return true;
        }
        case EOP_SETOFFSET:
        {
            // UE FRigUnit_SetControlOffset: the offset of a control by name, in global or local (to the parent) space
            if ( !program.ResolveInput( node, "Control", RIGVALUE_NAME, CRigProgramInstance::LITERALKIND_PLAIN, "None", m_controlName, problem ) ||
                 !program.ResolveInput( node, "Offset", RIGVALUE_TRANSFORM, CRigProgramInstance::LITERALKIND_LENGTH, "", m_offset, problem ) )
                return false;
            m_isGlobal = !CRigProgramInstance::GetLiteral( node, "Space", "GlobalSpace" ).Equals( "LocalSpace", false );
            m_targetName = m_controlName->GetName();
            m_target = m_targetName.IsNULLOrEmpty() || "None" == m_targetName ? -1 : program.FindItem( m_targetName, "Control" );
            // Offset is an input and an output (the node passes it on)
            m_out = program.ResolveOutput( node, "Offset", RIGVALUE_TRANSFORM );
            return true;
        }
        default:
            problem = "\"" + node.unit + "\" is not an element unit";
            return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsElement::Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( EOP_GETCONTROL == m_op )
    {
        m_out->SetNumber( *m_control );
    }
    else
    if ( EOP_SETVISIBILITY == m_op )
    {
        if ( m_item->GetItem() >= 0 )
            program.SetItemVisible( m_item->GetItem(), m_visible->GetBool() );
        else
            for ( size_t i=0; i<m_targets.size(); ++i )
                program.SetItemVisible( m_targets[ i ], m_visible->GetBool() );
    }
    else
    if ( EOP_SETOFFSET == m_op )
    {
        m_out->SetTransform( m_offset->GetTransform() );
        if ( m_controlName->GetName() != m_targetName )
        {
            // a linked name that changed: look the control up again (linear in the item count, does not allocate)
            m_targetName = m_controlName->GetName();
            m_target = program.FindItem( m_targetName, "Control" );
        }
        if ( m_target < 0 )
            return;
        CRigHierarchy& hierarchy = program.GetHierarchy( false );
        const UInt32 control = static_cast< UInt32 >( m_target );
        if ( !m_isGlobal )
        {
            hierarchy.SetOffset( control, m_offset->GetTransform() );
            return;
        }
        const Int32 parent = hierarchy.GetParent( control );
        if ( parent < 0 )
            hierarchy.SetOffset( control, m_offset->GetTransform() );
        else
            hierarchy.SetOffset( control, CRigHierarchy::TTransform::Combine( hierarchy.GetGlobal( static_cast< UInt32 >( parent ) ).Inverse(), m_offset->GetTransform() ) );
    }
    else
    if ( EOP_GETMETADATA == m_op )
    {
        const CRigValue* slot = program.AcquireMetadata( m_item->GetItem(), m_metaName->GetName() );
        const bool found = RIGVALUE_NONE != slot->GetType() && slot->GetType() == m_out->GetType();
        m_out->CopyContentFrom( found ? *slot : *m_value );
        m_found->SetBool( found );
    }
    else
    if ( EOP_SETMETADATA == m_op )
    {
        CRigValue* slot = program.AcquireMetadata( m_item->GetItem(), m_metaName->GetName() );
        if ( slot->GetType() != m_value->GetType() )
            slot->SetType( m_value->GetType() );
        m_out->SetBool( slot->CopyContentFrom( *m_value ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
