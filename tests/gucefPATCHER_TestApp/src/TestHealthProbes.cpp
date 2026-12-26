/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CHEALTHGATE_H
#include "gucefPATCHER_CHealthGate.h"
#define GUCEF_PATCHER_CHEALTHGATE_H
#endif /* GUCEF_PATCHER_CHEALTHGATE_H ? */

#ifndef GUCEF_PATCHER_CHEALTHPROBEALWAYS_H
#include "gucefPATCHER_CHealthProbeAlways.h"
#define GUCEF_PATCHER_CHEALTHPROBEALWAYS_H
#endif /* GUCEF_PATCHER_CHEALTHPROBEALWAYS_H ? */

#ifndef GUCEF_PATCHER_CHEALTHPROBEFILE_H
#include "gucefPATCHER_CHealthProbeFile.h"
#define GUCEF_PATCHER_CHEALTHPROBEFILE_H
#endif /* GUCEF_PATCHER_CHEALTHPROBEFILE_H ? */

#ifndef GUCEF_PATCHER_CHEALTHPROBEPROCESS_H
#include "gucefPATCHER_CHealthProbeProcess.h"
#define GUCEF_PATCHER_CHEALTHPROBEPROCESS_H
#endif /* GUCEF_PATCHER_CHEALTHPROBEPROCESS_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#include "TestPatcherUtils.h"
#include "TestScratchInstall.h"
#include "TestHealthProbes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef IUpdateHealthProbe HP;
typedef CHealthGate HG;

/*-------------------------------------------------------------------------*/

/** A clock the test sets */
class CTestClock : public CORE::CIMonotonicClock
{
    public:
    CTestClock( void ) : m_nowMs( 0 ) {}
    virtual UInt64 GetMonotonicTimeInMs( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_nowMs; }
    void Set( UInt64 nowMs ) { m_nowMs = nowMs; }
    void Advance( UInt64 ms ) { m_nowMs += ms; }
    private:
    UInt64 m_nowMs;
};

/*-------------------------------------------------------------------------*/

/** A probe that answers from a script: one letter per check, H(ealthy), U(nhealthy) or P(ending); the last one repeats */
class CScriptedProbe : public IUpdateHealthProbe
{
    public:
    explicit CScriptedProbe( const char* script ) : m_script( script ), m_index( 0 ), m_checks( 0 ), m_lastNowMs( 0 ) {}
    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_checks;
        m_lastNowMs = nowMs;
        const size_t length = strlen( m_script );
        const char answer = 0 == length ? 'P' : m_script[ m_index < length ? m_index : length - 1 ];
        ++m_index;
        detail = CORE::CString( "scripted " ) + answer;
        return 'H' == answer ? HEALTH_HEALTHY : ( 'U' == answer ? HEALTH_UNHEALTHY : HEALTH_PENDING );
    }
    UInt32 GetChecks( void ) const { return m_checks; }
    UInt64 GetLastNowMs( void ) const { return m_lastNowMs; }
    private:
    const char* m_script;
    size_t m_index;
    UInt32 m_checks;
    UInt64 m_lastNowMs;
};

/*-------------------------------------------------------------------------*/

/** Evaluates every stepMs until a decision or the step limit; the decision and its time */
static HG::TDecision
RunGate( HG& gate, IUpdateHealthProbe& probe, CTestClock& clock, UInt64 settleMs, UInt64 timeoutMs, UInt64 stepMs, UInt32 maxSteps, UInt64& decidedAtMs )
{
    HG::TDecision decision = HG::DECISION_WAIT;
    for ( UInt32 i=0; i<maxSteps; ++i )
    {
        decision = gate.Evaluate( probe, settleMs, timeoutMs, clock );
        if ( HG::DECISION_WAIT != decision )
        {
            decidedAtMs = clock.GetMonotonicTimeInMs();
            return decision;
        }
        clock.Advance( stepMs );
    }
    decidedAtMs = clock.GetMonotonicTimeInMs();
    return decision;
}

/*-------------------------------------------------------------------------*/

/** Where a command of the system is: the image of a short run of it */
static bool
GetSleeper( CORE::CString& exe, CORE::CProcess::TStringVector& args )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    exe = "ping";
    args.push_back( "-n" );
    args.push_back( "60" );
    args.push_back( "127.0.0.1" );
    #else
    exe = "sleep";
    args.push_back( "60" );
    #endif
    return true;
}

/*-------------------------------------------------------------------------*/

