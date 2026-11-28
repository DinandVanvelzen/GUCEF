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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CUpdateTargetBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateTargetBuilder::TBuildResult
CUpdateTargetBuilder::Build( const CProductDefinition& product            ,
                             const CInstalledProduct& record              ,
                             const CStoreDetection& detection             ,
                             const CORE::CString::StringVector& sources   ,
                             const CUpdateTargetSettings& defaults        ,
                             CUpdateTargetSettings& target                ,
                             CORE::CString& error                         )
{GUCEF_TRACE;

    error.Clear();
    target = defaults;
    target.id = product.GetId();
    target.product = product.GetId();
    target.channel = record.GetChannel();
    if ( target.channel.IsNULLOrEmpty() )
    {
        const CProductCatalogueChannel* channel = product.GetDefaultChannel();
        if ( GUCEF_NULL != channel )
            target.channel = channel->GetName();
    }
    target.sources = sources;
    target.dependsOn.clear();
    target.scheduleCron.Clear();
    target.windowStartUtc.Clear();
    target.windowEndUtc.Clear();
    target.policy = CUpdateTargetSettings::UPDATEPOLICY_MANUAL;
    target.launch = product.GetLaunch();

    const bool storeManaged = detection.GetManaged();
    if ( storeManaged )
    {
        if ( target.selfUpdate )
        {
            error = "the install of \"" + product.GetId() + "\" is managed by the store \"" + detection.GetStoreId() + "\": the store updates it, the launcher never updates itself there";
            return BUILD_SELF_UPDATE_REFUSED;
        }
        if ( record.GetContentRoot().IsNULLOrEmpty() )
        {
            error = "the store-managed install of \"" + product.GetId() + "\" has no content root for the components of the launcher";
            return BUILD_INVALID;
        }
        if ( record.GetContentRoot() == record.GetInstallRoot() )
        {
            error = "the content root of \"" + product.GetId() + "\" is the install directory of the store: the launcher never writes there";
            return BUILD_INVALID;
        }
        target.installRoot = record.GetContentRoot();
        target.engine.protectStoreOwnedComponents = false;
        target.engine.excludeStoreOwnedComponents = true;
        target.engine.excludedComponents.clear();
        const CORE::CString::StringVector& owned = detection.GetOwnedComponents();
        for ( size_t i=0; i<owned.size(); ++i )
            target.engine.excludedComponents.insert( owned[ i ] );
        CORE::CString::StringVector catalogueOwned;
        product.GetStoreOwnedComponentNames( catalogueOwned );
        for ( size_t i=0; i<catalogueOwned.size(); ++i )
            target.engine.excludedComponents.insert( catalogueOwned[ i ] );
    }
    else
    {
        target.installRoot = record.GetInstallRoot();
        target.engine.protectStoreOwnedComponents = false;
        target.engine.excludeStoreOwnedComponents = false;
        target.engine.excludedComponents.clear();
    }

    if ( target.sources.empty() )
    {
        error = "the product \"" + product.GetId() + "\" has no repository to update from";
        return BUILD_INVALID;
    }
    CORE::CString reason;
    if ( !target.IsValid( reason ) )
    {
        error = "the update target of \"" + product.GetId() + "\" is not valid: " + reason;
        return BUILD_INVALID;
    }
    return BUILD_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
