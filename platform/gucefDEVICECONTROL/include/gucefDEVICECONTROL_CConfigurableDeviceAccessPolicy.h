/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H
#define GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H
#include "gucefDEVICECONTROL_CIDeviceAccessPolicy.h"
#define GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H
#endif /* GUCEF_DEVICECONTROL_CIDEVICEACCESSPOLICY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An access policy of rules, asked in order: the first rule that applies to the caller, the device and the action
 *  decides. Nothing applies: hidden for a query, denied for a command. A caller that is not authenticated only
 *  matches rules that say allowUnauthenticated.
 *
 *    <DeviceAccessPolicy>
 *        <Rule subjects="*" roles="adult" query="allow" command="allow" />
 *        <Rule roles="child" locations="Kids room" capabilityTypes="light,media_player" query="allow" command="allow" />
 *        <Rule roles="child" query="allow" command="deny" />
 *        <Rule sharedDevice="true" capabilityTypes="light" query="allow" command="allow" />
 *    </DeviceAccessPolicy>
 *
 *  Each condition is a comma separated list; empty or "*" matches everything:
 *    subjects, roles (the caller has one of them), devices (device ids), locations (the whole name of one of the places
 *    of the device location, case insensitive: "bed" does not match "Flowerbed"), capabilityTypes, commands,
 *    sharedDevice ("true", "false", empty for either).
 *  query and command are "allow", "deny" or "hide"; a rule without one says nothing about that action.
 *  A policy with a rule that is not valid uses none of its rules, so that everything is hidden and denied: leaving out
 *  only that rule would change what the rules after it decide. LoadConfig() then returns false and logs which rule.
 *  For a query, capabilityTypes and commands match a device that has a capability of one of the types.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CConfigurableDeviceAccessPolicy : public CIDeviceAccessPolicy ,
                                                                      public CORE::CIConfigurable
{
    public:

    static const CORE::CString ClassTypeName;
    static const CORE::CString NodeName;            /**< "DeviceAccessPolicy" */

    class GUCEF_DEVICECONTROL_EXPORT_CPP CRule
    {
        public:

        CORE::CString::StringSet subjects;
        CORE::CString::StringSet roles;
        CORE::CString::StringSet devices;
        CORE::CString::StringSet locations;
        CORE::CString::StringSet capabilityTypes;
        CORE::CString::StringSet commands;
        CORE::CString sharedDevice;
        bool allowUnauthenticated;
        CORE::CString query;
        CORE::CString command;

        CRule( void );

        bool LoadConfig( const CORE::CDataNode& node );
        void SaveConfig( CORE::CDataNode& node ) const;
    };
    typedef std::vector< CRule > TRuleVector;

    CConfigurableDeviceAccessPolicy( void );

    virtual ~CConfigurableDeviceAccessPolicy();

    void SetRules( const TRuleVector& rules );

    TRuleVector GetRules( void ) const;

    virtual EDeviceAccessDecision AuthorizeQuery( const CDeviceCaller& caller ,
                                                  const CIDevice& device      ,
                                                  CORE::CString& reason       ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual EDeviceAccessDecision AuthorizeCommand( const CDeviceCaller& caller          ,
                                                    const CIDevice& device               ,
                                                    const CICapability& capability       ,
                                                    const CORE::CString& command         ,
                                                    CORE::CString& reason                ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    TRuleVector m_rules;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H ? */
