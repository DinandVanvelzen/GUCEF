/*
 *  AssetConverterLib: where the packs, the project file and the sources of a pack project are in an asset store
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

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#define ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H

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

/*-------------------------------------------------------------------------*/

/**
 *  The area of a storage location with the published pack projects:
 *
 *    <location>/projects/<project>/<project>.packproject.json     the project; its folder mounts lead to "sources"
 *    <location>/projects/<project>/packages/<target>/assets.guppack
 *                                                                  the finished pack, with its volumes, its mount description and
 *                                                                  its build record beside it
 *    <location>/projects/<project>/sources/<mount>/...             the files of the folder mounts that the project is made of
 *    <location>/projects/<project>/profiles/...                    the platform profiles of the project
 *    <location>/projects/<project>/publication.json                what the last publication put there
 *    <location>/projects/<project>/licence.json                    who published it, and what the licences of its sources restrict
 *    <location>/generations/projects/<project>/previous/...        the files that the last publication replaced
 *    <location>/staging/publish-<project>/...                      a publication that is being written
 *
 *  A project with several packs names the files after the packs in place of "assets", and a target with several variants has a
 *  folder for each below its own.
 *
 *  CPackStorageLayout of gucefASSETSTORE has the same names for the store itself.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackPublishLayout
{
    public:

    static const CORE::CString ProjectsArea;            /**< "projects" */
    static const CORE::CString GenerationsArea;         /**< "generations" */
    static const CORE::CString StagingArea;             /**< "staging" */
    static const CORE::CString PackagesFolder;          /**< "packages" */
    static const CORE::CString SourcesFolder;           /**< "sources" */
    static const CORE::CString ProfilesFolder;          /**< "profiles" */
    static const CORE::CString PublicationFileName;     /**< "publication.json" */
    static const CORE::CString LicenceFileName;         /**< "licence.json" */
    static const CORE::CString PackName;                /**< "assets", of the only pack of a project */

    /** Whether the name can be that of one folder on every platform; the reason when it cannot */
    static bool IsFolderName( const CORE::CString& name, CORE::CString& reason );

    /** "<location>/projects/<project>" */
    static CORE::CString GetProjectFolder( const CORE::CString& locationFolder, const CORE::CString& projectName );

    /** "<location>/generations/projects/<project>" */
    static CORE::CString GetGenerationsFolder( const CORE::CString& locationFolder, const CORE::CString& projectName );

    /** "<location>/staging/publish-<project>" */
    static CORE::CString GetStagingFolder( const CORE::CString& locationFolder, const CORE::CString& projectName );

    /** "<project>.packproject.json" */
    static CORE::CString GetProjectFileName( const CORE::CString& projectName );

    /** "sources/<mount>" */
    static CORE::CString GetSourceFolder( const CORE::CString& mountName );

    /** The path of a pack below the folder of the project; false with the reason when its names cannot be those of folders */
    static bool GetPackagePath( const CPackProject& project, const CORE::CString& packId, const CORE::CString& target, const CORE::CString& variant, CORE::CString& path, CORE::CString& reason );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H ? */
