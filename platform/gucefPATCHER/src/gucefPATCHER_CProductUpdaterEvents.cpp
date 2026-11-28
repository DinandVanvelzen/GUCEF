/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#include "gucefPATCHER_CProductUpdaterEvents.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CProductUpdaterEvents::CheckStartedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::CheckStartedEvent";
const CORE::CEvent CProductUpdaterEvents::CheckCompletedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::CheckCompletedEvent";
const CORE::CEvent CProductUpdaterEvents::CheckFailedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::CheckFailedEvent";
const CORE::CEvent CProductUpdaterEvents::ScanProgressEvent = "GUCEF::PATCHER::CProductUpdaterEvents::ScanProgressEvent";
const CORE::CEvent CProductUpdaterEvents::LocalFileIsOkEvent = "GUCEF::PATCHER::CProductUpdaterEvents::LocalFileIsOkEvent";
const CORE::CEvent CProductUpdaterEvents::LocalFileHashMismatchEvent = "GUCEF::PATCHER::CProductUpdaterEvents::LocalFileHashMismatchEvent";
const CORE::CEvent CProductUpdaterEvents::LocalFileNotFoundEvent = "GUCEF::PATCHER::CProductUpdaterEvents::LocalFileNotFoundEvent";
const CORE::CEvent CProductUpdaterEvents::PackDeltaPlannedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::PackDeltaPlannedEvent";
const CORE::CEvent CProductUpdaterEvents::PackDeltaAppliedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::PackDeltaAppliedEvent";
const CORE::CEvent CProductUpdaterEvents::PackDeltaFellBackEvent = "GUCEF::PATCHER::CProductUpdaterEvents::PackDeltaFellBackEvent";
const CORE::CEvent CProductUpdaterEvents::PlanReadyEvent = "GUCEF::PATCHER::CProductUpdaterEvents::PlanReadyEvent";
const CORE::CEvent CProductUpdaterEvents::BlobStartedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::BlobStartedEvent";
const CORE::CEvent CProductUpdaterEvents::BlobProgressEvent = "GUCEF::PATCHER::CProductUpdaterEvents::BlobProgressEvent";
const CORE::CEvent CProductUpdaterEvents::BlobVerifiedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::BlobVerifiedEvent";
const CORE::CEvent CProductUpdaterEvents::BlobFailedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::BlobFailedEvent";
const CORE::CEvent CProductUpdaterEvents::SourceDemotedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::SourceDemotedEvent";
const CORE::CEvent CProductUpdaterEvents::ApplyStartedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::ApplyStartedEvent";
const CORE::CEvent CProductUpdaterEvents::FileReplacedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::FileReplacedEvent";
const CORE::CEvent CProductUpdaterEvents::FileReplacementFailedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::FileReplacementFailedEvent";
const CORE::CEvent CProductUpdaterEvents::ApplyCompletedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::ApplyCompletedEvent";
const CORE::CEvent CProductUpdaterEvents::RolledBackEvent = "GUCEF::PATCHER::CProductUpdaterEvents::RolledBackEvent";
const CORE::CEvent CProductUpdaterEvents::UpdateStartedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::UpdateStartedEvent";
const CORE::CEvent CProductUpdaterEvents::UpdateProgressEvent = "GUCEF::PATCHER::CProductUpdaterEvents::UpdateProgressEvent";
const CORE::CEvent CProductUpdaterEvents::UpdateCompletedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::UpdateCompletedEvent";
const CORE::CEvent CProductUpdaterEvents::UpdateFailedEvent = "GUCEF::PATCHER::CProductUpdaterEvents::UpdateFailedEvent";
const CORE::CEvent CProductUpdaterEvents::UpdateCancelledEvent = "GUCEF::PATCHER::CProductUpdaterEvents::UpdateCancelledEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductUpdaterEvents::SJobData::SJobData( void )
    : jobId( 0 )
    , kind( JOB_NONE )
    , phase( PHASE_IDLE )
    , outcome( OUTCOME_NONE )
    , product()
    , channel()
    , installedSequence( 0 )
    , targetSequence( 0 )
    , error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterEvents::SProgressData::SProgressData( void )
    : jobId( 0 )
    , kind( JOB_NONE )
    , phase( PHASE_IDLE )
    , bytesDone( 0 )
    , bytesTotal( 0 )
    , bytesPerSecond( 0.0 )
    , etaMs( -1 )
    , filesDone( 0 )
    , filesTotal( 0 )
    , running( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterEvents::SCheckData::SCheckData( void )
    : jobId( 0 )
    , verdict( OUTCOME_NONE )
    , product()
    , channel()
    , installedSequence( 0 )
    , availableSequence( 0 )
    , availableVersion()
    , source()
    , error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterEvents::SFileData::SFileData( void )
    : jobId( 0 )
    , path()
    , source()
    , bytesDone( 0 )
    , bytesTotal( 0 )
    , expectedSha256()
    , actualSha256()
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterEvents::SPlanData::SPlanData( void )
    : jobId( 0 )
    , targetSequence( 0 )
    , totals()
    , conflictCount( 0 )
    , noticeCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterEvents::SPackDeltaData::SPackDeltaData( void )
    : jobId( 0 )
    , component()
    , target()
    , kind()
    , installedVersion()
    , targetVersion()
    , links( 0 )
    , chainBytes( 0 )
    , baseBytes( 0 )
    , savedBytes( 0 )
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterEvents::SApplyData::SApplyData( void )
    : jobId( 0 )
    , previousSequence( 0 )
    , targetSequence( 0 )
    , actionCount( 0 )
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductUpdaterEvents::CProductUpdaterEvents( void )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CProductUpdaterEvents::~CProductUpdaterEvents()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CProductUpdaterEvents::RegisterEvents( void )
{GUCEF_TRACE;

    CheckStartedEvent.Initialize();
    CheckCompletedEvent.Initialize();
    CheckFailedEvent.Initialize();
    ScanProgressEvent.Initialize();
    LocalFileIsOkEvent.Initialize();
    LocalFileHashMismatchEvent.Initialize();
    LocalFileNotFoundEvent.Initialize();
    PlanReadyEvent.Initialize();
    PackDeltaPlannedEvent.Initialize();
    PackDeltaAppliedEvent.Initialize();
    PackDeltaFellBackEvent.Initialize();
    BlobStartedEvent.Initialize();
    BlobProgressEvent.Initialize();
    BlobVerifiedEvent.Initialize();
    BlobFailedEvent.Initialize();
    SourceDemotedEvent.Initialize();
    ApplyStartedEvent.Initialize();
    FileReplacedEvent.Initialize();
    FileReplacementFailedEvent.Initialize();
    ApplyCompletedEvent.Initialize();
    RolledBackEvent.Initialize();
    UpdateStartedEvent.Initialize();
    UpdateProgressEvent.Initialize();
    UpdateCompletedEvent.Initialize();
    UpdateFailedEvent.Initialize();
    UpdateCancelledEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

const char*
CProductUpdaterEvents::JobKindToString( TJobKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case JOB_NONE:      return "none";
        case JOB_CHECK:     return "check";
        case JOB_PLAN:      return "plan";
        case JOB_PREPARE:   return "prepare";
        case JOB_APPLY:     return "apply";
        case JOB_COMMIT:    return "commit";
        case JOB_ROLLBACK:  return "rollback";
        case JOB_UPDATE:    return "update";
        case JOB_VERIFY:    return "verify";
        case JOB_REPAIR:    return "repair";
        case JOB_RECOVER:   return "recover";
        default:            return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
CProductUpdaterEvents::PhaseToString( TPhase phase )
{GUCEF_TRACE;

    switch ( phase )
    {
        case PHASE_IDLE:      return "idle";
        case PHASE_RECOVER:   return "recover";
        case PHASE_CHECK:     return "check";
        case PHASE_SCAN:      return "scan";
        case PHASE_PLAN:      return "plan";
        case PHASE_TRANSFER:  return "transfer";
        case PHASE_APPLY:     return "apply";
        case PHASE_HEALTH:    return "health";
        case PHASE_COMMIT:    return "commit";
        case PHASE_DONE:      return "done";
        default:                return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

const char*
CProductUpdaterEvents::OutcomeToString( TOutcome outcome )
{GUCEF_TRACE;

    switch ( outcome )
    {
        case OUTCOME_NONE:                       return "none";
        case OUTCOME_UP_TO_DATE:                 return "upToDate";
        case OUTCOME_UPDATE_AVAILABLE:           return "updateAvailable";
        case OUTCOME_SEQUENCE_KNOWN_BAD:         return "sequenceKnownBad";
        case OUTCOME_SOURCE_BEHIND:              return "sourceBehind";
        case OUTCOME_PLANNED:                    return "planned";
        case OUTCOME_PREPARED:                   return "prepared";
        case OUTCOME_AWAITING_DECISION:          return "awaitingDecision";
        case OUTCOME_COMMITTED:                  return "committed";
        case OUTCOME_ROLLED_BACK:                return "rolledBack";
        case OUTCOME_VERIFIED_INTACT:            return "verifiedIntact";
        case OUTCOME_VERIFIED_DAMAGED:           return "verifiedDamaged";
        case OUTCOME_REPAIRED:                   return "repaired";
        case OUTCOME_NOTHING_TO_RECOVER:         return "nothingToRecover";
        case OUTCOME_RECOVERED_DISCARDED_STAGE:  return "recoveredDiscardedStage";
        case OUTCOME_RECOVERED_ROLLED_BACK:      return "recoveredRolledBack";
        case OUTCOME_RECOVERED_COMMITTED:        return "recoveredCommitted";
        case OUTCOME_FAILED:                     return "failed";
        case OUTCOME_CANCELLED:                  return "cancelled";
        default:                                    return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
