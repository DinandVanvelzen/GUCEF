/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CSTDLOGGER_H
#include "CStdLogger.h"
#define GUCEF_CORE_CSTDLOGGER_H
#endif /* GUCEF_CORE_CSTDLOGGER_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNTARGETS_H
#include "FuzzDRNTargets.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNTARGETS_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNTARGETS_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#include "FuzzDRNEnvironment.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#include "FuzzDRNGuard.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H
#include "FuzzDRNMessageTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H
#include "FuzzDRNFolderSeedWriter.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNFOLDERSEEDWRITER_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H
#include "FuzzDRNCorpus.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCORPUS_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H
#include "FuzzDRNMutator.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

namespace {

void
PrintUsage( void )
{
    CFuzzDRNReport::Print( "Fuzz targets of the DRN module\n"
                           "  --list                     the targets\n"
                           "  --target=NAME              the target to run\n"
                           "  --write-seeds=FOLDER       writes the first inputs of the target, made from valid messages\n"
                           "  --reuse=N                  message targets: inputs per world, 1 by default\n"
                           "  --memory-limit=MB          what one input may allocate, 64 by default\n"
#ifndef GUCEF_DRN_FUZZAPP_LIBFUZZER
                           "  --mutate=N                 runs N changed inputs, made from the files given or else the first inputs\n"
                           "  --seed=S                   what the changes are made from, 1 by default\n"
                           "  --artifact=FILE            writes every input to this file before it is run\n"
                           "  FILE or FOLDER ...         inputs to run\n"
#else
                           "  further arguments are those of libFuzzer\n"
#endif
                         );
}

/*-------------------------------------------------------------------------*/

void
PrintTargets( void )
{
    for ( UInt32 i=0; i<CFuzzDRNTargets::GetCount(); ++i )
    {
        CFuzzDRNTarget& target = CFuzzDRNTargets::Get( i );
        CFuzzDRNReport::Print( CORE::CString( target.GetName() ) + " : " + target.GetDescription() + "\n" );
    }
}

/*-------------------------------------------------------------------------*/

bool
TakeValue( const CORE::CString& argument, const CORE::CString& name, CORE::CString& value )
{
    if ( 0 != argument.HasSubstr( name, true ) )
        return false;
    value = argument.CutChars( name.Length(), true, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
SetMemoryLimit( const CORE::CString& megabytes )
{
    CFuzzDRNGuard::SetLimits( (UInt64) CORE::StringToUInt32( megabytes ) * 1024 * 1024, CFuzzDRNGuard::DefaultMaxAllocations );
}

/*-------------------------------------------------------------------------*/

bool
WriteSeeds( CFuzzDRNTarget& target, const CORE::CString& folder )
{
    CFuzzDRNFolderSeedWriter writer( folder );
    target.MakeSeeds( writer );
    target.Release();
    CFuzzDRNReport::Print( CORE::UInt32ToString( writer.GetCount() ) + " inputs written to " + folder + "\n" );
    return writer.GetCount() > 0;
}

}; /* anonymous namespace */

#ifdef GUCEF_DRN_FUZZAPP_LIBFUZZER

static CFuzzDRNTarget* g_target = GUCEF_NULL;
static bool g_isReleasedAtExit = false;

/** libFuzzer ends the process with exit(): what the targets keep must be gone before the singletons are */
static void
ReleaseTargetsAtExit( void )
{
    CFuzzDRNTargets::ReleaseAll();
}

#endif

}; /* namespace DRNFUZZ */

/*-------------------------------------------------------------------------*/

#ifdef GUCEF_DRN_FUZZAPP_LIBFUZZER

extern "C" int
LLVMFuzzerInitialize( int* argc, char*** argv )
{
    using namespace DRNFUZZ;

    CORE::CString targetName;
    CORE::CString seedFolder;
    CORE::CString value;
    for ( int i=1; i<*argc; ++i )
    {
        CORE::CString argument( (*argv)[ i ] );
        if ( TakeValue( argument, "--target=", value ) )
            targetName = value;
        else if ( TakeValue( argument, "--write-seeds=", value ) )
            seedFolder = value;
        else if ( TakeValue( argument, "--reuse=", value ) )
            CFuzzDRNMessageTarget::SetInputsPerWorld( CORE::StringToUInt32( value ) );
        else if ( TakeValue( argument, "--memory-limit=", value ) )
            SetMemoryLimit( value );
        else if ( argument == "--list" )
        {
            PrintTargets();
            exit( 0 );
        }
    }
    g_target = CFuzzDRNTargets::Find( targetName );
    if ( GUCEF_NULL == g_target )
    {
        PrintUsage();
        PrintTargets();
        exit( 2 );
    }
    CFuzzDRNEnvironment::Initialize();
    if ( !seedFolder.IsNULLOrEmpty() )
        exit( WriteSeeds( *g_target, seedFolder ) ? 0 : 1 );
    return 0;
}

/*-------------------------------------------------------------------------*/

extern "C" int
LLVMFuzzerTestOneInput( const unsigned char* data, size_t size )
{
    DRNFUZZ::g_target->Run( data, (GUCEF::UInt32) size );

    // registered once an input ran, so that it comes before the end of everything an input brought to life
    if ( !DRNFUZZ::g_isReleasedAtExit )
    {
        DRNFUZZ::g_isReleasedAtExit = true;
        atexit( &DRNFUZZ::ReleaseTargetsAtExit );
    }
    return 0;
}

#else

/*-------------------------------------------------------------------------*/

int
main( int argc, char* argv[] )
{GUCEF_TRACE;

    using namespace DRNFUZZ;

    CORE::CString targetName;
    CORE::CString seedFolder;
    CORE::CString artifact;
    CORE::CString value;
    GUCEF::vector< CORE::CString > paths;
    UInt32 rounds = 0;
    UInt64 seed = 1;
    bool isVerbose = false;
    for ( int i=1; i<argc; ++i )
    {
        CORE::CString argument( argv[ i ] );
        if ( TakeValue( argument, "--target=", value ) )
            targetName = value;
        else if ( TakeValue( argument, "--write-seeds=", value ) )
            seedFolder = value;
        else if ( TakeValue( argument, "--artifact=", value ) )
            artifact = value;
        else if ( TakeValue( argument, "--mutate=", value ) )
            rounds = CORE::StringToUInt32( value );
        else if ( TakeValue( argument, "--seed=", value ) )
            seed = CORE::StringToUInt64( value );
        else if ( TakeValue( argument, "--reuse=", value ) )
            CFuzzDRNMessageTarget::SetInputsPerWorld( CORE::StringToUInt32( value ) );
        else if ( TakeValue( argument, "--memory-limit=", value ) )
            SetMemoryLimit( value );
        else if ( argument == "--verbose" )
            isVerbose = true;
        else if ( argument == "--list" )
        {
            PrintTargets();
            return 0;
        }
        else if ( 0 == argument.HasSubstr( "--", true ) )
        {
            PrintUsage();
            return 2;
        }
        else
            paths.push_back( argument );
    }

    // without arguments nothing is run: a build of everything runs no fuzzer
    if ( 1 == argc )
    {
        PrintUsage();
        return 0;
    }
    CFuzzDRNTarget* target = CFuzzDRNTargets::Find( targetName );
    if ( GUCEF_NULL == target )
    {
        PrintUsage();
        PrintTargets();
        return 2;
    }

    CORE::CStdLogger consoleLogger;
    if ( isVerbose )
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &consoleLogger );
    CFuzzDRNEnvironment::Initialize();

