/*
 *  AssetWorkbenchLib: the content of a pack as it is going to be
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

#ifndef ASSETWORKBENCHLIB_CPACKTREEPREVIEW_H
#define ASSETWORKBENCHLIB_CPACKTREEPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#include "AssetConverterLib_CPackBuildRecord.h"
#define ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRECORD_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKTREEENTRY_H
#include "AssetWorkbenchLib_CPackTreeEntry.h"
#define ASSETWORKBENCHLIB_CPACKTREEENTRY_H
#endif /* ASSETWORKBENCHLIB_CPACKTREEENTRY_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER { class CPackBuildPlan; class CPackProject; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The files of one output of a plan as a tree: a list of folders and files in the order they are shown, every folder with
 *  the number and the size of the files below it. An entry without a source is a gap, two items with one path are a conflict.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackTreePreview
{
    public:

    CPackTreePreview( void );

    ~CPackTreePreview();

    /** An empty pack or variant takes the first output that fits. False when the plan has none */
    bool Build( const ASSETCONVERTER::CPackProject& project, const ASSETCONVERTER::CPackBuildPlan& plan, const CORE::CString& packId, const CORE::CString& variant );

    /** From here on Build() marks what differs from a built pack, by the record beside it. False when there is no record that can be read */
    bool CompareWithPack( const CORE::CString& packVfsPath, CORE::CString& reason );

    void EndComparison( void );

    bool IsComparing( void ) const;

    const TPackTreeEntryVector& GetEntries( void ) const;

    /** The output that is shown */
    const CORE::CString& GetPackId( void ) const;

    const CORE::CString& GetVariant( void ) const;

    const CORE::CString& GetFileName( void ) const;

    UInt64 GetSize( void ) const;

    /** Of the comparison: how many files are "added", "changed" or "missing" */
    UInt32 CountDifferences( const CORE::CString& difference ) const;

    private:

    TPackTreeEntryVector m_entries;
    ASSETCONVERTER::CPackBuildRecord m_record;
    bool m_isComparing;
    CORE::CString m_packId;
    CORE::CString m_variant;
    CORE::CString m_fileName;
    UInt64 m_size;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKTREEPREVIEW_H ? */
