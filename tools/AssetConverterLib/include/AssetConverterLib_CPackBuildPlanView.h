/*
 *  AssetConverterLib: a build plan as documents for people and tools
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#define ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H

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

class CPackBuildPlan;
class CPackBuildPlanOutput;
class CPackBuildRecord;
class CPackProject;

/*-------------------------------------------------------------------------*/

/** Describes a plan the way it is looked at: the workflow of an item as a graph, an output as a tree of files. Both show what is planned, also for items without a source. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildPlanView
{
    public:

    /**
     *  The members "nodes", "connections" and "diagram" for an item; false when the project does not have it.
     *  A node has "id", "kind" ("source", "step" or "place"), "title", "detail", "state" and "variants"; that of a step also
     *  "op", "settings", "pinned", "reason", "workflowStep" (its id in the stored workflow, which "pin" takes) and sizes; that of a
     *  place "pack", "path", "format" and the number of files that come with it. A connection has "from" and "to".
     *  "diagram" is what the project keeps of the drawing: "nodes" with "x" and "y" per id, and "notes"
     */
    static bool DescribeFlow( const CPackProject& project, const CPackBuildPlan& plan, const CORE::CString& itemId, CORE::CDataNode& document );

    /**
     *  The files of an output in the order of their paths, as an array: "path", "item", "owner", "format", "status", "size" once it is
     *  known, "step", and "gap" for an item that has a place but no file yet. With the record of a finished output each has a
     *  "mark": "same", "changed", "added", "missing", or "unknown" while the step has no key
     */
    static void DescribeTree( const CPackProject& project, const CPackBuildPlan& plan, const CPackBuildPlanOutput& output, const CPackBuildRecord* record, CORE::CDataNode& entries, CORE::CDataNode& marks );

    /** The word for a state of a step that stands in a node: "will run" */
    static CORE::CString GetStateText( const CORE::CString& state );

    private:

    CPackBuildPlanView( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H ? */
