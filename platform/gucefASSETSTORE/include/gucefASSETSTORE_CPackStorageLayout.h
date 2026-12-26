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

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
  *  Where the files of a pack are on disk, the one place that knows. Inside a storage
 *  location the pack has three areas, each with the folder of the pack below it:
 *
 *    <location>/original/<pack folder>/...          the files of the pack as ingested
 *    <location>/intermediate/<pack folder>/...      the converter's intermediate files, its report, licence record and manifest
 *                                                   and the pack index
 *    <location>/gucef-ogre3d/<pack folder>/...      the cooked runtime files at the path of their asset in the pack (a folder per
 *                                                   cook profile when there are several); they name each other by their path
 *                                                   below "<location>/gucef-ogre3d", the root of their resource group. Packs
 *                                                   cooked before have "<profile>/<pack id>/..." (CPrimaryAssetStore::FindEarlierCookedLayout())
 *    <location>/staging/<job>/...                   not part of a pack: work in progress of the ingests and downloads
 *    <location>/generations/<pack folder>/previous  the previous generation of the regenerated intermediate and cooked outputs of
 *                                                   the pack, kept for a rollback (CAssetPackGenerations)
 *    <location>/revisions/<pack folder>/...         the history of the adjusted revisions of the assets of the pack (CAssetRevisionStore)
 *    <location>/projects/<project>/...              not part of a pack: a published pack project with its finished packs in
 *                                                   "packages/<target>", its project file and its sources (CPackPublishLayout of
 *                                                   AssetConverterLib); what a publication replaced is in
 *                                                   <location>/generations/projects/<project>/previous
 *
 *  The cooked area is the area of a target of the target table (CAssetTargetTable): "gucef-ogre3d" is the area of the default
 *  target "ogre"; another enabled target has an area of its own with the same structure ("gucef-ogrenext").
 *
 *  The pack folder has two parts, "<site folder>/<pack name>": the folder of the web site the pack came from ("fab.com", the
 *  site name of the store provider, "disk" for packs from a disk) and then the folder of the pack, so the packs of two stores
 *  never meet and the origin of a pack shows on the disk ("original/fab.com/Asian Rice Terrace").
 *
 *  The pack name is the name of the pack's source (the file or folder name including its extension) made safe for
 *  every file system, computed once when the pack is placed and kept in the root path of the pack record: after that
 *  it is never derived from the name again, so nothing moves when a source is renamed. A name that another pack of
 *  the location has already gets ' [<short id>]' appended; the first pack keeps the clean name.
 *
 *  The paths in the rows of the catalogue are logical: they start with the name of the area ("original/...",
 *  "intermediate/...", "gucef-ogre3d/...") and Resolve() turns them into VFS paths. The root path of a pack
 *  of the earlier layout (version 1) is a folder of the location that holds "original/" and "converted/<profile>/";
 *  its paths resolve below that folder. The root path of a pack of version 2 is "layout2:<pack folder>". Everything
 *  that needs a path of a pack asks this class.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CPackStorageLayout
{
    public:

    static const UInt32 LayoutFolders = 1;              /**< version 1: packs/<store>/<seller>/<title> [<id>]/original and converted */
    static const UInt32 LayoutAreas = 2;                /**< version 2: the three areas of the location */
    static const UInt32 MaxFolderNameBytes = 120;
    static const UInt32 MaxSiteFolderNameBytes = 60;
    static const UInt32 PackFolderParts = 2;            /**< the pack folder is "<site folder>/<pack name>": two parts below an area */

    static const CORE::CString OriginalArea;            /**< "original" */
    static const CORE::CString IntermediateArea;        /**< "intermediate" */
    static const CORE::CString CookedArea;              /**< "gucef-ogre3d": the area of the default target (CAssetTargetTable::DefaultTargetId) */
    static const CORE::CString StagingArea;             /**< "staging" */
    static const CORE::CString GenerationsArea;         /**< "generations": the previous generation of the regenerated outputs of a pack (CAssetPackGenerations), not one of the three areas */
    static const CORE::CString RevisionsArea;           /**< "revisions": the revision store of the packs (CAssetRevisionStore), not one of the areas of the files of a pack */
    static const CORE::CString ProjectsArea;            /**< "projects": the published pack projects, each in a folder of its own; not one of the areas of the files of a pack */
    static const CORE::CString ProjectLicenceFileName;  /**< "licence.json": in the folder of a published project, its owner, its sources with their licences, and all that those restrict */
    static const CORE::CString RootPathMarker;          /**< "layout2:" */
    static const CORE::CString RigEditSuffix;           /**< ".rigedit.json": the rig edit document of an asset, an authored input of the intermediate area */
    static const CORE::CString RigTemplatesFileName;    /**< "rig-templates.json": the rig templates and clip candidates of the clip harvest, in the intermediate area of the default location beside the pack folders */
    static const CORE::CString RigTemplateDecisionsFileName; /**< "rig-templates.decisions.json": the decisions on the clip candidates (accepted, rejected, tags), beside the rig templates */
    static const CORE::CString LibraryClipsFolderName;  /**< "clips": the folder of the clips of the library (accepted candidates), "clips/<profile>/<tag path>/<name>.gucanim", in the intermediate area of the default location */

    // naming of the pack folder

    /** The folder name for the name of a source: unsafe characters replaced, no leading or trailing dots or blanks, no device names of Windows, at most MaxFolderNameBytes with the extension kept; never empty */
    static CORE::CString MakePackFolderName( const CORE::CString& sourceName );

    /** The first eight hexadecimal digits of the id, all of the id when it has fewer */
    static CORE::CString MakeShortId( const CORE::CString& packId );

    /**
     *  The folder for a pack: the clean name when 'takenLowercase' (the folders of the other packs of the location, in
     *  lower case: the shares are not case sensitive everywhere) does not hold it, else 'name [short id]', else
     *  'name [id]'. The same inputs give the same answer.
     */
    static CORE::CString ChoosePackFolderName( const CORE::CString& cleanName, const CORE::CString& packId, const CORE::CString::StringSet& takenLowercase );

    /** The folder of the site of a store: the site name (CIAssetStoreProvider::GetSiteName()) in lower case made safe for every file system; "unknown" when there is none */
    static CORE::CString MakeSiteFolderName( const CORE::CString& siteName );

    /** The pack folder for the folder of a site and the folder name of a pack: "<site folder>/<pack name>" */
    static CORE::CString MakePackFolder( const CORE::CString& siteFolder, const CORE::CString& packName );

    /**
     *  Splits a path relative to the root of a location ("original/fab.com/My Pack/a/b.fbx") into the area, the pack folder
     *  ("fab.com/My Pack") and what is below it ("a/b.fbx"). False when the path does not start with an area name followed by the
     *  parts of a pack folder; 'rest' is empty when the path ends at the pack folder.
     */
    static bool SplitAreaPath( const CORE::CString& relativePath, CORE::CString& area, CORE::CString& packFolder, CORE::CString& rest );

    /**
     *  The archive files a path below the original folder of a pack passes through, the outermost first ("Species/Critter.zip/inner.zip/a.fbx"
     *  gives "Species/Critter.zip" and "Species/Critter.zip/inner.zip"). A part is an archive file when an archive type of the VFS claims
     *  its name; the last part is the asset itself and never counts, and the parts from the first wildcard on are not looked at. Empty for
     *  a path that is not below an archive file.
     *
     *  The asset path of a member keeps the twin folder of its archive files: it is the name of the asset in the pack, so the intermediate
     *  and the cooked files of a member are named by it below the intermediate and the cooked folder of the pack, and so is the entry
     *  "<intermediate>/.cache/<asset path>.cache.json" that holds the digest of the member bytes the output was made from.
     */
    static void GetArchiveFilesOfAssetPath( const CORE::CString& assetPath, CORE::CString::StringVector& archiveFiles );

    /**
     *  Whether a file of the intermediate area is an authored input: a file people write there by hand or through the tools
     *  (the rig edit document of an asset, "<asset path without extension>.rigedit.json", and the other kinds of the adjustment
     *  kind table that are authored inputs), not one a conversion makes. Authored inputs are carried into the new intermediate
     *  of a regeneration and never deleted by a conversion.
     */
    static bool IsAuthoredInput( const CORE::CString& path );

    /** The area of an enabled target of the target table ("ogre": "gucef-ogre3d"); empty for an unknown or disabled target */
    static CORE::CString GetTargetArea( const CORE::CString& targetId );

    /** The area of the default target: CookedArea */
    static CORE::CString GetDefaultTargetArea( void );

    /** The areas of the enabled targets */
    static void GetTargetAreas( CORE::CString::StringVector& areas );

    /** Whether the name is the id or the area of an enabled target, not case sensitive */
    static bool IsEnabledTarget( const CORE::CString& name );

    /** The ids of the enabled targets, the default target first */
    static void GetEnabledTargetIds( CORE::CString::StringVector& targetIds );

    /**
     *  The ids of the enabled targets that have a cooked area in this layout, the default target first. Version 2: every
     *  enabled target. Version 1 has an area for the default target only: the other enabled targets are added to 'skipped'
     *  (when given), for the caller to log
     */
    void GetCookedTargetIds( CORE::CString::StringVector& targetIds, CORE::CString::StringVector* skipped = GUCEF_NULL ) const;

    /** The root path to store in the pack record for a folder of version 2 */
    static CORE::CString MakeRootPath( const CORE::CString& packFolder );

    // the layout of a stored pack

    CPackStorageLayout( void );

    /** From the root path of a pack record: "layout2:<folder>" is version 2, anything else version 1 */
    explicit CPackStorageLayout( const CORE::CString& storedRootPath );

    UInt32 GetVersion( void ) const;
    bool IsAreaLayout( void ) const;

    /** The pack folder of version 2, "<site folder>/<pack name>"; empty for version 1 */
    const CORE::CString& GetPackFolder( void ) const;

    /** The first part of the pack folder: the folder of the site the pack came from ("fab.com"); empty for version 1 */
    CORE::CString GetSiteFolder( void ) const;

    /** The last part of the pack folder: the folder name of the pack itself; empty for version 1 */
    CORE::CString GetPackName( void ) const;

    /** The root path as it is stored in the pack record */
    CORE::CString GetStoredRootPath( void ) const;

    /** Version 1: the folder of the pack in the location; version 2: empty */
    const CORE::CString& GetLegacyRoot( void ) const;

    /** The VFS path of a logical path of the catalogue ("original/a/b.fbx") in the location */
    CORE::CString Resolve( const CORE::CString& locationRoot, const CORE::CString& logicalPath ) const;

    /** The VFS folders (for the cook profile; version 1 has one folder for the intermediate and the cooked files) */
    CORE::CString GetOriginalFolder( const CORE::CString& locationRoot ) const;
    CORE::CString GetIntermediateFolder( const CORE::CString& locationRoot, const CORE::CString& profile ) const;
    CORE::CString GetCookedFolder( const CORE::CString& locationRoot, const CORE::CString& profile ) const;

    /** The cooked folder of the target; the default target as GetCookedFolder(); empty for another target in version 1 or a target that is not enabled */
    CORE::CString GetCookedFolder( const CORE::CString& locationRoot, const CORE::CString& profile, const CORE::CString& targetId ) const;

    /** Version 2: the VFS folder "<location>/generations/<pack folder>" that holds the previous generation of the regenerated outputs; version 1: empty */
    CORE::CString GetGenerationsFolder( const CORE::CString& locationRoot ) const;

    /** Version 2: the VFS folder "<location>/revisions/<pack folder>" of the revision store of the pack; version 1: empty */
    CORE::CString GetRevisionsFolder( const CORE::CString& locationRoot ) const;

    /** The logical path of the same folders: what 'Resolve' takes ("original", "intermediate", "converted/desktop") */
    CORE::CString GetOriginalPrefix( void ) const;
    CORE::CString GetIntermediatePrefix( const CORE::CString& profile ) const;
    CORE::CString GetCookedPrefix( const CORE::CString& profile ) const;

    /** The logical path of the cooked folder of the target; empty for another target than the default in version 1 or a target that is not enabled */
    CORE::CString GetCookedPrefix( const CORE::CString& profile, const CORE::CString& targetId ) const;

    /** The folder to show for the pack: the folder of the pack in layout 1, the original folder of the pack in layout 2 */
    CORE::CString GetBrowseFolder( const CORE::CString& locationRoot ) const;

    /** The VFS paths of the documents of the clip harvest and of the folder of the library clips in a location: below its intermediate area */
    static CORE::CString GetRigTemplatesPath( const CORE::CString& locationRoot );
    static CORE::CString GetRigTemplateDecisionsPath( const CORE::CString& locationRoot );
    static CORE::CString GetLibraryClipsFolder( const CORE::CString& locationRoot );

    /** The VFS path of the pack index document of the pack */
    CORE::CString GetPackIndexPath( const CORE::CString& locationRoot, const CORE::CString& profile ) const;

    /** Every folder that only this pack owns, for removing it; empty when the pack is not inside a folder of the store */
    void GetOwnedFolders( const CORE::CString& locationRoot, CORE::CString::StringVector& folders ) const;

    /** Whether the name is one of the areas of the files of a pack: the original, the intermediate and the area of an enabled target */
    static bool IsAreaName( const CORE::CString& name );

    /**
     *  The place of a file that a cache entry of the converter records, for an entry that was written where the VFS had
     *  other names for the places (a staging folder that was put in place afterwards, a conversion into a mount of its
     *  own). 'areaFolder' is the folder of the pack in the area as it is now, 'areaName' the area ("intermediate",
     *  "gucef-ogre3d"), 'profile' the cook profile of a cooked file (empty for an intermediate file). A path that cannot
     *  be placed in the folder is answered as it is: the caller checks where it lies before it uses it
     */
    static CORE::CString RelocateRecordedPath( const CORE::CString& recorded, const CORE::CString& areaFolder, const CORE::CString& areaName, const CORE::CString& profile );

    /** The VFS paths joined with one '/', both normalised */
    static CORE::CString Join( const CORE::CString& left, const CORE::CString& right );

    private:

    UInt32 m_version;
    CORE::CString m_packFolder;
    CORE::CString m_legacyRoot;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */
