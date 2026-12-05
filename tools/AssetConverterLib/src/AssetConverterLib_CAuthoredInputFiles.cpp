/*
 *  AssetConverterLib: the authored input files of the intermediate of a pack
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

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#include "AssetConverterLib_CAuthoredClips.h"
#define ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDCLIPS_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H
#include "AssetConverterLib_CAuthoredReplacements.h"
#define ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H ? */

#ifndef ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H
#include "AssetConverterLib_CImportSettingsBuilder.h"
#define ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H
#endif /* ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H ? */

#include "AssetConverterLib_CAuthoredInputFiles.h"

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

const CORE::CString CAuthoredInputFiles::StemToken = "{stem}";
const CORE::CString CAuthoredInputFiles::NameToken = "{name}";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The text with the characters that have a meaning in a glob pattern escaped */
CORE::CString
EscapeGlob( const CORE::CString& text )
{
    CORE::CString escaped;
    const char* chars = text.C_String();
    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i<bytes; ++i )
    {
        const char c = chars[ i ];
        if ( '*' == c || '?' == c || '[' == c || ']' == c || '{' == c || '}' == c || '\\' == c )
            escaped += '\\';
        escaped += c;
    }
    return escaped;
}

/** The glob of a template: the literal parts escaped, "{stem}" as 'stem' (a wildcard when empty), "{name}" as a wildcard */
CORE::CString
TemplateToGlob( const CORE::CString& tmpl, const CORE::CString& stem )
{
    const CORE::CString stemPart = stem.IsNULLOrEmpty() ? CORE::CString( "*" ) : EscapeGlob( stem );
    CORE::CString glob;
    CORE::CString rest = tmpl;
    while ( !rest.IsNULLOrEmpty() )
    {
        const Int32 stemAt = rest.HasSubstr( CAuthoredInputFiles::StemToken, true );
        const Int32 nameAt = rest.HasSubstr( CAuthoredInputFiles::NameToken, true );
        Int32 at = stemAt;
        bool isStem = true;
        if ( at < 0 || ( nameAt >= 0 && nameAt < at ) )
        {
            at = nameAt;
            isStem = false;
        }
        if ( at < 0 )
        {
            glob += EscapeGlob( rest );
            break;
        }
        glob += EscapeGlob( rest.SubstrToIndex( (UInt32) at, true ) );
        glob += isStem ? stemPart : CORE::CString( "*" );
        rest = rest.CutChars( (UInt32) at + CAuthoredInputFiles::StemToken.Length(), true );
    }
    return glob;
}

/** The number of '/' in the text */
UInt32
CountSlashes( const CORE::CString& text )
{
    UInt32 count = 0;
    const char* chars = text.C_String();
    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i<bytes; ++i )
        if ( '/' == chars[ i ] )
            ++count;
    return count;
}

