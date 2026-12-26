/*
 *  AssetConverterLib: the references of the index files of a pack project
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTINDEX_H
#include "AssetConverterLib_CPackProjectIndex.h"
#define ASSETCONVERTERLIB_CPACKPROJECTINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildReferenceIndex.h"

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H
#include "AssetConverterLib_CPackBuildReferenceCodecRegistry.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H ? */

/*-------------------------------------------------------------------------//

//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackBuildReferenceIndex::PackSource = "pack:/";

/*-------------------------------------------------------------------------*/

namespace {

/** the codec of drawings knows its references itself; they are relative to the drawing */
const char* const DrawingCodecName = "gupvgfx";

/*-------------------------------------------------------------------------*/

CORE::CString
FolderOfPath( const CORE::CString& path )
{GUCEF_TRACE;

    const char* text = path.C_String();
    size_t length = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
    while ( length > 0 && '/' != text[ length-1 ] )
        --length;
    return CIPackBuildReferenceCodec::ToText( text, length > 0 ? length - 1 : 0 );
}

}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceIndex::CPackBuildReferenceIndex( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceIndex::~CPackBuildReferenceIndex()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceIndex::NormalisePath( const CORE::CString& path, CORE::CString& normalised )
{GUCEF_TRACE;

    const char* text = path.C_String();
    const size_t length = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
    CORE::CString::StringVector pieces;
    size_t start = 0;
    for ( size_t i=0; i<=length; ++i )
    {
        if ( i < length && '/' != text[ i ] && '\\' != text[ i ] )
            continue;
        const CORE::CString piece = CIPackBuildReferenceCodec::ToText( text + start, i - start );
        start = i + 1;
        if ( piece.IsNULLOrEmpty() || piece == "." )
            continue;
        if ( piece != ".." )
            pieces.push_back( piece );
        else if ( pieces.empty() )
            return false;
        else
            pieces.pop_back();
    }

    normalised.Clear();
    for ( size_t i=0; i<pieces.size(); ++i )
    {
        if ( i > 0 )
            normalised += "/";
        normalised += pieces[ i ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceIndex::GetPlaceInPacks( const CORE::CString& sourcePath, CORE::CString& packPath )
{GUCEF_TRACE;

    packPath.Clear();
    if ( !sourcePath.StartsWith( PackSource ) )
        return false;
    packPath = CVfsPaths::Normalize( sourcePath.CutChars( PackSource.Length(), true ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildReferenceIndex::MakeItemSourcePath( const CPackProjectItem& item )
{GUCEF_TRACE;

    if ( item.GetLink().GetMount().IsNULLOrEmpty() || item.GetLink().GetAssetPath().IsNULLOrEmpty() )
        return CORE::CString::Empty;
    CORE::CString path;
    if ( !NormalisePath( item.GetLink().GetSourcePack() + "/" + item.GetLink().GetAssetPath(), path ) )
        return CORE::CString::Empty;
    return item.GetLink().GetMount() + ":/" + path;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceIndex::Resolve( const CPackProjectIndex& index, const CORE::CString& indexSourcePath, const CPackBuildReference& reference,
                                   CPackBuildReferenceForm& form, CORE::CDataNode& parts, CPackProjectIndexRoot& root,
                                   bool& ignored, CORE::CString& sourcePath, CORE::CString& reason )
{GUCEF_TRACE;

    ignored = false;
    sourcePath.Clear();
    root = CPackProjectIndexRoot();
    root.SetSource( "relative" );

    CORE::CString formText;
    if ( index.GetCodec() != DrawingCodecName && reference.GetDeclaration() < index.GetReferences().size() )
        formText = index.GetReferences()[ reference.GetDeclaration() ].GetForm();
    if ( formText.IsNULLOrEmpty() )
        formText = "{path}";
    if ( !form.Parse( formText, reason ) )
        return false;
    if ( !form.Split( reference.GetValue(), parts ) )
    {
        reason = "The value \"" + reference.GetValue() + "\" does not have the declared form";
        return false;
    }

    const bool hasRootName = parts.IsAttribute( "root" );
    const CORE::CString rootName = hasRootName ? parts.GetAttributeValue( "root" ).AsString() : CORE::CString::Empty;
    bool isKnown = false;
    for ( size_t i=0; i<index.GetRoots().size(); ++i )
    {
        if ( index.GetRoots()[ i ].GetName() == rootName )
        {
            root = index.GetRoots()[ i ];
            isKnown = true;
        }
    }
    if ( !isKnown && hasRootName )
    {
        for ( size_t i=0; i<index.GetIgnoreRoots().size(); ++i )
        {
            if ( index.GetIgnoreRoots()[ i ] == rootName )
            {
                ignored = true;
                return true;
            }
        }
        reason = "The root \"" + rootName + "\" is neither declared nor to be passed over";
        return false;
    }

    const bool isRelative = root.GetSource() == "relative";
    const CORE::CString path = parts.GetAttributeValue( "path" ).AsString();
    if ( isRelative && '/' == path.C_String()[ 0 ] )
    {
        reason = "A reference relative to the file cannot start with \"/\"";
        return false;
    }

    const CORE::CString& base = isRelative ? indexSourcePath : root.GetSource();
    const Int32 colon = base.HasChar( ':', true );
    if ( colon < 1 )
    {
        reason = isRelative ? CORE::CString( "The file with the references has no source that they could be relative to" )
                            : "The source \"" + root.GetSource() + "\" of a root is not \"<mount>:/<folder>\"";
        return false;
    }
    const CORE::CString mount = base.SubstrToIndex( (UInt32) colon, true );
    CORE::CString folder = base.CutChars( (UInt32) colon + 1, true, 0 );
    if ( isRelative )
        folder = FolderOfPath( folder );

    // a reference stays below the folder of its root; a relative one below its mount
    CORE::CString joined;
    bool inside = false;
    if ( isRelative )
        inside = NormalisePath( folder + "/" + path, joined );
    else
    {
        CORE::CString below;
        inside = NormalisePath( path, below ) && NormalisePath( folder + "/" + below, joined );
    }
    if ( !inside )
    {
        reason = "The path \"" + path + "\" leaves the folder of its root";
        return false;
    }
    sourcePath = mount + ":/" + joined;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceIndex::Find( const CPackProjectIndex& index, const CORE::CDynamicBuffer& file, const CORE::CString& indexSourcePath,
                                TPackBuildReferenceVector& references, TPackBuildReferenceUseVector& uses, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    references.clear();
    uses.clear();

    TIPackBuildReferenceCodecPtr codec = CAssetConverterGlobal::Instance()->GetPackBuildReferenceCodecRegistry().Find( index.GetCodec() );
    CORE::CString reason;
    if ( codec.IsNULL() )
        reason = "There is no codec \"" + index.GetCodec() + "\" for references";
    else if ( index.GetCodec() != DrawingCodecName && index.GetReferences().empty() )
        reason = "The index " + index.GetId() + " declares no references";
    else
        codec->FindReferences( file, index.GetReferences(), references, reason );

    for ( size_t d=0; reason.IsNULLOrEmpty() && index.GetCodec() != DrawingCodecName && d<index.GetReferences().size(); ++d )
    {
        CPackBuildReferenceForm form;
        if ( !index.GetReferences()[ d ].GetForm().IsNULLOrEmpty() )
            form.Parse( index.GetReferences()[ d ].GetForm(), reason );
    }

    if ( !reason.IsNULLOrEmpty() )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference, reason, index.GetItemId() ) );
        references.clear();
        return false;
    }

    bool ok = true;
    for ( size_t i=0; i<references.size(); ++i )
    {
        CPackBuildReferenceUse use;
        use.SetIndexId( index.GetId() );
        use.SetPlace( references[ i ].GetPlace() );
        use.SetValue( references[ i ].GetValue() );

        CPackBuildReferenceForm form;
        CORE::CDataNode parts;
        CPackProjectIndexRoot root;
        bool isIgnored = use.IsIgnored();
        const bool isResolved = Resolve( index, indexSourcePath, references[ i ], form, parts, root, isIgnored, use.GetSourcePath(), reason );
        use.SetIsIgnored( isIgnored );
        if ( !isResolved )
        {
            CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference, reason, index.GetItemId() );
            problem.SetPlace( use.GetPlace() );
            problem.SetPath( use.GetValue() );
            problems.push_back( problem );
            reason.Clear();
            ok = false;
        }
        uses.push_back( use );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceIndex::Read( const CPackProject& project, const CPackProjectIndex& index, const CORE::CString& indexVfsPath, TPackBuildReferenceUseVector& uses, TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    uses.clear();

    CORE::CDynamicBuffer file;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( file, indexVfsPath, "rb" ) )
    {
        CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference,
                                                                 "The index file cannot be read", index.GetItemId() );
        problem.SetPath( indexVfsPath );
        problems.push_back( problem );
        return false;
    }

    const CPackProjectItem* indexItem = project.FindItem( index.GetItemId() );
    const CORE::CString indexSourcePath = GUCEF_NULL != indexItem ? MakeItemSourcePath( *indexItem ) : CORE::CString::Empty;

    TPackBuildReferenceVector references;
    TPackBuildReferenceUseVector found;
    bool ok = Find( index, file, indexSourcePath, references, found, problems );

    typedef GUCEF::map< CORE::CString, CORE::CString > TItemBySourceMap;
    TItemBySourceMap items;
    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        const CORE::CString sourcePath = MakeItemSourcePath( project.GetItems()[ i ] );
        if ( !sourcePath.IsNULLOrEmpty() && items.find( sourcePath ) == items.end() )
            items[ sourcePath ] = project.GetItems()[ i ].GetId();
    }

    GUCEF::vector< bool > isUsed( index.GetReferences().size(), false );
    for ( size_t i=0; i<found.size(); ++i )
    {
        if ( references[ i ].GetDeclaration() < isUsed.size() )
            isUsed[ references[ i ].GetDeclaration() ] = true;

        // without a path and not passed over: reported already
        CPackBuildReferenceUse use( found[ i ] );
        if ( !use.IsIgnored() && use.GetSourcePath().IsNULLOrEmpty() )
            continue;
        if ( !use.IsIgnored() )
        {
            // what is at a place in the packs is known when they are made: it can come with another file
            CORE::CString packPath;
            TItemBySourceMap::const_iterator item = items.find( use.GetSourcePath() );
            if ( item != items.end() )
                use.SetItemId( (*item).second );
            else
            if ( !GetPlaceInPacks( use.GetSourcePath(), packPath ) )
            {
                CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference,
                                                                         "The reference leads to a file that is no item of the shopping list", index.GetItemId() );
                problem.SetPlace( use.GetPlace() );
                problem.SetPath( use.GetSourcePath() );
                problems.push_back( problem );
                ok = false;
            }
        }
        uses.push_back( use );
    }

    // only a file that could be read says anything about its declarations
    for ( size_t d=0; ( ok || !found.empty() ) && index.GetCodec() != DrawingCodecName && d<isUsed.size(); ++d )
    {
        if ( isUsed[ d ] )
            continue;
        CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeReference,
                                                                 "The selection \"" + index.GetReferences()[ d ].GetSelect() + "\" finds nothing in the index " + index.GetId(), index.GetItemId() );
        problems.push_back( problem );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceIndex::ProposeItems( const CPackProject& project, const TPackBuildReferenceUseVector& uses, const CORE::CString& packId, TPackProjectItemVector& items ) const
{GUCEF_TRACE;

    items.clear();
    if ( GUCEF_NULL == project.FindPack( packId ) )
        return false;

    CORE::CString::StringSet sources;
    for ( size_t i=0; i<project.GetItems().size(); ++i )
        sources.insert( MakeItemSourcePath( project.GetItems()[ i ] ) );
    CORE::CString::StringSet ids;
    for ( size_t i=0; i<project.GetItems().size(); ++i )
        ids.insert( project.GetItems()[ i ].GetId() );

    const CAssetKindRegistry& kinds = CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds();
    for ( size_t u=0; u<uses.size(); ++u )
    {
        const CPackBuildReferenceUse& use = uses[ u ];
        if ( use.IsIgnored() || !use.GetItemId().IsNULLOrEmpty() || use.GetSourcePath().IsNULLOrEmpty() || !sources.insert( use.GetSourcePath() ).second )
            continue;

        const Int32 colon = use.GetSourcePath().HasChar( ':', true );
        if ( colon < 1 )
            continue;
        CORE::CString assetPath;
        if ( GetPlaceInPacks( use.GetSourcePath(), assetPath ) )
            continue;   // a place says nothing of a source
        const CORE::CString mount = use.GetSourcePath().SubstrToIndex( (UInt32) colon, true );
        NormalisePath( use.GetSourcePath().CutChars( (UInt32) colon + 1, true, 0 ), assetPath );

        CPackProjectItem item;
        item.GetLink().SetMount( mount );
        item.GetLink().SetAssetPath( assetPath );
        for ( size_t m=0; m<project.GetMounts().size(); ++m )
        {
            // the first folder below a store is the source pack
            const Int32 slash = assetPath.HasChar( '/', true );
            if ( project.GetMounts()[ m ].GetName() == mount && PACKMOUNTKIND_ASSET_STORE == project.GetMounts()[ m ].GetKind() && slash > 0 )
            {
                item.GetLink().SetSourcePack( assetPath.SubstrToIndex( (UInt32) slash, true ) );
                item.GetLink().SetAssetPath( assetPath.CutChars( (UInt32) slash + 1, true, 0 ) );
            }
        }
        item.GetLink().SetPickedStage( PACKASSETSTAGE_ORIGINAL );
        item.GetLink().SetPickedPath( item.GetLink().GetAssetPath() );

        // in the pack the file stands where the root of its reference puts it
        CPackProjectPlacement placement;
        placement.SetPackId( packId );
        placement.SetFormat( CPackProjectPlacement::FormatAuto );
        placement.SetPath( item.GetLink().GetAssetPath() );
        for ( size_t x=0; x<project.GetIndexes().size(); ++x )
        {
            const CPackProjectIndex& index = project.GetIndexes()[ x ];
            if ( index.GetId() != use.GetIndexId() )
                continue;

            bool isBelowRoot = false;
            for ( size_t r=0; r<index.GetRoots().size() && !isBelowRoot; ++r )
            {
                const CORE::CString& source = index.GetRoots()[ r ].GetSource();
                const Int32 sourceColon = source.HasChar( ':', true );
                CORE::CString folder;
                if ( sourceColon < 1 || source.SubstrToIndex( (UInt32) sourceColon, true ) != mount ||
                     !NormalisePath( source.CutChars( (UInt32) sourceColon + 1, true, 0 ), folder ) )
                    continue;
                if ( !folder.IsNULLOrEmpty() )
                    folder += "/";
                if ( folder.Length() >= assetPath.Length() || assetPath.SubstrToIndex( folder.Length(), true ) != folder )
                    continue;
                NormalisePath( index.GetRoots()[ r ].GetPack() + "/" + assetPath.CutChars( folder.Length(), true, 0 ), placement.GetPath() );
                isBelowRoot = true;
            }

            // a relative reference: as far from the index in the pack as it is in the source
            const CPackProjectItem* indexItem = project.FindItem( index.GetItemId() );
            if ( !isBelowRoot && GUCEF_NULL != indexItem && indexItem->GetLink().GetMount() == mount && !indexItem->GetPlacements().empty() )
            {
                const CORE::CString sourceFolder = FolderOfPath( indexItem->GetLink().GetSourcePack() + "/" + indexItem->GetLink().GetAssetPath() );
                CORE::CString folder;
                NormalisePath( sourceFolder, folder );
                if ( !folder.IsNULLOrEmpty() )
                    folder += "/";
                if ( folder.Length() < assetPath.Length() && assetPath.SubstrToIndex( folder.Length(), true ) == folder )
                    NormalisePath( FolderOfPath( indexItem->GetPlacements()[ 0 ].GetPath() ) + "/" + assetPath.CutChars( folder.Length(), true, 0 ), placement.GetPath() );
            }
        }
        item.GetPlacements().push_back( placement );
        item.SetType( CAssetKindRegistry::GetKindId( kinds.GetKindOfPath( item.GetLink().GetAssetPath() ) ) );

        const CORE::CString baseId = CPackProjectPathRules::MakeItemId( placement.GetPath() );
        item.SetId( baseId );
        for ( UInt32 n=2; !ids.insert( item.GetId() ).second; ++n )
            item.SetId( baseId + "-" + CORE::ToString( n ) );
        items.push_back( item );
    }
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
