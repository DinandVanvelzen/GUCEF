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

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANENTRY_H
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** One line of the report of a storage scan: what it found or did for a folder or file of the original area */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetStorageScanEntry : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString ActionAdopted;           /**< "adopted": a folder the catalogue did not know is a pack now */
    static const CORE::CString ActionUpdated;           /**< "updated": files were added, changed or removed */
    static const CORE::CString ActionMissing;           /**< "missing": the folder of a pack is gone */
    static const CORE::CString ActionRecovered;         /**< "recovered": the folder of a missing pack is back */
    static const CORE::CString ActionLicence;           /**< "licence": the licence of a pack changed */
    static const CORE::CString ActionSettling;          /**< "settling": a file changed too recently, left for the next run */
    static const CORE::CString ActionBusy;              /**< "busy": another job or an ingest works on the pack, left for the next run */
    static const CORE::CString ActionNotAPack;          /**< "notAPack": what cannot be a pack where it is, with the reason */
    static const CORE::CString ActionOffline;           /**< "offline": a location that cannot be reached */
    static const CORE::CString ActionFailed;            /**< "failed": retried at the next run */
    static const CORE::CString ActionDiffers;           /**< "differs": the first look at a pack found it other than the catalogue has it; nothing was applied */

    CORE::CString locationId;
    CORE::CString path;                     /**< below the original area of the location */
    CORE::CString packId;
    CORE::CString action;
    CORE::CString message;
    CORE::CString duplicateOfPackId;        /**< a pack that was adopted with the files of another one */

    CAssetStorageScanEntry( void );
    virtual ~CAssetStorageScanEntry() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANENTRY_H ? */
