/*
 *  AssetConverterLib: changes of a pack project in memory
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTEDITOR_H
#define ASSETCONVERTERLIB_CPACKPROJECTEDITOR_H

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
class CPackProject;
class CPackProjectItem;
class CPackProjectLink;

/*-------------------------------------------------------------------------*/

/**
 *  Carries out the single changes of the operations "packproject_edit", "packproject_items_edit" and
 *  "packproject_saved" on a project in memory, for the operations and for an editor with a project open. A change that
 *  fails leaves the project as it was.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectEditor
{
    public:

    static const UInt32 MaxDescribedChanges = 500;

    /** Neither is owned. Without a resolver nothing can be linked, saved for later or accepted */
    CPackProjectEditor( CPackProject& project, CIPackBuildSourceResolver* resolver );

    ~CPackProjectEditor();

    /**
     *  "set" or "remove" of the settings, a mount, target, variant, pack, index or diagram. "value" has the members to set:
     *  objects merge by member, lists and single values replace, null removes. Another id in it renames the entry and
     *  everything that names it
     */
    bool Edit( const CORE::CDataNode& operation, TPackProjectProblemVector& problems );

    /** "add", "change", "remove", "link", "unlink", "accept", "pin" or "unpin" of an item */
    bool EditItem( const CORE::CDataNode& operation, TPackProjectProblemVector& problems );

    /** "add" or "remove" of a link that is saved for later */
    bool EditSaved( const CORE::CDataNode& arguments, TPackProjectProblemVector& problems );

    /** Traces a file; refused when its kind is not the one of 'itemType', of which empty is any */
    bool Trace( const CORE::CString& mount, const CORE::CString& path, bool exactFile, const CORE::CString& itemType, CPackProjectLink& link, CORE::CString& reason );

    /** The link that an operation asks for: Trace(), with the files left out of a folder and the original of what was made outside of the project */
    bool TraceOperation( const CORE::CDataNode& operation, const CORE::CString& itemType, CPackProjectLink& link, CORE::CString& reason );

    /** Gives the project a title id and each output a pack id where there is none; false without random numbers */
    static bool CompleteIds( CPackProject& project );

    /** 32 random hexadecimal digits */
    static bool MakeId( CORE::CString& id );

    /** Lays the members of a document over another: objects merge by member, null removes, all others replace */
    static void MergePatch( CORE::CDataNode& document, const CORE::CDataNode& patch );

    /**
     *  What differs, as an array of { "kind", "id", "change", "members" } with "change" one of "added", "changed" and "removed"; at
     *  most MaxDescribedChanges, then one entry "more" with the count. 'itemIds' gets every item that was added or whose link or
     *  placements changed; 'structureChanged' tells whether targets, packs or indexes did
     */
    static void DescribeChanges( const CPackProject& before, const CPackProject& after, CORE::CDataNode& changes, CORE::CString::StringVector& itemIds, bool& structureChanged );

    /** The errors that make a project unusable and that 'before' does not have: ids, names and paths */
    static bool HasNewFaults( const CPackProject& before, const CPackProject& after, TPackProjectProblemVector& faults );

    private:

    CPackProjectEditor( const CPackProjectEditor& src );              /**< not implemented */
    CPackProjectEditor& operator=( const CPackProjectEditor& src );   /**< not implemented */

    bool Set( CPackProject& project, const CORE::CString& kind, const CORE::CString& id, const CORE::CString& parent, const CORE::CDataNode& value, CORE::CString& reason );

    bool Remove( CPackProject& project, const CORE::CString& kind, const CORE::CString& id, const CORE::CString& parent, CORE::CString& reason );

    bool ChangeItem( CPackProject& project, const CORE::CString& action, const CORE::CDataNode& operation, CORE::CString& itemId, CORE::CString& reason );

    CPackProject* m_project;
    CIPackBuildSourceResolver* m_resolver;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTEDITOR_H ? */
