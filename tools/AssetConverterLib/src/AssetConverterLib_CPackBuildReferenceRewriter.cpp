/*
 *  AssetConverterLib: writes index files with the paths of a variant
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#include "AssetConverterLib_CPackBuildPathMap.h"
#define ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTINDEX_H
#include "AssetConverterLib_CPackProjectIndex.h"
#define ASSETCONVERTERLIB_CPACKPROJECTINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTINDEX_H ? */

#include "AssetConverterLib_CPackBuildReferenceRewriter.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#include "AssetConverterLib_CPackBuildPathMap.h"
#define ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#include "AssetConverterLib_CPackBuildReferenceIndex.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */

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

namespace {

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
SplitFolders( const CORE::CString& path )
{GUCEF_TRACE;

    return path.ParseElements( '/', false );
}

/*-------------------------------------------------------------------------*/

/** the path from the folder of one file of a pack to another file of it */
CORE::CString
MakeRelativePath( const CORE::CString& fromFile, const CORE::CString& toFile )
{GUCEF_TRACE;

    const CORE::CString::StringVector from = SplitFolders( fromFile );
    const CORE::CString::StringVector to = SplitFolders( toFile );
    size_t common = 0;
    while ( common + 1 < from.size() && common + 1 < to.size() && from[ common ] == to[ common ] )
        ++common;

    CORE::CString path;
    for ( size_t i=common; i + 1 < from.size(); ++i )
        path += "../";
    for ( size_t i=common; i<to.size(); ++i )
    {
        if ( i > common )
            path += "/";
        path += to[ i ];
    }
    return path;
}

/*-------------------------------------------------------------------------*/

/** the values of the "also" declaration of a reference for a file of the pack */
bool
MakeAlsoValues( const CPackProjectIndexReference& declaration, const CPackBuildPathMapEntry& entry, CORE::CDataNode& values, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString extension = CAssetKindRegistry::GetExtensionOfPath( entry.GetPackPath() );
    for ( UInt32 a=0; a<declaration.GetAlso().GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = declaration.GetAlso().GetAttribute( a );
        if ( GUCEF_NULL == attribute )
            continue;
        CORE::CString value = attribute->second.AsString();
        const bool needsSize = value.HasSubstr( "{size}" ) >= 0;
        const bool needsDigest = value.HasSubstr( "{digest}" ) >= 0;
        if ( ( needsSize || needsDigest ) && entry.GetSha256().IsNULLOrEmpty() )
        {
            reason = "The size and digest of " + entry.GetPackPath() + " are not known";
            return false;
        }
        if ( value == "{size}" )
        {
            values.SetAttribute( attribute->first, CORE::CVariant( entry.GetSize() ) );
            continue;
        }
        value = value.ReplaceSubstr( "{extension}", extension );
        value = value.ReplaceSubstr( "{size}", CORE::ToString( entry.GetSize() ) );
        value = value.ReplaceSubstr( "{digest}", entry.GetSha256() );
        values.SetAttribute( attribute->first, CORE::CVariant( value ) );
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceRewriter::CPackBuildReferenceRewriter( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildReferenceRewriter::~CPackBuildReferenceRewriter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceRewriter::Rewrite( const CPackProject& project, const CPackProjectIndex& index, const CORE::CDynamicBuffer& source, const CPackBuildPathMap& pathMap, CORE::CDynamicBuffer& rewritten, TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    const CPackProjectItem* item = project.FindItem( index.GetItemId() );
    if ( GUCEF_NULL == item )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference,
                                                       "The index " + index.GetId() + " names no item of the shopping list", index.GetItemId() ) );
        return false;
    }
    return RewriteFile( index, CPackBuildReferenceIndex::MakeItemSourcePath( *item ), source, pathMap, rewritten, problems );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceRewriter::Describe( const CPackProject& project, const CPackProjectIndex& index, const CORE::CDynamicBuffer& source, const CPackBuildPathMap& pathMap, TPackBuildReferenceUseVector& uses, TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    uses.clear();
    const CPackProjectItem* item = project.FindItem( index.GetItemId() );
    CORE::CDynamicBuffer unused;
    return RewriteFile( index, GUCEF_NULL != item ? CPackBuildReferenceIndex::MakeItemSourcePath( *item ) : CORE::CString::Empty, source, pathMap, unused, problems, &uses );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceRewriter::RewriteDrawing( const CORE::CString& sourcePath, const CORE::CDynamicBuffer& source, const CPackBuildPathMap& pathMap, CORE::CDynamicBuffer& rewritten, TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    CPackProjectIndex drawing;
    drawing.SetCodec( "gupvgfx" );
    bool ambiguous = false;
    const CPackBuildPathMapEntry* self = pathMap.Find( sourcePath, ambiguous );
    if ( GUCEF_NULL != self )
        drawing.SetItemId( self->GetItemId() );
    return RewriteFile( drawing, sourcePath, source, pathMap, rewritten, problems );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceRewriter::RewriteFile( const CPackProjectIndex& index, const CORE::CString& indexSourcePath, const CORE::CDynamicBuffer& source, const CPackBuildPathMap& pathMap, CORE::CDynamicBuffer& rewritten, TPackProjectProblemVector& problems, TPackBuildReferenceUseVector* described ) const
{GUCEF_TRACE;

    TPackBuildReferenceVector references;
    TPackBuildReferenceUseVector uses;
    bool ok = CPackBuildReferenceIndex::Find( index, source, indexSourcePath, references, uses, problems );
    if ( !ok && uses.empty() )
        return false;

    TIPackBuildReferenceCodecPtr codec = CAssetConverterGlobal::Instance()->GetPackBuildReferenceCodecRegistry().Find( index.GetCodec() );
    if ( codec.IsNULL() )
        return false;

    bool ambiguous = false;
    const CPackBuildPathMapEntry* self = pathMap.Find( indexSourcePath, ambiguous );
    if ( GUCEF_NULL != described )
        *described = uses;

    TPackBuildReferenceVector removed;
    TPackBuildReferenceEditVector edits;
    for ( size_t i=0; i<references.size(); ++i )
    {
        const CPackBuildReference& reference = references[ i ];
        const CPackBuildReferenceUse& use = uses[ i ];
        if ( use.IsIgnored() || use.GetSourcePath().IsNULLOrEmpty() )
            continue;
        CORE::CString packPath;
        if ( CPackBuildReferenceIndex::GetPlaceInPacks( use.GetSourcePath(), packPath ) )
        {
            // it names the place already; the plan and the finished pack tell whether something is there
            if ( GUCEF_NULL != described )
                (*described)[ i ].SetNewValue( reference.GetValue() );
            continue;
        }

        CPackBuildReferenceForm form;
        CORE::CDataNode oldParts;
        CPackProjectIndexRoot root;
        bool ignored = false;
        CORE::CString sourcePath;
        CORE::CString reason;
        CPackBuildReferenceIndex::Resolve( index, indexSourcePath, reference, form, oldParts, root, ignored, sourcePath, reason );
        CORE::CString newPath;
        const CPackBuildPathMapEntry* entry = pathMap.Find( use.GetSourcePath(), ambiguous );
        if ( GUCEF_NULL != described && GUCEF_NULL != entry )
            (*described)[ i ].SetItemId( entry->GetItemId() );
        if ( GUCEF_NULL == entry )
            reason = "The reference leads to a file that is no item of the shopping list";
        else if ( ambiguous )
            reason = "The file has several places in the variant and none of them is the primary one";
        else if ( entry->GetPackPath().IsNULLOrEmpty() )
        {
            if ( PACKMISSINGACTION_REMOVE_ENTRY == index.GetOnMissing() && !entry->IsRequired() && reference.GetEntryLength() > 0 )
            {
                removed.push_back( reference );
                continue;
            }
            reason = "The reference leads to a file that the variant leaves out";
        }
        else if ( root.GetSource() == "relative" )
        {
            if ( GUCEF_NULL == self || self->GetPackPath().IsNULLOrEmpty() )
                reason = "The file with the references has no place in the variant that they could be relative to";
            else
                newPath = MakeRelativePath( self->GetPackPath(), entry->GetPackPath() );
        }
        else
        {
            CORE::CString folder;
            CPackBuildReferenceIndex::NormalisePath( root.GetPack(), folder );
            if ( folder.IsNULLOrEmpty() )
                newPath = entry->GetPackPath();
            else
            {
                folder += "/";
                if ( folder.Length() < entry->GetPackPath().Length() && entry->GetPackPath().SubstrToIndex( folder.Length(), true ) == folder )
                    newPath = entry->GetPackPath().CutChars( folder.Length(), true, 0 );
                else
                    reason = "The place " + entry->GetPackPath() + " in the pack lies outside of the folder of the root";
            }
        }

        TPackBuildReferenceEditVector own;
        if ( reason.IsNULLOrEmpty() && GUCEF_NULL != described )
            (*described)[ i ].SetNewValue( reference.GetValue() );
        if ( reason.IsNULLOrEmpty() )
        {
            // a path that already leads to the place stays as it is written
            CORE::CString oldPath = oldParts.GetAttributeValue( "path" ).AsString();
            CORE::CString normalised;
            if ( root.GetSource() != "relative" && CPackBuildReferenceIndex::NormalisePath( oldPath, normalised ) )
                oldPath = normalised;
            else if ( root.GetSource() == "relative" && oldPath.Length() > 2 && oldPath.SubstrToIndex( 2, true ) == "./" )
                oldPath = oldPath.CutChars( 2, true, 0 );

            if ( oldPath != newPath )
            {
                CORE::CDataNode parts( oldParts );
                parts.SetAttribute( "path", CORE::CVariant( newPath ) );
                CPackBuildReferenceEdit edit;
                edit.SetOffset( reference.GetOffset() );
                edit.SetLength( reference.GetLength() );
                CORE::CString value;
                if ( form.Join( parts, value ) )
                {
                    edit.SetText( codec->EncodeValue( value ) );
                    own.push_back( edit );
                }
                else
                    reason = "The new reference cannot be written in the declared form";
                if ( GUCEF_NULL != described )
                    (*described)[ i ].SetNewValue( value );
            }
        }

        if ( reason.IsNULLOrEmpty() && GUCEF_NULL == described && reference.GetDeclaration() < index.GetReferences().size() )
        {
            CORE::CDataNode values;
            if ( MakeAlsoValues( index.GetReferences()[ reference.GetDeclaration() ], *entry, values, reason ) && values.GetAttCount() > 0 )
                codec->MakeAlsoEdits( source, reference, values, own, reason );
        }

        if ( !reason.IsNULLOrEmpty() )
        {
            CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference, reason, index.GetItemId() );
            problem.SetPlace( reference.GetPlace() );
            problem.SetPath( use.GetSourcePath() );
            problems.push_back( problem );
            ok = false;
            continue;
        }
        edits.insert( edits.end(), own.begin(), own.end() );
    }

    if ( !ok || GUCEF_NULL != described )
        return ok;

    CORE::CString reason;
    TPackBuildReferenceEditVector removals;
    if ( !removed.empty() && !codec->MakeRemoveEdits( source, removed, removals, reason ) )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference, reason, index.GetItemId() ) );
        return false;
    }

