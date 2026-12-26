/*
 *  AssetConverterLib: the mapping table of a pack project as CSV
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTABLE_H
#define ASSETCONVERTERLIB_CPACKPROJECTTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIPackBuildSourceResolver;
class CPackBuildPlan;
class CPackProject;
class CPackProjectTableImport;

/*-------------------------------------------------------------------------*/

/**
 *  The mapping table: a line per placement, with the columns AssetType, TargetFormat, PackPath, SourcePath, Pack,
 *  Variants, ItemId, Required, Usage, Notes, and for an export OriginalPath and Status. UTF-8 with a header line, read
 *  and written with CCsvTableCodec.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectTable
{
    public:

    static void GetColumnNames( CORE::CString::StringVector& names, bool forExport );

    /** Changes 'project', which the caller gives as a copy for a preview. Without a resolver source paths are kept as text */
    static bool Import( const CORE::CString& csvText, EPackTableImportMode mode, CIPackBuildSourceResolver* resolver, CPackProject& project, CPackProjectTableImport& result );

    /** The status column needs a plan */
    static bool Export( const CPackProject& project, const CPackBuildPlan* plan, CORE::CString& csvText );

    private:

    CPackProjectTable( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTTABLE_H ? */
