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

#ifndef GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H
#define GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One change a player made to the bindings of a binding set: in a context, for the mappings of a mappable name on one
 *  device class ("keyboard", "mouse", "gamepad", "touch": the device part of the control path), the control of a slot
 *  (0 primary, 1 secondary, ...) or no control at all.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputBindingOverride
{
    public:

    static const UInt32 PrimarySlot;    /**< 0 */
    static const UInt32 SecondarySlot;  /**< 1 */
    static const CString UnboundText;   /**< "none", the control text of a slot without a control */

    CInputBindingOverride( void );

    CInputBindingOverride( const CString& contextName       ,
                           const CString& mappableName      ,
                           const CString& deviceClass       ,
                           const UInt32 slot                ,
                           const CInputControlPath& control );

    void SetContextName( const CString& contextName );
    const CString& GetContextName( void ) const;

    void SetMappableName( const CString& mappableName );
    const CString& GetMappableName( void ) const;

    void SetDeviceClass( const CString& deviceClass );
    const CString& GetDeviceClass( void ) const;

    void SetSlot( const UInt32 slot );
    UInt32 GetSlot( void ) const;

    /** An invalid path leaves the slot without a control */
    void SetControl( const CInputControlPath& control );
    const CInputControlPath& GetControl( void ) const;

    /** Whether the slot has no control */
    bool IsUnbound( void ) const;

    /** Whether the override is for the same slot */
    bool IsSameSlot( const CInputBindingOverride& other ) const;

    /**
     *  Reads the override from the attributes context, mappable, device, slot ("primary", "secondary" or a number)
     *  and control (a control path or "none")
     *  @param problem what is wrong when the node cannot be read
     */
    bool Deserialize( const CORE::CDataNode& node, CString& problem );
    bool Serialize( CORE::CDataNode& node ) const;

    bool operator==( const CInputBindingOverride& other ) const;
    bool operator!=( const CInputBindingOverride& other ) const;

    private:

    CString m_contextName;
    CString m_mappableName;
    CString m_deviceClass;
    UInt32 m_slot;
    CInputControlPath m_control;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H ? */
