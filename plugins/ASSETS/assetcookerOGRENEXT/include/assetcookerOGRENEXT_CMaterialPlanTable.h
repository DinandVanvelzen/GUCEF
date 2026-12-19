/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H
#include "assetcookerOGRENEXT_CMaterialGraphSet.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#include "assetcookerOGRENEXT_CMaterialPlan.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The plans (CMaterialPlan) of all materials of a scene, made once: the meshes and the materials of the scene are cooked with
 *  the same table. The scene must not change its materials, textures or meshes between the two.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CMaterialPlanTable
{
    public:

    /** @param graphs the cooked graphs of the materials, NULL for none */
    CMaterialPlanTable( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, const CMaterialGraphSet* graphs = GUCEF_NULL );

    /** The plan of the material; an index outside the materials of the scene gives the plan of a submesh without material */
    const CMaterialPlan& GetPlan( Int32 materialIndex ) const;

    private:

    GUCEF::vector< CMaterialPlan > m_plans;
    CMaterialPlan m_defaultPlan;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H ? */