/** The last 'parts' parts of the path, '/' separated; empty when it has fewer */
CORE::CString
LastParts( const CORE::CString& path, UInt32 parts )
{
    const char* chars = path.C_String();
    const UInt32 bytes = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
    UInt32 seen = 0;
    for ( UInt32 i=bytes; i>0; --i )
    {
        if ( '/' != chars[ i-1 ] )
            continue;
        if ( ++seen == parts )
            return CORE::CString( chars + i, bytes - i );
    }
    return seen + 1 == parts ? path : CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CAuthoredInputFiles::GetDefaultPlacements( CORE::CString::StringVector& placements )
{GUCEF_TRACE;

    placements.clear();
    placements.push_back( StemToken + ".rigedit.json" );
    placements.push_back( StemToken + ".rigmap.json" );
    const CORE::CString clips = StemToken + CAuthoredClips::FolderSuffix + "/" + NameToken;
    placements.push_back( clips + CAuthoredClips::ClipSuffix );
    placements.push_back( clips + CAuthoredClips::MetaSuffix );
    placements.push_back( StemToken + CAuthoredReplacements::MaterialParamsSuffix );
    const CORE::CString replacements = StemToken + CAuthoredReplacements::FolderSuffix + "/" + NameToken;
    placements.push_back( replacements + ".png" );
    placements.push_back( replacements + ".ktx2" );
    placements.push_back( replacements + CAuthoredReplacements::MeshSuffix );
    placements.push_back( StemToken + CImportSettingsBuilder::AuthoredOverrideSuffix );
}

/*-------------------------------------------------------------------------*/

void
CAuthoredInputFiles::ListOfAsset( const CORE::CString& intermediateDir                ,
                                  const CORE::CString& assetPath                      ,
                                  const CORE::CString::StringVector& placements       ,
                                  CORE::CString::StringVector& vfsPaths               )
{GUCEF_TRACE;

    vfsPaths.clear();
    if ( intermediateDir.IsNULLOrEmpty() || assetPath.IsNULLOrEmpty() )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString normalized = CVfsPaths::Normalize( assetPath );
    const CORE::CString stem = CVfsPaths::StemOf( normalized );
    const CORE::CString assetFolder = CVfsPaths::Join( intermediateDir, CVfsPaths::FolderOf( normalized ) );
    CORE::CString::StringSet found;
    for ( size_t p=0; p<placements.size(); ++p )
    {
        const CORE::CString placement = CVfsPaths::Normalize( placements[ p ] );
        const CORE::CString folderTemplate = CVfsPaths::FolderOf( placement );
        const CORE::CString fileTemplate = CVfsPaths::NameOf( placement );
        if ( folderTemplate.HasSubstr( NameToken, true ) >= 0 )
            continue;
        const CORE::CString folder = folderTemplate.IsNULLOrEmpty() ? assetFolder : CVfsPaths::Join( assetFolder, folderTemplate.ReplaceSubstr( StemToken, stem ) );
        if ( fileTemplate.HasSubstr( NameToken, true ) < 0 )
        {
            const CORE::CString path = CVfsPaths::Join( folder, fileTemplate.ReplaceSubstr( StemToken, stem ) );
            if ( vfs.FileExists( path ) )
                found.insert( path );
            continue;
        }
        if ( !vfs.DirExists( folder ) )
            continue;
        const CORE::CString glob = TemplateToGlob( fileTemplate, stem );
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, folder, false, true, CORE::CString::Empty, GUCEF_UINT32MAX );
        for ( size_t f=0; f<files.size(); ++f )
        {
            if ( CORE::CGlobPattern::IsMatch( glob, CVfsPaths::NameOf( files[ f ] ), true ) )
                found.insert( CVfsPaths::Join( folder, CVfsPaths::NameOf( files[ f ] ) ) );
        }
    }
    vfsPaths.assign( found.begin(), found.end() );
}

/*-------------------------------------------------------------------------*/

bool
CAuthoredInputFiles::IsAuthoredInput( const CORE::CString& path, const CORE::CString::StringVector& placements )
{GUCEF_TRACE;

    const CORE::CString normalized = CVfsPaths::Normalize( path );
    for ( size_t p=0; p<placements.size(); ++p )
    {
        const CORE::CString placement = CVfsPaths::Normalize( placements[ p ] );
        const CORE::CString tail = LastParts( normalized, CountSlashes( placement ) + 1 );
        if ( tail.IsNULLOrEmpty() )
            continue;
        if ( CORE::CGlobPattern::IsMatch( TemplateToGlob( placement, CORE::CString::Empty ), tail, true ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAuthoredInputFiles::ListAll( const CORE::CString& intermediateDir                    ,
                              const CORE::CString::StringVector& placements           ,
                              CORE::CString::StringVector& relativePaths              )
{GUCEF_TRACE;

    relativePaths.clear();
    if ( intermediateDir.IsNULLOrEmpty() || placements.empty() )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( intermediateDir ) )
        return;
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, intermediateDir, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    CORE::CString::StringSet found;
    for ( size_t f=0; f<files.size(); ++f )
    {
        CORE::CString relative;
        if ( !CVfsPaths::MakeRelative( intermediateDir, files[ f ], relative ) || relative.IsNULLOrEmpty() )
            continue;
        if ( IsAuthoredInput( relative, placements ) )
            found.insert( relative );
    }
    relativePaths.assign( found.begin(), found.end() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
