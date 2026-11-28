/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CUPDATETARGETBUILDER_H
#define GUCEF_PRODMAN_CUPDATETARGETBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#include "gucefPRODMAN_CProductDefinition.h"
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#include "gucefPRODMAN_CInstalledProduct.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCT_H ? */

#ifndef GUCEF_PRODMAN_CSTOREDETECTION_H
#include "gucefPRODMAN_CStoreDetection.h"
#define GUCEF_PRODMAN_CSTOREDETECTION_H
#endif /* GUCEF_PRODMAN_CSTOREDETECTION_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#include "gucefPRODMAN_CUpdateTargetSettings.h"
#define GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the update target (CUpdateTargetSettings) of a product from what the catalogue, the registry and the store
 *  detection say: the glue between the product layer and the update coordinator, and the place where the rules of
 *  store-managed mode (gucefPRODMAN design section 4) are put into effect.
 *
 *  The application's defaults (the engine settings, the thread pools, the apply mode, the limits, the timeouts) come as
 *  a template; the builder sets what belongs to the product:
 *  - the id and the product are the product id, the channel is the one of the install, the sources are the ones given;
 *  - the target never stops or starts anything by itself unless the template says so (the product is started by the
 *    launcher, see CProductLauncher), has no dependencies and no schedule, and a policy of MANUAL: the product manager
 *    decides when to check, prepare and apply, because an install must not be patched while its product runs;
 *  - the launch plan is the one of the product.
 *
 *  Store-managed mode, when the detection says a store owns the install:
 *  - the install root of the target is the content root of the install (record.GetContentRoot()), outside the install
 *    directory of the store, so the store's verification never sees what the launcher installs;
 *  - the engine leaves out every component the store owns (the ones the detection names, and the ones the catalogue or the
 *    manifest marks as store-owned): they are not fetched, planned, written, deleted or moved: only the components the
 *    launcher owns are patched;
 *  - a target that updates the launcher itself (selfUpdate in the template) is refused: the store updates it.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateTargetBuilder
{
    public:

    enum EBuildResult
    {
        BUILD_OK = 0                ,
        BUILD_INVALID               ,   /**< what is given makes no valid target: the error says what */
        BUILD_SELF_UPDATE_REFUSED       /**< the target would update the launcher itself on a store-managed install */
    };
    typedef enum EBuildResult TBuildResult;

    static TBuildResult Build( const CProductDefinition& product            ,
                               const CInstalledProduct& record              ,
                               const CStoreDetection& detection             ,
                               const CORE::CString::StringVector& sources   ,
                               const CUpdateTargetSettings& defaults        ,
                               CUpdateTargetSettings& target                ,
                               CORE::CString& error                         );

    private:

    CUpdateTargetBuilder( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATETARGETBUILDER_H ? */
