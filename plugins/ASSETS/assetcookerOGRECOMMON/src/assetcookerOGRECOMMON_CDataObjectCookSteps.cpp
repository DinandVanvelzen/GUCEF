/*
 *  assetcookerOGRECOMMON: The data object cook steps of a cooker plugin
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

#ifndef ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#include "AssetConverterLib_CAssetDataObject.h"
#define ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#endif /* ASSETCONVERTERLIB_CASSETDATAOBJECT_H ? */

#include "assetcookerOGRECOMMON_CDataObjectCookSteps.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDataObjectCookSteps::CDataObjectCookSteps( void )
    : m_registry()
    , m_inputCook()
    , m_physicalMaterialCook()
    , m_behaviorTreeCook( ASSETCONVERTER::CAssetDataObject::KindBehaviorTree )
    , m_blackboardCook( ASSETCONVERTER::CAssetDataObject::KindBlackboard )
    , m_envQueryCook( ASSETCONVERTER::CAssetDataObject::KindEnvQuery )
{GUCEF_TRACE;

    m_registry.Register( &m_inputCook );
    m_registry.Register( &m_physicalMaterialCook );
    m_registry.Register( &m_behaviorTreeCook );
    m_registry.Register( &m_blackboardCook );
    m_registry.Register( &m_envQueryCook );
}

/*-------------------------------------------------------------------------*/

CDataObjectCookSteps::~CDataObjectCookSteps()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDataObjectCookStepRegistry&
CDataObjectCookSteps::GetRegistry( void )
{GUCEF_TRACE;

    return m_registry;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