    if ( !seedFolder.IsNULLOrEmpty() )
        return WriteSeeds( *target, seedFolder ) ? 0 : 1;

    CFuzzDRNCorpus corpus;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        if ( !corpus.AddPath( paths[ i ] ) )
        {
            CFuzzDRNReport::Print( "cannot read " + paths[ i ] + "\n" );
            return 2;
        }
    }
    if ( 0 == corpus.GetCount() )
    {
        target->MakeSeeds( corpus );
        target->Release();
    }
    if ( 0 == corpus.GetCount() )
        return 2;

    const UInt64 start = MT::PrecisionTickCount();
    UInt64 count = 0;
    if ( 0 == rounds )
    {
        for ( UInt32 i=0; i<corpus.GetCount(); ++i, ++count )
        {
            if ( isVerbose )
                CFuzzDRNReport::Print( corpus.GetName( i ) + "\n" );
            const CORE::CDynamicBuffer& input = corpus.GetInput( i );
            target->Run( static_cast< const UInt8* >( input.GetConstBufferPtr() ), input.GetDataSize() );
        }
    }
    else
    {
        CFuzzDRNMutator mutator( seed );
        CORE::CDynamicBuffer input( CFuzzDRNMutator::MaxInputSize, true );
        for ( UInt32 i=0; i<rounds; ++i, ++count )
        {
            mutator.Make( corpus, input );
            if ( !artifact.IsNULLOrEmpty() )
                input.WriteContentToFile( artifact, 0, true );
            target->Run( static_cast< const UInt8* >( input.GetConstBufferPtr() ), input.GetDataSize() );
        }
    }
    target->Release();

    const Float64 seconds = (Float64) ( MT::PrecisionTickCount() - start ) / (Float64) MT::PrecisionTimerResolution();
    CFuzzDRNReport::Print( CORE::CString( target->GetName() ) + ": " + CORE::UInt64ToString( count ) + " inputs, " +
                           CORE::UInt64ToString( (UInt64) ( seconds > 0 ? count / seconds : 0 ) ) + " per second, most memory of an input " +
                           CORE::UInt64ToString( CFuzzDRNGuard::GetHighestBytes() ) + " bytes in " +
                           CORE::UInt64ToString( CFuzzDRNGuard::GetHighestAllocations() ) + " allocations\n" );
    return 0;
}

#endif
