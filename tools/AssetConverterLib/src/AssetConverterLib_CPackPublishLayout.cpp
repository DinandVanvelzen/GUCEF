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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#include "AssetConverterLib_CPackProjectPack.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPACK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPACK_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTARGET_H
#include "AssetConverterLib_CPackProjectTarget.h"
#define ASSETCONVERTERLIB_CPACKPROJECTTARGET_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTTARGET_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#include "AssetConverterLib_CPackPublishLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackPublishLayout::ProjectsArea = "projects";
const CORE::CString CPackPublishLayout::GenerationsArea = "generations";
const CORE::CString CPackPublishLayout::StagingArea = "staging";
const CORE::CString CPackPublishLayout::PackagesFolder = "packages";
const CORE::CString CPackPublishLayout::SourcesFolder = "sources";
const CORE::CString CPackPublishLayout::ProfilesFolder = "profiles";
const CORE::CString CPackPublishLayout::PublicationFileName = "publication.json";
const CORE::CString CPackPublishLayout::LicenceFileName = "licence.json";
const CORE::CString CPackPublishLayout::PackName = "assets";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPackPublishLayout::IsFolderName( const CORE::CString& name, CORE::CString& reason )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
    {
        reason = "it is empty";
        return false;
    }
    if ( name.HasChar( '/', true ) >= 0 || name.HasChar( '\\', true ) >= 0 || name.StartsWith( "." ) )
    {
        reason = "\"" + name + "\" is not the name of one folder";
        return false;
    }
    if ( !CPackProjectPathRules::IsValid( name, reason ) )
        return false;
    if ( !GUPPACK::CGupPackFormat::IsCanonicalPath( name ) )
    {
        reason = "\"" + name + "\" is a reserved name, is too long, or ends with a dot or a space";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublishLayout::GetProjectFolder( const CORE::CString& locationFolder, const CORE::CString& projectName )
{GUCEF_TRACE;

    return CVfsPaths::Join( CVfsPaths::Join( locationFolder, ProjectsArea ), projectName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublishLayout::GetGenerationsFolder( const CORE::CString& locationFolder, const CORE::CString& projectName )
{GUCEF_TRACE;

    return CVfsPaths::Join( CVfsPaths::Join( CVfsPaths::Join( locationFolder, GenerationsArea ), ProjectsArea ), projectName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublishLayout::GetStagingFolder( const CORE::CString& locationFolder, const CORE::CString& projectName )
{GUCEF_TRACE;

    return CVfsPaths::Join( CVfsPaths::Join( locationFolder, StagingArea ), "publish-" + projectName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublishLayout::GetProjectFileName( const CORE::CString& projectName )
{GUCEF_TRACE;

    return projectName + "." + CPackProject::FileExtension;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackPublishLayout::GetSourceFolder( const CORE::CString& mountName )
{GUCEF_TRACE;

    return CVfsPaths::Join( SourcesFolder, mountName );
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishLayout::GetPackagePath( const CPackProject& project, const CORE::CString& packId, const CORE::CString& target, const CORE::CString& variant, CORE::CString& path, CORE::CString& reason )
{GUCEF_TRACE;

    path.Clear();
    CORE::CString problem;
    const CORE::CString name = 1 == project.GetPacks().size() ? PackName : packId;
    if ( !IsFolderName( target, problem ) || !IsFolderName( variant, problem ) || !IsFolderName( name, problem ) )
    {
        reason = "The pack \"" + packId + "\" for \"" + target + "/" + variant + "\" has no place in a store: " + problem;
        return false;
    }
    size_t variantCount = 0;
    for ( size_t t=0; t<project.GetTargets().size(); ++t )
        if ( project.GetTargets()[ t ].GetId() == target )
            variantCount = project.GetTargets()[ t ].GetVariants().size();
    path = CVfsPaths::Join( PackagesFolder, target );
    if ( variantCount > 1 )
        path = CVfsPaths::Join( path, variant );
    path = CVfsPaths::Join( path, name + ".guppack" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
