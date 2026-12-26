/*
 *  AssetConverterLib: a publication that another program than the pack designer writes into the store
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

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#define ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHFILE_H
#include "AssetConverterLib_CPackPublishFile.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHFILE_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHFILE_H ? */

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

class CIPackBuildObserver;
class CPackPublisher;

/*-------------------------------------------------------------------------*/

/**
 *  A publication in two programs: the one with the project measures its files and asks, the one with the storage location compares
 *  and writes. The request names every file with its size and digest. The files themselves are in a folder at their paths of
 *  the publication, and only those that the location does not have.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackPublishTransfer
{
    public:

    static const CORE::CString Operation;           /**< "packproject_receive", as CAssetPackProjectOperations of gucefASSETSTORE has it */
    static const CORE::CString ContentFolder;       /**< "contentFolder": the member with the VFS folder of the files. The program with the location sets it */
    static const CORE::CString Owner;               /**< "owner": the member with who publishes */
    static const CORE::CString Restore;             /**< "restore": the member that asks for the previous generation in the place of files */
    static const CORE::CString RequestFile;         /**< "requestFile": the member that tells that the list of the files is in the content folder too, as RequestFileName */
    static const CORE::CString RequestFileName;     /**< "request.json" */
    static const CORE::CString ContentFileName;     /**< "content.bin": the content of all files that are sent, one after the other */

    /** 'files' are measured (CPackPublisher::Measure()), 'licences' is of CPackPublishContent::DescribeLicences() */
    static void WriteRequest( const CORE::CString& projectName, const TPackPublishFileVector& files, const CORE::CString::StringSet& keptOutputs, const CORE::CDataNode& licences, bool replace, bool dryRun, CORE::CDataNode& request );

    /** Asks for the previous generation */
    static void WriteRestoreRequest( const CORE::CString& projectName, bool dryRun, CORE::CDataNode& request );

    /**
     *  Moves the list of the files of a request into a document of its own, which has no limit to its size. 'sent' are the files
     *  whose content follows in ContentFileName, in their order: the list gets their offsets there
     */
    static void SplitRequest( CORE::CDataNode& request, const TPackPublishFileVector& sent, CORE::CDataNode& list );

    /** Compares, and writes unless it is a dry run. Nothing of the request is trusted: names, paths and digests are checked */
    static bool Receive( const CORE::CDataNode& request, const CORE::CString& locationVfsFolder, CIPackBuildObserver* observer, CORE::CDataNode& answer, CORE::CString& code, CORE::CString& reason );

    /** The states of an answer on the files of its request; false when the answer does not have them */
    static bool ReadStates( const CORE::CDataNode& answer, TPackPublishFileVector& files );

    /** "counts" per state, and "files" with those that are not there already: the ones in the way first, and no more than MaxListedFiles */
    static void WriteOutcome( const CPackPublisher& publisher, CORE::CDataNode& answer );

    static const UInt32 MaxListedFiles = 500;

    /** Of "counts" of an answer */
    static UInt32 ReadCount( const CORE::CDataNode& answer, const CORE::CString& state );

    /** The refusal of a publication that would replace files */
    static CORE::CString MakeExistsReason( UInt32 differingFiles, const CORE::CString& projectName );

    private:

    CPackPublishTransfer( void );   /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H ? */
