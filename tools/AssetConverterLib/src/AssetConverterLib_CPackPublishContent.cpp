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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#include "AssetConverterLib_CPackBuildFolderContent.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#include "AssetConverterLib_CPackBuildMountDescription.h"
#define ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#include "AssetConverterLib_CPackBuildRecord.h"
#define ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRECORD_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUN_H
#include "AssetConverterLib_CPackBuildRun.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#include "AssetConverterLib_CPackBuildSource.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H
#include "AssetConverterLib_CPackProjectLicence.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLICENCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#include "AssetConverterLib_CPackProjectStorage.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#include "AssetConverterLib_CPackProjectVariantSelector.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#include "AssetConverterLib_CPackPublishLayout.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "AssetConverterLib_CPackPublishContent.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const OriginalArea = "original";

/*-------------------------------------------------------------------------*/

VFS::CVFS&
GetVfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

bool
AddError( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& itemId, const CORE::CString& variant )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text );
    problem.SetItemId( itemId );
    problem.SetVariant( variant );
    problems.push_back( problem );
    return false;
}

/*-------------------------------------------------------------------------*/

void
AddWarning( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& itemId )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, code, text );
    problem.SetItemId( itemId );
    problems.push_back( problem );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackPublishContent::CPackPublishContent( const CPackProject& project )
    : m_project( project )
    , m_files()
    , m_paths()
    , m_mountFolders()
    , m_outputPaths()
    , m_needed()
    , m_licences()
    , m_restrictions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackPublishContent::~CPackPublishContent()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackPublishContent::AddFile( const CORE::CString& path, const CORE::CString& kind, const CORE::CString& sourceVfsPath, const CORE::CString& text )
{GUCEF_TRACE;

    if ( !m_paths.insert( path ).second )
        return;
    CPackPublishFile file;
    file.SetPath( path );
    file.SetKind( kind );
    file.SetSourceVfsPath( sourceVfsPath );
    file.SetText( text );
    m_files.push_back( file );
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishContent::GetPublishedName( const CORE::CString& builtName, const CORE::CString& outputPath, const CORE::CString& named, CORE::CString& name, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString::StringMap::const_iterator place = m_outputPaths.find( builtName );
    if ( place == m_outputPaths.end() || CVfsPaths::FolderOf( (*place).second ) != CVfsPaths::FolderOf( outputPath ) )
    {
        reason = named + " lies over \"" + builtName + "\", which is not published in the same folder: an overlay and its base are packs of one project for one variant";
        return false;
    }
    name = CVfsPaths::NameOf( (*place).second );
    m_needed[ (*place).second ] = named;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishContent::AddOutput( const CORE::CString& recordVfsPath, const CPackBuildRecord& record, CORE::CString& outputPath, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CORE::CString& packId = record.GetPackId();
    const CORE::CString& variantName = record.GetVariant();
    const CORE::CString named = "The pack \"" + packId + "\" for \"" + variantName + "\"";
    CORE::CString target;
    CORE::CString variant;
    CORE::CString reason;
    CPackProjectVariantSelector::SplitVariantName( variantName, target, variant );
    if ( !CPackPublishLayout::GetPackagePath( m_project, packId, target, variant, outputPath, reason ) )
        return AddError( problems, CPackProjectProblem::CodePath, reason, CORE::CString::Empty, variantName );
    if ( "guppack" != record.GetOutput().GetKind() )
        return AddError( problems, CPackProjectProblem::CodeOutput, named + " was built as \"" + record.GetOutput().GetKind() + "\": a folder is for development, and what is published is a guppack", CORE::CString::Empty, variantName );
    const CORE::CString::StringVector& builtFiles = record.GetOutput().GetFiles();
    if ( builtFiles.empty() )
        return AddError( problems, CPackProjectProblem::CodeOutput, named + " has a build record without files", CORE::CString::Empty, variantName );

    const CORE::CString folder = CVfsPaths::FolderOf( recordVfsPath );
    const CORE::CString descriptionPath = CVfsPaths::Join( folder, CVfsPaths::NameOf( record.GetOutput().GetMountDescriptionVfsPath() ) );
    CPackBuildMountDescription description;
    if ( record.GetOutput().GetMountDescriptionVfsPath().IsNULLOrEmpty() || !description.Load( descriptionPath ) )
        return AddError( problems, CPackProjectProblem::CodeOutput, named + " has no mount description that can be read", CORE::CString::Empty, variantName );
    // an overlay is described as its base with the patches over it, which are all beside it
    const CORE::CString builtName = CVfsPaths::NameOf( builtFiles[ 0 ] );
    m_outputPaths[ builtName ] = outputPath;
    CORE::CString mountedFile;
    CORE::CString patchList;
    const CORE::CString::StringVector patches = CPackProject::ReadText( description.GetSettings(), CPackBuildMountDescription::SettingPatches ).ParseElements( ',', false );
    bool isPlaced = GetPublishedName( description.GetFileName(), outputPath, named, mountedFile, reason );
    for ( size_t p=0; p<patches.size() && isPlaced; ++p )
    {
        CORE::CString patch;
        isPlaced = GetPublishedName( patches[ p ], outputPath, named, patch, reason );
        patchList += ( 0 == p ? CORE::CString::Empty : CORE::CString( "," ) ) + patch;
    }
    if ( !isPlaced )
        return AddError( problems, CPackProjectProblem::CodeOutput, reason, CORE::CString::Empty, variantName );

    const size_t first = m_files.size();
    CORE::CString::StringVector files;
    const GUPPACK::CGupPackFileVolumeOpener volumes( outputPath );
    for ( size_t f=0; f<builtFiles.size(); ++f )
    {
        const CORE::CString path = 0 == f ? outputPath : volumes.GetVolumePath( (UInt32) f - 1 );
        files.push_back( CVfsPaths::NameOf( path ) );
        AddFile( path, CPackPublishFile::KindPack, CVfsPaths::Join( folder, CVfsPaths::NameOf( builtFiles[ f ] ) ), CORE::CString::Empty );
    }
    const CORE::CString descriptionFile = outputPath + "." + CPackBuildMountDescription::FileExtension;
    description.SetFileName( mountedFile );
    if ( !patches.empty() )
        description.GetSettings().SetAttribute( CPackBuildMountDescription::SettingPatches, patchList );
    CORE::CDataNode descriptionNode;
    description.Serialize( descriptionNode );
    AddFile( descriptionFile, CPackPublishFile::KindMount, CORE::CString::Empty, CCanonicalJson::ToJson( descriptionNode ) );

    CPackBuildRecord published( record );
    CPackBuildOutputResult output( record.GetOutput() );
    output.GetFiles() = files;
    output.SetMountDescriptionVfsPath( CVfsPaths::NameOf( descriptionFile ) );
    published.SetOutput( output );
    CORE::CDataNode recordNode( "record", GUCEF_DATATYPE_OBJECT );
    published.Serialize( recordNode );
    AddFile( CPackBuildRun::MakeRecordPath( outputPath ), CPackPublishFile::KindRecord, CORE::CString::Empty, CCanonicalJson::ToJson( recordNode ) );
    for ( size_t f=first; f<m_files.size(); ++f )
    {
        m_files[ f ].SetPackId( packId );
        m_files[ f ].SetVariant( variantName );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishContent::AddProject( const CORE::CString& projectVfsFolder, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    CORE::CString problem;
    bool isValid = m_project.GetLicence().IsValid( problem );
    for ( size_t m=0; m<m_project.GetMounts().size() && isValid; ++m )
        isValid = m_project.GetMounts()[ m ].GetLicence().IsValid( problem );
    if ( !isValid )
        return AddError( problems, CPackProjectProblem::CodeSchema, problem, CORE::CString::Empty, CORE::CString::Empty );
    CPackProject published( m_project );
    for ( size_t m=0; m<published.GetMounts().size(); ++m )
    {
        CPackProjectMount& mount = published.GetMounts()[ m ];
        if ( PACKMOUNTKIND_FOLDER != mount.GetKind() )
            continue;
        CORE::CString reason;
        if ( !CPackPublishLayout::IsFolderName( mount.GetName(), reason ) )
            return AddError( problems, CPackProjectProblem::CodePath, "The mount \"" + mount.GetName() + "\" has no place in a store: " + reason, CORE::CString::Empty, CORE::CString::Empty );
        mount.SetPath( CPackPublishLayout::GetSourceFolder( mount.GetName() ) );
    }
    AddFile( CPackPublishLayout::GetProjectFileName( m_project.GetName() ), CPackPublishFile::KindProject, CORE::CString::Empty, CPackProjectStorage::ToText( published ) );

    const CORE::CString profileFolder = CVfsPaths::Join( projectVfsFolder, CPackPublishLayout::ProfilesFolder );
    CPackBuildFolderContent profiles;
    CORE::CString reason;
    if ( GetVfs().DirExists( profileFolder ) && profiles.Read( profileFolder, CORE::CString::StringVector(), reason ) )
        for ( size_t f=0; f<profiles.GetFiles().size(); ++f )
            AddFile( CVfsPaths::Join( CPackPublishLayout::ProfilesFolder, profiles.GetFiles()[ f ] ), CPackPublishFile::KindProfile, CVfsPaths::Join( profileFolder, profiles.GetFiles()[ f ] ), CORE::CString::Empty );
    return true;
}

/*-------------------------------------------------------------------------*/

const CPackProjectMount*
CPackPublishContent::FindMount( const CORE::CString& mountName ) const
{GUCEF_TRACE;

    for ( size_t m=0; m<m_project.GetMounts().size(); ++m )
        if ( m_project.GetMounts()[ m ].GetName() == mountName )
            return &m_project.GetMounts()[ m ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishContent::IsFolderMount( const CORE::CString& mountName ) const
{GUCEF_TRACE;

    const CPackProjectMount* mount = FindMount( mountName );
    return GUCEF_NULL != mount && PACKMOUNTKIND_FOLDER == mount->GetKind();
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishContent::AddSourceFile( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    for ( CORE::CString::StringMap::const_iterator m = m_mountFolders.begin(); m != m_mountFolders.end(); ++m )
    {
        CORE::CString relative;
        if ( !CVfsPaths::MakeRelative( (*m).second, vfsPath, relative ) || relative.IsNULLOrEmpty() )
            continue;
        AddFile( CVfsPaths::Join( CPackPublishLayout::GetSourceFolder( (*m).first ), relative ), CPackPublishFile::KindSource, vfsPath, CORE::CString::Empty );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPackPublishContent::NoteLicence( CIPackBuildSourceResolver& resolver, const CPackProjectLink& link )
{GUCEF_TRACE;

    // the project speaks for its own files; a file with a licence of its own, or of a source pack, is only spoken for by its mount
    const CPackProjectMount* mount = FindMount( link.GetMount() );
    const bool isFolder = GUCEF_NULL != mount && PACKMOUNTKIND_FOLDER == mount->GetKind();
    const bool isOwn = isFolder && link.GetSourcePack().IsNULLOrEmpty() && link.GetLicence().IsNULLOrEmpty();
    const CORE::CString key = link.GetMount() + ":" + ( isOwn ? CORE::CString::Empty : link.GetSourcePack().IsNULLOrEmpty() ? link.GetAssetPath() : link.GetSourcePack() );
    if ( m_licences.end() != m_licences.find( key ) )
        return;
    CORE::CString& name = m_licences[ key ];
    name = link.GetLicence();
    if ( isFolder )
    {
        const CPackProjectLicence& licence = mount->GetLicence().IsStated() || !isOwn ? mount->GetLicence() : m_project.GetLicence();
        if ( name.IsNULLOrEmpty() )
            name = licence.GetName();
        if ( licence.IsStated() )
        {
            m_restrictions.insert( licence.GetRestrictions().begin(), licence.GetRestrictions().end() );
            return;
        }
    }
    else
    {
        CPackBuildSource source;
        resolver.Resolve( link, source );
        if ( !source.GetLicence().IsNULLOrEmpty() )
            name = source.GetLicence();
        if ( source.IsLicenceKnown() )
        {
            m_restrictions.insert( source.GetRestrictions().begin(), source.GetRestrictions().end() );
            return;
        }
    }
    m_restrictions.insert( CPackProjectLicence::NoRedistribution );
    m_restrictions.insert( CPackProjectLicence::NoMachineLearning );
}

/*-------------------------------------------------------------------------*/

void
CPackPublishContent::DescribeLicences( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CPackProject::WriteTextList( node, "restrictions", CORE::CString::StringVector( m_restrictions.begin(), m_restrictions.end() ) );
    CORE::CDataNode* sources = node.AddChild( "sources", GUCEF_DATATYPE_ARRAY );
    for ( CORE::CString::StringMap::const_iterator l = m_licences.begin(); l != m_licences.end(); ++l )
    {
        CORE::CDataNode* source = sources->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        source->SetAttribute( "source", (*l).first );
        CPackProject::WriteText( *source, "licence", (*l).second );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishContent::AddLink( CIPackBuildSourceResolver& resolver, const CORE::CString& itemId, const CPackProjectLink& link, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( !IsFolderMount( link.GetMount() ) )
        return true;    // the store has it
    CPackBuildSource source;
    resolver.Resolve( link, source );
    if ( PACKSOURCEAVAILABILITY_CHANGED == source.GetAvailability() )
        return AddError( problems, CPackProjectProblem::CodeItemChanged, source.GetReason() + ": accept the change and build again", itemId, CORE::CString::Empty );
    if ( source.GetOriginalVfsPath().IsNULLOrEmpty() )
        return AddError( problems, CPackProjectProblem::CodeItemUnavailable, source.GetReason(), itemId, CORE::CString::Empty );

    // the folder of the mount is what is before the path that the link has in it
    const CORE::CString original = CVfsPaths::Normalize( source.GetOriginalVfsPath() );
    const CORE::CString inMount = link.GetSourcePack().IsNULLOrEmpty() ? CVfsPaths::Normalize( link.GetAssetPath() ) :
                                  CVfsPaths::Join( CVfsPaths::Join( OriginalArea, link.GetSourcePack() ), link.GetAssetPath() );
    if ( !original.EndsWith( "/" + inMount ) )
        return AddError( problems, CPackProjectProblem::CodePath, "The file \"" + link.GetAssetPath() + "\" is not where the mount \"" + link.GetMount() + "\" has it", itemId, CORE::CString::Empty );
    m_mountFolders[ link.GetMount() ] = original.CutChars( inMount.Length() + 1, false );

    if ( link.IsFolder() && link.GetPickedMount().IsNULLOrEmpty() )
    {
        CPackBuildFolderContent content;
        CORE::CString reason;
        if ( !content.Read( original, link.GetWithout(), reason ) )
            return AddError( problems, CPackProjectProblem::CodeItemUnavailable, reason, itemId, CORE::CString::Empty );
        for ( size_t f=0; f<content.GetFiles().size(); ++f )
            AddSourceFile( CVfsPaths::Join( original, content.GetFiles()[ f ] ) );
        return true;
    }
    AddSourceFile( original );
    if ( !link.GetSourcePack().IsNULLOrEmpty() && PACKASSETSTAGE_ORIGINAL != link.GetPickedStage() )
        AddWarning( problems, CPackProjectProblem::CodeItemUnavailable, "The item uses a file that was made from \"" + link.GetAssetPath() + "\" in a local copy of a source pack: the original is published, not what was made from it", itemId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishContent::AddSources( CIPackBuildSourceResolver& resolver, const CPackBuildPlan& plan, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    bool isWhole = true;
    CORE::CString::StringSet folderItems;
    for ( size_t i=0; i<m_project.GetItems().size(); ++i )
    {
        const CPackProjectItem& item = m_project.GetItems()[ i ];
        if ( !item.GetLink().IsLinked() )
            continue;
        if ( IsFolderMount( item.GetLink().GetMount() ) )
            folderItems.insert( item.GetId() );
        NoteLicence( resolver, item.GetLink() );
        isWhole = AddLink( resolver, item.GetId(), item.GetLink(), problems ) && isWhole;
        CPackProjectLink picked;
        if ( item.GetLink().GetPickedLink( picked ) )
        {
            NoteLicence( resolver, picked );
            isWhole = AddLink( resolver, item.GetId(), picked, problems ) && isWhole;
        }
    }

    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
    {
        const CPackBuildStep& step = plan.GetSteps()[ s ];
        for ( size_t f=0; f<step.GetInputFiles().size(); ++f )
            AddSourceFile( CVfsPaths::Normalize( step.GetInputFiles()[ f ] ) );
        if ( CPackBuildStep::OperationConvert != step.GetOperation() || folderItems.end() == folderItems.find( step.GetItemId() ) )
            continue;
        const CORE::CDataNode* dependencies = step.GetKeyParts().FindChild( "dependencies" );
        if ( GUCEF_NULL == dependencies )
        {
            AddWarning( problems, CPackProjectProblem::CodeItemUnavailable, "The files that the conversion reads beside the source are not known: build the pack once more before it is published, or they are missing from the published sources", step.GetItemId() );
            continue;
        }
        for ( CORE::CDataNode::TAttributeMap::const_iterator d = dependencies->AttributeBegin(); d != dependencies->AttributeEnd(); ++d )
            if ( !AddSourceFile( CVfsPaths::Normalize( (*d).first ) ) )
                AddWarning( problems, CPackProjectProblem::CodeItemUnavailable, "The conversion reads \"" + CVfsPaths::NameOf( (*d).first ) + "\" from outside of the folders of the project: it is not published", step.GetItemId() );
    }
    return isWhole;
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishContent::Check( TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    bool isWhole = true;
    CORE::CString::StringMap keys;
    for ( size_t f=0; f<m_files.size(); ++f )
    {
        CORE::CString reason;
        if ( !CPackProjectPathRules::IsValid( m_files[ f ].GetPath(), reason ) )
            isWhole = AddError( problems, CPackProjectProblem::CodePath, reason, CORE::CString::Empty, m_files[ f ].GetVariant() );
        CORE::CString& known = keys[ CPackProjectPathRules::MakeCaseKey( m_files[ f ].GetPath() ) ];
        if ( !known.IsNULLOrEmpty() )
            isWhole = AddError( problems, CPackProjectProblem::CodePathCase, "The paths \"" + known + "\" and \"" + m_files[ f ].GetPath() + "\" differ in letter case only", CORE::CString::Empty, m_files[ f ].GetVariant() );
        known = m_files[ f ].GetPath();
    }
    for ( CORE::CString::StringMap::const_iterator n = m_needed.begin(); n != m_needed.end(); ++n )
        if ( m_paths.end() == m_paths.find( (*n).first ) )
            isWhole = AddError( problems, CPackProjectProblem::CodeOutput, (*n).second + " needs \"" + (*n).first + "\": publish the pack it lies over together with it", CORE::CString::Empty, CORE::CString::Empty );
    return isWhole;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
