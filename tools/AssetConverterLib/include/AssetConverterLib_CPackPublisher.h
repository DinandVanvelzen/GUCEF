/*
 *  AssetConverterLib: puts the files of a pack project in an asset store and keeps what they replace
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

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHER_H
#define ASSETCONVERTERLIB_CPACKPUBLISHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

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

class CIntermediateLock;
class CIPackBuildObserver;
class CPackPublishContent;

/*-------------------------------------------------------------------------*/

/**
 *  Writes a publication into a storage location (CPackPublishLayout). Every file is copied to the staging area and read back
 *  first; then the files change places by renames, so that a publication is there as a whole or not at all. The files it takes
 *  the place of become the one previous generation of the project, as the store keeps it for its own outputs. A publication that
 *  a crash cut off is undone, or finished when all its files were in place, by the next one.
 *
 *  Files that no publication put there are left alone.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackPublisher
{
    public:

    static const CORE::CString FormatName;              /**< "gucef-pack-publication" */
    static const UInt32 FormatVersion = 1;
    static const CORE::CString PreviousFolderName;      /**< "previous" */
    static const CORE::CString GenerationFileName;      /**< "generation.json" */
    static const CORE::CString MarkerFileName;          /**< "swap.json" */

    CPackPublisher( const CORE::CString& locationVfsFolder, const CORE::CString& projectName );

    ~CPackPublisher();

    /** Keeps other publications of the project out until the publisher ends, and clears up after one that was cut off */
    bool Begin( bool& isBusy, CORE::CString& reason );

    /**
     *  Compares the content with what is in the store. 'keptOutputs' has "<pack>\n<target>/<variant>" of the packs that the project
     *  has and the content does not: their files stay
     */
    bool Compare( const CPackPublishContent& content, const CORE::CString::StringSet& keptOutputs, CIPackBuildObserver* observer, CORE::CString& reason );

    /** The same for files whose sizes and digests are known */
    bool Compare( const TPackPublishFileVector& files, const CORE::CString::StringSet& keptOutputs, CIPackBuildObserver* observer, CORE::CString& reason );

    /**
     *  Compares the previous generation with what is in the store, in the place of a content: Publish() then puts it back, with
     *  its licence record, and what it replaces becomes the previous generation. 'isThere' tells whether there is one
     */
    bool CompareWithPrevious( CIPackBuildObserver* observer, bool& isThere, CORE::CString& reason );

    /** Reads the files for their sizes and digests */
    static bool Measure( TPackPublishFileVector& files, CIPackBuildObserver* observer, CORE::CString& reason );

    /** What goes in the licence record of the project (CPackPublishContent::DescribeLicences()). The owner is the one of the first publication; 'owner' is that of a new one */
    void SetLicences( const CORE::CDataNode& licences, const CORE::CString& owner );

    /** Those of the content with their state, then the ones that are left over from earlier publications */
    const TPackPublishFileVector& GetFiles( void ) const { return m_files; }

    UInt32 GetCount( const CORE::CString& state ) const;

    /** Whether a file that is there differs, or is left over */
    bool NeedsReplace( void ) const;

    /** Whether anything is written; needs Begin() and Compare(). Without 'replace' new files only, and nothing when a file differs */
    bool Publish( bool replace, CIPackBuildObserver* observer, bool& isWritten, CORE::CString& reason );

    /** The VFS folder of the generation that the last publication replaced */
    CORE::CString GetPreviousFolder( void ) const;

    private:

    CPackPublisher( const CPackPublisher& src );              /**< not implemented */
    CPackPublisher& operator=( const CPackPublisher& src );   /**< not implemented */

    CORE::CString MakePublication( bool withSurplus ) const;
    CORE::CString MakeLicenceRecord( const CORE::CString& present ) const;
    bool Stage( const CPackPublishFile& file, CORE::CString& reason ) const;
    bool Swap( const CORE::CString::StringVector& setAside, const CORE::CString::StringVector& placed, const CORE::CString::StringVector& kept, CORE::CString& reason );
    bool Undo( const CORE::CDataNode& marker );
    bool Finish( void );
    bool Recover( CORE::CString& reason );

    CORE::CString m_projectName;
    CORE::CString m_folder;             /**< of the project in the store */
    CORE::CString m_generations;
    CORE::CString m_staging;
    CIntermediateLock* m_lock;
    TPackPublishFileVector m_files;
    TPackPublishFileVector m_kept;      /**< of packs that are not published now */
    CORE::CDataNode m_licences;
    CORE::CString m_owner;
    CORE::CString m_present;            /**< the publication file as it is in the store */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPUBLISHER_H ? */
