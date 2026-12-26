/*
 *  AssetConverterLib_TestApp: Tests of the operations on pack projects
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

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H
#include "TestPackBuildRun.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A project of the disk with the operations on it: "work/<name>/example.packproject.json" with its articles and profiles. The
 *  model is one of the stub importer and cooker; every other step uses the real plugins.
 */
class CPackOperationBench
{
    public:

    CPackBuildRig rig;
    GUCEF::ASSETCONVERTER::CPackProjectFolderHost host;
    GUCEF::ASSETCONVERTER::CPackBuildFileKeySource* keySource;    /**< owned by the host */
    GUCEF::ASSETCONVERTER::CPackProjectOperationResult result;    /**< of the last call */
    GUCEF::CORE::CString allResults;                              /**< the text of every result so far */
    bool mayWrite;

    CPackOperationBench( void );

    ~CPackOperationBench();

    bool SetUp( const GUCEF::CORE::CString& name );

    /** Runs an operation with JSON arguments, "project" added when it takes one. False also when a success does not fit its schema */
    bool Call( const GUCEF::CORE::CString& operation, const GUCEF::CORE::CString& argumentsAsJson );

    /** A call that has to fail with the code */
    bool Refuses( const GUCEF::CORE::CString& operation, const GUCEF::CORE::CString& argumentsAsJson, const GUCEF::CORE::CString& code );

    GUCEF::CORE::CString GetProjectPath( void ) const;

    GUCEF::CORE::CString GetProjectText( void ) const;

    /** The pack that the last result, of a build, names for the variant */
    GUCEF::CORE::CString GetPackPath( const GUCEF::CORE::CString& variant ) const;

    /** A member of the last result */
    GUCEF::CORE::CString Text( const char* name ) const;

    GUCEF::Int64 Number( const char* name ) const;

    /** The entries of an array of the last result */
    GUCEF::UInt32 Count( const char* name ) const;

    /** The entry of an array of the last result whose member has the text, NULL without one */
    const GUCEF::CORE::CDataNode* Find( const char* array, const char* member, const GUCEF::CORE::CString& text ) const;

    private:

    CPackOperationBench( const CPackOperationBench& src );              /**< not implemented */
    CPackOperationBench& operator=( const CPackOperationBench& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

/** Tests the operations on pack projects */
void PerformPackProjectOperationTests( void );

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H ? */
