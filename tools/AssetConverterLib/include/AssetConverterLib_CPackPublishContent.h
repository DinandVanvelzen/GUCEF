/*
 *  AssetConverterLib: the files that make up the publication of a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H
#define ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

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
class CPackBuildRecord;
class CPackProject;
class CPackProjectLink;

/*-------------------------------------------------------------------------*/

/**
 *  Collects the files of a publication: finished packs under the names they have in the store, the project with its folder mounts
 *  led to the published sources, and the files of those mounts that the project uses.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackPublishContent
{
    public:

    /** The project outlives the content */
    explicit CPackPublishContent( const CPackProject& project );

    ~CPackPublishContent();

    /** A finished pack with its volumes, its mount description and its record; 'outputPath' gets the path of the pack */
    bool AddOutput( const CORE::CString& recordVfsPath, const CPackBuildRecord& record, CORE::CString& outputPath, TPackProjectProblemVector& problems );

    /** Where every pack of the project is published: file name of its output to path below the folder of the project. An overlay finds its base there */
    void SetOutputPaths( const CORE::CString::StringMap& paths ) { m_outputPaths = paths; }

    /** The project file, and the platform profiles beside it */
    bool AddProject( const CORE::CString& projectVfsFolder, TPackProjectProblemVector& problems );

    /**
     *  The files of the folder mounts that the items are linked to, and those that the steps of the plan read beside them. The
     *  plan is one of the whole project; what a conversion reads is known once it was made
     */
    bool AddSources( CIPackBuildSourceResolver& resolver, const CPackBuildPlan& plan, TPackProjectProblemVector& problems );

    /** Whether the paths can be used on every platform, no two that differ in letter case only, and whether what an overlay lies over is there */
    bool Check( TPackProjectProblemVector& problems ) const;

    const TPackPublishFileVector& GetFiles( void ) const { return m_files; }

    /** The licences of the source packs and files that AddSources() met, and all that they restrict. A source whose licence nobody stated counts as one that is not passed on and not learned from */
    void DescribeLicences( CORE::CDataNode& node ) const;

    private:

    CPackPublishContent( const CPackPublishContent& src );              /**< not implemented */
    CPackPublishContent& operator=( const CPackPublishContent& src );   /**< not implemented */

    void AddFile( const CORE::CString& path, const CORE::CString& kind, const CORE::CString& sourceVfsPath, const CORE::CString& text );
    bool IsFolderMount( const CORE::CString& mountName ) const;
    bool AddLink( CIPackBuildSourceResolver& resolver, const CORE::CString& itemId, const CPackProjectLink& link, TPackProjectProblemVector& problems );

    const CPackProjectMount* FindMount( const CORE::CString& mountName ) const;

    /** The name that a file of the build has beside the published pack; false with the reason when it is not published there */
    bool GetPublishedName( const CORE::CString& builtName, const CORE::CString& outputPath, const CORE::CString& named, CORE::CString& name, CORE::CString& reason );

    /** Takes the licence of a source into the record of the project; one time per source pack and per statement of the project */
    void NoteLicence( CIPackBuildSourceResolver& resolver, const CPackProjectLink& link );

    /** A file below the folder of one of the mounts; false when it is in none */
    bool AddSourceFile( const CORE::CString& vfsPath );

    const CPackProject& m_project;
    TPackPublishFileVector m_files;
    CORE::CString::StringSet m_paths;
    CORE::CString::StringMap m_mountFolders;    /**< mount: its VFS folder */
    CORE::CString::StringMap m_outputPaths;     /**< file name of an output of the build: its path in the publication */
    CORE::CString::StringMap m_needed;          /**< path: what needs the file there */
    CORE::CString::StringMap m_licences;        /**< "<mount>:<source pack or file>": the licence. No file for those that the project speaks for */
    CORE::CString::StringSet m_restrictions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H ? */