    // what changes within an entry that goes is not changed
    TPackBuildReferenceEditVector all( removals );
    for ( size_t i=0; i<edits.size(); ++i )
    {
        bool isRemoved = false;
        for ( size_t r=0; r<removals.size(); ++r )
            isRemoved = isRemoved || ( edits[ i ].GetOffset() >= removals[ r ].GetOffset() && edits[ i ].GetOffset() < removals[ r ].GetOffset() + removals[ r ].GetLength() );
        if ( !isRemoved )
            all.push_back( edits[ i ] );
    }

    if ( !ApplyEdits( source, all, rewritten ) )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference,
                                                       "The changes of the references overlap", index.GetItemId() ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildReferenceRewriter::ApplyEdits( const CORE::CDynamicBuffer& source, const TPackBuildReferenceEditVector& edits, CORE::CDynamicBuffer& result )
{GUCEF_TRACE;

    // by offset, edits at one offset in the order in which they were given
    typedef GUCEF::map< std::pair< UInt32, UInt32 >, size_t > TOrderMap;
    TOrderMap order;
    for ( size_t i=0; i<edits.size(); ++i )
    {
        // an insertion at an offset goes before a replacement that starts there
        const std::pair< UInt32, UInt32 > key( edits[ i ].GetOffset(), edits[ i ].GetLength() > 0 ? (UInt32) edits.size() + (UInt32) i : (UInt32) i );
        order[ key ] = i;
    }

    const UInt32 size = source.GetDataSize();
    CORE::CDynamicBuffer built;
    built.SetDataSize( 0 );
    UInt32 pos = 0;
    for ( TOrderMap::const_iterator i = order.begin(); i != order.end(); ++i )
    {
        const CPackBuildReferenceEdit& edit = edits[ (*i).second ];
        if ( edit.GetOffset() < pos || edit.GetOffset() > size || edit.GetLength() > size - edit.GetOffset() )
            return false;
        if ( edit.GetOffset() > pos )
            built.Append( source.GetConstBufferPtr( pos ), edit.GetOffset() - pos );
        if ( edit.GetText().ByteSize() > 1 )
            built.Append( edit.GetText().C_String(), edit.GetText().ByteSize() - 1 );
        pos = edit.GetOffset() + edit.GetLength();
    }
    if ( size > pos )
        built.Append( source.GetConstBufferPtr( pos ), size - pos );
    result = built;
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
