/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#include "gucefVFS_CVfsSubArchiveLease.h"
#define GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#endif /* GUCEF_VFS_CVFSSUBARCHIVELEASE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#include "gucefASSETSTORE_CAssetAdjustmentKindTable.h"
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H ? */

#include "gucefASSETSTORE_CPackStorageLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Normalize( const CORE::CString& path )
{
    CORE::CString normalized = path.ReplaceChar( '\\', '/' );
    while ( CAssetStoreSafeNames::ByteLengthOf( normalized ) > 0 && '/' == normalized.C_String()[ 0 ] )
        normalized = normalized.CutChars( 1, true );
    while ( CAssetStoreSafeNames::ByteLengthOf( normalized ) > 0 && '/' == normalized.C_String()[ CAssetStoreSafeNames::ByteLengthOf( normalized )-1 ] )
        normalized = normalized.CutChars( 1, false );
    return normalized;
}

inline bool
IsAlphaNumeric( char c )
{
    return ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' );
}

inline bool
IsLowerHex( char c )
{
    return ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackStorageLayout::OriginalArea = "original";
const CORE::CString CPackStorageLayout::IntermediateArea = "intermediate";
const CORE::CString CPackStorageLayout::CookedArea = "gucef-ogre3d";
const CORE::CString CPackStorageLayout::StagingArea = "staging";
const CORE::CString CPackStorageLayout::GenerationsArea = "generations";
const CORE::CString CPackStorageLayout::RevisionsArea = "revisions";
const CORE::CString CPackStorageLayout::ProjectsArea = "projects";
const CORE::CString CPackStorageLayout::ProjectLicenceFileName = "licence.json";
const CORE::CString CPackStorageLayout::RigEditSuffix = ".rigedit.json";
const CORE::CString CPackStorageLayout::RigTemplatesFileName = "rig-templates.json";
const CORE::CString CPackStorageLayout::RigTemplateDecisionsFileName = "rig-templates.decisions.json";
const CORE::CString CPackStorageLayout::LibraryClipsFolderName = "clips";
const CORE::CString CPackStorageLayout::RootPathMarker = "layout2:";

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::Join( const CORE::CString& left, const CORE::CString& right )
{GUCEF_TRACE;

    const CORE::CString a = Normalize( left );
    const CORE::CString b = Normalize( right );
    if ( a.IsNULLOrEmpty() )
        return b;
    if ( b.IsNULLOrEmpty() )
        return a;
    return a + "/" + b;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::RelocateRecordedPath( const CORE::CString& recorded, const CORE::CString& areaFolder, const CORE::CString& areaName, const CORE::CString& profile )
{GUCEF_TRACE;

    const CORE::CString file = Normalize( recorded );
    const CORE::CString folder = Normalize( areaFolder );
    if ( folder.IsNULLOrEmpty() )
        return file;
    if ( file.Length() > folder.Length() && file.SubstrFromRange( 0, folder.Length() ) == folder && '/' == file[ folder.Length() ] )
        return file;
    // the last parts of the folder ("gucef-ogre3d/<site folder>/<pack name>") say where the area starts in what was recorded
    const CORE::CString::StringVector segments = folder.ParseElements( '/', false );
    const size_t markerParts = 1 + PackFolderParts;
    if ( segments.size() >= markerParts )
    {
        CORE::CString marker = "/";
        for ( size_t i=segments.size() - markerParts; i<segments.size(); ++i )
            marker += segments[ i ] + "/";
        const Int32 at = ( "/" + file ).HasSubstr( marker, true );
        if ( at >= 0 )
            return Join( folder, ( "/" + file ).CutChars( (UInt32) at + marker.Length(), true ) );
    }
    // a conversion into a staging folder that was put in place afterwards ("<staging>/<job>/<area>/..."): what follows the
    // area is the path below the folder of the pack
    const CORE::CString areaMarker = "/" + areaName + "/";
    const Int32 inArea = ( "/" + file ).HasSubstr( areaMarker, false );
    if ( inArea >= 0 && ( "/" + folder ).HasSubstr( areaMarker, true ) >= 0 )
        return Join( folder, ( "/" + file ).CutChars( (UInt32) inArea + areaMarker.Length(), true ) );
    // a conversion that wrote to a mount of its own ("out/<profile>/..."): the folder of the profile is below the folder
    if ( !profile.IsNULLOrEmpty() )
    {
        const CORE::CString profileMarker = "/" + profile + "/";
        const Int32 inProfile = ( "/" + file ).HasSubstr( profileMarker, true );
        if ( inProfile >= 0 )
            return Join( folder, ( "/" + file ).CutChars( (UInt32) inProfile + 1, true ) );
    }
    return file;
}

/*-------------------------------------------------------------------------*/

bool
CPackStorageLayout::IsAreaName( const CORE::CString& name )
{GUCEF_TRACE;

    if ( name == OriginalArea || name == IntermediateArea )
        return true;
    return CAssetStoreGlobal::Instance()->GetTargetTable().IsEnabledTargetArea( name );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetTargetArea( const CORE::CString& targetId )
{GUCEF_TRACE;

    return CAssetStoreGlobal::Instance()->GetTargetTable().GetEnabledArea( targetId );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetDefaultTargetArea( void )
{GUCEF_TRACE;

    return GetTargetArea( CAssetTargetTable::DefaultTargetId );
}

/*-------------------------------------------------------------------------*/

void
CPackStorageLayout::GetTargetAreas( CORE::CString::StringVector& areas )
{GUCEF_TRACE;

    CAssetStoreGlobal::Instance()->GetTargetTable().GetEnabledAreas( areas );
}

/*-------------------------------------------------------------------------*/

bool
CPackStorageLayout::IsEnabledTarget( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString lower = name.Lowercase();
    const CAssetTargetTable::TTargetVector& targets = CAssetStoreGlobal::Instance()->GetTargetTable().GetTargets();
    for ( size_t t=0; t<targets.size(); ++t )
        if ( targets[ t ].enabled && ( targets[ t ].targetId.Lowercase() == lower || targets[ t ].area.Lowercase() == lower ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPackStorageLayout::GetEnabledTargetIds( CORE::CString::StringVector& targetIds )
{GUCEF_TRACE;

    targetIds.clear();
    const CAssetTargetTable::TTargetVector& targets = CAssetStoreGlobal::Instance()->GetTargetTable().GetTargets();
    if ( !GetTargetArea( CAssetTargetTable::DefaultTargetId ).IsNULLOrEmpty() )
        targetIds.push_back( CAssetTargetTable::DefaultTargetId );
    for ( size_t t=0; t<targets.size(); ++t )
        if ( targets[ t ].enabled && targets[ t ].targetId != CAssetTargetTable::DefaultTargetId )
            targetIds.push_back( targets[ t ].targetId );
}

/*-------------------------------------------------------------------------*/

void
CPackStorageLayout::GetCookedTargetIds( CORE::CString::StringVector& targetIds, CORE::CString::StringVector* skipped ) const
{GUCEF_TRACE;

    GetEnabledTargetIds( targetIds );
    if ( GUCEF_NULL != skipped )
        skipped->clear();
    if ( IsAreaLayout() )
        return;
    for ( size_t t=targetIds.size(); t>0; --t )
    {
        if ( targetIds[ t - 1 ] == CAssetTargetTable::DefaultTargetId )
            continue;
        if ( GUCEF_NULL != skipped )
            skipped->insert( skipped->begin(), targetIds[ t - 1 ] );
        targetIds.erase( targetIds.begin() + ( t - 1 ) );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::MakePackFolderName( const CORE::CString& sourceName )
{GUCEF_TRACE;

    // the last part of a path, and no leading dots or blanks
    CORE::CString name = Normalize( sourceName );
    const UInt32 nameLength = CAssetStoreSafeNames::ByteLengthOf( name );
    const char* chars = name.C_String();
    UInt32 start = 0;
    for ( UInt32 i=0; i<nameLength; ++i )
        if ( '/' == chars[ i ] )
            start = i + 1;
    while ( start < nameLength && ( '.' == chars[ start ] || ' ' == chars[ start ] || (unsigned char) chars[ start ] < 0x20 ) )
        ++start;
    UInt32 end = nameLength;

    // an extension is up to 16 letters and digits after the last dot, of a name that has more than the extension
    UInt32 dot = end;
    for ( UInt32 i=end; i>start; --i )
    {
        if ( '.' == chars[ i-1 ] )
        {
            dot = i - 1;
            break;
        }
    }
    CORE::CString extension;
    if ( dot < end && dot > start && end - dot - 1 >= 1 && end - dot - 1 <= 16 )
    {
        bool plain = true;
        for ( UInt32 i=dot+1; i<end; ++i )
            plain = plain && IsAlphaNumeric( chars[ i ] );
        if ( plain )
            extension = CORE::CString( chars + dot, end - dot );
    }
    const UInt32 stemEnd = extension.IsNULLOrEmpty() ? end : dot;
    const CORE::CString stem = start < stemEnd ? CORE::CString( chars + start, stemEnd - start ) : CORE::CString::Empty;

    const UInt32 extensionBytes = CAssetStoreSafeNames::ByteLengthOf( extension );
    const CORE::CString safeStem = CAssetStoreSafeNames::MakeSafePart( stem.IsNULLOrEmpty() ? CORE::CString( "pack" ) : stem, MaxFolderNameBytes - extensionBytes );
    return safeStem + extension;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::MakeShortId( const CORE::CString& packId )
{GUCEF_TRACE;

    const CORE::CString lower = packId.Lowercase();
    const char* chars = lower.C_String();
    const UInt32 length = CAssetStoreSafeNames::ByteLengthOf( lower );
    CORE::CString hex;
    for ( UInt32 i=0; i<length && CAssetStoreSafeNames::ByteLengthOf( hex ) < 8; ++i )
    {
        if ( IsLowerHex( chars[ i ] ) )
            hex += CORE::CString( chars + i, 1 );
    }
    if ( CAssetStoreSafeNames::ByteLengthOf( hex ) < 8 )
        return CAssetStoreSafeNames::MakeSafePart( packId, 40 );
    return hex;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::ChoosePackFolderName( const CORE::CString& cleanName, const CORE::CString& packId, const CORE::CString::StringSet& takenLowercase )
{GUCEF_TRACE;

    if ( takenLowercase.end() == takenLowercase.find( cleanName.Lowercase() ) )
        return cleanName;

    // the id follows the whole name, extension included
    const CORE::CString withShortId = cleanName + " [" + MakeShortId( packId ) + "]";
    if ( takenLowercase.end() == takenLowercase.find( withShortId.Lowercase() ) )
        return withShortId;
    const CORE::CString withId = cleanName + " [" + CAssetStoreSafeNames::MakeSafePart( packId, 60 ) + "]";
    if ( takenLowercase.end() == takenLowercase.find( withId.Lowercase() ) )
        return withId;

    // every form is taken (folders on the disk the catalogue does not know): a number after the short id
    for ( UInt32 n=2; n<10000; ++n )
    {
        const CORE::CString numbered = cleanName + " [" + MakeShortId( packId ) + "-" + CORE::ToString( n ) + "]";
        if ( takenLowercase.end() == takenLowercase.find( numbered.Lowercase() ) )
            return numbered;
    }
    return withId;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::MakeSiteFolderName( const CORE::CString& siteName )
{GUCEF_TRACE;

    // a name of nothing but dots and blanks is no name
    const char* siteChars = siteName.C_String();
    const UInt32 siteLength = CAssetStoreSafeNames::ByteLengthOf( siteName );
    UInt32 named = 0;
    for ( UInt32 i=0; i<siteLength; ++i )
        if ( '.' != siteChars[ i ] && ' ' != siteChars[ i ] )
            ++named;
    if ( 0 == named )
        return "unknown";

    // a host name in lower case: the shares are not case sensitive everywhere
    CORE::CString name = CAssetStoreSafeNames::MakeSafePart( siteName.Lowercase(), MaxSiteFolderNameBytes );
    const UInt32 length = CAssetStoreSafeNames::ByteLengthOf( name );
    const char* chars = name.C_String();
    UInt32 start = 0;
    while ( start < length && ( '.' == chars[ start ] || ' ' == chars[ start ] ) )
        ++start;
    UInt32 end = length;
    while ( end > start && ( '.' == chars[ end-1 ] || ' ' == chars[ end-1 ] ) )
        --end;
    if ( start >= end )
        return "unknown";
    return CORE::CString( chars + start, end - start );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::MakePackFolder( const CORE::CString& siteFolder, const CORE::CString& packName )
{GUCEF_TRACE;

    return Join( siteFolder, packName );
}

/*-------------------------------------------------------------------------*/

bool
CPackStorageLayout::SplitAreaPath( const CORE::CString& relativePath, CORE::CString& area, CORE::CString& packFolder, CORE::CString& rest )
{GUCEF_TRACE;

    area.Clear();
    packFolder.Clear();
    rest.Clear();
    const CORE::CString::StringVector parts = Normalize( relativePath ).ParseElements( '/', false );
    if ( parts.size() < 1 + PackFolderParts || !IsAreaName( parts[ 0 ] ) )
        return false;
    for ( size_t i=1; i<=PackFolderParts; ++i )
    {
        if ( parts[ i ].IsNULLOrEmpty() )
            return false;
    }
    area = parts[ 0 ];
    packFolder = parts[ 1 ];
    for ( size_t i=2; i<=PackFolderParts; ++i )
        packFolder = Join( packFolder, parts[ i ] );
    for ( size_t i=1+PackFolderParts; i<parts.size(); ++i )
        rest = Join( rest, parts[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackStorageLayout::IsAuthoredInput( const CORE::CString& path )
{GUCEF_TRACE;

    return CAssetStoreGlobal::Instance()->GetAdjustmentKindTable().IsAuthoredInput( path );
}

/*-------------------------------------------------------------------------*/

void
CPackStorageLayout::GetArchiveFilesOfAssetPath( const CORE::CString& assetPath, CORE::CString::StringVector& archiveFiles )
{GUCEF_TRACE;

    VFS::CVfsSubArchiveLease::GetArchiveFilesOfPath( assetPath, archiveFiles );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::MakeRootPath( const CORE::CString& packFolder )
{GUCEF_TRACE;

    return RootPathMarker + packFolder;
}

/*-------------------------------------------------------------------------*/

CPackStorageLayout::CPackStorageLayout( void )
    : m_version( LayoutFolders )
    , m_packFolder()
    , m_legacyRoot()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackStorageLayout::CPackStorageLayout( const CORE::CString& storedRootPath )
    : m_version( LayoutFolders )
    , m_packFolder()
    , m_legacyRoot()
{GUCEF_TRACE;

    if ( 0 == storedRootPath.HasSubstr( RootPathMarker, true ) && CAssetStoreSafeNames::ByteLengthOf( storedRootPath ) > CAssetStoreSafeNames::ByteLengthOf( RootPathMarker ) )
    {
        m_version = LayoutAreas;
        m_packFolder = storedRootPath.CutChars( CAssetStoreSafeNames::ByteLengthOf( RootPathMarker ), true );
    }
    else
        m_legacyRoot = Normalize( storedRootPath );
}

/*-------------------------------------------------------------------------*/

UInt32
CPackStorageLayout::GetVersion( void ) const
{GUCEF_TRACE;

    return m_version;
}

/*-------------------------------------------------------------------------*/

bool
CPackStorageLayout::IsAreaLayout( void ) const
{GUCEF_TRACE;

    return LayoutAreas == m_version;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackStorageLayout::GetPackFolder( void ) const
{GUCEF_TRACE;

    return m_packFolder;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetSiteFolder( void ) const
{GUCEF_TRACE;

    const Int32 slash = m_packFolder.HasChar( '/', true );
    return slash > 0 ? m_packFolder.SubstrFromRange( 0, (UInt32) slash ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetPackName( void ) const
{GUCEF_TRACE;

    const Int32 slash = m_packFolder.HasChar( '/', false );
    return slash >= 0 ? m_packFolder.CutChars( (UInt32) slash + 1, true ) : m_packFolder;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackStorageLayout::GetLegacyRoot( void ) const
{GUCEF_TRACE;

    return m_legacyRoot;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetStoredRootPath( void ) const
{GUCEF_TRACE;

    return IsAreaLayout() ? MakeRootPath( m_packFolder ) : m_legacyRoot;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::Resolve( const CORE::CString& locationRoot, const CORE::CString& logicalPath ) const
{GUCEF_TRACE;

    if ( !IsAreaLayout() )
        return Join( Join( locationRoot, m_legacyRoot ), logicalPath );

    // the first part names the area; paths of the earlier layout that were moved along ("converted/...") live in the intermediate area
    const CORE::CString path = Normalize( logicalPath );
    const char* chars = path.C_String();
    const UInt32 length = CAssetStoreSafeNames::ByteLengthOf( path );
    UInt32 slash = length;
    for ( UInt32 i=0; i<length; ++i )
    {
        if ( '/' == chars[ i ] )
        {
            slash = i;
            break;
        }
    }
    const CORE::CString first = CORE::CString( chars, slash );
    const CORE::CString rest = slash < length ? path.CutChars( slash + 1, true ) : CORE::CString::Empty;
    if ( IsAreaName( first ) )
        return Join( Join( Join( locationRoot, first ), m_packFolder ), rest );
    return Join( Join( Join( locationRoot, IntermediateArea ), m_packFolder ), path );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetOriginalFolder( const CORE::CString& locationRoot ) const
{GUCEF_TRACE;

    return Resolve( locationRoot, OriginalArea );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetIntermediateFolder( const CORE::CString& locationRoot, const CORE::CString& profile ) const
{GUCEF_TRACE;

    return Resolve( locationRoot, GetIntermediatePrefix( profile ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetCookedFolder( const CORE::CString& locationRoot, const CORE::CString& profile ) const
{GUCEF_TRACE;

    return Resolve( locationRoot, GetCookedPrefix( profile ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetCookedFolder( const CORE::CString& locationRoot, const CORE::CString& profile, const CORE::CString& targetId ) const
{GUCEF_TRACE;

    const CORE::CString prefix = GetCookedPrefix( profile, targetId );
    return prefix.IsNULLOrEmpty() ? CORE::CString::Empty : Resolve( locationRoot, prefix );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetGenerationsFolder( const CORE::CString& locationRoot ) const
{GUCEF_TRACE;

    if ( !IsAreaLayout() )
        return CORE::CString::Empty;
    return Join( Join( locationRoot, GenerationsArea ), m_packFolder );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetRevisionsFolder( const CORE::CString& locationRoot ) const
{GUCEF_TRACE;

    if ( !IsAreaLayout() )
        return CORE::CString::Empty;
    return Join( Join( locationRoot, RevisionsArea ), m_packFolder );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetOriginalPrefix( void ) const
{GUCEF_TRACE;

    return OriginalArea;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetIntermediatePrefix( const CORE::CString& profile ) const
{GUCEF_TRACE;

    return IsAreaLayout() ? IntermediateArea : Join( "converted", profile );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetCookedPrefix( const CORE::CString& profile ) const
{GUCEF_TRACE;

    return IsAreaLayout() ? GetDefaultTargetArea() : Join( "converted", profile );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetCookedPrefix( const CORE::CString& profile, const CORE::CString& targetId ) const
{GUCEF_TRACE;

    if ( targetId == CAssetTargetTable::DefaultTargetId )
        return GetCookedPrefix( profile );
    return IsAreaLayout() ? GetTargetArea( targetId ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetBrowseFolder( const CORE::CString& locationRoot ) const
{GUCEF_TRACE;

    return IsAreaLayout() ? GetOriginalFolder( locationRoot ) : Join( locationRoot, m_legacyRoot );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetPackIndexPath( const CORE::CString& locationRoot, const CORE::CString& profile ) const
{GUCEF_TRACE;

    return Join( GetIntermediateFolder( locationRoot, profile ), "pack-index.json" );
}

/*-------------------------------------------------------------------------*/

void
CPackStorageLayout::GetOwnedFolders( const CORE::CString& locationRoot, CORE::CString::StringVector& folders ) const
{GUCEF_TRACE;

    folders.clear();
    if ( IsAreaLayout() )
    {
        folders.push_back( Join( Join( locationRoot, OriginalArea ), m_packFolder ) );
        folders.push_back( Join( Join( locationRoot, IntermediateArea ), m_packFolder ) );
        CORE::CString::StringVector targetAreas;
        GetTargetAreas( targetAreas );
        for ( size_t a=0; a<targetAreas.size(); ++a )
            folders.push_back( Join( Join( locationRoot, targetAreas[ a ] ), m_packFolder ) );
        folders.push_back( GetGenerationsFolder( locationRoot ) );
        folders.push_back( GetRevisionsFolder( locationRoot ) );
    }
    else
    if ( 0 == m_legacyRoot.HasSubstr( "packs/", true ) )
        folders.push_back( Join( locationRoot, m_legacyRoot ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetRigTemplatesPath( const CORE::CString& locationRoot )
{GUCEF_TRACE;

    return Join( Join( locationRoot, IntermediateArea ), RigTemplatesFileName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetRigTemplateDecisionsPath( const CORE::CString& locationRoot )
{GUCEF_TRACE;

    return Join( Join( locationRoot, IntermediateArea ), RigTemplateDecisionsFileName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackStorageLayout::GetLibraryClipsFolder( const CORE::CString& locationRoot )
{GUCEF_TRACE;

    return Join( Join( locationRoot, IntermediateArea ), LibraryClipsFolderName );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
