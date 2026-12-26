/*
 *  AssetConverterLib: the paths of the source files in the packs of a variant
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#define ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPATHMAPENTRY_H
#include "AssetConverterLib_CPackBuildPathMapEntry.h"
#define ASSETCONVERTERLIB_CPACKBUILDPATHMAPENTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPATHMAPENTRY_H ? */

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

class CPackBuildPlan;
class CPackProject;

/*-------------------------------------------------------------------------*/

/** From the source files to their places in the packs of a variant, over all packs of the variant. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildPathMap
{
    public:

    CPackBuildPathMap( void );

    ~CPackBuildPathMap();

    void Add( const CPackBuildPathMapEntry& entry );

    bool Build( const CPackProject& project, const CPackBuildPlan& plan, const CORE::CString& variant, TPackProjectProblemVector& problems );

    /** The size and SHA-256 of a file of a pack, once it is made; false when no entry has the place */
    bool SetFileFacts( const CORE::CString& packId, const CORE::CString& packPath, UInt64 size, const CORE::CString& sha256 );

    /** The place references lead to; 'ambiguous' when there are several and none is the primary one */
    const CPackBuildPathMapEntry* Find( const CORE::CString& sourcePath, bool& ambiguous ) const;

    const TPackBuildPathMapEntryVector& GetEntries( void ) const;

    private:

    TPackBuildPathMapEntryVector m_entries;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H ? */
