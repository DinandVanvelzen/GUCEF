/*
 *  AssetConverterLib: the pack project verbs of the command line converter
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H
#define ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H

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

class CIPackBuildObserver;
class CIPackBuildStoreSource;
class CPackProjectOperationResult;

/*-------------------------------------------------------------------------*/

/**
 *  The verbs of the command line for pack projects: --pack-build, --pack-publish, --pack-validate, --pack-import-csv, --pack-export-csv,
 *  --pack-flow, --pack-update, --pack-verify and --pack-run. Each is an operation of CPackProjectOperations. With --json the result is one JSON
 *  document on standard output.
 *
 *  The exit codes 0 to 5 mean what they mean for CAssetConverterApp.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectCommandLine
{
    public:

    static const Int32 ExitSuccess = 0;
    static const Int32 ExitUsage = 1;   /**< wrong use */
    static const Int32 ExitUnreadable = 2;   /**< the project cannot be read */
    static const Int32 ExitRefused = 3;   /**< other files are published, and nothing says to replace them */
    static const Int32 ExitFailures = 4;   /**< a step or an output failed */
    static const Int32 ExitBusy = 5;   /**< another run holds a lock */
    static const Int32 ExitIncomplete = 6;   /**< open, changed or blocked items, or references that cannot be mapped */
    static const Int32 ExitKey = 7;   /**< a key is missing or wrong */
    static const Int32 ExitLockedDifference = 8;   /**< a locked build found a difference */

    CPackProjectCommandLine( void );

    const CORE::CString& GetProjectFile( void ) const { return m_projectFile; }
    void SetProjectFile( const CORE::CString& value ) { m_projectFile = value; }

    /** An operation name, or "script" */
    const CORE::CString& GetVerb( void ) const { return m_verb; }
    void SetVerb( const CORE::CString& value ) { m_verb = value; }

    /** Of the operation */
    const CORE::CDataNode& GetArguments( void ) const { return m_arguments; }
    void SetArguments( const CORE::CDataNode& value ) { m_arguments = value; }

    /** "<mount>=<folder>" */
    const CORE::CString::StringVector& GetMountSpecs( void ) const { return m_mountSpecs; }

    /** "<key>=<file>" */
    const CORE::CString::StringVector& GetKeyFileSpecs( void ) const { return m_keyFileSpecs; }

    /** A folder with a file per key (CPackBuildFileKeySource) */
    const CORE::CString& GetKeyFolder( void ) const { return m_keyFolder; }
    void SetKeyFolder( const CORE::CString& value ) { m_keyFolder = value; }

    /** The asset store as "--store" gives it; the program opens it */
    const CORE::CString& GetStore( void ) const { return m_store; }
    void SetStore( const CORE::CString& value ) { m_store = value; }

    const CORE::CString& GetStoreSettingsFile( void ) const { return m_storeSettingsFile; }
    void SetStoreSettingsFile( const CORE::CString& value ) { m_storeSettingsFile = value; }

    const CORE::CString& GetScriptFile( void ) const { return m_scriptFile; }
    void SetScriptFile( const CORE::CString& value ) { m_scriptFile = value; }

    /** The CSV file that is read or written */
    const CORE::CString& GetTableFile( void ) const { return m_tableFile; }
    void SetTableFile( const CORE::CString& value ) { m_tableFile = value; }

    const CORE::CString& GetPictureFile( void ) const { return m_pictureFile; }
    void SetPictureFile( const CORE::CString& value ) { m_pictureFile = value; }

    /** The texts of "--set" */
    const CORE::CDataNode& GetScriptParameters( void ) const { return m_scriptParameters; }
    void SetScriptParameters( const CORE::CDataNode& value ) { m_scriptParameters = value; }

    const CORE::CString& GetBootstrapFile( void ) const { return m_bootstrapFile; }
    void SetBootstrapFile( const CORE::CString& value ) { m_bootstrapFile = value; }

    const CORE::CString& GetConfigFile( void ) const { return m_configFile; }
    void SetConfigFile( const CORE::CString& value ) { m_configFile = value; }

    const CORE::CString& GetLogFile( void ) const { return m_logFile; }
    void SetLogFile( const CORE::CString& value ) { m_logFile = value; }

    Int32 GetMinimalLogLevel( void ) const { return m_minimalLogLevel; }
    void SetMinimalLogLevel( Int32 value ) { m_minimalLogLevel = value; }

    /** Not owned; the sources of the store mounts that have no "--mount". NULL without a store */
    CIPackBuildStoreSource* GetStoreSource( void ) const { return m_storeSource; }
    void SetStoreSource( CIPackBuildStoreSource* value ) { m_storeSource = value; }

    /** Not owned, may be NULL */
    CIPackBuildObserver* GetObserver( void ) const { return m_observer; }
    void SetObserver( CIPackBuildObserver* value ) { m_observer = value; }

    const CORE::CString& GetOutputFolder( void ) const { return m_outputFolder; }
    void SetOutputFolder( const CORE::CString& value ) { m_outputFolder = value; }

    const CORE::CString& GetCacheFolder( void ) const { return m_cacheFolder; }
    void SetCacheFolder( const CORE::CString& value ) { m_cacheFolder = value; }

    /** The folder of the storage location that a project is published to; empty for the one of the store */
    const CORE::CString& GetPublishFolder( void ) const { return m_publishFolder; }
    void SetPublishFolder( const CORE::CString& value ) { m_publishFolder = value; }

    const CORE::CString& GetReportFile( void ) const { return m_reportFile; }
    void SetReportFile( const CORE::CString& value ) { m_reportFile = value; }

    bool UsesJson( void ) const { return m_json; }
    void SetUsesJson( bool value ) { m_json = value; }

    bool IsDryRun( void ) const { return m_dryRun; }
    void SetIsDryRun( bool value ) { m_dryRun = value; }

    /** Whether the arguments have one of the verbs or "--pack-project" */
    static bool IsPackCommandLine( int argc, char** argv );

    bool Parse( int argc, char** argv, CORE::CString& reason );

    /** The exit code; 'output' is what goes to standard output */
    Int32 Run( CORE::CString& output );

    /** As Run() on a thread of a pool, with pulses from the calling thread, on which a store service of this process does its work */
    Int32 RunWithPulses( CORE::CString& output );

    static Int32 GetExitCode( const CPackProjectOperationResult& result );

    static CORE::CString GetUsage( void );

    /** The JSON document for a command line that did not get to an operation; empty when the arguments do not ask for one ("--json") */
    static CORE::CString MakeRefusal( int argc, char** argv, const CORE::CString& reason, Int32 exitCode );

    private:

    CORE::CString m_projectFile;
    CORE::CString m_verb;
    CORE::CDataNode m_arguments;
    CORE::CString::StringVector m_mountSpecs;
    CORE::CString::StringVector m_keyFileSpecs;
    CORE::CString m_keyFolder;
    CORE::CString m_store;
    CORE::CString m_storeSettingsFile;
    CORE::CString m_scriptFile;
    CORE::CString m_tableFile;
    CORE::CString m_pictureFile;
    CORE::CDataNode m_scriptParameters;
    CORE::CString m_bootstrapFile;
    CORE::CString m_configFile;
    CORE::CString m_logFile;
    Int32 m_minimalLogLevel;
    CIPackBuildStoreSource* m_storeSource;
    CIPackBuildObserver* m_observer;
    CORE::CString m_outputFolder;
    CORE::CString m_cacheFolder;
    CORE::CString m_publishFolder;
    CORE::CString m_reportFile;
    bool m_json;
    bool m_dryRun;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTCOMMANDLINE_H ? */
