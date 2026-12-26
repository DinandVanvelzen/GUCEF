/*
 *  AssetConverterLib: the references of the index files of a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H
#include "AssetConverterLib_CPackBuildReferenceUse.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#include "AssetConverterLib_CPackBuildReference.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEFORM_H
#include "AssetConverterLib_CPackBuildReferenceForm.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEFORM_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEFORM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTINDEXROOT_H
#include "AssetConverterLib_CPackProjectIndexRoot.h"
#define ASSETCONVERTERLIB_CPACKPROJECTINDEXROOT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTINDEXROOT_H ? */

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

class CPackProject;
class CPackProjectIndex;

/*-------------------------------------------------------------------------*/

/** Reads declared index files and resolves their references to source files and items. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildReferenceIndex
{
    public:

    static const CORE::CString PackSource;      /**< "pack:/" */

    CPackBuildReferenceIndex( void );

    ~CPackBuildReferenceIndex();

    /** Every reference of the file, and all faults together */
    bool Read( const CPackProject& project, const CPackProjectIndex& index, const CORE::CString& indexVfsPath, TPackBuildReferenceUseVector& uses, TPackProjectProblemVector& problems ) const;

    /** An item for each file that is not in the list yet */
    bool ProposeItems( const CPackProject& project, const TPackBuildReferenceUseVector& uses, const CORE::CString& packId, TPackProjectItemVector& items ) const;

    /**
     *  The references of the bytes of an index file, with a use for each in the same order. A use without a source path
     *  that is not ignored has been reported. "indexSourcePath" is "<mount>:/<path>" of the file.
     */
    static bool Find( const CPackProjectIndex& index, const CORE::CDynamicBuffer& file, const CORE::CString& indexSourcePath,
                      TPackBuildReferenceVector& references, TPackBuildReferenceUseVector& uses, TPackProjectProblemVector& problems );

    /** What one reference stands for; "root" has the source "relative" for a reference without a declared root */
    static bool Resolve( const CPackProjectIndex& index, const CORE::CString& indexSourcePath, const CPackBuildReference& reference,
                         CPackBuildReferenceForm& form, CORE::CDataNode& parts, CPackProjectIndexRoot& root,
                         bool& ignored, CORE::CString& sourcePath, CORE::CString& reason );

    /** "<mount>:/<path>" of the original of an item, empty for an item without one */
    static CORE::CString MakeItemSourcePath( const CPackProjectItem& item );

    /** Whether a source path is "pack:/<path>": a root with the source "pack:/" stands for the places in the packs, for index files that name those */
    static bool GetPlaceInPacks( const CORE::CString& sourcePath, CORE::CString& packPath );

    /** The path with "/" and without "." and ".." segments; false when it leaves its start */
    static bool NormalisePath( const CORE::CString& path, CORE::CString& normalised );

    private:

    CPackBuildReferenceIndex( const CPackBuildReferenceIndex& src );              /**< not implemented */
    CPackBuildReferenceIndex& operator=( const CPackBuildReferenceIndex& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */
