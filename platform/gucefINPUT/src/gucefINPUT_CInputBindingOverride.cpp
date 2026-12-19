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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#include "gucefINPUT_CInputConfigSupport.h"
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */

#include "gucefINPUT_CInputBindingOverride.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CInputBindingOverride::PrimarySlot = 0;
const UInt32 CInputBindingOverride::SecondarySlot = 1;
const CString CInputBindingOverride::UnboundText = "none";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputBindingOverride::CInputBindingOverride( void )
    : m_contextName()
    , m_mappableName()
    , m_deviceClass()
    , m_slot( PrimarySlot )
    , m_control()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputBindingOverride::CInputBindingOverride( const CString& contextName       ,
                                              const CString& mappableName      ,
                                              const CString& deviceClass       ,
                                              const UInt32 slot                ,
                                              const CInputControlPath& control )
    : m_contextName( contextName )
    , m_mappableName( mappableName )
    , m_deviceClass( deviceClass )
    , m_slot( slot )
    , m_control( control )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInputBindingOverride::SetContextName( const CString& contextName )
{GUCEF_TRACE;

    m_contextName = contextName;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputBindingOverride::GetContextName( void ) const
{GUCEF_TRACE;

    return m_contextName;
}

/*-------------------------------------------------------------------------*/

void
CInputBindingOverride::SetMappableName( const CString& mappableName )
{GUCEF_TRACE;

    m_mappableName = mappableName;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputBindingOverride::GetMappableName( void ) const
{GUCEF_TRACE;

    return m_mappableName;
}

/*-------------------------------------------------------------------------*/

void
CInputBindingOverride::SetDeviceClass( const CString& deviceClass )
{GUCEF_TRACE;

    m_deviceClass = deviceClass;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputBindingOverride::GetDeviceClass( void ) const
{GUCEF_TRACE;

    return m_deviceClass;
}

/*-------------------------------------------------------------------------*/

void
CInputBindingOverride::SetSlot( const UInt32 slot )
{GUCEF_TRACE;

    m_slot = slot;
}

/*-------------------------------------------------------------------------*/

UInt32
CInputBindingOverride::GetSlot( void ) const
{GUCEF_TRACE;

    return m_slot;
}

/*-------------------------------------------------------------------------*/

void
CInputBindingOverride::SetControl( const CInputControlPath& control )
{GUCEF_TRACE;

    m_control = control;
}

/*-------------------------------------------------------------------------*/

const CInputControlPath&
CInputBindingOverride::GetControl( void ) const
{GUCEF_TRACE;

    return m_control;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingOverride::IsUnbound( void ) const
{GUCEF_TRACE;

    return !m_control.IsValid();
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingOverride::IsSameSlot( const CInputBindingOverride& other ) const
{GUCEF_TRACE;

    return m_slot == other.m_slot && m_contextName == other.m_contextName && m_mappableName == other.m_mappableName &&
           m_deviceClass == other.m_deviceClass;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingOverride::Deserialize( const CORE::CDataNode& node, CString& problem )
{GUCEF_TRACE;

    CInputBindingOverride parsed;
    parsed.m_contextName = CInputConfigSupport::ReadString( node, "context" );
    parsed.m_mappableName = CInputConfigSupport::ReadString( node, "mappable" );
    parsed.m_deviceClass = CInputConfigSupport::ReadString( node, "device" );
    if ( parsed.m_contextName.IsNULLOrEmpty() || parsed.m_mappableName.IsNULLOrEmpty() || parsed.m_deviceClass.IsNULLOrEmpty() )
    {
        problem = "a binding needs a context, a mappable name and a device";
        return false;
    }

    const CString slotText = CInputConfigSupport::ReadString( node, "slot", "primary" );
    if ( slotText == "primary" )
        parsed.m_slot = PrimarySlot;
    else
    if ( slotText == "secondary" )
        parsed.m_slot = SecondarySlot;
    else
    {
        const Int32 slot = CORE::StringToInt32( slotText, -1 );
        if ( slot < 0 )
        {
            problem = "the slot \"" + slotText + "\" of the binding of \"" + parsed.m_mappableName + "\" is not known";
            return false;
        }
        parsed.m_slot = (UInt32) slot;
    }

    const CString controlText = CInputConfigSupport::ReadString( node, "control" );
    if ( controlText != UnboundText )
    {
        if ( !parsed.m_control.Parse( controlText ) )
        {
            problem = "the control \"" + controlText + "\" of the binding of \"" + parsed.m_mappableName + "\" is not a control path";
            return false;
        }
        if ( parsed.m_control.GetDevice() != parsed.m_deviceClass )
        {
            problem = "the control \"" + controlText + "\" of the binding of \"" + parsed.m_mappableName + "\" is not of the device \"" + parsed.m_deviceClass + "\"";
            return false;
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingOverride::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CString slotText;
    if ( PrimarySlot == m_slot )
        slotText = "primary";
    else
    if ( SecondarySlot == m_slot )
        slotText = "secondary";
    else
        slotText = CORE::UInt32ToString( m_slot );

    return node.SetAttribute( "context", m_contextName ) &&
           node.SetAttribute( "mappable", m_mappableName ) &&
           node.SetAttribute( "device", m_deviceClass ) &&
           node.SetAttribute( "slot", slotText ) &&
           node.SetAttribute( "control", IsUnbound() ? UnboundText : m_control.GetPath() );
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingOverride::operator==( const CInputBindingOverride& other ) const
{GUCEF_TRACE;

    return IsSameSlot( other ) && IsUnbound() == other.IsUnbound() && ( IsUnbound() || m_control == other.m_control );
}

/*-------------------------------------------------------------------------*/

bool
CInputBindingOverride::operator!=( const CInputBindingOverride& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
