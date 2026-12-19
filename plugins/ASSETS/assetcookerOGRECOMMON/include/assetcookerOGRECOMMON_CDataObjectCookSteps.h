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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPS_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H
#include "assetcookerOGRECOMMON_CDataObjectCookStepRegistry.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CINPUTCOOK_H
#include "assetcookerOGRECOMMON_CInputCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CINPUTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CINPUTCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CBEHAVECOOK_H
#include "assetcookerOGRECOMMON_CBehaveCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CBEHAVECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CBEHAVECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPHYSICALMATERIALCOOK_H
#include "assetcookerOGRECOMMON_CPhysicalMaterialCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPHYSICALMATERIALCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPHYSICALMATERIALCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The registry of cook steps of one cooker plugin, with the steps of the kinds that the cookers of the Ogre lines share
 *  registered in it: input bindings, physical materials, behaviour trees, blackboards and environment queries.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CDataObjectCookSteps
{
    public:

    CDataObjectCookSteps( void );

    ~CDataObjectCookSteps();

    CDataObjectCookStepRegistry& GetRegistry( void );

    private:

    CDataObjectCookSteps( const CDataObjectCookSteps& src );              /**< not implemented */
    CDataObjectCookSteps& operator=( const CDataObjectCookSteps& src );   /**< not implemented */

    private:

    CDataObjectCookStepRegistry m_registry;
    CInputCook m_inputCook;
    CPhysicalMaterialCook m_physicalMaterialCook;
    CBehaveCook m_behaviorTreeCook;
    CBehaveCook m_blackboardCook;
    CBehaveCook m_envQueryCook;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPS_H ? */
