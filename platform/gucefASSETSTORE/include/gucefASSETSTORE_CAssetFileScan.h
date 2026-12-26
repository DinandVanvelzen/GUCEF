/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETFILESCAN_H
#define GUCEF_ASSETSTORE_CASSETFILESCAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#include "gucefASSETSTORE_CAssetCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILEFILTER_H
#include "gucefASSETSTORE_CAssetFileFilter.h"
#define GUCEF_ASSETSTORE_CASSETFILEFILTER_H
#endif /* GUCEF_ASSETSTORE_CASSETFILEFILTER_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETFILEVISITOR_H
#include "gucefASSETSTORE_CIAssetFileVisitor.h"
#define GUCEF_ASSETSTORE_CIASSETFILEVISITOR_H
#endif /* GUCEF_ASSETSTORE_CIASSETFILEVISITOR_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Gives the files of the catalogue that pass a filter (CAssetFileFilter) to a visitor, batch by batch, so the memory
 *  in use does not grow with the number of files. What the filter narrows down is left to the database: a few assets or
 *  packs are looked up by their ids, size, role, digest and directory are predicates. A filter that names many assets
 *  reads the table in ranges of the asset id and drops the rows of the others.
 *
 *  Who may see which packs is not known here: the caller puts the packs it allows in the filter.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetFileScan
{
    public:

    static const UInt32 MaxIdsInQuery;           /**< the most ids a query names */

    static TAssetStoreStatus Run( const CAssetCatalogue& catalogue, const CAssetFileFilter& filter, CIAssetFileVisitor& visitor );

    private:

    static TAssetStoreStatus ScanRows( const CAssetCatalogue& catalogue, const CORE::CDataTableQuery& query,
                                       const CAssetFileFilter& filter, CIAssetFileVisitor& visitor );

    CAssetFileScan( void );                                   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETFILESCAN_H ? */
