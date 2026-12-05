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

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLPLUGINMANAGER_H
#define GUCEF_DEVICECONTROL_CDEVICECONTROLPLUGINMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPLUGINMANAGER_H
#include "CPluginManager.h"
#define GUCEF_CORE_CPLUGINMANAGER_H
#endif /* GUCEF_CORE_CPLUGINMANAGER_H ? */

#ifndef GUCEF_DEVICECONTROL_MACROS_H
#include "gucefDEVICECONTROL_macros.h"
#define GUCEF_DEVICECONTROL_MACROS_H
#endif /* GUCEF_DEVICECONTROL_MACROS_H ? */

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
 *  Loads device control plugins (plugin type "GucefDeviceControlPlugin", see gucefDEVICECONTROL_PluginAPI.h): a plugin
 *  adds its backend types to the backend factory when it loads. Before a plugin is unloaded, the backends of its types
 *  are stopped and removed, since their code goes with it.
 */
class GUCEF_DEVICECONTROL_EXPORT_CPP CDeviceControlPluginManager : public CORE::CPluginManager
{
    public:

    static const CORE::CString PluginTypeName;     /**< "GucefDeviceControlPlugin" */

    virtual CORE::CString GetPluginType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual CORE::TPluginPtr RegisterPlugin( void* modulePtr                         ,
                                             CORE::TPluginMetaDataPtr pluginMetaData ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool UnregisterPlugin( CORE::TPluginPtr plugin ) GUCEF_VIRTUAL_OVERRIDE;

    private:
    friend class CDeviceControlGlobal;

    CDeviceControlPluginManager( void );

    virtual ~CDeviceControlPluginManager();

    CDeviceControlPluginManager( const CDeviceControlPluginManager& src );              /**< not implemented */
    CDeviceControlPluginManager& operator=( const CDeviceControlPluginManager& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLPLUGINMANAGER_H ? */