/** Copies the image of the sleeper into the directory, so that a process of it is a process of that directory */
static bool
CopySleeperInto( const CORE::CString& directory, CORE::CString& copiedExe, CORE::CProcess::TStringVector& args )
{
    CORE::CString exe;
    GetSleeper( exe, args );
    CORE::CProcess probe;
    if ( !probe.Launch( exe, args ) )
        return false;
    CORE::CString imagePath;
    const bool found = TESTFW::GetChildImagePath( (CORE::TProcessId) probe.GetProcessId(), imagePath );
    probe.Terminate( false );
    Int32 exitCode = 0;
    probe.WaitForExit( 5000, exitCode );
    if ( !found )
        return false;
    copiedExe = CORE::CombinePath( directory, CORE::ExtractFilename( imagePath ) );
    if ( !CORE::CopyFile( imagePath, copiedExe, true ) )
        return false;
    CORE::CResourceMetaData metaData;
    metaData.hasIsExecutable = true;
    metaData.isExecutable = true;
    CORE::SetFileMetaData( copiedExe, metaData );
    return TESTFW::PrepareProgramCopy( copiedExe );
}

/*-------------------------------------------------------------------------*/

void
PerformHealthProbesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "HealthProbes" );

    GUCEF_TESTFW_TESTCASE( "gate: always healthy is kept at once without a settle time, after it with one" )
    try
    {
        CTestClock clock;
        clock.Set( 50000 );
        CHealthProbeAlways always;
        HG gate;
        ASSERT_TRUE( HG::DECISION_KEEP == gate.Evaluate( always, 0, 1000, clock ) );
        ASSERT_TRUE( gate.IsDecided() && HP::HEALTH_HEALTHY == gate.GetLastHealth() );

        gate.Reset();
        ASSERT_FALSE( gate.IsDecided() );
        UInt64 decidedAt = 0;
        ASSERT_TRUE( HG::DECISION_KEEP == RunGate( gate, always, clock, 1000, 5000, 100, 100, decidedAt ) );
        ASSERT_TRUE( 51000 == decidedAt );
        ASSERT_TRUE( 1000 == gate.GetElapsedMs() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "gate: healthy after the settle time, the decision stands" )
    try
    {
        CTestClock clock;
        CScriptedProbe probe( "PPPH" );
        HG gate;
        UInt64 decidedAt = 0;
        // healthy from t=300 on, settled 500 ms later
        ASSERT_TRUE( HG::DECISION_KEEP == RunGate( gate, probe, clock, 500, 10000, 100, 1000, decidedAt ) );
        ASSERT_TRUE( 800 == decidedAt );
        const UInt32 checks = probe.GetChecks();
        clock.Advance( 1000 );
        ASSERT_TRUE( HG::DECISION_KEEP == gate.Evaluate( probe, 500, 10000, clock ) );
        ASSERT_TRUE( checks == probe.GetChecks() );    // not asked again
        ASSERT_TRUE( 800 == probe.GetLastNowMs() );    // the probe gets the time of the gate
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "gate: a crash loop within the settle time rolls back at once" )
    try
    {
        CTestClock clock;
        CScriptedProbe probe( "HHHU" );
        HG gate;
        UInt64 decidedAt = 0;
        ASSERT_TRUE( HG::DECISION_ROLLBACK == RunGate( gate, probe, clock, 1000, 60000, 100, 1000, decidedAt ) );
        ASSERT_TRUE( 300 == decidedAt );
        ASSERT_TRUE( HP::HEALTH_UNHEALTHY == gate.GetLastHealth() );
        ASSERT_TRUE( "scripted U" == gate.GetDetail() );
        ASSERT_TRUE( HG::DECISION_ROLLBACK == gate.Evaluate( probe, 1000, 60000, clock ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "gate: a timeout without a healthy stretch rolls back, no timeout waits" )
    try
    {
        CTestClock clock;
        CScriptedProbe pending( "P" );
        HG gate;
        UInt64 decidedAt = 0;
        ASSERT_TRUE( HG::DECISION_ROLLBACK == RunGate( gate, pending, clock, 0, 2000, 100, 1000, decidedAt ) );
        ASSERT_TRUE( 2000 == decidedAt );
        ASSERT_TRUE( HP::HEALTH_PENDING == gate.GetLastHealth() );
        ASSERT_TRUE( gate.GetDetail().HasSubstr( "2000" ) >= 0 );

        // healthy, but never long enough before the timeout
        clock.Set( 0 );
        HG flapping;
        CScriptedProbe flap( "HHPHHPHHPHHPHHPHHPHHPHHPHHPHHPHHP" );
        ASSERT_TRUE( HG::DECISION_ROLLBACK == RunGate( flapping, flap, clock, 300, 3000, 100, 1000, decidedAt ) );
        ASSERT_TRUE( 3000 == decidedAt );

        // 0 is no time limit
        clock.Set( 0 );
        HG patient;
        CScriptedProbe alwaysPending( "P" );
        ASSERT_TRUE( HG::DECISION_WAIT == RunGate( patient, alwaysPending, clock, 0, 0, 60000, 100, decidedAt ) );
        ASSERT_FALSE( patient.IsDecided() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "gate: a pending answer breaks the healthy stretch" )
    try
    {
        CTestClock clock;
        // t: 0 H, 100 H, 200 P, 300 H, 400 H, 500 H, 600 H -> the stretch starts again at 300, settles at 600
        CScriptedProbe probe( "HHPH" );
        HG gate;
        UInt64 decidedAt = 0;
        ASSERT_TRUE( HG::DECISION_KEEP == RunGate( gate, probe, clock, 300, 10000, 100, 1000, decidedAt ) );
        ASSERT_TRUE( 600 == decidedAt );

        // pending until the end, then healthy: kept when the settle time fits before the timeout
        clock.Set( 0 );
        HG late;
        CScriptedProbe lateProbe( "PPPPPPPPH" );
        ASSERT_TRUE( HG::DECISION_KEEP == RunGate( late, lateProbe, clock, 200, 1000, 100, 1000, decidedAt ) );
        ASSERT_TRUE( 1000 == decidedAt );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "file probe: healthy once the file is written after the given time" )
    try
    {
        CScratchInstall install( "HealthFile" );
        ASSERT_TRUE( install.IsMounted() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const UInt64 updateUtcMs = 1764000000000ULL;
        CHealthProbeFile probe( install.VfsPath( "run/healthy" ), updateUtcMs );
        CORE::CString detail;
        ASSERT_TRUE( HP::HEALTH_PENDING == probe.Check( 0, detail ) );
        ASSERT_FALSE( detail.IsNULLOrEmpty() );

        // there, but of before the update
        ASSERT_TRUE( install.WriteFile( "run/healthy", "ok" ) );
        CORE::CResourceMetaData metaData;
        metaData.hasModifiedDateTime = true;
        metaData.modifiedDateTime.FromUnixEpochBasedTicksInMillisecs( updateUtcMs - 5000 );
        ASSERT_TRUE( vfs.SetFileMetaData( install.VfsPath( "run/healthy" ), metaData ) );
        ASSERT_TRUE( HP::HEALTH_PENDING == probe.Check( 100, detail ) );
        metaData.modifiedDateTime.FromUnixEpochBasedTicksInMillisecs( updateUtcMs );
        ASSERT_TRUE( vfs.SetFileMetaData( install.VfsPath( "run/healthy" ), metaData ) );
        ASSERT_TRUE( HP::HEALTH_PENDING == probe.Check( 200, detail ) );

        // written after it
        metaData.modifiedDateTime.FromUnixEpochBasedTicksInMillisecs( updateUtcMs + 2000 );
        ASSERT_TRUE( vfs.SetFileMetaData( install.VfsPath( "run/healthy" ), metaData ) );
        ASSERT_TRUE( HP::HEALTH_HEALTHY == probe.Check( 300, detail ) );

        // through the gate
        CTestClock clock;
        HG gate;
        UInt64 decidedAt = 0;
        ASSERT_TRUE( HG::DECISION_KEEP == RunGate( gate, probe, clock, 1000, 5000, 250, 100, decidedAt ) );
        ASSERT_TRUE( 1000 == decidedAt );

        // a health file that never comes times out
        CHealthProbeFile never( install.VfsPath( "run/never" ), updateUtcMs );
        clock.Set( 0 );
        gate.Reset();
        ASSERT_TRUE( HG::DECISION_ROLLBACK == RunGate( gate, never, clock, 1000, 5000, 250, 100, decidedAt ) );
        ASSERT_TRUE( 5000 == decidedAt );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "process probe: a real child process of the install, seen long enough, then a crash" )
    try
    {
        CScratchInstall install( "HealthProcess" );
        ASSERT_TRUE( install.IsMounted() );
        const CORE::CString binDir = install.DiskPath( "bin" );
        ASSERT_TRUE( CORE::CreateDirs( binDir ) );
        CORE::CString sleeper;
        CORE::CProcess::TStringVector args;
        ASSERT_TRUE( CopySleeperInto( binDir, sleeper, args ) );

        CHealthProbeProcess probe( install.DiskPath( CORE::CString::Empty ), 300 );
        CORE::CString detail;
        ASSERT_TRUE( HP::HEALTH_PENDING == probe.Check( 0, detail ) );

        // a process of the same program elsewhere is not one of the install
        CORE::CString exe;
        CORE::CProcess::TStringVector otherArgs;
        GetSleeper( exe, otherArgs );
        CORE::CProcess elsewhere;
        ASSERT_TRUE( elsewhere.Launch( exe, otherArgs ) );
        // the probe looks at image paths: every process has to run its own program before it is checked
        CORE::CString image;
        ASSERT_TRUE( TESTFW::GetChildImagePath( (CORE::TProcessId) elsewhere.GetProcessId(), image ) );
        ASSERT_TRUE( HP::HEALTH_PENDING == probe.Check( 100, detail ) );

        CORE::CProcess child;
        ASSERT_TRUE( child.Launch( sleeper, args ) );
        ASSERT_TRUE( TESTFW::GetChildImagePath( (CORE::TProcessId) child.GetProcessId(), image ) );
        ASSERT_TRUE( HP::HEALTH_PENDING == probe.Check( 1000, detail ) );      // first seen
        ASSERT_TRUE( HP::HEALTH_PENDING == probe.Check( 1200, detail ) );      // 200 of the 300 ms
        ASSERT_TRUE( HP::HEALTH_HEALTHY == probe.Check( 1300, detail ) );
        ASSERT_TRUE( detail.HasSubstr( CORE::ToString( (UInt64) child.GetProcessId() ) ) >= 0 );

        // the process of the install ends: a crash, however long it ran
        ASSERT_TRUE( child.Terminate( false ) );
        Int32 exitCode = 0;
        child.WaitForExit( 5000, exitCode );
        ASSERT_TRUE( HP::HEALTH_UNHEALTHY == probe.Check( 1400, detail ) );

        // a crash loop through the gate: restarted at once, still a rollback before the settle time
        probe.Reset();
        CTestClock clock;
        HG gate;
        CORE::CProcess first;
        ASSERT_TRUE( first.Launch( sleeper, args ) );
        ASSERT_TRUE( TESTFW::GetChildImagePath( (CORE::TProcessId) first.GetProcessId(), image ) );
        ASSERT_TRUE( HG::DECISION_WAIT == gate.Evaluate( probe, 1000, 60000, clock ) );
        clock.Advance( 500 );
        ASSERT_TRUE( HG::DECISION_WAIT == gate.Evaluate( probe, 1000, 60000, clock ) );
        ASSERT_TRUE( first.Terminate( false ) );
        first.WaitForExit( 5000, exitCode );
        CORE::CProcess second;
        ASSERT_TRUE( second.Launch( sleeper, args ) );
        ASSERT_TRUE( TESTFW::GetChildImagePath( (CORE::TProcessId) second.GetProcessId(), image ) );
        clock.Advance( 500 );
        ASSERT_TRUE( HG::DECISION_ROLLBACK == gate.Evaluate( probe, 1000, 60000, clock ) );
        second.Terminate( false );
        second.WaitForExit( 5000, exitCode );

        // a healthy process through the gate: seen 300 ms (pending), then healthy for the settle time
        probe.Reset();
        clock.Set( 0 );
        gate.Reset();
        CORE::CProcess healthy;
        ASSERT_TRUE( healthy.Launch( sleeper, args ) );
        ASSERT_TRUE( TESTFW::GetChildImagePath( (CORE::TProcessId) healthy.GetProcessId(), image ) );
        UInt64 decidedAt = 0;
        ASSERT_TRUE( HG::DECISION_KEEP == RunGate( gate, probe, clock, 500, 10000, 100, 1000, decidedAt ) );
        ASSERT_TRUE( 800 == decidedAt );
        healthy.Terminate( false );
        healthy.WaitForExit( 5000, exitCode );

        // excluded: the caller's own process does not count
        CORE::CProcess own;
        ASSERT_TRUE( own.Launch( sleeper, args ) );
        ASSERT_TRUE( TESTFW::GetChildImagePath( (CORE::TProcessId) own.GetProcessId(), image ) );
        CHealthProbeProcess excluding( install.DiskPath( CORE::CString::Empty ), 0 );
        excluding.SetExcludedProcessId( (CORE::TProcessId) own.GetProcessId() );
        ASSERT_TRUE( HP::HEALTH_PENDING == excluding.Check( 0, detail ) );
        own.Terminate( false );
        own.WaitForExit( 5000, exitCode );

        elsewhere.Terminate( false );
        elsewhere.WaitForExit( 5000, exitCode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
