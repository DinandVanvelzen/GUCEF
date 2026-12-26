/*
 *  AssetConverterLib: the files of an output before a pack format comes in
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H
#include "AssetConverterLib_CPackBuildStagedFile.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H ? */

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

/** The result of all steps of an output, in the order of the pack paths. It names no pack format. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildStagedContent
{
    public:

    CPackBuildStagedContent( void );

    ~CPackBuildStagedContent();

    /** False for a second file with one path and other content */
    bool Add( const CPackBuildStagedFile& file, CORE::CString& reason );

    const TPackBuildStagedFileVector& GetFiles( void ) const;

    const CPackBuildStagedFile* Find( const CORE::CString& packPath ) const;

    UInt64 GetTotalSize( void ) const;

    void Clear( void );

    private:

    TPackBuildStagedFileVector m_files;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDCONTENT_H ? */
