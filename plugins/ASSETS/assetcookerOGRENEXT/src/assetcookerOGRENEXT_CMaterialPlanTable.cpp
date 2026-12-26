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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetcookerOGRENEXT_CMaterialPlanTable.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialPlanTable::CMaterialPlanTable( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, const CMaterialGraphSet* graphs )
    : m_plans( scene.m_materials.size() )
    , m_defaultPlan()
{GUCEF_TRACE;

    for ( size_t m=0; m<m_plans.size(); ++m )
    {
        const CMaterialGraphFacts* facts = GUCEF_NULL != graphs ? graphs->GetFacts( (Int32) m ) : GUCEF_NULL;
        if ( GUCEF_NULL != facts )
            m_plans[ m ].Build( *facts );
        else
            m_plans[ m ].Build( scene, (Int32) m, report );
    }
}

/*-------------------------------------------------------------------------*/

const CMaterialPlan&
CMaterialPlanTable::GetPlan( Int32 materialIndex ) const
{GUCEF_TRACE;

    return materialIndex >= 0 && (size_t) materialIndex < m_plans.size() ? m_plans[ (size_t) materialIndex ] : m_defaultPlan;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
