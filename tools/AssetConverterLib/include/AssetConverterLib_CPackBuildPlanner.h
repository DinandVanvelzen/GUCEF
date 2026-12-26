/*
 *  AssetConverterLib: plans the steps of a build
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#define ASSETCONVERTERLIB_CPACKBUILDPLANNER_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H
#include "AssetConverterLib_CPackBuildCacheEntry.h"
#define ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H ? */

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
class CPackBuildSource;
class CPackBuildCache;
class CPackBuildPathMap;
class CPackBuildPlan;
class CPackBuildPlanEntry;
class CPackBuildPlanRequest;
class CPackBuildStep;
class CPackBuildStepContext;
class CPackProject;
class CPackProjectItem;
class CPackProjectPlacement;
class CPackProjectWorkflow;
class CPlatformProfile;

/*-------------------------------------------------------------------------*/

/**
 *  Works back from the wanted format of each placement and variant to what is there: a cooked file of the store when
 *  engine, settings, cooker version and resource path fit, a result in the cache, else a step that makes it. A missing
 *  intermediate becomes a step, a missing original a fetch. Planning changes no file.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildPlanner
{
    public:

    static const UInt32 Version = 1;   /**< raised when the same project gives another workflow */

    CPackBuildPlanner( void );

    ~CPackBuildPlanner();

    /** False when the plan holds errors */
    bool Plan( const CPackBuildPlanRequest& request, CPackBuildPlan& plan );

    /** The workflow of an item as a project stores it; pinned steps of the stored one stay */
    static bool ProjectWorkflow( const CPackBuildPlan& plan, const CORE::CString& itemId, const CPackProjectWorkflow& stored, CPackProjectWorkflow& workflow, TPackProjectProblemVector& problems );

    /** The format for a placement with "auto" resolved */
    static CORE::CString SelectFormat( const CPackProjectItem& item, const CPackProjectPlacement& placement, const CPlatformProfile& profile, TPackProjectProblemVector& problems );

    /** Writes what the plan found into a project: the workflows of the planned items and the digests of the profiles, which a locked plan compares */
    static void UpdateProject( const CPackBuildPlan& plan, CPackProject& project, TPackProjectProblemVector& problems );

    /*
     *  What a plan and the run of it have in common, so that both find the same keys, results and entries
     */

    /** What the executor of a step gets, but for the profile, the folder to write to and the path map. 'item' is that of the step */
    static void MakeContext( const CPackProject& project, const CPackProjectItem* item, CIPackBuildSourceResolver* resolver, const CPackBuildStep& step, const TPackBuildStepOutputMap& outputs, CPackBuildStepContext& context );

    /**
     *  The result of a conversion or a cook that the owner of the source has ready and that fits the step; false with the
     *  reason when it has one that does not fit
     */
    static bool FindInStore( const CPackBuildSource& source, const CPackBuildStep& step, CPackBuildCacheEntry& found, CORE::CString& reason );

    /** Reads the digests and the size of the files that a result names; false when one cannot be read */
    static bool DescribeFiles( CPackBuildCacheEntry& output );

    /** The places that a rewrite step uses, with the size and the digest of the files it takes as inputs */
    static void MakePathMap( const CPackBuildStep& step, const TPackBuildStepOutputMap& outputs, CPackBuildPathMap& pathMap );

    /**
     *  The key of a step and its parts from the results of its inputs; false while an input has no digest. A conversion reads
     *  files that are only known once it ran: the cache remembers them by the key without them, and the key has their
     *  present digests. 'knownDigest' gets the digest of the result of that run when none of them changed, else nothing
     */
    static bool MakeKey( const CPackBuildStepContext& context, const TPackBuildStepOutputMap& outputs, const CPackBuildCache* cache, CPackBuildStep& step, CORE::CString& knownDigest );

    /** The key of a conversion that ran, with the files it read; the key of another step stays */
    static void AddDependencies( const CPackBuildStepResult& result, CPackBuildStep& step );

    /** Has the cache remember the files a conversion read and the digest of its result, for MakeKey() */
    static void RememberConversion( const CPackBuildStep& step, const CPackBuildCacheEntry& output, CPackBuildCache& cache );

    /** What stands for the result of a step in the keys of the steps that take it; empty while it is not known */
    static CORE::CString GetDigest( const CPackBuildCacheEntry& output );

    /** The entries of the files that come with the main file of a cook or a conversion; none for other steps */
    static void MakeCompanionEntries( const CPackBuildStep& step, const CPackBuildCacheEntry& output, const CPackBuildPlanEntry& mainEntry, GUCEF::vector< CPackBuildPlanEntry >& entries );

    /** The name under which the cache keeps the parts of the last key of the step */
    static CORE::CString MakeStepName( const CPackProject& project, const CPackBuildStep& step );

    private:

    CPackBuildPlanner( const CPackBuildPlanner& src );              /**< not implemented */
    CPackBuildPlanner& operator=( const CPackBuildPlanner& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANNER_H ? */
