/*
 *  AssetConverterLib_TestApp: Tests of the run of a pack build from the sources to a verified pack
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

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The example project of the library with a model of the test importer and cooker for its cube, in a folder of its own:
 *  copies of the articles, a cache and the outputs, all below "work/<name>". The low variant has its music as FLAC
 */
class CPackBuildRig
{
    public:

    static const GUCEF::CORE::CString LowVariant;      /**< "desktop/legacy" */
    static const GUCEF::CORE::CString HighVariant;     /**< "desktop/modern" */

    GUCEF::CORE::CString folder;
    GUCEF::ASSETCONVERTER::CPackProject project;
    GUCEF::ASSETCONVERTER::CPlatformProfileRegistry profiles;
    GUCEF::ASSETCONVERTER::CPackBuildFolderSourceResolver resolver;
    GUCEF::ASSETCONVERTER::CPackBuildCache cache;
    GUCEF::ASSETCONVERTER::CPackBuildPlan plan;
    GUCEF::ASSETCONVERTER::TPackBuildRecordVector records;
    GUCEF::ASSETCONVERTER::TPackProjectProblemVector problems;   /**< of the last run */
    GUCEF::ASSETCONVERTER::CIPackBuildKeySource* keys;
    GUCEF::ASSETCONVERTER::CIPackBuildObserver* observer;
    GUCEF::CORE::CString::StringVector items;        /**< the items to plan, empty for all */
    bool locked;
    bool release;
    GUCEF::UInt32 maxThreads;

    CPackBuildRig( void );

    ~CPackBuildRig();

    bool SetUp( const GUCEF::CORE::CString& name );

    GUCEF::ASSETCONVERTER::CPackProjectItem* FindItem( const GUCEF::CORE::CString& id );

    /** Adds an item with a file of the articles and one place, of any type */
    GUCEF::ASSETCONVERTER::CPackProjectItem* AddItem( const GUCEF::CORE::CString& id, const GUCEF::CORE::CString& type, const GUCEF::CORE::CString& article, const GUCEF::CORE::CString& packPath, const GUCEF::CORE::CString& format );

    bool Plan( const GUCEF::CORE::CString& variant = GUCEF::CORE::CString::Empty );

    /** The plan that is there, into "<folder>/<output>" */
    bool Run( const GUCEF::CORE::CString& output );

    bool Build( const GUCEF::CORE::CString& output, const GUCEF::CORE::CString& variant = GUCEF::CORE::CString::Empty );

    /** Verifies the output of a record */
    bool Verify( const GUCEF::CORE::CString& recordPath );

    bool OpenEmptyCache( void );

    const GUCEF::ASSETCONVERTER::CPackBuildStep* FindStep( const GUCEF::CORE::CString& itemId, const GUCEF::CORE::CString& operation, const GUCEF::CORE::CString& variant ) const;

    const GUCEF::ASSETCONVERTER::CPackBuildPlanEntry* FindEntry( const GUCEF::CORE::CString& packPath, const GUCEF::CORE::CString& variant ) const;

    /** The number of steps of the plan that have to run */
    GUCEF::UInt32 CountToRun( void ) const;

    /** Whether the plan or the last run has a problem with the code whose text holds the words */
    bool HasProblem( const GUCEF::CORE::CString& code, const GUCEF::CORE::CString& words = GUCEF::CORE::CString::Empty ) const;

    GUCEF::CORE::CString PackPath( const GUCEF::CORE::CString& output, const GUCEF::CORE::CString& variant ) const;

    static bool LoadPlugins( void );

    static void UnloadPlugins( void );

    /** Mounts an output with what its description says */
    static bool Mount( const GUCEF::CORE::CString& packPath, const GUCEF::CORE::CString& mountPath );

    static void Unmount( const GUCEF::CORE::CString& mountPath );

    /** Every file below a folder with its digest */
    static void ReadFolder( const GUCEF::CORE::CString& vfsFolder, GUCEF::CORE::CDataNode& files );

    private:

    CPackBuildRig( const CPackBuildRig& src );              /**< not implemented */
    CPackBuildRig& operator=( const CPackBuildRig& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

/** Tests the run of a pack build from the sources to a verified pack */
void PerformPackBuildRunTests( void );

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H ? */
