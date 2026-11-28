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

#ifndef GUCEF_PATCHER_TESTAPP_TESTPATCHERUTILS_H
#define GUCEF_PATCHER_TESTAPP_TESTPATCHERUTILS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#include "gucefPATCHER_CReleasePlanner.h"
#define GUCEF_PATCHER_CRELEASEPLANNER_H
#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

using namespace GUCEF;

/** The data store codec that is always there: the binary data node format of gucefCORE */
extern const char* BinaryCodec;

/** The JSON data store codec of dstorepluginJSONPARSER */
extern const char* JsonCodec;

/** Loads a plugin from the directory of the module, debug or release build */
bool LoadTestPlugin( const CORE::CString& pluginName );

bool IsCodecAvailable( const char* codecName );

bool IsSignatureCodecAvailable( void );

/** SHA-256 of the text as lower case hex */
CORE::CString Sha256Hex( const CORE::CString& text );

CORE::CString Sha256Hex( const void* data, UInt32 size );

/** A file entry whose content is the text: size, sha256, blob and a stand-in merkle root follow from it */
PATCHER::CReleaseFileEntry MakeEntry( const CORE::CString& path, const CORE::CString& content, bool executable = false );

/** A valid manifest without components */
PATCHER::CReleaseManifest MakeManifest( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence );

/** Adds a component and answers it */
PATCHER::CReleaseComponent& AddComponent( PATCHER::CReleaseManifest& manifest, const CORE::CString& name,
                                          const CORE::CString& ownership = PATCHER::CReleaseComponent::OwnershipLauncher, bool optional = false );

/** Writes the serialisable with the data store codec */
bool ToBytes( const CORE::CIDataNodeSerializable& serializable, const char* codecName, CORE::CDynamicBuffer& bytes );

/** Reads bytes with the data store codec into the serialisable; false when the codec or the serialisable refuses them */
bool FromBytes( const void* bytes, UInt32 size, const char* codecName, CORE::CIDataNodeSerializable& serializable );

/** Path to content digest: a file system in the tests */
typedef GUCEF::map< CORE::CString, CORE::CString, PATCHER::CReleaseDocumentRules::SPathLess > TDisk;

/** A record of the install state for a file of the disk */
PATCHER::CInstallState::SFileRecord MakeRecord( const CORE::CString& path, const CORE::CString& digest, const CORE::CString& component,
                                                bool executable = false, UInt64 size = 1, UInt64 modifiedUtc = 0 );

/** Scan results of every file of the disk, hashed */
PATCHER::CReleasePlanner::TScanResultVector ScanDisk( const TDisk& disk );

/**
 *  Carries out a plan on a file system model the way the design describes it (preparation from the disk as it is, then
 *  the apply step in list order) and checks every rule on the way: the order of the phases, sources that hold the
 *  content, MOVE and DELETE only of files with a record that is not protected, placements that nothing blocks.
 *  False with the first broken rule in error.
 */
bool SimulatePlan( const PATCHER::CReleasePlanner::SPlan& plan                    ,
                   const PATCHER::CInstallState& installState                     ,
                   const PATCHER::CReleasePlanner::SPolicy& policy                ,
                   const PATCHER::CReleasePlanner::TKnownDigestMap& knownDigests  ,
                   const TDisk& before                                            ,
                   TDisk& after                                                   ,
                   CORE::CString& error                                           );

/** Whether the disk holds every file of the target that has no conflict, with the target content */
bool DiskMatchesTarget( const TDisk& disk, const PATCHER::CReleaseManifest& target, const PATCHER::CReleasePlanner::SPlan& plan,
                        const PATCHER::CReleasePlanner::SPolicy& policy, CORE::CString& error );

/** The operation of the path and type in the plan, GUCEF_NULL when there is none */
const PATCHER::CReleasePlanner::SOperation* FindOperation( const PATCHER::CReleasePlanner::SPlan& plan, const CORE::CString& path,
                                                           PATCHER::CReleasePlanner::TOperationType type );

UInt32 CountOperations( const PATCHER::CReleasePlanner::SPlan& plan, PATCHER::CReleasePlanner::TOperationType type );

bool HasConflict( const PATCHER::CReleasePlanner::SPlan& plan, const CORE::CString& path, PATCHER::CReleasePlanner::TIssueKind kind );

/** A small deterministic pseudo random generator for shuffles and mutations */
class CTestRandom
{
    public:
    explicit CTestRandom( UInt32 seed ) : m_state( seed ? seed : 1 ) {}
    UInt32 Next( void ) { m_state ^= m_state << 13; m_state ^= m_state >> 17; m_state ^= m_state << 5; return m_state; }
    UInt32 Below( UInt32 bound ) { return 0 == bound ? 0 : Next() % bound; }
    private:
    UInt32 m_state;
};

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_TESTAPP_TESTPATCHERUTILS_H ? */
